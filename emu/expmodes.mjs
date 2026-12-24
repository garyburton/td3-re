// For each MODE-switch band and key id, see which firmware state variables change.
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
const modeVals = [0x200, 0x600, 0x900, 0xe00];
const bandOf = { 0x200: 3, 0x600: 2, 0x900: 1, 0xe00: 0 };
const out = [];
for (const mv of modeVals) {
  for (let id = 0; id < 24; id++) {
    b.loadState(JSON.parse(JSON.stringify(snap)));
    b.adcChannels[0] = 0x600; b.adcChannels[1] = 0x400; b.adcChannels[2] = mv;
    for (let i = 0; i < 50; i++) b.runCycles(84000);
    const snapRam = () => new Uint8Array(b.e.mem_read(0x20000300, 0x1600));
    const before = snapRam();
    b.setKey(id, 1);
    for (let i = 0; i < 110; i++) b.runCycles(84000);
    b.setKey(id, 0);
    for (let i = 0; i < 40; i++) b.runCycles(84000);
    const after = snapRam();
    const diffs = [];
    for (let off = 0; off < before.length; off++) {
      if (before[off] === after[off]) continue;
      const addr = 0x20000300 + off;
      if (addr >= 0x20000b24 && addr < 0x20000be4) continue; // key table states
      if (addr >= 0x20001900) continue;
      diffs.push(addr.toString(16) + ':' + before[off].toString(16) + '>' + after[off].toString(16));
    }
    out.push('mode' + bandOf[mv] + ' key' + id + ' diffs ' + diffs.length + ' ' + diffs.slice(0, 30).join(' '));
  }
}
fs.writeFileSync('/workspace/td3-re/emu/expmodes.out', out.join('\n'));
console.log(out.filter(l => !l.includes('diffs 0')).join('\n'));
