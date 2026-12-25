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
function hold(b, id, n = 250) { b.setKey(id, 1); pump(b, n); b.setKey(id, 0); pump(b, 60); }
function pat(b) {
  const p = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  const mask = p[0x34] | (p[0x35] << 8), rest = p[0x36] | (p[0x37] << 8);
  let kinds = '';
  for (let s = 0; s < 12; s++) { const bit = 1 << s; kinds += (rest & bit) ? 'R' : !(mask & bit) ? 'T' : 'N'; }
  const acc = [], sl = [];
  for (let i = 0; i < 16; i++) { if (p[0x11 + i]) acc.push(i); if (p[0x21 + i]) sl.push(i); }
  return `ui=${u8(b, 0x20000364)} curN=${u32(b, 0x20000474)} curT=${u32(b, 0x20000470)} 488=${u32(b, 0x20000488)} 478=${u32(b, 0x20000478)} 37c=${u32(b, 0x2000037c)} 378=${u32(b, 0x20000378)} dirty=${u32(b, 0x20000408)} steps=${p[0x32] & 0x3f} trip=${p[0x31]} mask=${mask.toString(16)} rest=${rest.toString(16)} ${kinds} acc=${acc} sl=${sl} p0-3=${[...p.slice(1, 5)].map(x => x.toString(16))}`;
}
console.log('== pitch: wn/back/accent-slide modifiers');
{
  const b = mk();
  tap(b, 2, 60, 60); console.log('pitch', pat(b));
  tap(b, 4, 60, 60); console.log('C', pat(b));
  b.setKey(23, 1); pump(b, 60); console.log('wn_down', pat(b));
  tap(b, 19, 60, 60); console.log('wn+acc', pat(b));
  tap(b, 21, 60, 60); console.log('wn+sl', pat(b));
  b.setKey(23, 0); pump(b, 60); console.log('wn_up', pat(b));
  tap(b, 19, 60, 60); console.log('acc_plain', pat(b));
}
console.log('== pitch: FUNCTION+DOWN / +UP / +WN');
for (const k of [17, 18, 23]) {
  const b = mk();
  tap(b, 2, 60, 60);
  b.setKey(3, 1); pump(b, 60);
  tap(b, k, 60, 60); tap(b, k, 60, 60); tap(b, k, 60, 60);
  console.log('f+' + k + ' taps', pat(b));
  b.setKey(3, 0); pump(b, 60);
  console.log('f_release', pat(b));
}
console.log('== time mode cursor flow');
{
  const b = mk();
  tap(b, 20, 60, 60); console.log('time', pat(b));
  for (const [nm, k] of [['DOWN', 17], ['DOWN', 17], ['UP', 18], ['UP', 18], ['ACC', 19], ['ACC', 19], ['SL', 21], ['SL', 21], ['WN', 23], ['WN', 23], ['BACK', 22], ['BACK', 22]]) {
    tap(b, k, 60, 60); console.log(nm, pat(b));
  }
  hold(b, 23, 250); console.log('WN_hold', pat(b));
}
console.log('== time: FUNCTION+UP taps');
{
  const b = mk();
  tap(b, 20, 60, 60);
  b.setKey(3, 1); pump(b, 60);
  tap(b, 18, 60, 60); tap(b, 18, 60, 60);
  console.log('f+up x2', pat(b));
  b.setKey(3, 0); pump(b, 60); console.log('rel', pat(b));
}
