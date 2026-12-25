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
function snapState(b) {
  const pat = Buffer.from(b.e.mem_read(0x20000d54, 0x10));
  return `led=${(b.ledWord >>> 0).toString(16)} cv=${(b.timers[0x40000000].chcv[0] >>> 0).toString(16)} edit=${u8(b, 0x20000364)} mode=${u8(b, 0x200003d4)} paddr=${u32(b, 0x20000404).toString(16)} 3f4:${u32(b, 0x200003f8).toString(16)} 3fc=${u32(b, 0x200003fc).toString(16)} 3cc=${u32(b, 0x200003cc)} be4:+4=${u32(b, 0x20000be8)} pat=${pat.toString('hex')}`;
}
function diffEe(a, c) {
  const out = [];
  for (let i = 0; i < a.length; i++) if (a[i] !== c[i]) out.push(`${i.toString(16)}:${a[i].toString(16)}>${c[i].toString(16)}`);
  return out.slice(0, 24).join(' ') + (out.length > 24 ? ` (+${out.length - 24})` : '');
}
function trial(name, fn, mode = 0x200, group = 0x400) {
  const b = mk(mode, group);
  let prev = Buffer.from(b.eeprom);
  const log = (tag) => {
    const cur = Buffer.from(b.eeprom);
    const d = diffEe(prev, cur);
    console.log(`[${name}] ${tag}: ${snapState(b)}${d ? ' EE{' + d + '}' : ''}`);
    prev = cur;
  };
  log('start');
  fn(b, log);
}
// 1. write notes then save with WRITE/NEXT in normal mode
trial('save_pitch', (b, log) => {
  press(b, 2, 150); log('pitch_mode');
  press(b, 4); log('C');
  press(b, 6); log('D');
  press(b, 8); log('E');
  press(b, 3, 150); log('function');
  press(b, 23, 250); log('write_next_long');
  press(b, 23, 250); log('write_next_again');
});
// 2. CLEAR long in normal mode
trial('clear_normal', (b, log) => {
  press(b, 0, 250); log('clear_long');
  pump(b, 50); log('after_wait');
});
// 3. CLEAR in pitch mode
trial('clear_pitch', (b, log) => {
  press(b, 2, 150); log('pitch');
  press(b, 0, 250); log('clear_long_pitch');
  press(b, 0, 60); log('clear_tap_pitch');
  press(b, 3, 150); log('function');
});
// 4. white keys in normal mode (pattern select)
trial('white_normal', (b, log) => {
  press(b, 6); log('key6');
  press(b, 8); log('key8');
  press(b, 9); log('key9');
  press(b, 11); log('key11');
  press(b, 16); log('key16');
});
// 5. black keys in normal mode
trial('black_normal', (b, log) => {
  for (const k of [5, 7, 10, 12, 14]) { press(b, k); log('key' + k); }
});
// 6. FUNCTION + black keys
trial('func_black', (b, log) => {
  b.setKey(3, 1); pump(b, 40);
  for (const k of [5, 7, 10, 12, 14]) { press(b, k, 100, 60); log('f+key' + k); }
  b.setKey(3, 0); pump(b, 60); log('release_f');
});
