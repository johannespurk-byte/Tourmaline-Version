#!/usr/bin/env python3
"""Tourmaline: the sounds of the raids (battle, lobby, rewards), all computed here. Writes the samples, the voice group tourmaline_raid,
   the songs and their lines in the lists of the game.
   python3 dev_scripts/tourmaline/music/raid_sounds.py"""
import os
import re
import sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import samples
from samples import R, lp, rnd, t
from arranger import Track, write_midi, tempo_ev, timesig_ev, TPQ
from ui_sounds import glass, hz, mix, soft
from battle_sounds import air, buzz, crackle, noise, register, ringmod, shatter, sweep, thump, TAU


def grow(x, power=1.5, lo=.05):
    return x * np.linspace(lo, 1, len(x)) ** power


def pad(notes, sec, attack=.1, decay=1.6):
    """voices in a hall: detuned soft saws"""
    x = t(sec); y = np.zeros_like(x)
    for n in notes:
        for d in (.996, 1., 1.005):
            for k in range(1, 6):
                y += np.sin(TAU * hz(n) * d * k * x + k) / k ** 1.7
    return y / abs(y).max() * np.minimum(1, x / attack) * np.exp(-np.maximum(0, x - attack) * decay)


def hall(x, delay=.09, g=.32, n=4):
    d = int(delay * R); y = np.concatenate([x, np.zeros(d * n)])
    for i in range(1, n + 1):
        y[i * d:i * d + len(x)] += lp(x, 2600 / i, 1) * g ** i
    return y


def boom(f=52, sec=1.1, decay=4.5):
    return mix((0, 1, sweep(f * 3.2, f * .8, sec, decay, .32, .4)), (0, .5, noise(.4, 60, 1300, 9)), (0, .4, noise(.05, 900, 5200, 70)))


SOUNDS = {
    # the energy gathers in a rising spiral, a beat of silence, then the gate opens with a chord
    'raid_awaken': (lambda: hall(mix(
        (0, .7, grow(sweep(70, 560, 1.15, 0, 1.7, .5))), (0, .6, grow(air(1.15, 300, 2700, .4, .97))),
        *[(1.05 * (i / 14) ** .7, .12 + .02 * i, glass(n, .22, 14, .3)) for i, n in enumerate(('D5', 'F5', 'A5', 'D6') * 3 + ('F6', 'A6'))],
        (1.24, 1.5, boom(46, 1.3, 3.6)), (1.24, .9, pad(('D3', 'A3', 'D4', 'F4', 'A4'), 1.3, .03, 2.2)), (1.26, .5, glass('D6', .9, 5, .4)))), 112),
    # four plates lock into place, each higher, then they ring together
    'raid_shield': (lambda: hall(mix(
        *[(i * .11, .9, mix((0, 1, glass(n, .4, 10, .5)), (0, .7, thump(230 + 40 * i, .1, 30)), (0, .4, noise(.04, 1800, 6000, 80)))) for i, n in enumerate(('A4', 'D5', 'A5', 'D6'))],
        (.46, .8, pad(('D4', 'A4', 'D5', 'E5'), .8, .02, 3.2)), (.46, .5, sweep(300, 1400, .3, 7)))), 92),
    # one crystal of the barrier breaks: short and bright
    'raid_crystal': (lambda: mix((0, .8, glass('B6', .3, 13, .6)), (0, .8, shatter(.3, 14)), (0, .6, noise(.05, 1800, 6200, 70)), (0, .5, thump(240, .1, 30))), 84),
    # cracks run through it, it holds its breath, it bursts and the splinters fall
    'raid_break': (lambda: hall(mix(
        *[(x, v, mix((0, 1, noise(.05, 1200, 6000, 70)), (0, .6, thump(320, .07, 40)))) for x, v in ((0, .5), (.07, .6), (.12, .8))],
        (.24, 1.3, boom(60, .8, 6)), (.24, 1., shatter(1., 54, 1400, 6000)), (.24, .8, noise(.5, 1200, 6200, 8)), (.25, .5, glass('E6', .7, 6, .5))), .07), 108),
    # a pulse that gets faster over a growing hum
    'raid_charge': (lambda: mix(
        (0, .9, grow(buzz(62, 1.9, 0, .5), 1.2, .15)), (0, .8, grow(sweep(110, 1150, 1.9, 0, 1.9, .5), 1.6)), (.3, .5, grow(air(1.6, 300, 2800, .35, .98))),
        *[(x, .4 + .3 * x, mix((0, 1, thump(95 + 35 * x, .14, 22)), (0, .5, glass('A5' if i & 1 else 'E5', .1, 26, .3)))) for i, x in enumerate((0, .36, .66, .91, 1.12, 1.29, 1.43, 1.55, 1.65, 1.74, 1.81))]), 98),
    # it draws in, a flash, and three waves roll over the field
    'raid_blast': (lambda: hall(mix(
        (0, .7, grow(air(.34, 400, 2800, .35, .97))), (.3, .8, sweep(2600, 90, .3, 5, .5, .8)), (.4, 1.6, boom(40, 1.5, 3)), (.56, .9, boom(54, .9, 5)), (.74, .7, boom(36, 1., 4)),
        (.4, .7, noise(1.3, 120, 3600, 3.)), (.45, .5, crackle(1.1, 240, 600, 3.))), .11), 118),
    # the boss staggers: birds circle
    'raid_stun': (lambda: mix(*[(i * .085, .8 - .04 * i, mix((0, 1, sweep(f, f * 1.35, .09, 14)), (0, .4, glass(n, .12, 18)))) for i, (f, n) in enumerate(((1250, 'E6'), (1560, 'G6'), (1250, 'E6'), (1560, 'G6'), (1180, 'D6'), (1480, 'Gb6'), (1100, 'Db6')))],
        (0, .7, thump(120, .25, 13))), 80),
    # the friends cheer: a quick rise and clapping hands
    'raid_cheer': (lambda: hall(mix(
        *[(i * .075, .75, mix((0, 1, soft(n, .4, 7)), (0, .5, glass(n, .3, 12)))) for i, n in enumerate(('D5', 'Gb5', 'A5', 'D6'))], (.3, .7, pad(('D4', 'Gb4', 'A4', 'D5'), .8, .03, 3)),
        *[(.1 + i * .05 + rnd.random() * .03, .25 + .15 * rnd.random(), noise(.05, 1100, 4600, 60)) for i in range(18)])), 92),
    # lobby: the cursor moves, something is set, the gate closes again
    'raid_move': (lambda: mix((0, 1, glass('A6', .09, 40, .2)), (0, .5, thump(420, .05, 55))), 62),
    'raid_set': (lambda: mix((0, .8, glass('D6', .18, 18, .4)), (.05, 1, glass('A6', .3, 12, .4)), (0, .6, thump(200, .1, 28))), 74),
    'raid_leave': (lambda: mix((0, .8, glass('A5', .2, 15, .3)), (.06, .8, glass('D5', .3, 11, .3)), (0, .6, air(.34, 2400, 500, .4, .2))), 72),
    # rewards: a card turns, a rare one, the rank is stamped
    'raid_card': (lambda: mix((0, .8, air(.1, 1500, 2800, .35, .6)), (.05, .9, glass('D6', .2, 15, .3)), (.05, .5, thump(300, .07, 40))), 72),
    'raid_rare': (lambda: hall(mix((0, .8, air(.16, 900, 2800, .35, .8)), *[(.1 + i * .055, .8, glass(n, .45, 8, .35)) for i, n in enumerate(('D6', 'Gb6', 'A6', 'D7', 'Gb7'))], (.12, .6, pad(('D4', 'A4', 'D5', 'Gb5'), .7, .02, 3.5)))), 82),
    'raid_rank': (lambda: hall(mix((0, .7, grow(air(.16, 500, 2600, .4, .95))), (.15, 1.3, boom(70, .5, 9)), (.15, .8, glass('A5', .6, 7, .6)), (.15, .6, glass('D6', .6, 7, .5)))), 92),
}


def main():
    lines, cfg = [], open('sound/songs/midi/midi.cfg').read()
    for i, (n, (make, vol)) in enumerate(SOUNDS.items()):
        x = make(); x = np.tanh(x / abs(x).max() * 1.7)
        k = int(.03 * R); x[-k:] *= np.linspace(1, 0, k)
        samples.save(n, x)
        lines.append('\tvoice_directsound_no_resample 60, 0, DirectSoundWaveData_tm_i_%s, 255, 0, 255, 200 @ %d\n' % (n, i))
        name = 'se_tm_' + n
        tr = Track(0, i, 127, 64, name)
        tr.note(0, 60, max(1, int(np.ceil(len(x) / R / .5 * TPQ))), 127)
        write_midi('sound/songs/midi/%s.mid' % name, [tr], [tempo_ev(0, 120), timesig_ev(0, 4, 2)])
        new = '%-30s -E -G_tourmaline_raid -V%03d -P5' % (name + '.mid:', vol)
        cfg = re.sub(r'(?m)^%s\.mid:.*$' % name, new, cfg) if re.search(r'(?m)^%s\.mid:' % name, cfg) else cfg.rstrip('\n') + '\n' + new + '\n'
        print('%-12s %.2f s' % (n, len(x) / R))
    open('sound/songs/midi/midi.cfg', 'w').write(cfg)
    open('sound/voicegroups/tourmaline_raid.inc', 'w').write('voice_group tourmaline_raid\n' + ''.join(lines))
    p = 'sound/voice_groups.inc'; s = open(p).read()
    if 'tourmaline_raid.inc' not in s:
        open(p, 'w').write(s.rstrip('\n') + '\n.include "sound/voicegroups/tourmaline_raid.inc"\n')
    samples.enter()
    register([('se_tm_' + n, 'SE1') for n in SOUNDS])


if __name__ == '__main__':
    main()
