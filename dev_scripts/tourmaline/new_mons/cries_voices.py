#!/usr/bin/env python3
"""Turmalin: die Rufe der komplett neuen Pokémon (Starter, Plaguin, die neuen Evoli-Formen und ihre Megas).

Jede Stimme entsteht aus echten Pokémon-Rufen: Einer gibt die Kehle (Tonhöhe, Rhythmus), ein zweiter formt
den Klang (sein Spektrum wird darübergelegt). Dazu kommen Tonhöhenkurven, Wiederholungen und ein wenig Hall.
So klingen sie nach einem Lebewesen und trotzdem nach keinem der bekannten Pokémon.

  python3 dev_scripts/tourmaline/new_mons/cries_voices.py [NAME ...]      aus dem Hauptordner, braucht numpy

Eine Zeile in VOICES: Länge in Sekunden, Hall, Rauheit und die Teile. Ein Teil ist
  (Kehle, Klang, Beginn, Tonhöhe am Anfang, in der Mitte, am Ende, Lautstärke, 'r' = rückwärts)
Regionalformen haben keinen eigenen Ruf: bei ihnen steht in .cryId der Ruf des normalen Pokémon.
"""
import sys
import wave
import numpy as np

RATE = 13379
PATH = 'sound/direct_sound_samples/cries/%s.wav'
N, HOP = 512, 64

VOICES = {
    # the starters and the others of Eternia
    'fernawn': (.62, .1, 0, [('deerling', 'chikorita', 0, 1.18, 1.3, 1.12, 1, '')]),
    'staglade': (.85, .18, .1, [('sawsbuck', 'espeon', 0, 1.1, 1.2, .95, 1, ''), ('chimecho', 'sawsbuck', .2, .9, .9, .8, .25, '')]),
    'oracervid': (1.25, .3, .3, [('xerneas', 'sawsbuck', 0, 1.05, 1.2, .95, 1, ''), ('celebi', 'xerneas', .3, .6, .7, .55, .35, '')]),
    'oracervid_mega': (1.7, .4, .5, [('xerneas', 'sawsbuck', 0, .8, 1.0, .7, 1, ''), ('celebi', 'xerneas', .25, .45, .6, .4, .45, ''), ('xerneas', 'espeon', .7, 1.2, 1.4, 1.0, .5, '')]),
    'kindlup': (.5, .06, .1, [('rockruff', 'vulpix', 0, 1.25, 1.35, 1.15, 1, ''), ('rockruff', 'vulpix', .2, 1.35, 1.5, 1.3, .8, '')]),
    'rimewulf': (.95, .22, .4, [('mightyena', 'glaceon', 0, 1.1, 1.3, 1.0, 1, ''), ('arcanine', 'mightyena', .1, 1.2, 1.25, 1.0, .5, '')]),
    'fenrigore': (1.3, .25, .9, [('lycanroc_midnight', 'suicune', 0, .9, 1.05, .8, 1, ''), ('entei', 'lycanroc_midnight', .12, .95, 1.1, .8, .7, '')]),
    'fenrigore_mega': (1.7, .32, 1.3, [('lycanroc_midnight', 'suicune', 0, .72, .95, .62, 1, ''), ('entei', 'kyurem', .2, .75, .9, .6, .9, ''), ('suicune', 'entei', .75, 1.1, 1.2, .9, .5, '')]),
    'gillkin': (.5, .08, 0, [('wooper', 'mudkip', 0, 1.3, 1.5, 1.2, 1, ''), ('mudkip', 'wooper', .16, 1.35, 1.2, 1.5, .6, '')]),
    'axolurk': (.9, .18, .2, [('marshtomp', 'toxapex', 0, 1.15, 1.0, 1.25, 1, ''), ('wooper', 'croagunk', .3, .9, .8, .95, .6, '')]),
    'toxolotl': (1.25, .25, .6, [('swampert', 'salazzle', 0, .95, 1.1, .85, 1, ''), ('dragalge', 'swampert', .25, 1.1, 1.0, .8, .6, '')]),
    'toxolotl_mega': (1.65, .3, .9, [('swampert', 'salazzle', 0, .75, .92, .65, 1, ''), ('dragalge', 'swampert', .3, .8, .95, .65, .8, ''), ('toxapex', 'dragalge', .8, 1.1, .9, 1.0, .5, 'r')]),
    'toxikit': (.55, .06, .1, [('skitty', 'stunky', 0, .82, 1.0, .78, 1, ''), ('meowth', 'skitty', .16, 1.25, 1.4, 1.2, .5, '')]),
    'strayvenn': (.75, .12, .5, [('meowth', 'salandit', 0, 1.05, 1.15, .9, 1, ''), ('glameow', 'stunky', .22, 1.0, 1.1, .85, .6, '')]),
    'belladonyx': (1.1, .22, .6, [('liepard', 'roserade', 0, .92, 1.1, .8, 1, ''), ('persian', 'liepard', .25, .85, 1.0, .7, .6, '')]),
    'hooplet': (.5, .05, 0, [('pidgey', 'hippopotas', 0, 1.1, 1.3, 1.05, 1, ''), ('pidgey', 'natu', .2, 1.3, 1.45, 1.2, .8, '')]),
    'pharoopoe': (1.15, .26, .4, [('pidgeot', 'sandaconda', 0, .9, 1.15, .85, 1, ''), ('xatu', 'pidgeot', .3, 1.1, 1.2, .9, .5, '')]),
    'chimelet': (.7, .25, 0, [('chingling', 'bagon', 0, .95, 1.1, .9, 1, ''), ('noibat', 'chimecho', .15, .8, .9, .7, .35, '')]),
    'arpeggon': (1.0, .32, .1, [('noivern', 'chimecho', 0, 1.1, 1.3, 1.0, 1, ''), ('meloetta', 'noivern', .2, .7, .9, .75, .6, '')]),
    'crescendrake': (1.45, .36, .6, [('dragonite', 'meloetta', 0, .9, 1.15, .8, 1, ''), ('noivern', 'dragonite', .3, .85, 1.0, .7, .7, ''), ('meloetta', 'dragonite', .6, .6, .75, .5, .5, '')]),
    'crescendrake_mega': (1.85, .42, .9, [('dragonite', 'meloetta', 0, .7, .95, .6, 1, ''), ('noivern', 'dialga', .35, .7, .9, .55, .9, ''), ('meloetta', 'dragonite', .8, .5, .75, .45, .7, '')]),
    'plaguin': (.95, .25, .3, [('cryogonal', 'honchkrow', 0, 1.2, 1.0, 1.1, .8, ''), ('murkrow', 'weezing', .12, .9, 1.05, .8, 1, '')]),
    'plaguin_mega': (1.6, .42, .8, [('honchkrow', 'weezing', 0, .75, .95, .6, 1, ''), ('cryogonal', 'honchkrow', .3, .8, .9, .6, .8, ''), ('weezing', 'cryogonal', .7, 1.0, .8, .7, .6, 'r')]),
    # Eevee stays recognizable in the throat of all its forms
    'valoreon': (.9, .1, 1.1, [('eevee', 'lucario', 0, 1.0, 1.15, .95, 1, ''), ('eevee', 'hitmonlee', .17, 1.1, 1.3, 1.05, 1, ''), ('lucario', 'eevee', .36, 1.15, 1.25, 1.0, .9, '')]),
    'phanteon': (1.15, .5, 0, [('eevee', 'misdreavus', 0, .8, .75, .95, .8, 'r'), ('umbreon', 'gengar', .35, 1.15, 1.0, .8, 1, '')]),
    'draceon': (1.05, .18, 1.2, [('flareon', 'dragonair', 0, .78, .95, .7, 1, ''), ('eevee', 'salamence', .1, .62, .8, .55, .9, '')]),
    'chitineon': (.85, .1, .3, [('eevee', 'scyther', 0, 1.3, 1.45, 1.25, .9, ''), ('eevee', 'scyther', .11, 1.4, 1.55, 1.3, .7, ''), ('leafeon', 'heracross', .24, 1.1, 1.3, 1.0, 1, '')]),
    'ferreon': (1.0, .36, .5, [('jolteon', 'aegislash', 0, .78, .85, .7, 1, ''), ('eevee', 'steelix', .08, .7, .8, .62, .8, '')]),
    'lithoreon': (1.05, .28, .9, [('flareon', 'gigalith', 0, .7, .78, .6, 1, ''), ('eevee', 'carbink', .22, .9, 1.0, .8, .6, '')]),
    'terreon': (.95, .12, .7, [('eevee', 'krookodile', 0, .76, .9, .7, 1, ''), ('leafeon', 'hippowdon', .2, .82, .95, .7, .8, '')]),
    'toxeon': (1.0, .18, .9, [('eevee', 'arbok', 0, .95, .85, 1.1, .9, ''), ('vaporeon', 'salazzle', .2, 1.05, 1.2, .8, 1, '')]),
    'soneon': (1.05, .34, .1, [('sylveon', 'meloetta', 0, 1.0, 1.25, 1.0, 1, ''), ('eevee', 'chimecho', .28, 1.25, 1.5, 1.25, .6, ''), ('sylveon', 'eevee', .5, 1.5, 1.5, 1.25, .5, '')]),
    'zephyreon': (.95, .3, .1, [('espeon', 'pidgeot', 0, 1.1, 1.35, 1.2, 1, ''), ('eevee', 'swellow', .18, 1.2, 1.5, 1.05, .8, '')]),
}


def load(name):
    with wave.open(PATH % name) as w:
        x = (np.frombuffer(w.readframes(w.getnframes()), np.uint8).astype(float) - 128) / 128
        rate = w.getframerate()
    loud = np.abs(x) > .08 * np.abs(x).max()
    x = x[max(0, loud.argmax() - 60):len(x) - loud[::-1].argmax()]
    x = np.interp(np.arange(0, len(x), rate / RATE), np.arange(len(x)), x)
    return x / np.abs(x).max()


def bend(x, a, b, c):
    """another speed, and with it another pitch: a at the start, b in the middle, c at the end"""
    out, place = [], 0.0
    while place < len(x) - 1:
        t = place / len(x)
        out.append(place)
        place += a + (b - a) * t * 2 if t < .5 else b + (c - b) * (t - .5) * 2
    return np.interp(out, np.arange(len(x)), x)


def frames(x):
    w = np.hanning(N)
    x = np.pad(x, (N, N))
    return np.array([np.fft.rfft(x[i:i + N] * w) for i in range(0, len(x) - N, HOP)])


def envelope(mag, width=9):
    """the shape of the spectrum without its single overtones: the mouth"""
    k = np.hanning(width * 2 + 1)
    return np.apply_along_axis(lambda r: np.convolve(r, k / k.sum(), 'same'), 1, mag) + 1e-4


def cross(x, y, strength=.8):
    """the throat of x with the mouth of y"""
    a, b = frames(x), frames(y)
    at = np.linspace(0, len(b) - 1, len(a))
    low = np.floor(at).astype(int)
    high = np.minimum(low + 1, len(b) - 1)
    k = (at - low)[:, None]
    ea, eb = envelope(np.abs(a)), envelope(np.abs(b))
    eb = eb[low] * (1 - k) + eb[high] * k
    ea /= ea.mean(1, keepdims=True) + 1e-4
    eb /= eb.mean(1, keepdims=True) + 1e-4
    a = a * np.clip(eb / ea, .05, 12) ** strength
    out, norm, w = np.zeros(len(a) * HOP + N), np.zeros(len(a) * HOP + N), np.hanning(N)
    for i, f in enumerate(a):
        out[i * HOP:i * HOP + N] += np.fft.irfft(f, N) * w
        norm[i * HOP:i * HOP + N] += w * w
    out = (out / np.maximum(norm, .1))[N:N + len(x)]
    return out / max(1e-6, np.abs(out).max())


def make(name):
    length, echo, rough, parts = VOICES[name]
    n = int(length * RATE)
    buf = np.zeros(n + RATE)
    for throat, mouth, start, a, b, c, vol, how in parts:
        x = cross(bend(load(throat), a, b, c), load(mouth))
        if 'r' in how:
            x = x[::-1]
        x = x[:n - int(start * RATE)]
        fade = min(len(x), 600)
        x[:80] *= np.linspace(0, 1, 80)
        x[-fade:] *= np.linspace(1, 0, fade)
        i = int(start * RATE)
        buf[i:i + len(x)] += x * vol
    buf = buf[:n]
    if rough:
        buf = np.tanh(buf / np.abs(buf).max() * (1 + rough * 1.6))
    for d, k in ((.073, echo), (.127, echo * .6), (.191, echo * .35)):
        i = int(d * RATE)
        buf[i:] += buf[:-i] * k
    f = np.fft.rfft(buf)
    hz = np.fft.rfftfreq(n, 1 / RATE)
    f *= 1 / (1 + (170 / np.maximum(hz, 1)) ** 4)       # the small speakers only rattle below
    buf = np.fft.irfft(f, n)
    # silence at the end costs space
    loud = np.abs(buf) > .02 * np.abs(buf).max()
    buf = buf[:n - loud[::-1].argmax()]
    buf /= np.abs(buf).max()
    act = buf[np.abs(buf) > .03]
    buf = np.tanh(buf * .29 / np.sqrt((act ** 2).mean()) * 1.05)
    buf *= min(1, .95 / np.abs(buf).max())
    fade = min(len(buf) // 4, 900)
    buf[-fade:] *= np.linspace(1, 0, fade) ** 1.5
    with wave.open(PATH % name, 'wb') as w:
        w.setparams((1, 1, RATE, 0, 'NONE', ''))
        w.writeframes(np.clip(np.round(128 + 122 * buf), 0, 255).astype(np.uint8).tobytes())
    return buf


if __name__ == '__main__':
    names = sys.argv[1:] or list(VOICES)
    for name in names:
        make(name)
    print(len(names), 'Rufe')
