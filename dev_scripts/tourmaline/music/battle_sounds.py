#!/usr/bin/env python3
"""Tourmaline: the sounds of the attacks, all computed here: for every type the call when the attack begins and the hit, and the sounds of what
   happens in between (swing, charge, beam ...). Writes the samples, the voice group tourmaline_battle, the songs and their lines in the lists of the game.
   python3 dev_scripts/tourmaline/music/battle_sounds.py"""
import os
import re
import sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import samples
from samples import R, hp, lp, rnd, saw, t
from arranger import Track, write_midi, tempo_ev, timesig_ev, TPQ
from ui_sounds import bell, chord, glass, hz, mix, pop, soft

TAU = 2 * np.pi


def sweep(f0, f1, sec, decay=8., curve=1., shape=0.):
    """a tone that slides from f0 to f1; shape > 0 adds overtones"""
    x = t(sec)
    p = TAU * np.cumsum(f0 * (f1 / f0) ** ((x / sec) ** curve)) / R
    y = np.sin(p)
    if shape:
        y = np.tanh(y * (1 + 4 * shape)) + shape * .4 * np.sin(2 * p)
    return y * np.exp(-x * decay) * (1 - np.exp(-x * 900))


def noise(sec, lo, hi, decay=12., attack=.002):
    x = t(sec)
    n = rnd.normal(size=len(x))
    n = lp(hp(n, lo), hi, 2)
    return n / (abs(n).max() + 1e-9) * np.exp(-x * decay) * (1 - np.exp(-x / attack))


def air(sec, f0, f1, width=.5, peak=.5):
    """air that rushes past: noise through a band that moves from f0 to f1"""
    x = t(sec)
    n = rnd.normal(size=len(x)); a = b = 0.; y = np.empty_like(x)
    f = f0 * (f1 / f0) ** (x / sec)
    for i in range(len(x)):                     # a resonant filter whose frequency moves
        g = 2 * np.sin(np.pi * min(f[i], 2800) / R)
        a += g * b
        h = n[i] - a - width * b
        b += g * h
        y[i] = b
    e = np.where(x / sec < peak, x / sec / peak, (1 - x / sec) / (1 - peak))
    return y / abs(y).max() * np.clip(e, 0, 1) ** 1.4


def crackle(sec, rate, lo=1500, decay=8.):
    x = t(sec)
    k = (rnd.random(len(x)) < rate / R) * rnd.normal(size=len(x))
    y = hp(np.convolve(k, np.exp(-np.arange(70) / 11.))[:len(x)], lo)
    return y / (abs(y).max() + 1e-9) * np.exp(-x * decay)


def thump(f=150, sec=.22, decay=17):
    return sweep(f * 2.1, f * .55, sec, decay, .45, .3)


def buzz(f, sec, decay=10., wob=0.):
    x = t(sec)
    return saw(f, x + wob * np.sin(TAU * 31 * x) / f) * np.exp(-x * decay)


def ringmod(f1, f2, sec, decay=8.):
    x = t(sec)
    return np.sin(TAU * f1 * x) * np.sin(TAU * f2 * x) * np.exp(-x * decay)


def bubbles(sec, n, lo=300, hi=1100):
    return mix(*[(i * sec / n + rnd.random() * .01, .6 + .4 * rnd.random(), sweep(f, f * 1.9, .055, 26, .8)) for i, f in enumerate(rnd.uniform(lo, hi, n))])


def shatter(sec, n, lo=2200, hi=5600):
    return mix(*[(rnd.random() ** 2 * sec * .6, .4 + .6 * rnd.random(), np.sin(TAU * f * t(.12)) * np.exp(-t(.12) * 34)) for f in rnd.uniform(lo, hi, n)])


# ------------------------------------------------------------------ the hits, one for every type (player SE1)
HITS = {
    'normal': lambda: mix((0, 1, thump(165)), (0, .8, noise(.12, 500, 4200, 34))),
    'fighting': lambda: mix((0, 1, thump(120, .26, 13)), (0, 1, noise(.09, 900, 5200, 48)), (.012, .6, noise(.14, 200, 1500, 24))),
    'flying': lambda: mix((0, .9, air(.2, 2600, 700, .4, .18)), (.02, .8, thump(210, .14, 26)), (.03, .5, noise(.12, 2200, 6000, 26))),
    'poison': lambda: mix((0, .8, thump(130, .18, 20)), (.01, .9, bubbles(.26, 9, 190, 620)), (0, .5, noise(.24, 300, 1900, 14))),
    'ground': lambda: mix((0, 1, thump(85, .34, 9)), (0, .8, noise(.32, 60, 900, 11)), (.03, .4, crackle(.24, 260, 400, 12))),
    'rock': lambda: mix((0, 1, thump(110, .22, 15)), (0, .9, noise(.1, 700, 3600, 40)), (.05, .7, noise(.08, 500, 2800, 42)), (.11, .5, noise(.1, 400, 2400, 40))),
    'bug': lambda: mix((0, .8, thump(190, .12, 28)), (0, .8, buzz(155, .2, 11, .16)), (.01, .6, noise(.06, 2400, 6000, 60)), (.06, .5, noise(.06, 2400, 6000, 60))),
    'ghost': lambda: mix((0, .7, thump(95, .24, 13)), (0, .9, ringmod(523, 37, .36, 7)), (.02, .6, sweep(880, 260, .32, 8, .7)), (0, .3, air(.34, 900, 300))),
    'steel': lambda: mix((0, .6, noise(.05, 1500, 6000, 70)), *[(0, g, np.sin(TAU * f * t(.42)) * np.exp(-t(.42) * d)) for f, g, d in ((1046, .8, 9), (1689, .7, 11), (2731, .6, 14), (3890, .4, 20), (523, .5, 12))], (0, .5, thump(150, .12, 30))),
    'fire': lambda: mix((0, .9, thump(120, .24, 13)), (0, 1, noise(.38, 250, 3200, 9, .012)), (.02, .6, crackle(.34, 420, 1200, 8))),
    'water': lambda: mix((0, .8, noise(.3, 500, 4200, 12, .006)), (0, .7, thump(150, .16, 20)), (.05, .7, bubbles(.2, 7, 420, 1300))),
    'grass': lambda: mix((0, .9, air(.14, 1400, 2700, .5, .3)), (.03, .8, noise(.06, 2600, 6200, 55)), (.07, .6, noise(.08, 2000, 6200, 46)), (.02, .7, thump(200, .12, 28))),
    'electric': lambda: mix((0, .9, buzz(98, .3, 9, .5)), (0, .9, crackle(.3, 900, 1700, 7)), (0, .6, sweep(2900, 320, .09, 20, .6, .5)), (0, .4, thump(130, .14, 24))),
    'psychic': lambda: mix((0, .8, sweep(1500, 380, .34, 8, .6)), (0, .7, ringmod(740, 93, .34, 8)), (.04, .6, sweep(520, 1240, .28, 9)), (0, .4, thump(140, .14, 24))),
    'ice': lambda: mix((0, .9, shatter(.3, 16)), (0, .7, noise(.07, 2600, 6400, 48)), (0, .5, thump(170, .12, 28)), (.02, .5, glass('E7', .24, 14, .2))),
    'dragon': lambda: mix((0, 1, thump(100, .3, 11)), (0, .9, buzz(73, .38, 7, .3)), (.01, .7, noise(.34, 250, 2100, 10)), (0, .5, sweep(620, 140, .3, 9, .7, .4))),
    'dark': lambda: mix((0, 1, thump(88, .28, 12)), (0, .8, sweep(720, 90, .26, 10, .5, .6)), (.01, .6, noise(.18, 250, 1700, 20)), (.05, .4, ringmod(311, 23, .28, 10))),
    'fairy': lambda: mix((0, .6, thump(210, .1, 32)), *[(i * .024, .75, glass(n, .26, 13, .25)) for i, n in enumerate(('E6', 'A6', 'Db7', 'E7', 'A7'))]),
    'sound': lambda: mix((0, 1, thump(130, .2, 16)), (0, .8, buzz(220, .28, 9)), (.0, .6, buzz(330, .28, 9)), (.03, .5, ringmod(1320, 55, .26, 10))),
}

def swell(y, curve=1.6):
    """grows until shortly before its end"""
    n = len(y); k = int(n * .8)
    return y * np.concatenate([np.linspace(.05, 1, k) ** curve, np.linspace(1, 0, n - k) ** .7])


def ring(partials, sec, decay):
    x = t(sec)
    return sum(g * np.sin(TAU * f * x) * np.exp(-x * decay * (1 + i * .25)) for i, (f, g) in enumerate(partials))


# ------------------------------------------------------------------ the calls, one for every type: when its attack begins (player SE1)
CASTS = {
    'normal': lambda: mix((0, .9, swell(air(.3, 500, 1900, .5, .8))), (.2, .7, pop('G4', .14, 24)), (.24, .6, pop('D5', .16, 20))),
    'fighting': lambda: mix((0, .8, thump(92, .16, 22)), (.13, 1, thump(104, .2, 18)), (.13, .7, air(.18, 700, 2400, .35, .5)), (0, .5, buzz(82, .3, 6, .2))),
    'flying': lambda: mix((0, .8, air(.16, 500, 2200, .3, .5)), (.13, .9, air(.17, 600, 2600, .28, .5)), (.27, 1, air(.2, 800, 2800, .25, .4)), (.05, .3, glass('A6', .3, 12))),
    'poison': lambda: mix((0, 1, bubbles(.44, 16, 130, 760)), (0, .6, sweep(210, 330, .42, 3, 1, .5)), (.1, .4, noise(.34, 900, 3600, 6, .08))),
    'ground': lambda: mix((0, 1, swell(noise(.46, 30, 380, 1.5, .05))), (0, .8, swell(buzz(46, .46, 1.5, .5))), (.12, .5, crackle(.34, 220, 300, 5))),
    'rock': lambda: mix(*[(i * .085, .6 + .13 * i, mix((0, 1, thump(150 - 12 * i, .1, 30)), (0, .7, noise(.06, 600, 3400, 52)))) for i in range(4)], (0, .4, swell(noise(.4, 60, 600, 2)))),
    'bug': lambda: mix((0, .9, swell(buzz(196, .36, 1.2, .25))), (.02, .6, swell(buzz(262, .34, 1.2, .3))), *[(.04 + i * .05, .4, noise(.03, 2600, 6000, 90)) for i in range(6)]),
    'ghost': lambda: mix((0, .9, swell(sweep(330, 247, .52, 1.2))), (0, .8, swell(sweep(349, 262, .52, 1.2))), (.05, .5, swell(air(.46, 400, 1300, .25, .7))), (.1, .4, ringmod(622, 9, .42, 4))),
    'steel': lambda: mix((0, .9, ring(((698, 1), (1174, .8), (1975, .7), (3322, .4)), .46, 7)), (.1, .9, ring(((1046, 1), (1760, .8), (2960, .6)), .36, 8)), (0, .5, air(.2, 1200, 2800, .2, .4))),
    'fire': lambda: mix((0, 1, swell(noise(.46, 160, 2400, 1.2, .05), 1.2)), (.05, .6, crackle(.4, 420, 1100, 3.5)), (0, .6, swell(sweep(90, 210, .44, 1, 1, .5)))),
    'water': lambda: mix((0, .9, swell(noise(.42, 300, 2600, 1.4, .05))), (0, .9, bubbles(.38, 12, 300, 1300)), (.06, .5, sweep(330, 760, .3, 6))),
    'grass': lambda: mix(*[(i * .045, .5 + .08 * i, air(.11, 1500 + 200 * i, 2800, .35, .4)) for i in range(6)], (.06, .5, chord(('A5', 'E6'), .07, .34, 9))),
    'electric': lambda: mix((0, .9, swell(crackle(.42, 700, 1500, .8))), (0, .9, swell(buzz(104, .42, .8, .6))), (.1, .5, swell(sweep(420, 1900, .32, .8, 1.5, .5)))),
    'psychic': lambda: mix((0, .8, swell(ringmod(587, 6, .5, 1))), (0, .7, swell(sweep(294, 880, .5, 1, 1.3))), (.14, .6, swell(sweep(880, 1760, .36, 1.5, 1.3))), (.2, .4, glass('D7', .3, 12))),
    'ice': lambda: mix(*[(i * .055, .55 + .06 * i, glass(n, .32, 12, .3)) for i, n in enumerate(('B5', 'E6', 'Gb6', 'B6', 'E7'))], (0, .6, swell(air(.4, 1800, 2800, .2, .7))), (.24, .5, shatter(.16, 7))),
    'dragon': lambda: mix((0, 1, swell(buzz(62, .5, 1, .5))), (0, .8, swell(noise(.5, 120, 1400, 1.5, .05))), (.05, .7, swell(sweep(130, 260, .44, 1, 1.2, .8))), (.05, .5, swell(sweep(196, 392, .44, 1, 1.2, .6)))),
    'dark': lambda: mix((0, 1, swell(sweep(150, 72, .48, .8, 1, .7))), (0, .7, swell(ringmod(233, 17, .48, 1))), (.02, .6, swell(air(.46, 1700, 300, .35, .75)))),
    'fairy': lambda: mix(*[(i * .042, .45 + .07 * i, glass(n, .34, 11, .25)) for i, n in enumerate(('A5', 'Db6', 'E6', 'Ab6', 'B6', 'E7'))], (.1, .35, bell('A5', .4, 7))),
    'sound': lambda: mix((0, .9, swell(buzz(147, .4, 1, .1))), (0, .7, swell(buzz(220, .4, 1, .1))), (0, .6, swell(buzz(294, .4, 1, .1))), (.2, .5, ringmod(1175, 40, .22, 7))),
}
# ------------------------------------------------------------------ what happens before and after (player SE2)
ACTS = {
    'whoosh': lambda: air(.26, 420, 2300, .45, .6),
    'swing': lambda: air(.15, 900, 2800, .35, .55),
    'dash': lambda: mix((0, 1, air(.22, 2700, 500, .4, .22)), (0, .4, thump(190, .1, 32))),
    'cut': lambda: mix((0, .8, air(.11, 1900, 2800, .2, .25)), (.02, .8, noise(.14, 3200, 6400, 24)), (.02, .5, np.sin(TAU * 3520 * t(.2)) * np.exp(-t(.2) * 22))),
    'bite': lambda: mix((0, .6, air(.08, 1800, 700, .4, .5)), (.07, 1, noise(.05, 900, 5200, 80)), (.07, .8, thump(260, .1, 34)), (.1, .6, noise(.04, 1400, 5600, 90))),
    'charge': lambda: mix((0, .9, sweep(170, 1250, .52, .6, 1.5, .3) * np.linspace(.2, 1, int(.52 * R))), (0, .4, air(.52, 500, 2600, .5, .9))),
    'power': lambda: mix((0, 1, buzz(65, .5, 1.5, .4) * np.linspace(.3, 1, int(.5 * R))), (0, .6, noise(.5, 80, 900, 1.5, .1)), (.1, .5, sweep(220, 660, .4, 1, 1.4, .4))),
    'beam': lambda: mix((0, 1, sweep(1180, 820, .46, 3.2, 1, .7)), (0, .6, ringmod(1640, 47, .46, 3.5)), (0, .5, noise(.46, 900, 5000, 4))),
    'ray': lambda: mix((0, .9, sweep(2300, 900, .34, 4, .7, .2)), (0, .6, sweep(2310, 920, .34, 4, .7)), (.03, .4, glass('B6', .3, 11))),
    'flame': lambda: mix((0, 1, noise(.56, 180, 2600, 2.5, .09)), (.06, .5, crackle(.48, 500, 1200, 3.5))),
    'splash': lambda: mix((0, .9, noise(.44, 450, 4200, 5.5, .05)), (.04, .6, bubbles(.34, 10, 340, 1250))),
    'zap': lambda: mix((0, 1, crackle(.4, 1300, 1500, 4)), (0, .7, buzz(117, .4, 4, .6)), (0, .6, sweep(3100, 500, .07, 18, .6, .5)), (.16, .5, sweep(2700, 420, .07, 18, .6, .5))),
    'freeze': lambda: mix((0, .8, air(.4, 2000, 2800, .25, .4)), *[(.05 + i * .045, .55, glass(n, .2, 15, .2)) for i, n in enumerate(('B6', 'E7', 'Gb7', 'B7', 'E7'))]),
    'wind': lambda: mix((0, 1, air(.5, 500, 1500, .35, .45)), (.12, .7, air(.4, 1300, 2400, .25, .4))),
    'leaf': lambda: mix(*[(i * .05, .6 + .08 * i, air(.1, 1700 + 170 * i, 2700, .4, .4)) for i in range(5)]),
    'boom': lambda: mix((0, 1, sweep(150, 34, .62, 5, .5, .5)), (0, 1, noise(.62, 50, 2100, 6)), (0, .6, noise(.09, 800, 5200, 36)), (.08, .4, crackle(.5, 240, 500, 6))),
    'rumble': lambda: mix((0, 1, noise(.6, 30, 420, 2.6, .05)), (0, .8, buzz(41, .6, 2.5, .5)), (.05, .4, crackle(.5, 160, 300, 4))),
    'stomp': lambda: mix((0, 1, thump(74, .36, 9)), (0, .6, noise(.16, 120, 1500, 22))),
    'rocks': lambda: mix(*[(i * .055 + .01 * rnd.random(), .7 + .3 * rnd.random(), mix((0, 1, thump(rnd.uniform(110, 220), .12, 27)), (0, .8, noise(.07, 500, 3000, 46)))) for i in range(6)]),
    'goo': lambda: mix((0, 1, bubbles(.42, 13, 130, 520)), (0, .5, noise(.4, 200, 1300, 6, .04))),
    'gas': lambda: mix((0, 1, noise(.5, 1300, 5200, 3.5, .12)), (0, .4, noise(.5, 200, 900, 4, .1))),
    'hex': lambda: mix((0, .9, sweep(390, 330, .6, 2.5)), (0, .8, sweep(553, 470, .6, 2.5)), (.1, .6, ringmod(820, 13, .5, 4)), (0, .4, air(.6, 300, 1100))),
    'mind': lambda: mix((0, .8, ringmod(660, 7, .5, 3)), (0, .7, sweep(440, 990, .5, 3, 1.6)), (.1, .5, sweep(1320, 1980, .4, 5))),
    'drain': lambda: mix(*[(i * .075, .7, sweep(980 - 90 * i, 420 - 30 * i, .15, 12, .8)) for i in range(5)], (0, .35, air(.45, 2000, 600))),
    'heal': lambda: mix(*[(i * .06, .8, glass(n, .4, 9, .2)) for i, n in enumerate(('A5', 'Db6', 'E6', 'A6', 'Db7'))], (0, .35, soft('A4', .5, 5))),
    'up': lambda: mix(*[(i * .05, .7 + .06 * i, mix((0, 1, soft(n, .17, 12)), (0, .5, glass(n, .17, 18)))) for i, n in enumerate(('D5', 'Gb5', 'A5', 'D6', 'Gb6'))]),
    'down': lambda: mix(*[(i * .06, .9 - .06 * i, soft(n, .19, 10, -1.5)) for i, n in enumerate(('E5', 'C5', 'Ab4', 'Eb4'))]),
    'shield': lambda: mix((0, .8, glass('E6', .5, 7, .5)), (0, .8, glass('B6', .5, 7, .4)), (0, .6, sweep(330, 660, .3, 6)), (0, .4, noise(.1, 1500, 5200, 30))),
    'sparkle': lambda: mix(*[(i * .038, .5 + .5 * rnd.random(), glass(n, .16, 20, .25)) for i, n in enumerate(('E7', 'B6', 'Gb7', 'Db7', 'A7', 'E7', 'B7'))]),
    'kiss': lambda: mix((0, .7, sweep(900, 2300, .06, 14)), (.05, .8, glass('E6', .18, 18)), (.11, .9, glass('B6', .3, 12))),
    'lock': lambda: mix((0, .9, glass('B6', .07, 40, .1)), (.07, .9, glass('B6', .07, 40, .1)), (.14, 1, glass('E7', .16, 22, .1))),
    'chain': lambda: mix(*[(i * .05, .6 + .4 * rnd.random(), mix(*[(0, g, np.sin(TAU * f * k * t(.1)) * np.exp(-t(.1) * 38)) for f, g in ((1710, .8), (2790, .7), (4100, .5))])) for i, k in enumerate((1, 1.12, .94, 1.2, 1.03, .88))]),
    'gear': lambda: mix(*[(i * .045, .9, mix((0, 1, noise(.035, 1000, 4200, 90)), (0, .7, np.sin(TAU * 1240 * t(.05)) * np.exp(-t(.05) * 60)))) for i in range(8)]),
    'web': lambda: mix((0, 1, air(.3, 2700, 900, .3, .2)), (.14, .6, sweep(300, 700, .1, 18))),
    'buzz': lambda: mix((0, 1, buzz(174, .46, 2.5, .22)), (.03, .7, buzz(233, .42, 3, .3))),
    'roar': lambda: mix((0, 1, buzz(69, .62, 3, .55)), (0, .8, noise(.6, 150, 1500, 4, .04)), (0, .6, sweep(240, 110, .6, 3, .8, .8))),
    'time': lambda: mix((0, .8, glass('A4', .7, 4, .7)), (.18, .7, glass('A4', .5, 6, .7)), (.0, .6, sweep(1760, 110, .7, 2, 1.3))),
    'star': lambda: mix((0, .9, sweep(2900, 700, .42, 3, .8)), (0, .5, air(.42, 2700, 900, .3, .5)), (.06, .4, glass('E7', .3, 10))),
    'moon': lambda: mix((0, .8, soft('E4', .7, 4)), (.06, .7, glass('B5', .6, 6)), (.14, .7, glass('Gb6', .55, 6)), (.22, .8, glass('Db7', .5, 7))),
    'flash': lambda: mix((0, 1, sweep(700, 3200, .1, 6)), (.06, .9, glass('E7', .4, 9, .3)), (.06, .5, noise(.2, 2500, 6000, 18))),
    'coin': lambda: mix((0, .9, glass('B6', .09, 26, .6)), (.07, 1, glass('E7', .36, 11, .4)), (.13, .5, glass('B6', .2, 18, .6))),
    'swallow': lambda: mix((0, .9, sweep(420, 170, .13, 12)), (.12, 1, sweep(230, 560, .15, 14))),
    'yawn': lambda: mix((0, 1, sweep(520, 760, .3, 2)), (.28, .9, sweep(760, 300, .42, 4))),
    'laugh': lambda: mix(*[(i * .09, .9, sweep(640 - 40 * i, 430 - 30 * i, .08, 16, .7, .5)) for i in range(5)]),
}
VOL = dict(whoosh=88, swing=84, dash=92, wind=92, leaf=88, charge=78, power=92, beam=82, ray=74, hex=82, mind=78, shield=70, sparkle=60, heal=70, up=70, down=78, lock=66, coin=72, moon=72, time=80, star=76, buzz=78, flash=76, gas=84, freeze=78, kiss=72)


def register(names):
    """constants and the list of songs; numbers go on after the last one"""
    p = 'include/constants/songs.h'; s = open(p).read()
    q = 'sound/song_table.inc'; u = open(q).read()
    for n, player in names:
        c = n.upper()
        if not re.search(r'#define %s\s' % c, s):
            last = max(int(x) for x in re.findall(r'#define (?:SE|MUS|PH)_\w+\s+(\d+)', s) if int(x) < 2000)
            k = re.search(r'#define \w+\s+%d\b[^\n]*\n' % last, s)
            s = s[:k.end()] + '#define %-27s %d\n' % (c, last + 1) + s[k.end():]
        if '\tsong %s,' % n not in u:
            u = u.replace('\n\n\t.align 2\ndummy_song_header', '\n\tsong %s, MUSIC_PLAYER_%s, %d\n\n\t.align 2\ndummy_song_header' % (n, player, 1 if player == 'SE1' else 2), 1)
    open(p, 'w').write(s); open(q, 'w').write(u)


def main():
    lines, cfg, names = [], open('sound/songs/midi/midi.cfg').read(), []
    todo = [('hit_' + n, f, 104, 'SE1') for n, f in HITS.items()] + [('cast_' + n, f, 80, 'SE1') for n, f in CASTS.items()] + [('a_' + n, f, VOL.get(n, 90), 'SE2') for n, f in ACTS.items()]
    for i, (n, make, vol, player) in enumerate(todo):
        x = make()
        x = samples.polish(x, .2 if n[:4] in ('hit_', 'cast') else .14, .6 if n.startswith('hit_') else .35, drive=2.)
        samples.save('b_' + n, x)
        lines.append('\tvoice_directsound_no_resample 60, 0, DirectSoundWaveData_tm_i_b_%s, 255, 0, 255, 200 @ %d\n' % (n, i))
        name = 'se_tm_' + n
        tr = Track(0, i, 127, 64, name)
        beats = max(1, int(np.ceil(len(x) / R / .5 * TPQ)))
        tr.note(0, 60, beats, 127)
        write_midi('sound/songs/midi/%s.mid' % name, [tr], [tempo_ev(0, 120), timesig_ev(0, 4, 2)])
        new = '%-30s -E -G_tourmaline_battle -V%03d -P5' % (name + '.mid:', vol)
        cfg = re.sub(r'(?m)^%s\.mid:.*$' % name, new, cfg) if re.search(r'(?m)^%s\.mid:' % name, cfg) else cfg.rstrip('\n') + '\n' + new + '\n'
        names.append((name, player))
    assert len(lines) <= 128
    open('sound/songs/midi/midi.cfg', 'w').write(cfg)
    open('sound/voicegroups/tourmaline_battle.inc', 'w').write('voice_group tourmaline_battle\n' + ''.join(lines))
    p = 'sound/voice_groups.inc'; s = open(p).read()
    if 'tourmaline_battle.inc' not in s:
        open(p, 'w').write(s.rstrip('\n') + '\n.include "sound/voicegroups/tourmaline_battle.inc"\n')
    samples.enter(); register(names)
    print(len(todo), 'sounds,', sum(os.path.getsize('sound/direct_sound_samples/tm_i_b_%s.wav' % n) for n, *_ in todo) // 1024, 'KB')


if __name__ == '__main__':
    main()
