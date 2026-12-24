import { createRequire } from 'module';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const e = new uc.Unicorn(uc.ARCH_ARM, uc.MODE_THUMB | uc.MODE_MCLASS);
e.mem_map(0x08000000, 0x10000, uc.PROT_ALL);
e.mem_map(0xE0000000, 0x100000, uc.PROT_ALL);
// movw r0,#0xE014 ; movt r0,#0xE000 ; movs r1,#7 ; str r1,[r0] ; bx lr
const code = Buffer.from([0x41, 0xf6, 0x14, 0x70, 0xc0, 0xf2, 0xe0, 0x00, 0x07, 0x21, 0x01, 0x60, 0x70, 0x47]);
e.mem_write(0x08000000, code);
let n = 0;
e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => { n++; console.log('WRITE hook', Number(a).toString(16), s, Number(v).toString(16)); }, null, 0xE000E000, 0xE000EFFF);
e.reg_write_i32(uc.ARM_REG_SP, 0x08008000);
e.reg_write_i32(uc.ARM_REG_XPSR, 0x01000000);
try { e.emu_start(0x08000000 | 1, 0, 0, 100); } catch (err) { console.log('err', String(err)); }
console.log('done n=', n);
