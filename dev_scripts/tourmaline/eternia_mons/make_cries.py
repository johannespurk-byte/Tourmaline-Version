#!/usr/bin/env python3
"""Tourmaline: the cries of the new Eternia Pokemon and of every Mega without its own cry.

New Pokemon: synthesised from scratch. A throat is modelled as a stack of harmonics shaped by
two formants (that makes calls sound like a mouth), plus growl, breath, bubbles and chimes.
Megas: built from the cry of the base form, deeper and longer, with an undertone, a growl,
some overdrive and an echo, like the Mega cries of the main games. The Megas are read from the
species data. Run from the repository root; --list prints the Megas only.
"""
import glob, math, os, random, re, struct, sys, wave

RATE = 13379
OUT = 'sound/direct_sound_samples/cries/%s.wav'
TAU = 2 * math.pi


def interp(pts, t):
    for (t0, v0), (t1, v1) in zip(pts, pts[1:]):
        if t <= t1:
            k = 0 if t1 == t0 else max(0, (t - t0) / (t1 - t0))
            return v0 + (v1 - v0) * k
    return pts[-1][1]


def env(t, dur, att, rel):
    return min(1, t / att) * min(1, max(0, (dur - t) / rel))


def throat(buf, start, dur, pitch, f1, f2, vol=.6, vib=(0, 0), growl=0.0, breath=0.0, att=.02, rel=.08, bright=1.0, seed=1):
    """pitch, f1, f2: lists of (time 0..1, Hz)."""
    rnd = random.Random(seed)
    ph = 0.0
    n = int(dur * RATE)
    last = 0
    for i in range(n):
        t = i / RATE
        u = i / n
        f = interp(pitch, u) * (1 + vib[1] * math.sin(TAU * vib[0] * t))
        ph += f / RATE
        a1, a2 = interp(f1, u), interp(f2, u)
        v = 0
        k = 1
        while k * f < 5600 and k <= 14:
            hz = k * f
            g = math.exp(-((hz - a1) / 330) ** 2) + .75 * math.exp(-((hz - a2) / 480) ** 2) + .12 / k
            v += g * bright ** (k - 1) * math.sin(TAU * ph * k)
            k += 1
        if growl:
            v *= 1 - growl * (.5 + .5 * math.sin(TAU * ph * .5)) - growl * .35 * rnd.random()
        if breath:
            last = last * .45 + rnd.uniform(-1, 1) * .55
            v += breath * last
        j = int(start * RATE) + i
        if j < len(buf):
            buf[j] += v * vol * env(t, dur, att, rel)


def chime(buf, start, dur, hz, vol=.3, partials=((1, 1), (2.76, .4), (5.4, .15))):
    for i in range(int(dur * RATE)):
        t = i / RATE
        j = int(start * RATE) + i
        if j < len(buf):
            buf[j] += vol * math.exp(-t * 5 / dur) * sum(a * math.sin(TAU * hz * p * t) for p, a in partials if hz * p < 6400)


def brass(buf, start, dur, hz, vol=.3, att=.05, rel=.15, rise=1.0):
    ph = 0
    for i in range(int(dur * RATE)):
        t = i / RATE
        ph += hz * (1 + (rise - 1) * t / dur) / RATE
        j = int(start * RATE) + i
        if j < len(buf):
            k = min(1, t / (dur * .7))
            buf[j] += vol * env(t, dur, att, rel) * sum(math.sin(TAU * ph * h) * (.35 + .65 * k) ** (h - 1) / h for h in range(1, 9) if h * hz < 6000)


def bubble(buf, start, hz, vol=.5, dur=.09, up=2.2):
    ph = 0
    for i in range(int(dur * RATE)):
        t = i / RATE
        ph += hz * (1 + (up - 1) * (t / dur) ** 1.5) / RATE
        j = int(start * RATE) + i
        if j < len(buf):
            buf[j] += vol * math.sin(TAU * ph) * env(t, dur, .006, dur * .5)


def noise(buf, start, dur, vol=.3, low=.5, att=.02, rel=.1, crackle=0, seed=3):
    rnd = random.Random(seed)
    last = 0
    for i in range(int(dur * RATE)):
        t = i / RATE
        last = last * low + rnd.uniform(-1, 1) * (1 - low)
        v = last + (rnd.choice((-1, 1)) if rnd.random() < crackle else 0)
        j = int(start * RATE) + i
        if j < len(buf):
            buf[j] += v * vol * env(t, dur, att, rel)


def finish(name, buf, echo=0.0, delay=.09, drive=0.0):
    if echo:
        d = int(delay * RATE)
        for i in range(d, len(buf)):
            buf[i] += buf[i - d] * echo
    peak = max(1e-6, max(map(abs, buf)))
    buf = [v / peak for v in buf]
    if drive:
        buf = [math.tanh(v * drive) for v in buf]
        peak = max(map(abs, buf)); buf = [v / peak for v in buf]
    k = int(.02 * RATE)
    for i in range(k):
        buf[-1 - i] *= i / k
    with wave.open(OUT % name, 'wb') as w:
        w.setnchannels(1); w.setsampwidth(1); w.setframerate(RATE)
        w.writeframes(bytes(max(0, min(255, int(round(128 + 118 * v)))) for v in buf))


def B(sec):
    return [0.0] * int(sec * RATE)


# ------------------------------------------------------------------ the new Pokemon
def new_cries():
    b = B(.62)                                              # a fawn's bleat
    throat(b, 0, .2, [(0, 640), (1, 820)], [(0, 700), (1, 900)], [(0, 1900), (1, 2100)], vib=(24, .035))
    throat(b, .2, .36, [(0, 860), (.3, 900), (1, 700)], [(0, 900), (1, 700)], [(0, 2200), (1, 1700)], vib=(26, .05), rel=.14)
    chime(b, .22, .35, 2093, .1)
    finish('fernawn', b, .15)

    b = B(.95)                                              # a young elk: bleat, then a short bugle
    throat(b, 0, .2, [(0, 420), (1, 520)], [(0, 600), (1, 800)], [(0, 1500), (1, 1700)], growl=.3, vib=(22, .03))
    throat(b, .18, .62, [(0, 540), (.3, 1050), (.7, 1120), (1, 620)], [(0, 700), (.4, 1050), (1, 700)], [(0, 1700), (.4, 2300), (1, 1500)], vib=(9, .015), rel=.2)
    chime(b, .4, .5, 1568, .12)
    finish('staglade', b, .22, .11)

    b = B(1.55)                                             # the elk's bugle over a deep hum, with bells
    throat(b, 0, .35, [(0, 150), (1, 210)], [(0, 420), (1, 600)], [(0, 1100), (1, 1300)], vol=.7, growl=.45, att=.05)
    throat(b, .25, 1.0, [(0, 260), (.22, 780), (.6, 860), (.85, 700), (1, 300)], [(0, 500), (.3, 800), (1, 500)], [(0, 1300), (.3, 2100), (1, 1200)], vol=.75, vib=(6, .012), rel=.3)
    throat(b, .3, .95, [(0, 130), (.3, 196), (1, 147)], [(0, 400), (1, 400)], [(0, 900), (1, 900)], vol=.35, rel=.35)
    for i, hz in enumerate((1175, 1760, 2349)):
        chime(b, .45 + .16 * i, .8, hz, .16)
    finish('oracervid', b, .3, .13)

    b = B(.55)                                              # two yips
    throat(b, 0, .13, [(0, 720), (.4, 1250), (1, 900)], [(0, 800), (.5, 1150), (1, 800)], [(0, 2000), (1, 2300)], att=.008, rel=.04)
    throat(b, .17, .22, [(0, 800), (.35, 1500), (1, 850)], [(0, 900), (.4, 1300), (1, 800)], [(0, 2200), (1, 2400)], att=.008, rel=.09)
    noise(b, 0, .5, .05, crackle=.006)
    finish('kindlup', b, .12, .07)

    b = B(1.0)                                              # bark, then a bright howl
    throat(b, 0, .15, [(0, 330), (.3, 520), (1, 300)], [(0, 700), (1, 600)], [(0, 1500), (1, 1300)], growl=.4, breath=.3, att=.006, rel=.05, vol=.8)
    throat(b, .19, .72, [(0, 380), (.25, 690), (.7, 720), (1, 430)], [(0, 500), (.3, 760), (1, 480)], [(0, 1200), (.3, 1500), (1, 1000)], vib=(6, .012), rel=.25)
    for i, hz in enumerate((2637, 3136)):
        chime(b, .5 + .13 * i, .4, hz, .1)
    noise(b, 0, .3, .08, crackle=.01)
    finish('rimewulf', b, .25, .1)

    b = B(1.6)                                              # a snarl that turns into a double howl
    throat(b, 0, .42, [(0, 95), (.5, 130), (1, 165)], [(0, 480), (1, 700)], [(0, 1200), (1, 1500)], growl=.75, breath=.5, vol=.9, att=.02)
    throat(b, .34, 1.1, [(0, 190), (.2, 430), (.65, 455), (1, 220)], [(0, 450), (.25, 640), (1, 420)], [(0, 1100), (.3, 1400), (1, 900)], vol=.8, vib=(5, .012), growl=.12, rel=.35)
    throat(b, .42, 1.0, [(0, 280), (.2, 645), (.65, 670), (1, 330)], [(0, 600), (.3, 800), (1, 600)], [(0, 1500), (1, 1300)], vol=.35, vib=(5.6, .014), rel=.35)
    noise(b, 0, 1.0, .1, .6, crackle=.012, rel=.5)
    for i, hz in enumerate((2960, 3520, 2637)):
        chime(b, .75 + .15 * i, .5, hz, .09)
    finish('fenrigore', b, .28, .13, drive=1.3)

    b = B(.55)                                              # bubbles and a happy squeak
    bubble(b, 0, 420); bubble(b, .09, 560)
    throat(b, .19, .3, [(0, 700), (.4, 1180), (1, 1020)], [(0, 500), (.5, 1000), (1, 900)], [(0, 1700), (1, 2500)], vib=(12, .02), rel=.12)
    finish('gillkin', b, .25, .06)

    b = B(.95)                                              # a sly croaking giggle
    for i in range(4):
        throat(b, .15 * i, .12, [(0, 430 + 40 * i), (1, 330 + 40 * i)], [(0, 700), (1, 500)], [(0, 1700), (1, 1400)], growl=.45, att=.008, rel=.04, seed=i)
    throat(b, .6, .3, [(0, 460), (.4, 720), (1, 520)], [(0, 600), (1, 800)], [(0, 1500), (1, 1900)], growl=.2, rel=.12)
    bubble(b, .1, 330, .3); bubble(b, .4, 380, .3); bubble(b, .72, 520, .25)
    finish('axolurk', b, .25, .08)

    b = B(1.55)                                             # a deep gurgling laugh, a clink of glass, fizz
    for i, (st, hz) in enumerate(((0, 210), (.19, 195), (.38, 180))):
        throat(b, st, .17, [(0, hz), (.3, hz * 1.25), (1, hz * .85)], [(0, 560), (1, 450)], [(0, 1250), (1, 1050)], growl=.55, vol=.85, att=.01, rel=.05, seed=i)
    throat(b, .58, .75, [(0, 150), (.3, 235), (1, 120)], [(0, 480), (.4, 700), (1, 420)], [(0, 1100), (.4, 1500), (1, 950)], growl=.5, vol=.95, vib=(13, .035), rel=.28)
    for i in range(6):
        bubble(b, .08 + .19 * i, 240 + 35 * (i % 3), .28)
    chime(b, .56, .4, 3100, .16)
    noise(b, .75, .7, .13, .1, att=.1, rel=.4)
    finish('toxolotl', b, .22, .11, drive=1.2)

    b = B(.55)                                              # mew
    throat(b, 0, .46, [(0, 700), (.35, 1120), (1, 760)], [(0, 380), (.35, 950), (1, 480)], [(0, 2500), (.4, 1900), (1, 1100)], rel=.14, att=.03)
    finish('toxikit', b, .1)

    b = B(.85)                                              # a trill and a cheeky meow
    throat(b, 0, .2, [(0, 480), (1, 620)], [(0, 500), (1, 600)], [(0, 1500), (1, 1700)], growl=.6, vib=(28, .05))
    throat(b, .18, .55, [(0, 600), (.3, 900), (1, 520)], [(0, 400), (.35, 950), (1, 450)], [(0, 2300), (.4, 1700), (1, 950)], rel=.18)
    finish('strayvenn', b, .15)

    b = B(1.35)                                             # a hiss, then a long velvet meow
    noise(b, 0, .3, .5, .05, att=.03, rel=.12)
    throat(b, .2, 1.0, [(0, 330), (.3, 560), (.6, 500), (1, 290)], [(0, 380), (.35, 850), (.7, 700), (1, 380)], [(0, 1900), (.4, 1500), (1, 850)], vol=.8, vib=(7, .02), growl=.15, rel=.3)
    throat(b, .25, .85, [(0, 660), (.3, 1120), (1, 600)], [(0, 700), (1, 700)], [(0, 1700), (1, 1300)], vol=.2, rel=.3)
    finish('belladonyx', b, .22, .11)

    b = B(.5)                                               # hup-hup
    for st in (0, .17):
        throat(b, st, .13, [(0, 560), (.4, 680), (1, 540)], [(0, 560), (1, 520)], [(0, 1000), (1, 950)], att=.01, rel=.05, bright=.7)
    throat(b, .33, .12, [(0, 1100), (1, 1500)], [(0, 1200), (1, 1500)], [(0, 2400), (1, 2600)], vol=.4, rel=.05)
    finish('hooplet', b, .15, .08)

    b = B(1.2)                                              # hoop-hoop-hoop, a screech over a gong
    chime(b, 0, 1.2, 220, .4, ((1, 1), (1.48, .6), (2.1, .45), (2.9, .3)))
    for st in (0, .2, .4):
        throat(b, st, .16, [(0, 430), (.4, 540), (1, 420)], [(0, 480), (1, 450)], [(0, 950), (1, 900)], vol=.75, att=.012, rel=.06, bright=.8)
    throat(b, .6, .5, [(0, 760), (.25, 1420), (1, 900)], [(0, 900), (.3, 1400), (1, 900)], [(0, 2100), (1, 2300)], growl=.35, vib=(17, .03), rel=.2)
    finish('pharoopoe', b, .2, .1)

    b = B(.8)                                               # a music box and a chirp
    for i, hz in enumerate((1319, 1661, 1976)):
        chime(b, .1 * i, .45, hz, .35)
    throat(b, .3, .34, [(0, 620), (.4, 940), (1, 760)], [(0, 600), (.4, 900), (1, 700)], [(0, 1700), (1, 2000)], vib=(15, .02), rel=.12)
    finish('chimelet', b, .22, .1)

    b = B(1.15)                                             # broken brass chord under a growl
    for i, hz in enumerate((330, 415, 494, 659)):
        brass(b, .12 * i, .8 - .1 * i, hz, .2, .03, .2)
    throat(b, .25, .75, [(0, 260), (.35, 430), (1, 280)], [(0, 520), (.4, 850), (1, 520)], [(0, 1300), (1, 1500)], growl=.4, rel=.25)
    finish('arpeggon', b, .2, .1)

    b = B(1.9)                                              # a crescendo: brass swells, the dragon roars, a gong
    for i, (st, hz) in enumerate(((0, 110), (.12, 165), (.24, 220), (.36, 277), (.48, 330))):
        brass(b, st, 1.45 - st, hz, .1 + .035 * i, .25, .3, 1.02)
    throat(b, .4, 1.25, [(0, 110), (.3, 215), (.7, 200), (1, 100)], [(0, 430), (.35, 820), (1, 430)], [(0, 1100), (.35, 1650), (1, 950)], growl=.6, breath=.35, vol=1.0, vib=(8, .02), rel=.4)
    throat(b, .5, 1.0, [(0, 330), (.3, 660), (1, 330)], [(0, 700), (.4, 1000), (1, 700)], [(0, 1600), (1, 1700)], vol=.28, vib=(7, .02), rel=.35)
    chime(b, .55, 1.3, 185, .4, ((1, 1), (1.5, .6), (2.2, .5), (3.1, .3)))
    finish('crescendrake', b, .25, .13, drive=1.35)


# ------------------------------------------------------------------ Mega cries
LIST = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mega_cries.txt')


def species():
    """(species, base cry) of every Mega, Gigantamax Mega and Primal that gets its cry from here.
    Once the cries are built in, the species point to them, so the pairs are kept in mega_cries.txt."""
    if os.path.exists(LIST):
        return [tuple(l.split()) for l in open(LIST)]
    out = []
    for f in sorted(glob.glob('src/data/pokemon/species_info/*.h')):
        s = open(f, encoding='utf-8').read()
        for m in re.finditer(r'^    \[SPECIES_(\w+)\] =\n    \{\n(.*?)^    \},\n', s, re.S | re.M):
            if 'isMegaEvolution' in m.group(2) or re.search('_MEGA|_GMAX|_PRIMAL', m.group(1)):
                c = re.search(r'cryId = CRY_(\w+)', m.group(2)).group(1)
                if not re.search('_MEGA|_PRIMAL', c):
                    out.append((m.group(1), c))
    return out


def read_wav(p):
    with wave.open(p) as w:
        assert w.getnchannels() == 1 and w.getsampwidth() == 1, p
        return [(v - 128) / 128 for v in w.readframes(w.getnframes())], w.getframerate()


def at(x, i):
    j = int(i)
    if j < 0 or j + 1 >= len(x):
        return 0.0
    k = i - j
    return x[j] * (1 - k) + x[j + 1] * k


def mega(name, x, rate, gmax):
    rnd = random.Random(name)
    ratio = rate / RATE
    dur0 = len(x) / rate
    pitch = (.74 if gmax else .82) + rnd.uniform(-.03, .03)
    # the head of the cry is held a little: a stutter that swells into the full call
    dur = min(1.75, dur0 / pitch + .22)
    n = int(dur * RATE)
    head = .13 + rnd.uniform(0, .05)
    buf = [0.0] * n
    peak = max(1e-6, max(map(abs, x)))
    x = [v / peak for v in x]
    for i in range(n):
        t = i / RATE
        g = min(1, .35 + .65 * t / .25)
        bend = 1 + .05 * math.sin(math.pi * min(1, t / dur))
        src = t * RATE * ratio
        v = .62 * at(x, (src - head * RATE * ratio) * pitch * bend)
        if t < head:
            v += .5 * at(x, src * pitch * 1.06)
        v += .42 * at(x, (src - head * RATE * ratio) * pitch * .5) * (1 if t < dur * .8 else (dur - t) / (dur * .2))
        v += .3 * at(x, (src - (head + .012) * RATE * ratio) * pitch * 1.012)
        v *= 1 + (.3 if gmax else .22) * math.sin(TAU * (31 if gmax else 38) * t)
        buf[i] = v * g
    # a little lost length is covered by the echo
    finish(name.lower(), buf, .38 if gmax else .3, .105, drive=1.9 if gmax else 1.6)


if __name__ == '__main__':
    megas = species()
    if '--list' in sys.argv:
        print('\n'.join('%s %s' % m for m in megas)); sys.exit()
    new_cries()
    for sp, cry in megas:
        x, r = read_wav(OUT % cry.lower())
        mega(sp, x, r, sp.endswith('_GMAX'))
    print('cries: 17 new Pokemon,', len(megas), 'Megas')
