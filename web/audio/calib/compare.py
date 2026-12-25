#!/usr/bin/env python3
"""Compare our TD3Voice renders against the hardware targets extracted from the
reference videos (hardware_targets.json).

Run from this directory:  python3 compare.py
Renders are produced by `node render.mjs --out out` (compare.py runs it).
Exit code 0 if every CHECK passes, 1 otherwise. Informational rows do not fail.
"""
import json
import os
import subprocess
import sys
import numpy as np
from features import load_wav, analyze_windows, summarize, f0_harmonic, spectral_features

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "out")
TARGETS = json.load(open(os.path.join(HERE, "hardware_targets.json")))["targets"]
STEP = 0.1339
BAR = 16 * STEP
FAILED = []


def check(name, ok, detail):
    print(f"  [{'PASS' if ok else 'FAIL'}] {name}: {detail}")
    if not ok:
        FAILED.append(name)


def info(name, detail):
    print(f"  [info] {name}: {detail}")


def ratio_ok(a, b, lo, hi, label):
    r = a / b if b else float("inf")
    ok = lo <= r <= hi
    print(f"          {label}: ours={a:.1f} hw={b:.1f} ratio={r:.2f} (accept {lo}-{hi}x)")
    return ok


def bar_centroids(x, sr):
    nb = int((len(x) / sr) / BAR)
    cens = []
    for bi in range(nb):
        seg = x[int(bi * BAR * sr):int((bi + 1) * BAR * sr)]
        if len(seg) < BAR * sr * 0.9:
            break
        cens.append(spectral_features(seg[:16384], sr)["centroid"])
    return np.array(cens)


def step_decay_ratio(x, sr):
    ratios = []
    nb = int((len(x) / sr) / BAR)
    for bi in range(nb):
        for s in range(16):
            a = int((bi * BAR + s * STEP) * sr)
            seg = x[a:a + int(STEP * sr)]
            if len(seg) < int(STEP * sr * 0.9):
                continue
            r1 = np.sqrt((seg[int(0.015 * sr):int(0.045 * sr)] ** 2).mean())
            r2 = np.sqrt((seg[int(0.080 * sr):int(0.120 * sr)] ** 2).mean())
            if r1 > 0.001:
                ratios.append(r2 / r1)
    return float(np.median(ratios)) if ratios else 0.0


def main():
    print("rendering our scenarios ...")
    subprocess.run(["node", "render.mjs", "--out", OUT], check=True, stdout=subprocess.DEVNULL)

    # ---- 1. held-note f0 (loopop held note) ---------------------------------
    print("\n1. Held-note pitch")
    hw_f0 = TARGETS["loopop_held_note_f0"]["median"]
    x, sr = load_wav(os.path.join(OUT, "held_c1_r0_e0.wav"))
    seg = x[int(0.5 * sr):int(1.5 * sr)]
    f0, h = f0_harmonic(seg[: int(0.12 * sr)], sr)
    check("held f0 matches hardware note", abs(f0 - hw_f0) / hw_f0 < 0.03,
          f"ours f0={f0:.2f} Hz (harm {h:.2f}), hardware held-note median={hw_f0} Hz")

    # ---- 2. resonance max + envelope 0 brightness ---------------------------
    print("\n2. Resonance max, envelope 0, cutoff max (loopop narrated demo)")
    tgt = TARGETS["loopop_res_max_env0"]
    x, sr = load_wav(os.path.join(OUT, "held_c1_r1_e0.wav"))
    rows = analyze_windows(x, sr, win=0.25, hop=0.25, start=0.75, end=2.75, min_rms=0.001)
    ours = summarize(rows)
    info("hardware centroid", f"median={tgt['centroid']['median']:.0f} range {tgt['centroid']['min']:.0f}-{tgt['centroid']['max']:.0f}")
    info("ours centroid", f"median={ours['centroid']['median']:.0f} range {ours['centroid']['min']:.0f}-{ours['centroid']['max']:.0f}")
    info("hardware cut20", f"median={tgt['cut20']['median']:.0f} range {tgt['cut20']['min']:.0f}-{tgt['cut20']['max']:.0f}")
    info("ours cut20", f"median={ours['cut20']['median']:.0f} range {ours['cut20']['min']:.0f}-{ours['cut20']['max']:.0f}")
    info("hardware prominence", f"median={tgt['prom_db']['median']:.1f} dB @ {tgt['prom_hz']['median']:.0f} Hz")
    info("ours prominence", f"median={ours['prom_db']['median']:.1f} dB @ {ours['prom_hz']['median']:.0f} Hz")
    # Resonance brightness ballpark: our max-res voice should be brighter than
    # our low-res render but not off by more than ~2x from the hardware median.
    x0, sr = load_wav(os.path.join(OUT, "held_c1_r05_e0.wav"))
    r0 = summarize(analyze_windows(x0, sr, win=0.25, hop=0.25, start=0.75, end=2.75, min_rms=0.001))
    ok = ratio_ok(ours["centroid"]["median"], tgt["centroid"]["median"], 0.5, 2.0, "centroid")
    check("max-resonance brightness within 2x of hardware median", ok, "")
    info("resonance brightness lift (ours res1 vs res0.5)", f"{ours['centroid']['median']:.0f} vs {r0['centroid']['median']:.0f}")
    # hardware shows a wide centroid swing across the held note (residual cutoff
    # envelope at max resonance even with the envelope knob at 0)
    hw_swing = tgt["centroid"]["max"] / max(tgt["centroid"]["min"], 1)
    our_swing = ours["centroid"]["max"] / max(ours["centroid"]["min"], 1)
    info("centroid swing over the held note (hw: env-on-residual motion)",
         f"hw={hw_swing:.2f}x ({tgt['centroid']['min']:.0f}-{tgt['centroid']['max']:.0f}), ours={our_swing:.2f}x "
         f"({ours['centroid']['min']:.0f}-{ours['centroid']['max']:.0f}) - ours is static")

    # ---- 2b. resonance peak tracks cutoff ----------------------------------
    print("\n2b. Resonance peak position vs cutoff (res=1, env=0)")
    for f_name, cut in [("held_c07_r1_e0", 0.7), ("held_c085_r1_e0", 0.85)]:
        xx, ss = load_wav(os.path.join(OUT, f_name + ".wav"))
        fr = xx[int(1.0 * ss):int(1.4 * ss)]
        sp = np.abs(np.fft.rfft(fr * np.hanning(len(fr)))) ** 2
        ff = np.fft.rfftfreq(len(fr), 1.0 / ss)
        # strongest harmonic above the fundamental region (skip < 1.5*f0)
        band = ff > 1.5 * 136.0
        pk = float(ff[np.where(band)[0][np.argmax(sp[band])]])
        base_hz = 30 * 400 ** cut
        info(f"cutoff={cut} ({base_hz:.0f} Hz)", f"strongest harmonic at {pk:.0f} Hz (hw would show a resonant peak near its cutoff)")

    # ---- 3. pattern brightness swing (Mr Card) ------------------------------
    print("\n3. Pattern brightness swing (Mr Card cutoff sweeps)")
    tgt3 = TARGETS["mrcard_pattern"]
    lo_x, sr = load_wav(os.path.join(OUT, "pulse_16_d3_low.wav"))
    hi_x, _ = load_wav(os.path.join(OUT, "pulse_16_d3_high.wav"))
    lo_c = float(np.median(bar_centroids(lo_x, sr)))
    hi_c = float(np.median(bar_centroids(hi_x, sr)))
    info("hardware bar centroid swing", f"low={tgt3['bar_centroid_low_median']:.0f} high={tgt3['bar_centroid_high_median']:.0f} ratio={tgt3['centroid_swing_ratio']:.1f}x")
    info("ours bar centroid swing (D3 pulses)", f"low={lo_c:.0f} high={hi_c:.0f} ratio={hi_c / max(lo_c, 1):.1f}x")
    ok = ratio_ok(hi_c / max(lo_c, 1), tgt3["centroid_swing_ratio"], 0.4, 2.0, "swing ratio")
    check("cutoff sweep brightness swing within 2x of hardware", ok, "")
    info("note", "the hardware bar includes 16 different notes (fundamentals ~110-246 Hz); ours repeats D3 - treat as a directional check")

    # ---- 4. per-step envelope decay ----------------------------------------
    print("\n4. Intra-step envelope decay (gate ~90 ms)")
    ours_decay = step_decay_ratio(load_wav(os.path.join(OUT, "pulse_16_d3_mid.wav"))[0], sr)
    hw_decay = tgt3.get("intra_step_decay_ratio")
    check("intra-step decay ratio close to hardware", hw_decay is not None and abs(ours_decay - hw_decay) <= 0.1,
          f"ours={ours_decay:.3f} hardware={hw_decay:.3f} (n={tgt3.get('intra_step_decay_ratio_n')})")

    print("\nDone." + ("" if not FAILED else f" {len(FAILED)} check(s) failed: {', '.join(FAILED)}"))
    sys.exit(0 if not FAILED else 1)


if __name__ == "__main__":
    main()
