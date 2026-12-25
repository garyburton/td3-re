import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snap)));
b.adcChannels[0] = 1527; b.adcChannels[1] = 0xc00; b.adcChannels[2] = 0x600;
const UNIT = 84000; let g = 0;
const pump = (n) => { for (let i = 0; i < n; i++) { g++; if (!b.runCycles(UNIT)) { console.log('FAIL', g, b.lastError); return false; } } return true; };
const f32 = (u) => { const dv = new DataView(new ArrayBuffer(4)); dv.setUint32(0, u >>> 0, true); return dv.getFloat32(0, true); };
const u32 = (a) => b.u32(a) >>> 0;
const st = () => {
  const a = [u32(0x20000f6c), u32(0x20000f70), u32(0x20000f74), u32(0x20000f78), u32(0x20000f7c)];
  return `f0=${a[0].toString(16)}(${f32(a[0])}) f1=${a[1].toString(16)}(${f32(a[1])}) f2=${a[2].toString(16)}(${f32(a[2])}) act=${a[3]} dir=${a[4]} 56c=${u32(0x2000056c)} slide=${u32(0x20000440)}`;
};
pump(150);
const t14 = b.timers[0x40014000];
console.log('t14 psc', t14.psc, 'car', t14.car, 'cr1', t14.cr1, 'state before:', st());
b.setKey(1, 1); pump(250); b.setKey(1, 0);
let lastCv = b.timers[0x40000000].chcv[0];
let started = false, after = 0;
for (let i = 0; i < 4000; i++) {
  pump(1);
  const cv = b.timers[0x40000000].chcv[0];
  if (!started && u32(0x20000f78) !== 0) started = true;
  if (started) {
    console.log(`g${g} cv=${cv.toString(16)} ${st()}`);
    if (u32(0x20000f78) === 0) { if (++after > 12) break; }
  }
  lastCv = cv;
}
