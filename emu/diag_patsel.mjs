import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const ee = fs.readFileSync('/workspace/td3-base/traces/boot_eeprom.bin');
const UNIT = 84000;
for (const group of [0x100, 0x400, 0x600, 0x800, 0xa00, 0xc00, 0xe00]) {
  for (const mode of [0x200, 0x600]) {
    const b = new TD3Board(uc);
    b.init(image, { log: () => {} });
    b.loadState(JSON.parse(JSON.stringify(snap)));
    b.adcChannels[0] = 1527; b.adcChannels[1] = group; b.adcChannels[2] = mode;
    for (let i = 0; i < 150; i++) if (!b.runCycles(UNIT)) break;
    const pat = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
    let blk = -1;
    for (let k = 0; k < 64; k++) if (ee.subarray(k * 0x40, k * 0x40 + 0x38).equals(pat)) { blk = k; break; }
    console.log('group', group.toString(16), 'mode', mode.toString(16), '-> block', blk, 'steps', pat[0x32], 'p0..3', pat.slice(1, 5).toString('hex'));
  }
}
