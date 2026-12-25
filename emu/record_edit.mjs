// Record a scripted PATTERN WRITE edit/storage golden trace from stock 1.3.7.
// Usage: node record_edit.mjs <outDir> <scenario>
// Reads <outDir>/<scenario>.script, writes <scenario>.json, eeprom_<scenario>.bin,
// <scenario>.phases.
import fs from 'fs';
import path from 'path';
import crypto from 'crypto';
import { createRequire } from 'module';
import { TD3Board } from './td3emu.mjs';

const require = createRequire(import.meta.url);
const MUnicorn = require('/workspace/td3-re/unicorn.js/dist/unicorn_arm.js');
const uc = await MUnicorn();
const image = fs.readFileSync('/workspace/td3-re/fw/td3_1.3.7_app.bin');
const snapshot = JSON.parse(fs.readFileSync('/workspace/td3-re/emu/snapshot.json', 'utf8'));
const outDir = process.argv[2] || '/workspace/td3-base/traces';
const scenario = process.argv[3] || 'edit_pitch';
const UNIT = 84000;

const scriptPath = path.join(outDir, `${scenario}.script`);
const lines = fs.readFileSync(scriptPath, 'utf8').split('\n');
const actions = [];
let init = null;
let eeFile = null;
let serviceMode = null;
for (const raw of lines) {
  const line = raw.replace(/#.*/, '').trim();
  if (!line) continue;
  const t = line.split(/\s+/);
  if (t[0] === 'init') { init = { bpm: Number(t[1]), group: parseInt(t[2], 16), mode: parseInt(t[3], 16) }; continue; }
  if (t[0] === 'eeprom') { eeFile = t[1]; continue; }
  if (t[0] === 'service') { serviceMode = t[1]; continue; }
  if (t[0] === 'key') actions.push({ op: 'key', id: Number(t[1]), hold: Number(t[2]), gap: Number(t[3]) });
  else if (t[0] === 'down') actions.push({ op: 'down', id: Number(t[1]) });
  else if (t[0] === 'up') actions.push({ op: 'up', id: Number(t[1]) });
  else if (t[0] === 'wait') actions.push({ op: 'wait', n: Number(t[1]) });
  else if (t[0] === 'adc') actions.push({ op: 'adc', ch: Number(t[1]), val: parseInt(t[2], 16), n: Number(t[3]) });
  else if (t[0] === 'rx') actions.push({ op: 'rx', bytes: t.slice(1).map((x) => parseInt(x, 16) & 0xff) });
  else if (t[0] === 'urx') actions.push({ op: 'urx', bytes: t.slice(1).map((x) => parseInt(x, 16) & 0xff) });
  else if (t[0] === 'usbcfg') actions.push({ op: 'usbcfg' });
  else if (t[0] === 'usbenum') actions.push({ op: 'usbenum' });
  else if (t[0] === 'uep') actions.push({ op: 'uep', bytes: t.slice(1).map((x) => parseInt(x, 16) & 0xff) });
  else if (t[0] === 'uctrl') actions.push({ op: 'uctrl', bytes: t.slice(1).map((x) => parseInt(x, 16) & 0xff) });
  else if (t[0] === 'trig') actions.push({ op: 'trig', level: Number(t[1]) });
  else if (t[0] === 'trigclk') actions.push({ op: 'trigclk' });
  else throw new Error('bad script line: ' + raw);
}
if (!init) init = { bpm: 1527, group: 0x400, mode: 0x200 };

const sha = (u8) => crypto.createHash('sha256').update(Buffer.from(u8)).digest('hex');
const b = new TD3Board(uc);
b.init(image, { log: () => {} });
if (serviceMode) {
  if (eeFile) b.eeprom = new Uint8Array(fs.readFileSync(path.join(outDir, eeFile)));
  b.adcChannels[0] = init.bpm; b.adcChannels[1] = init.group; b.adcChannels[2] = init.mode;
  const k2 = serviceMode === 'panel' ? 12 : 13;
  b.setKey(3, 1); b.setKey(k2, 1);
  const lo = serviceMode === 'panel' ? 0x8004424 : 0x80097a4;
  const hi = serviceMode === 'panel' ? 0x8004700 : 0x8009900;
  let entered = false;
  for (let i = 0; i < 5000; i++) {
    if (!b.runCycles(UNIT)) throw new Error(b.lastError);
    const pc = b.pc() >>> 0;
    if (pc >= lo && pc < hi) { entered = true; break; }
  }
  if (!entered) throw new Error('service mode not entered');
  b.setKey(3, 0); b.setKey(k2, 0);
  for (let i = 0; i < 30; i++) b.runCycles(UNIT);
} else {
  b.loadState(JSON.parse(JSON.stringify(snapshot)));
  if (eeFile) b.eeprom = new Uint8Array(fs.readFileSync(path.join(outDir, eeFile)));
  b.adcChannels[0] = init.bpm; b.adcChannels[1] = init.group; b.adcChannels[2] = init.mode;
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
}
b.midiTx.length = 0;
b.usbTx.length = 0;

function observe() {
  const octlB = b.gpio[1].octl >>> 0;
  return {
    led: '0x' + (b.ledWord >>> 0).toString(16),
    cv: '0x' + (b.timers[0x40000000].chcv[0] >>> 0).toString(16),
    gate: (octlB >>> 5) & 1,
    accent: ((octlB >>> 3) & 1) === 0 ? 1 : 0,
    slide: (b.gpio[0].octl >>> 3) & 1,
    eeprom: sha(b.eeprom),
  };
}
const initial = observe();
function usbStall() {
  if (!b.usbDev) return 0;
  const d = b.usbDev;
  const inS = ((d.regs.get(0x50000900) || 0) & 0x200000) ? 1 : 0;
  const outS = ((d.regs.get(0x50000b00) || 0) & 0x200000) ? 2 : 0;
  return inS | outS;
}
const events = [];
let prev = { ...initial };
let prevStall = usbStall();
let midiLen = 0;
let usbLen = 0;
let u = 0;
let t0 = Date.now();
function runUnits(n) {
  for (let i = 0; i < n; i++) {
    if (!b.runCycles(UNIT)) throw new Error(b.lastError);
    const o = observe();
    if (o.cv !== prev.cv) events.push({ u, cv: o.cv });
    if (o.gate !== prev.gate) events.push({ u, gate: o.gate });
    if (o.accent !== prev.accent) events.push({ u, accent: o.accent });
    if (o.slide !== prev.slide) events.push({ u, slide: o.slide });
    if (o.led !== prev.led) events.push({ u, led: o.led });
    while (midiLen < b.midiTx.length) { events.push({ u, midi: b.midiTx[midiLen].toString(16).padStart(2, '0') }); midiLen++; }
    while (usbLen < b.usbTx.length) { events.push({ u, usb: b.usbTx[usbLen].toString(16).padStart(2, '0') }); usbLen++; }
    const stl = usbStall();
    if (stl !== prevStall) { events.push({ u, stall: stl }); prevStall = stl; }
    prev = o;
    u++;
  }
}
for (const a of actions) {
  if (a.op === 'key') { b.setKey(a.id, 1); runUnits(a.hold); b.setKey(a.id, 0); runUnits(a.gap); }
  else if (a.op === 'down') b.setKey(a.id, 1);
  else if (a.op === 'up') b.setKey(a.id, 0);
  else if (a.op === 'wait') runUnits(a.n);
  else if (a.op === 'adc') { b.adcChannels[a.ch] = a.val; runUnits(a.n); }
  else if (a.op === 'rx') b.midiRx(a.bytes);
  else if (a.op === 'urx') b.usbMidiRx(a.bytes);
  else if (a.op === 'usbcfg') b.usbAttach();
  else if (a.op === 'usbenum') b.usbEnumerate();
  else if (a.op === 'uep') b.usbHostOut(a.bytes);
  else if (a.op === 'uctrl') b.usbControl(a.bytes);
  else if (a.op === 'trig') b.trigInput(a.level);
  else if (a.op === 'trigclk') b.trigClockEdge();
}
const final = observe();
console.log(`recorded ${scenario} in ${((Date.now() - t0) / 1000).toFixed(1)} s, ${u} units, ${events.length} events`);

const trace = {
  format: 'td3-base golden trace v1',
  scenario,
  description: 'Mode/edit-command trace: pattern editing, saving and storage operations',
  units_per_ms: 2,
  led_flash_mask: '0xffffff',
  time_tolerance: 64, led_time_tolerance: 64, cv_value_tolerance: 0,
  script: `${scenario}.script`,
  timer14_period: 16800, timer14_phase_cycles: 0,
  scan_phase_cycles: 0,
  unit_cycles: UNIT,
  initial, events, final,
  eeprom: `eeprom_${scenario}.bin`,
};
fs.writeFileSync(path.join(outDir, `eeprom_${scenario}.bin`), Buffer.from(b.eeprom));
fs.writeFileSync(path.join(outDir, `${scenario}.json`), JSON.stringify(trace, null, 1) + '\n');
const phases = [
  'scan_phase_cycles 0',
  'timer14_phase_cycles 0',
  `scenario ${scenario}`,
  `script ${scenario}.script`,
  `eeprom_out eeprom_${scenario}.bin`,
  'led_flash_mask 0xffffff',
  'time_tolerance 64',
  'led_time_tolerance 64',
  'cv_value_tolerance 0',
].join('\n') + '\n';
fs.writeFileSync(path.join(outDir, `${scenario}.phases`), phases);
console.log('wrote', scenario, 'json/phases/eeprom');
