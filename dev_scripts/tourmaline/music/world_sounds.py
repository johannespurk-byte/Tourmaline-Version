#!/usr/bin/env python3
"""Tourmaline: the sounds of the world and of the start of a battle, all computed here: doors, stairs, warps, walls, Poké Balls, the bar with
   the balls of a trainer, EXP ...   python3 dev_scripts/tourmaline/music/world_sounds.py
   One line of SOUNDS per sound: what it is made of and how loud the song is. It replaces the song of the same name."""
import os
import re
import sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import samples
from samples import R, t
from arranger import Track, write_midi, tempo_ev, timesig_ev, TPQ
from battle_sounds import TAU, air, buzz, crackle, noise, ringmod, sweep, thump
from ui_sounds import bell, chord, glass, mix, paper, pop, run, soft, wood


def tink(f, sec=.12, decay=34):
    """a small piece of metal"""
    x = t(sec)
    return sum(g * np.sin(TAU * f * k * x) * np.exp(-x * decay * d) for k, g, d in ((1, 1, 1), (1.51, .6, 1.3), (2.32, .4, 1.8)) if f * k < 6200)


def ball_tap(f, loud=1.):
    """a Poké Ball touches the ground"""
    return mix((0, loud, wood(f, .1, 44)), (0, .5 * loud, tink(f * 5.1, .07, 60)))


SOUNDS = {
    # doors, stairs, places
    'se_door': (lambda: mix((0, .6, tink(1900, .05, 90)), (.02, 1, wood(210, .09, 40)), (.05, .7, paper(.2, 180, 1300, .6)), (.2, .5, wood(150, .08, 50))), 84),
    'se_sliding_door': (lambda: mix((0, .5, pop('D6', .1, 24)), (.05, .5, pop('G6', .12, 22)), (.02, 1, air(.34, 500, 1700, .5, .35)), (.3, .5, thump(120, .1, 36))), 88),
    'se_rg_door': (lambda: mix((0, .5, tink(1700, .05, 90)), (.02, 1, wood(190, .1, 38)), (.05, .6, paper(.2, 180, 1100, .6))), 84),
    'se_breakable_door': (lambda: mix((0, 1, thump(130, .2, 18)), (0, .8, noise(.16, 300, 2600, 22)), (.07, .6, crackle(.24, 260, 600, 10))), 92),
    'se_unlock': (lambda: mix((0, .8, tink(1500, .06, 70)), (.07, 1, wood(480, .06, 60)), (.09, .8, tink(2100, .16, 26))), 84),
    'se_wall_hit': (lambda: mix((0, 1, thump(105, .11, 34)), (0, .35, noise(.05, 300, 1600, 70))), 70),
    'se_ledge': (lambda: mix((0, .7, air(.16, 700, 1900, .5, .5)), (0, .6, sweep(300, 620, .14, 12))), 72),
    'se_warp_in': (lambda: mix((0, .8, sweep(1300, 260, .4, 5, .8)), (0, .6, ringmod(880, 11, .4, 5)), (.1, .6, air(.34, 2400, 600, .4, .4))), 78),
    'se_warp_out': (lambda: mix((0, .8, sweep(260, 1400, .4, 4, 1.3)), (0, .6, ringmod(660, 13, .4, 5)), (.02, .6, air(.36, 600, 2500, .4, .6))), 78),
    'se_fall': (lambda: mix((0, 1, sweep(1100, 130, .55, 2.5, 1.1)), (0, .4, air(.55, 1800, 500))), 80),
    'se_flee': (lambda: mix(*[(i * .055, .9 - .12 * i, mix((0, 1, air(.09, 900 + 200 * i, 2400, .4, .4)), (0, .5, wood(260, .05, 70)))) for i in range(5)]), 82),
    'se_repel': (lambda: mix((0, 1, noise(.3, 1800, 6000, 9, .02)), (.26, .8, noise(.3, 1800, 6000, 9, .02))), 74),
    'se_puddle': (lambda: mix((0, .8, noise(.14, 500, 3600, 22, .004)), (.02, .6, sweep(480, 900, .07, 24))), 64),
    'se_bike_hop': (lambda: mix((0, 1, sweep(260, 540, .09, 18)), (.02, .3, tink(1800, .06, 60))), 74),
    'se_bike_bell': (lambda: mix((0, 1, tink(2250, .3, 11)), (.11, 1, tink(2250, .45, 8))), 76),
    # the start of a battle and the Poké Balls
    'se_ball_tray_enter': (lambda: mix((0, 1, air(.26, 500, 2600, .4, .7)), (.22, .8, tink(1250, .18, 22)), (.22, .6, thump(150, .1, 36))), 84),
    'se_ball_tray_ball': (lambda: mix((0, 1, wood(520, .06, 62)), (0, .7, pop('D6', .11, 32)), (0, .35, tink(2600, .07, 50))), 80),
    'se_ball_tray_exit': (lambda: mix((0, 1, wood(250, .06, 60)), (0, .4, pop('G4', .07, 46, -2))), 72),
    'se_ball_throw': (lambda: mix((0, 1, air(.3, 700, 2800, .3, .42)), (0, .45, sweep(420, 1150, .26, 7, .8)), (.0, .5, wood(330, .05, 70)), *[(.07 + i * .05, .3, air(.05, 1900, 2700, .3)) for i in range(4)]), 96),
    'se_ball_open': (lambda: mix((0, .9, tink(1400, .05, 80)), (.01, 1, noise(.1, 800, 5200, 36)), (.02, .9, sweep(420, 2400, .2, 9, .7)), (.05, .6, run(['D6', 'A6', 'D7'], .035, .2, 18))), 88),
    'se_ball_trade': (lambda: mix((0, .9, tink(1400, .05, 80)), (.01, .8, noise(.09, 800, 5200, 38)), (.02, 1, sweep(380, 2000, .18, 10, .7)), (.05, .5, glass('D7', .24, 14))), 86),
    'se_ball': (lambda: mix((0, 1, wood(360, .08, 50)), (.05, .8, wood(300, .08, 50)), (0, .4, tink(1900, .08, 44))), 84),
    'se_ball_bounce_1': (lambda: ball_tap(330), 96),
    'se_ball_bounce_2': (lambda: ball_tap(370, .9), 84),
    'se_ball_bounce_3': (lambda: ball_tap(410, .8), 72),
    'se_ball_bounce_4': (lambda: ball_tap(450, .7), 62),
    'se_rg_ball_click': (lambda: mix((0, 1, wood(900, .04, 90)), (.01, .9, tink(1750, .3, 12)), (.05, .8, chord(('D6', 'A6'), .03, .4, 9))), 86),
    'se_shiny': (lambda: mix(*[(i * .05, .6 + .06 * i, glass(n, .3, 11, .25)) for i, n in enumerate(('A6', 'E7', 'Db7', 'A7', 'E7', 'A7'))]), 72),
    'se_exp': (lambda: mix((0, .8, sweep(330, 1320, 1.5, .15, 1., .1)), (0, .5, sweep(495, 1980, 1.5, .15)), *[(i * .0625, .35, pop(n, .06, 50)) for i, n in enumerate(('D5 E5 G5 A5 B5 D6 E6 G6 A6 B6 D7 E7 ' * 2).split())]), 54),
    'se_exp_max': (lambda: mix((0, .9, run(['D5', 'G5', 'B5', 'D6'], .05, .14, 22, pop)), (.2, 1, chord(('G5', 'B5', 'D6', 'G6'), .0, .6, 6))), 74),
    'se_faint': (lambda: mix((0, 1, sweep(620, 70, .5, 4, .8, .3)), (0, .5, air(.4, 1800, 400)), (.34, .9, thump(80, .26, 14))), 92),
    'se_not_effective': (lambda: mix((0, 1, wood(190, .1, 36)), (0, .5, noise(.06, 300, 1500, 60))), 88),
    'se_effective': (lambda: mix((0, 1, thump(150, .2, 18)), (0, .8, noise(.12, 500, 4000, 34))), 98),
    'se_super_effective': (lambda: mix((0, 1, thump(105, .34, 10)), (0, 1, noise(.2, 400, 5200, 20)), (.03, .6, crackle(.3, 500, 1200, 9)), (0, .5, buzz(90, .2, 14, .3))), 108),
    'se_mugshot': (lambda: mix((0, 1, air(.3, 400, 2800, .3, .8)), (.27, 1, thump(90, .4, 9)), (.27, .8, noise(.2, 500, 5000, 18)), (.27, .6, chord(('D4', 'A4', 'D5'), .0, .5, 6))), 92),
    'se_intro_blast': (lambda: mix((0, 1, thump(80, .5, 7)), (0, .9, noise(.5, 200, 3600, 8)), (0, .5, air(.5, 2700, 500, .4, .15))), 92),
}


def main():
    lines, cfg, names = [], open('sound/songs/midi/midi.cfg').read(), []
    for i, (name, (make, vol)) in enumerate(SOUNDS.items()):
        x = make()
        x = np.tanh(x / abs(x).max() * 1.5)
        samples.save('w_' + name[3:], x)
        lines.append('\tvoice_directsound_no_resample 60, 0, DirectSoundWaveData_tm_i_w_%s, 255, 0, 255, 200 @ %d\n' % (name[3:], i))
        tr = Track(0, i, 127, 64, name)
        beats = max(1, int(np.ceil(len(x) / R / .5 * TPQ)))
        tr.note(0, 60, beats, 127)
        write_midi('sound/songs/midi/%s.mid' % name, [tr], [tempo_ev(0, 120), timesig_ev(0, 4, 2)])
        new = '%-30s -E -G_tourmaline_world -V%03d -P5' % (name + '.mid:', vol)
        assert re.search(r'(?m)^%s\.mid:' % name, cfg), name
        cfg = re.sub(r'(?m)^%s\.mid:.*$' % name, new, cfg)
    assert len(lines) <= 128
    open('sound/songs/midi/midi.cfg', 'w').write(cfg)
    open('sound/voicegroups/tourmaline_world.inc', 'w').write('voice_group tourmaline_world\n' + ''.join(lines))
    p = 'sound/voice_groups.inc'; s = open(p).read()
    if 'tourmaline_world.inc' not in s:
        open(p, 'w').write(s.rstrip('\n') + '\n.include "sound/voicegroups/tourmaline_world.inc"\n')
    samples.enter()
    print(len(SOUNDS), 'sounds,', sum(os.path.getsize('sound/direct_sound_samples/tm_i_w_%s.wav' % n[3:]) for n in SOUNDS) // 1024, 'KB')


if __name__ == '__main__':
    main()
