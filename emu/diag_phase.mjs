import fs from 'fs';
import crypto from 'crypto';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snapshot = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const bpmToAdc = (bpm) => { if (bpm <= 40) return 0x10; if (bpm <= 120) return Math.round((bpm - 40) * 0x7d2 / 0x50); return Math.round(0x7f0 + (bpm - 120) * 0x7f1 / 0xb4); };
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
b.loadState(JSON.parse(JSON.stringify(snapshot)));
b.adcChannels[0] = bpmToAdc(101); b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x600;
const UNIT = 84000;
const pump = (n) => { for (let i = 0; i < n; i++) if (!b.runCycles(UNIT)) throw new Error(b.lastError); };
pump(150);
b.midiTx.length = 0;
b.setKey(1, 1);
let first = -1, ml = 0;
for (let i = 0; i < 250; i++) {
  b.runCycles(UNIT);
  const obs = { cv: b.timers[0x40000000].chcv[0], ob: b.gpio[1].octl, led: b.ledWord };
  if (b.midiTx.length > ml && first < 0) first = i;
  ml = b.midiTx.length;
}
console.log('first midi unit', first, 'state1', b.e.mem_read(0x20000b2c, 8)[0]);
