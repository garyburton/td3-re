// Run the from-scratch custom firmware (custom-fw/fw.bin) in Unicorn and check it drives the pitch PWM.
import fs from 'fs';
import { createRequire } from 'module';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const e = new uc.Unicorn(uc.ARCH_ARM, uc.MODE_THUMB | uc.MODE_MCLASS);
const BASE = 0x08002800;
const img = fs.readFileSync('/workspace/td3-re/custom-fw/fw.bin');
e.mem_map(0x08000000, 0x10000, uc.PROT_ALL); e.mem_write(BASE, img);
e.mem_map(0x20000000, 0x8000, uc.PROT_ALL);
e.mem_map(0x40000000, 0x30000, uc.PROT_ALL);
e.mem_map(0x48000000, 0x2000, uc.PROT_ALL);
e.mem_map(0xE0000000, 0x100000, uc.PROT_ALL);
const vb = Buffer.from(e.mem_read(BASE, 8));
e.reg_write_i32(uc.ARM_REG_SP, vb.readUInt32LE(0));
e.reg_write_i32(uc.ARM_REG_XPSR, 0x01000000);
let pc = vb.readUInt32LE(4) | 1;
const read32 = a => { const b = Buffer.from(e.mem_read(a, 4)); return b.readUInt32LE(0); };
const samples = [];
for (let i = 0; i < 8; i++) {
  e.emu_start(pc, 0, 0, 100000);
  pc = (e.reg_read_i32(uc.ARM_REG_PC) | 1) >>> 0;
  samples.push({ tick: '0x' + read32(0x20000000).toString(16), pwm: '0x' + read32(0x40000034).toString(16), pc: ((pc & ~1) >>> 0).toString(16) });
}
console.log(samples);
console.log('marker ok:', read32(0x20000004) === 0x54443300);
