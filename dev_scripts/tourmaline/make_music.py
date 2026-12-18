"""Compose the Tourmaline title and intro themes as MIDI files for mid2agb.

Run from the repository root:  python3 dev_scripts/tourmaline/make_music.py

Writes:
  sound/voicegroups/tourmaline.inc      instruments used by both songs
  sound/songs/midi/mus_title.mid        title theme: playful waltz in F major
  sound/songs/midi/mus_intro.mid        intro theme: Eternatus, D minor -> D major

Limits of the GBA sound engine this is written for: at most 10 tracks per song
and 5 sampled voices at once (plus 2 square, 1 wave and 1 noise channel).
All melodies and harmonies are original.
"""
import re
import struct

TPQ = 24  # ticks per quarter note, like the m4a engine

# ------------------------------------------------------------------ voicegroup
# program number -> (voicegroup file, program number in that file)
VOICES = {
    0: ('intro', 0),     # drum kit
    1: ('intro', 1),     # piano
    9: ('title', 9),     # glockenspiel
    13: ('intro', 13),   # xylophone
    14: ('title', 14),   # tubular bells
    35: ('littleroot', 35),  # fretless bass
    45: ('intro', 45),   # pizzicato strings
    46: ('intro', 46),   # harp
    47: ('intro', 47),   # timpani
    48: ('intro', 48),   # strings
    56: ('intro', 56),   # trumpet
    58: ('intro', 58),   # tuba
    60: ('intro', 60),   # french horn
    73: ('intro', 73),   # flute
    80: ('intro', 80),   # square 2, soft
    81: ('intro', 81),   # square 1
    82: ('title', 82),   # programmable wave
    127: ('intro', 127),  # noise
}

PROGRAM = dict(piano=1, glock=9, xylo=13, bell=14, fretless=35, pizz=45, harp=46, timp=47,
               strings=48, trumpet=56, tuba=58, horn=60, flute=73, sq2=80, sq1=81, wave=82,
               noise=127)


def voicegroup_lines(name):
    lines = [l.rstrip('\n') for l in open('sound/voicegroups/%s.inc' % name)]
    voices = [l for l in lines if l.strip().startswith('voice_') and not l.strip().startswith('voice_group')]
    return voices


def write_voicegroup():
    cache = {}
    filler = '\tvoice_square_1 60, 0, 0, 2, 0, 0, 15, 0'
    out = ['voice_group tourmaline']
    for prog in range(128):
        if prog in VOICES:
            src, sp = VOICES[prog]
            if src not in cache:
                cache[src] = voicegroup_lines(src)
            line = cache[src][sp]
            if line.strip() == filler.strip():
                raise SystemExit('voice %d from %s is empty' % (prog, src))
            out.append(line)
        else:
            out.append(filler)
    open('sound/voicegroups/tourmaline.inc', 'w').write('\n'.join(out) + '\n')


# ------------------------------------------------------------------ MIDI writer
NOTE_RE = re.compile(r'^([A-G])(#|b)?(-?\d)$')
SEMI = dict(C=0, D=2, E=4, F=5, G=7, A=9, B=11)


def midi_note(name):
    m = NOTE_RE.match(name)
    if not m:
        raise ValueError(name)
    n = SEMI[m.group(1)] + {'#': 1, 'b': -1, None: 0}[m.group(2)]
    return 12 * (int(m.group(3)) + 1) + n


class Track:
    def __init__(self, channel, program, volume, pan=64, name=''):
        self.ch = channel
        self.ev = []  # (tick, order, bytes)
        self.name = name
        self.program(0, program)
        self.cc(0, 7, volume)
        self.cc(0, 10, pan)

    def program(self, t, prog):
        self.ev.append((t, 0, bytes([0xC0 | self.ch, PROGRAM.get(prog, prog) if isinstance(prog, str) else prog])))

    def cc(self, t, num, val):
        self.ev.append((t, 1, bytes([0xB0 | self.ch, num, max(0, min(127, int(val)))])))

    def note(self, t, pitch, dur, vel=96):
        if isinstance(pitch, str):
            pitch = midi_note(pitch)
        self.ev.append((t, 3, bytes([0x90 | self.ch, pitch, max(1, min(127, int(vel)))])))
        self.ev.append((t + dur, 2, bytes([0x80 | self.ch, pitch, 0])))

    def line(self, t, text, unit, vel=96, transpose=0, gate=1.0):
        """Play 'C5:2 r:1 D5:1' where numbers count 'unit' ticks. Returns end tick."""
        for tok in text.split():
            n, d = tok.split(':')
            dur = int(float(d) * unit)
            if n != 'r':
                self.note(t, midi_note(n) + transpose, max(1, int(dur * gate)), vel)
            t += dur
        return t

    def ramp(self, t0, t1, v0, v1, num=7, steps=8):
        for i in range(steps + 1):
            self.cc(t0 + (t1 - t0) * i // steps, num, v0 + (v1 - v0) * i / steps)

    def chunk(self, tempo_events=()):
        evs = sorted(list(self.ev) + [(t, -1, e) for t, e in tempo_events], key=lambda e: (e[0], e[1]))
        data = bytearray()
        last = 0
        for t, _, b in evs:
            data += varlen(t - last) + b
            last = t
        data += varlen(0) + b'\xff\x2f\x00'
        return b'MTrk' + struct.pack('>I', len(data)) + bytes(data)


def varlen(v):
    out = [v & 0x7F]
    v >>= 7
    while v:
        out.append(0x80 | (v & 0x7F))
        v >>= 7
    return bytes(reversed(out))


def tempo_ev(t, bpm):
    us = int(60000000 / bpm)
    return (t, b'\xff\x51\x03' + us.to_bytes(3, 'big'))


def timesig_ev(t, num, den_pow):
    return (t, b'\xff\x58\x04' + bytes([num, den_pow, 24, 8]))


def write_midi(path, tracks, tempo_events):
    if len(tracks) > 10:
        raise SystemExit('too many tracks for the BGM player')
    head = b'MThd' + struct.pack('>IHHH', 6, 1, len(tracks), TPQ)
    body = tracks[0].chunk(tempo_events) + b''.join(t.chunk() for t in tracks[1:])
    open(path, 'wb').write(head + body)


# ------------------------------------------------------------------ harmony
CHORDS = {
    'F': ['F', 'A', 'C'], 'Bb': ['Bb', 'D', 'F'], 'Bbm': ['Bb', 'Db', 'F'], 'C': ['C', 'E', 'G'],
    'C7': ['C', 'E', 'G', 'Bb'], 'Dm': ['D', 'F', 'A'], 'G7': ['G', 'B', 'D', 'F'],
    'Gm': ['G', 'Bb', 'D'], 'Gm7': ['G', 'Bb', 'D', 'F'], 'D7': ['D', 'F#', 'A', 'C'],
    'Am': ['A', 'C', 'E'], 'A7': ['A', 'C#', 'E', 'G'], 'F/C': ['F', 'A', 'C'], 'D': ['D', 'F#', 'A'],
    'A': ['A', 'C#', 'E'],
}
BASS = {'F/C': 'C'}


def pc(name):
    return midi_note(name + '4') % 12


def tone(name, near):
    """MIDI note of pitch class 'name' closest to (and not above) 'near'."""
    p = pc(name)
    n = near - ((near - p) % 12)
    return n


def chord_tones(chord, low, count):
    """'count' chord tones stacked upward from just above 'low' (skipping the root first)."""
    names = CHORDS[chord]
    order = names[1:] + names[:1]
    out, cur = [], low
    for i in range(count):
        n = tone(order[i % len(order)], cur + 12)
        while n <= cur:
            n += 12
        out.append(n)
        cur = n
    return out


# ================================================================== TITLE
def compose_title():
    BAR, E = 72, 12  # 3/4 at TPQ 24, eighth note
    # one entry per bar; '|' splits a bar into beats 1-2 and beat 3
    chords = (['F', 'Bb', 'Gm7', 'C7'] +                                      # 1-4 intro
              ['F', 'F', 'Bb', 'F', 'Dm', 'G7', 'C', 'C7'] +                     # 5-12 A
              ['F', 'F', 'Bb', 'Bbm', 'F/C', 'D7', 'Gm7|C7', 'F'] +              # 13-20 A'
              ['Bb', 'C', 'Am', 'Dm', 'Gm', 'C', 'F', 'A7'] +                    # 21-28 B
              ['F', 'F', 'Bb', 'Bbm', 'F/C', 'D7', 'Gm7|C7', 'F'] +              # 29-36 A''
              ['Bb', 'Bbm', 'F', 'F'])                                           # 37-40 coda
    A = ['C5:2 F5:2 A5:2', 'G5:3 F5:1 E5:2', 'D5:2 F5:2 Bb5:2', 'A5:4 G5:1 A5:1',
         'F5:2 A5:2 D6:2', 'C6:3 B5:1 A5:1 G5:1', 'E5:2 G5:2 C6:2', 'Bb5:4 r:2']
    A2 = ['C5:2 F5:2 A5:2', 'G5:3 F5:1 E5:2', 'F5:2 D6:2 Bb5:2', 'Db6:4 C6:1 Bb5:1',
          'A5:2 C6:2 F5:2', 'F#5:3 G5:1 A5:2', 'Bb5:2 A5:1 G5:1 E5:2', 'F5:4 r:2']
    B = ['D5:1 F5:1 Bb5:3 A5:1', 'G5:1 E5:1 C6:3 Bb5:1', 'A5:2 E5:2 C5:2', 'D5:4 F5:2',
         'G5:1 Bb5:1 D6:3 C6:1', 'Bb5:1 G5:1 E5:3 G5:1', 'A5:2 F5:2 C6:2', 'C#6:4 E5:2']
    A3 = A2[:7] + ['F5:6']

    mel = Track(0, 'flute', 104, 64, 'melody')
    glk = Track(1, 'glock', 78, 76, 'glockenspiel')
    bas = Track(2, 'pizz', 112, 60, 'bass')
    st1 = Track(3, 'strings', 60, 44, 'strings 1')
    st2 = Track(4, 'strings', 56, 84, 'strings 2')
    tim = Track(5, 'timp', 96, 64, 'timpani')
    sq1 = Track(6, 'sq1', 46, 40, 'afterbeat 1')
    sq2 = Track(7, 'sq2', 42, 88, 'afterbeat 2')
    wav = Track(8, 'wave', 52, 64, 'arpeggio')
    tracks = [mel, glk, bas, st1, st2, tim, sq1, sq2, wav]

    def bar_t(b):  # b is 1-based
        return (b - 1) * BAR

    def split(c):
        return [(c.split('|')[0], 0, 2), (c.split('|')[1], 2, 1)] if '|' in c else [(c, 0, 3)]

    # --- melody (flute), glockenspiel doubling, horn in the B section
    for i, m in enumerate(A):
        mel.line(bar_t(5 + i), m, E, 96, gate=0.9)
        glk.line(bar_t(5 + i), m, E, 70, 12, gate=0.5)
    for i, m in enumerate(A2):
        mel.line(bar_t(13 + i), m, E, 100, gate=0.9)
    mel.program(bar_t(21), 'horn')
    mel.cc(bar_t(21), 7, 112)
    for i, m in enumerate(B):
        mel.line(bar_t(21 + i), m, E, 100, -12, gate=0.95)
    mel.program(bar_t(29), 'flute')
    mel.cc(bar_t(29), 7, 108)
    for i, m in enumerate(A3):
        mel.line(bar_t(29 + i), m, E, 108, gate=0.9)
        glk.line(bar_t(29 + i), m, E, 74, 12, gate=0.5)

    # --- music box arpeggios: intro, sparkles in A' / B, coda
    def music_box(b, chord, vel=84, top=False):
        root = tone(CHORDS[chord.split('|')[0]][0], 77)  # around F5
        notes = [root] + chord_tones(chord.split('|')[0], root, 3)
        seq = [notes[0], notes[1], notes[2], notes[3], notes[2], notes[1]]
        for k, n in enumerate(seq):
            glk.note(bar_t(b) + k * E, n + (12 if top else 0), E // 2 + 2, vel - (k % 2) * 10)
    for b in range(1, 5):
        music_box(b, chords[b - 1])
    for b in (16, 20, 24, 28):  # little sparkle at phrase ends
        root = tone(CHORDS[split(chords[b - 1])[-1][0]][0], 89)
        for k, n in enumerate([root, root + 7, root + 12]):
            glk.note(bar_t(b) + 3 * E + k * E, n, E // 2, 64)
    for b in range(37, 41):
        music_box(b, chords[b - 1], 80 - (b - 37) * 8, top=(b >= 39))
    glk.note(bar_t(40) + BAR, midi_note('F6'), 3 * TPQ, 70)
    glk.note(bar_t(40) + BAR, midi_note('A6'), 3 * TPQ, 60)

    # --- bass and afterbeats (oom-pah-pah)
    for b in range(1, 41):
        for chord, beat, beats in split(chords[b - 1]):
            t = bar_t(b) + beat * TPQ
            root = BASS.get(chord, CHORDS[chord][0])
            bn = tone(root, midi_note('A2'))
            if b >= 3:
                bas.note(t, bn, TPQ - 4, 100 if b < 29 else 112)
            if b >= 21 and b < 29 and beats == 3:
                bas.note(t + 2 * TPQ, bn + 7, TPQ - 6, 84)
            if b >= 5:
                ct = chord_tones(chord, midi_note('F4') - 1, 2)
                for k in range(beats):
                    if beat == 0 and k == 0:
                        continue  # beat 1 belongs to the bass
                    tb = t + k * TPQ
                    sq1.note(tb, ct[0], TPQ // 2, 72)
                    sq2.note(tb, ct[1], TPQ // 2, 66)
    # coda: bass holds the last chord
    bas.note(bar_t(40) + BAR, midi_note('F2'), 2 * TPQ, 104)

    # --- strings: pads from bar 3, countermelody in A''
    for b in range(3, 41):
        for chord, beat, beats in split(chords[b - 1]):
            t = bar_t(b) + beat * TPQ
            ct = chord_tones(chord, midi_note('C4'), 2)
            st1.note(t, ct[0], beats * TPQ - 2, 74 if b < 29 else 88)
            if b < 29 or b >= 37:
                st2.note(t, ct[1], beats * TPQ - 2, 70)
    st1.ramp(bar_t(3), bar_t(5), 30, 64)
    st1.ramp(bar_t(28), bar_t(29), 64, 84, steps=4)
    st1.ramp(bar_t(37), bar_t(41), 84, 40)
    st2.ramp(bar_t(37), bar_t(41), 56, 30)
    counter = ['A4:6', 'C5:6', 'D5:6', 'Db5:6', 'C5:6', 'D5:3 C5:3', 'Bb4:4 G4:2', 'A4:6']
    st2.cc(bar_t(29), 7, 74)
    for i, m in enumerate(counter):
        st2.line(bar_t(29 + i), m, E, 86, gate=0.98)

    # --- wave arpeggios in A' and A''
    for b in list(range(13, 21)) + list(range(29, 37)):
        for chord, beat, beats in split(chords[b - 1]):
            root = tone(CHORDS[chord][0], midi_note('A3'))
            ns = [root] + chord_tones(chord, root, 2)
            for k in range(beats * 2):
                wav.note(bar_t(b) + beat * TPQ + k * E, ns[k % 3] + 12, E - 3, 80)

    # --- timpani accents in A'' and the ending
    for b in (29, 31, 33, 35):
        tim.note(bar_t(b), tone(CHORDS[split(chords[b - 1])[0][0]][0], midi_note('A2')), TPQ, 100)
    for k in range(12):  # roll into the last chord
        tim.note(bar_t(36) + 2 * TPQ + k * 2, midi_note('C3'), 2, 60 + k * 4)
    tim.note(bar_t(40) + BAR, midi_note('F2'), 2 * TPQ, 112)

    # ritardando in the coda, final chord one bar later
    tempo = [tempo_ev(0, 160), timesig_ev(0, 3, 2)]
    for k, bpm in enumerate((150, 140, 128, 112)):
        tempo.append(tempo_ev(bar_t(37 + k), bpm))
    tempo.append(tempo_ev(bar_t(41), 100))
    write_midi('sound/songs/midi/mus_title.mid', tracks, tempo)


# ================================================================== INTRO
def compose_intro():
    BAR, E, S = 96, 12, 6  # 4/4, eighth, sixteenth
    strl = Track(0, 'strings', 90, 48, 'strings low')
    strh = Track(1, 'strings', 84, 80, 'strings high')
    mel = Track(2, 'horn', 112, 64, 'melody')
    tim = Track(3, 'timp', 110, 64, 'timpani')
    bel = Track(4, 'bell', 96, 70, 'bells')
    sq1 = Track(5, 'sq1', 40, 50, 'ostinato')
    sq2 = Track(6, 'sq2', 34, 78, 'sparkles')
    wav = Track(7, 'wave', 76, 64, 'bass')
    noi = Track(8, 'noise', 40, 64, 'noise')
    tracks = [strl, strh, mel, tim, bel, sq1, sq2, wav, noi]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    # chords per half bar
    halves = {1: ('Dm', 'Dm'), 2: ('Dm', 'Dm'), 3: ('Dm', 'Dm'), 4: ('Gm', 'Gm'), 5: ('Dm', 'Dm'),
              6: ('Bb', 'Bb'), 7: ('Bb', 'C'), 8: ('Gm', 'A'), 9: ('Bb', 'C'), 10: ('Dm', 'Dm'),
              11: ('Dm', 'Dm'), 12: ('D', 'D')}

    # --- strings
    strl.ramp(0, bt(3), 30, 96, steps=12)
    strl.note(bt(1), midi_note('D3'), 2 * BAR - 2, 90)
    strh.ramp(0, bt(3), 20, 80, steps=12)
    strh.note(bt(1), midi_note('A3'), 2 * BAR - 2, 80)
    low = {3: ['D3:8'], 4: ['D3:8'], 5: ['D3:8'], 6: ['Bb2:8'], 7: ['Bb2:4', 'C3:4'],
           8: ['G2:4', 'A2:4'], 9: ['Bb2:4', 'C3:4'], 10: ['D3:8']}
    high = {3: ['F4:8'], 4: ['G4:8'], 5: ['A4:8'], 6: ['F4:8'], 7: ['F4:4', 'E4:4'],
            8: ['D4:4', 'C#4:4'], 9: ['F4:4', 'G4:4'], 10: ['A4:8']}
    for b, l in low.items():
        strl.line(bt(b), ' '.join(l), E, 96, gate=0.98)
    for b, l in high.items():
        strh.line(bt(b), ' '.join(l), E, 92, gate=0.98)
    for k in range(3):  # stabs in bar 11 (screen flashes)
        strl.note(bt(11, k), midi_note('D3'), E, 120)
        strh.note(bt(11, k), midi_note('A4'), E, 116)
    strl.note(bt(12), midi_note('D3'), BAR + 2 * TPQ, 104)
    strh.note(bt(12), midi_note('F#4'), BAR + 2 * TPQ, 104)
    strl.ramp(bt(12, 1), bt(13, 2), 96, 20)
    strh.ramp(bt(12, 1), bt(13, 2), 92, 20)

    # --- melody: horn, then trumpet for the climax
    mel.line(bt(3), 'D4:4 A4:2 Bb4:2', E, 92, gate=0.95)
    mel.line(bt(4), 'A4:8', E, 88, gate=0.95)
    mel.line(bt(5), 'F4:3 E4:1 D4:2 C4:2', E, 100, gate=0.95)
    mel.line(bt(6), 'D4:8', E, 96, gate=0.95)
    mel.program(bt(7), 'trumpet')
    mel.cc(bt(7), 7, 104)
    mel.line(bt(7), 'D5:3 E5:1 F5:4', E, 104, gate=0.92)
    mel.line(bt(8), 'G5:2 F5:2 E5:2 C#5:2', E, 108, gate=0.92)
    mel.line(bt(9), 'D5:2 F5:2 E5:2 G5:2', E, 112, gate=0.92)
    mel.line(bt(10), 'A5:4 Bb5:2 A5:2', E, 120, gate=0.95)
    mel.line(bt(11), 'D5:1 r:1 D5:1 r:1 D5:1 r:3', E, 124)
    mel.line(bt(12), 'F#5:12', E, 118)
    mel.ramp(bt(12, 2), bt(13, 2), 104, 30)

    # --- timpani
    for k in range(16):  # rumble under bar 2
        tim.note(bt(2) + k * S, midi_note('D2'), S, 40 + k * 3)
    tim.note(bt(5), midi_note('D2'), TPQ, 100)
    for k in range(4):
        tim.note(bt(6, 3) + k * S, midi_note('D2'), S, 70 + k * 8)
    for b, n in ((7, 'D2'), (8, 'A2'), (9, 'D2')):
        tim.note(bt(b), midi_note(n), TPQ, 104)
        tim.note(bt(b, 2), midi_note(n), TPQ, 92)
    for k in range(4):
        tim.note(bt(8, 3) + k * S, midi_note('A2'), S, 80 + k * 8)
    tim.note(bt(10), midi_note('D2'), TPQ, 112)
    for k in range(8):
        tim.note(bt(10, 2) + k * S, midi_note('D2'), S, 70 + k * 6)
    for k in range(3):
        tim.note(bt(11, k), midi_note('D2'), E, 124)
    for k in range(16):
        tim.note(bt(12) + k * S, midi_note('D2'), S, 110 - k * 4)
    tim.note(bt(13), midi_note('D2'), 2 * TPQ, 70)

    # --- bells: toll, the falling tourmaline (glockenspiel run), sparkles
    bel.note(bt(1), midi_note('D5'), 2 * TPQ, 100)
    bel.note(bt(2), midi_note('A4'), 2 * TPQ, 96)
    bel.program(bt(3), 'glock')
    run = ['D7', 'C7', 'A6', 'G6', 'F6', 'E6', 'D6', 'C6', 'A5', 'G5', 'F5', 'E5', 'D5']
    for k, n in enumerate(run):
        bel.note(bt(3) + k * 4, midi_note(n), 4, 110 - k * 3)
    for b, n in ((5, 'A6'), (5.5, 'F6'), (6, 'D7'), (6.5, 'A6'), (8, 'C#7'), (8.75, 'E7')):
        bel.note(bt(int(b), (b % 1) * 4 + 3), midi_note(n), E, 72)
    bel.program(bt(10), 'bell')
    bel.note(bt(10), midi_note('D5'), 2 * TPQ, 112)
    bel.note(bt(12), midi_note('D5'), 4 * TPQ, 116)
    bel.note(bt(12, 2), midi_note('A5'), 4 * TPQ, 100)

    # --- square ostinato (bars 5-11) and sparkles
    for b in range(5, 12):
        for h in range(2):
            ch = halves[b][h]
            root = tone(CHORDS[ch][0], midi_note('D4'))
            third, fifth = chord_tones(ch, root, 2)
            pat = [root, root, third, root] if b < 11 else [root, root, root, root]
            for k, n in enumerate(pat):
                if b == 11 and h == 1:
                    break
                sq1.note(bt(b, h * 2) + k * E, n, E - 3, 80 if k == 0 else 66)
            if b < 11:
                sq1.note(bt(b, h * 2) + 2 * E, fifth, E - 3, 70)
    sq1.ramp(bt(5), bt(7), 28, 52)
    for b, beat, n in ((1, 2, 'A6'), (1, 3.5, 'E6'), (2, 1, 'D7'), (2, 2.5, 'A6'), (2, 3.5, 'F6'),
                       (3, 3, 'A6'), (4, 1, 'D7'), (4, 3, 'G6')):
        sq2.note(bt(b, beat), midi_note(n), E, 70)
    for b in (9, 10):
        for h in range(2):
            ch = halves[b][h]
            root = tone(CHORDS[ch][0], midi_note('D5'))
            ns = [root] + chord_tones(ch, root, 2)
            for k in range(8):
                sq2.note(bt(b, h * 2) + k * S, ns[k % 3] + (12 if k >= 4 else 0), S - 1, 70)

    # --- wave bass
    for b in range(1, 5):
        wav.note(bt(b), midi_note('D2') if b != 4 else midi_note('G2'), BAR - 4, 90)
    for b in range(5, 11):
        for h in range(2):
            ch = halves[b][h]
            n = tone(CHORDS[ch][0], midi_note('D3'))
            wav.note(bt(b, h * 2), n, 2 * TPQ - 4, 96)
    for k in range(3):
        wav.note(bt(11, k), midi_note('D2'), E, 110)
    wav.note(bt(12), midi_note('D2'), BAR + 2 * TPQ, 100)

    # --- noise: rolls, crashes, hits
    for k in range(4):
        noi.note(bt(6, 3) + k * S, 76, S - 1, 60 + k * 10)
    for k in range(8):
        noi.note(bt(8, 2) + k * S, 76, S - 1, 50 + k * 8)
    noi.note(bt(9), 60, BAR, 100)
    for k in range(3):
        noi.note(bt(11, k), 70, E, 110)
    noi.note(bt(12), 60, BAR + 2 * TPQ, 110)

    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_intro.mid', tracks, tempo)


if __name__ == '__main__':
    write_voicegroup()
    compose_title()
    compose_intro()
    print('music written')
