"""Compose the Tourmaline title and intro themes as MIDI files for mid2agb.

Run from the repository root:  python3 dev_scripts/tourmaline/make_music.py

Writes:
  sound/voicegroups/tourmaline.inc      instruments used by both songs
  sound/songs/midi/mus_title.mid        title theme: playful waltz in F major
  sound/songs/midi/mus_intro.mid        intro theme: the story of Eternatus, Zacian and Zamazenta
  sound/songs/midi/mus_tourmaline_prof.mid  the professor's theme in the Birch speech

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
# The intro tells a story in 46 bars of 4/4 at 120 BPM (one bar = 2 seconds = 120 frames).
# src/tourmaline_intro.c uses the same bar numbers:
#   1-4   night, a star falls (glockenspiel run in bar 3)
#   5-8   the crystal theme (flute): the TOURMALINE
#   9-10  a shadow wakes
#   11-14 Eternatus rises (low horn motif)
#   15    three hits, 16-18 the Darkest Day
#   19-20 fanfare: Zacian, then Zamazenta
#   21-29 battle (hits on 23.1, 23.3, 27.1, 28.1, counter 29.1)
#   30-32 the heroes falter, the crystal theme returns
#   33-34 transformation into the Crowned forms
#   35-36 the final strike
#   37-40 epilogue in D major, 41-44 ages pass, the shadow stirs, 45-46 ending
CHORDS.update({'Bm': ['B', 'D', 'F#'], 'G': ['G', 'B', 'D'], 'Eb': ['Eb', 'G', 'Bb'],
               'Bb/D': ['Bb', 'D', 'F'], 'A/C#': ['A', 'C#', 'E'], 'Asus': ['A', 'D', 'E']})


def compose_intro():
    BAR, E, S = 96, 12, 6  # 4/4, eighth, sixteenth
    strl = Track(0, 'strings', 88, 48, 'strings low')
    strh = Track(1, 'strings', 80, 80, 'strings high')
    mel = Track(2, 'flute', 108, 64, 'melody')
    tim = Track(3, 'timp', 110, 64, 'timpani')
    bel = Track(4, 'bell', 92, 70, 'bells / harp')
    sq1 = Track(5, 'sq1', 40, 50, 'ostinato')
    sq2 = Track(6, 'sq2', 32, 78, 'sparkles')
    wav = Track(7, 'wave', 72, 64, 'bass')
    noi = Track(8, 'noise', 40, 64, 'noise')
    hrn = Track(9, 'horn', 96, 56, 'horn')
    tracks = [strl, strh, mel, tim, bel, sq1, sq2, wav, noi, hrn]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    # chords per half bar
    H = {}
    def ch(b, c1, c2=None):
        H[b] = (c1, c2 or c1)
    for b in (1, 2, 3, 4):
        ch(b, 'Dm')
    ch(5, 'F'); ch(6, 'Dm'); ch(7, 'Bb'); ch(8, 'C', 'A7')
    ch(9, 'Dm'); ch(10, 'Bb', 'A')
    ch(11, 'Dm'); ch(12, 'Bb', 'A'); ch(13, 'Dm'); ch(14, 'Bbm', 'A7'); ch(15, 'Dm')
    ch(16, 'Dm'); ch(17, 'Bb', 'Gm'); ch(18, 'A')
    ch(19, 'D'); ch(20, 'G', 'C')
    ch(21, 'Dm'); ch(22, 'Bb', 'C'); ch(23, 'Dm'); ch(24, 'Gm', 'A'); ch(25, 'Dm'); ch(26, 'Bb', 'C')
    ch(27, 'Gm', 'A'); ch(28, 'Bb', 'A'); ch(29, 'Dm')
    ch(30, 'Dm'); ch(31, 'F'); ch(32, 'Bb', 'C')
    ch(33, 'A'); ch(34, 'D', 'G')
    ch(35, 'D'); ch(36, 'D')
    ch(37, 'D'); ch(38, 'Bm'); ch(39, 'G'); ch(40, 'A')
    ch(41, 'Dm'); ch(42, 'Bb', 'A'); ch(43, 'Dm'); ch(44, 'Bb', 'A'); ch(45, 'Dm'); ch(46, 'Dm')

    def root(c, near):
        return tone(CHORDS[c][0], near)

    # ---------------------------------------------------------------- strings: pads everywhere
    def pad(b, vel_l=84, vel_h=80, low='D3', high='F4'):
        for h in range(2):
            c = H[b][h]
            if h == 1 and H[b][1] == H[b][0]:
                continue
            dur = (2 if H[b][1] != H[b][0] else 4) * TPQ - 2
            strl.note(bt(b, h * 2), root(c, midi_note(low) + 5), dur, vel_l)
            strh.note(bt(b, h * 2), chord_tones(c, midi_note(high) - 4, 1)[0], dur, vel_h)
    for b in list(range(1, 15)) + [16, 17, 18] + list(range(30, 33)) + list(range(37, 45)):
        pad(b)
    strl.ramp(0, bt(3), 24, 80, steps=12)
    strh.ramp(0, bt(3), 16, 72, steps=12)
    # tremolo for the Darkest Day
    for b in (16, 17, 18):
        for k in range(16):
            strl.note(bt(b) + k * S, root(H[b][k // 8], midi_note('A2') + 1), S - 1, 70 + (b - 16) * 10 + (k % 4 == 0) * 10)
    for k in range(3):  # the three hits (screen flashes)
        strl.note(bt(15, k), midi_note('D3'), E, 124)
        strh.note(bt(15, k), midi_note('A4'), E, 120)
    strl.note(bt(15, 3), midi_note('D3'), TPQ, 90)
    # battle: rhythmic stabs
    for b in range(19, 30):
        for h in range(2):
            c = H[b][h]
            for k, (beat, vel) in enumerate(((0, 110), (0.75, 92), (1.5, 100))):
                strl.note(bt(b, h * 2 + beat), root(c, midi_note('A3')), E - 2, vel)
                strh.note(bt(b, h * 2 + beat), chord_tones(c, midi_note('E4'), 1)[0], E - 2, vel - 6)
    strl.note(bt(29), midi_note('D2') + 12, BAR - 4, 124)
    strh.note(bt(29), midi_note('Eb4'), BAR - 4, 120)   # Eternatus' counter: a clash
    strl.ramp(bt(30), bt(33), 60, 100, steps=12)
    strh.ramp(bt(30), bt(33), 50, 96, steps=12)
    # transformation: rising line, then the full chord
    rise = ['A3', 'B3', 'C#4', 'D4', 'E4', 'F#4', 'G4', 'G#4']
    for k, n in enumerate(rise):
        strh.note(bt(33) + k * E, midi_note(n), E, 90 + k * 4)
        strl.note(bt(33) + k * E, midi_note(n) - 12, E, 90 + k * 4)
    for h, c in enumerate(H[34]):
        strl.note(bt(34, h * 2), root(c, midi_note('D3') + 5), 2 * TPQ - 2, 112)
        strh.note(bt(34, h * 2), chord_tones(c, midi_note('F#4') - 4, 1)[0], 2 * TPQ - 2, 112)
    strl.note(bt(35, 1), midi_note('D3'), 7 * TPQ, 124)
    strh.note(bt(35, 1), midi_note('F#4'), 7 * TPQ, 120)
    strl.ramp(bt(35, 2), bt(37), 110, 40, steps=12)
    strh.ramp(bt(35, 2), bt(37), 104, 36, steps=12)
    strl.cc(bt(37), 7, 70); strh.cc(bt(37), 7, 64)
    strl.ramp(bt(41), bt(43), 70, 90); strh.ramp(bt(41), bt(43), 64, 84)
    strl.note(bt(45), midi_note('D3'), BAR + 3 * TPQ, 100)
    strh.note(bt(45), midi_note('A4'), BAR + 3 * TPQ, 96)
    strl.ramp(bt(45, 2), bt(47), 90, 10); strh.ramp(bt(45, 2), bt(47), 84, 10)

    # ---------------------------------------------------------------- melody track: flute / trumpet
    crystal = ['A5:3 G5:1 F5:2 C5:2', 'D5:3 E5:1 F5:2 A5:2', 'Bb5:3 A5:1 G5:2 F5:2', 'E5:4 G5:2 C#5:2']
    for i, m in enumerate(crystal):
        mel.line(bt(5 + i), m, E, 92 + i * 4, gate=0.95)
    mel.line(bt(9), 'D5:8', E, 84, gate=0.9)
    mel.ramp(bt(9), bt(10), 100, 40)
    mel.cc(bt(18), 7, 110)
    mel.program(bt(18), 'trumpet')
    mel.line(bt(19), 'A4:1 D5:1 F#5:3 E5:1 D5:2', E, 112, gate=0.92)
    mel.line(bt(20), 'B4:1 D5:1 G5:3 F#5:1 E5:1 C5:1', E, 112, gate=0.92)
    battle = ['D5:2 r:1 D5:1 F5:2 A5:2', 'Bb5:3 A5:1 G5:2 E5:2', 'F5:1 r:1 F5:1 r:1 A5:2 D6:2',
              'C6:2 Bb5:2 A5:2 C#5:2', 'D5:2 r:1 D5:1 F5:2 A5:2', 'Bb5:3 C6:1 D6:2 E6:2',
              'F6:3 E6:1 D6:2 C#6:2', 'D6:2 C6:2 Bb5:2 A5:2', 'D5:1 r:7']
    for i, m in enumerate(battle):
        mel.line(bt(21 + i), m, E, 112 + (i >= 4) * 6, gate=0.9)
    mel.program(bt(30), 'flute')
    mel.cc(bt(30), 7, 100)
    mel.line(bt(30), 'F5:4 E5:2 D5:2', E, 76, gate=0.95)
    mel.line(bt(31), crystal[0], E, 92, gate=0.95)
    mel.line(bt(32), 'D5:3 E5:1 F5:2 G5:2', E, 104, gate=0.95)
    mel.program(bt(33), 'trumpet')
    mel.cc(bt(33), 7, 118)
    mel.line(bt(33, 2), 'A4:1 C#5:1 E5:1 G5:1', E, 108)
    mel.line(bt(34), 'D5:2 F#5:2 A5:3 G5:1', E, 124, gate=0.94)
    mel.line(bt(35), 'A5:1 B5:1 D6:6', E, 127, gate=0.96)
    mel.ramp(bt(35, 2), bt(37), 118, 40, steps=10)
    mel.program(bt(37), 'flute')
    mel.cc(bt(37), 7, 96)
    epilogue = ['F#5:3 E5:1 D5:2 A4:2', 'B4:3 C#5:1 D5:2 F#5:2', 'G5:3 F#5:1 E5:2 D5:2', 'C#5:4 E5:2 A4:2']
    for i, m in enumerate(epilogue):
        mel.line(bt(37 + i), m, E, 88, gate=0.95)
    mel.line(bt(41), 'D5:8', E, 70, gate=0.9)
    mel.ramp(bt(41), bt(42), 96, 40)

    # ---------------------------------------------------------------- horn: Eternatus motif, fanfare, battle counterline
    ominous = ['D4:4 F4:2 E4:2', 'Bb3:6 A3:2', 'D4:4 F4:2 G4:2', 'Ab4:4 G4:2 C#4:2']
    for i, m in enumerate(ominous):
        hrn.line(bt(11 + i), m, E, 96 + i * 6, -12 if i < 2 else 0, gate=0.96)
    hrn.line(bt(15), 'D3:1 r:1 D3:1 r:1 D3:1 r:3', E, 124)
    hrn.line(bt(19), 'F#4:1 A4:1 D5:3 C#5:1 A4:2', E, 104, gate=0.92)
    hrn.line(bt(20), 'G4:1 B4:1 D5:3 D5:1 C5:1 A4:1', E, 104, gate=0.92)
    counter = ['A3:8', 'Bb3:4 C4:4', 'A3:8', 'Bb3:4 A3:4', 'D4:8', 'F4:4 G4:4', 'Bb4:4 A4:4', 'F4:4 E4:4', 'D4:1 r:7']
    for i, m in enumerate(counter):
        hrn.line(bt(21 + i), m, E, 100, gate=0.97)
    hrn.line(bt(34), 'A4:2 D5:2 F#5:3 E5:1', E, 112, -12, gate=0.94)
    hrn.line(bt(35), 'F#4:2 A4:6', E, 118)
    hrn.ramp(bt(35, 2), bt(37), 112, 30, steps=10)
    hrn.cc(bt(43), 7, 80)
    hrn.line(bt(43), 'D4:4 F4:2 E4:2', E, 84, -12, gate=0.96)
    hrn.line(bt(44), 'Bb3:6 A3:2', E, 80, -12, gate=0.96)

    # ---------------------------------------------------------------- timpani
    for k in range(16):
        tim.note(bt(2) + k * S, midi_note('D2'), S, 34 + k * 3)
    for b in (9, 10):
        for k in range(16):
            tim.note(bt(b) + k * S, midi_note('D2'), S, 40 + (b - 9) * 20 + k * 2)
    tim.note(bt(11), midi_note('D2'), TPQ, 100)
    tim.note(bt(13), midi_note('D2'), TPQ, 104)
    for b, n in ((12, 'A2'), (14, 'A2')):
        tim.note(bt(b, 2), midi_note(n), TPQ, 96)
        for k in range(4):
            tim.note(bt(b, 3) + k * S, midi_note(n), S, 70 + k * 10)
    for k in range(3):
        tim.note(bt(15, k), midi_note('D2'), E, 124)
    for k in range(32):  # roll into the heroes
        tim.note(bt(17) + k * S * 2 + (k >= 16) * 0, midi_note('A2'), S, 40 + k * 2)
    for k in range(16):
        tim.note(bt(18) + k * S, midi_note('A2'), S, 80 + k * 2)
    for b in (19, 20):
        tim.note(bt(b), midi_note('D2'), TPQ, 112)
        tim.note(bt(b, 2.5), midi_note('A2'), E, 100)
    for b in range(21, 29):
        tim.note(bt(b), root(H[b][0], midi_note('D2') + 6), E, 96)
        tim.note(bt(b, 2), root(H[b][1], midi_note('D2') + 6), E, 90)
    for b, beat in ((23, 0), (23, 2), (27, 0), (28, 0)):  # hits
        tim.note(bt(b, beat), midi_note('D2'), TPQ, 127)
    tim.note(bt(29), midi_note('D2'), 2 * TPQ, 127)
    for k in range(16):
        tim.note(bt(32) + k * S * 2, midi_note('A2'), S, 50 + k * 4)
    tim.note(bt(33, 2), midi_note('A2'), TPQ, 124)
    tim.note(bt(34), midi_note('D2'), TPQ, 124)
    tim.note(bt(34, 2), midi_note('G2'), TPQ, 112)
    for k in range(4):
        tim.note(bt(35) + k * S, midi_note('A2'), S, 100 + k * 6)
    tim.note(bt(35, 1), midi_note('D2'), 3 * TPQ, 127)
    for b in (43, 44):  # heartbeat
        for beat in (0, 0.5, 2, 2.5):
            tim.note(bt(b, beat), midi_note('D2'), E, 70 if beat % 2 == 0 else 54)
    tim.note(bt(45), midi_note('D2'), 2 * TPQ, 100)

    # ---------------------------------------------------------------- bells, glockenspiel and harp
    bel.note(bt(1), midi_note('D5'), 2 * TPQ, 100)
    bel.note(bt(2), midi_note('A4'), 2 * TPQ, 96)
    bel.program(bt(3), 'glock')
    run = ['D7', 'C7', 'A6', 'G6', 'F6', 'E6', 'D6', 'C6', 'A5', 'G5', 'F5', 'E5', 'D5']
    for k, n in enumerate(run):
        bel.note(bt(3) + k * 4, midi_note(n), 4, 110 - k * 3)
    bel.program(bt(5), 'harp')

    def harp(b, vel=76, octave=0):
        for h in range(2):
            c = H[b][h]
            r = root(c, midi_note('D4')) + octave
            ns = [r] + chord_tones(c, r, 3)
            for k in range(4):
                bel.note(bt(b, h * 2) + k * E, ns[k], E + 6, vel - k * 4)
    for b in range(5, 9):
        harp(b)
    bel.program(bt(9), 'bell')
    bel.note(bt(9), midi_note('D4'), 4 * TPQ, 90)
    bel.note(bt(13), midi_note('D4'), 4 * TPQ, 96)
    bel.program(bt(30), 'harp')
    for b in (31, 32):
        harp(b, 80)
    bel.program(bt(33), 'glock')
    for k in range(16):  # glissando up: the crystal answers
        n = [midi_note(x) for x in ('A5', 'C#6', 'E6', 'A6')][k % 4] + (k // 4) * 12 - 12
        bel.note(bt(33) + k * 3, n, 4, 80 + k * 2)
    bel.note(bt(33, 2), midi_note('A6'), TPQ, 110)
    bel.program(bt(35), 'bell')
    bel.note(bt(35, 1), midi_note('D5'), 6 * TPQ, 120)
    bel.program(bt(37), 'harp')
    for b in range(37, 41):
        harp(b, 74)
    bel.program(bt(41), 'bell')
    bel.note(bt(41), midi_note('D4'), 4 * TPQ, 84)
    bel.note(bt(43), midi_note('D4'), 4 * TPQ, 80)
    bel.note(bt(45), midi_note('D5'), 6 * TPQ, 112)
    bel.note(bt(45), midi_note('A4'), 6 * TPQ, 92)

    # ---------------------------------------------------------------- squares: ostinato and sparkles
    def ostinato(b, vel=76, sixteenths=False):
        for h in range(2):
            c = H[b][h]
            r = root(c, midi_note('D4'))
            third, fifth = chord_tones(c, r, 2)
            if sixteenths:
                pat = [r, r + 12, fifth, r + 12, r, r + 12, third, r + 12]
                for k, n in enumerate(pat):
                    sq1.note(bt(b, h * 2) + k * S, n, S - 1, vel if k % 2 == 0 else vel - 14)
            else:
                for k, n in enumerate([r, r, fifth, r]):
                    sq1.note(bt(b, h * 2) + k * E, n, E - 3, vel if k == 0 else vel - 12)
    for b in range(11, 15):
        ostinato(b, 70)
    sq1.ramp(bt(11), bt(13), 24, 48)
    for b in range(21, 29):
        ostinato(b, 82, sixteenths=True)
    sq1.cc(bt(21), 7, 50)
    for b in (43, 44):
        ostinato(b, 60)
    sq1.cc(bt(43), 7, 30)
    sparkle = ((1, 2, 'A6'), (1, 3.5, 'E6'), (2, 1, 'D7'), (2, 2.5, 'A6'), (2, 3.5, 'F6'), (4, 1, 'D7'), (4, 3, 'G6'),
               (6, 3, 'A6'), (8, 1, 'C#7'), (37, 3, 'A6'), (38, 3, 'F#6'), (39, 3, 'B6'), (40, 3, 'C#7'))
    for b, beat, n in sparkle:
        sq2.note(bt(b, beat), midi_note(n), E, 70)
    for b in (31, 32):
        for h in range(2):
            c = H[b][h]
            r = root(c, midi_note('D5'))
            ns = [r] + chord_tones(c, r, 2)
            for k in range(8):
                sq2.note(bt(b, h * 2) + k * S, ns[k % 3] + (12 if k >= 4 else 0), S - 1, 64 + (b - 31) * 10)

    # ---------------------------------------------------------------- wave bass
    for b in range(1, 11):
        for h in range(2):
            if h == 1 and H[b][1] == H[b][0]:
                continue
            wav.note(bt(b, h * 2), root(H[b][h], midi_note('D2') + 5),
                     (2 if H[b][1] != H[b][0] else 4) * TPQ - 4, 84)
    for b in list(range(11, 15)) + [16, 17, 18, 41, 42, 43, 44]:
        for h in range(2):
            n = root(H[b][h], midi_note('D3'))
            wav.note(bt(b, h * 2), n, TPQ - 4, 96)
            wav.note(bt(b, h * 2 + 1), n, TPQ - 4, 80)
    for k in range(3):
        wav.note(bt(15, k), midi_note('D2'), E, 110)
    for b in range(19, 29):
        for h in range(2):
            n = root(H[b][h], midi_note('D3'))
            for k in range(4):
                wav.note(bt(b, h * 2) + k * E, n - (12 if k % 2 == 0 else 0), E - 2, 100)
    wav.note(bt(29), midi_note('D2'), BAR - 4, 110)
    for b in range(30, 33):
        for h in range(2):
            wav.note(bt(b, h * 2), root(H[b][h], midi_note('D3')), 2 * TPQ - 4, 88)
    wav.note(bt(33), midi_note('A2'), 4 * TPQ - 4, 100)
    for h, c in enumerate(H[34]):
        wav.note(bt(34, h * 2), root(c, midi_note('D3')), 2 * TPQ - 4, 104)
    wav.note(bt(35, 1), midi_note('D2'), 7 * TPQ, 110)
    for b in range(37, 41):
        wav.note(bt(b), root(H[b][0], midi_note('D3')), 4 * TPQ - 4, 84)
    wav.note(bt(45), midi_note('D2'), 6 * TPQ, 96)

    # ---------------------------------------------------------------- noise: rolls and crashes
    for k in range(4):
        noi.note(bt(14, 3) + k * S, 76, S - 1, 60 + k * 10)
    for k in range(3):
        noi.note(bt(15, k), 70, E, 110)
    for k in range(16):
        noi.note(bt(18, 2) + k * 3, 76, 2, 40 + k * 4)
    noi.note(bt(19), 60, BAR, 100)
    for b in range(21, 29):
        for k in range(8):
            noi.note(bt(b) + k * E, 84 if k % 2 else 76, 3, 56 if k % 2 else 40)
    for b, beat in ((23, 0), (23, 2), (27, 0), (28, 0), (29, 0)):
        noi.note(bt(b, beat), 60, TPQ * 2, 116)
    noi.note(bt(33, 2), 60, BAR, 116)
    noi.note(bt(35, 1), 60, 2 * BAR, 124)

    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_intro.mid', tracks, tempo)


# ================================================================== PROFESSOR
# The professor's theme in the Birch speech: an elegant, warm piece in G major
# (piano arpeggios, flute melody, strings in the B part). Loops after a 2-bar intro.
CHORDS.update({'Em': ['E', 'G', 'B'], 'C': ['C', 'E', 'G'], 'D7': ['D', 'F#', 'A', 'C'],
               'Cmaj7': ['C', 'E', 'G', 'B'], 'Am7': ['A', 'C', 'E', 'G']})


def compose_prof():
    BAR, E = 96, 12
    intro = ['G', 'D7']
    A = ['G', 'Bm', 'C', 'D', 'G', 'Em', 'Am', 'D7']
    A2 = ['G', 'Bm', 'C', 'D', 'G', 'Em', 'D7', 'G']
    B = ['Cmaj7', 'D', 'Bm', 'Em', 'Am7', 'D', 'G', 'D7']
    chords = intro + A + A2 + B
    melA = ['D5:2 G5:2 B5:3 A5:1', 'F#5:2 D5:2 B4:4', 'E5:2 G5:2 C6:3 B5:1', 'A5:6 r:2',
            'B5:2 A5:1 G5:1 D5:2 G5:2', 'B5:3 C6:1 B5:2 G5:2', 'A5:2 C6:2 E5:2 F#5:2', 'G5:2 A5:2 F#5:4']
    melA2 = melA[:6] + ['A5:2 C6:2 B5:2 A5:2', 'G5:6 r:2']
    melB = ['E5:3 D5:1 C5:2 G4:2', 'F#4:2 A4:2 D5:4', 'D5:3 C#5:1 B4:2 F#4:2', 'G4:2 B4:2 E5:4',
            'C5:3 B4:1 A4:2 E5:2', 'D5:2 F#5:2 A5:4', 'G5:3 F#5:1 E5:2 D5:2', 'C5:2 B4:2 A4:2 F#4:2']

    mel = Track(0, 'flute', 100, 64, 'melody')
    pno = Track(1, 'piano', 84, 56, 'piano')
    bas = Track(2, 'pizz', 108, 64, 'bass')
    pad = Track(3, 'strings', 58, 40, 'pad')
    stm = Track(4, 'strings', 92, 80, 'string melody')
    hrp = Track(5, 'harp', 70, 90, 'harp')
    sq1 = Track(6, 'sq1', 34, 36, 'echo')
    wav = Track(7, 'wave', 40, 64, 'bass doubling')
    tracks = [mel, pno, bas, pad, stm, hrp, sq1, wav]

    def bt(b):
        return (b - 1) * BAR

    # melody: flute in A and A2, strings in B (the flute answers softly an octave up)
    for i, m in enumerate(melA):
        mel.line(bt(3 + i), m, E, 96, gate=0.92)
    for i, m in enumerate(melA2):
        mel.line(bt(11 + i), m, E, 100, gate=0.92)
        sq1.line(bt(11 + i) + E, m, E, 60, gate=0.5)  # little echo, one eighth late
    for i, m in enumerate(melB):
        stm.line(bt(19 + i), m, E, 100, gate=0.98)
    for i in (1, 3, 5, 7):
        mel.line(bt(19 + i) + 4 * E, ['', 'A5:1 B5:1 C6:2', '', 'F#5:1 G5:1 B5:2', '', 'E6:1 F#6:1 A6:2', '', 'D6:2 C6:2'][i], E, 64)

    for b, chord in enumerate(chords, start=1):
        t = bt(b)
        root = tone(CHORDS[chord][0], midi_note('B2'))
        ct = chord_tones(chord, midi_note('G3'), 3)
        # piano: flowing broken chords
        seq = [root + 12, ct[0], ct[1], ct[0], ct[2], ct[0], ct[1], ct[0]]
        for k, n in enumerate(seq):
            pno.note(t + k * E, n, E - 1, 80 if k % 2 == 0 else 66)
        # bass: half notes in A, walking quarters in B
        fifth = tone(CHORDS[chord][2], root + 11)
        if b <= 18:
            bas.note(t, root, 2 * TPQ - 4, 100)
            bas.note(t + 2 * TPQ, fifth if fifth > root else fifth + 12, 2 * TPQ - 4, 90)
        else:
            third = tone(CHORDS[chord][1], root + 11)
            for k, n in enumerate([root, third if third > root else third + 12, fifth if fifth > root else fifth + 12, root + 12]):
                bas.note(t + k * TPQ, n, TPQ - 3, 96 - k * 4)
        wav.note(t, root - 12 if root - 12 >= 36 else root, BAR - 6, 70)
        # strings pad from bar 3
        if b >= 3:
            p = chord_tones(chord, midi_note('B3'), 2)
            pad.note(t, p[0], BAR - 2, 70)
            pad.note(t, p[1], BAR - 2, 64)
        # harp sweeps at the start of each phrase
        if b in (3, 11, 19, 23):
            for k, n in enumerate(chord_tones(chord, midi_note('G4'), 6)):
                hrp.note(t + k * 4, n, 3 * TPQ, 70 - k * 4)
    pad.ramp(bt(3), bt(4), 30, 58, steps=4)
    pad.ramp(bt(18), bt(19), 58, 72, steps=4)
    pad.ramp(bt(26), bt(27), 72, 58, steps=4)

    tempo = [tempo_ev(0, 112), timesig_ev(0, 4, 2),
             (bt(3), b'\xff\x06\x01['), (bt(27), b'\xff\x06\x01]')]
    write_midi('sound/songs/midi/mus_tourmaline_prof.mid', tracks, tempo)


if __name__ == '__main__':
    write_voicegroup()
    compose_title()
    compose_intro()
    compose_prof()
    print('music written')
