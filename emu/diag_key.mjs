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
const UNIT = 84000; let g = 0;
const pump = (n) => { for (let i = 0; i < n; i++) { g++; if (!b.runCycles(UNIT)) { console.log('FAIL', g, b.lastError); return false; } } return true; };
const u32 = (a) => b.u32(a) >>> 0;
const u8 = (a) => b.e.mem_read(a, 1)[0];
pump(150);
const fmt = () => {
  const st = [];
  for (let id = 0; id < 24; id++) {
    const s = u8(0x20000b24 + id * 8);
    if (s) st.push(`${id}:${s}/${u8(0x20000b24 + id * 8 + 1)}/${u32(0x20000b24 + id * 8 + 4)}`);
  }
  const cmd = [0, 1, 2, 3, 4, 5, 6, 7].map((i) => u32(0x20000c0c + i * 4).toString(16)).join(',');
  return `key=${st.join(' ')} cmd=${cmd} 364=${u8(0x20000364)} 3d4=${u8(0x200003d4)}`;
};
console.log('T-1', fmt());
const seen = new Set();
b.setKey(1, 1);
for (let i = 0; i < 260; i++) {
  const ml = b.midiTx.length;
  pump(1);
  const f = fmt();
  const midi = b.midiTx.slice(ml).map(x => x.toString(16)).join(' ');
  if (!seen.has(f) || midi) { seen.add(f); console.log(`T${i}${midi ? ' midi=' + midi : ''} ${f}`); }
}
b.setKey(1, 0);
