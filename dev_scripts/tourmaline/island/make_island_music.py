#!/usr/bin/env python3
"""Tourmaline: one wave that rolls onto the beach (synthesised) -> sound/direct_sound_samples/tm_waves.wav
The music of the island is written by dev_scripts/tourmaline/music/make_scene_music.py. Run from the repository root."""
import math
import random
import wave

RATE = 10512


def waves():
    rnd = random.Random(7)
    n = int(6.6 * RATE)
    lo = mid = hp = last = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        w = rnd.uniform(-1, 1)
        # the wave comes in (dark), breaks after 2.2 s (bright) and runs back over the sand (hiss)
        rise = min(1, t / 2.2) ** 2.4
        fall = 1 if t < 2.2 else math.exp(-(t - 2.2) / 1.25)
        bright = .10 + .5 * math.exp(-((t - 2.35) / .55) ** 2) + (.28 if t > 2.2 else .28 * rise)
        lo += (w - lo) * .06
        mid += (w - mid) * min(.95, bright)
        hiss = w - last
        last = w
        foam = math.exp(-((t - 3.7) / 1.2) ** 2) * (.75 + .25 * math.sin(t * 23 + 3 * math.sin(t * 7)))
        out.append((lo * 2.2 * rise * fall + mid * .75 * rise * fall + hiss * .10 * foam))
    k = int(.5 * RATE)
    for i in range(k):
        out[-1 - i] *= i / k
    p = max(map(abs, out))
    with wave.open('sound/direct_sound_samples/tm_waves.wav', 'wb') as f:
        f.setnchannels(1); f.setsampwidth(1); f.setframerate(RATE)
        f.writeframes(bytes(max(0, min(255, round(128 + 118 * math.tanh(v / p * 1.5) / math.tanh(1.5)))) for v in out))


waves()
