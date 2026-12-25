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
function mk(mode = 0x200) {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 1527; b.adcChannels[1] = 0x400; b.adcChannels[2] = mode;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  return b;
}
function pump(b, n) { for (let i = 0; i < n; i++) b.runCycles(UNIT); }
function tap(b, id, hold = 60, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function hold(b, id, n = 250) { b.setKey(id, 1); pump(b, n); b.setKey(id, 0); pump(b, 60); }
function st(b) {
  const p = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  const mask = p[0x34] | (p[0x35] << 8), rest = p[0x36] | (p[0x37] << 8);
  return `ui=${u8(b, 0x20000364)} curN=${u32(b, 0x20000474)} curT=${u32(b, 0x20000470)} 488=${u32(b, 0x20000488)} 37c=${u32(b, 0x2000037c)} mode=${u8(b, 0x200003d4)} paddr=${u32(b, 0x20000404).toString(16)} dirty=${u32(b, 0x20000408)} led=${(b.ledWord >>> 0).toString(16)} mask=${mask.toString(16)} rest=${rest.toString(16)}`;
}
console.log('== pitch hold BACK / WN');
{
  const b = mk(); tap(b, 2, 60, 60); tap(b, 4, 60, 60);
  console.log('before', st(b));
  hold(b, 22, 300); console.log('back_hold', st(b));
  const c = mk(); tap(c, 2, 60, 60); tap(c, 4, 60, 60);
  hold(c, 23, 300); console.log('wn_hold', st(c));
}
console.log('== time 12x DOWN / 12x WN');
{
  const b = mk(); tap(b, 20, 60, 60);
  for (let i = 0; i < 12; i++) { tap(b, 17, 60, 30); if (i === 10) console.log('down10', st(b)); }
  console.log('down12', st(b));
  const c = mk(); tap(c, 20, 60, 60);
  for (let i = 0; i < 12; i++) { tap(c, 23, 60, 30); if (i === 10) console.log('wn10', st(c)); }
  console.log('wn12', st(c));
}
console.log('== pattern select in PATTERN PLAY');
{
  const b = mk(0x600);
  console.log('start', st(b));
  tap(b, 6, 60, 60); console.log('key6', st(b));
  b.setKey(21, 1); pump(b, 40); b.setKey(21, 0); pump(b, 60); console.log('slide B', st(b));
  tap(b, 6, 60, 60); console.log('key6 B', st(b));
}
