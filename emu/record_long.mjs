// Record the extended golden trace from stock 1.3.7: PATTERN PLAY with block 0
// (GROUP >= 0xB00): 16-step straight pattern with notes, ties, rests, slides (glide),
// an accented note and a pattern wrap. Writes traces/play_long.json, eeprom_long.bin and
// play_long.phases (scan-tick / TIMER14 phase for port alignment).
// Usage: node record_long.mjs [outDir]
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
fs.mkdirSync(outDir, { recursive: true });
const UNIT = 84000;

function makeBoard() {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snapshot)));
  b.adcChannels[0] = 1527; // 101 BPM
  b.adcChannels[1] = 0xc00;
  b.adcChannels[2] = 0x600; // PATTERN PLAY
  return b;
}
const u8 = (b, a) => b.e.mem_read(a, 1)[0];

// Measure the 5 ms scan tick phase: first unit after a key-1 press whose key state becomes 2.
let scanBin = -1;
{
  const b = makeBoard();
  for (let i = 0; i < 150; i++) b.runCycles(UNIT);
  b.setKey(1, 1);
  for (let i = 0; i < 40; i++) {
    b.runCycles(UNIT);
    if (u8(b, 0x20000b2c) !== 0) { scanBin = i; break; }
  }
  console.log('first scan tick unit bin:', scanBin);
}
// Within the bin the main-loop scan tick actually runs ~0.15 units after the boundary
// (calibrated so the port's glide sample phase matches); this is only an alignment hint.
const scanPhaseCycles = (scanBin + 0.17) * UNIT;

const sha = (u8) => crypto.createHash('sha256').update(Buffer.from(u8)).digest('hex');
function observe(b) {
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
function runRecording(b, n) {
  const ev = [];
  let midiLen = (b.midiTx || []).length;
  let prev = null;
  for (let i = 0; i < n; i++) {
    if (!b.runCycles(UNIT)) { ev.push({ u: i, error: b.lastError }); break; }
    const o = observe(b);
    if (!prev) { prev = o; continue; }
    if (o.cv !== prev.cv) ev.push({ u: i, cv: o.cv });
    if (o.gate !== prev.gate) ev.push({ u: i, gate: o.gate });
    if (o.accent !== prev.accent) ev.push({ u: i, accent: o.accent });
    if (o.slide !== prev.slide) ev.push({ u: i, slide: o.slide });
    if (o.led !== prev.led) ev.push({ u: i, led: o.led });
    while (midiLen < (b.midiTx || []).length) { ev.push({ u: i, midi: b.midiTx[midiLen].toString(16).padStart(2, '0') }); midiLen++; }
    prev = o;
  }
  return ev;
}

const b = makeBoard();
for (let i = 0; i < 150; i++) b.runCycles(UNIT);
b.midiTx.length = 0;
const initial = observe(b);
// TIMER14 phase in the recording protocol: 84000 = 5 * 16800, so at the press boundary acc % 16800 == 0.
const t14Phase = (16800 - (b.timers[0x40014000].acc % 16800)) % 16800;
b.setKey(1, 1);
const pressEv = runRecording(b, 250);
b.setKey(1, 0);
const afterPress = observe(b);
const t0 = Date.now();
const runEv = runRecording(b, 6150);
const final = observe(b);
console.log('recorded in', ((Date.now() - t0) / 1000).toFixed(1), 's; press ev', pressEv.length, 'run ev', runEv.length);

const trace = {
  format: 'td3-base golden trace v1',
  scenario: 'play_long',
  description: 'PATTERN PLAY extended: notes, ties, rests, slides/glide, accents, pattern wrap',
  units_per_ms: 2, led_flash_mask: '0x400000',
  time_tolerance: 8, led_time_tolerance: 64, cv_value_tolerance: 0,
  press_units: 250, run_units: 6150,
  timer14_period: 16800, timer14_phase_cycles: t14Phase,
  scan_phase_cycles: scanPhaseCycles,
  unit_cycles: UNIT,
  knobs: { bpm: 101, group: '0xc00', mode: '0x600' },
  initial, press_events: pressEv, after_press: afterPress, run_events: runEv, final,
  eeprom: 'eeprom_long.bin',
};
fs.writeFileSync(path.join(outDir, 'eeprom_long.bin'), Buffer.from(b.eeprom));
fs.writeFileSync(path.join(outDir, 'play_long.json'), JSON.stringify(trace, null, 1) + '\n');
fs.writeFileSync(path.join(outDir, 'play_long.phases'),
  `scan_phase_cycles ${scanPhaseCycles}\ntimer14_phase_cycles ${t14Phase}\n` +
  `group_adc 0xc00\nrun_units 6150\nscenario play_long\neeprom_out eeprom_long.bin\n`);
console.log('wrote play_long.json, play_long.phases, eeprom_long.bin:', path.join(outDir));
