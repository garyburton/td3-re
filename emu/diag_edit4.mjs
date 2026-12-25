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
function pump(b, n) { for (let i = 0; i < n; i++) b.runCycles(UNIT); }
function tap(b, id, hold = 60, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }
function hold(b, id, n = 250) { b.setKey(id, 1); pump(b, n); b.setKey(id, 0); pump(b, 60); }
function st(b) {
  const pat = Buffer.from(b.e.mem_read(0x20000d54, 0x38));
  return `led=${(b.ledWord >>> 0).toString(16)} cv=${(b.timers[0x40000000].chcv[0] >>> 0).toString(16)} e=${u8(b, 0x20000365 - 1)} 365=${u8(b, 0x20000365)} paddr=${u32(b, 0x20000404).toString(16)} dirty=${u32(b, 0x20000408)} cur=${u32(b, 0x20000474)} 36c=${u32(b, 0x2000036c)} 374=${u32(b, 0x20000374)} 37c=${u32(b, 0x2000037c)} pat=${pat.toString('hex')}`;
}
function diffEe(a, c) {
  const o = [];
  for (let i = 0; i < a.length; i++) if (a[i] !== c[i]) o.push(`${i.toString(16)}:${a[i].toString(16)}>${c[i].toString(16)}`);
  return o.slice(0, 20).join(' ') + (o.length > 20 ? ` (+${o.length - 20})` : '');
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
// 1. accent/slide toggles in pitch mode
trial('acc_slide_pitch', (b, log) => {
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); tap(b, 6, 60, 60); log('CD');
  tap(b, 19, 60, 60); log('accent_tap');
  tap(b, 21, 60, 60); log('slide_tap');
  tap(b, 23, 60, 60); log('wn_tap');
  tap(b, 19, 60, 60); log('accent_after_wn');
  tap(b, 21, 60, 60); log('slide_after_wn');
});
// 2. time mode entries
trial('time_entries', (b, log) => {
  tap(b, 20, 60, 60); log('time');
  tap(b, 17, 60, 60); log('down');
  tap(b, 18, 60, 60); log('up');
  tap(b, 19, 60, 60); log('accent');
  tap(b, 21, 60, 60); log('slide');
  tap(b, 23, 60, 60); log('wn');
  tap(b, 23, 60, 60); log('wn2');
  tap(b, 22, 60, 60); log('back_tap');
  hold(b, 22, 250); log('back_hold');
});
// 3. CLEAR target selection
trial('clear_target', (b, log) => {
  tap(b, 6, 60, 60); log('select_slot1');
  b.setKey(4, 1); pump(b, 60);
  b.setKey(0, 1); pump(b, 250); b.setKey(0, 0); pump(b, 60);
  b.setKey(4, 0); pump(b, 60); log('hold1_clear');
});
trial('clear_target2', (b, log) => {
  b.setKey(6, 1); pump(b, 60);
  b.setKey(0, 1); pump(b, 250); b.setKey(0, 0); pump(b, 60);
  b.setKey(6, 0); pump(b, 60); log('hold2_clear');
});
// 4. copy / paste flow
trial('copy_paste', (b, log) => {
  tap(b, 12, 60, 60); log('cpy_tap');
  tap(b, 6, 60, 60); log('select_slot1');
  tap(b, 14, 60, 60); log('pst_tap');
});
// 5. save conditions
trial('save_clean', (b, log) => {
  b.adcChannels[2] = 0x600; pump(b, 150); log('mode_play_clean');
});
trial('save_mode_dirty', (b, log) => {
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); log('pitchC');
  hold(b, 3, 150); log('func_hold');
  b.adcChannels[2] = 0x600; pump(b, 150); log('mode_play');
});
trial('save_start_dirty', (b, log) => {
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); log('pitchC');
  hold(b, 3, 150); log('func_hold');
  hold(b, 1, 250); log('start_hold');
});
