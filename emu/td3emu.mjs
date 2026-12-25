// TD-3 (Behringer) board emulator — peripheral model around Unicorn Cortex-M4 CPU.
// Runs the real firmware image (base 0x08002800). No firmware patches: RCC, FMC,
// ADC(+DMA), GPIO with bit-banged I2C EEPROM, timers, SysTick, USART0 and USB are
// modelled; Cortex-M exceptions are delivered in software (Unicorn MCLASS has no NVIC).

const BASE = 0x08002800;
const CORE_HZ = 84000000;

// IRQ numbers (GD32F3x0)
const IRQ = { TIMER2: 16, TIMER13: 19, TIMER14: 20, TIMER16: 22, USART0: 27, USBFS: 67 };

const TIMER_BASES = {
  0x40000000: { irq: 15, name: 'TIMER1' },
  0x40000400: { irq: 16, name: 'TIMER2' },
  0x40001000: { irq: 17, name: 'TIMER5' },
  0x40002000: { irq: 19, name: 'TIMER13' },
  0x40012c00: { irq: 13, name: 'TIMER0' },
  0x40014000: { irq: 20, name: 'TIMER14' },
  0x40014400: { irq: 21, name: 'TIMER15' },
  0x40014800: { irq: 22, name: 'TIMER16' },
};

const GPIO_BASES = [0x48000000, 0x48000400, 0x48000800, 0x48000c00, 0x48001400]; // A B C D F

// Minimal DWC2-style USB device controller model, used to run the stock USB
// stack through real reset/ENUMDONE/EP0 interrupt paths during enumeration.
class UsbDeviceController {
  constructor(b) {
    this.b = b;
    this.regs = new Map();
    for (const [k, v] of b.usb) this.regs.set(k >>> 0, v >>> 0);
    this.regs.set(0x50000014, 0);        // GINTSTS: device mode
    this.regs.set(0x50000810, 0xb);      // DIEPMSK
    this.regs.set(0x50000814, 0xb);      // DOEPMSK
    for (let ep = 0; ep < 4; ep++) this.regs.set((0x50000918 + ep * 0x20) >>> 0, 0x40); // DTXFSTS
    this.pendIn = 0;
    this.pendOut = 0;
    this.fifo = [[], [], [], []];        // per-endpoint IN FIFO word queues
    this.rxQ = [];                       // host OUT packets (status word + data words)
    this.rxCur = null;
    this.hostAuto = false;               // host drains EP1 IN automatically after enum
    this.ep1Xfer = 0;                    // remaining bytes of queued EP1 IN transfer
    const uc = b.uc, e = b.e;
    // The stock USB reset callback busy-waits on the TIMER16 mailbox 0x2000002c
    // inside the USB ISR; Unicorn cannot nest that IRQ, so complete it at the
    // stock wait-loop instructions.
    e.hook_add(uc.HOOK_CODE, () => { b.w32(0x2000002c, 0); }, null, 0x800b0a8, 0x800b0a9);
    e.hook_add(uc.HOOK_CODE, () => { b.w32(0x2000002c, 0); }, null, 0x800b010, 0x800b011);
  }
  read(wa) {
    wa = wa >>> 0;
    if (wa === 0x50000818) return (this.regs.get(wa) ?? 0) >>> 0;
    if (wa === 0x5000081c) return (this.pendIn | this.pendOut) >>> 0;
    if (wa === 0x50000020) { // GRXSTSP: pop RX packet status
      const pk = this.rxQ.shift();
      if (!pk) return 0;
      this.rxCur = pk;
      this.regs.set(0x50000014, ((this.regs.get(0x50000014) ?? 0) & ~0x10) >>> 0);
      return pk.status >>> 0;
    }
    if (wa >= 0x50001000 && wa < 0x50002000) { // RX FIFO read port (c428)
      if (this.rxCur && this.rxCur.pos < this.rxCur.words.length) {
        return this.rxCur.words[this.rxCur.pos++] >>> 0;
      }
      return 0;
    }
    if (wa >= 0x50002000 && wa < 0x50004000) {
      const ep = (wa - 0x50001000) >> 12;
      return (this.fifo[ep].shift() ?? 0) >>> 0;
    }
    return (this.regs.get(wa) ?? 0) >>> 0;
  }
  write(wa, v) {
    wa = wa >>> 0; v = v >>> 0;
    if (wa >= 0x50001000 && wa < 0x50004000) {
      const ep = (wa - 0x50001000) >> 12;
      this.fifo[ep].push(v >>> 0);
      return;
    }
    if (wa >= 0x50000908 && wa < 0x50000b80 &&
        (((wa - 0x900) % 0x20 === 8) || ((wa - 0xb00) % 0x20 === 8))) {
      const old = this.regs.get(wa) ?? 0;
      this.regs.set(wa, old & ~v);
      return;
    }
    if (wa === 0x50000014) { const old = this.regs.get(wa) ?? 0; this.regs.set(wa, old & ~v); return; }
    if (wa === 0x50000010) { this.regs.set(wa, v & ~0x20); return; }
    this.regs.set(wa, v);
    if (wa === 0x50000834) {
      // EP0: TXFEMP IRQ -> stock FUN_0800c610 fills FIFO0 from the core buffer.
      if (v & 1) {
        const a = 0x50000908;
        this.regs.set(a, ((this.regs.get(a) ?? 0) | 0x80) >>> 0);
        this.pendIn |= 1;
        this.regs.set(0x50000014, ((this.regs.get(0x50000014) ?? 0) | 0x40000) >>> 0);
        this.b.pend(67);
      }
      // EP1: snapshot the just-queued TX buffer now (stock reuses 0x200006e4
      // for the next 64-byte chunk immediately after c8b0 returns).
      if (v & 2) this.queueEp1FromCore();
    }
  }
  queueEp1FromCore() {
    const c = this.core();
    const ptr = this.b.u32((c + 0x5c) >>> 0) >>> 0; // ep1 buf
    const len = this.b.u32((c + 0x60) >>> 0) >>> 0; // ep1 len
    if (!ptr || !len) return;
    const data = this.b.e.mem_read(ptr, len);
    for (let i = 0; i < len; i += 4) {
      let w = 0;
      for (let k = 0; k < 4; k++) w |= ((data[i + k] || 0) & 255) << (8 * k);
      this.fifo[1].push(w >>> 0);
    }
    this.ep1Xfer = len;
  }
  raise(mask) {
    this.regs.set(0x50000014, ((this.regs.get(0x50000014) ?? 0) | mask) >>> 0);
    this.b.pend(67);
  }
  resetBus() { this.raise(0x800); }
  enumDone() { this.raise(0x1000); }
  run(n) {
    for (let i = 0; i < n; i++) {
      if (!this.b.runCycles(84000)) {
        if (!/ISR_TIMEOUT/.test(String(this.b.lastError))) break;
        break;
      }
    }
  }
  core() { return this.b.u32(0x20000574) >>> 0; }
  coreState() { return this.b.e.mem_read(this.core(), 0x20)[0xe]; }
  sendSetup(pkt) {
    const c = this.core();
    this.b.e.mem_write((c + 0x24) >>> 0, Uint8Array.from(pkt));
    this.regs.set(0x50000b08, ((this.regs.get(0x50000b08) ?? 0) | 8) >>> 0);
    this.pendOut |= 1 << 16;
    this.raise(0x80000);
    this.run(5);
  }
  ackIn(ep = 0) {
    const a = (0x50000908 + ep * 0x20) >>> 0;
    this.regs.set(a, ((this.regs.get(a) ?? 0) | 1) >>> 0);
    this.pendIn |= 1 << ep;
    this.raise(0x40000);
    this.run(4);
  }
  ackOut(ep = 0) {
    const a = (0x50000b08 + ep * 0x20) >>> 0;
    this.regs.set(a, ((this.regs.get(a) ?? 0) | 1) >>> 0);
    this.pendOut |= 1 << (16 + ep);
    this.raise(0x80000);
    this.run(4);
  }
  pendingBytes(ep = 0) {
    const q = this.fifo[ep], out = [];
    while (q.length) {
      const w = q.shift();
      out.push(w & 255, (w >>> 8) & 255, (w >>> 16) & 255, (w >>> 24) & 255);
    }
    return out;
  }
  ctrlIn(setup, wlen) {
    this.fifo[0] = [];
    this.sendSetup(setup);
    const out = [];
    let pending = [];
    let guard = 0;
    while (guard++ < 30) {
      this.run(2);
      pending.push(...this.pendingBytes(0));
      const state = this.coreState();
      const xfer = (this.regs.get(0x50000910) ?? 0) & 0x7f;
      if (xfer > 0 && pending.length >= xfer && state === 2) {
        out.push(...pending.splice(0, xfer));
        this.ackIn(0);
        this.run(2);
        pending.push(...this.pendingBytes(0));
        if (out.length >= wlen) break;
      } else if (state === 5) break;
    }
    if (this.coreState() === 5) this.ackOut(0);
    return out;
  }
  ctrlNoData(setup) {
    this.sendSetup(setup);
    const stt = this.coreState();
    if (stt === 4) { this.run(3); this.ackIn(0); }
    else if (stt === 5) this.ackOut(0);
  }
  // Host sends one 4-byte USB-MIDI event packet to OUT endpoint 2 through RX FIFO.
  hostOut(data) {
    const d = Array.from(data).map((x) => x & 255);
    const words = [];
    for (let i = 0; i < d.length; i += 4) {
      let w = 0;
      for (let k = 0; k < 4; k++) w |= ((d[i + k] || 0) & 255) << (8 * k);
      words.push(w >>> 0);
    }
    const status = (((2 << 17) | (d.length << 4) | 2) >>> 0); // pktst=OUT data, ep2
    this.rxQ.push({ status, words, pos: 0 });
    this.regs.set(0x50000014, ((this.regs.get(0x50000014) ?? 0) | 0x10) >>> 0); // RXFLVL
    this.b.pend(67);
    this.run(3);
    // OUT endpoint 2 transfer complete -> class callback pushes data into MIDI ring.
    this.regs.set(0x50000b48, ((this.regs.get(0x50000b48) ?? 0) | 1) >>> 0);
    this.pendOut |= 1 << 18;
    this.raise(0x80000);
    this.run(3);
    this.run(3); // main loop drains the class ring
  }
  // Host reads queued IN endpoint 1 FIFO bytes in up to 64-byte packets. After
  // each chunk, re-raise TXFEMP if EMPMSK is still set; XFRC only on the last.
  hostPoll() {
    if (!this.hostAuto || !this.fifo[1].length || this.ep1Xfer <= 0) return;
    const words = this.fifo[1];
    const avail = words.length * 4;
    const chunk = Math.min(64, this.ep1Xfer, avail);
    if (chunk <= 0) return;
    const nw = (chunk + 3) >> 2;
    if (words.length < nw) return;
    const ws = words.splice(0, nw);
    for (let i = 0; i < chunk; i++) {
      this.b.usbTx.push((ws[i >> 2] >>> (8 * (i & 3))) & 255);
    }
    this.ep1Xfer -= chunk;
    if (this.ep1Xfer <= 0) {
      const a = 0x50000928; // DIEPINT1 XFRC -> class callback clears busy flag
      this.regs.set(a, ((this.regs.get(a) ?? 0) | 1) >>> 0);
      this.pendIn |= 1 << 1;
      this.raise(0x40000);
    }
  }
}

export class TD3Board {
  constructor(ucModule) {
    this.uc = ucModule;
    this.e = null;
    this.debug = false;
    this.log = () => {};
    this.lastError = null;
    this.insnTotal = 0;
    this.resetState();
  }

  resetState() {
    this.rcc = { cr: 0x83, cfgr: 0, regs: {} };
    this.fmc = { obstat: 2, regs: {} };
    this.timers = {};
    for (const b of Object.keys(TIMER_BASES)) this.timers[b] = this.newTimer();
    this.systick = { ctlr: 0, rvr: 0x9fff, cvr: 0, acc: 0, countflag: false };
    this.adc = { stat: 0, ctl0: 0, ctl1: 0, sampt0: 0, sampt1: 0, rsq0: 0, rsq1: 0, rsq2: 0, isq: 0, rdata: 0, convIdx: 0 };
    this.adcChannels = [0x100, 0x800, 0xf00]; // ADC_IN0=TEMPO, IN1=TRACK/GROUP switch, IN2=MODE switch
    this.adcAcc = 0;
    this.dma = { intf: 0, ch: [0, 1, 2, 3, 4, 5, 6].map(() => ({ ctl: 0, cnt: 0, paddr: 0, maddr: 0, rem: 0 })) };
    this.usart0 = { stat: 0, data: 0, baud: 0, ctl0: 0, ctl1: 0, ctl2: 0, gp: 0 };
    this.usb = new Map();
    this.usbTx = [];
    this.exti = { regs: {} };
    this.gpio = GPIO_BASES.map(() => ({ ctl: 0, omode: 0, ospd0: 0x0, ospd1: 0, pud: 0, octl: 0, lock: 0, afsel0: 0, afsel1: 0, extIn: 0xffffffff }));
    this.eeprom = new Uint8Array(65536).fill(0xff);
    this.i2c = { scl: 1, sdaM: 1, line: 1, phase: 'idle', bit: 0, byte: 0, pull: false, txByte: 0, memAddr: 0, nextKind: 'addr', kind: 'addr', addrMatch: false };
    this.vtor = 0;
    this.pending = [];
    this.inIrq = false;
    this.irqLog = [];
    this.timerLog = [];
    this.pinState = 0; // GPIOB output latch view for hooks/UI
    // Key matrix: 24 keys scanned as 8 rows x 3 columns. Row counter is an external
    // 8-step counter clocked by PA6 (GPIOA BOP/BC bit 0x40); columns are PB0..PB2.
    this.scanBlock = 7;
    this.keys = new Uint8Array(24);
    this.blockColToId = [
      0, 2, 23,
      1, 22, 21,
      3, 20, 19,
      4, 14, 18,
      6, 12, 17,
      8, 10, 16,
      9, 7, 15,
      11, 5, 13,
    ];
    this.idToBlockCol = [];
    this.blockColToId.forEach((id, i) => { this.idToBlockCol[id] = [Math.floor(i / 3), i % 3]; });
    this.midiTx = [];
    this.midiRxBase = 0;
    this.midiRxLen = 0;
    this.ledShift = 0; this.ledShiftCnt = 0; this.ledWord = 0x4b;
    this.scratch = new Uint8Array(4);
    this.scratchDV = new DataView(this.scratch.buffer);
  }

  newTimer() {
    return { ctl0: 0, ctl1: 0, smcfg: 0, dmainten: 0, intf: 0, cnt: 0, psc: 0, car: 0, crep: 0, chctl0: 0, chctl1: 0, chctl2: 0, chcv: [0, 0, 0, 0], acc: 0 };
  }

  // ---------- memory helpers ----------
  u32(addr) {
    const b = this.e.mem_read(addr >>> 0, 4);
    return (b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24)) >>> 0;
  }
  w32(addr, v) {
    const s = this.scratch, dv = this.scratchDV;
    dv.setUint32(0, v >>> 0, true);
    this.e.mem_write(addr >>> 0, s.subarray(0, 4));
  }
  wBytes(addr, bytes) { this.e.mem_write(addr >>> 0, bytes); }

  // ---------- setup ----------
  init(image, opts = {}) {
    const uc = this.uc;
    this.log = opts.log || (() => {});
    this.debug = !!opts.debug;
    if (this.e) { try { this.e.close(); } catch (_) {} }
    const e = this.e = new uc.Unicorn(uc.ARCH_ARM, uc.MODE_THUMB | uc.MODE_MCLASS);
    this.resetState();
    if (opts.eeprom) this.eeprom.set(opts.eeprom);

    const map = (base, size) => { const b = base >>> 0; const end = ((base + size + 0xfff) & ~0xfff) >>> 0; e.mem_map(b, end - b, uc.PROT_ALL); };
    e.mem_map(0x08000000, 0x10000, uc.PROT_ALL);
    e.mem_write(BASE, image);
    map(0x20000000, 0x8000);
    map(0x40000000, 0x30000);
    map(0x48000000, 0x2000);
    map(0xE0000000, 0x100000);
    map(0x1FFFF000, 0x1000);
    map(0x50000000, 0x20000);
    // option bytes: read-protection level 1 already set (SPC=0xBB), USER=0xFF, WP=all
    const ob = new Uint8Array(16); ob[0] = 0xbb; ob[2] = 0xff; ob.fill(0xff, 8); e.mem_write(0x1ffff800, ob);
    // initial RCC: HSI on, ready handled in read hook; CFGR=0
    this.rcc.cr = 0x83; this.rcc.cfgr = 0;
    this.w32(0x40021000, 0x83);
    this.w32(0x40021004, 0);
    this.w32(0x4002201c, 2);

    // hooks: MMIO read/write
    // 0x40000000-0x5FFFFFFF covers peripherals, GPIO (0x48000000) and USB (0x50000000)
    e.hook_add(uc.HOOK_MEM_READ, (h, t, a0, sz) => this.onRead(Number(a0), Number(sz)), null, 0x40000000, 0x5FFFFFFF);
    e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a0, sz, v) => this.onWrite(Number(a0), Number(sz), Number(v)), null, 0x40000000, 0x5FFFFFFF);
    e.hook_add(uc.HOOK_MEM_READ, (h, t, a0, sz) => this.onReadPpb(Number(a0), Number(sz)), null, 0xE000E000, 0xE000EFFF);
    e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a0, sz, v) => this.onWritePpb(Number(a0), Number(sz), Number(v)), null, 0xE000E000, 0xE000EFFF);
    e.hook_add(uc.HOOK_MEM_READ, (h, t, a0, sz) => this.onRead(Number(a0), Number(sz)), null, 0x1FFFF000, 0x1FFFFFFF);
    e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a0, sz, v) => this.onWrite(Number(a0), Number(sz), Number(v)), null, 0x1FFFF000, 0x1FFFFFFF);
    // tolerate (and report) unmapped accesses
    for (const hk of [uc.HOOK_MEM_READ_UNMAPPED, uc.HOOK_MEM_WRITE_UNMAPPED, uc.HOOK_MEM_FETCH_UNMAPPED]) {
      e.hook_add(hk, (h, t, a0) => { this.lastError = 'unmapped ' + Number(a0).toString(16); if (this.debug) this.log('UNMAPPED ' + Number(a0).toString(16)); return false; }, null, 1, 0);
    }

    // reset vector
    const sp = this.u32(BASE), rv = this.u32(BASE + 4);
    e.reg_write_i32(uc.ARM_REG_SP, sp);
    e.reg_write_i32(uc.ARM_REG_XPSR, 0x01000000);
    this.pcv = (rv | 1) >>> 0;
    this.vtor = BASE; // the stock loader enters the app with VTOR already pointing at the app's vectors
    this.insnTotal = 0;
    this.pending = []; this.inIrq = false;
    return { sp, reset: rv };
  }

  // ---------- MMIO dispatch ----------
  onRead(addr, size) {
    let v;
    try { v = this.readReg(addr, size); } catch (err) { if (this.debug) this.log('readReg err ' + err); v = 0; }
    if (v !== undefined && v !== null) this.writeReadValue(addr, size, v >>> 0);
  }
  writeReadValue(addr, size, v) {
    const s = this.scratch, dv = this.scratchDV;
    v = (v >>> (8 * (addr & 3))) >>> 0;
    dv.setUint32(0, v, true);
    this.e.mem_write(addr >>> 0, s.subarray(0, size));
  }
  onWrite(addr, size, value) {
    try { this.writeReg(addr, size, value >>> 0); } catch (err) { if (this.debug) this.log('writeReg err ' + err); }
  }

  regBase(addr) { return addr & ~3; }
  rwState(map, off, write, value) { if (write) { map[off] = value >>> 0; return undefined; } return map[off]; }

  readReg(addr, size) {
    // GPIO
    if (addr >= 0x48000000 && addr < 0x48001800) return this.gpioRead(addr);
    if (addr >= 0x1ffff800 && addr < 0x1ffff820) return this.u32(addr & ~3);
    const wa = addr & ~3;
    // RCC
    if (wa >= 0x40021000 && wa < 0x40021400) return this.rccRead(wa);
    // FMC
    if (wa >= 0x40022000 && wa < 0x40022400) return this.fmcRead(wa);
    // DMA
    if (wa >= 0x40020000 && wa < 0x40020400) return this.dmaRead(wa);
    // EXTI
    if (wa >= 0x40010400 && wa < 0x40010800) return this.exti.regs[wa] || 0;
    // ADC
    if (wa >= 0x40012400 && wa < 0x40012800) return this.adcRead(wa);
    // USART0
    if (wa >= 0x40013800 && wa < 0x40013c00) return this.usartRead(wa);
    // timers
    const tb = wa & ~0x3ff;
    if (TIMER_BASES[tb]) return this.timerRead(tb, wa - tb);
    // USB
    if (wa >= 0x50000000 && wa < 0x50020000) return this.usbRead(wa);
    return 0;
  }

  writeReg(addr, size, value) {
    if (addr >= 0x48000000 && addr < 0x48001800) return this.gpioWrite(addr, value);
    const wa = addr & ~3;
    if (wa >= 0x40021000 && wa < 0x40021400) return this.rccWrite(wa, value);
    if (wa >= 0x40022000 && wa < 0x40022400) return this.fmcWrite(wa, value);
    if (wa >= 0x40020000 && wa < 0x40020400) return this.dmaWrite(wa, value);
    if (wa >= 0x40010400 && wa < 0x40010800) {
      if ((wa & 0x3ff) === 0x14) this.exti.regs[wa] = ((this.exti.regs[wa] || 0) & ~value) >>> 0;
      else this.exti.regs[wa] = value;
      return;
    }
    if (wa >= 0x40012400 && wa < 0x40012800) return this.adcWrite(wa, value);
    if (wa >= 0x40013800 && wa < 0x40013c00) return this.usartWrite(wa, value);
    const tb = wa & ~0x3ff;
    if (TIMER_BASES[tb]) return this.timerWrite(tb, wa - tb, value);
    if (wa >= 0x50000000 && wa < 0x50020000) return this.usbWrite(wa, value);
  }

  // ---------- RCC ----------
  rccRead(wa) {
    if (wa === 0x40021000) {
      const cr = this.rcc.cr;
      let v = cr;
      if (cr & 1) v |= 2;               // HSIRDY
      if (cr & 0x10000) v |= 0x20000;   // HSERDY
      if (cr & 0x1000000) v |= 0x2000000; // PLLRDY
      return v >>> 0;
    }
    if (wa === 0x40021004) {
      const cf = this.rcc.cfgr;
      return ((cf & ~0xc) | ((cf & 3) << 2)) >>> 0; // SWS mirrors SW
    }
    return this.rcc.regs[wa] || 0;
  }
  rccWrite(wa, v) {
    if (wa === 0x40021000) this.rcc.cr = v;
    else if (wa === 0x40021004) this.rcc.cfgr = v;
    else this.rcc.regs[wa] = v;
  }

  // ---------- FMC ----------
  fmcRead(wa) {
    if (wa === 0x4002201c) return 2; // OBSTAT: protection level 1, no errors
    if (wa === 0x4002200c) return 0; // STAT: not busy
    return this.fmc.regs[wa] || 0;
  }
  fmcWrite(wa, v) { this.fmc.regs[wa] = v; }

  // ---------- GPIO ----------
  gpioPort(addr) {
    const off = (addr - 0x48000000) >>> 10;
    const base = 0x48000000 + (off << 10);
    const i = GPIO_BASES.indexOf(base);
    return i < 0 ? null : { i, reg: addr - base };
  }
  // TRIG sync input on PA10: update pin level and raise EXTI line 10 (IRQ 7) on enabled edges.
  trigInput(level) {
    const g = this.gpio[0], bit = 0x400;
    const prev = (g.extIn >>> 10) & 1;
    if (level) g.extIn = (g.extIn | bit) >>> 0;
    else g.extIn = (g.extIn & ~bit) >>> 0;
    if (prev === (level ? 1 : 0)) return;
    const inten = this.exti.regs[0x40010400] || 0;
    const rise = this.exti.regs[0x40010408] || 0;
    const fall = this.exti.regs[0x4001040c] || 0;
    if ((inten & bit) && ((level ? rise : fall) & bit)) {
      this.exti.regs[0x40010414] = ((this.exti.regs[0x40010414] || 0) | bit) >>> 0;
      this.pend(7);
    }
  }
  // TIMER2 CH0 input capture: rising clock edge on TRIG clock channel captures CNT into CHCV0.
  trigClockEdge() {
    const t = this.timers[0x40000400];
    if (!t) return;
    const cnt = Math.floor(t.acc / (t.psc + 1)) & 0xffff;
    t.chcv[0] = cnt >>> 0;
    t.intf |= 2;
    if (t.dmainten & 2) this.pend(16);
  }
  gpioRead(addr) {
    const p = this.gpioPort(addr); if (!p) return 0;
    const g = this.gpio[p.i]; const r = p.reg & ~3;
    if (r === 0x10) return this.gpioIstat(p.i) >>> 0;
    if (r === 0x14) return g.octl >>> 0;
    if (r === 0x00) return g.ctl >>> 0;
    if (r === 0x04) return g.omode >>> 0;
    if (r === 0x08) return g.ospd0 >>> 0;
    if (r === 0x0c) return g.pud >>> 0;
    if (r === 0x18) return g.octl >>> 0; // BOP reads as OCTL
    if (r === 0x28) return g.octl >>> 0;
    if (r === 0x20) return g.afsel0 >>> 0;
    if (r === 0x24) return g.afsel1 >>> 0;
    if (r === 0x1c) return g.lock >>> 0;
    if (r === 0x3c) return g.ospd1 >>> 0;
    return 0;
  }
  gpioWrite(addr, v) {
    const p = this.gpioPort(addr); if (!p) return;
    const g = this.gpio[p.i]; const r = p.reg & ~3;
    const oldA = p.i === 0 ? g.octl : 0;
    const oldB = p.i === 1 ? g.octl : 0;
    if (r === 0x18) { g.octl = (g.octl | v) >>> 0; this.gpioChanged(p.i); }
    else if (r === 0x28) { g.octl = (g.octl & ~v) >>> 0; this.gpioChanged(p.i); }
    else if (r === 0x14) { g.octl = v >>> 0; this.gpioChanged(p.i); }
    else if (r === 0x2c) { g.octl = (g.octl ^ v) >>> 0; this.gpioChanged(p.i); }
    else if (r === 0x1c) { g.lock = v >>> 0; }
    else if (r === 0x00) { g.ctl = v >>> 0; this.gpioChanged(p.i); }
    else if (r === 0x04) { g.omode = v >>> 0; }
    else if (r === 0x08) { g.ospd0 = v >>> 0; }
    else if (r === 0x0c) { g.pud = v >>> 0; }
    else if (r === 0x20) { g.afsel0 = v >>> 0; }
    else if (r === 0x24) { g.afsel1 = v >>> 0; }
    else if (r === 0x3c) { g.ospd1 = v >>> 0; }
    // ISTAT is read-only
    // PA6 rising edge clocks the external 8-step key-row counter
    if (p.i === 0 && !(oldA & 0x40) && (g.octl & 0x40)) this.scanBlock = (this.scanBlock + 1) & 7;
    // LED shift register: PB14 data, PB12 clock (rising edge shifts), PB13 latch
    if (p.i === 1) {
      if (!(oldB & 0x1000) && (g.octl & 0x1000)) {
        if (this.ledShiftCnt < 32) this.ledShift = ((this.ledShift >>> 1) | (((this.octl14 = (g.octl >>> 14) & 1)) << 31)) >>> 0;
        this.ledShiftCnt++;
      } else if (!(oldB & 0x2000) && (g.octl & 0x2000)) {
        // latch: LSB was shifted in first → reverse the accumulated bits
        let w = 0, n = Math.min(this.ledShiftCnt, 32);
        for (let i = 0; i < n; i++) w = ((w << 1) | ((this.ledShift >>> (31 - i)) & 1)) >>> 0;
        this.ledWord = w >>> 0;
        this.ledShift = 0; this.ledShiftCnt = 0;
      }
    }
  }
  gpioIstat(i) {
    const g = this.gpio[i];
    let outMask = 0;
    for (let pin = 0; pin < 16; pin++) if (((g.ctl >> (pin * 2)) & 3) === 1) outMask |= (1 << pin);
    let v = (g.octl & outMask) | (~outMask & (g.extIn >>> 0));
    if (i === 1) {
      // GPIOB pins 10 (SCL) / 11 (SDA): bit-banged I2C bus
      const scl = (outMask & 0x400) ? ((g.octl >> 10) & 1) : 1;
      const sdaM = (outMask & 0x800) ? ((g.octl >> 11) & 1) : 1;
      const sda = (sdaM && !this.i2c.pull) ? 1 : 0;
      v = (v & ~0x0c00) | (scl ? 0x400 : 0) | (sda ? 0x800 : 0);
      // Key matrix columns: PB0..PB2, active low, for the currently scanned row block
      const b = this.scanBlock;
      for (let c = 0; c < 3; c++) {
        const id = this.blockColToId[b * 3 + c];
        if (this.keys[id]) v &= ~(1 << c); else v |= (1 << c);
      }
    }
    return v >>> 0;
  }
  setKey(id, down) { this.keys[id] = down ? 1 : 0; }
  releaseAllKeys() { this.keys.fill(0); }
  gpioChanged(i) {
    if (i !== 1) return;
    const g = this.gpio[1];
    const sclOut = ((g.ctl >> 20) & 3) === 1;
    const sdaOut = ((g.ctl >> 22) & 3) === 1;
    const scl = sclOut ? ((g.octl >> 10) & 1) : 1;
    const sdaM = sdaOut ? ((g.octl >> 11) & 1) : 1;
    const line = (sdaM && !this.i2c.pull) ? 1 : 0;
    const c = this.i2c;
    const prevScl = c.scl, prevLine = c.line;
    c.sdaM = sdaM; c.line = line;
    // START/STOP: edge on the *bus* SDA line while SCL is high
    if (scl === 1 && prevScl === 1 && line !== prevLine) {
      if (prevLine === 1 && line === 0) this.i2cStart(); else if (prevLine === 0 && line === 1) this.i2cStop();
      c.scl = scl;
      return;
    }
    if (scl !== prevScl) { c.scl = scl; this.i2cClock(scl, sdaM); }
  }
  i2cStart() {
    const c = this.i2c; c.phase = 'rx'; c.bit = 0; c.byte = 0; c.pull = false; c.kind = 'addr'; c.nextKind = 'addr';
  }
  i2cStop() { const c = this.i2c; c.phase = 'idle'; c.pull = false; }
  i2cHandleRxByte(byte) {
    const c = this.i2c; c.byte = byte;
    let ack = true;
    if (c.kind === 'addr') {
      if ((byte >> 1) === 0x50) {
        c.addrMatch = true;
        if (byte & 1) { // read
          c.txByte = this.eeprom[c.memAddr & 0xffff];
          c.nextPhase = 'tx';
        } else { c.nextKind = 'addrhi'; c.nextPhase = 'rx'; }
      } else { ack = false; c.nextPhase = 'idle'; }
    } else if (c.kind === 'addrhi') { c.memAddr = ((byte << 8) | (c.memAddr & 0xff)) & 0xffff; c.nextKind = 'addrlo'; c.nextPhase = 'rx'; }
    else if (c.kind === 'addrlo') { c.memAddr = ((c.memAddr & 0xff00) | byte) & 0xffff; c.nextKind = 'data'; c.nextPhase = 'rx'; }
    else if (c.kind === 'data') { this.eeprom[c.memAddr & 0xffff] = byte; c.memAddr = (c.memAddr + 1) & 0xffff; c.nextKind = 'data'; c.nextPhase = 'rx'; }
    c.ackOk = ack;
  }
  i2cClock(scl, sdaM) {
    const c = this.i2c;
    if (scl) { // rising edge
      if (c.phase === 'rx') {
        c.byte = ((c.byte << 1) | (sdaM ? 1 : 0)) & 0xff;
        c.bit++;
        if (c.bit === 8) {
          this.i2cHandleRxByte(c.byte);
          c.bit = 0;
          if (c.ackOk) { c.phase = 'ack_wait'; c.pull = true; }
          else { c.phase = 'idle'; c.pull = false; }
        }
      } else if (c.phase === 'ack_wait') {
        // 9th clock: master samples our ACK (SDA held low)
        c.phase = 'ack_done';
        c.pull = true;
      } else if (c.phase === 'ack_done') {
        c.pull = true;
      } else if (c.phase === 'tx') {
        c.bit++;
        if (c.bit === 8) c.phase = 'ack_tx_wait'; // keep driving last bit during this clock
      } else if (c.phase === 'ack_tx') {
        if (sdaM === 0) { // master ACK: send next byte
          c.memAddr = (c.memAddr + 1) & 0xffff;
          c.txByte = this.eeprom[c.memAddr & 0xffff];
          c.phase = 'tx'; c.bit = 0;
        } else { c.phase = 'idle'; c.pull = false; }
      }
    } else { // falling edge
      if (c.phase === 'ack_done') {
        c.phase = c.nextPhase || 'idle'; c.bit = 0; c.byte = 0; c.pull = false;
        if (c.phase === 'rx') c.kind = c.nextKind;
        else if (c.phase === 'tx') c.pull = (((c.txByte >> 7) & 1) === 0);
      } else if (c.phase === 'ack_tx_wait') {
        c.pull = false; c.phase = 'ack_tx';
      } else if (c.phase === 'tx') {
        c.pull = (((c.txByte >> (7 - c.bit)) & 1) === 0);
      }
    }
  }

  // ---------- timers ----------
  timerRead(base, off) {
    const t = this.timers[base];
    if (off === 0x10) return t.intf >>> 0;
    if (off === 0x00) return t.ctl0 >>> 0;
    if (off === 0x04) return t.ctl1 >>> 0;
    if (off === 0x0c) return t.dmainten >>> 0;
    if (off === 0x24) return t.cnt >>> 0;
    if (off === 0x28) return t.psc >>> 0;
    if (off === 0x2c) return t.car >>> 0;
    if (off === 0x30) return t.crep >>> 0;
    if (off === 0x18) return t.chctl0 >>> 0;
    if (off === 0x1c) return t.chctl1 >>> 0;
    if (off === 0x20) return t.chctl2 >>> 0;
    if (off >= 0x34 && off <= 0x40) return t.chcv[(off - 0x34) >> 2] >>> 0;
    return 0;
  }
  timerWrite(base, off, v) {
    const t = this.timers[base];
    if (off === 0x00) t.ctl0 = v >>> 0;
    else if (off === 0x04) t.ctl1 = v >>> 0;
    else if (off === 0x08) t.smcfg = v >>> 0;
    else if (off === 0x0c) t.dmainten = v >>> 0;
    else if (off === 0x10) t.intf = (t.intf & v) >>> 0; // rc_w0
    else if (off === 0x14) { // SWEVG
      if (v & 1) {
        t.cnt = 0; t.acc = 0;
        t.intf |= 1;
        if (t.dmainten & 1) this.pend(TIMER_BASES[base].irq);
      }
    }
    else if (off === 0x24) t.cnt = v >>> 0;
    else if (off === 0x28) t.psc = v >>> 0;
    else if (off === 0x2c) t.car = v >>> 0;
    else if (off === 0x30) t.crep = v >>> 0;
    else if (off === 0x18) t.chctl0 = v >>> 0;
    else if (off === 0x1c) t.chctl1 = v >>> 0;
    else if (off === 0x20) t.chctl2 = v >>> 0;
    else if (off >= 0x34 && off <= 0x40) t.chcv[(off - 0x34) >> 2] = v >>> 0;
  }
  advanceTimers(cycles) {
    // SysTick
    const s = this.systick;
    if (s.ctlr & 1) {
      s.acc += cycles;
      const period = (s.rvr & 0xffffff) + 1;
      while (s.acc >= period) {
        s.acc -= period;
        s.countflag = true;
        if (s.ctlr & 2) this.pend(15);
      }
    }
    // hardware timers
    for (const base of Object.keys(TIMER_BASES)) {
      const t = this.timers[base];
      if (!(t.ctl0 & 1)) continue; // CEN
      t.acc += cycles;
      const period = (t.psc + 1) * (t.car + 1);
      if (period <= 0) continue;
      if (t.acc >= period) {
        t.acc %= period;
        t.intf |= 1;
        if (t.dmainten & 1) this.pend(TIMER_BASES[base].irq);
      }
    }
    // ADC continuous/scan mode: conversions run in the background and feed DMA ch0
    const a = this.adc;
    if ((a.ctl1 & 3) === 3) {
      this.adcAcc += cycles;
      while (this.adcAcc >= 4000) { this.adcAcc -= 4000; this.adcConvert(); }
    }
  }

  // ---------- ADC ----------
  adcRead(wa) {
    const a = this.adc;
    const off = wa - 0x40012400;
    if (off === 0x00) return a.stat >>> 0;
    if (off === 0x04) return a.ctl0 >>> 0;
    if (off === 0x08) return a.ctl1 >>> 0;
    if (off === 0x0c) return a.sampt0 >>> 0;
    if (off === 0x10) return a.sampt1 >>> 0;
    if (off === 0x2c) return a.rsq0 >>> 0;
    if (off === 0x30) return a.rsq1 >>> 0;
    if (off === 0x34) return a.rsq2 >>> 0;
    if (off === 0x38) return a.isq >>> 0;
    if (off === 0x4c) { a.stat &= ~2; return a.rdata >>> 0; }
    return 0;
  }
  adcWrite(wa, v) {
    const a = this.adc;
    const off = wa - 0x40012400;
    if (off === 0x00) { a.stat = (a.stat & v & 0xff) >>> 0; return; } // rc_w0
    if (off === 0x04) { a.ctl0 = v >>> 0; return; }
    if (off === 0x08) {
      // hardware clears calibration + start bits
      let val = v & ~(0x4 | 0x8 | 0x400000) >>> 0;
      // starting a regular conversion on SWRCST
      if (v & 0x400000) this.adcConvert();
      if (v & 0x2) { /* continuous: conversion continues in background */ }
      a.ctl1 = val >>> 0;
      return;
    }
    if (off === 0x0c) { a.sampt0 = v >>> 0; return; }
    if (off === 0x10) { a.sampt1 = v >>> 0; return; }
    if (off === 0x2c) { a.rsq0 = v >>> 0; return; }
    if (off === 0x30) { a.rsq1 = v >>> 0; return; }
    if (off === 0x34) { a.rsq2 = v >>> 0; return; }
    if (off === 0x38) { a.isq = v >>> 0; return; }
  }
  adcSequence() {
    const a = this.adc;
    const rl = ((a.rsq0 >> 20) & 0xf) + 1;
    const regs = [a.rsq2, a.rsq1, a.rsq0];
    // RSQ0..RSQ15: lowest field of RSQ2 (offset 0x34) is first conversion
    const seq = [];
    const words = [a.rsq2, a.rsq1, a.rsq0]; // RSQ0..5, 6..11, 12..15
    for (let i = 0; i < 16; i++) {
      const w = words[Math.floor(i / 6)];
      seq.push((w >> ((i % 6) * 5)) & 0x1f);
    }
    return seq.slice(0, Math.min(rl, 16));
  }
  adcConvert() {
    const a = this.adc;
    const seq = this.adcSequence();
    if (!seq.length) return;
    const ch = seq[a.convIdx % seq.length];
    a.convIdx++;
    const val = (this.adcChannels[ch] ?? 0x800) & 0xfff;
    a.rdata = val;
    a.stat |= 2 | 0x10; // EOC | STRC
    // DMA ch0 peripheral = ADC_RDATA -> memory buffer (continuous in scan mode)
    const ch0 = this.dma.ch[0];
    if ((ch0.ctl & 1) && ch0.paddr === 0x4001244c && ch0.rem > 0) {
      const mw = (ch0.ctl >> 12) & 3;
      if (mw === 1 && (ch0.maddr & 1) === 0) {
        this.scratch[0] = val & 0xff; this.scratch[1] = (val >> 8) & 0xff;
        this.e.mem_write(ch0.maddr >>> 0, this.scratch.subarray(0, 2));
        ch0.maddr += 2;
      } else { this.w32(ch0.maddr & ~3, val); ch0.maddr += 4; }
      ch0.rem--;
      if (ch0.rem === 0) {
        this.dma.intf |= (1 << 1); // FTFIF0
        if (ch0.ctl & 2) this.pend(null, 'dma0');
        if (ch0.ctl & (1 << 5)) { // circular: reload counter and restart at buffer base
          ch0.rem = ch0.cnt;
          ch0.maddr = (ch0.maddr - 2 * ch0.cnt) >>> 0;
        } else ch0.ctl &= ~1;
      }
    }
  }

  // ---------- DIN MIDI IN (USART0 RX -> DMA channel 2 circular buffer) ----------
  // Firmware FUN_08009a94 configures DMA ch2 with paddr=0x40013824 (USART0 DATA),
  // maddr=0x20000F80, 300-byte circular ring. FUN_08009d80 drains it by comparing
  // 300 - DMA_CH2CNT against the software read index. Feed bytes here to simulate
  // received DIN MIDI; they land in the ring and the next firmware main-loop pass
  // parses them through FUN_08009b00 -> FUN_080061f0.
  midiRx(data) {
    const bytes = (typeof data === 'number') ? [data] : data;
    if (!bytes || !this.dma || !this.dma.ch) return;
    const ch = this.dma.ch.find((c) => c && c.paddr === 0x40013824) || this.dma.ch[2];
    if (!ch || !(ch.ctl & 1)) return;
    if (!this.midiRxBase || !this.midiRxLen) {
      this.midiRxLen = ch.cnt || 300;
      this.midiRxBase = ch.maddr >>> 0;
    }
    const base = this.midiRxBase >>> 0;
    const len = this.midiRxLen;
    for (const b of bytes) {
      const byte = b & 0xff;
      this.scratch[0] = byte;
      this.e.mem_write(ch.maddr >>> 0, this.scratch.subarray(0, 1));
      this.usart0.data = byte;
      ch.maddr = (ch.maddr + 1) >>> 0;
      let rem = ((ch.rem ?? len) - 1);
      if (rem <= 0) { rem = len; ch.maddr = base; }
      ch.rem = rem;
      ch.cnt = rem; // guest-visible DMA_CH2CNT
    }
  }

  // ---------- DMA ----------
  dmaChBase(off) { return 0x08 + 0x14 * Math.floor((off - 0x08) / 0x14); }
  dmaRead(wa) {
    const off = wa - 0x40020000;
    if (off === 0x00) return this.dma.intf >>> 0;
    for (let i = 0; i < 7; i++) {
      const b = 0x08 + 0x14 * i;
      if (off === b) return this.dma.ch[i].ctl >>> 0;
      if (off === b + 4) return this.dma.ch[i].cnt >>> 0;
      if (off === b + 8) return this.dma.ch[i].paddr >>> 0;
      if (off === b + 12) return this.dma.ch[i].maddr >>> 0;
    }
    return 0;
  }
  dmaWrite(wa, v) {
    const off = wa - 0x40020000;
    if (off === 0x04) { this.dma.intf &= ~v; return; } // INTC: write 1 to clear
    if (off === 0x00) return;
    for (let i = 0; i < 7; i++) {
      const b = 0x08 + 0x14 * i;
      const c = this.dma.ch[i];
      if (off === b) {
        const was = c.ctl & 1;
        c.ctl = v >>> 0;
        if (!was && (c.ctl & 1)) { // enable: load counter
          c.rem = c.cnt;
          if (c.paddr === 0x4001244c) this.dmaAdcStart = c.maddr >>> 0;
          if (c.paddr === 0x40013824) this.dmaMidiRxStart = c.maddr >>> 0;
        }
      } else if (off === b + 4) c.cnt = v & 0xffff;
      else if (off === b + 8) c.paddr = v >>> 0;
      else if (off === b + 12) c.maddr = v >>> 0;
    }
  }

  // ---------- USART0 (GD32F3x0 layout: STAT0 @ 0x1C, STAT1 @ 0x20, DATA @ 0x04) ----------
  usartRead(wa) {
    const off = wa - 0x40013800;
    if (off === 0x1c) return (this.usart0.stat | 0xc0) >>> 0; // STAT0: TBE(7) | TC(6)
    if (off === 0x20) return this.usart0.stat1 ? this.usart0.stat1 >>> 0 : 0; // STAT1
    if (off === 0x00) return (this.usart0.stat | 0xc0) >>> 0; // legacy alias
    if (off === 0x04 || off === 0x28) return this.usart0.data >>> 0;
    if (off === 0x08) return this.usart0.baud >>> 0;
    if (off === 0x0c) return this.usart0.ctl0 >>> 0;
    if (off === 0x10) return this.usart0.ctl1 >>> 0;
    if (off === 0x14) return this.usart0.ctl2 >>> 0;
    if (off === 0x18) return this.usart0.gp >>> 0;
    return 0;
  }
  usartWrite(wa, v) {
    const off = wa - 0x40013800;
    if (off === 0x1c || off === 0x00) { this.usart0.stat = (this.usart0.stat & v) | 0; return; }
    if (off === 0x20) { this.usart0.stat1 = v >>> 0; return; }
    if (off === 0x04 || off === 0x28) {
      this.usart0.data = v & 0x1ff;
      if (this.midiTx && this.midiTx.length < 2048) this.midiTx.push(v & 0xff);
      return;
    }
    if (off === 0x08) { this.usart0.baud = v >>> 0; return; }
    if (off === 0x0c) { this.usart0.ctl0 = v >>> 0; return; }
    if (off === 0x10) { this.usart0.ctl1 = v >>> 0; return; }
    if (off === 0x14) { this.usart0.ctl2 = v >>> 0; return; }
    if (off === 0x18) { this.usart0.gp = v >>> 0; return; }
  }

  // ---------- USB MIDI boundary helpers ----------
  // Mark the firmware's USB device state as configured (host enumerated) so the
  // USB MIDI class code will transmit replies. Endpoint hardware is not modelled.
  usbAttach() {
    const core = this.u32(0x20000574) >>> 0;
    if (core) this.e.mem_write((core + 0xd) >>> 0, new Uint8Array([3]));
  }

  // ---------- USB DWC2-style device controller + host enumeration ----------
  // Installed by usbEnumerate(); drives the stock USB ISR/stack through reset,
  // ENUMDONE and EP0 control transfers using real setup/interrupt paths.
  usbEnumerate() {
    if (!this.usbDev) this.usbDev = new UsbDeviceController(this);
    const d = this.usbDev;
    const push = (arr) => { for (const x of arr) this.usbTx.push(x & 0xff); };
    d.resetBus(); d.run(5);
    d.enumDone(); d.run(10);
    const req = (setup, wlen) => push(d.ctrlIn(setup, wlen));
    req([0x80, 0x06, 0x00, 0x01, 0x00, 0x00, 18, 0x00], 18);
    req([0x80, 0x06, 0x00, 0x02, 0x00, 0x00, 9, 0x00], 9);
    req([0x80, 0x06, 0x00, 0x02, 0x00, 0x00, 0x65, 0x00], 0x65);
    req([0x80, 0x06, 0x00, 0x03, 0x09, 0x04, 4, 0x00], 4);
    req([0x80, 0x06, 0x01, 0x03, 0x09, 0x04, 0x80, 0x00], 0x80);
    req([0x80, 0x06, 0x02, 0x03, 0x09, 0x04, 0x80, 0x00], 0x80);
    req([0x80, 0x06, 0x03, 0x03, 0x09, 0x04, 0x80, 0x00], 0x80);
    d.ctrlNoData([0x00, 0x05, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00]);
    d.ctrlNoData([0x00, 0x09, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00]);
    req([0x80, 0x08, 0x00, 0x00, 0x00, 0x00, 1, 0x00], 1);
    d.hostAuto = true;
  }
  usbHostOut(pkt) { if (this.usbDev) this.usbDev.hostOut(pkt); }
  usbControl(setup) {
    if (!this.usbDev) return;
    const s = Array.from(setup).map((x) => x & 255);
    const bm = s[0], wlen = (s[6] || 0) | ((s[7] || 0) << 8);
    if ((bm & 0x80) && wlen > 0) {
      const data = this.usbDev.ctrlIn(s, wlen);
      for (const x of data) this.usbTx.push(x & 0xff);
    } else {
      this.usbDev.ctrlNoData(s);
    }
  }

  // Feed USB-MIDI 4-byte event packets into the firmware's class RX ring
  // (ring 0x20000724, 1024 bytes; read/write indices u32 at 0x20000324/0x20000328).
  usbMidiRx(bytes) {
    if (!bytes || !bytes.length) return;
    const head = this.u32(0x20000324) >>> 0;
    let tail = this.u32(0x20000328) >>> 0;
    const ring = 0x20000724;
    for (let i = 0; i < bytes.length; i++) {
      const used = (tail - head) & 0x3ff;
      if (used >= 0x3ff) break; // ring full
      this.scratch[0] = bytes[i] & 0xff;
      this.e.mem_write((ring + (tail & 0x3ff)) >>> 0, this.scratch.subarray(0, 1));
      tail = (tail + 1) & 0x3ff;
    }
    this.w32(0x20000328, tail >>> 0);
  }

  // ---------- USB (device register file / DWC2 model + USB MIDI TX capture) ----------
  usbRead(wa) {
    if (this.usbDev) return this.usbDev.read(wa);
    if (wa === 0x50000010) return this.usb.get(wa) ?? 0; // INTF
    return this.usb.get(wa) ?? 0;
  }
  usbWrite(wa, v) {
    wa = wa >>> 0; v = v >>> 0;
    if (this.usbDev) { this.usbDev.write(wa, v); return; }
    this.captureUsbMidiTx(wa, v);
    this.usb.set(wa, v);
  }
  captureUsbMidiTx(wa, v) {
    // FUN_0800c8b0 writes the IN endpoint transfer length to DIEPTSIZ(1) at
    // 0x50000930 after FUN_080099c0 has copied USB-MIDI packets to 0x200006e4.
    if (wa === 0x50000930 && (v & 0xffff) > 0) {
      const len = v & 0xffff;
      if (len <= 0x400) {
        const data = this.e.mem_read(0x200006e4, len);
        for (let i = 0; i < data.length; i++) this.usbTx.push(data[i] & 0xff);
      }
    }
  }

  // ---------- PPB (SysTick, SCB/NVIC) ----------
  onReadPpb(addr, size) {
    const wa = (addr & ~3) >>> 0;
    let v;
    if (wa === 0xE000E010) {
      const s = this.systick;
      v = (s.ctlr & 7) | (s.countflag ? 0x10000 : 0);
      s.countflag = false;
    } else if (wa === 0xE000E014) v = this.systick.rvr;
    else if (wa === 0xE000E018) {
      const s = this.systick;
      const period = (s.rvr & 0xffffff) + 1;
      v = (s.ctlr & 1) ? Math.max(0, period - 1 - (s.acc % period)) : s.cvr;
    } else if (wa === 0xE000ED08) v = this.vtor;
    else if (wa >= 0xE000E100 && wa < 0xE000E420) v = this.scbRegs?.[wa] ?? 0;
    else v = this.scbRegs?.[wa] ?? 0;
    this.writeReadValue(addr, size, v >>> 0);
  }
  onWritePpb(addr, size, value) {
    const wa = (addr & ~3) >>> 0;
    if (wa === 0xE000E010) { this.systick.ctlr = value & 0xffff; if (value & 0xffff0000) this.systick.countflag = false; }
    else if (wa === 0xE000E014) this.systick.rvr = value & 0xffffff;
    else if (wa === 0xE000E018) { this.systick.cvr = 0; this.systick.acc = 0; }
    else if (wa === 0xE000ED08) this.vtor = value & 0xffffff00;
    else if (wa === 0xE000ED0C) { if ((value & 4) && (value >> 16) === 0x05fa) { this.lastError = 'SYSRESETREQ'; } }
    else { if (!this.scbRegs) this.scbRegs = {}; this.scbRegs[wa] = value >>> 0; }
  }

  // ---------- interrupts ----------
  pend(num, tag) {
    if (num === null || num === undefined) return;
    if (!this.pending.includes(num)) this.pending.push(num);
  }

  serviceInterrupts() {
    const uc = this.uc;
    let guard = 0;
    while (this.pending.length && guard++ < 16) {
      const primask = this.e.reg_read_i32(uc.ARM_REG_PRIMASK) & 1;
      if (primask) break;
      const num = this.pending.shift();
      try { this.deliverException(num); } catch (err) { this.lastError = String(err); this.log('IRQ ' + num + ' failed: ' + err); break; }
    }
  }

  deliverException(num) {
    const e = this.e, uc = this.uc;
    const idx = num === 15 ? 15 : 16 + num;
    const vt = (this.vtor >>> 0) || 0x08000000;
    let vec;
    try { vec = (this.u32(vt + 4 * idx) | 1) >>> 0; } catch (_) { vec = (this.u32(BASE + 4 * idx) | 1) >>> 0; }
    const sp = (e.reg_read_i32(uc.ARM_REG_SP) >>> 0);
    const frame = new Uint8Array(32);
    const dv = new DataView(frame.buffer, 0, 32);
    const vals = {};
    for (const r of ['R0', 'R1', 'R2', 'R3', 'R12', 'LR', 'XPSR']) vals[r] = e.reg_read_i32(uc['ARM_REG_' + r]) >>> 0;
    // Return address comes from our resume PC, not the CPU PC register: after a previous
    // exception return the CPU PC still holds the EXC_RETURN value (0xfffffff8).
    dv.setUint32(0, vals.R0, true); dv.setUint32(4, vals.R1, true); dv.setUint32(8, vals.R2, true); dv.setUint32(12, vals.R3, true);
    dv.setUint32(16, vals.R12, true); dv.setUint32(20, vals.LR, true);
    dv.setUint32(24, (this.pcv & ~1) >>> 0, true); dv.setUint32(28, (vals.XPSR | 0x01000000) >>> 0, true);
    const nsp = (sp - 32) >>> 0;
    e.mem_write(nsp, new Uint8Array(frame));
    e.reg_write_i32(uc.ARM_REG_SP, nsp);
    e.reg_write_i32(uc.ARM_REG_LR, 0xFFFFFFF9);
    e.reg_write_i32(uc.ARM_REG_XPSR, 0x01000000);
    if (this.debug) this.log('deliver irq ' + num + ' vec ' + vec.toString(16) + ' sp ' + sp.toString(16));
    this.inIrq = true;
    let returned = false;
    try {
      e.emu_start((vec >>> 0), 0, 0, 500000);
    } catch (err) {
      const s = String(err);
      if (s.includes('UC_ERR_EXCEPTION') || s.includes('code 21')) returned = true;
      else { this.inIrq = false; throw err; }
    }
    this.inIrq = false;
    if (this.debug) this.log('irq ' + num + ' returned=' + returned + ' sp2=' + (this.e.reg_read_i32(uc.ARM_REG_SP)>>>0).toString(16));
    if (!returned) { const ppc=(e.reg_read_i32(uc.ARM_REG_PC)>>>0); this.lastError = 'ISR ' + num + ' did not return (pc ' + ppc.toString(16) + ')'; this.log(this.lastError); throw new Error('ISR_TIMEOUT'); }
    // exception return: pop frame
    const sp2 = e.reg_read_i32(uc.ARM_REG_SP) >>> 0;
    const f = new Uint8Array(e.mem_read(sp2, 32));
    const fdv = new DataView(f.buffer, f.byteOffset, 32);
    e.reg_write_i32(uc.ARM_REG_R0, fdv.getUint32(0, true));
    e.reg_write_i32(uc.ARM_REG_R1, fdv.getUint32(4, true));
    e.reg_write_i32(uc.ARM_REG_R2, fdv.getUint32(8, true));
    e.reg_write_i32(uc.ARM_REG_R3, fdv.getUint32(12, true));
    e.reg_write_i32(uc.ARM_REG_R12, fdv.getUint32(16, true));
    e.reg_write_i32(uc.ARM_REG_LR, fdv.getUint32(20, true));
    e.reg_write_i32(uc.ARM_REG_XPSR, fdv.getUint32(28, true));
    e.reg_write_i32(uc.ARM_REG_SP, (sp2 + 32) >>> 0);
    this.pcv = ((fdv.getUint32(24, true) | 1) >>> 0);
    e.reg_write_i32(uc.ARM_REG_PC, this.pcv);
  }

  // Optional wall-clock watchdog: setWatchdog(ms) makes runCycles() abort with lastError='watchdog…'
  setWatchdog(ms) { this.watchdogAt = ms ? Date.now() + ms : 0; }

  // ---------- run loop ----------
  // run `cycles` core cycles of main-thread execution (approximate: 1 insn = 1 cycle)
  runCycles(cycles) {
    const e = this.e;
    let left = cycles;
    while (left > 0) {
      if (this.watchdogAt && Date.now() > this.watchdogAt) {
        this.watchdogAt = 0;
        this.lastError = 'watchdog: runCycles exceeded wall-clock budget at pc ' + this.pcv.toString(16);
        return false;
      }
      const step = Math.min(left, 20000);
      try {
        e.emu_start(this.pcv, 0, 0, step);
      } catch (err) {
        const s = String(err);
        if (s.includes('UC_ERR_EXCEPTION') || s.includes('code 21')) {
          // stray EXC_RETURN at thread level (should not happen) — try to resync
          this.lastError = 'stray exception at ' + this.pcv.toString(16);
        } else {
          this.lastError = s;
        }
        return false;
      }
      this.pcv = (e.reg_read_i32(this.uc.ARM_REG_PC) | 1) >>> 0;
      this.insnTotal += step;
      this.advanceTimers(step);
      this.serviceInterrupts();
      if (this.usbDev) this.usbDev.hostPoll();
      left -= step;
    }
    return true;
  }

  pc() { return ((this.pcv | 1) >>> 0) & ~1; }

  // ---------- snapshot / restore ----------
  saveState() {
    const e = this.e, uc = this.uc;
    const regs = {};
    for (const r of ['R0', 'R1', 'R2', 'R3', 'R4', 'R5', 'R6', 'R7', 'R8', 'R9', 'R10', 'R11', 'R12', 'SP', 'LR', 'XPSR', 'PRIMASK', 'CONTROL', 'MSP', 'PSP']) {
      try { regs[r] = e.reg_read_i32(uc['ARM_REG_' + r]) >>> 0; } catch (_) {}
    }
    const b64 = (u8) => {
      let s = '';
      for (let i = 0; i < u8.length; i += 0x8000) s += String.fromCharCode.apply(null, u8.subarray(i, i + 0x8000));
      return (typeof Buffer !== 'undefined') ? Buffer.from(u8).toString('base64') : btoa(s);
    };
    return {
      rcc: this.rcc, fmc: this.fmc, timers: this.timers, systick: this.systick,
      adc: this.adc, adcChannels: this.adcChannels, dma: this.dma, usart0: this.usart0,
      usb: [...this.usb.entries()], exti: this.exti, gpio: this.gpio,
      eeprom: b64(this.eeprom), i2c: this.i2c, vtor: this.vtor, pcv: this.pcv,
      insnTotal: this.insnTotal, pending: [...this.pending], scbRegs: this.scbRegs || {},
      regs, ram: b64(new Uint8Array(e.mem_read(0x20000000, 0x8000))),
      scanBlock: this.scanBlock, keys: Array.from(this.keys), midiTx: this.midiTx || [],
      usbTx: this.usbTx || [],
      midiRxBase: this.midiRxBase, midiRxLen: this.midiRxLen,
    };
  }

  loadState(st) {
    const e = this.e, uc = this.uc;
    const un64 = (s) => {
      if (typeof Buffer !== 'undefined') return new Uint8Array(Buffer.from(s, 'base64'));
      const bin = atob(s); const u8 = new Uint8Array(bin.length);
      for (let i = 0; i < bin.length; i++) u8[i] = bin.charCodeAt(i);
      return u8;
    };
    this.rcc = st.rcc; this.fmc = st.fmc; this.timers = st.timers; this.systick = st.systick;
    this.adc = st.adc; this.adcChannels = st.adcChannels; this.dma = st.dma; this.usart0 = st.usart0;
    this.usb = new Map(st.usb); this.exti = st.exti; this.gpio = st.gpio;
    this.eeprom = un64(st.eeprom); this.i2c = st.i2c; this.vtor = st.vtor; this.pcv = st.pcv;
    this.insnTotal = st.insnTotal; this.pending = [...st.pending]; this.scbRegs = st.scbRegs;
    e.mem_write(0x20000000, un64(st.ram));
    if (st.scanBlock !== undefined) { this.scanBlock = st.scanBlock; this.keys = Uint8Array.from(st.keys); this.midiTx = st.midiTx || []; }
    this.usbTx = st.usbTx ? [...st.usbTx] : [];
    if (st.midiRxBase !== undefined) { this.midiRxBase = st.midiRxBase; this.midiRxLen = st.midiRxLen || 0; }
    else if (this.dma && this.dma.ch && this.dma.ch[2] && this.dma.ch[2].paddr === 0x40013824) {
      this.midiRxLen = this.dma.ch[2].cnt || 300;
      this.midiRxBase = this.dma.ch[2].maddr >>> 0;
    }
    for (const [r, v] of Object.entries(st.regs)) {
      try { e.reg_write_i32(uc['ARM_REG_' + r], v); } catch (_) {}
    }
    e.reg_write_i32(uc.ARM_REG_PC, this.pcv);
    return this;
  }
}
