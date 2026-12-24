// Boot stock firmware to the main superloop and save a snapshot for fast probes.
import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const b = new TD3Board(uc);
b.init(image, { log: console.log });
let inLoop = false;
for (let i = 0; i < 7200; i++) {
  const ok = b.runCycles(84000);
  const pc = b.pc();
  if (pc >= 0x800b54a && pc < 0x800b580) inLoop = true;
  if (!ok) { console.log('STOP at', i, pc.toString(16), b.lastError); process.exit(1); }
  if (inLoop && i > 7100) break;
}
// settle 5 more units inside the loop
for (let i = 0; i < 5; i++) b.runCycles(84000);
const st = b.saveState();
fs.writeFileSync('/workspace/td3-re/emu/snapshot.json', JSON.stringify(st));
console.log('saved snapshot: pc', b.pc().toString(16), 'insn', b.insnTotal, 'eeprom settings', Buffer.from(b.eeprom.subarray(0x3080, 0x308c)).toString('hex'), 'timer13', JSON.stringify(b.timers[0x40002000]));
