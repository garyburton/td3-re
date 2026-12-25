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
function f(b) {
  const p = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  const mask = p[0x34] | (p[0x35] << 8), rest = p[0x36] | (p[0x37] << 8);
  let kinds = '';
  for (let s = 0; s < 12; s++) { const bit = 1 << s; kinds += (rest & bit) ? 'R' : !(mask & bit) ? 'T' : 'N'; }
  const acc = [], sl = [];
  for (let i = 0; i < 16; i++) { if (p[0x11 + i]) acc.push(i); if (p[0x21 + i]) sl.push(i); }
  return `ui=${u8(b, 0x20000364)} curN=${u32(b, 0x20000474)} curT=${u32(b, 0x20000470)} 488=${u32(b, 0x20000488)} 37c=${u32(b, 0x2000037c)} mask=${mask.toString(16)} rest=${rest.toString(16)} ${kinds} acc=${acc} sl=${sl}`;
}
console.log('== time fresh per key');
for (const [nm, keys] of [['DOWN', [17]], ['UP', [18]], ['ACC', [19]], ['SLIDE', [21]], ['WN', [23]], ['BACK', [22]]]) {
  const b = mk(); tap(b, 20, 60, 60);
  const before = f(b);
  for (const k of keys) tap(b, k, 60, 60);
  console.log(nm, '\n  before', before, '\n  after ', f(b));
}
console.log('== time: two taps UB/then one back-hold');
{
  const b = mk(); tap(b, 20, 60, 60); tap(b, 17, 60, 60); tap(b, 17, 60, 60);
  console.log('after 2 down', f(b));
  tap(b, 18, 60, 60); console.log('up1', f(b));
  tap(b, 21, 60, 60); console.log('slide', f(b));
  tap(b, 19, 60, 60); console.log('acc', f(b));
  b.setKey(22, 1); pump(b, 300); b.setKey(22, 0); pump(b, 60); console.log('back_hold', f(b));
}
console.log('== pitch WN+SLIDE first / WN+ACC ordering');
for (const seq of [[21], [19], [19, 19], [21, 21], [19, 21], [21, 19]]) {
  const b = mk(); tap(b, 2, 60, 60); tap(b, 4, 60, 60);
  b.setKey(23, 1); pump(b, 60);
  const steps = [];
  for (const k of seq) { tap(b, k, 60, 60); steps.push(f(b)); }
  b.setKey(23, 0); pump(b, 60);
  console.log('seq', seq.join('+'), '\n  ', steps.join('\n   '), '\n  after_up', f(b));
}
