// Diff RAM after pressing each key id to see which buttons do something visible in state.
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
const only = process.argv[2] !== undefined ? Number(process.argv[2]) : null;
const readRam = () => new Uint8Array(b.e.mem_read(0x20000000, 0x1a20));
for (let id = 0; id < 24; id++) {
  if (only !== null && id !== only) continue;
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 0x600; b.adcChannels[1] = 0x400; b.adcChannels[2] = 0xe00;
  for (let i = 0; i < 60; i++) b.runCycles(84000);
  const before = readRam();
  b.setKey(id, 1);
  for (let i = 0; i < 100; i++) b.runCycles(84000);
  b.setKey(id, 0);
  for (let i = 0; i < 60; i++) b.runCycles(84000);
  const after = readRam();
  const diffs = [];
  for (let a = 0; a < before.length; a++) if (before[a] !== after[a]) diffs.push((0x20000000 + a).toString(16) + ':' + before[a].toString(16) + '>' + after[a].toString(16));
  console.log('key', id, 'diffs(' + diffs.length + '):', diffs.slice(0, 24).join(' '));
}
