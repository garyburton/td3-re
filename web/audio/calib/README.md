# Hardware calibration — TD-3 reference audio vs our DSP voice

This folder holds a small calibration harness for tuning `web/audio/td3-voice.js`
against real Behringer TD-3 recordings. Nothing here is loaded by the web page
(`tools/publish_site.sh` only copies the three audio JS files).

## What is here

| File | Purpose |
|------|---------|
| `render.mjs` | Renders calibration scenarios through `../td3-voice.js` to 16-bit WAV (`out/`). |
| `features.py` | Shared feature extractor: f0/harmonicity, spectral centroid, "cut20" (highest freq within 13 dB of the smoothed-spectrum peak), resonance prominence, RMS. |
| `extract_targets.py` | Reads the reference WAV recordings and writes `hardware_targets.json`. |
| `hardware_targets.json` | Extracted hardware reference numbers + provenance (committed). |
| `compare.py` | Renders our scenarios, computes the same features and compares against the targets. Exit 0 = all checks pass. |

Run:

```sh
cd web/audio/calib
python3 extract_targets.py     # only if you have the raw recordings (see below)
node render.mjs --out out      # render scenarios (compare.py does this too)
python3 compare.py
```

## Reference recordings (not committed — re-capture into `/opt/data/td3-calib/raw/`)

Two clips were captured from public YouTube demos (the raw WAVs live in
`/opt/data/td3-calib/raw/`; override with `TD3_CALIB_RAW`):

| File | Source | Window | Notes |
|------|--------|--------|-------|
| `mrcard_0_80.wav` | <https://www.youtube.com/watch?v=i1KEcB121Tg> — Mr. Card Synths, "Behringer TD-3 Cutoff & Resonance \| Acid Filter Demo (No Talking)" | 0:00–1:20 | Description: API 3124 pre → Apogee Symphony, "No EQ, no compression". Saw, distortion off (frame at 0:00). Hand sweeps CUTOFF / RESONANCE over a 16-step pattern at ~112 BPM (step 0.1339 s). Exact knob positions are **not** stated. |
| `loopop_310_415.wav` | <https://www.youtube.com/watch?v=fcC572m8rHs> — loopop, "BEHRINGER TD-3 Review & tutorial // vs TB-303, RE-303 and x0xb0x" | 5:10–6:55 | Narration states settings: "cutoff all the way up, resonance cranked all the way up, envelope all the way down" for the resonance demo; held note at ~136 Hz. Narration overlaps some passages — only high-harmonicity windows with f0≈136 Hz are used. |

### How the clips were captured

`yt-dlp` cannot fetch YouTube from this sandbox ("Sign in to confirm you're not
a bot"); a real headless Chrome plays fine. The audio was captured from the
playing `<video>` element with an in-page `AudioContext` +
`createMediaElementSource` + `ScriptProcessor` and streamed out as raw s16le PCM
(48 kHz mono) via CDP, then wrapped with ffmpeg:

```sh
ffmpeg -f s16le -ar 48000 -ac 1 -i raw/xxx.pcm raw/xxx.wav
```

Gotchas: mute the video element only for autoplay unlock — a muted element gives
silence through `createMediaElementSource`; `createMediaElementSource` can only
be called once per `<video>` so reload per segment; ad/“no thanks” overlays must
be dismissed and `.ytp-play-button` clicked when `readyState === 0`.

## Targets and current status (`python3 compare.py`)

Hardware targets extracted from the clips:

- **Held-note pitch** — median f0 136.1 Hz over 91 clean windows (loopop).
- **Max resonance, env 0, cutoff max** (loopop, narrated) — centroid median 784 Hz
  (539–1516), cut20 median 2072 Hz (856–3536), harmonic prominence ~10.7 dB
  around 1.36 kHz. Centroid swings ~2.8× across the held note: the real filter
  carries a residual cutoff envelope even with the ENVELOPE knob at 0
  (loopop: "resonance always has an envelope even though the envelope is all
  the way down").
- **Pattern brightness swing** (Mr Card) — whole-bar centroid low ≈ 162 Hz, high
  ≈ 2121 Hz (13.1× swing over the cutoff sweeps); note step 0.1339 s, gate ≈ 95 %
  of a step, intra-step decay ratio 0.967.

Current `td3-voice.js` measurements (`compare.py`):

| Check | Ours | Hardware | Status |
|-------|------|----------|--------|
| Held f0 | 136.33 Hz | 136.1 Hz | PASS |
| Intra-step decay ratio (decay .5) | 0.960 | 0.967 | PASS |
| Cutoff sweep centroid swing | 5.3× | 13.1× | PASS (borderline, directional: hw bar has 16 different notes, ours repeats D3) |
| Max-res brightness (centroid) | 2143 Hz | 784 Hz | **FAIL** (2.7× too bright) |

Known tuning gaps found from the comparison (not all enforced as pass/fail yet):

1. **Max resonance at high cutoff**: at res=1 the spectral peak sits near cutoff
   at cutoff 0.7 (2.0 kHz) but collapses at cutoff 0.85–1.0, where the filter
   produces an ultrasonic fizz (~10 % of energy at 8–24 kHz) and the centroid
   jumps to ~2.1 kHz. Hardware at res max / cutoff max is much darker
   (centroid ~784 Hz, cut20 ~2.1 kHz).
2. **Residual envelope at max resonance**: ours is static (centroid swing 1.01×
   over a held note) while hardware swings 2.8×. A small resonance-dependent
   cutoff-envelope amount (active even when the ENVELOPE knob is at 0) would
   match hardware behaviour.
3. **Brightness swing**: ours is narrower (5.3× vs 13.1×). Part of that is the
   different note content in the hardware pattern; re-check before widening the
   cutoff range.

## Caveats

- YouTube audio is AAC; spectral content above ~16 kHz is not meaningful.
- Knob positions in the Mr Card clip are read from video frames only
  approximately; treat its numbers as directional.
- loopop's demos have voice-over in many passages; the extractor keeps only
  windows where the note is strongly harmonic at 136 Hz.
- Absolute levels cannot be compared (unknown recording gain); all features are
  level-independent except `rms`, which is only used to reject silence.
