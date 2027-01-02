#!/usr/bin/env python3
"""Tourmaline: the sounds of text, menus and devices, all computed here: one sample per sound (sound/direct_sound_samples/tm_u_*.wav),
   the voice group tourmaline_ui, the songs and their lines in midi.cfg.   python3 dev_scripts/tourmaline/music/ui_sounds.py
   They use the sampled voices only, so a click no longer takes a square channel away from the music."""
import os
import re
import sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import samples
from samples import R, hp, lp, rnd, t
from arranger import Track, write_midi, tempo_ev, timesig_ev, TPQ

NOTE = {n: i for i, n in enumerate('C Db D Eb E F Gb G Ab A Bb B'.split())}


def hz(n):
    return 440 * 2 ** ((NOTE[n[:-1]] + 12 * int(n[-1]) + 12 - 69) / 12)


def glass(n, sec, decay=22, bright=.35):
    """a small struck piece of glass: the voice of the TOURMALINE"""
    x, f = t(sec), hz(n)
    y = np.sin(2 * np.pi * f * x) + bright * np.sin(2 * np.pi * 2.76 * f * x) * np.exp(-x * decay) * (2.76 * f < 6000) + .3 * np.sin(4 * np.pi * f * x) * np.exp(-x * decay * .6) * (2 * f < 6000)
    return y * np.exp(-x * decay) * (1 - np.exp(-x * 1800))


def wood(f, sec, decay=60):
    x = t(sec)
    return np.sin(2 * np.pi * (f * x + 3 * (1 - np.exp(-x * 160)))) * np.exp(-x * decay) + .25 * rnd.normal(size=len(x)) * np.exp(-x * 500)


def soft(n, sec, decay=9, bend=0.):
    """a round synthesiser tone"""
    x = t(sec)
    p = 2 * np.pi * np.cumsum(hz(n) * 2 ** (bend * x / sec / 12)) / R
    return (np.sin(p) + .33 * np.sin(2 * p) + .16 * np.sin(3 * p)) * np.exp(-x * decay) * (1 - np.exp(-x * 500))


def paper(sec, lo, hi, up=1.):
    x = t(sec)
    n = lp(hp(rnd.normal(size=len(x)), lo), hi)
    return n * np.sin(np.pi * np.clip(x / sec, 0, 1) ** up) ** 1.5 * 2.2


def mix(*parts):
    """(start in seconds, loudness, wave) ..."""
    n = max(int(a * R) + len(w) for a, _, w in parts)
    out = np.zeros(n)
    for a, g, w in parts:
        i = int(a * R)
        out[i:i + len(w)] += g * w
    e = min(n, 90)                                 # no click at the end
    out[-e:] *= np.linspace(1, 0, e)
    return out


def run(notes, step, sec=.22, decay=16, make=glass, last=None):
    return mix(*[(i * step, 1 if i else .8, make(n, last if last and i == len(notes) - 1 else sec, decay if not (last and i == len(notes) - 1) else decay * .5)) for i, n in enumerate(notes)])


# name: (sample, volume of the song, player)
SOUNDS = {
    'se_tm_text': (lambda: mix((0, 1, glass('E6', .07, 55, .2)), (.022, .8, glass('B6', .08, 48, .1))), 58),
    'se_tm_cursor': (lambda: mix((0, 1, wood(980, .04, 95)), (0, .5, glass('A5', .045, 80))), 62),
    'se_select': (lambda: mix((0, 1, glass('A5', .09, 45)), (.035, 1, glass('E6', .13, 30))), 70),
    'se_win_open': (lambda: mix((0, .5, paper(.09, 900, 4200)), (0, .8, glass('A5', .1, 30)), (.035, .8, glass('Db6', .1, 28)), (.07, 1, glass('E6', .18, 20))), 74),
    'se_failure': (lambda: mix((0, 1, soft('Eb4', .11, 14)), (.1, 1, soft('B3', .2, 11))), 66),
    'se_boo': (lambda: mix((0, 1, soft('E4', .09, 12)), (.09, 1, soft('Eb4', .22, 11, -1.5))), 64),
    'se_success': (lambda: run(['A5', 'Db6', 'E6', 'A6'], .06, .2, 16, last=.45), 66),
    'se_pin': (lambda: mix((0, .9, glass('B5', .07, 30, .5)), (.055, 1, glass('Gb6', .3, 13, .4)), (0, .3, wood(1500, .03, 120))), 66),
    'se_exit': (lambda: mix((0, .9, wood(150, .12, 34)), (.03, .8, paper(.2, 300, 1800, .6)), (.17, .5, wood(110, .1, 40))), 72),
    'se_use_item': (lambda: mix((0, .6, paper(.06, 1500, 5000)), (.03, .8, glass('D6', .12, 24)), (.09, .8, glass('A6', .14, 20)), (.15, 1, glass('Gb6', .3, 13))), 78),
    'se_dex_page': (lambda: mix((0, 1, paper(.12, 1400, 5000, .7)), (.075, .35, wood(420, .04, 90))), 54),
    'se_dex_scroll': (lambda: mix((0, 1, glass('E6', .05, 70, .15)), (0, .35, paper(.04, 2000, 5000))), 56),
    'se_dex_search': (lambda: run(['E5', 'B5', 'E6', 'B5', 'E6', 'B6'], .055, .11, 26, last=.3), 70),
    'se_pc_on': (lambda: mix((0, .5, soft('A3', .3, 7, 12)), (.12, .8, glass('A5', .14, 20)), (.2, 1, glass('E6', .3, 13))), 82),
    'se_pc_off': (lambda: mix((0, .9, glass('E6', .12, 22)), (.07, .9, glass('A5', .16, 18)), (.1, .5, soft('A4', .24, 9, -12))), 80),
    'se_pc_login': (lambda: run(['A5', 'E6', 'Db6', 'A6'], .075, .16, 18, last=.36), 76),
    'se_save': (lambda: mix((0, .7, glass('A5', .5, 8)), (.09, .8, glass('Db6', .5, 8)), (.18, .9, glass('E6', .5, 7)), (.27, 1, glass('B6', .75, 5.5)), (.27, .5, soft('A4', .7, 5))), 84),
    'se_shop': (lambda: mix((0, .5, wood(700, .04, 90)), (.03, .8, glass('B6', .07, 40, .6)), (.09, 1, glass('E7', .4, 11, .3)), (.09, .4, glass('B6', .3, 14))), 80),
    'se_rg_bag_cursor': (lambda: mix((0, 1, wood(880, .04, 95)), (0, .5, glass('B5', .045, 75))), 64),
    'se_rg_bag_pocket': (lambda: mix((0, .9, paper(.1, 700, 3600)), (.05, .8, wood(520, .06, 70)), (.06, .4, glass('A5', .07, 40))), 66),
    'se_rg_card_open': (lambda: mix((0, .9, paper(.14, 800, 4600)), (.08, .8, glass('A5', .1, 25)), (.14, 1, glass('E6', .22, 16))), 66),
    'se_rg_card_flip': (lambda: mix((0, 1, paper(.09, 1200, 5000)), (.06, .5, wood(640, .05, 80))), 56),
    'se_rg_card_flipping': (lambda: mix((0, 1, paper(.06, 1200, 5000)), (.05, .9, paper(.06, 1500, 5000))), 46),
    'se_pokenav_on': (lambda: mix((0, .4, paper(.08, 900, 4000)), (.02, .8, glass('E5', .1, 24)), (.08, .8, glass('A5', .1, 24)), (.14, 1, glass('E6', .26, 14))), 80),
    'se_pokenav_off': (lambda: mix((0, .9, glass('E6', .1, 24)), (.06, .9, glass('A5', .1, 24)), (.12, 1, glass('E5', .2, 17))), 78),
    'se_click': (lambda: mix((0, 1, wood(1250, .035, 110)), (.03, .5, wood(900, .03, 120))), 84),
    'se_card': (lambda: mix((0, 1, paper(.08, 1300, 5000)), (.05, .6, wood(700, .05, 80))), 82),
    'se_switch': (lambda: mix((0, 1, wood(420, .07, 60)), (.05, .9, wood(760, .06, 70)), (.06, .5, glass('E6', .16, 24))), 88),
    'se_ding_dong': (lambda: mix((0, 1, glass('E6', .7, 6)), (.32, 1, glass('C6', 1., 4.5))), 82),
    'se_tm_tab': (lambda: mix((0, .8, paper(.08, 1100, 4600)), (.02, .7, glass('E5', .08, 34)), (.05, .9, glass('B5', .14, 24))), 62),
    'se_tm_open': (lambda: mix((0, .5, paper(.16, 500, 3600, 1.6)), (.02, .6, glass('D5', .12, 20)), (.07, .8, glass('A5', .14, 18)), (.12, 1, glass('E6', .3, 12))), 72),
    'se_tm_back': (lambda: mix((0, .8, glass('B5', .08, 34)), (.045, .9, glass('E5', .14, 24)), (.02, .35, paper(.1, 500, 2600, .6))), 66),
    'se_tm_plus': (lambda: mix((0, .5, wood(1400, .025, 130)), (.005, 1, glass('B5', .06, 55, .25))), 58),
    'se_tm_minus': (lambda: mix((0, .5, wood(800, .03, 120)), (.005, 1, glass('E5', .06, 55, .25))), 60),
    'se_tm_accept': (lambda: mix((0, .8, glass('A5', .16, 18)), (.06, .9, glass('E6', .18, 16)), (.12, 1, glass('Db7', .4, 10, .2)), (.12, .35, soft('A4', .3, 9))), 74),
}
NEW = ('se_tm_text', 'se_tm_cursor', 'se_tm_tab', 'se_tm_open', 'se_tm_back', 'se_tm_plus', 'se_tm_minus', 'se_tm_accept')      # songs that EMERALD does not have


def main():
    lines, cfg = [], open('sound/songs/midi/midi.cfg').read()
    for i, (name, (make, vol)) in enumerate(SOUNDS.items()):
        x = np.tanh(make() * .9)
        samples.save('u_' + name[3:], x)
        lines.append('\tvoice_directsound_no_resample 60, 0, DirectSoundWaveData_tm_i_u_%s, 255, 0, 255, 200 @ %d\n' % (name[3:], i))
        tr = Track(0, i, 127, 64, name)
        beats = max(1, int(np.ceil(len(x) / R / .5 * TPQ)))
        tr.note(0, 60, beats, 127)
        write_midi('sound/songs/midi/%s.mid' % name, [tr], [tempo_ev(0, 120), timesig_ev(0, 4, 2)])
        new = '%-30s -E -G_tourmaline_ui -V%03d -P5' % (name + '.mid:', vol)
        cfg = re.sub(r'(?m)^%s\.mid:.*$' % name, new, cfg) if re.search(r'(?m)^%s\.mid:' % name, cfg) else cfg.rstrip('\n') + '\n' + new + '\n'
    open('sound/songs/midi/midi.cfg', 'w').write(cfg)
    open('sound/voicegroups/tourmaline_ui.inc', 'w').write('voice_group tourmaline_ui\n' + ''.join(lines))
    p = 'sound/voice_groups.inc'
    s = open(p).read()
    if 'tourmaline_ui.inc' not in s:
        open(p, 'w').write(s.rstrip('\n') + '\n.include "sound/voicegroups/tourmaline_ui.inc"\n')
    samples.enter()
    print(len(SOUNDS), 'sounds')


if __name__ == '__main__':
    main()
