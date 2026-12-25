import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
const u32 = (b, a) => b.u32(a) >>> 0;
const u8 = (b, a) => b.e.mem_read(a, 1)[0];
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
for (let i = 0; i < 150; i++) b.runCycles(UNIT);
let t = 0;
const step = (n) => { for (let i = 0; i < n; i++) { b.runCycles(UNIT); t++; } };
const key = (id, h, g) => { b.setKey(id, 1); step(h); b.setKey(id, 0); step(g); };
for (const [id, h, g] of [[2, 60, 60], [4, 60, 60], [6, 60, 60], [8, 60, 60], [13, 60, 60]]) key(id, h, g);
console.log('before down23 t=', t);
b.setKey(23, 1); step(40);
console.log('after wait40 t=', t, 'cv', (b.timers[0x40000000].chcv[0] >>> 0).toString(16));
b.setKey(19, 1);
let last = '';
for (let i = 0; i < 200; i++) {
  if (i === 60) b.setKey(19, 0);
  if (i === 120) b.setKey(19, 1);
  if (i === 180) b.setKey(19, 0);
  b.runCycles(UNIT); t++;
  const s = `cv=${(b.timers[0x40000000].chcv[0] >>> 0).toString(16)} gate=${(b.gpio[1].octl >>> 5) & 1} 37c=${u32(b, 0x2000037c)} k19=${u8(b, 0x20000b24 + 19 * 8)} k23=${u8(b, 0x20000b24 + 23 * 8)}`;
  if (s !== last) { console.log(`t=${t} ${s} (i=${i})`); last = s; }
}
