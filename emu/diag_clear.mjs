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
function press(b, id, hold = 100, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function dump(b, tag) {
  const cmd = [0, 1, 2, 3].map(i => u32(b, 0x20000c0c + i * 4).toString(16)).join(',');
  const buf = Buffer.from(b.e.mem_read(0x20000d54, 0x10)).toString('hex');
  console.log(tag, `cmd=${cmd} key0=${u8(b, 0x20000b24)} key1=${u8(b, 0x20000b2c)} 364=${u8(b, 0x20000364)} 365=${u8(b, 0x20000365)} 368=${u32(b, 0x2000036c).toString(16)} 370=${u32(b, 0x20000370)} 374=${u32(b, 0x20000374)} 428=${u32(b, 0x20000428)} 55c=${u32(b, 0x2000055c)} buf=${buf}`);
}
for (const [name, pre] of [['normal', (b) => {}], ['pitch', (b) => press(b, 2, 150)], ['time', (b) => press(b, 20, 200)]]) {
  console.log('====', name);
  const b = mk();
  pre(b);
  dump(b, 'before');
  b.setKey(0, 1);
  for (let u = 0; u < 320; u += 20) {
    pump(b, 20);
    dump(b, 'u' + (u + 20));
  }
  b.setKey(0, 0); pump(b, 60);
  dump(b, 'after');
}
// also try CLEAR in TRACK WRITE (mode 0) and TRACK PLAY (mode 1)
for (const [name, m] of [['trackwrite', 0x1000], ['trackplay', 0x900]]) {
  console.log('====', name);
  const b = mk(m);
  dump(b, 'before');
  b.setKey(0, 1); pump(b, 300); b.setKey(0, 0); pump(b, 60);
  dump(b, 'after');
}
