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
const UNIT = 84000; let unit = 0;
const pump = (n) => { for (let i = 0; i < n; i++) { unit++; if (!b.runCycles(UNIT)) { console.log('FAIL', unit, b.lastError); return false; } } return true; };
const u32 = (a) => b.u32(a) >>> 0;
const u8 = (a) => b.e.mem_read(a, 1)[0];
const globals = () => `3d4=${u8(0x200003d4)} 384=${u32(0x20000384).toString(16)} 3cc=${u32(0x200003cc)} 3f4+4=${u32(0x200003f8)} be4:+4=${u32(0x20000be8)} +c=${u32(0x20000bf0)} +10=${u8(0x20000bf4)} bf8=${u32(0x20000bf8)} paddr=${u32(0x20000404).toString(16)} p0=${u8(0x20000418)} tr=${u32(0x20000420)} ni=${u32(0x2000042c)} tx=${u32(0x20000444)}`;
pump(150);
console.log('BEFORE', globals());
console.log('trackbuf 0x20000d8c:', Buffer.from(b.e.mem_read(0x20000d8c, 16)).toString('hex'));
console.log('pat0:', Buffer.from(b.e.mem_read(0x20000d54, 0x38)).toString('hex'));
b.setKey(1, 1);
pump(250);
b.setKey(1, 0);
let lastStep = u32(0x20000420), lastPaddr = u32(0x20000404), lastCv = b.timers[0x40000000].chcv[0], lastG = (b.gpio[1].octl >> 5) & 1, ml = b.midiTx.length;
let lines = 0;
for (let i = 0; i < 5700; i++) {
  if (!pump(1)) break;
  const step = u32(0x20000420), paddr = u32(0x20000404);
  const cv = b.timers[0x40000000].chcv[0], g = (b.gpio[1].octl >> 5) & 1;
  const midi = [];
  while (ml < b.midiTx.length) { midi.push(b.midiTx[ml].toString(16)); ml++; }
  if (step !== lastStep || paddr !== lastPaddr || cv !== lastCv || g !== lastG || midi.length) {
    console.log(`R${i} (g${250 + i}) step=${step} paddr=${paddr.toString(16)} cv=${cv.toString(16)} g=${g}${midi.length ? ' midi=' + midi.join(' ') : ''} | ${globals()}`);
    if (++lines > 170) { console.log('...truncated'); break; }
    lastStep = step; lastPaddr = paddr; lastCv = cv; lastG = g;
  }
}
