import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
function mk(group) {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 1527; b.adcChannels[1] = group; b.adcChannels[2] = 0x600;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  return b;
}
const u8 = (b, a) => b.e.mem_read(a, 1)[0];
for (const group of [0x400, 0xc00]) {
  for (const chunk of [1680, 168, 16800]) {
    const b = mk(group);
    const t14 = b.timers[0x40014000];
    const ahead = (16800 - (t14.acc % 16800)) % 16800;
    b.setKey(1, 1);
    let elapsed = 0;
    // run in big units until just before unit 2, then fine chunks
    const stopAt = 2 * UNIT;
    let guard = 0;
    while (elapsed + chunk <= stopAt) { b.runCycles(chunk); elapsed += chunk; }
    while (u8(b, 0x20000b2c) === 0 && guard++ < 5_000_000) { b.runCycles(chunk); elapsed += chunk; }
    console.log('group', group.toString(16), 'chunk', chunk, 'first scan tick at cycles', elapsed, '=', (elapsed / UNIT).toFixed(4), 'units', 't14phase@press', ahead, 't14.acc%16800', t14.acc % 16800);
  }
}
