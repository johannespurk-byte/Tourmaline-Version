#!/usr/bin/env python3
"""Tourmaline: synthesises the cries of the nine new starters (original sounds).

Each cry is built from a few voices: tones whose pitch glides, with vibrato, a buzz
(sawtooth) for growls, noise for hisses and crackles, and a soft echo. Written as
8-bit mono WAV files at 13379 Hz to sound/direct_sound_samples/cries/. The Megas use
the cry of their base form. Run from the repository root.
"""
import math, random, struct, wave

RATE = 13379
OUT = 'sound/direct_sound_samples/cries/%s.wav'


def env(t, a, d, total):
    if t < a:
        return t / a
    if t > total - d:
        return max(0.0, (total - t) / d)
    return 1.0


def glide(points, t):
    """Piecewise linear pitch (time, Hz)."""
    for (t0, f0), (t1, f1) in zip(points, points[1:]):
        if t0 <= t <= t1:
            k = (t - t0) / (t1 - t0) if t1 > t0 else 0
            return f0 * (f1 / f0) ** k
    return points[-1][1]


def voice(buf, start, dur, pitch, wave_='sine', vol=0.5, vib=(0, 0), att=0.02, rel=0.08, harm=(1.0,)):
    phase = 0.0
    n0 = int(start * RATE)
    for i in range(int(dur * RATE)):
        t = i / RATE
        f = glide(pitch, t)
        if vib[0]:
            f *= 1 + vib[1] * math.sin(2 * math.pi * vib[0] * t)
        phase += f / RATE
        if wave_ == 'sine':
            v = sum(h * math.sin(2 * math.pi * phase * (k + 1)) for k, h in enumerate(harm))
        elif wave_ == 'saw':
            v = 2 * (phase % 1) - 1
        elif wave_ == 'square':
            v = 1.0 if phase % 1 < 0.5 else -1.0
        elif wave_ == 'tri':
            v = 4 * abs(phase % 1 - 0.5) - 1
        j = n0 + i
        if j < len(buf):
            buf[j] += v * vol * env(t, att, rel, dur)


def noise(buf, start, dur, vol=0.3, att=0.01, rel=0.1, smooth=0.5, crackle=0.0, seed=1):
    rnd = random.Random(seed)
    n0 = int(start * RATE)
    last = 0.0
    for i in range(int(dur * RATE)):
        t = i / RATE
        x = rnd.uniform(-1, 1)
        last = last * smooth + x * (1 - smooth)
        v = last
        if crackle and rnd.random() < crackle:
            v += rnd.choice((-1, 1)) * 0.9
        j = n0 + i
        if j < len(buf):
            buf[j] += v * vol * env(t, att, rel, dur)


def finish(name, buf, echo=0.0, delay=0.09):
    if echo:
        d = int(delay * RATE)
        for i in range(len(buf) - 1, d - 1, -1):
            buf[i] += buf[i - d] * echo
    peak = max(1e-6, max(abs(v) for v in buf))
    data = bytes(max(0, min(255, int(128 + 120 * v / peak))) for v in buf)
    with wave.open(OUT % name, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(1)
        w.setframerate(RATE)
        w.writeframes(data)


def lotling():
    b = [0.0] * int(0.62 * RATE)
    voice(b, 0.00, 0.16, [(0, 1250), (0.08, 1900), (0.16, 1700)], vol=0.6, vib=(28, 0.03), harm=(1, 0.25))
    voice(b, 0.18, 0.30, [(0, 1500), (0.12, 2250), (0.3, 1650)], vol=0.6, vib=(30, 0.04), harm=(1, 0.3))
    voice(b, 0.18, 0.30, [(0, 3000), (0.3, 3300)], vol=0.08)
    finish('lotling', b, echo=0.25)


def lotari():
    b = [0.0] * int(0.8 * RATE)
    voice(b, 0.00, 0.22, [(0, 880), (0.1, 1320), (0.22, 1180)], vol=0.6, vib=(22, 0.05), harm=(1, 0.4, 0.15))
    voice(b, 0.24, 0.42, [(0, 1050), (0.15, 1480), (0.42, 990)], vol=0.6, vib=(24, 0.06), harm=(1, 0.4, 0.15))
    noise(b, 0.0, 0.2, vol=0.06, smooth=0.2)
    finish('lotari', b, echo=0.3)


def mandalotus():
    b = [0.0] * int(1.25 * RATE)
    voice(b, 0.00, 1.10, [(0, 196), (0.5, 220), (1.1, 196)], vol=0.55, vib=(5, 0.01), att=0.12, rel=0.35, harm=(1, 0.5, 0.3, 0.2))
    voice(b, 0.05, 1.00, [(0, 392), (1.0, 440)], vol=0.2, att=0.2, rel=0.4)
    for k, (st, f) in enumerate(((0.15, 1568), (0.35, 1976), (0.55, 2349))):
        voice(b, st, 0.5, [(0, f), (0.5, f)], vol=0.18, att=0.005, rel=0.45)
    voice(b, 0.6, 0.5, [(0, 600), (0.5, 1500)], wave_='tri', vol=0.15, att=0.1, rel=0.2)
    finish('mandalotus', b, echo=0.35, delay=0.12)


def emberkit():
    b = [0.0] * int(0.55 * RATE)
    voice(b, 0.00, 0.45, [(0, 1100), (0.12, 1500), (0.3, 1000), (0.45, 1250)], vol=0.6, vib=(9, 0.04), att=0.03, rel=0.12, harm=(1, 0.45, 0.2, 0.1))
    noise(b, 0.0, 0.45, vol=0.05, crackle=0.004, seed=3)
    finish('emberkit', b, echo=0.15)


def cinderlynx():
    b = [0.0] * int(0.8 * RATE)
    voice(b, 0.00, 0.20, [(0, 170), (0.2, 150)], wave_='saw', vol=0.35, att=0.02, rel=0.05)
    voice(b, 0.12, 0.60, [(0, 700), (0.15, 1050), (0.6, 640)], vol=0.55, vib=(8, 0.05), harm=(1, 0.5, 0.3, 0.15))
    voice(b, 0.12, 0.60, [(0, 350), (0.6, 320)], wave_='saw', vol=0.12)
    noise(b, 0.1, 0.6, vol=0.12, crackle=0.01, seed=5)
    finish('cinderlynx', b, echo=0.2)


def frostblaze():
    b = [0.0] * int(1.2 * RATE)
    voice(b, 0.00, 0.95, [(0, 230), (0.2, 330), (0.95, 150)], wave_='saw', vol=0.45, vib=(6, 0.04), att=0.04, rel=0.3)
    voice(b, 0.00, 0.95, [(0, 460), (0.2, 660), (0.95, 300)], vol=0.3, vib=(6, 0.04), att=0.04, rel=0.3, harm=(1, 0.4))
    noise(b, 0.0, 0.9, vol=0.22, smooth=0.6, crackle=0.008, seed=7)
    for st, f in ((0.35, 2637), (0.5, 3136), (0.65, 3520), (0.8, 2960)):
        voice(b, st, 0.35, [(0, f), (0.35, f * 1.02)], vol=0.1, att=0.003, rel=0.3)
    finish('frostblaze', b, echo=0.25, delay=0.1)


def finnip():
    b = [0.0] * int(0.6 * RATE)
    for k, st in enumerate((0.0, 0.13, 0.26)):
        f = 520 + 80 * k
        voice(b, st, 0.11, [(0, f), (0.11, f * 2.1)], vol=0.6, att=0.005, rel=0.05, harm=(1, 0.2))
    voice(b, 0.4, 0.16, [(0, 900), (0.16, 1400)], vol=0.4, att=0.005, rel=0.08)
    finish('finnip', b, echo=0.3, delay=0.07)


def reeflance():
    b = [0.0] * int(0.85 * RATE)
    voice(b, 0.00, 0.7, [(0, 900), (0.25, 1350), (0.7, 1050)], vol=0.55, vib=(14, 0.06), att=0.03, rel=0.2, harm=(1, 0.35))
    for st in (0.05, 0.2, 0.36):
        voice(b, st, 0.1, [(0, 420), (0.1, 900)], vol=0.25, att=0.005, rel=0.05)
    noise(b, 0.0, 0.7, vol=0.05, smooth=0.85, seed=9)
    finish('reeflance', b, echo=0.3)


def toxirion():
    b = [0.0] * int(1.2 * RATE)
    voice(b, 0.00, 1.0, [(0, 140), (0.3, 190), (1.0, 110)], wave_='saw', vol=0.45, vib=(18, 0.08), att=0.05, rel=0.3)
    voice(b, 0.00, 1.0, [(0, 280), (0.3, 380), (1.0, 220)], vol=0.3, vib=(18, 0.08), att=0.05, rel=0.3, harm=(1, 0.3))
    for st in (0.05, 0.17, 0.3, 0.44):
        voice(b, st, 0.09, [(0, 300), (0.09, 650)], vol=0.2, att=0.005, rel=0.04)
    noise(b, 0.55, 0.6, vol=0.3, smooth=0.1, att=0.05, rel=0.3, seed=11)
    finish('toxirion', b, echo=0.2, delay=0.11)


if __name__ == '__main__':
    for fn in (lotling, lotari, mandalotus, emberkit, cinderlynx, frostblaze, finnip, reeflance, toxirion):
        fn()
    print('cries written')
