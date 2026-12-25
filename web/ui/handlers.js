// Wire the TD-3 front panel to the stock-firmware board model (Unicorn WASM) and a WebAudio voice.
// Loaded before panel.js; exposes window.TD3Handlers synchronously, engine initialises on window load.
(() => {
"use strict";

const assetBase = /\/ui\/(?:index\.html)?$/.test(location.pathname) ? "../" : "./";

// Firmware key id -> LED bit (table at flash 0x0800D82C; only LEDs drawn on this panel).
const LED_MAP = [
  ["startStop", 0x4], ["pitchMode", 0x10], ["function", 0x8],
  ["c", 0x400000], ["cs", 0x200000], ["d", 0x100000], ["ds", 0x80000], ["e", 0x40000],
  ["f", 0x20000], ["fs", 0x10000], ["g", 0x8000], ["gs", 0x4000], ["a", 0x2000],
  ["as", 0x1000], ["b", 0x800], ["c2", 0x400],
  ["down", 0x200], ["up", 0x100], ["accentKey", 0x40], ["timeMode", 0x80], ["slide", 0x20],
];

// ADC values that land in each firmware decoder band.
const MODE_ADC = [0xc00, 0x900, 0x600, 0x200]; // Track write, Track play, Pattern play, Pattern write
const GROUP_ADC = [0x180, 0x400, 0x600, 0x800, 0x9f0, 0xbf0, 0xe00];

// Minimum emulated hold before a tap releases. Delayed commands (START/STOP, CLEAR, BACK) need
// ~75 ms emulated = 12.6M cycles; WRITE/NEXT must stay short so a click remains a tap.
const MIN_HOLD = { 0: 18e6, 1: 18e6, 22: 18e6, 23: 3.5e6 };
const DEFAULT_HOLD = 6e6;

let board = null, running = false, uc = null, snapshot = null;
let audio = null;
let held = new Set();          // keys whose pointer/keyboard is currently down
const downAt = new Map();      // key -> emulated cycle count when pressed
const releaseAt = new Map();   // key -> emulated cycle count at which to release
let cvNow = 0, gateNow = 0, accentNow = 0, slideNow = 0, prevGate = 0;

const ui = () => window.TD3UI || {};

function bpmToAdc(bpm) {
  if (bpm <= 40) return 0x10;
  if (bpm <= 120) return Math.round((bpm - 40) * 0x7d2 / 0x50);
  return Math.round(0x7f0 + (bpm - 120) * 0x7f1 / 0xb4);
}

function applyAdc() {
  if (!board) return;
  const u = ui();
  const mode = u.selectors?.mode?.get?.() ?? 0;
  const group = u.selectors?.group?.get?.() ?? 0;
  const tempo = u.knobs?.tempo?.get?.() ?? 0.5;
  board.adcChannels[0] = bpmToAdc(40 + tempo * 260);
  board.adcChannels[1] = GROUP_ADC[group] ?? GROUP_ADC[0];
  board.adcChannels[2] = MODE_ADC[mode] ?? MODE_ADC[0];
}

function pressKey(key) {
  if (!board) return;
  releaseAt.delete(key);
  board.setKey(key, 1);
  downAt.set(key, board.insnTotal);
}

function releaseKey(key) {
  if (!board) return;
  const start = downAt.get(key) ?? board.insnTotal;
  const min = MIN_HOLD[key] ?? DEFAULT_HOLD;
  downAt.delete(key);
  releaseAt.set(key, Math.max(board.insnTotal, start + min));
}

function processReleases() {
  if (!board) return;
  for (const [key, at] of [...releaseAt]) {
    if (board.insnTotal < at) continue;
    if (held.has(key)) continue; // still physically held (e.g. shift-click latch)
    releaseAt.delete(key);
    board.setKey(key, 0);
  }
}

function updateLeds() {
  if (!board || !window.TD3UI?.setLed) return;
  const w = board.ledWord >>> 0;
  for (const [id, mask] of LED_MAP) window.TD3UI.setLed(id, (w & mask) !== 0);
}

// ---- WebAudio voice driven by the emulated panel pins --------------------------------
function makeCurve(drive) {
  const n = 1024, c = new Float32Array(n), k = Math.tanh(drive) || 1;
  for (let i = 0; i < n; i++) {
    const x = (i * 2) / (n - 1) - 1;
    c[i] = Math.tanh(drive * x) / k;
  }
  return c;
}

function ensureAudio() {
  if (audio) { audio.ctx.resume?.().catch(() => {}); return; }
  const AC = window.AudioContext || window.webkitAudioContext;
  if (!AC) return;
  const ctx = new AC();
  const osc = ctx.createOscillator();
  osc.type = "sawtooth";
  osc.frequency.value = 65.4;
  const pre = ctx.createGain();
  const shaper = ctx.createWaveShaper();
  shaper.oversample = "2x";
  const toneFilter = ctx.createBiquadFilter();
  toneFilter.type = "highshelf";
  toneFilter.frequency.value = 400;
  const filt = ctx.createBiquadFilter();
  filt.type = "lowpass";
  filt.Q.value = 10;
  filt.frequency.value = 700;
  const vca = ctx.createGain();
  vca.gain.value = 0.0001;
  const master = ctx.createGain();
  master.gain.value = 0.0001;
  const an = ctx.createAnalyser();
  an.fftSize = 2048;
  osc.connect(pre); pre.connect(shaper); shaper.connect(toneFilter); toneFilter.connect(filt);
  filt.connect(vca); vca.connect(master); master.connect(an); master.connect(ctx.destination);
  window.audioRms = () => {
    const buf = new Float32Array(an.fftSize);
    an.getFloatTimeDomainData(buf);
    let s = 0; for (const x of buf) s += x * x;
    return Math.sqrt(s / buf.length);
  };
  window.__audio = { ctx, osc, pre, shaper, toneFilter, filt, vca, master, analyser: an };
  audio = window.__audio;
  audio.last = {};
  osc.start();
  ctx.resume?.().catch(() => {});
}

function audioParams() {
  const u = ui();
  const k = (id, d = 0.5) => u.knobs?.[id]?.get?.() ?? d;
  const sw = (id) => u.switches?.[id]?.get?.() ?? 0;
  return {
    cut: 100 * Math.pow(60, k("cutoff")),
    res: 24 * k("resonance"),
    envm: 3 * k("envelope"),
    dec: 0.03 + 1.17 * k("decay"),
    accent: k("accent"),
    dist: k("distortion"),
    distOn: sw("distortionOn"),
    tone: k("tone"),
    level: k("level"),
    vol: k("volume"),
    tune: (k("tune") - 0.5) * 100,
    wave: sw("waveform") ? "square" : "sawtooth",
  };
}

function applyAudioParams(p) {
  if (!audio) return;
  const t = audio.ctx.currentTime, last = audio.last;
  if (last.wave !== p.wave) { audio.osc.type = p.wave; last.wave = p.wave; }
  audio.osc.detune.setTargetAtTime(p.tune, t, 0.01);
  audio.pre.gain.setTargetAtTime(0.15 + 0.85 * p.level, t, 0.02);
  audio.toneFilter.gain.setTargetAtTime((p.tone - 0.5) * 24, t, 0.02);
  audio.filt.Q.setTargetAtTime(p.res, t, 0.02);
  if (last.cut !== p.cut) {
    last.cut = p.cut;
    audio.filt.frequency.setTargetAtTime(p.cut, t, 0.03);
  }
  audio.master.gain.setTargetAtTime(p.vol, t, 0.04);
  const driveKey = p.distOn ? p.dist.toFixed(3) : "off";
  if (last.driveKey !== driveKey) {
    last.driveKey = driveKey;
    audio.shaper.curve = p.distOn && p.dist > 0.005 ? makeCurve(1 + 25 * p.dist) : null;
  }
}

function cvToFreq(cv) {
  const semis = (cv - 6120) / 255; // C2 (note 0x18 = MIDI 36) at CV 6120
  return Math.min(1200, Math.max(20, 65.406 * Math.pow(2, semis / 12)));
}

function audioStep() {
  if (!board) return;
  // PB5 gate (high), PB3 accent (active low), PA3 slide (high), TIMER1 CH0 pitch CV.
  const octlB = (board.gpio?.[1]?.octl ?? 0) >>> 0;
  gateNow = (octlB >>> 5) & 1;
  accentNow = ((octlB >>> 3) & 1) === 0 ? 1 : 0;
  slideNow = ((board.gpio?.[0]?.octl ?? 0) >>> 3) & 1;
  cvNow = (board.timers?.[0x40000000]?.chcv?.[0] ?? 0) >>> 0;
  if (!audio) { prevGate = gateNow; return; }
  const p = audioParams();
  applyAudioParams(p);
  const t = audio.ctx.currentTime;
  const f = cvToFreq(cvNow);
  const accAmt = 0.55 + 0.45 * p.accent;
  const lvl = accentNow ? accAmt : 0.55;
  if (gateNow && !prevGate) {
    if (slideNow) audio.osc.frequency.setTargetAtTime(f, t, 0.05);
    else audio.osc.frequency.setValueAtTime(f, t);
    audio.vca.gain.cancelScheduledValues(t);
    audio.vca.gain.setValueAtTime(Math.max(0.0001, audio.vca.gain.value), t);
    audio.vca.gain.linearRampToValueAtTime(lvl, t + 0.003);
    audio.filt.Q.setTargetAtTime(p.res + (accentNow ? 4 : 0), t, 0.02);
    audio.filt.frequency.cancelScheduledValues(t);
    const peak = Math.min(10000, p.cut * (1 + p.envm * (accentNow ? 1.7 : 1)));
    audio.filt.frequency.setValueAtTime(peak, t);
    audio.filt.frequency.setTargetAtTime(p.cut, t + 0.01, (p.dec * (accentNow ? 0.6 : 1)) / 2.5);
  } else if (!gateNow && prevGate) {
    audio.vca.gain.cancelScheduledValues(t);
    audio.vca.gain.setTargetAtTime(0.0001, t, Math.max(0.01, p.dec * 0.55));
  } else if (gateNow) {
    if (slideNow) audio.osc.frequency.setTargetAtTime(f, t, 0.05);
    else audio.osc.frequency.setTargetAtTime(f, t, 0.003);
  }
  prevGate = gateNow;
}

window.TD3Handlers = {
  onButtonDown(id, key) {
    ensureAudio();
    held.add(key);
    pressKey(key);
  },
  onButtonUp(id, key) {
    held.delete(key);
    releaseKey(key);
  },
  onKnob(id, value) {
    if (id === "tempo") applyAdc();
    if (audio) audioStep();
  },
  onSelector(id, index, label) {
    applyAdc();
  },
  onSwitch(id, index, label) {
    if (audio) audioStep();
  },
  onJack(id) {
    // Jacks are panel decoration in the browser emulator; FILTER IN/SYNC IN can't be
    // patched without a second signal source.
  },
};

// Browsers need a user gesture before WebAudio can make sound; start on any panel interaction.
window.addEventListener("pointerdown", () => { try { ensureAudio(); } catch (_) {} }, { capture: true, passive: true });
window.addEventListener("keydown", () => { try { ensureAudio(); } catch (_) {} }, { capture: true });

function showError(msg) {
  console.error("[td3]", msg);
  if (document.getElementById("td3-error")) return;
  const d = document.createElement("div");
  d.id = "td3-error";
  d.textContent = "TD-3 emulator failed to load: " + msg;
  Object.assign(d.style, {
    position: "fixed", left: "12px", right: "12px", bottom: "12px", zIndex: 10,
    padding: "10px 14px", borderRadius: "8px", background: "#3a1515", color: "#ffd8d8",
    font: "14px/1.4 system-ui, sans-serif", boxShadow: "0 4px 18px rgba(0,0,0,.4)",
  });
  document.body.appendChild(d);
}

function loadScript(src) {
  return new Promise((resolve, reject) => {
    const s = document.createElement("script");
    s.src = src;
    s.onload = resolve;
    s.onerror = () => reject(new Error("could not load " + src));
    document.head.appendChild(s);
  });
}

function scheduleFrame() {
  if (document.hidden) setTimeout(frame, 60); else requestAnimationFrame(frame);
}

function frame() {
  if (!running) return;
  const t0 = performance.now();
  board.setWatchdog(500);
  while (performance.now() - t0 < 9) {
    if (!board.runCycles(20000)) {
      running = false;
      showError(board.lastError || "runCycles failed");
      break;
    }
  }
  board.setWatchdog(0);
  if (!running) return;
  processReleases();
  updateLeds();
  audioStep();
  scheduleFrame();
}

async function start() {
  try {
    await loadScript(new URL(assetBase + "unicorn_arm.js", location.href).href);
    if (!window.MUnicorn) throw new Error("MUnicorn missing from unicorn_arm.js");
    const { TD3Board } = await import(new URL(assetBase + "td3emu.js", location.href).href);
    const [imgBuf, snapResp] = await Promise.all([
      fetch(assetBase + "stock.bin", { cache: "no-cache" }),
      fetch(assetBase + "snapshot.json", { cache: "no-cache" }),
    ]);
    if (!imgBuf.ok) throw new Error("stock.bin HTTP " + imgBuf.status);
    if (!snapResp.ok) throw new Error("snapshot.json HTTP " + snapResp.status);
    const img = new Uint8Array(await imgBuf.arrayBuffer());
    snapshot = await snapResp.json();
    uc = await window.MUnicorn();
    board = new TD3Board(uc);
    board.init(img, { log: (m) => console.log("[board]", m) });
    board.loadState(JSON.parse(JSON.stringify(snapshot)));
    window.board = board;
    applyAdc();
    // Keys pressed while the engine was loading become live now.
    for (const key of held) pressKey(key);
    running = true;
    window.td3Ready = true;
    document.documentElement.dataset.td3 = "ready";
    scheduleFrame();
  } catch (e) {
    showError(e && e.stack || e);
    document.documentElement.dataset.td3 = "error";
  }
}

window.TD3Engine = {
  get board() { return board; },
  get audio() { return audio; },
  get running() { return running; },
  cv: () => cvNow, gate: () => gateNow, accent: () => accentNow, slide: () => slideNow,
};

if (document.readyState === "complete") start();
else window.addEventListener("load", start, { once: true });
})();
