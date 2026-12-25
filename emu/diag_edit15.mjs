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
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
for (let i = 0; i < 150; i++) b.runCycles(UNIT);
let t = 0;
const ev = [];
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, ty, addr, sz, val) => {
  addr = Number(addr) >>> 0;
  if (t >= 630 && t <= 780) {
    const pc = (b.e.reg_read_i32(uc.ARM_REG_PC) >>> 0) & ~1;
    ev.push(`t=${t} cmd[${(addr-0x20000c0c)/4}] = ${(Number(val)>>>0).toString(16)} @${fnOf(pc)}@${pc.toString(16)}`);
  }
}, null, 0x20000c0c, 0x20000c20);
const step = (n) => { for (let i = 0; i < n; i++) { b.runCycles(UNIT); t++; } };
const key = (id, h, g) => { b.setKey(id, 1); step(h); b.setKey(id, 0); step(g); };
for (const [id, h, g] of [[2, 60, 60], [4, 60, 60], [6, 60, 60], [8, 60, 60], [13, 60, 60]]) key(id, h, g);
b.setKey(23, 1); step(40);
b.setKey(19, 1); step(60); b.setKey(19, 0); step(60);
b.setKey(23, 0); step(60);
console.log(ev.join('\n'));
