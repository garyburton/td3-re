import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const funcs = fs.readFileSync('/workspace/td3-re/ghidra_out/functions.tsv', 'utf8').trim().split('\n').map(l => { const [a, n] = l.split('\t'); return { a: parseInt(a, 16), n }; }).sort((x, y) => x.a - y.a);
const fnOf = (pc) => { let r = '?'; for (const f of funcs) { if (f.a <= pc) r = f.n; else break; } return r; };
const UNIT = 84000;
function mk() {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  return b;
}
function pump(b, n) { for (let i = 0; i < n; i++) b.runCycles(UNIT); }
function tap(b, id, hold = 60, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function hold(b, id, n = 250) { b.setKey(id, 1); pump(b, n); b.setKey(id, 0); pump(b, 60); }
function instrument(b, tag) {
  const orig = b.i2cHandleRxByte.bind(b);
  const writes = [];
  b.i2cHandleRxByte = (byte) => {
    if (b.i2c.kind === 'data') {
      const pc = (b.e.reg_read_i32(uc.ARM_REG_PC) >>> 0) & ~1;
      writes.push({ a: b.i2c.memAddr & 0xffff, v: byte, pc });
    }
    return orig(byte);
  };
  return () => {
    // summarize write bursts: start addr, len, caller set
    const out = [];
    let cur = null;
    for (const w of writes) {
      if (cur && w.a === cur.end) { cur.end++; }
      else { if (cur) out.push(cur); cur = { start: w.a, end: w.a + 1, pcs: new Set([w.pc]) }; }
      cur.pcs.add(w.pc);
    }
    if (cur) out.push(cur);
    for (const o of out) console.log(tag, `EEWRITE ${o.start.toString(16)}..${(o.end - 1).toString(16)} (${o.end - o.start}B) via ${[...o.pcs].map(p => fnOf(p) + '@' + p.toString(16)).join(',')}`);
  };
}
// A: edit then START (in pattern write)
{
  const b = mk(); const dump = instrument(b, 'start');
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); tap(b, 6, 60, 60); tap(b, 3, 60, 60);
  hold(b, 1, 250); tap(b, 1, 60, 60);   // start then stop tap?
  dump();
}
// B: edit then mode change to pattern play
{
  const b = mk(); const dump = instrument(b, 'mode_play');
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); tap(b, 6, 60, 60); tap(b, 3, 60, 60);
  b.adcChannels[2] = 0x600; pump(b, 150);
  dump();
}
// C: clear combo
{
  const b = mk(); const dump = instrument(b, 'clear');
  b.setKey(4, 1); pump(b, 60);
  b.setKey(0, 1); pump(b, 250); b.setKey(0, 0); pump(b, 60); b.setKey(4, 0); pump(b, 60);
  dump();
}
