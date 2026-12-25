// Record golden traces from the stock 1.3.7 firmware running on the Unicorn board model.
// These are the parity oracle for the clean-room C port (td3-base).
// Usage: node record_golden.mjs [outDir]   (default /workspace/td3-base/traces)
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

const UNIT = 84000; // core cycles per "unit" (1 ms at 84 MHz model clock)

const bpmToAdc = (bpm) => {
  if (bpm <= 40) return 0x10;
  if (bpm <= 120) return Math.round((bpm - 40) * 0x7d2 / 0x50);
  return Math.round(0x7f0 + (bpm - 120) * 0x7f1 / 0xb4);
};

function makeBoard(knobs) {
  const b = new TD3Board(uc);
  b.init(image, { log: () => {} });
  b.loadState(JSON.parse(JSON.stringify(snapshot)));
  b.adcChannels[0] = bpmToAdc(knobs.bpm);
  b.adcChannels[1] = knobs.group;
  b.adcChannels[2] = knobs.mode;
  return b;
}

const sha = (u8) => crypto.createHash('sha256').update(Buffer.from(u8)).digest('hex');

function observe(b) {
  const octlB = b.gpio[1].octl >>> 0;
  return {
    led: '0x' + (b.ledWord >>> 0).toString(16),
    cv: '0x' + (b.timers[0x40000000].chcv[0] >>> 0).toString(16),
    gate: (octlB >>> 5) & 1,
    accent: ((octlB >>> 3) & 1) === 0 ? 1 : 0, // active low on the wire
    slide: (b.gpio[0].octl >>> 3) & 1,
    eeprom: sha(b.eeprom),
  };
}

// Run n units, sampling observable outputs every unit; record edges/bytes with unit timestamps.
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

const pump = (b, n) => { for (let i = 0; i < n; i++) if (!b.runCycles(UNIT)) throw new Error('emu stopped: ' + b.lastError); };
function press(b, id, hold = 100, gap = 60) { b.setKey(id, 1); pump(b, hold); b.setKey(id, 0); pump(b, gap); }

// ---------- scenario 1: panel + PITCH/TIME entry ----------
{
  const b = makeBoard({ bpm: 101, group: 0x400, mode: 0x200 }); // PATTERN WRITE
  pump(b, 150);
  const steps = [];
  const cap = (name) => steps.push({ step: name, ...observe(b) });
  cap('settled');
  press(b, 2, 150); cap('pitch_mode');                        // PITCH MODE
  press(b, 4); cap('note_C');                                  // keyboard C
  press(b, 6); cap('note_D');
  press(b, 8); cap('note_E');
  b.setKey(18, 1); pump(b, 100); b.setKey(16, 1); pump(b, 100); b.setKey(16, 0); pump(b, 60); b.setKey(18, 0); pump(b, 60);
  cap('up_plus_C');                                            // UP held + top key
  b.setKey(17, 1); pump(b, 100); b.setKey(4, 1); pump(b, 100); b.setKey(4, 0); pump(b, 60); b.setKey(17, 0); pump(b, 60);
  cap('down_plus_C');                                          // DOWN held + key
  press(b, 20, 200); cap('time_mode');                         // TIME MODE
  press(b, 23, 250); cap('write_next');                        // WRITE/NEXT (stepped)
  press(b, 19, 150); cap('accent_rest');                       // ACCENT = REST in time mode
  press(b, 18, 150); cap('up_tie');                            // UP = TIE
  press(b, 17, 150); cap('down_note');                         // DOWN = NOTE
  press(b, 3, 150); cap('function');                           // FUNCTION -> normal
  press(b, 19, 150); cap('accent_A');                          // ACCENT (A select)
  press(b, 21, 150); cap('slide_B');                           // SLIDE (B select)
  const trace = {
    format: 'td3-base golden trace v1',
    scenario: 'panel_pitch',
    description: 'PATTERN WRITE panel script: PITCH MODE note entry (C,D,E), DOWN/UP octave modifiers, TIME MODE, WRITE/NEXT, ACCENT/UP/DOWN time entry, FUNCTION, ACCENT/SLIDE section',
    units_per_ms: 2, led_flash_mask: '0x400000', unit_cycles: UNIT,
    knobs: { bpm: 101, group: '0x400', mode: '0x200' },
    steps,
    eeprom: 'eeprom_panel.bin',
  };
  fs.writeFileSync(path.join(outDir, 'eeprom_panel.bin'), Buffer.from(b.eeprom));
  fs.writeFileSync(path.join(outDir, 'panel_pitch.json'), JSON.stringify(trace, null, 1) + '\n');
  console.log('panel_pitch: steps', steps.length);
}

// ---------- scenario 2: START/STOP playback, MIDI + pin trace ----------
{
  const b = makeBoard({ bpm: 101, group: 0x400, mode: 0x600 }); // PATTERN PLAY
  pump(b, 150);
  b.midiTx.length = 0;
  const initial = observe(b);
  b.setKey(1, 1);
  const pressEv = runRecording(b, 250);
  b.setKey(1, 0);
  const afterPress = observe(b);
  const runEv = runRecording(b, 1400);
  const trace = {
    format: 'td3-base golden trace v1',
    scenario: 'play_pattern',
    description: 'PATTERN PLAY: hold START/STOP ~125 emulated ms then run 1.4 s; records pitch CV, gate PB5, accent PB3, slide PA3, LED word and MIDI OUT bytes',
    units_per_ms: 2, led_flash_mask: '0x400000',
    time_tolerance: 8, led_time_tolerance: 64, press_units: 250, run_units: 1400, unit_cycles: UNIT,
    knobs: { bpm: 101, group: '0x400', mode: '0x600' },
    initial,
    press_events: pressEv,
    after_press: afterPress,
    run_events: runEv,
    final: observe(b),
    eeprom: 'eeprom_play.bin',
  };
  fs.writeFileSync(path.join(outDir, 'eeprom_play.bin'), Buffer.from(b.eeprom));
  fs.writeFileSync(path.join(outDir, 'play_pattern.json'), JSON.stringify(trace, null, 1) + '\n');
  console.log('play_pattern: press ev', pressEv.length, 'run ev', runEv.length, 'final cv', trace.final.cv, 'midi bytes', b.midiTx.length);
}

// ---------- boot EEPROM image (from the captured boot snapshot) ----------
{
  const eeprom = Buffer.from(snapshot.eeprom, 'base64');
  fs.writeFileSync(path.join(outDir, 'boot_eeprom.bin'), eeprom);
  const info = {
    format: 'td3-base golden trace v1',
    scenario: 'boot_eeprom',
    description: 'EEPROM image after stock 1.3.7 boot on blank EEPROM (snapshot point, main loop entry): defaults + 64 random patterns',
    size: eeprom.length,
    sha256: sha(eeprom),
    snapshot_pc: snapshot.pcv ? ('0x' + (snapshot.pcv & ~1).toString(16)) : null,
  };
  fs.writeFileSync(path.join(outDir, 'boot_eeprom.json'), JSON.stringify(info, null, 1) + '\n');
  console.log('boot_eeprom:', eeprom.length, 'bytes', info.sha256.slice(0, 16));
}

// ---------- README ----------
fs.writeFileSync(path.join(outDir, 'README.md'), `# Golden traces (td3-base parity oracle)

Recorded from Behringer TD-3 firmware 1.3.7 (official image, unmodified) running on the
Unicorn board model in \`td3-re/emu/record_golden.mjs\`.

Each trace is a JSON file of observable outputs (no internal RAM addresses), so the clean-room
C port can be compared against it directly:

- \`led\` — 23-bit LED word decoded from the shift register pins (PB14 data, PB12 clk, PB13 latch)
- \`cv\` — pitch CV compare value written to TIMER1 CH0 (\`0x40000034\`); 255 counts/semitone, C2 at 6120
- \`gate\` — PB5 (1 = note sounding)
- \`accent\` — PB3 inverted (1 = accented note; the pin is active low)
- \`slide\` — PA3 (1 = slide/portamento)
- \`midi\` — bytes sent on USART0 (DIN MIDI OUT)
- \`eeprom\` — sha256 of the whole 64 KB EEPROM; images saved as \`*.bin\`

Time unit: 1 unit = ${UNIT} core cycles at 168 MHz = **0.5 ms** (2 units/ms); timestamps in \`u\`.

\`led_flash_mask\` lists LED bits that flash with the beat (here \`0x400000\`, the selected
pattern's LED) and are masked out by \`tools/trace_diff.mjs\`; all other bits must match exactly.

| file | what |
|---|---|
| \`panel_pitch.json\` | PATTERN WRITE panel script: PITCH MODE note entry, DOWN/UP octave modifiers, TIME MODE, WRITE/NEXT, ACCENT/UP/DOWN, FUNCTION, ACCENT/SLIDE section |
| \`play_pattern.json\` | PATTERN PLAY: START/STOP held ~125 units, then 1400 units of playback: CV/gate/accent/slide/LED edges and MIDI OUT bytes |
| \`boot_eeprom.bin/.json\` | EEPROM contents after blank-EEPROM boot (defaults + 64 patterns) |
| \`eeprom_panel.bin\`, \`eeprom_play.bin\` | EEPROM after each scenario |

## Re-recording

\`\`\`sh
cd /workspace/td3-re/emu && node record_golden.mjs /workspace/td3-base/traces
\`\`\`
`);
console.log('wrote README + traces to', outDir);
