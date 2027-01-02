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


def pop(n, sec, decay=30, snap=7.):
    """a round, short mallet: starts a little too high and snaps to its tone"""
    x, f = t(sec), hz(n)
    p = 2 * np.pi * np.cumsum(f * 2 ** (snap * np.exp(-x * 220) / 12)) / R
    return (np.sin(p) + .22 * np.sin(3.93 * p) * np.exp(-x * 90) * (3.93 * f < 6000) + .12 * np.sin(2 * p)) * np.exp(-x * decay) * (1 - np.exp(-x * 2600))


def bell(n, sec, decay=7):
    """a soft electric piano: two tones, one bends the other"""
    x, f = t(sec), hz(n)
    m = 1.5 * np.exp(-x * 14) * np.sin(2 * np.pi * 2 * f * x)
    return (np.sin(2 * np.pi * f * x + m) + .25 * np.sin(2 * np.pi * f * 1.003 * x)) * np.exp(-x * decay) * (1 - np.exp(-x * 1200))


def chord(notes, step, sec, decay=7, make=bell):
    return mix(*[(i * step, .8 + .05 * i, make(n, sec, decay)) for i, n in enumerate(notes)])


# name: (sample, volume of the song)
SOUNDS = {
    'se_tm_text': (lambda: mix((0, 1, pop('G5', .05, 62)), (.028, .8, pop('D6', .07, 48))), 56),
    'se_tm_cursor': (lambda: mix((0, 1, pop('D5', .05, 70, 4)), (0, .2, wood(1700, .02, 190))), 60),
    'se_select': (lambda: mix((0, .9, pop('G5', .07, 46)), (.03, 1, pop('D6', .15, 26)), (.03, .25, bell('G6', .16, 20))), 70),
    'se_win_open': (lambda: mix((0, .4, paper(.11, 700, 3200)), (0, .8, pop('D5', .09, 34)), (.032, .9, pop('G5', .1, 30)), (.064, 1, pop('B5', .18, 20))), 74),
    'se_failure': (lambda: mix((0, 1, pop('D4', .1, 20, -3)), (.09, 1, pop('Ab3', .2, 14, -3)), (0, .25, wood(240, .05, 70))), 72),
    'se_boo': (lambda: mix((0, 1, pop('Eb4', .09, 20, -3)), (.085, 1, pop('A3', .22, 12, -4))), 70),
    'se_success': (lambda: mix((0, .9, run(['G5', 'B5', 'D6'], .055, .16, 20, pop)), (.165, 1, chord(('G5', 'D6', 'G6'), .0, .5, 7))), 66),
    'se_pin': (lambda: mix((0, .9, pop('D6', .07, 34)), (.05, 1, pop('A6', .1, 26)), (.05, .6, bell('A5', .32, 10))), 66),
    'se_exit': (lambda: mix((0, .9, wood(130, .12, 30)), (.02, .9, paper(.24, 260, 1500, .6)), (.17, .6, wood(96, .12, 34))), 72),
    'se_use_item': (lambda: mix((0, .4, paper(.07, 1200, 4200)), (.02, .8, run(['G5', 'D6', 'B6'], .05, .12, 26, pop)), (.15, 1, chord(('D6', 'G6'), .0, .4, 9))), 78),
    'se_dex_page': (lambda: mix((0, 1, paper(.13, 1000, 4200, .7)), (.08, .5, wood(330, .05, 80))), 54),
    'se_dex_scroll': (lambda: mix((0, 1, pop('A5', .045, 75, 3)), (0, .25, paper(.03, 2000, 5000))), 56),
    'se_dex_search': (lambda: mix((0, .8, run(['D5', 'A5', 'D6', 'A5', 'D6', 'A6'], .055, .1, 32, pop)), (.3, 1, bell('A6', .3, 10))), 70),
    'se_pc_on': (lambda: mix((0, .5, soft('D3', .32, 6, 12)), (.1, .9, pop('D5', .12, 24)), (.18, 1, chord(('A5', 'D6'), .0, .34, 9))), 82),
    'se_pc_off': (lambda: mix((0, .9, pop('D6', .1, 26)), (.06, .9, pop('A5', .12, 22)), (.08, .6, soft('D4', .26, 8, -12))), 80),
    'se_pc_login': (lambda: mix((0, .8, run(['D5', 'A5', 'Gb5'], .07, .12, 24, pop)), (.21, 1, chord(('D6', 'A6'), .0, .4, 9))), 76),
    'se_save': (lambda: mix((0, .8, chord(('G4', 'D5', 'G5', 'B5', 'D6'), .075, .8, 5)), (.38, 1, chord(('G5', 'B5', 'G6'), .0, .9, 4))), 84),
    'se_shop': (lambda: mix((0, .5, wood(620, .04, 90)), (.03, .8, pop('B6', .06, 40)), (.085, 1, bell('E7', .42, 9)), (.085, .4, glass('B6', .3, 14))), 80),
    'se_rg_bag_cursor': (lambda: mix((0, 1, pop('E5', .05, 68, 4)), (0, .2, wood(1500, .02, 190))), 62),
    'se_rg_bag_pocket': (lambda: mix((0, .8, paper(.11, 600, 3000)), (.045, .9, wood(430, .07, 62)), (.06, .5, pop('G5', .08, 38))), 68),
    'se_rg_card_open': (lambda: mix((0, .8, paper(.15, 700, 3800)), (.07, .9, pop('G5', .1, 28)), (.12, 1, bell('D6', .28, 12))), 66),
    'se_rg_card_flip': (lambda: mix((0, 1, paper(.1, 900, 4200)), (.06, .7, wood(520, .06, 74))), 56),
    'se_rg_card_flipping': (lambda: mix((0, 1, paper(.06, 900, 4200)), (.05, .9, paper(.06, 1200, 4600))), 46),
    'se_pokenav_on': (lambda: mix((0, .8, run(['D5', 'G5', 'A5'], .05, .1, 28, pop)), (.15, 1, bell('D6', .34, 10))), 80),
    'se_pokenav_off': (lambda: mix((0, .8, run(['D6', 'A5', 'G5'], .05, .1, 28, pop)), (.15, 1, bell('D5', .28, 12))), 78),
    'se_click': (lambda: mix((0, 1, wood(1050, .035, 110)), (.028, .7, wood(700, .035, 110))), 84),
    'se_card': (lambda: mix((0, 1, paper(.09, 1000, 4200)), (.05, .7, wood(560, .06, 74))), 82),
    'se_switch': (lambda: mix((0, 1, wood(340, .07, 56)), (.05, 1, wood(620, .06, 66)), (.06, .5, pop('D6', .14, 24))), 88),
    'se_ding_dong': (lambda: mix((0, 1, bell('E6', .7, 5)), (.32, 1, bell('C6', 1., 4))), 82),
    'se_tm_tab': (lambda: mix((0, .6, paper(.09, 900, 3600)), (.015, .8, pop('D5', .07, 40)), (.045, 1, pop('A5', .13, 26))), 62),
    'se_tm_open': (lambda: mix((0, .4, paper(.17, 400, 2800, 1.6)), (.02, .7, pop('G4', .12, 24)), (.06, .9, pop('D5', .13, 22)), (.1, 1, chord(('G5', 'D6'), .0, .32, 10))), 72),
    'se_tm_back': (lambda: mix((0, .8, pop('D6', .06, 44)), (.035, 1, pop('G5', .14, 26, -2)), (.02, .25, paper(.1, 400, 2000, .6))), 66),
    'se_tm_plus': (lambda: mix((0, .3, wood(1400, .02, 150)), (.0, 1, pop('B5', .07, 50))), 58),
    'se_tm_minus': (lambda: mix((0, .3, wood(700, .03, 130)), (.0, 1, pop('E5', .07, 50, -3))), 62),
    'se_tm_accept': (lambda: mix((0, .8, pop('G5', .1, 26)), (.05, .9, pop('D6', .12, 22)), (.1, 1, chord(('G5', 'B5', 'G6'), .0, .45, 8))), 74),
}
DRY = ('se_tm_text', 'se_tm_cursor', 'se_rg_bag_cursor', 'se_dex_scroll', 'se_tm_plus', 'se_tm_minus')     # they come many times a second: no room
NEW = ('se_tm_text', 'se_tm_cursor', 'se_tm_tab', 'se_tm_open', 'se_tm_back', 'se_tm_plus', 'se_tm_minus', 'se_tm_accept')      # songs that EMERALD does not have


def main():
    lines, cfg = [], open('sound/songs/midi/midi.cfg').read()
    for i, (name, (make, vol)) in enumerate(SOUNDS.items()):
        x = samples.polish(make(), .0 if name in DRY else .07, .3, .25, 1.15)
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
