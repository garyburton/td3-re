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
const pump = (n) => { for (let i = 0; i < n; i++) b.runCycles(84000); };
pump(50);
b.setKey(2, 1); pump(80); b.setKey(2, 0); pump(40);
const ev = [];
const ogw = b.gpioWrite.bind(b);
b.gpioWrite = (a, v) => {
  if ((a === 0x48000418 || a === 0x48000428) && ev.length < 400) {
    const m = v & 0x0b28; // PB15(0x8000) PB9(0x200) PB5(0x20) PB3(0x8)
    if (m & 0x8 || m & 0x20 || m & 0x200 || m & 0x8000) ev.push(((a === 0x48000418) ? '+' : '-') + (v & 0xffff).toString(16));
  }
  return ogw(a, v);
};
const mark = (s) => { ev.push(s); };
mark('press'); b.setKey(4, 1); pump(60);
mark('rel'); b.setKey(4, 0); pump(120);
mark('press2'); b.setKey(4, 1); pump(60);
mark('rel2'); b.setKey(4, 0); pump(60);
console.log(ev.join(' '));
console.log('octlB', b.gpio[1].octl.toString(16));
