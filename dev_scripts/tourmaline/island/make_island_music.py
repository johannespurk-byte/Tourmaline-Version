#!/usr/bin/env python3
"""Tourmaline: music of CORALIA ISLE and of the nightmare (all melodies and harmonies are original).

  sound/direct_sound_samples/tm_waves.wav   one wave that rolls onto the beach (synthesised)
  mus_tm_coralia.mid        the island, 76 BPM in F major; a wave breaks every second bar
  mus_tm_coralia_home.mid   the same tune as a lullaby for the house, without waves
  mus_tm_nightmare.mid      a dark drone with a heartbeat
  mus_tm_lighthouse.mid     the lighthouse under the shadow: glockenspiel, choir, fog horn and clockwork in D minor, 88 BPM
  mus_tm_lighthouse_day.mid the same tune in F major, once its light is golden again
  mus_tm_coralia_beach.mid  the beaches: marimba and plucked strings in G major, 112 BPM, with waves
  mus_tm_coralia_forest.mid the way inland: flute, harp and soft strings in D dorian, 84 BPM
  mus_tm_mossgrove.mid      MOSSGROVE: a village waltz for oboe, flute and plucked strings in D major, 126 BPM
  mus_tm_grove_center.mid   its POKeMON CENTER: glockenspiel and piano by the fireplace, F major, 96 BPM
  mus_tm_grove_mart.mid     its POKeMART: a cheerful xylophone in G major, 132 BPM
  mus_tm_lab.mid            the laboratory of PROF. ZEDER: curious and a little mysterious, A minor, 104 BPM
  mus_tm_blossom_woods.mid  the BLOSSOM WOODS of the first totem trial: glockenspiel, flute, choir and a soft drum in E minor, 96 BPM
Run from the repository root. The entries in songs.h, song_table.inc, midi.cfg and direct_sound_data.inc are made here, too."""
import math
import os
import random
import re
import sys
import wave
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from make_music import Track, CHORDS, TPQ, midi_note, tone, chord_tones, tempo_ev, timesig_ev, write_midi, write_voicegroup, KICK, HIHAT

RATE = 10512
SONGS = ['mus_tm_coralia', 'mus_tm_coralia_home', 'mus_tm_nightmare', 'mus_tm_coralia_beach', 'mus_tm_coralia_forest',
         'mus_tm_mossgrove', 'mus_tm_grove_center', 'mus_tm_grove_mart', 'mus_tm_lab', 'mus_tm_blossom_woods', 'mus_tm_lighthouse', 'mus_tm_lighthouse_day']
CHORDS.update({'Ddim': ['D', 'F', 'Ab'], 'Ebm': ['Eb', 'Gb', 'Bb'], 'Bm': ['B', 'D', 'F#'], 'Em': ['E', 'G', 'B'], 'G': ['G', 'B', 'D']})


def waves():
    rnd = random.Random(7)
    n = int(6.6 * RATE)
    lo = mid = hp = last = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        w = rnd.uniform(-1, 1)
        # the wave comes in (dark), breaks after 2.2 s (bright) and runs back over the sand (hiss)
        rise = min(1, t / 2.2) ** 2.4
        fall = 1 if t < 2.2 else math.exp(-(t - 2.2) / 1.25)
        bright = .10 + .5 * math.exp(-((t - 2.35) / .55) ** 2) + (.28 if t > 2.2 else .28 * rise)
        lo += (w - lo) * .06
        mid += (w - mid) * min(.95, bright)
        hiss = w - last
        last = w
        foam = math.exp(-((t - 3.7) / 1.2) ** 2) * (.75 + .25 * math.sin(t * 23 + 3 * math.sin(t * 7)))
        out.append((lo * 2.2 * rise * fall + mid * .75 * rise * fall + hiss * .10 * foam))
    k = int(.5 * RATE)
    for i in range(k):
        out[-1 - i] *= i / k
    p = max(map(abs, out))
    with wave.open('sound/direct_sound_samples/tm_waves.wav', 'wb') as f:
        f.setnchannels(1); f.setsampwidth(1); f.setframerate(RATE)
        f.writeframes(bytes(max(0, min(255, round(128 + 118 * math.tanh(v / p * 1.5) / math.tanh(1.5)))) for v in out))


MEL = ['A5:3 G5:1 F5:2 C5:2', 'D5:3 F5:1 A5:4', 'G5:3 F5:1 D5:2 F5:2', 'G5:6 r:2',
       'A5:3 Bb5:1 C6:2 A5:2', 'D6:3 C6:1 A5:4', 'Bb5:2 A5:2 G5:2 E5:2', 'F5:6 r:2',
       'Bb5:3 A5:1 Bb5:2 D6:2', 'C6:4 A5:4', 'G5:3 A5:1 Bb5:2 G5:2', 'A5:6 r:2',
       'D5:2 F5:2 A5:3 G5:1', 'F5:2 A5:2 C6:4', 'Bb5:2 D6:2 C6:2 E5:2', 'F5:6 r:2']
HARM = ['F', 'Dm', 'Bb', 'C', 'F', 'Dm', 'C7', 'F', 'Bb', 'F', 'Gm', 'F', 'Dm', 'F', 'C7', 'F']
BAR, E, S = 96, 12, 6


def bt(b, beat=0.0):
    return int((b - 1) * BAR + beat * TPQ)


def coralia():
    chords = ['F', 'Bb'] + HARM + HARM
    flu = Track(0, 'flute', 84, 60, 'flute')
    xyl = Track(1, 'xylo', 70, 80, 'xylophone')
    hrp = Track(2, 'harp', 74, 44, 'harp')
    pz = Track(3, 'pizz', 62, 90, 'pizzicato')
    bas = Track(4, 'fretless', 84, 64, 'bass')
    stg = Track(5, 'strings', 46, 72, 'strings')
    drm = Track(6, 'drums', 34, 64, 'shaker')
    sea = Track(7, 122, 92, 64, 'waves')
    sea.cc(0, 33, 20)                                         # priority: the other instruments must not cut it off
    for i, m in enumerate(MEL):
        flu.line(bt(3 + i), m, E, 74, gate=.95)
        xyl.line(bt(19 + i), m, E, 88, gate=.7)
        if i >= 8:
            flu.line(bt(19 + i), m, E, 52, transpose=-12, gate=.95)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E4'), 3)
        for k, n in enumerate((r + 12, ct[0], ct[1], ct[2], ct[1] + 12, ct[2], ct[1], ct[0])):
            hrp.note(t + k * E, n, 2 * E, 62 if k == 0 else 50)
        bas.note(t, r, 2 * TPQ - 4, 84)
        bas.note(t + 3 * TPQ, r + 7 if r + 7 < midi_note('E3') else r - 5, TPQ - 4, 66)
        if b > 2:
            for beat in (1, 3):
                for n in ct[:2]:
                    pz.note(t + beat * TPQ, n, E, 60)
        if b > 10:
            for n in ct[:2]:
                stg.note(t, n, BAR - 3, 52)
        for k in range(8):
            drm.note(t + k * E, HIHAT, S, 46 if k % 2 else 30)
        if b % 2:
            sea.note(t, 60, 2 * BAR - 2, 100)
    end = bt(len(chords) + 1)
    write_midi('sound/songs/midi/mus_tm_coralia.mid', [flu, xyl, hrp, pz, bas, stg, drm, sea],
               [tempo_ev(0, 76), timesig_ev(0, 4, 2), (bt(3), b'\xff\x06\x01['), (end, b'\xff\x06\x01]')])


def home():
    chords = ['F', 'C7'] + HARM
    pno = Track(0, 'piano', 88, 64, 'piano')
    bel = Track(1, 'glock', 50, 84, 'glockenspiel')
    left = Track(2, 'harp', 72, 48, 'left hand')
    stg = Track(3, 'strings', 44, 72, 'strings')
    for i, m in enumerate(MEL):
        pno.line(bt(3 + i), m, E, 80, gate=1)
        if i % 4 == 3:
            for k, n in enumerate(chord_tones(HARM[i], midi_note('C6'), 3)):
                bel.note(bt(3 + i, 2) + k * E, n, TPQ, 60 - 6 * k)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('C4'), 3)
        for k, n in enumerate((r, ct[0], ct[1], ct[2])):
            left.note(t + k * TPQ, n, TPQ + 8, 72 if k == 0 else 54)
        for n in ct[:2]:
            stg.note(t, n, BAR - 3, 50)
    write_midi('sound/songs/midi/mus_tm_coralia_home.mid', [pno, bel, left, stg],
               [tempo_ev(0, 80), timesig_ev(0, 4, 2), (bt(3), b'\xff\x06\x01['), (bt(19), b'\xff\x06\x01]')])


def nightmare():
    tim = Track(0, 'timp', 110, 64, 'heartbeat')
    cho = Track(1, 'choir', 74, 50, 'choir')
    stg = Track(2, 'strings', 66, 80, 'strings')
    bel = Track(3, 'bell', 62, 90, 'bell')
    sq = Track(4, 'sq2', 26, 30, 'whisper')
    chords = [('D3', 'Ab3', 'D4'), ('Eb3', 'A3', 'Eb4'), ('D3', 'Ab3', 'F4'), ('C#3', 'G3', 'E4')] * 2
    for b, c in enumerate(chords, 1):
        t = bt(b)
        for beat in (0, 2):
            tim.note(t + beat * TPQ, 'D2', E, 110)
            tim.note(t + beat * TPQ + 9, 'D2', E, 74)
        for n in c[:2]:
            cho.note(t, midi_note(n) + 12, BAR - 2, 80)
        cho.ramp(t, t + BAR // 2, 40, 84)
        cho.ramp(t + BAR // 2, t + BAR - 6, 84, 40)
        for k in range(16):
            stg.note(t + k * S, midi_note(c[2]) + (k % 2), S - 1, 40 + 3 * (k if k < 8 else 16 - k))
        if b % 2 == 0:
            bel.note(t + TPQ, 'G#4' if b % 4 else 'D5', 3 * TPQ, 84)
        for k, n in enumerate(('D6', 'C#6', 'G#5', 'F5', 'E5', 'Bb5')):
            sq.note(t + 2 * TPQ + k * 7, n, 6, 60 - 6 * k)
    write_midi('sound/songs/midi/mus_tm_nightmare.mid', [tim, cho, stg, bel, sq],
               [tempo_ev(0, 66), timesig_ev(0, 4, 2), (0, b'\xff\x06\x01['), (bt(9), b'\xff\x06\x01]')])


BEACH = ['r:1 B4:1 D5:1 E5:1 G5:2 E5:2', 'D5:1 E5:1 D5:1 B4:1 D5:4', 'r:1 C5:1 E5:1 G5:1 A5:2 G5:2', 'F#5:1 G5:1 F#5:1 D5:1 E5:4',
         'r:1 B4:1 D5:1 G5:1 B5:2 A5:2', 'G5:1 F#5:1 E5:1 D5:1 E5:4', 'C5:2 E5:1 A5:1 G5:2 F#5:2', 'G5:3 D5:1 G5:2 r:2',
         'E5:1 E5:1 G5:1 B5:1 A5:2 G5:2', 'F#5:1 E5:1 D5:1 F#5:1 A5:4', 'G5:1 A5:1 G5:1 E5:1 C5:2 E5:2', 'D5:6 r:2',
         'E5:1 G5:1 B5:1 G5:1 E5:2 G5:2', 'A5:1 B5:1 A5:1 F#5:1 D5:4', 'C5:1 D5:1 E5:1 G5:1 F#5:2 A5:2', 'G5:6 r:2']
BEACH_HARM = ['G', 'G', 'C', 'D', 'G', 'Em', 'Am', 'G', 'Em', 'D', 'C', 'D', 'Em', 'D', 'C', 'G']


def beach():
    """an easy, swaying island tune; bass and chords play around the beat"""
    chords = ['G', 'C', 'G', 'D'] + BEACH_HARM * 2
    mar = Track(0, 'xylo', 86, 58, 'marimba')
    flu = Track(1, 'flute', 62, 80, 'flute')
    plu = Track(2, 'pizz', 74, 44, 'strumming')
    hrp = Track(3, 'harp', 60, 88, 'harp')
    bas = Track(4, 'fretless', 88, 64, 'bass')
    drm = Track(5, 'drums', 46, 64, 'shaker')
    sea = Track(6, 122, 92, 64, 'waves')
    sea.cc(0, 33, 20)
    for i, m in enumerate(BEACH):
        mar.line(bt(5 + i), m, E, 88, gate=.8)
        flu.line(bt(21 + i), m, E, 76, gate=.92)
        if i % 2:
            mar.line(bt(21 + i), m, E, 58, transpose=-12, gate=.7)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('E2'))
        ct = chord_tones(c, midi_note('D4'), 3)
        for beat, n, l in ((0, r, 1.4), (1.5, r + 7, .9), (2.5, r + 12, .45), (3, r + 7, .9)):
            bas.note(t + int(beat * TPQ), n, int(l * TPQ), 88 if beat == 0 else 70)
        for beat in (.5, 1.5, 2, 3, 3.5):
            for n in ct:
                plu.note(t + int(beat * TPQ), n, S, 66 if beat in (1.5, 3) else 50)
        if b <= 4 or b > 20:
            for k, n in enumerate((ct[0] + 12, ct[1] + 12, ct[2] + 12, ct[1] + 12)):
                hrp.note(t + k * TPQ + E, n, TPQ, 50)
        for k in range(16):
            if k % 4 != 1:
                drm.note(t + k * S, HIHAT, S // 2, 50 if k % 4 == 2 else 28)
        drm.note(t, KICK, E, 60); drm.note(t + int(2.5 * TPQ), KICK, E, 46)
        if b % 3 == 1:
            sea.note(t, 60, 3 * BAR - 2, 96)
    end = bt(len(chords) + 1)
    write_midi('sound/songs/midi/mus_tm_coralia_beach.mid', [mar, flu, plu, hrp, bas, drm, sea],
               [tempo_ev(0, 112), timesig_ev(0, 4, 2), (bt(5), b'\xff\x06\x01['), (end, b'\xff\x06\x01]')])


FOREST = ['D5:3 E5:1 F5:2 A5:2', 'G5:3 F5:1 E5:4', 'F5:2 E5:1 F5:1 C5:4', 'E5:6 r:2',
          'D5:3 E5:1 F5:2 A5:2', 'B5:3 A5:1 G5:4', 'A5:2 F5:1 E5:1 D5:2 C5:2', 'D5:6 r:2',
          'A5:3 C6:1 B5:2 A5:2', 'G5:3 A5:1 B5:4', 'A5:2 G5:2 F5:2 C5:2', 'E5:6 r:2',
          'F5:2 A5:2 G5:2 E5:2', 'D5:3 E5:1 G5:4', 'F5:2 E5:2 C5:2 E5:2', 'D5:6 r:2']
FOREST_HARM = ['Dm', 'C', 'F', 'Am', 'Dm', 'G', 'F', 'Dm', 'F', 'G', 'F', 'Am', 'Dm', 'G', 'Am', 'Dm']


def forest():
    chords = ['Dm', 'G'] + FOREST_HARM + FOREST_HARM
    flu = Track(0, 'flute', 82, 58, 'flute')
    hrp = Track(1, 'harp', 78, 44, 'harp')
    stg = Track(2, 'strings', 52, 78, 'strings')
    bas = Track(3, 'fretless', 78, 64, 'bass')
    bel = Track(4, 'glock', 46, 92, 'dewdrops')
    pz = Track(5, 'pizz', 56, 84, 'pizzicato')
    for i, m in enumerate(FOREST):
        flu.line(bt(3 + i), m, E, 78, gate=.97)
        (flu if i < 8 else pz).line(bt(19 + i), m, E, 74, gate=.9)
        if i >= 8:
            flu.line(bt(19 + i), m, E, 64, transpose=0, gate=.97)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('A2'))
        ct = chord_tones(c, midi_note('A3'), 3)
        for k, n in enumerate((r + 12, ct[0], ct[1], ct[2], ct[0] + 12, ct[2], ct[1], ct[0])):
            hrp.note(t + k * E, n, 2 * E, 64 if k == 0 else 50)
        for n in ct[:2]:
            stg.note(t, n + 12, BAR - 3, 48 if b < 11 else 58)
        bas.note(t, r, 3 * TPQ - 4, 78)
        bas.note(t + 3 * TPQ, r + 7 if b % 2 else r + 12, TPQ - 4, 58)
        if b % 2 == 0:
            bel.note(t + TPQ * 3, ct[2] + 24, TPQ, 60)
            bel.note(t + TPQ * 3 + E, ct[1] + 24, TPQ, 46)
        if 10 < b <= 18:
            for beat in (1, 2, 3):
                pz.note(t + beat * TPQ, ct[beat - 1] + 12, E, 54)
    end = bt(len(chords) + 1)
    write_midi('sound/songs/midi/mus_tm_coralia_forest.mid', [flu, hrp, stg, bas, bel, pz],
               [tempo_ev(0, 84), timesig_ev(0, 4, 2), (bt(3), b'\xff\x06\x01['), (end, b'\xff\x06\x01]')])


# ------------------------------------------------------------------ MOSSGROVE and the laboratory

def check(mel, harm, units):
    assert len(mel) == len(harm)
    for m in mel:
        assert sum(int(t.split(':')[1]) for t in m.split()) == units, m


def finish(name, tracks, bpm, start, end, num=4):
    write_midi('sound/songs/midi/%s.mid' % name, tracks, [tempo_ev(0, bpm), timesig_ev(0, num, 2), (start, b'\xff\x06\x01['), (end, b'\xff\x06\x01]')])


GROVE = ['F#5:2 A5:2 D6:2', 'C#6:3 B5:1 A5:2', 'B5:2 G5:2 E5:2', 'A5:4 r:2', 'F#5:2 A5:2 F#5:2', 'G5:3 F#5:1 E5:2', 'D5:2 E5:2 F#5:2', 'E5:4 r:2',
         'F#5:2 A5:2 D6:2', 'C#6:3 D6:1 E6:2', 'D6:2 B5:2 G5:2', 'B5:2 A5:4', 'G5:2 B5:2 A5:2', 'F#5:3 E5:1 D5:2', 'E5:2 F#5:2 E5:2', 'D5:5 r:1',
         'B5:3 C#6:1 D6:2', 'A5:4 F#5:2', 'G5:3 A5:1 B5:2', 'F#5:5 r:1', 'E5:2 G5:2 B5:2', 'A5:3 G5:1 F#5:2', 'E5:2 D5:2 E5:2', 'A5:5 r:1',
         'B5:3 C#6:1 D6:2', 'F#6:3 E6:1 D6:2', 'E6:2 C#6:2 A5:2', 'B5:5 r:1', 'G5:2 A5:2 B5:2', 'A5:2 D5:2 F#5:2', 'E5:3 F#5:1 E5:2', 'D5:5 r:1']
GROVE_HARM = ['D', 'A', 'G', 'D', 'D', 'Em', 'Bm', 'A', 'D', 'A', 'G', 'D', 'G', 'D', 'A', 'D',
              'G', 'D', 'Em', 'Bm', 'Em', 'D', 'Em', 'A', 'G', 'D', 'A', 'Bm', 'G', 'D', 'A', 'D']


def mossgrove():
    check(GROVE, GROVE_HARM, 6)
    bar = 3 * TPQ
    chords = ['D', 'G', 'D', 'A'] + GROVE_HARM * 2
    obo = Track(0, 'oboe', 66, 58, 'oboe')
    flu = Track(1, 'flute', 76, 72, 'flute')
    pz = Track(2, 'pizz', 70, 84, 'pizzicato')
    hrp = Track(3, 'harp', 70, 44, 'harp')
    bas = Track(4, 'fretless', 80, 64, 'bass')
    stg = Track(5, 'strings', 44, 74, 'strings')
    bel = Track(6, 'glock', 46, 92, 'dewdrops')
    for i, m in enumerate(GROVE):
        first, second = (4 + i) * bar, (36 + i) * bar
        (obo if i < 16 else flu).line(first, m, E, 78, gate=.93)
        flu.line(second, m, E, 82, gate=.95)
        if i < 16:                                        # the second time, the oboe sings a third voice below
            ct = chord_tones(GROVE_HARM[i], midi_note('E4'), 2)
            obo.note(second, ct[1], bar - 6, 56)
        else:
            obo.line(second, m, E, 58, transpose=-12, gate=.93)
    for b, c in enumerate(chords):
        t = b * bar
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('F#4'), 3)
        bas.note(t, r if b % 2 == 0 or r + 7 > midi_note('E3') + 5 else r + 7, 2 * E, 84)
        for beat in (1, 2):
            for n in ct[:2]:
                pz.note(t + beat * TPQ, n, E, 66 if beat == 1 else 54)
        if b < 4 or b >= 20:
            for k, n in enumerate((ct[0], ct[1], ct[2], ct[0] + 12, ct[2], ct[1])):
                hrp.note(t + k * E, n, 2 * E, 56 if k == 0 else 44)
        if b >= 20:
            for n in ct[:2]:
                stg.note(t, n, bar - 3, 50)
        if b % 4 == 3:
            for k, n in enumerate((ct[2], ct[1], ct[0])):
                bel.note(t + bar - (3 - k) * E, n + 12, TPQ, 58 - 8 * k)
    finish('mus_tm_mossgrove', [obo, flu, pz, hrp, bas, stg, bel], 126, 4 * bar, len(chords) * bar, 3)


CENTER = ['A5:3 G5:1 F5:2 G5:2', 'A5:2 C6:2 A5:4', 'Bb5:3 A5:1 G5:2 F5:2', 'G5:6 r:2', 'A5:3 G5:1 F5:2 G5:2', 'A5:2 D6:2 C6:4', 'Bb5:2 A5:2 G5:2 E5:2', 'F5:6 r:2',
          'D6:3 C6:1 Bb5:4', 'C6:3 Bb5:1 A5:4', 'G5:2 A5:2 Bb5:2 D6:2', 'C6:6 r:2', 'D6:3 C6:1 Bb5:2 G5:2', 'A5:2 C6:2 F5:4', 'G5:2 Bb5:2 A5:2 G5:2', 'F5:6 r:2']
CENTER_HARM = ['F', 'Dm', 'Bb', 'C', 'Dm', 'F', 'C7', 'F', 'Bb', 'F', 'Gm', 'C', 'Gm', 'F', 'C7', 'F']


def center():
    check(CENTER, CENTER_HARM, 8)
    chords = ['F', 'C7'] + CENTER_HARM * 2
    glo = Track(0, 'glock', 62, 72, 'glockenspiel')
    pia = Track(1, 'piano', 70, 54, 'piano')
    bas = Track(2, 'fretless', 80, 64, 'bass')
    stg = Track(3, 'strings', 44, 78, 'strings')
    flu = Track(4, 'flute', 70, 60, 'flute')
    drm = Track(5, 'drums', 30, 64, 'shaker')
    for i, m in enumerate(CENTER):
        glo.line(bt(3 + i), m, E, 74, gate=.98)
        flu.line(bt(19 + i), m, E, 74, gate=.95)
        if i >= 8:
            glo.line(bt(19 + i), m, E, 48, gate=.98)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('C4'), 3)
        for k, n in enumerate((ct[0], ct[2], ct[1], ct[2]) * 2):        # a rocking left hand
            pia.note(t + k * E, n, E + 4, 62 if k % 4 == 0 else 48)
        bas.note(t, r, 3 * E, 80); bas.note(t + 3 * E, r, E, 56); bas.note(t + 2 * TPQ, r + 7 if r + 7 <= midi_note('G3') else r - 5, 2 * TPQ - 4, 70)
        if b > 10:
            for n in ct[:2]:
                stg.note(t, n + 12, BAR - 3, 48)
        if b > 2:
            for k in range(8):
                drm.note(t + k * E, HIHAT, S, 44 if k % 4 == 2 else 26)
    finish('mus_tm_grove_center', [glo, pia, bas, stg, flu, drm], 96, bt(3), bt(len(chords) + 1))


MART = ['D5:1 r:1 G5:1 r:1 B5:2 A5:1 G5:1', 'A5:1 r:1 E5:1 r:1 A5:4', 'C6:1 r:1 B5:1 r:1 A5:2 G5:1 A5:1', 'B5:3 G5:1 D5:4',
        'D5:1 r:1 G5:1 r:1 B5:2 C6:1 D6:1', 'E6:2 D6:1 C6:1 A5:4', 'B5:1 C6:1 B5:1 A5:1 G5:2 F#5:2', 'G5:4 r:4',
        'E6:2 r:1 D6:1 C6:2 B5:1 C6:1', 'D6:2 r:1 B5:1 G5:4', 'C6:2 r:1 B5:1 A5:2 G5:1 A5:1', 'B5:2 D6:2 r:4',
        'E6:2 r:1 D6:1 C6:2 E6:2', 'D6:2 B5:2 G5:2 B5:2', 'A5:1 B5:1 C6:1 B5:1 A5:2 F#5:2', 'G5:4 r:4']
MART_HARM = ['G', 'Am', 'D7', 'G', 'G', 'Am', 'D7', 'G', 'C', 'G', 'Am', 'G', 'C', 'G', 'D7', 'G']


def mart():
    check(MART, MART_HARM, 8)
    chords = ['G', 'D7'] + MART_HARM * 2
    xyl = Track(0, 'xylo', 74, 72, 'xylophone')
    pz = Track(1, 'pizz', 68, 50, 'pizzicato')
    pia = Track(2, 'piano', 58, 84, 'piano')
    bas = Track(3, 'fretless', 84, 64, 'bass')
    flu = Track(4, 'flute', 64, 58, 'flute')
    drm = Track(5, 'drums', 46, 64, 'drums')
    for i, m in enumerate(MART):
        xyl.line(bt(3 + i), m, E, 86, gate=.8)
        flu.line(bt(19 + i), m, E, 76, gate=.75)
        xyl.line(bt(19 + i), m, E, 62, transpose=-12, gate=.8)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E4'), 3)
        for beat, n in enumerate((r, r + 7, r, r + 7) if r + 7 <= midi_note('A3') else (r, r - 5, r, r - 5)):
            bas.note(t + beat * TPQ, n, E, 86 if beat % 2 == 0 else 72)
            for q in ct[:3]:
                pia.note(t + beat * TPQ + E, q, S, 58)
        if b > 2 and b % 4 == 2:                            # an answer at the end of every phrase
            for k, n in enumerate((ct[0], ct[1], ct[2], ct[0] + 12)):
                pz.note(t + 2 * TPQ + k * E, n + 12, S + 2, 74)
        elif b > 18:
            for k in (0, 3, 6):
                pz.note(t + k * E, ct[k // 3] + 12, S + 2, 60)
        for k in range(8):
            drm.note(t + k * E, HIHAT, S, 60 if k % 2 else 34)
        drm.note(t, KICK, E, 70); drm.note(t + 2 * TPQ, KICK, E, 60)
    finish('mus_tm_grove_mart', [xyl, pz, pia, bas, flu, drm], 132, bt(3), bt(len(chords) + 1))


LAB = ['A4:1 C5:1 E5:2 D5:1 C5:1 D5:2', 'E5:3 G5:1 E5:4', 'F5:2 E5:1 D5:1 C5:2 A4:2', 'B4:6 r:2', 'A4:1 C5:1 E5:2 D5:1 E5:1 G5:2', 'A5:3 G5:1 E5:4', 'F5:1 E5:1 D5:1 C5:1 D5:2 B4:2', 'C5:6 r:2',
       'A5:2 G5:1 A5:1 C6:2 A5:2', 'G5:3 E5:1 G5:4', 'F5:2 E5:1 F5:1 A5:2 F5:2', 'E5:6 r:2', 'F5:2 A5:2 C6:2 B5:1 A5:1', 'G5:2 C6:2 E5:4', 'D5:1 E5:1 F5:1 A5:1 G5:2 B4:2', 'A4:6 r:2']
LAB_HARM = ['Am', 'C', 'F', 'G', 'Am', 'Am', 'G', 'C', 'F', 'C', 'Dm', 'Am', 'F', 'C', 'G', 'Am']


def laboratory():
    check(LAB, LAB_HARM, 8)
    chords = ['Am', 'F'] + LAB_HARM * 2
    sq = Track(0, 'sq2', 34, 40, 'blinking lamps')
    cel = Track(1, 'glock', 60, 82, 'glockenspiel')
    pz = Track(2, 'pizz', 72, 56, 'pizzicato')
    bas = Track(3, 'fretless', 82, 64, 'bass')
    stg = Track(4, 'strings', 46, 74, 'strings')
    flu = Track(5, 'flute', 72, 60, 'flute')
    drm = Track(6, 'drums', 38, 64, 'drums')
    for i, m in enumerate(LAB):
        pz.line(bt(3 + i), m, E, 84, gate=.7)
        cel.line(bt(3 + i), m, E, 56, transpose=12, gate=.9)
        flu.line(bt(19 + i), m, E, 80, gate=.93)
        if i >= 8:
            pz.line(bt(19 + i), m, E, 56, gate=.7)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E4'), 3)
        for k in range(16):
            if k % 4 != 3:
                sq.note(t + k * S, ct[(k * 2 + k // 4) % 3] + 12 * (k % 8 == 6), S - 1, 58 if k % 4 == 0 else 42)
        bas.note(t, r, TPQ - 2, 84); bas.note(t + 3 * E, r, E - 2, 62); bas.note(t + 2 * TPQ, r + 12 if r + 12 < midi_note('C4') else r, E, 66); bas.note(t + 3 * TPQ, r + 7 if r + 7 <= midi_note('A3') else r - 5, TPQ - 4, 72)
        if b > 10:
            for n in ct[:2]:
                stg.note(t, n, BAR - 3, 50)
        if b > 2:
            for k in range(8):
                drm.note(t + k * E, HIHAT, S, 52 if k % 4 == 2 else 28)
            drm.note(t, KICK, E, 56)
    finish('mus_tm_lab', [sq, cel, pz, bas, stg, flu, drm], 104, bt(3), bt(len(chords) + 1))


BLOSSOM = ['E5:3 G5:1 B5:4', 'A5:2 G5:2 E5:4', 'G5:3 A5:1 B5:2 D6:2', 'A5:6 r:2', 'E5:3 G5:1 B5:4', 'C6:2 B5:2 G5:4', 'A5:2 F#5:2 D5:2 F#5:2', 'E5:6 r:2',
           'G5:2 E5:1 G5:1 C6:4', 'B5:2 A5:2 G5:2 D5:2', 'E5:2 G5:2 A5:2 C6:2', 'B5:6 r:2', 'G5:2 E5:1 G5:1 C6:4', 'D6:2 B5:2 G5:4', 'F#5:2 A5:2 G5:2 F#5:2', 'E5:6 r:2']
BLOSSOM_HARM = ['Em', 'C', 'G', 'D', 'Em', 'C', 'D', 'Em', 'C', 'G', 'C', 'Bm', 'C', 'G', 'D', 'Em']


def blossom():
    check(BLOSSOM, BLOSSOM_HARM, 8)
    chords = ['Em', 'Em', 'C', 'D'] + BLOSSOM_HARM * 2
    bel = Track(0, 'glock', 58, 88, 'glockenspiel')
    flu = Track(1, 'flute', 80, 56, 'flute')
    cho = Track(2, 'choir', 50, 64, 'choir')
    hrp = Track(3, 'harp', 74, 42, 'harp')
    bas = Track(4, 'fretless', 80, 64, 'bass')
    pz = Track(5, 'pizz', 60, 90, 'pizzicato')
    drm = Track(6, 'drums', 50, 64, 'soft drum')
    for i, m in enumerate(BLOSSOM):
        bel.line(bt(5 + i), m, E, 66, transpose=12 if i < 8 else 0, gate=.95)
        flu.line(bt(21 + i), m, E, 82, gate=.95)
        if i >= 8:
            flu.line(bt(5 + i), m, E, 60, transpose=-12, gate=.95)
            bel.line(bt(21 + i), m, E, 48, transpose=12, gate=.9)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E4'), 3)
        for k, n in enumerate((ct[0], ct[1], ct[2], ct[0] + 12, ct[1], ct[2], ct[0] + 12, ct[2])):    # 3 + 3 + 2: the harp dances against the bar
            hrp.note(t + k * E, n, 2 * E, 64 if k in (0, 3, 6) else 46)
        bas.note(t, r, 3 * E - 3, 84); bas.note(t + 3 * E, r + 7 if r + 7 <= midi_note('B3') else r - 5, 3 * E - 3, 66); bas.note(t + 6 * E, r, 2 * E - 3, 72)
        for n in ct[:2]:
            cho.note(t, n, BAR - 3, 40 if b <= 12 else 52)
        if b > 4:
            for k in (0, 3, 6):
                drm.note(t + k * E, KICK, E, 62 if k == 0 else 44)
            for k in range(8):
                drm.note(t + k * E, HIHAT, S, 34 if k % 2 else 22)
        if b > 20:
            for k in (3, 6):
                for n in ct[1:]:
                    pz.note(t + k * E, n, E, 58)
    finish('mus_tm_blossom_woods', [bel, flu, cho, hrp, bas, pz, drm], 96, bt(5), bt(len(chords) + 1))


# the lighthouse: one tune, by night and by day
LIGHT = ['D5:3 E5:1 F5:4', 'E5:2 D5:2 A4:4', 'Bb4:3 D5:1 F5:2 A5:2', 'G5:4 E5:4', 'F5:3 G5:1 A5:4', 'G5:2 F5:2 D5:4', 'E5:2 D5:2 C#5:2 E5:2', 'D5:6 r:2',
         'A5:3 G5:1 F5:2 A5:2', 'Bb5:4 G5:4', 'F5:3 E5:1 D5:2 F5:2', 'E5:6 r:2', 'G5:3 A5:1 Bb5:2 G5:2', 'A5:2 F5:2 D5:4', 'Bb4:2 D5:2 E5:2 C#5:2', 'D5:6 r:2']
LIGHT_HARM = ['Dm', 'Am', 'Bb', 'C', 'Dm', 'Gm', 'A7', 'Dm', 'F', 'Gm', 'Bb', 'A7', 'Gm', 'Dm', 'A7', 'Dm']
DAY = ['F5:3 G5:1 A5:4', 'G5:2 F5:2 C5:4', 'D5:3 F5:1 A5:2 D6:2', 'C6:4 G5:4', 'A5:3 Bb5:1 C6:4', 'Bb5:2 A5:2 F5:4', 'G5:2 F5:2 E5:2 G5:2', 'F5:6 r:2',
       'C6:3 Bb5:1 A5:2 C6:2', 'D6:4 Bb5:4', 'A5:3 G5:1 F5:2 A5:2', 'G5:6 r:2', 'Bb5:3 C6:1 D6:2 Bb5:2', 'C6:2 A5:2 F5:4', 'D5:2 F5:2 G5:2 E5:2', 'F5:6 r:2']
DAY_HARM = ['F', 'C', 'Dm', 'C', 'F', 'Bb', 'C7', 'F', 'F', 'Bb', 'Dm', 'C', 'Gm', 'F', 'C7', 'F']


def lighthouse_night():
    """the clockwork ticks, a horn far out at sea, waves against the rock"""
    check(LIGHT, LIGHT_HARM, 8)
    chords = ['Dm', 'Dm', 'Bb', 'A7'] + LIGHT_HARM * 2
    bel = Track(0, 'glock', 62, 84, 'glockenspiel')
    cho = Track(1, 'choir', 58, 60, 'choir')
    horn = Track(2, 'horn', 62, 34, 'fog horn')
    tick = Track(3, 'pizz', 58, 92, 'clockwork')
    bas = Track(4, 'fretless', 82, 64, 'bass')
    vio = Track(5, 'strings', 60, 74, 'strings')
    sea = Track(6, 122, 78, 64, 'waves')
    sea.cc(0, 33, 20)
    for i, m in enumerate(LIGHT):
        bel.line(bt(5 + i), m, E, 74, transpose=12, gate=.98)
        vio.line(bt(21 + i), m, E, 70, gate=.97)
        if i >= 8:
            bel.line(bt(21 + i), m, E, 52, transpose=12, gate=.95)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('D4'), 3)
        bas.note(t, r, 3 * TPQ - 4, 82); bas.note(t + 3 * TPQ, r + 7 if r + 7 <= midi_note('A3') else r - 5, TPQ - 4, 54)
        for n in ct[:2]:
            cho.note(t, n, BAR - 3, 44 if b <= 4 else 56)
        for k in range(8):                                # tick, tock
            tick.note(t + k * E, (ct[0], ct[2], ct[1], ct[2])[k % 4] + 12, S, (64, 36, 50, 36)[k % 4])
        if b % 4 == 1:
            horn.note(t, midi_note('D3'), 2 * TPQ + E, 74)
            horn.note(t + 3 * TPQ, midi_note('A2') if c != 'Bb' else midi_note('Bb2'), TPQ - 3, 56)
        if b % 2 == 1:
            sea.note(t, 60, 2 * BAR - 2, 88)
    finish('mus_tm_lighthouse', [bel, cho, horn, tick, bas, vio, sea], 88, bt(5), bt(len(chords) + 1))


def lighthouse_day():
    check(DAY, DAY_HARM, 8)
    chords = ['F', 'C7'] + DAY_HARM * 2
    flu = Track(0, 'flute', 80, 58, 'flute')
    bel = Track(1, 'glock', 56, 86, 'glockenspiel')
    hrp = Track(2, 'harp', 76, 42, 'harp')
    stg = Track(3, 'strings', 52, 76, 'strings')
    bas = Track(4, 'fretless', 82, 64, 'bass')
    horn = Track(5, 'horn', 52, 40, 'horn')
    sea = Track(6, 122, 74, 64, 'waves')
    sea.cc(0, 33, 20)
    for i, m in enumerate(DAY):
        flu.line(bt(3 + i), m, E, 80, gate=.95)
        flu.line(bt(19 + i), m, E, 82, gate=.95)
        bel.line(bt(19 + i), m, E, 56, transpose=12, gate=.95)
        if i >= 8:
            horn.line(bt(19 + i), m, E, 58, transpose=-12, gate=.95)
    for b, c in enumerate(chords, 1):
        t = bt(b)
        r = tone(CHORDS[c][0], midi_note('C3'))
        ct = chord_tones(c, midi_note('E4'), 3)
        for k, n in enumerate((ct[0], ct[1], ct[2], ct[0] + 12, ct[2], ct[1], ct[2], ct[1])):
            hrp.note(t + k * E, n, 2 * E, 60 if k % 4 == 0 else 46)
        bas.note(t, r, 3 * E, 82); bas.note(t + 3 * E, r, E, 54); bas.note(t + 2 * TPQ, r + 7 if r + 7 <= midi_note('A3') else r - 5, 2 * TPQ - 4, 68)
        for n in ct[:2]:
            stg.note(t, n, BAR - 3, 46 if b < 19 else 56)
        if b % 2 == 1:
            sea.note(t, 60, 2 * BAR - 2, 80)
    finish('mus_tm_lighthouse_day', [flu, bel, hrp, stg, bas, horn, sea], 96, bt(3), bt(len(chords) + 1))


def register():
    p = 'sound/direct_sound_data.inc'
    t = open(p).read()
    if 'tm_waves' not in t:
        open(p, 'w').write(t.rstrip('\n') + '\n\n\t.align 2\nDirectSoundWaveData_tm_waves::\n\t.if TESTING == FALSE\n'
                           '\t.incbin "sound/direct_sound_samples/tm_waves.bin"\n\t.endif\n')
    p = 'sound/songs/midi/midi.cfg'
    t = re.sub(r'^(%s)\.mid:.*\n' % '|'.join(SONGS), '', open(p).read(), flags=re.M).rstrip('\n') + '\n'
    open(p, 'w').write(t + ''.join('%-30s -E -R50 -G_tourmaline -V090\n' % (s + '.mid:') for s in SONGS))
    p = 'sound/song_table.inc'
    t = open(p).read()
    a = '\tsong se_tm_raid_cheer, MUSIC_PLAYER_SE1, 1\n'
    if SONGS[0] not in t:
        assert a in t
        open(p, 'w').write(t.replace(a, a + ''.join('\tsong %s, MUSIC_PLAYER_BGM, 0\n' % s for s in SONGS)))
    for a, b in zip(SONGS, SONGS[1:]):                        # songs that were added later
        t = open(p).read()
        l = '\tsong %s, MUSIC_PLAYER_BGM, 0\n'
        if l % b not in t:
            open(p, 'w').write(t.replace(l % a, l % a + l % b))
    p = 'include/constants/songs.h'
    t = open(p).read()
    a = '#define SE_TM_RAID_CHEER            719\n'
    if 'MUS_TM_CORALIA' not in t:
        assert a in t
        open(p, 'w').write(t.replace(a, a + '\n// Tourmaline: the starting island (dev_scripts/tourmaline/island/make_island_music.py)\n' +
                                     ''.join('#define %-27s %d\n' % (s.upper(), 720 + i) for i, s in enumerate(SONGS))))

    for i, (a, b) in enumerate(zip(SONGS, SONGS[1:]), 721):
        t = open(p).read()
        if '#define %s ' % b.upper() not in t:
            l = re.search(r'#define %s +\d+\n' % a.upper(), t)[0]
            open(p, 'w').write(t.replace(l, l + '#define %-27s %d\n' % (b.upper(), i)))


waves()
coralia()
home()
nightmare()
beach()
forest()
mossgrove()
center()
mart()
laboratory()
blossom()
lighthouse_night()
lighthouse_day()
write_voicegroup()
register()
print('island music written')
