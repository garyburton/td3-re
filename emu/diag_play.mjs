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
const bpmToAdc = (bpm) => Math.round((bpm - 40) * 0x7d2 / 0x50);
b.adcChannels[0] = bpmToAdc(101); b.adcChannels[1] = 0x400; b.adcChannels[2] = 0x600;
const UNIT = 84000; let unit = 0;
const pump = (n) => { for (let i = 0; i < n; i++) { unit++; if (!b.runCycles(UNIT)) { console.log('FAIL', unit, b.lastError); return false; } } return true; };
pump(150);
const pat = Array.from(b.e.mem_read(0x20000d54, 0x38));
console.log('pat pitches', pat.slice(1, 17).map(x => x.toString(16)).join(','), 'acc', pat.slice(0x11, 0x21).join(''), 'slide', pat.slice(0x21, 0x31).join(''), 'steps', pat[0x32], 'mask', (pat[0x34] | pat[0x35] << 8).toString(16), 'rest', (pat[0x36] | pat[0x37] << 8).toString(16));
const state = () => {
  const r = (a, n) => Array.from(b.e.mem_read(a, n));
  return 'step=' + b.u32(0x20000420).toString(16) + ' noteIdx=' + b.u32(0x2000042c).toString(16) + ' iv8=' + b.u32(0x20000418 + 8).toString(16) + ' iv14=' + b.u32(0x20000418 + 0x14).toString(16) + ' iv28=' + b.u32(0x20000418 + 0x28).toString(16) + ' iv3c=' + b.u32(0x20000418 + 0x3c).toString(16) + ' iv50=' + b.u32(0x20000418 + 0x50).toString(16) + ' iv4c=' + b.u32(0x20000418 + 0x4c).toString(16);
};
let last = null, ml = 0;
const t0 = unit;
const ev = [];
b.setKey(1, 1);
let ok = true;
for (let i = 0; i < 250 && ok; i++) {
  ok = pump(1);
  if (!ok) break;
  const cv = b.timers[0x40000000].chcv[0], ob = b.gpio[1].octl;
  const g = (ob >> 5) & 1, a = ((ob >> 3) & 1) === 0 ? 1 : 0;
  const sig = cv + '/' + g + '/' + a;
  const midi = [];
  while (ml < b.midiTx.length) { midi.push(b.midiTx[ml].toString(16)); ml++; }
  if (sig !== last || midi.length) { ev.push('u' + (unit - t0) + ' sig=' + sig + (midi.length ? ' midi=' + midi.join(' ') : '') + ' | ' + state()); last = sig; }
}
b.setKey(1, 0);
// now run 1400 more units; record events with state and timer13 IRQ count
let irq13 = 0;
const od = b.deliverException.bind(b);
b.deliverException = (n) => { if (n === 19) irq13++; return od(n); };
const t1 = unit;
last = null;
for (let i = 0; i < 1400 && ok; i++) {
  ok = pump(1);
  if (!ok) break;
  const cv = b.timers[0x40000000].chcv[0], ob = b.gpio[1].octl;
  const g = (ob >> 5) & 1, a = ((ob >> 3) & 1) === 0 ? 1 : 0;
  const sig = cv + '/' + g + '/' + a;
  const midi = [];
  while (ml < b.midiTx.length) { midi.push(b.midiTx[ml].toString(16)); ml++; }
  if (sig !== last || midi.length) { ev.push('R' + (unit - t1) + ' (g' + (unit - t0) + ') sig=' + sig + (midi.length ? ' midi=' + midi.join(' ') : '') + ' | ' + state()); last = sig; }
}
console.log(ev.join('\n'));
console.log('irq13 total', irq13, 't13', JSON.stringify({ psc: b.timers[0x40002000].psc, car: b.timers[0x40002000].car }));
