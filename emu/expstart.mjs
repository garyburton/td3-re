// Find START/STOP: press each candidate function key, then watch for sequencer activity (pitch/gate changes).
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
const cands = (process.argv[2] || '0,1,3,17,18,19,22,23').split(',').map(Number);
const modeVals = (process.argv[3] || '200,600').split(',').map(x => parseInt(x, 16));
for (const mv of modeVals) {
  for (const id of cands) {
    b.loadState(JSON.parse(JSON.stringify(snap)));
    b.adcChannels[0] = 0x600; b.adcChannels[1] = 0x400; b.adcChannels[2] = mv;
    for (let i = 0; i < 50; i++) b.runCycles(84000);
    const p0 = b.timers[0x40000000].chcv[0];
    b.setKey(id, 1);
    for (let i = 0; i < 300; i++) b.runCycles(84000);
    b.setKey(id, 0);
    let changes = 0, last = p0; const ps = new Set();
    for (let i = 0; i < 700; i++) { b.runCycles(84000); const p = b.timers[0x40000000].chcv[0]; if (p !== last) { changes++; last = p; ps.add(p.toString(16)); } }
    const led = b.u32(0x20000398);
    if (changes > 0 || led !== 0x40004b) console.log('mode', mv.toString(16), 'key', id, 'pitchChanges', changes, 'pitches', [...ps].slice(0, 10).join(','), 'led', led.toString(16), 'state364', b.u32(0x20000364).toString(16));
  }
}
