// Find PITCH MODE key & PATTERN WRITE band: press function key then note key, watch pitch CV.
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
const modeVals = { 3: 0x200, 2: 0x600, 1: 0x900, 0: 0xe00 };
const fkeys = [0, 1, 2, 3, 17, 18, 19, 20, 21, 22, 23];
for (const [band, mv] of Object.entries(modeVals)) {
  for (const f of fkeys) {
    b.loadState(JSON.parse(JSON.stringify(snap)));
    b.adcChannels[0] = 0x600; b.adcChannels[1] = 0x400; b.adcChannels[2] = mv;
    for (let i = 0; i < 50; i++) b.runCycles(84000);
    b.setKey(f, 1);
    for (let i = 0; i < 80; i++) b.runCycles(84000);
    b.setKey(f, 0);
    for (let i = 0; i < 40; i++) b.runCycles(84000);
    const ledAfterF = b.u32(0x20000398);
    const pitch0 = b.timers[0x40000000].chcv[0];
    const pitches = new Set();
    let lastPitch = pitch0;
    b.setKey(6, 1);
    for (let i = 0; i < 100; i++) { b.runCycles(84000); const p = b.timers[0x40000000].chcv[0]; if (p !== lastPitch) { lastPitch = p; pitches.add(p.toString(16)); } }
    b.setKey(6, 0);
    for (let i = 0; i < 40; i++) b.runCycles(84000);
    if (pitches.size) console.log('band', band, 'fkey', f, 'ledAfterF', ledAfterF.toString(16), 'pitch0', pitch0.toString(16), 'pitches', [...pitches].join(','));
    else if (ledAfterF !== 0x4b) console.log('band', band, 'fkey', f, 'ledAfterF', ledAfterF.toString(16), 'no pitch');
  }
}
