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
function mk(mode = 0x200, group = 0x400) {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 1527; b.adcChannels[1] = group; b.adcChannels[2] = mode;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  return b;
}
function pump(b, n) { for (let i = 0; i < n; i++) b.runCycles(UNIT); }
function tap(b, id, hold = 60, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function hold(b, id, n = 250) { b.setKey(id, 1); pump(b, n); b.setKey(id, 0); pump(b, 60); }
function pat(b) {
  const p = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  const mask = p[0x34] | (p[0x35] << 8), rest = p[0x36] | (p[0x37] << 8);
  const acc = [], sl = [];
  for (let i = 0; i < 16; i++) { if (p[0x11 + i]) acc.push(i); if (p[0x21 + i]) sl.push(i); }
  const notes = [];
  for (let s = 0; s < 16; s++) { const bit = 1 << s; const k = (rest & bit) ? 'R' : !(mask & bit) ? 'T' : 'N'; notes.push(k); }
  return `e=${u8(b, 0x20000364)} cur=${u32(b, 0x20000474)} 37c=${u32(b, 0x2000037c)} 378=${u32(b, 0x20000378)} dirty=${u32(b, 0x20000408)} steps=${p[0x32] & 0x3f} trip=${p[0x31]} mask=${mask.toString(16)} rest=${rest.toString(16)} steps16=${notes.join('')} acc=${acc} slide=${sl} pitch0-3=${[...p.slice(1, 5)].map(x => x.toString(16))}`;
}
console.log('== pitch accent/slide');
{
  const b = mk();
  tap(b, 2, 60, 60); console.log('pitch', pat(b));
  tap(b, 4, 60, 60); console.log('C', pat(b));
  tap(b, 19, 60, 60); console.log('acc1', pat(b));
  tap(b, 19, 60, 60); console.log('acc2', pat(b));
  tap(b, 21, 60, 60); console.log('sl1', pat(b));
  tap(b, 21, 60, 60); console.log('sl2', pat(b));
  tap(b, 6, 60, 60); console.log('D', pat(b));
  tap(b, 19, 60, 60); console.log('D_acc', pat(b));
  tap(b, 21, 60, 60); console.log('D_sl', pat(b));
}
console.log('== pitch accent while holding accent + note');
{
  const b = mk();
  tap(b, 2, 60, 60);
  b.setKey(19, 1); pump(b, 40); tap(b, 6, 60, 60); b.setKey(19, 0); pump(b, 60);
  console.log('held_acc_D', pat(b));
  b.setKey(21, 1); pump(b, 40); tap(b, 8, 60, 60); b.setKey(21, 0); pump(b, 60);
  console.log('held_sl_E', pat(b));
}
console.log('== time mode matrix');
{
  const b = mk();
  tap(b, 20, 60, 60); console.log('time', pat(b));
  tap(b, 17, 60, 60); console.log('DOWN', pat(b));
  tap(b, 17, 60, 60); console.log('DOWN2', pat(b));
  tap(b, 18, 60, 60); console.log('UP', pat(b));
  tap(b, 18, 60, 60); console.log('UP2', pat(b));
  tap(b, 19, 60, 60); console.log('ACC', pat(b));
  tap(b, 21, 60, 60); console.log('SL', pat(b));
  tap(b, 23, 60, 60); console.log('WN', pat(b));
  tap(b, 23, 60, 60); console.log('WN2', pat(b));
  tap(b, 22, 60, 60); console.log('BACK', pat(b));
  hold(b, 22, 250); console.log('BACK_long', pat(b));
}
