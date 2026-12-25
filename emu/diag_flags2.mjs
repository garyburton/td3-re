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
b.adcChannels[0] = Math.round(61 * 0x7d2 / 0x50); b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x600;
const UNIT = 84000; let unit = 0; let rel = -999;
const ev = [];
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => {
  a = Number(a) >>> 0;
  if ((a >= 0x20000458 && a <= 0x20000470) || (a >= 0x200004c0 && a <= 0x20000510)) {
    const pc = (b.e.reg_read_i32(uc.ARM_REG_PC) >>> 0) & ~1;
    ev.push('u' + rel + ' w[' + a.toString(16) + ']=' + (Number(v) >>> 0).toString(16) + ' pc=' + pc.toString(16) + '(' + fnOf(pc) + ')');
  }
}, null, 0x20000458, 0x20000513);
b.e.hook_add(uc.HOOK_MEM_WRITE, (h, t, a, s, v) => {
  if ((Number(a) >>> 0) === 0x40013828) ev.push('u' + rel + ' midi ' + (Number(v) & 0xff).toString(16));
}, null, 0x40013828, 0x4001382b);
const pump = (n) => { for (let i = 0; i < n; i++) { unit++; rel++; if (!b.runCycles(UNIT)) { console.log('FAIL', b.lastError); return false; } } return true; };
pump(150);
rel = -150;
b.setKey(1, 1);
pump(260);
b.setKey(1, 0);
rel = 10000; unit = 0;
console.log(ev.slice(0, 120).join('\n'));
console.log('total', ev.length);
