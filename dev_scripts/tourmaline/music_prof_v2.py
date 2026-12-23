#!/usr/bin/env python3
"""Tourmaline: new music for the professor scene (all melodies and harmonies are original).

  sound/songs/midi/mus_tourmaline_prof.mid  PROF. ZEDER's theme, 92 BPM in D major.
      bars 1-4   dusk: harp arpeggios, a string pad and the first notes of the theme on the flute
      bars 5-12  A: the warm main theme on the flute, pizzicato bass, a soft beat
      bars 13-20 B: the legend, in B minor: strings, horn, choir, timpani
      bars 21-28 A': the theme on the trumpet and the strings, glockenspiel; back to bar 5
  sound/songs/midi/mus_tm_builder.mid       the character builder, 116 BPM in F major:
      2 bars of intro, then a light 16-bar loop on xylophone, harp and square waves
Run from the repository root.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_music import (Track, CHORDS, TPQ, midi_note, tone, chord_tones, tempo_ev, timesig_ev, write_midi,
                        KICK, SNARE, HIHAT, CRASH, TOMS)

CHORDS.update({'Bm': ['B', 'D', 'F#'], 'Em': ['E', 'G', 'B'], 'G': ['G', 'B', 'D'], 'F#': ['F#', 'A#', 'C#'],
               'F#7': ['F#', 'A#', 'C#', 'E'], 'Gmaj7': ['G', 'B', 'D', 'F#'], 'Asus': ['A', 'D', 'E']})


def check(bars):
    for b in bars:
        if sum(float(t.split(':')[1]) for t in b.split()) != 8:
            raise SystemExit('bar "%s" is not 8 eighths long' % b)


def compose_prof():
    BAR, E, S = 96, 12, 6
    intro = ['D', 'Gmaj7', 'D', 'Asus']
    A = ['D', 'A', 'Bm', 'G', 'D', 'Em', 'G', 'A']
    B = ['Bm', 'G', 'D', 'A', 'Bm', 'Em', 'F#', 'F#7']
    A2 = ['D', 'A', 'Bm', 'G', 'D', 'Em', 'A', 'D']
    chords = intro + A + B + A2
    melA = ['F#5:3 E5:1 D5:2 A4:2', 'C#5:3 D5:1 E5:4', 'D5:2 F#5:2 B5:3 A5:1', 'G5:6 r:2',
            'F#5:3 G5:1 A5:2 D6:2', 'B5:3 A5:1 G5:2 E5:2', 'D5:2 E5:2 G5:2 B5:2', 'A5:6 r:2']
    melB = ['B4:4 D5:2 F#5:2', 'G5:3 F#5:1 E5:4', 'F#5:4 A5:2 F#5:2', 'E5:6 r:2',
            'D5:3 E5:1 F#5:2 B5:2', 'G5:3 F#5:1 E5:2 G5:2', 'A#5:4 C#6:2 A#5:2', 'F#5:6 r:2']
    melA2 = melA[:6] + ['E5:2 G5:2 B5:2 C#6:2', 'D6:6 r:2']
    introMel = ['r:8', 'r:8', 'F#5:3 E5:1 D5:4', 'C#5:2 D5:2 E5:4']
    check(melA + melB + melA2 + introMel)

    flu = Track(0, 'flute', 92, 56, 'flute')
    tpt = Track(1, 'trumpet', 86, 68, 'trumpet')
    stg = Track(2, 'strings', 70, 80, 'strings')
    hrp = Track(3, 'harp', 74, 40, 'harp')
    wav = Track(4, 'wave', 66, 64, 'bass')
    hrn = Track(5, 'horn', 66, 52, 'horn')
    drm = Track(6, 'drums', 64, 64, 'drums')
    tim = Track(7, 'timp', 84, 64, 'timpani')
    bel = Track(8, 'glock', 60, 84, 'glockenspiel')
    cho = Track(9, 'choir', 58, 64, 'choir')
    tracks = [flu, tpt, stg, hrp, wav, hrn, drm, tim, bel, cho]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    # melodies
    for i, m in enumerate(introMel):
        flu.line(bt(1 + i), m, E, 72, gate=0.95)
    for i, m in enumerate(melA):
        flu.line(bt(5 + i), m, E, 96, gate=0.92)
    for i, m in enumerate(melB):
        stg.line(bt(13 + i), m, E, 92, gate=0.98)        # the strings carry the legend
        if i >= 4:
            flu.line(bt(13 + i), m, E, 64, transpose=-12, gate=0.9)
    for i, m in enumerate(melA2):
        tpt.line(bt(21 + i), m, E, 100, gate=0.9)
        if i in (1, 3, 5, 7):  # the flute joins an octave up on every second bar
            flu.line(bt(21 + i), m, E, 70, transpose=12, gate=0.85)

    for b, c in enumerate(chords, start=1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('F#3'), 3)
        legend = 13 <= b <= 20
        # harp: rising eighth arpeggio (two octaves), lighter in the legend
        arp = [r + 12] + ct + [ct[0] + 12, ct[1] + 12, ct[2] + 12, ct[1] + 12]
        for k in range(8):
            if not legend or k % 2 == 0:
                hrp.note(t + k * E, arp[k] + 12, E * 2, 64 if k else 74)
        # string pad (two notes) except where the strings play the melody
        if not legend:
            for n in ct[:2]:
                stg.note(t, n + 12, BAR - 4, 56 if b <= 4 else 62)
        else:
            hrn.note(t, ct[0], BAR - 4, 70)
            cho.note(t, ct[1] + 12, BAR - 4, 66)
        if b > 20:
            hrn.note(t, ct[0], BAR // 2 - 4, 64)
            hrn.note(t + BAR // 2, ct[1], BAR // 2 - 4, 60)
        # bass: half notes in the intro, then a walking pizzicato feel on the wave channel
        if b <= 4:
            wav.note(t, r, BAR - 4, 70)
        else:
            fifth = tone(CHORDS[c][2], r + 11)
            fifth = fifth if fifth > r else fifth + 12
            for k, n in enumerate([r, fifth, r + 12, fifth]):
                wav.note(t + k * TPQ, n, TPQ - 6, 78 if k == 0 else 66)
        # beat: soft from bar 5, half-time in the legend, full in A'
        if b >= 5:
            for beat in range(4):
                if legend:
                    if beat == 0:
                        drm.note(t, KICK, E, 70)
                    if beat == 2:
                        tim.note(t + 2 * TPQ, r - 12 if r - 12 >= midi_note('D2') else r, TPQ, 76)
                else:
                    if beat in (0, 2):
                        drm.note(t + beat * TPQ, KICK, E, 78 if b < 21 else 92)
                    if beat in (1, 3) and b >= 21:
                        drm.note(t + beat * TPQ, SNARE, E, 72)
                    drm.note(t + beat * TPQ + E, HIHAT, S, 40 if b < 21 else 50)
        if b in (5, 13, 21):
            drm.note(t, CRASH, 2 * TPQ, 84)
            tim.note(t, r - 12 if r - 12 >= midi_note('D2') else r, TPQ, 92)
        if b in (12, 20, 28):  # fills into the next phrase
            for k, n in enumerate(TOMS[:4]):
                drm.note(bt(b, 3) + k * S, n, S, 72 + k * 4)
        if b >= 21 and b % 2 == 1:  # glockenspiel sparkle in A'
            for k, n in enumerate(chord_tones(c, midi_note('A5'), 3)):
                bel.note(t + k * 6, n, TPQ, 66 - k * 6)
    stg.ramp(bt(1), bt(5), 40, 70, steps=8)
    tempo = [tempo_ev(0, 92), timesig_ev(0, 4, 2), (bt(5), b'\xff\x06\x01['), (bt(29), b'\xff\x06\x01]')]
    write_midi('sound/songs/midi/mus_tourmaline_prof.mid', tracks, tempo)


def compose_builder():
    BAR, E, S = 96, 12, 6
    intro = ['F', 'C7']
    loop = ['F', 'Dm', 'Bb', 'C', 'F', 'Am', 'Bb', 'C', 'Bb', 'C', 'Am', 'Dm', 'Gm', 'C', 'F', 'C7']
    chords = intro + loop
    mel = ['A5:1 C6:1 A5:1 F5:1 G5:2 A5:2', 'F5:1 A5:1 F5:1 D5:1 E5:4', 'D5:1 F5:1 Bb5:2 A5:1 G5:1 F5:2', 'E5:2 G5:2 C6:4',
           'A5:1 C6:1 A5:1 F5:1 G5:2 A5:2', 'C6:1 B5:1 A5:1 E5:1 A5:4', 'Bb5:2 A5:1 G5:1 F5:2 D5:2', 'G5:6 r:2',
           'F5:2 D5:2 F5:2 Bb5:2', 'G5:2 E5:2 G5:2 C6:2', 'A5:3 G5:1 E5:2 C5:2', 'D5:3 E5:1 F5:4',
           'Bb5:2 A5:2 G5:2 D5:2', 'E5:2 F5:2 G5:4', 'A5:2 C6:2 F6:2 C6:2', 'Bb5:2 G5:2 E5:4']
    check(mel)

    xyl = Track(0, 'xylo', 92, 60, 'xylophone')
    flu = Track(1, 'flute', 64, 76, 'flute')
    hrp = Track(2, 'harp', 66, 44, 'harp')
    pz = Track(3, 'pizz', 70, 84, 'pizzicato')
    wav = Track(4, 'wave', 68, 64, 'bass')
    sq1 = Track(5, 'sq1', 24, 32, 'arpeggio')
    sq2 = Track(6, 'sq2', 22, 96, 'echo')
    drm = Track(7, 'drums', 62, 64, 'drums')
    bel = Track(8, 'glock', 56, 70, 'glockenspiel')
    tracks = [xyl, flu, hrp, pz, wav, sq1, sq2, drm, bel]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    for i, m in enumerate(mel):
        xyl.line(bt(3 + i), m, E, 96, gate=0.6)
        sq2.line(bt(3 + i) + E, m, E, 40, gate=0.4)
        if 8 <= i:
            flu.line(bt(3 + i), m, E, 60, transpose=-12, gate=0.95)

    for b, c in enumerate(chords, start=1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E3'), 3)
        # sixteenth arpeggio on the square wave (the "ticking" of choosing)
        ns = [r + 12] + ct
        for k in range(16):
            sq1.note(t + k * S, ns[k % 4] + 12, S - 1, 60 if k % 4 == 0 else 46)
        # pizzicato chords on the off-beats
        for k in range(4):
            for n in ct[:2]:
                pz.note(t + k * TPQ + E, n + 12, E - 2, 70)
        # bass
        for k, n in enumerate([r, r + 7, r + 12, r + 7]):
            wav.note(t + k * TPQ, n, TPQ - 8, 80 if k == 0 else 64)
        if b >= 3:
            for k in range(2):
                hrp.note(t + k * 2 * TPQ, ct[2] + 12, 2 * TPQ, 54)
            for beat in range(4):
                drm.note(t + beat * TPQ, KICK if beat in (0, 2) else SNARE, E, 74 if beat in (0, 2) else 56)
                drm.note(t + beat * TPQ + E, HIHAT, S, 44)
        if b in (3, 11):
            drm.note(t, CRASH, 2 * TPQ, 76)
            for k, n in enumerate(chord_tones(c, midi_note('F5'), 4)):
                bel.note(t + k * 4, n, TPQ, 70 - k * 6)
        if b in (10, 18):
            for k, n in enumerate(TOMS[:4]):
                drm.note(bt(b, 3) + k * S, n, S, 70 + k * 4)
    tempo = [tempo_ev(0, 116), timesig_ev(0, 4, 2), (bt(3), b'\xff\x06\x01['), (bt(19), b'\xff\x06\x01]')]
    write_midi('sound/songs/midi/mus_tm_builder.mid', tracks, tempo)


if __name__ == '__main__':
    compose_prof()
    compose_builder()
    print('professor music written')
