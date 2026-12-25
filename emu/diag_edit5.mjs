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
  const clip = Buffer.from(b.e.mem_read(0x20000ec2, 0x38));
  return `led=${(b.ledWord >>> 0).toString(16)} e=${u8(b, 0x20000364)} mode=${u8(b, 0x200003d4)} 365=${u8(b, 0x20000365)} paddr=${u32(b, 0x20000404).toString(16)} dirty=${u32(b, 0x20000408)} f40c=${u32(b, 0x2000040c)} f414=${u32(b, 0x20000414)} f428=${u32(b, 0x20000428)} f378=${u32(b, 0x20000378)} pat=${pat.toString('hex')} clip=${clip.toString('hex')}`;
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
// clipboard with FUNCTION held
trial('clip_ok', (b, log) => {
  b.setKey(3, 1); pump(b, 60); log('func');
  tap(b, 12, 60, 60); log('f+copy');
  b.setKey(3, 0); pump(b, 60); log('rel');
  tap(b, 6, 60, 60); log('select1');
  b.setKey(3, 1); pump(b, 60);
  tap(b, 14, 60, 60); log('f+paste');
  b.setKey(3, 0); pump(b, 60); log('rel2');
});
// paste without copy first
trial('paste_nocopy', (b, log) => {
  b.setKey(3, 1); pump(b, 60); tap(b, 14, 60, 60); b.setKey(3, 0); pump(b, 60); log('f+paste');
});
// CH toggle
trial('ch_toggle', (b, log) => {
  b.setKey(3, 1); pump(b, 60); tap(b, 10, 60, 60); log('f+ch1'); tap(b, 10, 60, 60); log('f+ch2');
  b.setKey(3, 0); pump(b, 60);
});
// mode change save variants
for (const [nm, edit] of [
  ['long_holds', (b) => { hold(b, 2, 150); tap(b, 4, 100, 60); hold(b, 3, 150); }],
  ['taps', (b) => { tap(b, 2, 60, 60); tap(b, 4, 60, 60); hold(b, 3, 150); }],
  ['taps_wait', (b) => { tap(b, 2, 60, 60); tap(b, 4, 60, 60); hold(b, 3, 150); pump(b, 200); }],
]) {
  trial('save_mode_' + nm, (b, log) => {
    edit(b); log('edited');
    b.adcChannels[2] = 0x600; pump(b, 150); log('mode_play150');
    pump(b, 300); log('mode_play450');
  });
}
