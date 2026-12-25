import fs from 'fs';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';
const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snap = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const UNIT = 84000;
const u32 = (b, a) => b.u32(a) >>> 0;
const u8 = (b, a) => b.e.mem_read(a, 1)[0];
function mk(mode = 0x200, group = 0x400) {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snap)));
  b.adcChannels[0] = 1527; b.adcChannels[1] = group; b.adcChannels[2] = mode;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  return b;
}
function pump(b, n) { for (let i = 0; i < n; i++) if (!b.runCycles(UNIT)) throw new Error(b.lastError); }
function press(b, id, hold = 100, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function st(b) {
  const pat = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  return `led=${(b.ledWord >>> 0).toString(16)} edit=${u8(b, 0x20000364)} paddr=${u32(b, 0x20000404).toString(16)} be4+4=${u32(b, 0x20000be8)} pat=${pat.toString('hex')}`;
}
function diffEe(a, c) {
  const out = [];
  for (let i = 0; i < a.length; i++) if (a[i] !== c[i]) out.push(`${i.toString(16)}:${a[i].toString(16)}>${c[i].toString(16)}`);
  return out.slice(0, 30).join(' ') + (out.length > 30 ? ` (+${out.length - 30})` : '');
}
function trial(name, fn, mode = 0x200, group = 0x400) {
  const b = mk(mode, group);
  let prev = Buffer.from(b.eeprom);
  const log = (tag) => {
    const cur = Buffer.from(b.eeprom); const d = diffEe(prev, cur);
    console.log(`[${name}] ${tag}: ${st(b)}${d ? ' EE{' + d + '}' : ''}`);
    prev = cur;
  };
  log('start');
  fn(b, log);
}
// 1. WRITE/NEXT while in PITCH mode after edits
trial('pitch_writenext', (b, log) => {
  press(b, 2, 150); press(b, 4); press(b, 6); log('wroteCD');
  press(b, 23, 250); log('wn_in_pitch');
  press(b, 23, 250); log('wn_again');
  press(b, 3, 150); log('func');
});
// 2. WRITE/NEXT in TIME mode
trial('time_writenext', (b, log) => {
  press(b, 20, 200); log('time_mode');
  press(b, 23, 250); log('wn_in_time');
  press(b, 3, 150); log('func');
});
// 3. save via selecting another pattern after edit
trial('select_after_edit', (b, log) => {
  press(b, 2, 150); press(b, 4); press(b, 6); press(b, 3, 150); log('edited');
  press(b, 6); log('select_key6');
  press(b, 4); log('select_key4');
});
// 4. save via mode knob / group knob after edit
trial('mode_change_after_edit', (b, log) => {
  press(b, 2, 150); press(b, 4); press(b, 3, 150); log('edited');
  b.adcChannels[2] = 0x600; pump(b, 150); log('mode_play');
});
// 5. CLEAR variants in pitch/time modes
trial('clear_variants', (b, log) => {
  press(b, 2, 150); press(b, 4); log('pitch_wroteC');
  press(b, 0, 60); log('clear_tap');
  press(b, 0, 250); log('clear_long');
  b.setKey(3, 1); pump(b, 40); press(b, 0, 120); b.setKey(3, 0); pump(b, 60); log('f_clear');
  press(b, 20, 200); log('time');
  press(b, 0, 250); log('clear_time_long');
});
// 6. black keys inside pitch mode
trial('black_pitch', (b, log) => {
  press(b, 2, 150);
  press(b, 4); press(b, 6); press(b, 8); log('wroteCDE');
  for (const k of [5, 7, 10, 12, 14]) { press(b, k); log('key' + k); }
  press(b, 22, 250); log('back');
  press(b, 23, 250); log('wn');
});
// 7. black keys inside time mode
trial('black_time', (b, log) => {
  press(b, 20, 200);
  for (const k of [5, 7, 10, 12, 14]) { press(b, k); log('key' + k); }
});
// 8. white keys 4,13,15 in normal (pattern select mapping)
trial('white_all', (b, log) => {
  for (const k of [4, 13, 15, 16, 4]) { press(b, k); log('key' + k); }
});
