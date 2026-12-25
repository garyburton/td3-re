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
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
const UNIT = 84000; let rel = 0;
const ev = [];
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => {
  a = Number(a) >>> 0;
  const pc = (b.e.reg_read_i32(uc.ARM_REG_PC) >>> 0) & ~1;
  ev.push(`u${rel} pat[${(a - 0x20000d54).toString(16)}]=${(Number(v) >>> 0).toString(16)} @${fnOf(pc)}`);
}, null, 0x20000d54, 0x20000d8b);
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => {
  a = Number(a) >>> 0;
  const pc = (b.e.reg_read_i32(uc.ARM_REG_PC) >>> 0) & ~1;
  if (a === 0x20000b24 + 19 * 8 || a === 0x20000b24 + 21 * 8 || a === 0x20000b24 + 23 * 8)
    ev.push(`u${rel} k[${(a - 0x20000b24) / 8}]=${(Number(v) >>> 0).toString(16)} @${fnOf(pc)}`);
}, null, 0x20000b24, 0x20000b24 + 24 * 8);
const pump = (n) => { for (let i = 0; i < n; i++) { rel++; b.runCycles(UNIT); } };
const mark = (s) => ev.push('--- ' + s);
const tap = (id) => { b.setKey(id, 1); pump(60); b.setKey(id, 0); pump(60); };
pump(150);
tap(2); mark('pitch');
tap(4); mark('C');
b.setKey(23, 1); pump(60); mark('WN down');
tap(19); mark('acc tap');
tap(19); mark('acc tap2');
tap(21); mark('slide tap');
b.setKey(23, 0); pump(60); mark('WN up');
console.log(ev.join('\n'));
