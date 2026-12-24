#!/usr/bin/env python3
"""Tourmaline: synthesised sound effects for the Phoenix Ash rebirth, raids and totem battles.

Writes sound/direct_sound_samples/tm_fx_*.wav, sound/songs/midi/se_tm_*.mid, the voice group
tourmaline_fx and the entries in midi.cfg. Every sound is one long sample, triggered by one note.
Run from the repository root.
"""
import math, os, random, re, struct, sys, wave
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'eternia_mons'))
from make_cries import throat, chime, brass, noise, RATE, TAU

NAMES = ['phoenix', 'totem_drum', 'totem_awaken', 'totem_call', 'totem_shield', 'totem_shatter', 'totem_rage', 'totem_stage',
         'raid_awaken', 'raid_shield', 'raid_break', 'raid_charge', 'raid_blast', 'raid_cheer']


def B(sec):
    return [0.0] * int(sec * RATE)


def boom(b, at, hz=70, vol=1.0, dur=.7, drop=2.6, click=.35, seed=1):
    """A big drum: a falling sine, a skin slap."""
    rnd = random.Random(seed); ph = 0
    for i in range(int(dur * RATE)):
        t = i / RATE; j = int(at * RATE) + i
        if j >= len(b): break
        ph += hz * (1 + drop * math.exp(-t * 34)) / RATE
        b[j] += vol * (math.sin(TAU * ph) + .35 * math.sin(TAU * ph * 1.59) * math.exp(-t * 14)) * math.exp(-t * 6.5 / dur)
        b[j] += vol * click * rnd.uniform(-1, 1) * math.exp(-t * 70)


def swell(b, at, dur, lo, hi, vol, seed=2, power=2.0):
    """Wind and fire that grow: filtered noise that opens up."""
    rnd = random.Random(seed); a = c = 0.0
    n = int(dur * RATE)
    for i in range(n):
        j = int(at * RATE) + i
        if j >= len(b): break
        u = i / n
        k = lo + (hi - lo) * u
        a += (rnd.uniform(-1, 1) - a) * k; c += (a - c) * k
        b[j] += vol * u ** power * c * 3


def choir(b, at, dur, hz, vol, vowel=(520, 950), att=.3, rel=.4):
    for det, v in ((1, 1), (1.006, .7), (.994, .7), (2.003, .35)):
        throat(b, at, dur, [(0, hz * det), (1, hz * det)], [(0, vowel[0] * .8), (.4, vowel[0]), (1, vowel[0] * .9)],
               [(0, vowel[1]), (1, vowel[1] * 1.1)], vol=vol * v * .4, vib=(5.2, .008), att=att, rel=rel, seed=int(hz * det))


def echo(b, delay, g, times=1):
    d = int(delay * RATE)
    for i in range(d, len(b)):
        b[i] += b[i - d] * g


def finish(name, b, drive=1.0, fade=.25):
    p = max(1e-6, max(map(abs, b)))
    b = [math.tanh(v / p * drive) for v in b]
    p = max(map(abs, b)); k = int(fade * RATE)
    for i in range(k):
        b[-1 - i] *= i / k
    path = 'sound/direct_sound_samples/tm_fx_%s.wav' % name
    with wave.open(path, 'wb') as w:
        w.setnchannels(1); w.setsampwidth(1); w.setframerate(RATE)
        w.writeframes(bytes(max(0, min(255, round(128 + 122 * v / p))) for v in b))
    return len(b) / RATE


def phoenix():
    # 0.0 crumbling to ashes, 1.3 silence and a heartbeat, 1.9 the fire swells, 2.9 the rebirth
    b = B(5.2)
    noise(b, 0, 1.1, .35, .55, att=.05, rel=.8, crackle=.03, seed=5)
    throat(b, .05, .9, [(0, 900), (.3, 700), (1, 210)], [(0, 1000), (1, 420)], [(0, 2100), (1, 1000)], vol=.4, vib=(11, .03), rel=.6, breath=.2)
    for t, v in ((1.35, .5), (1.62, .35), (2.0, .7), (2.24, .5)):
        boom(b, t, 58, v, .32, 1.2, .05)
    swell(b, 1.6, 1.3, .03, .6, 1.5, power=2.4)
    for i in range(14):                                       # sparks that rise faster and faster
        chime(b, 1.7 + 1.2 * (i / 14) ** .75, .4, 660 * 2 ** (i / 7), .05 + .012 * i)
    choir(b, 1.9, 1.2, 220, .5, att=.8, rel=.15); choir(b, 2.1, 1.0, 330, .4, att=.7, rel=.15)
    boom(b, 2.9, 46, 1.7, 1.3, 4, .9, seed=7)
    noise(b, 2.9, 1.5, .8, .25, att=.004, rel=1.4, crackle=.004, seed=9)
    # the call of the phoenix over a bright major chord
    throat(b, 2.98, 1.0, [(0, 700), (.12, 1500), (.35, 1880), (.6, 1720), (1, 980)], [(0, 1100), (.3, 1700), (1, 1000)], [(0, 2300), (.3, 3000), (1, 2200)],
           vol=1.0, vib=(9, .025), rel=.35, att=.02)
    throat(b, 3.75, .8, [(0, 1100), (.2, 1980), (.5, 2100), (1, 1300)], [(0, 1300), (.3, 1900), (1, 1200)], [(0, 2500), (1, 2600)], vol=.55, vib=(10, .03), rel=.4)
    for hz, v in ((220, .34), (277.2, .3), (330, .3), (440, .26), (554.4, .2)):
        choir(b, 2.92, 1.9, hz, v, (640, 1150), att=.05, rel=1.2)
    for i, hz in enumerate((880, 1108.7, 1318.5, 1760, 2217.5, 2637)):
        chime(b, 3.0 + .13 * i, 1.3, hz, .2)
        chime(b, 3.95 + .11 * i, 1.1, hz * (1 if i % 2 else 2) if hz < 1500 else hz, .09)
    echo(b, .17, .28)
    return finish('phoenix', b, 1.35, .5)


def drum():
    b = B(.95); boom(b, 0, 62, 1.4, .8, 3, .5); boom(b, .015, 118, .5, .3, 1.5, .3, 4); echo(b, .13, .22)
    return finish('totem_drum', b, 1.5)


def awaken():
    # the ground trembles, deep voices, stone on stone, then drum hits and a chord in the dark
    b = B(4.3)
    swell(b, 0, 2.3, .02, .12, 2.2, power=.8)
    for i in range(18):
        boom(b, .1 * i + random.Random(i).uniform(0, .05), 38 + i, .16 + .02 * i, .2, .6, .3, i)
    for hz, v in ((73.4, .9), (110, .6), (146.8, .35)):
        choir(b, .5, 2.2, hz, v, (430, 780), att=.9, rel=.3)
    for t in (.9, 1.5, 1.95, 2.25):
        boom(b, t, 60, .9, .6, 3, .5)
    boom(b, 2.6, 44, 2.0, 1.5, 4, .9)
    for hz, v in ((73.4, .8), (87.3, .5), (110, .6), (146.8, .5), (174.6, .35)):
        choir(b, 2.62, 1.6, hz, v, (620, 1100), att=.04, rel=1.0)
    chime(b, 2.62, 1.6, 146.8, .5, ((1, 1), (1.48, .6), (2.1, .45), (2.9, .3)))
    echo(b, .19, .26)
    return finish('totem_awaken', b, 1.5, .5)


def call():
    # two calls of a great horn over drums, an answer from far away
    b = B(3.1)
    for t, hz, d, v in ((0, 147, .75, .9), (.85, 196, 1.0, 1.0)):
        for det in (1, 1.004, .5):
            throat(b, t, d, [(0, hz * .86 * det), (.12, hz * det), (.85, hz * det), (1, hz * .9 * det)], [(0, 380), (.3, 560), (1, 400)], [(0, 800), (.3, 1250), (1, 900)],
                   vol=v * .5, vib=(6, .012), growl=.22, breath=.08, att=.06, rel=.2)
    for t in (0, .28, .42, .85, 1.13, 1.27, 1.41):
        boom(b, t, 64 if t in (0, .85) else 88, 1.0 if t in (0, .85) else .55, .4, 2.6, .4)
    throat(b, 2.05, .8, [(0, 262), (.2, 294), (1, 262)], [(0, 420), (1, 420)], [(0, 900), (1, 900)], vol=.22, vib=(6, .015), att=.1, rel=.35)
    echo(b, .21, .33)
    return finish('totem_call', b, 1.35, .4)


def shield():
    b = B(1.9)
    for i, hz in enumerate((294, 440, 587, 880)):
        chime(b, .11 * i, 1.5, hz, .4, ((1, 1), (2.01, .5), (3.03, .3), (4.7, .12)))
    boom(b, .34, 74, 1.0, .6, 2, .3)
    choir(b, .3, 1.4, 293.7, .7, (700, 1300), att=.1, rel=.9)
    echo(b, .11, .35)
    return finish('totem_shield', b, 1.2, .4)


def shatter():
    b = B(1.7)
    boom(b, 0, 60, 1.4, .5, 4, .9); noise(b, 0, .5, .9, .1, att=.002, rel=.45, crackle=.05)
    rnd = random.Random(8)
    for i in range(22):
        t = .02 + 1.0 * (i / 22) ** 1.6
        chime(b, t, rnd.uniform(.15, .4), rnd.uniform(1400, 5000), .3 * (1 - i / 26), ((1, 1), (1.71, .6), (2.63, .35)))
    echo(b, .09, .25)
    return finish('totem_shatter', b, 1.4, .3)


def rage():
    b = B(2.5)
    for i in range(12):
        boom(b, .11 * i, 60 + 3 * i, .45 + .05 * i, .3, 2.4, .5, i)
    throat(b, .3, 1.9, [(0, 82), (.3, 165), (.7, 150), (1, 70)], [(0, 480), (.3, 820), (1, 430)], [(0, 1200), (.3, 1750), (1, 950)], growl=.75, breath=.6, vol=1.3, vib=(17, .03), att=.08, rel=.7)
    throat(b, .4, 1.6, [(0, 123), (.3, 247), (1, 104)], [(0, 700), (.4, 1100), (1, 600)], [(0, 1700), (1, 1500)], growl=.5, vol=.55, vib=(13, .03), rel=.6)
    boom(b, 1.35, 42, 1.8, 1.1, 4, .8)
    echo(b, .14, .27)
    return finish('totem_rage', b, 1.9, .4)


def stage():
    # everything is pulled in, a breath of silence, the burst
    b = B(3.9)
    swell(b, 0, 1.75, .03, .5, 1.6, power=1.8)
    for hz, v in ((110, .6), (116.5, .5), (164.8, .4)):
        choir(b, .1, 1.6, hz, v, (380, 700), att=1.1, rel=.06)
    for i in range(10):
        boom(b, 1.7 * (1 - (1 - i / 10) ** 1.7), 66 + 5 * i, .3 + .06 * i, .22, 2, .4, i)
    boom(b, 1.95, 40, 2.2, 1.6, 5, 1.0)
    noise(b, 1.95, 1.3, .8, .3, att=.003, rel=1.2)
    for hz, v in ((110, .7), (130.8, .5), (164.8, .5), (220, .45), (329.6, .3)):
        choir(b, 1.97, 1.7, hz, v, (700, 1180), att=.03, rel=1.1)
    chime(b, 1.97, 1.6, 110, .6, ((1, 1), (1.48, .6), (2.1, .45), (2.9, .3)))
    echo(b, .18, .27)
    return finish('totem_stage', b, 1.6, .5)


def raid_awaken():
    # crystals ring one after the other, the air hums, then the den bursts open
    b = B(3.4)
    swell(b, 0, 1.75, .02, .4, 1.4, power=1.6)
    for i in range(16):
        chime(b, 1.65 * (i / 16) ** .8, .5, 196 * 2 ** (i * 2 / 12), .1 + .014 * i, ((1, 1), (2.76, .4), (5.4, .15)))
    for det in (1, 1.008, .5):
        throat(b, .1, 1.65, [(0, 98 * det), (1, 294 * det)], [(0, 350), (1, 900)], [(0, 900), (1, 2100)], vol=.4, growl=.3, att=.6, rel=.05)
    boom(b, 1.78, 44, 2.1, 1.4, 5, 1.0)
    noise(b, 1.78, 1.2, .8, .3, att=.003, rel=1.1)
    for hz, v in ((98, .7), (146.8, .6), (233.1, .5), (293.7, .4)):
        choir(b, 1.8, 1.5, hz, v, (680, 1200), att=.03, rel=1.0)
    echo(b, .16, .28)
    return finish('raid_awaken', b, 1.5, .5)


def raid_shield():
    b = B(1.6)
    for i, hz in enumerate((523, 659, 784)):
        chime(b, .13 * i, .7, hz, .45, ((1, 1), (2.76, .5), (5.4, .2)))
        noise(b, .13 * i, .08, .9, .35, att=.002, rel=.07)
    boom(b, .58, 84, 1.1, .6, 2, .4)
    for hz in (261.6, 392, 523, 1046):
        chime(b, .58, 1.0, hz, .35, ((1, 1), (2.01, .5), (3.01, .25)))
    echo(b, .08, .35)
    return finish('raid_shield', b, 1.3, .35)


def raid_break():
    # it cracks twice and bursts
    b = B(1.9)
    for t, v in ((0, .6), (.12, .8)):
        noise(b, t, .07, 1.0, .3, att=.001, rel=.06, crackle=.1); boom(b, t, 160, v, .12, 2, .7)
    boom(b, .26, 56, 1.8, .7, 5, 1.0); noise(b, .26, .7, .95, .2, att=.002, rel=.65, crackle=.06)
    rnd = random.Random(21)
    for i in range(30):
        chime(b, .27 + 1.2 * (i / 30) ** 1.5, rnd.uniform(.15, .45), rnd.uniform(1200, 4600), .32 * (1 - i / 34), ((1, 1), (2.76, .5), (4.1, .2)))
    echo(b, .1, .27)
    return finish('raid_break', b, 1.5, .35)


def raid_charge():
    # it hums higher and higher, with a pulse that gets faster
    b = B(2.6)
    for det, v in ((1, .8), (1.01, .6), (2.005, .4), (.5, .7)):
        throat(b, 0, 2.3, [(0, 82 * det), (.6, 196 * det), (1, 392 * det)], [(0, 320), (1, 1100)], [(0, 800), (1, 2600)], vol=v * .5, growl=.25, vib=(9, .02), att=.5, rel=.1)
    t, gap = 0.0, .34
    while t < 2.25:
        boom(b, t, 58 + 26 * t, .5 + .2 * t, .22, 2, .3); chime(b, t, .25, 440 * 2 ** (t / 1.4), .14); t += gap; gap = max(.07, gap * .86)
    swell(b, .2, 2.1, .05, .7, .9, power=2)
    return finish('raid_charge', b, 1.4, .25)


def raid_blast():
    b = B(2.5)
    swell(b, 0, .42, .1, .9, 1.0, power=1.2)
    throat(b, .4, .45, [(0, 900), (1, 160)], [(0, 1800), (1, 500)], [(0, 3000), (1, 1300)], vol=1.0, growl=.4, breath=.4, att=.01, rel=.1)
    boom(b, .8, 40, 2.4, 1.6, 6, 1.2, 5); boom(b, .93, 52, 1.2, .8, 4, .9, 6); boom(b, 1.1, 36, 1.2, 1.1, 4, .7, 7)
    noise(b, .8, 1.5, .9, .12, att=.002, rel=1.4, crackle=.02, seed=12)
    echo(b, .15, .25)
    return finish('raid_blast', b, 2.0, .45)


def raid_cheer():
    # many voices and hands, a bright triad on top
    b = B(2.2)
    rnd = random.Random(33)
    for i in range(20):
        hz = rnd.uniform(170, 420); t = rnd.uniform(0, .35)
        throat(b, t, rnd.uniform(1.0, 1.6), [(0, hz), (.3, hz * 1.25), (1, hz * .95)], [(0, 600), (1, 780)], [(0, 1100), (1, 1300)], vol=.17, breath=.35, vib=(rnd.uniform(4, 8), .03), att=.15, rel=.6, seed=i)
    for i in range(70):
        noise(b, rnd.uniform(.05, 1.8), .035, .8, .5, att=.001, rel=.03, seed=i)
    for i, hz in enumerate((523, 659, 784, 1046)):
        chime(b, .1 * i, .9, hz, .3)
    return finish('raid_cheer', b, 1.2, .5)


def vlq(n):
    o = [n & 127]
    while n > 127:
        n >>= 7; o.insert(0, 128 | n & 127)
    return bytes(o)


def midi(name, sec):
    ticks = int(sec * 2 * 24) + 6                             # 120 bpm, 24 ticks a beat
    ev = b'\0\xff\x51\x03\x07\xa1\x20'
    ev += b'\0\xc0' + bytes([NAMES.index(name)]) + b'\0\xb0\x07\x7f' + b'\0\x90\x3c\x7f' + vlq(ticks) + b'\x80\x3c\0' + b'\x06\xff\x2f\0'
    d = b'MThd' + struct.pack('>IHHH', 6, 0, 1, 24) + b'MTrk' + struct.pack('>I', len(ev)) + ev
    open('sound/songs/midi/se_tm_%s.mid' % name, 'wb').write(d)


if __name__ == '__main__':
    for n, f in zip(NAMES, (phoenix, drum, awaken, call, shield, shatter, rage, stage,
                              raid_awaken, raid_shield, raid_break, raid_charge, raid_blast, raid_cheer)):
        s = f(); midi(n, s); print('%-14s %.2f s' % (n, s))
    c = re.sub(r'^se_tm_.*\n', '', open('sound/songs/midi/midi.cfg').read(), flags=re.M).rstrip('\n') + '\n'
    c += ''.join('%-30s -E -R0 -G_tourmaline_fx -P5\n' % ('se_tm_%s.mid:' % n) for n in NAMES)
    open('sound/songs/midi/midi.cfg', 'w').write(c)
    open('sound/voicegroups/tourmaline_fx.inc', 'w').write('voice_group tourmaline_fx\n' + ''.join(
        '\tvoice_directsound 60, 0, DirectSoundWaveData_tm_fx_%s, 255, 0, 255, 200\n' % n for n in NAMES))
