# TD-3 reverse engineering + custom firmware + browser emulator

Working tree for reverse-engineering the Behringer TD-3 (GD32F350, Cortex-M4) firmware,
building a custom firmware image, and running both in a browser emulator.

Everything in `ghidra_out/` and `web/` was produced from the *official* Behringer 1.3.7
`.syx` update, decoded to a 45,764-byte flat image (`fw/td3_1.3.7_app.bin`,
sha256 `c9c90f71…c1cf`, exactly the hash in the jamtronix wiki).

## Layout

| path | what |
|---|---|
| `fw/td3_1.3.7_official.syx` | official update file downloaded from Music Tribe's S3 bucket (`07a742e3…`) |
| `fw/td3_1.3.7_app.bin` | decoded application image, load address `0x08002800` |
| `td3fw.py` | decode / encode TD-3 `.syx` firmware files (byte-identical round-trip of 1.3.7) |
| `ghidra_proj/`, `ghidra_scripts/`, `ghidra_out/` | Ghidra 12.2 project, `DumpAll.java`, 359 decompiled functions + `functions.tsv` |
| `custom-fw/` | from-scratch firmware source, linker script, build + `td3-custom-0.1.syx` |
| `unicorn.js/` | Unicorn.js built from source with the ARM Thumb IT-state fixes (see below) |
| `web/` | browser emulator (index.html + `unicorn_arm.js` + `fw.bin` + `custom.bin`) |
| `p6.mjs` | Node bring-up harness used to find the emulator patches |

## `.syx` format (confirmed)

From the jamtronix wiki, plus one correction from rv0's flasher `core.js`:

- frames are `F0 00 20 32 00 01 0A <cmd> … F7`; first frame `03 30` puts the TD-3 in its loader.
- header (`cmd 0x0A`): length (28-bit LE7), then a **28-bit sum of all image bytes** (this is the
  field the wiki left open — it is literally `sum(img) % 2**28`), then `P0DTD\0`, `TD-3\0`, 3 version bytes.
- blocks (`cmd 0x0B`): block number, then 512 wire bytes carrying 256 image bytes as one nibble per
  byte in bits 2..5 (high nibble first).

`td3fw.py decode|encode|info` implements it; re-encoding the decoded 1.3.7 image reproduces the
official 92 KB `.syx` byte-for-byte.

## What Ghidra showed (stock 1.3.7)

- loader `0x08000000–0x080027FF` (10 KB, never in an update file); app `0x08002800–0x0800DAC3`.
- reset vector `0x08002A91` → `SystemInit` at `0x080088D0` (RCC setup) → C runtime init (LZ-compressed
  .data block decompressor at `0x0800298C`) → `main` at `0x0800B4E8`.
- `main` first writes `SCB->VTOR = 0x08002800` (`0x080040D8`), then **flash protection check**
  (`0x080040B0`): reads option bytes at `0x1FFFF804` and `FMC_OBSTAT (0x4002201C) & 6`; if level != 1
  it programs option bytes and calls `NVIC_SystemReset` (`0x0800ADF4`). Emulator fakes level 1.
- `SystemClock_Config` at `0x0800BA90`: HSE on → wait HSERDY → PLL on → wait PLLRDY → SW=PLL → wait SWS.
- ADC self-calibration at `0x0800AE18` (writes `ADC_CTL 0x40012408` bits 3/4 and polls them clear).
- USB init (`0x50000000` register block) waits on RAM flags at `0x2000002C` set/cleared through ISRs
  (`0x0800B000`, `0x0800B09C`).
- `main` init chain configures GPIO (`0x48000000`), timers, USART0 (`0x40013800`) etc. and ends in an
  I2C **bit-banged EEPROM** driver on GPIOB (`0x48000400`) — `0x08004910/492C/4994/49EC`, the main
  panel/settings loop.
- pitch CV is the TIMER1 CH0 compare register at `0x40000034`; a second PWM compare at `0x40012C34`
  is the MO's filter-cutoff CC74 path.

## Emulator

`web/` runs the real ARM image on Unicorn 2.1.4 compiled to WASM (Emscripten), via
`@alexaltea/unicorn-js` rebuilt from source:

- The stock build (`unicorn.js/dist/unicorn_arm.js`) had the Unicorn ARM Thumb stale-`ITSTATE`
  bugs (unicorn #2309 / #853): any memory or code hook mid-TB leaves the IT mask dirty and
  corrupts flags; it also breaks boot. Fixed by building `AlexAltea/unicorn.js` with
  unicorn-engine PR #2344 (`cputlb.c` hook-state fix) and PR #2459 (`unicorn_vtlb.c` IT fix).
  `qemu/softmmu/unicorn_vtlb.c` and `qemu/accel/tcg/cputlb.c` carry those patches.
- Only narrow, scoped hooks are used (never a catch-all code/memory hook).

### Emulator-only patches to the stock image (not for real hardware)

| addr | bytes | why |
|---|---|---|
| `0x0800BA90` | `70 47` (`bx lr`) | skip `SystemClock_Config` (RCC preset: HSI/HSE/PLL ready, SW=PLL) |
| `0x0800B0AC` | `00 bf` | skip wait for USB ISR flag on `0x2000002C` |
| `0x0800B014` | `00 bf` | second USB ISR flag wait |
| `0x0800AE26` | `00 bf` | skip ADC calibration bit3 poll |
| `0x0800AE34` | `00 bf` | skip ADC calibration bit4 poll |

Preset registers: `RCC_CR=0x03030003`, `RCC_CFGR=0x0a`, `FMC_OBSTAT=2`, option bytes
`SPC=0x00BB`, `USER=0x00FF`.

Result: the stock image boots in the browser to its main init/panel-IO loop (verified in a
real browser, ~9M instructions). It then spins in the GPIO bit-bang EEPROM code because GPIO,
interrupts, timers and audio are not modelled yet.

## Custom firmware

`custom-fw/` is a minimal **from-scratch** image (GCC 15 arm-none-eabi, 146 bytes):

```sh
cd custom-fw
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -Os -nostdlib -ffreestanding \
  -Wl,-T,linker.ld -Wl,--build-id=none -o fw.elf main.c startup.S
arm-none-eabi-objcopy -O binary fw.elf fw.bin
cd .. && python3 td3fw.py encode fw/td3_1.3.7_official.syx custom-fw/fw.bin \
  custom-fw/td3-custom-0.1.syx --version 40.0.0
```

It has its own vector table (SP `0x20001A20`, reset `0x08002884`), writes a marker at
`0x20000004`, and ramps the pitch-PWM compare register `0x40000034`. `test_emu.mjs` runs it in
Unicorn (PWM ramps, marker ok), and the browser page's "Boot custom fw 0.1" button runs the same
binary. The `.syx` is a valid update file the stock loader accepts (header version `40.0.0`).

## Full board model (zero-patch boot) — `emu/td3emu.mjs`

`emu/td3emu.mjs` is a JS model of the GD32F350 board around Unicorn, and with it the **stock 1.3.7
image now boots with no firmware patches** and keeps running its real main superloop. In `emu/`:

- `td3emu.mjs` — the board model (memory map, MMIO hooks, peripherals, exception delivery, snapshot).
- `run.mjs` — cold boot to the main loop + timing dump; `mksnap.mjs` writes `snapshot.json`
  (boot state at the main loop entry) so probes/pages start instantly.
- `probe.mjs`, `expkeys.mjs`, `expmodes.mjs`, `exppitch.mjs`, `expstart.mjs` — reverse-engineering
  probes used to identify keys, knobs, LEDs and pitch output; `dis.py`, `peek.mjs`, `findlit.mjs`,
  `dump.mjs`, `ps.mjs`, `psb.mjs` — small binary inspection helpers.

What the model implements:

- **Clock/cores**: Cortex-M4 at the firmware's own clock scale; SysTick (1 kHz, `RVR=167999`), all
  GPR timers (`0x40000000/0400/1000/2000/12C00/14000/14400/14800`) with PSC/CAR/INTF/DMAINTEN and
  IRQ pending. 84 MHz / 168 MHz-equivalent cycle accounting (`CORE_HZ`).
- **Exceptions in software**: Unicorn MCLASS has no NVIC, so `deliverException()` does Cortex-M
  exception entry/return by hand (stack 8-word frame, `LR=0xFFFFFFF9`, vector fetch at
  `VTOR + 4*(16+irq)`, run handler with `emu_start` and catch `UC_ERR_EXCEPTION` at `bx lr`,
  restore frame). The saved return address must come from our resume PC, *not* from
  `ARM_REG_PC` (after an exception return Unicorn's PC register still holds `0xfffffff8` — real bug
  that caused a crash when two IRQs were serviced back-to-back). VTOR starts at `0x08002800`
  (the loader enters the app with VTOR set).
- **RCC / FMC**: ready flags and SWS computed from enables; `FMC_OBSTAT=2` (level 1); option bytes.
  No clock-config patch needed now.
- **GPIO** (GD32F3x0 register map; BOP/BC/OCTL/TG semantics, ISTAT compute from output latch,
  pull-ups high, input override).
- **I²C EEPROM** on GPIOB PB10 (SCL) / PB11 (SDA), bit-banged by firmware: pin-level slave state
  machine (START/STOP on bus-line edges, MSB-first bytes, ACK/NACK, 16-bit memory address,
  write/read with auto-increment, 64 KB array initialised to 0xFF). On blank EEPROM the firmware
  initialises 64 patterns and writes defaults to `0x3080` (`A5 00 00 0C 02 02 FF 00 01 60 02 00`).
- **Key matrix**: 24 keys as 8 scan blocks × 3 columns, columns on PB0..PB2 (active low), row
  selector clocked by a PA6 rising edge (external 8-step counter), read by `FUN_08005c08`.
  `scanBlock` starts at 7 so first pulse reads block 0. Block/col → key id table is in
  `td3emu.mjs` (derived from the per-key calls at `FUN_08004f5c`/`FUN_08005bc8`).
- **ADC + DMA**: continuous scan mode feeds ADC_IN0..2 through DMA ch0 into RAM ring buffer
  `0x20000cf4` (24 halfwords), averaged by `FUN_08002c54` → `0x200003dc/e0/e4`. Driver calls
  `adcConvert()` every 4000 core cycles while ADCON+CTN are set; conversions complete
  calibration/start bits immediately. Channel roles (from decoders `FUN_08007908`, `FUN_0800798c`,
  and the unlisted decoder at `0x08007820`):
  - **IN0 = TEMPO**: 0..0xFE1 → 40..300 BPM (`<0x1e`→40, `<0x7f0`: `v*80/2002+40`, else
    `(v-0x7f0)*180/2033+120`).
  - **IN1 = TRACK/PATTERN GROUP**, 7 bands: `<0x300, <0x500, <0x6ff, <0x8fe, <0xafd, <0xcfc, ≥`.
  - **IN2 = MODE**, 4 bands: `<0x4a0`→state 3, `<0x7a0`→2, `<0xb00`→1, else 0.
    Behaviour: state 3 = **PATTERN WRITE**, 2 = PATTERN PLAY, 1 = TRACK PLAY, 0 = TRACK WRITE.
- **LEDs**: 23-bit LED word in RAM `0x20000398`; shifted out LSB-first through an external shift
  register: **PB14 data, PB12 clock (rising edge), PB13 latch** (`FUN_08005fa8/5fe4/5fcc`,
  `FUN_08006008`). The emulator decodes the pin writes back into `ledWord`. Key id → LED bit table
  (from flash `0x0800D82C`): 0→0x1, 1→0x4, 2→0x10, 3→0x8, 4→0x400000, 5→0x200000, 6→0x100000,
  7→0x80000, 8→0x40000, 9→0x20000, 10→0x10000, 11→0x8000, 12→0x4000, 13→0x2000, 14→0x1000,
  15→0x800, 16→0x400, 17→0x200, 18→0x100, 19→0x40, 20→0x80, 21→0x20, 22→0x2, 23→0x3.
- **Audio outputs**: pitch CV = TIMER1 CH0 compare `0x40000034`: pitch table in RAM `0x20000c7c`
  is linear in the note byte (`0x3060 + 255*(note-0x0c)`), the emitted CV is `table - 9324`
  (uncalibrated default) so **255 counts per semitone, C (`note 0x18`, MIDI 36/C2) at CV 6120**.
  Verified on note entry in PITCH MODE (key id 2): C 6120, D 6630, E 7140, F 7395, G 7905,
  A 8415, B 8925, C' 9180 (note byte `0xA4` = 0x24|top-C bit). **Gate = PB5** (GPIOB BOP/BC
  `0x48000418`/`0x48000428` bit 0x20), **accent = PB3** (bit 0x8, active low: cleared on accented
  notes, set on normal ones), **slide = PA3** (GPIOA bit 0x8, high = portamento). Verified against
  the step player `FUN_08008004`. Second PWM compare `0x40012C34` (TIMER0 CH0) is the CC74 cutoff
  path on one board variant.
- **USART0 (DIN MIDI OUT)**: GD32F4-style layout — STAT0 at `0x1C` (TC bit 6, TBE bit 7),
  STAT1 `0x20`, DATA at `0x28`; helpers `FUN_0800C20E` (poll flags) / `FUN_0800C1BC` (write DATA).
  Playback sends `FA` on start, `F8` clocks (24 ppqn, one per TIMER13 tick), and note on/off with
  velocity `0x50` (normal) / `0x70` (accent). Captured bytes live in `board.midiTx`; the page shows
  them. (An earlier model put STAT0 at 0x00 / DATA at 0x04, which made every MIDI write poll bit 6
  forever — that was the START/STOP "hang".)
- **USB**: stubbed register file; USB device not modelled yet.
- **Sequencer playback**: START/STOP (key 1, held ≥75 ms) → `FUN_08005F58` → `FUN_08007EA4`
  enables TIMER13 (24 ppqn), loads the working pattern at `0x20000D54` and steps it in
  `FUN_08008004`; TIMER14 ISR (`FUN_08008C2C`) does glide/portamento on the CV.
  Pattern buffer layout (`0x20000D54`, 0x38 bytes): 0 flag, 1–16 pitches, 17–32 accent flags,
  33–48 slide flags, 0x31 triplet, 0x32 steps, 0x34–35 note-start mask (u16), 0x36–37 rest mask.
- **Snapshot**: `saveState()/loadState()` serialise all JS peripheral state + RAM + registers;
  `snapshot.json` (~135 KB) restores the main-loop state instantly.

### Key ids (all 24)

- Keyboard: ids `4..16` = C, C#, D, D#, E, F, F#, G, G#, A, A#, B, C (chromatic; whites are
  `4,6,8,9,11,13,15,16` = the printed 1–8 / notes C D E F G A B C; blacks are `5,7,10,12,14` =
  DEL INS CH COPY PASTE).
- `0` = **CLEAR** (75 ms hold; calls `FUN_08002FBC`), `1` = **START/STOP** (75 ms hold;
  `FUN_080083AC` checks its key state → start/stop), `2` = **PITCH MODE**, `3` = **FUNCTION**.
- `17` = **DOWN**, `18` = **UP** (held with a note key: ±12 semitones; LEDs light while held),
  `19` = **ACCENT** (A; in TIME MODE = REST), `20` = **TIME MODE**, `21` = **SLIDE** (B),
  `22` = **BACK** (75 ms hold), `23` = **WRITE/NEXT** (75 ms hold; steps & plays the note).
- The 75 ms keys act after a 15-tick countdown while held (command struct at `0x20000C0C`:
  cmd/arg/arg2/countdown; START/STOP arg2=2, CLEAR arg2=1, BACK/WRITE-NEXT cmd 1/2). A short tap
  does nothing — which is why probing them with 50 ms presses showed no effect.

## Browser page (new front panel)

`web/ui/` is a photo-accurate TD-3 front panel (SVG picture + HTML hit targets) wired to the real
image + board model + snapshot by `web/ui/handlers.js`. It loads `unicorn_arm.js`/`td3emu.js` and
the stock image/snapshot relative to the page (`../` for local use under `web/ui/`, `./` for the
published `/emu/` page), runs the stock firmware's main loop, and provides:

- MODE / TRACK-GROUP / TEMPO controls writing the three ADC channels; all 24 keys driving the key
  matrix (taps are auto-held for emulated cycles so the 75 ms countdown fires; shift-click or
  right-click latches a button for two-key combos); 21 panel LEDs updated from the firmware's
  23-bit LED shift register.
- An AudioWorklet voice driven by the firmware's own outputs (see `web/audio/`): the pure-DSP
  core (`td3-voice.js`) runs inside an AudioWorkletProcessor for sample-accurate synthesis, with
  a fallback WebAudio node graph when worklets are unavailable. Frequency tracks pitch CV
  (C2=65.4 Hz at CV 6120, 255 counts/semitone), envelope is gated by PB5, accent (PB3 active low)
  boosts level & filter env, and PA3 (slide) controls glide. Panel knobs/switches (cutoff,
  resonance, envelope, decay, accent, distortion, tone, level, volume, tune, waveform,
  distortion on/off) are the analog controls modelled in the voice; audio starts on the first
  panel interaction because of browser autoplay rules.
- `web/` assets needed by the page: `td3emu.js` (copy of `emu/td3emu.mjs`), `snapshot.json`,
  `stock.bin`, `unicorn_arm.js`, plus `web/ui/fonts/`.

The debug page `web/td3.html` (ADC selector, key list, MIDI OUT display, Random pattern button) is
still available during development; `web/index.html` is the old patched boot harness.

## GitHub Pages site

- `site/index.html` — landing page (paper/ink style, same family as the fm1 sites).
- `site/notes/index.html` — the reverse-engineering / board-model notes.
- `web/ui/` — the front-panel emulator (HTML/SVG/CSS/JS + hand-wired `handlers.js`), published as
  the site's `/emu/` page by `tools/publish_site.sh` (together with `td3emu.js`, `snapshot.json`,
  `stock.bin`, `unicorn_arm.js` and the panel fonts). `web/td3.html` remains as the debug page.
- `tools/publish_site.sh` — assembles `build/site` and force-pushes it to `gh-pages`:
  `cd web && ...` not needed; just run `tools/publish_site.sh` from the repo root.
- Live at <https://garyburton.github.io/td3-re/> (emulator: `/td3-re/emu/`).

## What is still missing (next milestones)

1. Speed: ~7–13 M cycles/s in Node, ~3–4 M/s in the browser page against 168 MHz needed for real
   time (~40× slow-motion wall time; emulated timing is correct). Needs optimising hot MMIO hooks /
   the delay-loop timer reads, or a native build, before it is real-time listenable.
2. USB MIDI device model + USART0 RX (DIN MIDI in: notes in PITCH MODE, MIDI/USB clock sources,
   SysEx read/write `77`/`78`).
3. Settings pages (sync via BACK+WRITE/NEXT, channel via FUNCTION+CH) and track modes now have
   C-port parity traces in `td3-base`; remaining panel work is tap write, calibration/service
   modes (tuning tone, panel test, calibration) and external-clock waiting when source != INT.
4. Pitch CV float calibration path (`FUN_0800D3A4`) and second board variant (CC74 PWM on TIMER0).
5. Audio polish: real 303 envelope/filter curves, distortion.
6. Custom firmware: port the sequencer/pattern logic from the decompiled functions (or n0nx0x2
   concepts) onto a clean HAL.

## Run

```sh
cd web && python3 -m http.server 8123     # open http://localhost:8123/ui/ (front panel) or /td3.html (debug)
node ../emu/run.mjs 9000                  # cold boot to main loop (slow, ~60 s)
node ../emu/mksnap.mjs                    # rebuild snapshot.json
node ../emu/probe.mjs                     # sample probes (see file)
```
