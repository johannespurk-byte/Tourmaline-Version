#!/usr/bin/env python3
"""Tourmaline: the cries of the new Eternia Pokemon and of every Mega without its own cry.

New Pokemon: synthesised from scratch. A throat is modelled as a stack of harmonics shaped by
two formants (that makes calls sound like a mouth), plus growl, breath, bubbles and chimes.
Megas: built from the cry of the base form. VOICES gives each one a character (fire crackles and
roars, ghosts call backwards and echo, steel rings, fairies sing in thirds, ...) and a size: that
decides pitch, melody, length and what is laid over it, so that no two sound alike.
Run from the repository root; --list prints the Megas only.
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
    """pitch, f1, f2: lists of (time 0..1, Hz). The voice wavers a little, breathes at its start,
    gets brighter where it is loud and has a third, fixed formant, like a real throat."""
    rnd = random.Random(seed * 7919 + int(pitch[0][1]))
    ph = 0.0
    n = int(dur * RATE)
    last = drift = goal = 0.0
    f3 = 1.55 * max(v for _, v in f2)
    for i in range(n):
        t = i / RATE
        u = i / n
        if i % 160 == 0:
            goal = rnd.uniform(-1, 1)
        drift += (goal - drift) * .012
        scoop = 1 - .16 * math.exp(-t / .018)                 # the voice slides into its first note
        f = interp(pitch, u) * scoop * (1 + .013 * drift + vib[1] * math.sin(TAU * vib[0] * t) * min(1, t / .12))
        ph += f / RATE
        a1, a2 = interp(f1, u), interp(f2, u)
        e = env(t, dur, att, rel) * (1 + .35 * math.exp(-t / .05))
        tilt = bright * (.86 + .14 * min(1, e))
        v = 0
        k = 1
        while k * f < 5900 and k <= 18:
            hz = k * f
            g = math.exp(-((hz - a1) / 300) ** 2) + .8 * math.exp(-((hz - a2) / 430) ** 2) + .3 * math.exp(-((hz - f3) / 520) ** 2) + .13 / k
            v += g * tilt ** (k - 1) * math.sin(TAU * ph * k + .6 * k * k % TAU)
            k += 1
        if growl:
            v *= 1 - growl * (.5 + .5 * math.sin(TAU * ph * .5)) - growl * .35 * rnd.random()
        air = breath + .22 * math.exp(-t / .03) + .05
        last = last * .35 + rnd.uniform(-1, 1) * .65
        v += air * last * (.6 + .4 * math.sin(TAU * ph))      # the breath pulses with the voice
        j = int(start * RATE) + i
        if j < len(buf):
            buf[j] += v * vol * e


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


def lowpass(x, k):
    y = 0.0
    out = []
    for v in x:
        y += (v - y) * k
        out.append(y)
    return out


def finish(name, buf, echo=0.0, delay=.09, drive=0.0, soft=.8, loud=.27):
    """echo, a little warmth, then every cry is brought to the same loudness"""
    if echo:
        d, d2 = int(delay * RATE), int(delay * 1.73 * RATE)
        wet = lowpass(buf, .5)
        for i in range(d, len(buf)):
            wet[i] += wet[i - d] * echo * .6
            buf[i] += wet[i - d] * echo + (wet[i - d2] * echo * .5 if i >= d2 else 0)
    buf = lowpass(buf, soft)
    for _ in range(2):                                      # nothing below 130 Hz: the small speakers only rattle
        buf = [v - low for v, low in zip(buf, lowpass(buf, .06))]
    peak = max(1e-6, max(map(abs, buf)))
    buf = [v / peak for v in buf]
    if drive:
        buf = [math.tanh(v * drive) for v in buf]
    act = [v * v for v in buf if abs(v) > .02] or [1]
    gain = loud / math.sqrt(sum(act) / len(act))
    buf = [math.tanh(v * gain * 1.05) for v in buf]
    peak = max(map(abs, buf))
    if peak > .95:
        buf = [v * .95 / peak for v in buf]
    k = int(.02 * RATE)
    for i in range(k):
        buf[-1 - i] *= i / k
    with wave.open(OUT % name, 'wb') as w:
        w.setnchannels(1); w.setsampwidth(1); w.setframerate(RATE)
        w.writeframes(bytes(max(0, min(255, int(round(128 + 122 * v)))) for v in buf))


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
        brass(b, st, 1.45 - st, hz, .5 + .06 * i, .06, .3, 1.02)
    throat(b, .14, 1.5, [(0, 110), (.3, 215), (.7, 200), (1, 100)], [(0, 430), (.35, 820), (1, 430)], [(0, 1100), (.35, 1650), (1, 950)], growl=.6, breath=.35, vol=1.0, vib=(8, .02), rel=.4)
    throat(b, .3, 1.2, [(0, 330), (.3, 660), (1, 330)], [(0, 700), (.4, 1000), (1, 700)], [(0, 1600), (1, 1700)], vol=.28, vib=(7, .02), rel=.35)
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


# species -> character(s), size: S small, M medium, L large, H huge (Gigantamax)
VOICES = {
    'VENUSAUR_GMAX': 'grass earth H', 'CHARIZARD_GMAX': 'fire dragon H', 'BLASTOISE_GMAX': 'water steel H',
    'BUTTERFREE_GMAX': 'bug wind H', 'PIKACHU_GMAX': 'electric normal M', 'MEOWTH_GMAX': 'steel normal M',
    'MACHAMP_GMAX': 'fighting earth H', 'GENGAR_GMAX': 'ghost poison H', 'KINGLER_GMAX': 'water bug H',
    'LAPRAS_GMAX': 'ice fairy H', 'EEVEE_GMAX': 'normal fairy M', 'SNORLAX_GMAX': 'earth normal H',
    'FURRET_MEGA': 'normal wind S', 'LUGIA_MEGA': 'psychic water L', 'HO_OH_MEGA': 'fire fairy L',
    'EXPLOUD_MEGA': 'normal fighting L', 'FLYGON_MEGA': 'dragon bug L', 'LUNATONE_MEGA': 'psychic ghost M',
    'SOLROCK_MEGA': 'psychic fire M', 'TROPIUS_MEGA': 'grass wind L', 'KYOGRE_MEGA': 'water dragon H',
    'GROUDON_MEGA': 'earth fire H', 'RAYQUAZA_PRIMAL': 'dragon wind H', 'LUXRAY_MEGA': 'electric dark L',
    'GARCHOMP_MEGA_Z': 'dragon steel L', 'REGIGIGAS_MEGA': 'steel earth H', 'GARBODOR_GMAX': 'poison earth H',
    'ZOROARK_MEGA': 'dark dragon L', 'ZOROARK_HISUI_MEGA': 'ghost dark L', 'GALVANTULA_MEGA': 'electric bug M',
    'VIVILLON_MEGA': 'bug fairy S', 'GOGOAT_MEGA': 'grass normal L', 'XERNEAS_MEGA': 'fairy psychic L',
    'YVELTAL_MEGA': 'dark wind L', 'VOLCANION_MEGA': 'fire water L', 'MELMETAL_GMAX': 'steel electric H',
    'RILLABOOM_GMAX': 'grass fighting H', 'CINDERACE_GMAX': 'fire fighting H', 'INTELEON_GMAX': 'water wind H',
    'CORVIKNIGHT_GMAX': 'steel wind H', 'ORBEETLE_GMAX': 'bug psychic H', 'DREDNAW_GMAX': 'water earth H',
    'COALOSSAL_GMAX': 'earth steel H', 'FLAPPLE_GMAX': 'dragon poison H', 'APPLETUN_GMAX': 'grass dragon H',
    'SANDACONDA_GMAX': 'earth wind H', 'TOXTRICITY_AMPED_GMAX': 'electric poison H',
    'TOXTRICITY_LOW_KEY_GMAX': 'poison electric H', 'CENTISKORCH_GMAX': 'fire bug H',
    'HATTERENE_GMAX': 'psychic fairy H', 'GRIMMSNARL_GMAX': 'dark fighting H', 'ALCREMIE_GMAX': 'fairy normal H',
    'COPPERAJAH_GMAX': 'steel normal H', 'DURALUDON_GMAX': 'steel dragon H', 'ETERNATUS_MEGA': 'poison dragon H',
    'URSHIFU_SINGLE_STRIKE_GMAX': 'fighting dark H', 'URSHIFU_RAPID_STRIKE_GMAX': 'fighting water H',
    'CALYREX_ICE_MEGA': 'ice psychic L', 'CALYREX_SHADOW_MEGA': 'ghost psychic L', 'FLAMIGO_MEGA': 'wind fighting M',
    'ORACERVID_MEGA': 'psychic grass L', 'FENRIGORE_MEGA': 'fire ice L', 'TOXOLOTL_MEGA': 'poison water L',
    'HAXORUS_MEGA': 'dragon fighting L', 'DRAGAPULT_MEGA': 'ghost dragon L', 'HYDREIGON_MEGA': 'dark poison H',
    'KINGDRA_MEGA': 'water psychic L', 'CRESCENDRAKE_MEGA': 'dragon fairy H',
}
SIZES = {'S': (.95, 1.25), 'M': (.88, 1.35), 'L': (.79, 1.6), 'H': (.70, 1.8)}   # pitch, longest cry (s)

# the melody of the call: speed of the base cry over time (0..1)
BENDS = {
    'fire': [(0, .82), (.25, 1.12), (.7, 1.0), (1, .74)], 'water': [(0, .9), (.3, 1.05), (.55, .92), (.8, 1.05), (1, .85)],
    'grass': [(0, .95), (.5, 1.04), (1, .9)], 'electric': [(0, 1.0), (.15, 1.25), (.3, 1.0), (.7, 1.08), (1, 1.2)],
    'psychic': [(0, .86), (.6, 1.0), (1, 1.16)], 'ghost': [(0, 1.1), (.4, .9), (.7, 1.0), (1, .7)],
    'dragon': [(0, .72), (.35, 1.1), (.75, 1.02), (1, .66)], 'steel': [(0, 1.0), (1, .94)],
    'earth': [(0, .9), (.2, 1.0), (1, .7)], 'fairy': [(0, .96), (.3, 1.12), (.6, 1.0), (1, 1.14)],
    'bug': [(0, 1.05), (.5, .96), (1, 1.1)], 'dark': [(0, 1.08), (.3, 1.0), (1, .68)],
    'wind': [(0, .84), (.25, 1.2), (.65, 1.12), (1, .82)], 'fighting': [(0, 1.1), (.2, 1.0), (1, .88)],
    'normal': [(0, .88), (.3, 1.08), (1, .86)], 'poison': [(0, 1.0), (.25, .86), (.5, 1.02), (.75, .84), (1, .9)],
    'ice': [(0, 1.06), (.5, 1.0), (1, 1.05)],
}


def call(x, step, pitch, bend, start, n, repeat=()):
    """the base cry, played at another speed; repeat: (seconds, ...) = it is cut off and begins again"""
    out = [0.0] * n
    first = int(start * RATE)
    long = len(x) / (step * pitch)                          # samples until the cry is over
    cuts = [int(c * RATE) for c in repeat]
    pos = 0.0
    for i in range(first, n):
        u = min(1, (i - first) / max(1, long + sum(cuts)))
        if i - first in cuts:
            pos = 0.0
        v = at(x, pos)
        near = min([abs(i - first - c) for c in cuts] or [999])
        out[i] = v * min(1, near / 60)
        pos += step * pitch * interp(bend, u)
    return out


def follow(x, ms=12):
    """how loud the call is at every moment"""
    k = 1 / (ms / 1000 * RATE)
    y, out = 0.0, []
    for v in x:
        a = abs(v)
        y += (a - y) * (k * 3 if a > y else k)
        out.append(min(1, y * 2.2))
    return out


def add(buf, x, vol):
    for i, v in enumerate(x[:len(buf)]):
        buf[i] += v * vol


def paint(kind, amount, buf, e, x, step, pitch, bend, start, dur, rnd):
    """lays the character over the call. e: its loudness"""
    n = len(buf)
    if kind == 'fire':                                      # a second roar below, embers
        ph = last = 0.0
        for i in range(n):
            last = last * .7 + rnd.uniform(-1, 1) * .3
            spark = rnd.uniform(-1, 1) if rnd.random() < .012 * e[i] else 0
            buf[i] += amount * e[i] * (.75 * last + .5 * spark)
            buf[i] *= 1 - .25 * amount * (rnd.random())
    elif kind == 'water':                                   # it comes from below the surface
        low = lowpass(buf, .22)
        for i in range(n):
            t = i / RATE
            k = amount * (.45 + .4 * math.sin(TAU * 5.5 * t))
            buf[i] = buf[i] * (1 - k) + 1.6 * low[i] * k
        for i in range(5):
            bubble(buf, start + rnd.uniform(0, .75) * dur, rnd.uniform(190, 420), .22 * amount, .1)
    elif kind == 'grass':                                   # a wooden horn, rustling leaves
        ph = last = 0.0
        for i in range(n):
            t = i / RATE
            ph += 98 * interp(bend, i / n) / RATE
            r = rnd.uniform(-1, 1); hi = r - last; last = r
            buf[i] += amount * e[i] * (.3 * sum(math.sin(TAU * ph * h) / h for h in (1, 3, 5)) + .12 * hi * (math.sin(TAU * 7 * t) > .2))
    elif kind == 'electric':                                # humming, sparks at the front and the end
        for i in range(n):
            t = i / RATE
            sq = 1 if math.sin(TAU * 62 * t) > 0 else -1
            buf[i] *= 1 + .4 * amount * sq
            if rnd.random() < (.02 if t < start + .12 or t > dur * .75 else .003):
                hz, m = rnd.uniform(1800, 4200), rnd.uniform(.2, .5) * amount
                for j in range(i, min(n, i + 110)):
                    buf[j] += m * math.sin(TAU * hz * (j - i) / RATE) * (1 - (j - i) / 110)
    elif kind == 'psychic':                                 # many voices, swelling glass
        for d in (.985, 1.018):
            add(buf, call(x, step, pitch * d, bend, start + .015, n), .38 * amount)
        for h, hz in enumerate((740, 1109, 1480)):
            hz *= rnd.uniform(.97, 1.03)
            for i in range(n):
                u = i / n
                buf[i] += .11 * amount * math.sin(TAU * hz * i / RATE) * (.5 + .5 * math.sin(TAU * (3 + h) * i / RATE)) * u * min(1, (1 - u) * 6)
    elif kind == 'ghost':                                   # the call is heard backwards first, then wavers
        m = int(.34 * RATE)
        back = call(x, step, pitch * 1.1, [(0, 1), (1, 1)], 0, m)[::-1]
        for i in range(min(m, n)):
            buf[i] += .75 * amount * back[i] * (i / m) ** 1.5
        dry = buf[:]
        for i in range(n):
            t = i / RATE
            buf[i] = .7 * dry[i] + .55 * amount * at(dry, i - 60 - 45 * math.sin(TAU * 4.3 * t))
    elif kind == 'dragon':                                  # a deep second throat
        low = call(x, step, pitch * .5, bend, start + .02, n)
        ph = last = 0.0
        for i in range(n):
            ph += 58 * interp(bend, i / n) / RATE
            last = last * .8 + rnd.uniform(-1, 1) * .2
            buf[i] = buf[i] * (1 - .35 * amount * (.5 + .5 * math.sin(TAU * ph))) + amount * (.62 * low[i] + .3 * e[i] * last)
    elif kind == 'steel':                                   # ringing plates
        hz = rnd.uniform(290, 430)
        dry = buf[:]
        d = int(RATE / hz)
        for i in range(n):
            if i >= d:
                dry[i] += .62 * dry[i - d]
            buf[i] = .6 * buf[i] + amount * (.4 * dry[i] + .3 * buf[i] * math.sin(TAU * hz * 2.76 * i / RATE))
        chime(buf, start * .5, .7, hz * 2.1, .4 * amount, ((1, 1), (1.51, .7), (2.76, .5), (4.1, .3)))
    elif kind == 'earth':                                   # the ground shakes, stones roll
        ph = last = 0.0
        for i in range(n):
            t = i / RATE
            ph += (46 + 60 * math.exp(-t / .07)) / RATE
            last = last * .9 + rnd.uniform(-1, 1) * .1
            thud = math.exp(-t / .22) + .5 * e[i]
            buf[i] += amount * (.45 * thud * math.sin(TAU * ph) + 1.3 * e[i] * last * (.6 + .4 * math.sin(TAU * 13 * t)))
    elif kind == 'fairy':                                   # sung in thirds, small bells
        add(buf, call(x, step, pitch * 1.26, bend, start + .02, n), .45 * amount)
        add(buf, call(x, step, pitch * 1.5, bend, start + .05, n), .28 * amount)
        for i, hz in enumerate((1568, 1976, 2349, 3136)):
            chime(buf, start + .11 * i, .5, hz, .16 * amount)
    elif kind == 'bug':                                     # chirring wings
        for i in range(n):
            t = i / RATE
            buf[i] *= 1 - .75 * amount * (.5 + .5 * math.sin(TAU * (34 + 9 * math.sin(TAU * 2 * t)) * t))
            buf[i] += .13 * amount * e[i] * math.sin(TAU * 3100 * t) * (math.sin(TAU * 68 * t) > 0)
    elif kind == 'dark':                                    # a snarl under it
        low = call(x, step, pitch * .62, bend, start + .01, n)
        ph = 0.0
        for i in range(n):
            ph += (41 + 8 * math.sin(i / RATE * 9)) / RATE
            saw = 2 * (ph % 1) - 1
            buf[i] += amount * low[i] * (.55 + .45 * saw)
    elif kind == 'wind':                                    # a screech above, rushing air
        add(buf, call(x, step, pitch * 2.0, bend, start, n), .26 * amount)
        l1 = l2 = 0.0
        for i in range(n):
            u = i / n
            k = .12 + .3 * math.sin(math.pi * u)
            l1 += (rnd.uniform(-1, 1) - l1) * k; l2 += (l1 - l2) * .04
            buf[i] += amount * .5 * (l1 - l2) * math.sin(math.pi * u)
    elif kind == 'normal':                                  # chest and octave
        add(buf, call(x, step, pitch * .5, bend, start, n), .4 * amount)
        add(buf, call(x, step, pitch * 1.007, bend, start + .02, n), .35 * amount)
    elif kind == 'fighting':                                # a shout: hard front, a punch
        for i in range(min(n, int(.12 * RATE))):
            t = i / RATE
            buf[i] += amount * .9 * math.exp(-t / .03) * math.sin(TAU * (90 + 160 * math.exp(-t / .015)) * t)
        for i in range(n):
            buf[i] = math.tanh(buf[i] * (1 + 1.2 * amount))
    elif kind == 'poison':                                  # it gurgles
        for i in range(n):
            t = i / RATE
            buf[i] *= 1 - amount * .6 * (.5 + .5 * math.sin(TAU * (17 + 6 * math.sin(TAU * 3 * t)) * t))
        for i in range(7):
            bubble(buf, rnd.uniform(0, .85) * dur, rnd.uniform(140, 300), .26 * amount, .08, 1.8)
    elif kind == 'ice':                                     # glass breaks at the front, cold shimmer
        r0 = 0.0
        for i in range(n):
            t = i / RATE
            r = rnd.uniform(-1, 1); hi = r - r0; r0 = r
            buf[i] += amount * hi * (.35 * math.exp(-t / .04) + .05 * e[i])
        for i in range(7):
            chime(buf, rnd.uniform(0, .6) * dur, .35, rnd.uniform(2300, 4600), .15 * amount, ((1, 1), (1.34, .5)))


def mega(name, x, rate, gmax):
    rnd = random.Random(name)
    *kinds, size = VOICES[name].split()
    pitch, longest = SIZES[size]
    pitch *= rnd.uniform(.97, 1.03)
    step = rate / RATE
    peak = max(1e-6, max(map(abs, x)))
    x = [v / peak for v in x]
    first = next(i for i, v in enumerate(x) if abs(v) > .12)
    x = x[max(0, first - 40):]
    main = kinds[0]
    bend = BENDS[main]
    body = len(x) / rate / pitch
    # how the call begins
    start = {'ghost': .3, 'psychic': .06, 'steel': .05, 'earth': .07}.get(main, 0.0)
    repeat = {'fighting': (.13,), 'electric': (.07, .14), 'bug': (.09, .18), 'normal': (.15,), 'dragon': (.11,)}.get(main, ())
    if body > 1.25:
        repeat = repeat[:1]
    tail = .16 if size in 'SM' else .28
    dur = min(longest, start + sum(repeat[-1:]) + body + tail)
    n = int(dur * RATE)
    buf = call(x, step, pitch, bend, start, n, repeat)
    e = follow(buf)
    for i, kind in enumerate(kinds):
        paint(kind, (1.0, .55)[i], buf, e, x, step, pitch, bend, start, dur, rnd)
    # it swells, and the end fades even when the call had to be cut
    fade = int(.18 * RATE)
    for i in range(n):
        buf[i] *= min(1, .45 + .55 * i / RATE / .12) * min(1, (n - i) / fade)
    if gmax:                                                # a giant: the same call once more, far below
        add(buf, call(x, step, pitch * .5, bend, start + .03, n), .35)
    echo = {'ghost': .5, 'psychic': .42, 'ice': .4, 'steel': .3, 'fighting': .18, 'electric': .18, 'bug': .15}.get(main, .28)
    drive = {'fire': 1.9, 'dragon': 1.9, 'dark': 1.8, 'earth': 1.7, 'fighting': 1.8, 'electric': 1.6, 'fairy': 0, 'psychic': 0, 'ice': 0}.get(main, 1.3)
    soft = {'water': .55, 'earth': .6, 'dragon': .7, 'dark': .65, 'ice': 1.0, 'electric': 1.0, 'fairy': .95, 'steel': .95}.get(main, .8)
    finish(name.lower(), buf, echo, .13 if main in ('ghost', 'psychic') else .1, drive, soft, .3)


if __name__ == '__main__':
    megas = species()
    if '--list' in sys.argv:
        print('\n'.join('%s %s' % m for m in megas)); sys.exit()
    # the voices of the new Pokemon come from new_mons/cries_voices.py
    for sp, cry in megas:
        x, r = read_wav(OUT % cry.lower())
        mega(sp, x, r, sp.endswith('_GMAX'))
    print('cries:', len(megas), 'Megas')
