import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const b = new TD3Board(uc);
b.init(image, { log: console.log });
b.loadState(JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8')));
b.adcChannels[0] = 0x600; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x200;
let latches = 0;
const ogw = b.gpioWrite.bind(b);
b.gpioWrite = (a, v) => {
  const before = b.ledShiftCnt;
  ogw(a, v);
  if (b.ledShiftCnt === 0 && before > 0) { latches++; if (latches < 8) console.log('latch cnt', before, 'word', b.ledWord.toString(16), 'ram', b.u32(0x20000398).toString(16)); }
};
for (let i = 0; i < 50; i++) b.runCycles(84000);
b.setKey(6, 1); for (let i = 0; i < 100; i++) b.runCycles(84000); b.setKey(6, 0); for (let i = 0; i < 40; i++) b.runCycles(84000);
console.log('latches', latches, 'final', b.ledWord.toString(16), 'ram', b.u32(0x20000398).toString(16));
