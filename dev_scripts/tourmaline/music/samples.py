#!/usr/bin/env python3
"""Tourmaline: new instruments for the music, all synthesised here (no recordings).
   Writes sound/direct_sound_samples/tm_i_*.wav and enters them in sound/direct_sound_data.inc.
   (name, key at which it sounds as computed, loop?)"""
import struct
import numpy as np

R = 13379
rnd = np.random.default_rng(11)


def t(sec):
    return np.arange(int(sec * R)) / R


def lp(x, hz, n=1):
    k = 1 - np.exp(-2 * np.pi * hz / R)
    for _ in range(n):
        y, v = np.empty_like(x), 0.0
        for i, s in enumerate(x):
            v += (s - v) * k
            y[i] = v
        x = y
    return x


def hp(x, hz, n=1):
    for _ in range(n):
        x = x - lp(x, hz)
    return x


def saw(f, tt, ph=0.0, top=6000):
    """a saw wave without aliasing"""
    x = np.zeros_like(tt)
    for k in range(1, int(min(top, R / 2 - 200) / f) + 1):
        x += np.sin(2 * np.pi * k * (f * tt + ph)) / k
    return x * .6


def save(name, x, key=60, loop=None):
    x = x / abs(x).max()
    d = np.clip(np.round(x * 122 + 128), 0, 255).astype(np.uint8).tobytes()
    pitch = R * 2 ** ((60 - key) / 12)
    c = b'fmt ' + struct.pack('<IHHIIHH', 16, 1, 1, R, R, 1, 8)
    s = struct.pack('<9I', 0, 0, int(1e9 / R), key, 0, 0, 0, 1 if loop is not None else 0, 0)
    if loop is not None:
        s += struct.pack('<6I', 0, 0, loop, len(x) - 1, 0, 0)
    c += b'smpl' + struct.pack('<I', len(s)) + s
    c += b'agbp' + struct.pack('<II', 4, int(round(pitch * 1024)))
    c += b'agbl' + struct.pack('<II', 4, len(x) - 1)
    c += b'data' + struct.pack('<I', len(d)) + d + (b'\0' if len(d) & 1 else b'')
    open('sound/direct_sound_samples/tm_i_%s.wav' % name, 'wb').write(b'RIFF' + struct.pack('<I', len(c) + 4) + b'WAVE' + c)
    NAMES.append('tm_i_' + name)


def polish(x, room=.16, body=.5, air_=.35, drive=1.5):
    """gives a computed sound weight and a place: a little room behind it, more depth and brightness, and an even loudness
       room: how loud the echo of the walls is; body: more below 180 Hz; air_: more above 2500 Hz"""
    x = x / (abs(x).max() + 1e-9)
    x = x + body * lp(x, 180, 2) + air_ * hp(x, 2500)
    if room:
        tail = int(.11 * R)
        y = np.concatenate([x, np.zeros(tail)])
        far = lp(x, 2600)
        for ms, g in ((11, .9), (17, -.75), (23, .7), (31, -.55), (43, .45), (59, -.35), (83, .25), (107, .16)):
            i = int(ms * R / 1000)
            y[i:i + len(x)] += room * g * far
        y[-tail:] *= np.linspace(1, 0, tail) ** 1.5
        x = y
    # what is quiet comes up, what is loud stays: the envelope is pressed together
    env = np.sqrt(np.convolve(x * x, np.ones(90) / 90, 'same')) + 1e-4
    x = x * (env / env.max() + .03) ** -.22
    x = np.tanh(x / abs(x).max() * drive)
    e = min(len(x), 60)
    x[-e:] *= np.linspace(1, 0, e)
    return x


NAMES = []


def enter():
    """the samples that were saved into the list of the game"""
    p = 'sound/direct_sound_data.inc'
    s = open(p).read()
    for name in NAMES:
        if 'DirectSoundWaveData_%s:' % name not in s:
            s = s.rstrip('\n') + ('\n\n\t.align 2\nDirectSoundWaveData_%s::\n\t.if TESTING == FALSE\n\t.incbin "sound/direct_sound_samples/%s.bin"\n\t.endif\n' % (name, name))
    open(p, 'w').write(s)


def looped(make, f, attack, loop_s=.6):
    """make(f, time) -> a tone whose partials are all multiples of 1 / loop_s, so the loop is seamless"""
    n = int(round(loop_s * R))
    base = n / R
    a = int(round(attack / base)) or 1
    x = make(base, np.arange(n * (a + 1)) / R)
    return x, n * a


def quant(f, base):
    return max(1, round(f * base)) / base


def main():
    # ---------------------------------------------------------------- drums
    x = t(.30)
    f = 48 + 150 * np.exp(-x * 38)
    k = np.sin(2 * np.pi * np.cumsum(f) / R) * np.exp(-x * 11) + .5 * rnd.normal(size=len(x)) * np.exp(-x * 420)
    save('kick', np.tanh(k * 2.2))
    x = t(.26)
    n = rnd.normal(size=len(x))
    s = (.9 * np.sin(2 * np.pi * (185 * x + 6 * (1 - np.exp(-x * 40)))) * np.exp(-x * 24) + .5 * np.sin(2 * np.pi * 331 * x) * np.exp(-x * 34)
         + .62 * hp(n, 1400) * np.exp(-x * 15) + .5 * n * np.exp(-x * 120))
    save('snare', np.tanh(s * 1.9))
    x = t(1.7)
    n = hp(rnd.normal(size=len(x)), 2600, 2)
    m = sum(np.sign(np.sin(2 * np.pi * h * x)) for h in (2093, 2797, 3391, 4271, 5113, 5573)) / 6
    save('crash', np.tanh((n * .8 + hp(m, 3000) * .5) * (np.exp(-x * 2.4) + .8 * np.exp(-x * 18)) * 1.6))
    x = t(.07)
    save('hat', hp(rnd.normal(size=len(x)), 4200, 2) * np.exp(-x * 75))
    x = t(.36)
    save('ohat', hp(rnd.normal(size=len(x)), 3900, 2) * np.exp(-x * 9.5))
    x = t(.5)
    f = 98 + 70 * np.exp(-x * 22)
    save('tom', np.tanh((np.sin(2 * np.pi * np.cumsum(f) / R) * np.exp(-x * 7.5) + .25 * rnd.normal(size=len(x)) * np.exp(-x * 160)) * 1.8), 60)

    # ---------------------------------------------------------------- guitar: root + fifth + octave through an amplifier
    def amp(f, tt, base, drive, cut, body):
        a = quant(f, base)
        x = (saw(a, tt) + .9 * saw(quant(f * 1.5, base), tt, .3) + .7 * saw(quant(f * 2, base), tt, .1) + .5 * saw(a + 1 / base, tt, .6))
        x = np.tanh(x * drive)
        spec = np.fft.rfft(x)
        fr = np.fft.rfftfreq(len(x), 1 / R)
        cab = 1 / np.sqrt(1 + (fr / cut) ** 6) * fr / np.sqrt(fr ** 2 + 90 ** 2) * (1 + body * np.exp(-((fr - 1900) / 900) ** 2) + .5 * np.exp(-((fr - 140) / 80) ** 2))
        return np.fft.irfft(spec * cab, len(x))
    f = 130.81
    n = int(.8 * R)
    base = n / R
    x = amp(f, np.arange(n * 2) / R, base, 3.0, 3600, .9)
    tt = np.arange(n * 2) / R
    pick = hp(rnd.normal(size=n * 2), 1500) * np.exp(-tt * 90) * .35 * abs(x).max()
    save('power', np.tanh((x / abs(x).max() + pick) * (1 + .35 * np.exp(-tt * 9)) * 1.1)[:], 48, n)
    n = int(.34 * R)
    tt = np.arange(n) / R
    x = amp(f, tt, 1.0, 2.6, 1500, .2)
    save('chug', np.tanh((x / abs(x).max()) * (np.exp(-tt * 11) + .5 * np.exp(-tt * 60)) * 1.7), 48)

    # ---------------------------------------------------------------- basses, leads
    f = 65.41
    n = int(.6 * R)
    base = n / R
    tt = np.arange(n * 2) / R
    a = quant(f, base)
    x = saw(a, tt, 0, 1500) + .8 * np.sin(2 * np.pi * a * tt) + .5 * saw(quant(f * 2, base), tt, .2, 1800)
    clang = saw(a, tt, .1, 4200) * np.exp(-tt * 13)
    save('bass', np.tanh((x + .7 * clang) * 1.5), 36, n)
    f = 261.63
    x = sum(saw(quant(f, base) + k / base, tt, p, 5200) for k, p in ((-2, .1), (0, .5), (1, .8), (3, .3)))
    save('saw', np.tanh(x * .7), 60, n)
    # a brass section: the partials open up at the start
    x = np.zeros_like(tt)
    for k in range(1, 17):
        att = 1 - np.exp(-tt * 95 / k ** .75)
        for d, p in ((0, 0), (1, .37), (-1, .71)):
            fr = quant(f * k, base) + d / base
            if fr < 6000:
                x += np.sin(2 * np.pi * (fr * tt + p * k)) / k ** (.75 if k < 6 else 1.25) * att
    save('brass', np.tanh(x * .45), 60, n)
    # an orchestra hit: strings and brass over four octaves in minor-neutral fifths, with a drum
    tt = t(.85)
    x = sum(g * saw(130.81 * r, tt, r * .13, 5000) for r, g in ((.5, 1), (1, 1), (1.5, .8), (2, .9), (3, .55), (4, .6)))
    x = lp(x, 3800) * np.exp(-tt * 5.2) + 3 * np.sin(2 * np.pi * np.cumsum(60 + 80 * np.exp(-tt * 30)) / R) * np.exp(-tt * 9)
    x += rnd.normal(size=len(tt)) * np.exp(-tt * 45) * 1.6
    save('hit', np.tanh(x * .8), 60)

    enter()
    print('instruments:', ' '.join(NAMES))


if __name__ == '__main__':
    main()
