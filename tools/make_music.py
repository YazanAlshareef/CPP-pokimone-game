"""Writes assets/bgm.ogg: a short original chiptune loop made from scratch.

Square and triangle waves in A minor, 16 bars at 112 BPM. No samples and no
outside music. Run from the repository folder:

    python3 tools/make_music.py

Needs numpy and ffmpeg (with the vorbis encoder).
"""
import subprocess
import wave
from pathlib import Path

import numpy as np

SR = 22050
BPM = 112
BEAT = 60.0 / BPM
OUT = Path("assets/bgm.ogg")

# Notes as semitones above A2 (110 Hz). None is a rest.
CHORDS = [  # one chord per bar: Am, F, C, G, repeated; (root, third, fifth)
    (0, 3, 7), (-4, 0, 3), (3, 7, 10), (-2, 2, 5),
]
MELODY_STEPS = [  # per bar, 8 eighth notes, semitones above A3 or None
    [12, None, 15, 12, 19, None, 15, 12],
    [12, 16, None, 12, 17, None, 16, 12],
    [15, None, 19, 15, 22, None, 19, 15],
    [14, 17, None, 14, 19, None, 17, 14],
]


def freq(semi, base=110.0):
    return base * 2 ** (semi / 12.0)


def tone(f, dur, kind, vol):
    n = int(dur * SR)
    t = np.arange(n) / SR
    ph = (t * f) % 1.0
    if kind == "square":
        w = np.where(ph < 0.5, 1.0, -1.0)
    else:  # triangle
        w = 4 * np.abs(ph - 0.5) - 1
    attack = np.minimum(1.0, t / 0.005)
    release = np.minimum(1.0, (dur - t) / 0.03)
    decay = np.exp(-t * 3.0)
    return (w * attack * np.clip(release, 0, 1) * decay * vol).astype(np.float32)


def build():
    bars = 16
    total = int(bars * 4 * BEAT * SR)
    mix = np.zeros(total + SR, np.float32)

    def put(start_s, sig):
        i = int(start_s * SR)
        mix[i:i + len(sig)] += sig

    for bar in range(bars):
        t0 = bar * 4 * BEAT
        chord = CHORDS[bar % 4]
        for step in range(8):  # bass: root on every eighth note, octave up on offbeats
            semi = chord[0] - (12 if step % 2 == 0 else 0)
            put(t0 + step * BEAT / 2, tone(freq(semi, 110.0), BEAT / 2 * 0.9, "tri", 0.30))
        if bar >= 4:  # melody comes in after four bars of just bass and arpeggio
            for step, semi in enumerate(MELODY_STEPS[bar % 4]):
                if semi is not None:
                    put(t0 + step * BEAT / 2, tone(freq(semi, 220.0), BEAT / 2 * 0.95, "square", 0.10))
        for step in range(8):  # quiet arpeggio
            semi = chord[step % 3] + 12
            put(t0 + step * BEAT / 2, tone(freq(semi, 220.0), BEAT / 4, "square", 0.04))

    # Fold the tail onto the start so the loop has no gap or click.
    mix[:SR] += mix[total:total + SR]
    mix = mix[:total]
    mix /= max(1e-6, np.abs(mix).max()) / 0.8
    return (mix * 32767).astype(np.int16)


def main():
    pcm = build()
    tmp = OUT.with_suffix(".wav")
    with wave.open(str(tmp), "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(pcm.tobytes())
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", str(tmp), "-c:a", "libvorbis", "-q:a", "3", str(OUT)], check=True)
    tmp.unlink()
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
