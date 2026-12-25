# TD-3 reverse engineering + browser emulator + custom firmware base

Working tree for reverse-engineering the Behringer TD-3 (GD32F350, Cortex-M4) firmware,
running the stock 1.3.7 image in a browser emulator, and building custom firmware on the
clean-room `td3-base` port (separate repo: `/workspace/td3-base`).

Everything in `ghidra_out/` and `web/` derives from the *official* Behringer 1.3.7 `.syx`
update, decoded to a 45,764-byte flat image (`fw/td3_1.3.7_app.bin`, sha256
`c9c90f71…c1cf`, matching the jamtronix wiki).

## Layout

| path | what |
|---|---|
| `fw/td3_1.3.7_official.syx` | official update file downloaded from Music Tribe's S3 bucket |
| `fw/td3_1.3.7_app.bin` | decoded application image, load address `0x08002800` |
| `td3fw.py` | decode / encode TD-3 `.syx` firmware files (byte-identical round-trip of 1.3.7) |
| `ghidra_out/`, `ghidra_scripts/`, `ghidra_proj/` | Ghidra 12.2 project, dump scripts, 359 decompiled functions + `functions.tsv` |
| `emu/td3emu.mjs` | full JS board model (GD32F350 peripherals around Unicorn) |
| `emu/snapshot.json` | stock main-loop boot snapshot used by the stock fallback/debug page |
| `emu/run.mjs`, `mksnap.mjs` | cold-boot timing dump and snapshot builder |
| `emu/record_*.mjs` | golden-trace recorders used by `td3-base` parity |
| `emu/dis.py` | small binary disassembly helper |
| `web/` | stock-fallback assets: `td3emu.js`, `unicorn_arm.js`, `snapshot.json`, `stock.bin`; shared front panel (`ui/`) and audio worklet (`audio/`) live in `td3-base/web/` |
| `web/td3.html` | stock-emulator debug page (keys/ADC/MIDI dump) |
| `site/`, `tools/publish_site.sh` | GitHub Pages landing/notes and site publisher |
| `pr2344.diff`, `pr2459.diff` | Unicorn ARM Thumb IT-state fixes used to build `unicorn_arm.js` (bench runtime `unicorn.js/` is ignored, not committed) |

## `.syx` format

- frames are `F0 00 20 32 00 01 0A <cmd> … F7`; first frame `03 30` puts the TD-3 in its loader.
- header (`cmd 0x0A`): length (28-bit LE7), then a **28-bit sum of all image bytes**, then
  `P0DTD\0`, `TD-3\0`, 3 version bytes.
- blocks (`cmd 0x0B`): block number, then 512 wire bytes carrying 256 image bytes as one nibble
  per byte in bits 2..5 (high nibble first).

`td3fw.py decode|encode|info` implements it; re-encoding the decoded 1.3.7 image reproduces the
official 92 KB `.syx` byte-for-byte.

## Reverse-engineering map (stock 1.3.7)

Full details are in `site/notes/index.html` and `emu/td3emu.mjs`; key facts:

- loader `0x08000000–0x080027FF`; app `0x08002800–0x0800DAC3`; reset vector `0x08002A91`.
- `SystemClock_Config` at `0x0800BA90` (168 MHz from HSI/PLL); ADC calibration at `0x0800AE18`;
  main at `0x0800B4E8` sets `VTOR=0x08002800`, checks flash protection, then runs the panel loop.
- I2C EEPROM is bit-banged on GPIOB PB10 (SCL) / PB11 (SDA), 16-bit memory address; blank boot
  fills 64 patterns and writes settings defaults at `0x3080`.
- Key matrix: PA6 row-clock, PB0..PB2 active-low columns, 8 blocks × 3 = 24 keys.
- ADC IN0..2 → DMA ch0 24-halfword ring → averaged into TEMPO / GROUP / MODE.
- LED shift: PB14 data, PB12 clock rising edge, PB13 latch, 23 bits LSB-first.
- Pitch CV TIMER1 CH0 `0x40000034` (255 counts/semitone, C at 6120); gate PB5, accent PB3
  active-low, slide PA3.
- USART0 MIDI OUT: STAT0 `0x1C` (TC 6, TBE 7), STAT1 `0x20`, DATA `0x28`.
- USB FS device: DWC2-style controller at `0x50000000`, MIDI class + SysEx `77`/`78`/`75`/`76`.

## Emulator

The published `/emu/` page on this repo runs the **stock 1.3.7 image on the Unicorn board
model** by default. The shared front panel/audio assets and `handlers.js` live in `td3-base`;
`tools/publish_site.sh` injects `window.TD3_DEFAULT_STOCK = true` into the published page.
The clean-room `td3-base` WASM engine is available at `/emu/?base=1` (and at its own site,
<https://garyburton.github.io/td3-base/emu/>).

The pure-DSP 303-style voice worklet lives in `td3-base/web/audio/`; see its `README.md`.

Board model specifics (stock fallback and golden-trace oracle):

- Cortex-M4 at 84 MHz / 168 MHz-equivalent cycle accounting; SysTick 1 kHz (`RVR=167999`);
  timers with PSC/CAR/INTF/IRQ; software NVIC exception delivery around Unicorn MCLASS.
- GPIO (GD32F3x0 BOP/BC/OCTL/TG/ISTAT), bit-banged I2C EEPROM, key matrix, ADC+DMA ring,
  LED shift register, USART0 MIDI OUT, DWC2-style USB device register model with class control
  and endpoint traffic.
- Stock image boots with **no firmware patches**; snapshot restores the main-loop state.
- The stock Unicorn fallback is slow (~3–4 M cycles/s) versus the td3-base WASM engine.

## Browser pages

- Shared front panel/audio (`web/ui/`, `web/audio/`) and the site publisher/template live in
  `td3-base`; `td3-re/tools/publish_site.sh` packages them with this repo's landing/notes and
  stock fallback assets (`td3emu.js`, `snapshot.json`, `stock.bin`, `unicorn_arm.js`).
- `web/td3.html` — stock-emulator debug page (ADC selector, keys, MIDI OUT display).
- `site/` — landing page and RE notes, published by `tools/publish_site.sh` (which pulls the
  front panel/audio from `td3-base`, builds `td3-base --web`, and defaults this site to stock).

## Run

```sh
# from td3-re
cd web && python3 -m http.server 8123     # http://localhost:8123/td3.html (stock debug page)
node ../emu/run.mjs 9000                  # stock cold boot timing
node ../emu/mksnap.mjs                    # rebuild snapshot.json
tools/publish_site.sh                     # build site + td3-base wasm and force-push gh-pages
```

Live site: <https://garyburton.github.io/td3-re/> (emulator: `/emu/`).

## Custom firmware

Custom firmware lives in the separate `td3-base` repo (`base/`, `firmware/`, `build.sh --arm`,
`docs/DEVICE_BRINGUP.md`). It builds `.elf`/`.bin`/`.syx` and has full host parity plus an ARM
firmware smoke test against this repo's board model. The old `custom-fw/` prototype and early
patched boot harness were removed as superseded.
