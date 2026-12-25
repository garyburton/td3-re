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
  return `led=${(b.ledWord >>> 0).toString(16)} e=${u8(b, 0x20000364)} paddr=${u32(b, 0x20000404).toString(16)} cur=${u32(b, 0x20000474)} 36c=${u32(b, 0x2000036c)} 370=${u32(b, 0x20000370)} 374=${u32(b, 0x20000374)} 37c=${u32(b, 0x2000037c)} 3d4=${u8(b, 0x200003d4)} be4+4=${u32(b, 0x20000be8)} pat=${pat.toString('hex')}`;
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
// A: hold pattern key 4 + long CLEAR
trial('holdp4_clear', (b, log) => {
  b.setKey(4, 1); pump(b, 60);
  b.setKey(0, 1); pump(b, 250);
  log('during');
  b.setKey(0, 0); pump(b, 60);
  b.setKey(4, 0); pump(b, 60); log('after');
});
// B: hold pattern key 4 + short CLEAR
trial('holdp4_clearshort', (b, log) => {
  b.setKey(4, 1); pump(b, 60);
  b.setKey(0, 1); pump(b, 60); b.setKey(0, 0); pump(b, 60);
  log('during');
  b.setKey(4, 0); pump(b, 60); log('after');
});
// C: pattern key 4 then CLEAR held together in reverse order
trial('clear_then_p4', (b, log) => {
  b.setKey(0, 1); pump(b, 200);
  b.setKey(4, 1); pump(b, 120); log('during');
  b.setKey(4, 0); pump(b, 60); b.setKey(0, 0); pump(b, 60); log('after');
});
// D: A/B section selection with ACCENT(19)=A / SLIDE(21)=B then white key
trial('sections', (b, log) => {
  tap(b, 21, 60, 60); log('B_tap');
  tap(b, 4, 60, 60); log('select1_withB');
  tap(b, 19, 60, 60); log('A_tap');
  tap(b, 4, 60, 60); log('select1_withA');
  tap(b, 21, 60, 60); tap(b, 6, 60, 60); log('B_select2');
});
// E: save triggers after an edit (fresh boards)
for (const [nm, trigger] of [
  ['start', (b) => hold(b, 1, 250)],
  ['groupchange', (b) => { b.adcChannels[1] = 0x600; pump(b, 150); }],
  ['to_trackplay', (b) => { b.adcChannels[2] = 0x900; pump(b, 150); }],
  ['to_trackwrite', (b) => { b.adcChannels[2] = 0x1000; pump(b, 150); }],
  ['white_select', (b) => tap(b, 6, 60, 60)],
]) {
  trial('save_' + nm, (b, log) => {
    tap(b, 2, 60, 60); tap(b, 4, 60, 60); tap(b, 6, 60, 60); tap(b, 3, 60, 60);
    log('edited');
    trigger(b); log('triggered');
  });
}
