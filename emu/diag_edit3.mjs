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
  return `led=${(b.ledWord >>> 0).toString(16)} cv=${(b.timers[0x40000000].chcv[0] >>> 0).toString(16)} e=${u8(b, 0x20000364)} paddr=${u32(b, 0x20000404).toString(16)} cur=${u32(b, 0x20000474)} 36c=${u32(b, 0x2000036c)} 374=${u32(b, 0x20000374)} 37c=${u32(b, 0x2000037c)} pat=${pat.toString('hex')}`;
}
function diffEe(a, c) {
  const o = [];
  for (let i = 0; i < a.length; i++) if (a[i] !== c[i]) o.push(`${i.toString(16)}:${a[i].toString(16)}>${c[i].toString(16)}`);
  return o.slice(0, 24).join(' ') + (o.length > 24 ? ` (+${o.length - 24})` : '');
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
// 1. clear combos
for (const [nm, combo] of [['pitch+clear', 2], ['time+clear', 20], ['func+clear', 3], ['back+clear', 22]]) {
  trial('clr_' + nm, (b, log) => {
    b.setKey(combo, 1); pump(b, 60);
    b.setKey(0, 1); pump(b, 250); b.setKey(0, 0); pump(b, 60);
    log('during_combo');
    b.setKey(combo, 0); pump(b, 60);
    log('released');
  });
}
// 2. FUNCTION + WRITE/NEXT taps (step count?) in normal mode
trial('func_wn', (b, log) => {
  b.setKey(3, 1); pump(b, 60);
  for (let i = 0; i < 4; i++) { tap(b, 23, 60, 60); log('f+wn' + (i + 1)); }
  b.setKey(3, 0); pump(b, 60); log('rel');
});
// 3. short taps in PITCH mode: WRITE/NEXT, BACK
trial('pitch_taps', (b, log) => {
  tap(b, 2, 60, 60); log('pitch');
  tap(b, 4, 60, 60); log('C');
  tap(b, 6, 60, 60); log('D');
  tap(b, 8, 60, 60); log('E');
  tap(b, 22, 60, 60); log('back_tap');
  tap(b, 22, 60, 60); log('back_tap2');
  tap(b, 23, 60, 60); log('wn_tap');
  tap(b, 23, 60, 60); log('wn_tap2');
  tap(b, 23, 60, 60); log('wn_tap3');
});
// 4. FUNCTION+black keys inside pitch / time
trial('pitch_func_black', (b, log) => {
  tap(b, 2, 60, 60); tap(b, 4, 60, 60); tap(b, 6, 60, 60); tap(b, 8, 60, 60); log('wroteCDE');
  b.setKey(3, 1); pump(b, 60);
  for (const k of [5, 7, 10, 12, 14]) { tap(b, k, 60, 60); log('f+' + k); }
  b.setKey(3, 0); pump(b, 60); log('rel');
});
trial('time_func_black', (b, log) => {
  tap(b, 20, 60, 60); log('time');
  b.setKey(3, 1); pump(b, 60);
  for (const k of [5, 7, 10, 12, 14]) { tap(b, k, 60, 60); log('f+' + k); }
  b.setKey(3, 0); pump(b, 60); log('rel');
});
// 5. note entry on block 48 (acc[0]=1, slide[0]=?) - check flags cleared
trial('flags_entry', (b, log) => {
  tap(b, 2, 60, 60); log('pitch');
  tap(b, 6, 60, 60); log('D_written');
}, 0x200, 0x100);
