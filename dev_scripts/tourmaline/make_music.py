"""Compose the Tourmaline title and intro themes as MIDI files for mid2agb.

Run from the repository root:  python3 dev_scripts/tourmaline/make_music.py

Writes:
  sound/voicegroups/tourmaline.inc      instruments used by both songs
  sound/songs/midi/mus_title.mid        title theme: playful waltz in F major
  sound/songs/midi/mus_intro.mid        intro theme: the story of Eternatus, Calyrex, Zacian and Zamazenta
  sound/songs/midi/mus_tm_intro_cute.mid  the short intro once a save file exists
  sound/songs/midi/mus_tourmaline_prof.mid  the professor's theme in the Birch speech: a bright march
  sound/songs/midi/mus_tm_vs_*.mid      the battle themes (trainer, ace, wild, raid, gym leader,
                                        Elite Four, Champion, rival, legendary, mythical, Eternatus,
                                        Zacian and Zamazenta, Team Licht, Team Eternity,
                                        Team Magma/Aqua, their leaders, Frontier Brains,
                                        shiny wild Pokémon, double battles)

Limits of the GBA sound engine this is written for: at most 10 tracks per song
and 8 sampled voices at once (src/m4a.c) (plus 2 square, 1 wave and 1 noise channel).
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
    52: ('b_pyramid_top', 53),  # choir
    68: ('rg_credits', 68),  # oboe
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
               noise=127, drums=0, choir=52, oboe=68)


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
        elif prog == 122:  # a wave on the beach (island/make_island_music.py)
            out.append('\tvoice_directsound 60, 0, DirectSoundWaveData_tm_waves, 255, 0, 255, 220')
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
# The intro tells a story in 56 bars of 4/4 at 120 BPM (one bar = 2 seconds = 120 frames).
# src/tourmaline_intro.c uses the same bar numbers:
#   1-4   night, a star falls (glockenspiel run in bar 3)
#   5-8   the crystal theme (flute): the TOURMALINE
#   9-12  the golden age: its light brings life to the land (F major, harp and flute)
#   13-14 a shadow wakes
#   15-18 Eternatus rises (low horn motif)
#   19    three hits, 20-22 the Darkest Day (choir)
#   23-24 Eternatus' wrath falls upon the land (drums, choir, horn)
#   25-26 fanfare: Zacian, then Zamazenta
#   27-35 battle (hits on 29.1, 29.3, 33.1, 34.1, counter 35.1)
#   36-38 the heroes falter, the crystal theme returns
#   39-40 transformation into the Crowned forms
#   41-42 the final strike
#   43-46 epilogue in D major: Eternatus sleeps, the crystal breaks
#   47-50 the heroes leave (horn hymn on the fanfare)
#   51-54 ages pass, the shadow stirs, 55-56 ending
CHORDS.update({'Bm': ['B', 'D', 'F#'], 'G': ['G', 'B', 'D'], 'Eb': ['Eb', 'G', 'Bb'],
               'Bb/D': ['Bb', 'D', 'F'], 'A/C#': ['A', 'C#', 'E'], 'Asus': ['A', 'D', 'E'],
               'Em': ['E', 'G', 'B']})

# drum kit notes (voicegroup rs_drumset)
KICK, SNARE, CLAP, ORCH_SNARE, HIHAT, OPEN_HIHAT, TAMB, CRASH = 36, 38, 39, 40, 42, 46, 54, 57
TOMS = [50, 48, 47, 45, 43, 41]  # high to low


def compose_intro():
    BAR, E, S = 96, 12, 6  # 4/4, eighth, sixteenth
    strl = Track(0, 'strings', 88, 48, 'strings low')
    strh = Track(1, 'strings', 80, 80, 'strings high')
    mel = Track(2, 'flute', 108, 64, 'melody')
    tim = Track(3, 'timp', 110, 64, 'timpani')
    bel = Track(4, 'bell', 92, 70, 'bells / harp / choir')
    sq1 = Track(5, 'sq1', 40, 50, 'ostinato')
    sq2 = Track(6, 'sq2', 32, 78, 'sparkles')
    wav = Track(7, 'wave', 72, 64, 'bass')
    drm = Track(8, 'drums', 84, 64, 'drums')
    hrn = Track(9, 'horn', 96, 56, 'horn')
    tracks = [strl, strh, mel, tim, bel, sq1, sq2, wav, drm, hrn]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    # chords per half bar
    H = {}
    def ch(b, c1, c2=None):
        H[b] = (c1, c2 or c1)
    for b in (1, 2, 3, 4):
        ch(b, 'Dm')
    ch(5, 'F'); ch(6, 'Dm'); ch(7, 'Bb'); ch(8, 'C', 'C7')
    ch(9, 'F'); ch(10, 'Bb', 'C'); ch(11, 'Dm', 'Bb'); ch(12, 'Gm', 'A7')
    ch(13, 'Dm'); ch(14, 'Bb', 'A')
    ch(15, 'Dm'); ch(16, 'Bb', 'A'); ch(17, 'Dm'); ch(18, 'Bbm', 'A7'); ch(19, 'Dm')
    ch(20, 'Dm'); ch(21, 'Bb', 'Gm'); ch(22, 'A')
    ch(23, 'Dm', 'Bb'); ch(24, 'Gm', 'A')
    ch(25, 'D'); ch(26, 'G', 'C')
    ch(27, 'Dm'); ch(28, 'Bb', 'C'); ch(29, 'Dm'); ch(30, 'Gm', 'A'); ch(31, 'Dm'); ch(32, 'Bb', 'C')
    ch(33, 'Gm', 'A'); ch(34, 'Bb', 'A'); ch(35, 'Dm')
    ch(36, 'Dm'); ch(37, 'F'); ch(38, 'Bb', 'C')
    ch(39, 'A'); ch(40, 'D', 'G')
    ch(41, 'D'); ch(42, 'D')
    ch(43, 'D'); ch(44, 'Bm'); ch(45, 'G'); ch(46, 'A')
    ch(47, 'D', 'G'); ch(48, 'D', 'A'); ch(49, 'Bm', 'G'); ch(50, 'Em', 'A')
    ch(51, 'Dm'); ch(52, 'Bb', 'A'); ch(53, 'Dm'); ch(54, 'Bb', 'A'); ch(55, 'Dm'); ch(56, 'Dm')

    def root(c, near):
        return tone(CHORDS[c][0], near)

    def halves(b):
        """(start beat, length in beats, chord) of each chord in bar b."""
        if H[b][0] == H[b][1]:
            return [(0, 4, H[b][0])]
        return [(0, 2, H[b][0]), (2, 2, H[b][1])]

    # ---------------------------------------------------------------- strings: pads
    def pad(b, vel_l=84, vel_h=80, low='D3', high='F4'):
        for beat, beats, c in halves(b):
            dur = beats * TPQ - 2
            strl.note(bt(b, beat), root(c, midi_note(low) + 5), dur, vel_l)
            strh.note(bt(b, beat), chord_tones(c, midi_note(high) - 4, 1)[0], dur, vel_h)
    for b in list(range(1, 19)) + [20, 21, 22] + [36, 37, 38] + list(range(43, 55)):
        pad(b, 70 if 47 <= b <= 50 else 84, 66 if 47 <= b <= 50 else 80)
    strl.ramp(0, bt(3), 24, 80, steps=12)
    strh.ramp(0, bt(3), 16, 72, steps=12)
    # the golden age glows a little brighter
    strh.ramp(bt(9), bt(10), 72, 88, steps=6)
    strh.ramp(bt(12), bt(13), 88, 72, steps=6)
    # tremolo for the Darkest Day and Eternatus' wrath
    for b in (20, 21, 22, 23, 24):
        for k in range(16):
            c = H[b][k // 8]
            base = 70 + (b - 20) * 9
            strl.note(bt(b) + k * S, root(c, midi_note('A2') + 1), S - 1, base + (k % 4 == 0) * 10)
            if b >= 23:
                strh.note(bt(b) + k * S, chord_tones(c, midi_note('D4'), 1)[0], S - 1, base - 6 + (k % 4 == 0) * 10)
    for k in range(3):  # the three hits (screen flashes)
        strl.note(bt(19, k), midi_note('D3'), E, 124)
        strh.note(bt(19, k), midi_note('A4'), E, 120)
    strl.note(bt(19, 3), midi_note('D3'), TPQ, 90)
    # battle: rhythmic stabs
    for b in range(25, 36):
        for h in range(2):
            c = H[b][h]
            for beat, vel in ((0, 110), (0.75, 92), (1.5, 100)):
                strl.note(bt(b, h * 2 + beat), root(c, midi_note('A3')), E - 2, vel)
                strh.note(bt(b, h * 2 + beat), chord_tones(c, midi_note('E4'), 1)[0], E - 2, vel - 6)
    strl.note(bt(35), midi_note('D2') + 12, BAR - 4, 124)
    strh.note(bt(35), midi_note('Eb4'), BAR - 4, 120)   # Eternatus' counter: a clash
    strl.ramp(bt(36), bt(39), 60, 100, steps=12)
    strh.ramp(bt(36), bt(39), 50, 96, steps=12)
    # transformation: rising line, then the full chord
    rise = ['A3', 'B3', 'C#4', 'D4', 'E4', 'F#4', 'G4', 'G#4']
    for k, n in enumerate(rise):
        strh.note(bt(39) + k * E, midi_note(n), E, 90 + k * 4)
        strl.note(bt(39) + k * E, midi_note(n) - 12, E, 90 + k * 4)
    for h, c in enumerate(H[40]):
        strl.note(bt(40, h * 2), root(c, midi_note('D3') + 5), 2 * TPQ - 2, 112)
        strh.note(bt(40, h * 2), chord_tones(c, midi_note('F#4') - 4, 1)[0], 2 * TPQ - 2, 112)
    strl.note(bt(41, 1), midi_note('D3'), 7 * TPQ, 124)
    strh.note(bt(41, 1), midi_note('F#4'), 7 * TPQ, 120)
    strl.ramp(bt(41, 2), bt(43), 110, 40, steps=12)
    strh.ramp(bt(41, 2), bt(43), 104, 36, steps=12)
    strl.cc(bt(43), 7, 70); strh.cc(bt(43), 7, 64)
    strl.ramp(bt(51), bt(53), 70, 90); strh.ramp(bt(51), bt(53), 64, 84)
    strl.note(bt(55), midi_note('D3'), BAR + 3 * TPQ, 100)
    strh.note(bt(55), midi_note('A4'), BAR + 3 * TPQ, 96)
    strl.ramp(bt(55, 2), bt(57), 90, 10); strh.ramp(bt(55, 2), bt(57), 84, 10)

    # ---------------------------------------------------------------- melody: flute / trumpet
    crystal = ['A5:3 G5:1 F5:2 C5:2', 'D5:3 E5:1 F5:2 A5:2', 'Bb5:3 A5:1 G5:2 F5:2', 'E5:4 G5:2 Bb5:2']
    for i, m in enumerate(crystal):
        mel.line(bt(5 + i), m, E, 92 + i * 4, gate=0.95)
    golden = ['C5:2 F5:2 A5:3 G5:1', 'F5:2 D5:2 E5:2 G5:2', 'A5:3 G5:1 F5:2 D5:2', 'G5:2 Bb5:2 A5:2 C#5:2']
    for i, m in enumerate(golden):
        mel.line(bt(9 + i), m, E, 100, gate=0.95)
    mel.line(bt(13), 'D5:8', E, 84, gate=0.9)
    mel.ramp(bt(13), bt(14), 100, 40)
    mel.cc(bt(22), 7, 110)
    mel.program(bt(22), 'trumpet')
    mel.line(bt(25), 'A4:1 D5:1 F#5:3 E5:1 D5:2', E, 112, gate=0.92)
    mel.line(bt(26), 'B4:1 D5:1 G5:3 F#5:1 E5:1 C5:1', E, 112, gate=0.92)
    battle = ['D5:2 r:1 D5:1 F5:2 A5:2', 'Bb5:3 A5:1 G5:2 E5:2', 'F5:1 r:1 F5:1 r:1 A5:2 D6:2',
              'C6:2 Bb5:2 A5:2 C#5:2', 'D5:2 r:1 D5:1 F5:2 A5:2', 'Bb5:3 C6:1 D6:2 E6:2',
              'F6:3 E6:1 D6:2 C#6:2', 'D6:2 C6:2 Bb5:2 A5:2', 'D5:1 r:7']
    for i, m in enumerate(battle):
        mel.line(bt(27 + i), m, E, 112 + (i >= 4) * 6, gate=0.9)
    mel.program(bt(36), 'flute')
    mel.cc(bt(36), 7, 100)
    mel.line(bt(36), 'F5:4 E5:2 D5:2', E, 76, gate=0.95)
    mel.line(bt(37), crystal[0], E, 92, gate=0.95)
    mel.line(bt(38), 'D5:3 E5:1 F5:2 G5:2', E, 104, gate=0.95)
    mel.program(bt(39), 'trumpet')
    mel.cc(bt(39), 7, 118)
    mel.line(bt(39, 2), 'A4:1 C#5:1 E5:1 G5:1', E, 108)
    mel.line(bt(40), 'D5:2 F#5:2 A5:3 G5:1', E, 124, gate=0.94)
    mel.line(bt(41), 'A5:1 B5:1 D6:6', E, 127, gate=0.96)
    mel.ramp(bt(41, 2), bt(43), 118, 40, steps=10)
    mel.program(bt(43), 'flute')
    mel.cc(bt(43), 7, 96)
    epilogue = ['F#5:3 E5:1 D5:2 A4:2', 'B4:3 C#5:1 D5:2 F#5:2', 'G5:3 F#5:1 E5:2 D5:2', 'C#5:4 E5:2 A4:2']
    for i, m in enumerate(epilogue):
        mel.line(bt(43 + i), m, E, 88, gate=0.95)
    # the heroes leave: the flute joins the horn's hymn an octave up
    mel.line(bt(49), 'F#5:2 B5:2 D6:3 B5:1', E, 70, gate=0.95)
    mel.line(bt(50), 'G5:2 E5:2 C#6:4', E, 70, gate=0.95)
    mel.line(bt(51), 'D6:8', E, 70, gate=0.9)
    mel.ramp(bt(51), bt(52), 96, 40)

    # ---------------------------------------------------------------- horn
    ominous = ['D4:4 F4:2 E4:2', 'Bb3:6 A3:2', 'D4:4 F4:2 G4:2', 'Ab4:4 G4:2 C#4:2']
    for i, m in enumerate(ominous):
        hrn.line(bt(15 + i), m, E, 96 + i * 6, -12 if i < 2 else 0, gate=0.96)
    hrn.line(bt(19), 'D3:1 r:1 D3:1 r:1 D3:1 r:3', E, 124)
    # Eternatus' wrath: the motif returns, loud and an octave up
    hrn.line(bt(23), 'D4:2 F4:2 A4:3 F4:1', E, 118, gate=0.96)
    hrn.line(bt(24), 'G4:2 Bb4:2 A4:2 C#4:2', E, 122, gate=0.96)
    hrn.line(bt(25), 'F#4:1 A4:1 D5:3 C#5:1 A4:2', E, 104, gate=0.92)
    hrn.line(bt(26), 'G4:1 B4:1 D5:3 D5:1 C5:1 A4:1', E, 104, gate=0.92)
    counter = ['A3:8', 'Bb3:4 C4:4', 'A3:8', 'Bb3:4 A3:4', 'D4:8', 'F4:4 G4:4', 'Bb4:4 A4:4', 'F4:4 E4:4', 'D4:1 r:7']
    for i, m in enumerate(counter):
        hrn.line(bt(27 + i), m, E, 100, gate=0.97)
    hrn.line(bt(40), 'A4:2 D5:2 F#5:3 E5:1', E, 112, -12, gate=0.94)
    hrn.line(bt(41), 'F#4:2 A4:6', E, 118)
    hrn.ramp(bt(41, 2), bt(43), 112, 30, steps=10)
    # the heroes leave: a slow hymn on the fanfare
    hrn.cc(bt(47), 7, 92)
    hymn = ['A4:2 D5:2 D5:3 B4:1', 'A4:2 F#4:2 E4:4', 'F#4:2 B4:2 D5:3 B4:1', 'G4:2 E4:2 C#5:4']
    for i, m in enumerate(hymn):
        hrn.line(bt(47 + i), m, E, 92, -12, gate=0.97)
    hrn.cc(bt(53), 7, 80)
    hrn.line(bt(53), 'D4:4 F4:2 E4:2', E, 84, -12, gate=0.96)
    hrn.line(bt(54), 'Bb3:6 A3:2', E, 80, -12, gate=0.96)

    # ---------------------------------------------------------------- timpani
    for k in range(16):
        tim.note(bt(2) + k * S, midi_note('D2'), S, 34 + k * 3)
    tim.note(bt(9), midi_note('F2'), TPQ, 64)
    tim.note(bt(11), midi_note('D2'), TPQ, 60)
    for b in (13, 14):
        for k in range(16):
            tim.note(bt(b) + k * S, midi_note('D2'), S, 40 + (b - 13) * 20 + k * 2)
    tim.note(bt(15), midi_note('D2'), TPQ, 100)
    tim.note(bt(17), midi_note('D2'), TPQ, 104)
    for b in (16, 18):
        tim.note(bt(b, 2), midi_note('A2'), TPQ, 96)
        for k in range(4):
            tim.note(bt(b, 3) + k * S, midi_note('A2'), S, 70 + k * 10)
    for k in range(3):
        tim.note(bt(19, k), midi_note('D2'), E, 124)
    for k in range(32):  # roll through the Darkest Day
        tim.note(bt(21) + k * S * 2, midi_note('A2'), S, 40 + k * 2)
    for k in range(16):
        tim.note(bt(22) + k * S, midi_note('A2'), S, 80 + k * 2)
    for b in (23, 24):
        for beat in (0, 1.5, 2, 3.5):
            tim.note(bt(b, beat), root(H[b][int(beat // 2)], midi_note('D2') + 6), E, 116 if beat % 2 == 0 else 96)
    for k in range(8):
        tim.note(bt(24, 2) + k * S, midi_note('A2'), S, 90 + k * 4)
    for b in (25, 26):
        tim.note(bt(b), midi_note('D2'), TPQ, 112)
        tim.note(bt(b, 2.5), midi_note('A2'), E, 100)
    for b in range(27, 35):
        tim.note(bt(b), root(H[b][0], midi_note('D2') + 6), E, 96)
        tim.note(bt(b, 2), root(H[b][1], midi_note('D2') + 6), E, 90)
    for b, beat in ((29, 0), (29, 2), (33, 0), (34, 0)):  # hits
        tim.note(bt(b, beat), midi_note('D2'), TPQ, 127)
    tim.note(bt(35), midi_note('D2'), 2 * TPQ, 127)
    for k in range(16):
        tim.note(bt(38) + k * S * 2, midi_note('A2'), S, 50 + k * 4)
    tim.note(bt(39, 2), midi_note('A2'), TPQ, 124)
    tim.note(bt(40), midi_note('D2'), TPQ, 124)
    tim.note(bt(40, 2), midi_note('G2'), TPQ, 112)
    for k in range(4):
        tim.note(bt(41) + k * S, midi_note('A2'), S, 100 + k * 6)
    tim.note(bt(41, 1), midi_note('D2'), 3 * TPQ, 127)
    tim.note(bt(47), midi_note('D2'), TPQ, 70)
    tim.note(bt(49), midi_note('B2') - 12, TPQ, 66)
    for k in range(8):
        tim.note(bt(50, 2) + k * S * 2, midi_note('A2'), S, 50 + k * 5)
    for b in (53, 54):  # heartbeat
        for beat in (0, 0.5, 2, 2.5):
            tim.note(bt(b, beat), midi_note('D2'), E, 70 if beat % 2 == 0 else 54)
    tim.note(bt(55), midi_note('D2'), 2 * TPQ, 100)

    # ---------------------------------------------------------------- bells, glockenspiel, harp and choir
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
    for b in range(5, 13):
        harp(b, 76 if b < 9 else 84)
    bel.program(bt(13), 'bell')
    bel.note(bt(13), midi_note('D4'), 4 * TPQ, 90)
    bel.note(bt(17), midi_note('D4'), 4 * TPQ, 96)
    # the choir sings through the Darkest Day and Eternatus' wrath
    bel.program(bt(20), 'choir')
    bel.cc(bt(20), 7, 100)
    choir = [(20, 'D4', 4), (21, 'D4', 2), (21.5, 'D4', 2), (22, 'C#4', 4), (23, 'D4', 2), (23.5, 'F4', 2),
             (24, 'D4', 2), (24.5, 'E4', 2)]
    for pos, n, beats in choir:
        b = int(pos)
        bel.note(bt(b, (pos - b) * 4), midi_note(n), beats * TPQ - 2, 96 + (b - 20) * 7)
    bel.program(bt(36), 'harp')
    bel.cc(bt(36), 7, 92)
    for b in (37, 38):
        harp(b, 80)
    bel.program(bt(39), 'glock')
    for k in range(16):  # glissando up: the crystal answers
        n = [midi_note(x) for x in ('A5', 'C#6', 'E6', 'A6')][k % 4] + (k // 4) * 12 - 12
        bel.note(bt(39) + k * 3, n, 4, 80 + k * 2)
    bel.note(bt(39, 2), midi_note('A6'), TPQ, 110)
    bel.program(bt(41), 'bell')
    bel.note(bt(41, 1), midi_note('D5'), 6 * TPQ, 120)
    bel.program(bt(43), 'harp')
    for b in range(43, 51):
        harp(b, 74 if b < 47 else 66)
    bel.program(bt(51), 'bell')
    bel.note(bt(51), midi_note('D4'), 4 * TPQ, 84)
    bel.note(bt(53), midi_note('D4'), 4 * TPQ, 80)
    bel.note(bt(55), midi_note('D5'), 6 * TPQ, 112)
    bel.note(bt(55), midi_note('A4'), 6 * TPQ, 92)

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
    for b in range(15, 19):
        ostinato(b, 70)
    sq1.ramp(bt(15), bt(17), 24, 48)
    for b in (23, 24):
        ostinato(b, 86, sixteenths=True)
    for b in range(27, 35):
        ostinato(b, 82, sixteenths=True)
    sq1.cc(bt(23), 7, 50)
    for b in (53, 54):
        ostinato(b, 60)
    sq1.cc(bt(53), 7, 30)
    sparkle = ((1, 2, 'A6'), (1, 3.5, 'E6'), (2, 1, 'D7'), (2, 2.5, 'A6'), (2, 3.5, 'F6'), (4, 1, 'D7'), (4, 3, 'G6'),
               (6, 3, 'A6'), (8, 1, 'C7'), (43, 3, 'A6'), (44, 3, 'F#6'), (45, 3, 'B6'), (46, 3, 'C#7'))
    for b, beat, n in sparkle:
        sq2.note(bt(b, beat), midi_note(n), E, 70)

    def arp(b, vel):
        for h in range(2):
            c = H[b][h]
            r = root(c, midi_note('D5'))
            ns = [r] + chord_tones(c, r, 2)
            for k in range(8):
                sq2.note(bt(b, h * 2) + k * S, ns[k % 3] + (12 if k >= 4 else 0), S - 1, vel)
    for b in range(9, 13):  # the golden age shimmers
        arp(b, 54)
    for b in (37, 38):
        arp(b, 64 + (b - 37) * 10)

    # ---------------------------------------------------------------- wave bass
    def long_bass(b, vel=84):
        for beat, beats, c in halves(b):
            wav.note(bt(b, beat), root(c, midi_note('D2') + 5), beats * TPQ - 4, vel)
    for b in list(range(1, 15)) + [47, 48, 49, 50]:
        long_bass(b, 76 if b >= 47 else 84)
    for b in list(range(15, 19)) + [20, 21, 22, 51, 52, 53, 54]:
        for h in range(2):
            n = root(H[b][h], midi_note('D3'))
            wav.note(bt(b, h * 2), n, TPQ - 4, 96)
            wav.note(bt(b, h * 2 + 1), n, TPQ - 4, 80)
    for k in range(3):
        wav.note(bt(19, k), midi_note('D2'), E, 110)
    for b in list(range(23, 35)):
        for h in range(2):
            n = root(H[b][h], midi_note('D3'))
            for k in range(4):
                wav.note(bt(b, h * 2) + k * E, n - (12 if k % 2 == 0 else 0), E - 2, 100)
    wav.note(bt(35), midi_note('D2'), BAR - 4, 110)
    for b in range(36, 39):
        for h in range(2):
            wav.note(bt(b, h * 2), root(H[b][h], midi_note('D3')), 2 * TPQ - 4, 88)
    wav.note(bt(39), midi_note('A2'), 4 * TPQ - 4, 100)
    for h, c in enumerate(H[40]):
        wav.note(bt(40, h * 2), root(c, midi_note('D3')), 2 * TPQ - 4, 104)
    wav.note(bt(41, 1), midi_note('D2'), 7 * TPQ, 110)
    for b in range(43, 47):
        wav.note(bt(b), root(H[b][0], midi_note('D3')), 4 * TPQ - 4, 84)
    wav.note(bt(55), midi_note('D2'), 6 * TPQ, 96)

    # ---------------------------------------------------------------- drums
    def roll(t0, count, step, note, v0, v1):
        for k in range(count):
            drm.note(t0 + k * step, note, step, v0 + (v1 - v0) * k // max(1, count - 1))

    def crash(t, vel=120):
        drm.note(t, CRASH, 2 * TPQ, vel)
        drm.note(t, KICK, E, vel)

    roll(bt(18, 3), 4, S, ORCH_SNARE, 70, 110)
    for k in range(3):
        crash(bt(19, k), 118)
    roll(bt(22, 2), 16, 3, ORCH_SNARE, 50, 116)
    # Eternatus' wrath: a march of doom, toms tumbling into the fanfare
    crash(bt(23), 124)
    for b in (23, 24):
        for beat in range(4):
            if b == 24 and beat >= 2:
                break
            drm.note(bt(b, beat), KICK, E, 110 if beat % 2 == 0 else 90)
            roll(bt(b, beat) + E, 2, S, ORCH_SNARE, 80, 96)
    for k, n in enumerate(TOMS + TOMS[3:]):
        drm.note(bt(24, 2) + k * 48 // 9, n, S, 96 + k * 3)
    crash(bt(25), 124)
    crash(bt(26), 110)
    # the battle
    for b in range(27, 35):
        for beat in range(4):
            drm.note(bt(b, beat), KICK if beat % 2 == 0 else SNARE, E, 112 if beat % 2 == 0 else 100)
            drm.note(bt(b, beat + 0.5), HIHAT, S, 64)
        drm.note(bt(b, 2.5), KICK, S, 88)
        if b in (30, 34):
            roll(bt(b, 3), 4, S, SNARE, 80, 112)
    for b, beat in ((27, 0), (29, 0), (29, 2), (31, 0), (33, 0), (34, 0)):
        crash(bt(b, beat), 118)
    crash(bt(35), 127)
    roll(bt(38, 2), 16, 3, ORCH_SNARE, 40, 110)
    crash(bt(39, 2), 118)
    for k, n in enumerate(TOMS):
        drm.note(bt(40, 3) + k * 4, n, 4, 100 + k * 4)
    crash(bt(41, 1), 127)
    roll(bt(54, 2), 16, 3, ORCH_SNARE, 30, 70)
    drm.note(bt(55), CRASH, 4 * TPQ, 96)


    # ---------------------------------------------------------------- Tourmaline v2: a more epic arrangement
    # Calyrex's theme on the horn: the King of Bountiful Harvest in the golden age (bars 9-12) ...
    hrn.cc(bt(9), 7, 88)
    calyrex = ['F4:3 A4:1 C5:2 A4:2', 'Bb4:3 A4:1 G4:2 C5:2', 'A4:3 F4:1 D4:2 F4:2', 'G4:2 Bb4:2 A4:2 E4:2']
    for i, m in enumerate(calyrex):
        hrn.line(bt(9 + i), m, E, 84 + i * 4, gate=0.96)
    hrn.cc(bt(15), 7, 96)
    # ... and again when he gives the heroes the crystal's power (bars 37-38)
    hrn.cc(bt(37), 7, 104)
    hrn.line(bt(37), calyrex[0], E, 108, gate=0.96)
    hrn.line(bt(38), calyrex[1], E, 114, gate=0.96)
    # the choir sings while Eternatus rises (bars 15-18)
    bel.program(bt(15), 'choir')
    bel.cc(bt(15), 7, 92)
    for b, line in ((15, 'F4:8'), (16, 'F4:4 E4:4'), (17, 'F4:8'), (18, 'F4:4 E4:4')):
        bel.line(bt(b), line, E, 84 + (b - 15) * 8, gate=0.97)
    # ... and through the whole battle, one chord tone per half bar
    bel.program(bt(25), 'choir')
    bel.cc(bt(25), 7, 104)
    for b in range(25, 35):
        for h in range(2):
            c = H[b][h]
            bel.note(bt(b, h * 2), chord_tones(c, midi_note('D4'), 1)[0], 2 * TPQ - 2, 92 + (b >= 31) * 12)
    bel.note(bt(35), midi_note('Eb4'), BAR - 4, 118)
    # heavier drums: tom fills into every second bar of the battle
    for b in (28, 32):
        for k, n in enumerate(TOMS):
            drm.note(bt(b, 3) + k * 4, n, 4, 96 + k * 4)
    for b in (25, 26):
        for beat in (1, 2, 3):
            drm.note(bt(b, beat), KICK, E, 96)
            drm.note(bt(b, beat + 0.5), ORCH_SNARE, S, 80)
    # the strings swell into the final strike
    strh.ramp(bt(40), bt(41, 1), 96, 127, steps=8)

    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_intro.mid', tracks, tempo)


# ================================================================== SHORT INTRO
# The intro once a save file exists: no text, cute Pokémon gather around the TOURMALINE.
# 120 BPM like the story intro, so one bar = 120 frames in src/tourmaline_intro.c:
#   bar 1  the crystal floats down            bars 2-5  Pichu, Togepi, Eevee and Swablu arrive
#   bars 6-8  everyone hops to the music       bar 9     the crystal shines, fade to the title screen
def compose_cute():
    BAR, E, S = 96, 12, 6
    gl = Track(0, 'glock', 100, 64, 'melody')
    pz = Track(1, 'pizz', 84, 44, 'pizzicato')
    hp = Track(2, 'harp', 78, 84, 'harp')
    bs = Track(3, 'fretless', 96, 64, 'bass')
    fl = Track(4, 'flute', 80, 70, 'flute')
    xy = Track(5, 'xylo', 92, 56, 'hops')
    sq = Track(6, 'sq2', 34, 80, 'sparkles')
    dr = Track(7, 'drums', 70, 64, 'drums')
    tracks = [gl, pz, hp, bs, fl, xy, sq, dr]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)
    H = {1: ('C', 'C'), 2: ('C', 'G'), 3: ('Am', 'F'), 4: ('G', 'G'), 5: ('C', 'C'),
         6: ('F', 'G'), 7: ('Em', 'Am'), 8: ('F', 'G'), 9: ('C', 'C')}
    for c in set(sum(H.values(), ())):
        ensure_chord(c)

    # bar 1: the crystal floats down - sparkles and a glockenspiel glissando
    for k, n in enumerate(['C6', 'E6', 'G6', 'C7', 'E7', 'G7']):
        sq.note(bt(1) + k * 8, midi_note(n), 8, 60 + k * 4)
    for k, n in enumerate(['G6', 'E6', 'D6', 'C6', 'G5', 'E5', 'D5', 'C5']):
        gl.note(bt(1, 2) + k * S, midi_note(n), S, 70 + k * 3)

    melody = {2: 'G5:1 E5:1 G5:1 C6:1 B5:2 G5:2', 3: 'A5:1 C6:1 E6:2 F5:1 A5:1 C6:2',
              4: 'D6:2 B5:1 G5:1 A5:1 B5:1 D6:2', 5: 'C6:2 E6:2 D6:1 C6:1 G5:2',
              6: 'A5:1 F5:1 A5:1 C6:1 B5:1 D6:1 G5:2', 7: 'E5:1 G5:1 B5:2 C6:1 E6:1 A5:2',
              8: 'F5:1 A5:1 C6:1 F6:1 D6:1 B5:1 G5:1 B5:1', 9: 'C6:4 r:4'}
    for b, m in melody.items():
        gl.line(bt(b), m, E, 96 + (b >= 6) * 10, gate=0.85)
    for k, n in enumerate(['C6', 'E6', 'G6', 'C7']):
        gl.note(bt(9, 2) + k * S, midi_note(n), S, 90 + k * 6)
    gl.note(bt(9, 3), midi_note('E7'), 2 * TPQ, 110)

    for b in range(2, 10):
        for h in range(2):
            c = H[b][h]
            r = tone(CHORDS[c][0], midi_note('C3'))
            fifth = chord_tones(c, r + 1, 2)[1] if b < 9 else r
            bs.note(bt(b, h * 2), r, TPQ - 4, 96)
            bs.note(bt(b, h * 2 + 1), fifth if h == 0 else r + 12, TPQ - 6, 80)
            if b < 9:
                for k, n in enumerate(chord_tones(c, midi_note('E4'), 3)):
                    pz.note(bt(b, h * 2 + 1), n, E, 76 - k * 4)
    pz.note(bt(9), midi_note('C4'), TPQ, 90)
    pz.note(bt(9), midi_note('G4'), TPQ, 86)

    def arp(b, vel):
        for h in range(2):
            c = H[b][h]
            r = tone(CHORDS[c][0], midi_note('C4'))
            ns = [r] + chord_tones(c, r, 3)
            for k in range(4):
                hp.note(bt(b, h * 2) + k * E, ns[k], E + 6, vel - k * 3)
    for b in range(5, 9):
        arp(b, 74)
    hp.note(bt(9), midi_note('C4'), 4 * TPQ, 84)
    hp.note(bt(9), midi_note('E5'), 4 * TPQ, 80)

    for b, m in ((6, 'C5:4 D5:4'), (7, 'B4:4 C5:4'), (8, 'A4:4 B4:4'), (9, 'C5:8')):
        fl.line(bt(b), m, E, 84, gate=0.95)

    # every hop of the Pokémon is a xylophone note
    for b in range(2, 6):
        for beat in range(4):
            c = H[b][beat // 2]
            ns = chord_tones(c, midi_note('C5'), 3)
            xy.note(bt(b, beat), ns[beat % 3] + 12, E, 90)
    for b in (6, 7, 8):
        for beat in range(4):
            c = H[b][beat // 2]
            xy.note(bt(b, beat + 0.5), chord_tones(c, midi_note('G5'), 1)[0], S, 64)

    for b in range(2, 9):
        for beat in range(4):
            dr.note(bt(b, beat), 36 if beat % 2 == 0 else 39, E, 78 if beat % 2 == 0 else 64)
            if b >= 5:
                dr.note(bt(b, beat + 0.5), 54, S, 52)
    for k in range(8):
        dr.note(bt(8, 2) + k * S, 54, S, 50 + k * 6)
    dr.note(bt(9), 57, 4 * TPQ, 84)
    dr.note(bt(9), 36, E, 84)
    for t in (bt(9, 1), bt(9, 3)):
        sq.note(t, midi_note('C7'), E, 64)

    tempo = [tempo_ev(0, 120), timesig_ev(0, 4, 2)]
    write_midi('sound/songs/midi/mus_tm_intro_cute.mid', tracks, tempo)


# ================================================================== PROFESSOR
# The professor's theme in the Birch speech: a bright, marching "your journey begins" piece in G major.
# 2 bars of fanfare, then A, A' and B (8 bars each) that loop. Trumpet melody over driving strings,
# a march beat on the drum kit, the strings take the melody in B.
CHORDS.update({'Em': ['E', 'G', 'B'], 'C': ['C', 'E', 'G'], 'D7': ['D', 'F#', 'A', 'C'],
               'Cmaj7': ['C', 'E', 'G', 'B'], 'Am7': ['A', 'C', 'E', 'G'], 'Am': ['A', 'C', 'E']})


def compose_prof():
    BAR, E, S = 96, 12, 6
    intro = ['G', 'D']
    A = ['G', 'D', 'Em', 'C', 'G', 'D', 'C', 'D']
    A2 = ['G', 'D', 'Em', 'C', 'G', 'D', 'C|D', 'G']
    B = ['Em', 'C', 'G', 'D', 'Em', 'C', 'Am', 'D7']
    chords = intro + A + A2 + B
    melA = ['D5:3 G5:1 G5:2 A5:2', 'B5:3 A5:1 F#5:4', 'G5:3 F#5:1 E5:2 B4:2', 'E5:6 r:2',
            'D5:3 G5:1 G5:2 A5:2', 'B5:3 C6:1 D6:4', 'E6:2 D6:2 C6:2 B5:2', 'A5:6 r:2']
    melA2 = melA[:6] + ['C6:2 E6:2 D6:2 C6:1 A5:1', 'B5:1 A5:1 G5:6']
    melB = ['B5:3 A5:1 G5:2 E5:2', 'G5:3 F#5:1 E5:2 C5:2', 'D5:3 E5:1 G5:2 B5:2', 'A5:6 r:2',
            'B5:3 A5:1 G5:2 E5:2', 'C6:3 B5:1 A5:2 G5:2', 'A5:2 C6:2 B5:2 A5:2', 'F#5:2 G5:2 A5:4']

    mel = Track(0, 'trumpet', 92, 64, 'melody')
    stm = Track(1, 'strings', 84, 84, 'strings high')
    stl = Track(2, 'strings', 66, 44, 'strings pump')
    hrn = Track(3, 'horn', 70, 52, 'horn')
    drm = Track(4, 'drums', 78, 64, 'drums')
    tim = Track(5, 'timp', 92, 64, 'timpani')
    wav = Track(6, 'wave', 68, 64, 'bass')
    sq1 = Track(7, 'sq1', 26, 30, 'arpeggio')
    sq2 = Track(8, 'sq2', 30, 96, 'echo')
    bel = Track(9, 'glock', 66, 76, 'glockenspiel')
    tracks = [mel, stm, stl, hrn, drm, tim, wav, sq1, sq2, bel]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    def parts(chord):
        if '|' in chord:
            a, b = chord.split('|')
            return [(0, 2, a), (2, 2, b)]
        return [(0, 4, chord)]

    # --- fanfare (bars 1-2): trumpet and horn in octaves, timpani and a snare roll
    mel.line(bt(1), 'G4:1 r:1 G4:1 G4:1 B4:2 D5:2', E, 112, gate=0.85)
    mel.line(bt(2), 'A4:2 r:1 A4:1 D5:1 E5:1 F#5:2', E, 112, gate=0.85)
    hrn.line(bt(1), 'G3:1 r:1 G3:1 G3:1 B3:2 D4:2', E, 104, gate=0.85)
    hrn.line(bt(2), 'F#3:2 r:1 F#3:1 A3:1 C4:1 D4:2', E, 104, gate=0.85)
    tim.note(bt(1), midi_note('G2'), TPQ, 116)
    tim.note(bt(1, 3), midi_note('D2'), TPQ, 100)
    tim.note(bt(2), midi_note('D2'), TPQ, 110)
    for k in range(8):
        drm.note(bt(2, 2) + k * S, SNARE, S, 70 + k * 6)
    drm.note(bt(1), CRASH, 2 * TPQ, 110)
    drm.note(bt(1), KICK, E, 110)

    # --- melody: trumpet in A and A', strings in B
    for i, m in enumerate(melA):
        mel.line(bt(3 + i), m, E, 100, gate=0.9)
    for i, m in enumerate(melA2):
        mel.line(bt(11 + i), m, E, 104, gate=0.9)
        sq2.line(bt(11 + i) + E, m, E, 56, gate=0.5)  # little echo, one eighth late
    for i, m in enumerate(melB):
        stm.line(bt(19 + i), m, E, 100, gate=0.98)
    # trumpet answers in B: long notes first, then in unison for the climb back
    for i, n in enumerate(['G5:8', 'E5:8', 'D5:8', 'F#5:8']):
        mel.line(bt(19 + i), n, E, 76, gate=0.97)
    for i, m in enumerate(melB[4:]):
        mel.line(bt(23 + i), m, E, 104, gate=0.9)

    for b, chord in enumerate(chords, start=1):
        for beat, beats, c in parts(chord):
            t = bt(b, beat)
            r = tone(CHORDS[c][0], midi_note('B2'))
            ct = chord_tones(c, midi_note('G3'), 3)
            if b >= 3:
                # strings pump on the off-beats, horn holds the chord, strings high hold a counter-tone in A
                for k in range(beats):
                    stl.note(t + k * TPQ + E, ct[0], E - 2, 84)
                    stl.note(t + k * TPQ + E, ct[1], E - 2, 76)
                hrn.note(t, chord_tones(c, midi_note('D4'), 1)[0], beats * TPQ - 4, 72)
                if b < 19:
                    stm.note(t, chord_tones(c, midi_note('B4'), 1)[0], beats * TPQ - 4, 70)
                # bass: eighths, root with octave jumps and the fifth
                fifth = tone(CHORDS[c][2], r + 11)
                fifth = fifth if fifth > r else fifth + 12
                pat = [r, r, r + 12, r, fifth, r, r + 12, r]
                for k in range(beats * 2):
                    wav.note(t + k * E, pat[k % 8], E - 2, 84 if k % 2 == 0 else 70)
                # sixteenth arpeggio on the square wave
                ns = [r + 12] + ct
                for k in range(beats * 4):
                    sq1.note(t + k * S, ns[k % 4] + 12, S - 1, 64 if k % 4 == 0 else 50)
        if b >= 3:
            t = bt(b)
            # march beat: kick on 1 and 3, snare on 2 and 4, hihat on the eighths; lighter in the first half of B
            light = 19 <= b <= 22
            for beat in range(4):
                if beat % 2 == 0:
                    drm.note(t + beat * TPQ, KICK, E, 104 if not light else 84)
                elif not light or beat == 3:
                    drm.note(t + beat * TPQ, SNARE, E, 92)
                drm.note(t + beat * TPQ + E, HIHAT, S, 58)
                drm.note(t + beat * TPQ, HIHAT, S, 44)
            if not light:
                drm.note(t + 2 * TPQ + E, KICK, S, 80)
            if b in (10, 18, 26):  # fills into the next phrase
                for k, n in enumerate([SNARE, SNARE] + TOMS[:6]):
                    drm.note(bt(b, 2) + k * E // 2 + E // 2, n, S, 90 + k * 3)
            if b in (3, 11, 19, 23):
                drm.note(t, CRASH, 2 * TPQ, 104)
                tim.note(t, tone(CHORDS[parts(chord)[0][2]][0], midi_note('B2')), TPQ, 100)
                # glockenspiel sparkle at the start of each phrase
                for k, n in enumerate(chord_tones(parts(chord)[0][2], midi_note('G5'), 4)):
                    bel.note(t + k * 4, n, TPQ, 76 - k * 6)
            if b in (6, 14, 24):  # bell on the high notes
                bel.note(t + E * 4, midi_note('D7') if b != 24 else midi_note('C7'), TPQ, 64)
    hrn.ramp(bt(18), bt(19), 72, 84, steps=4)
    hrn.ramp(bt(26), bt(27), 84, 72, steps=4)

    tempo = [tempo_ev(0, 128), timesig_ev(0, 4, 2),
             (bt(3), b'\xff\x06\x01['), (bt(27), b'\xff\x06\x01]')]
    write_midi('sound/songs/midi/mus_tourmaline_prof.mid', tracks, tempo)


# ================================================================== BATTLE THEMES
# Seven battle themes, all original. Each one is a short intro followed by a 16-bar loop.
# A theme is described by a dict (see BATTLE_THEMES below) and played by compose_battle().
CHORDS.update({
    'Em': ['E', 'G', 'B'], 'G': ['G', 'B', 'D'], 'E': ['E', 'G#', 'B'], 'E7': ['E', 'G#', 'B', 'D'],
    'B': ['B', 'D#', 'F#'], 'B7': ['B', 'D#', 'F#', 'A'], 'Bm': ['B', 'D', 'F#'], 'Bb': ['Bb', 'D', 'F'],
    'Cm': ['C', 'Eb', 'G'], 'Ab': ['Ab', 'C', 'Eb'], 'Eb': ['Eb', 'G', 'Bb'], 'Fm': ['F', 'Ab', 'C'],
    'Db': ['Db', 'F', 'Ab'], 'A7': ['A', 'C#', 'E', 'G'], 'D7': ['D', 'F#', 'A', 'C'],
})


def ensure_chord(name):
    """Add a chord like 'G#m', 'Bb7' or 'C' to CHORDS if it is not there yet."""
    if name in CHORDS:
        return
    m = re.match(r'^([A-G][#b]?)(maj7|m7|m|7)?$', name)
    if not m:
        raise SystemExit('unknown chord ' + name)
    root, q = m.group(1), m.group(2) or ''
    names = ['C', 'Db', 'D', 'Eb', 'E', 'F', 'Gb', 'G', 'Ab', 'A', 'Bb', 'B'] if 'b' in root else \
            ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B']
    r = pc(root)
    iv = {'': [4, 7], 'm': [3, 7], '7': [4, 7, 10], 'm7': [3, 7, 10], 'maj7': [4, 7, 11]}[q]
    CHORDS[name] = [root] + [names[(r + i) % 12] for i in iv]


def split_chord(chord):
    if '|' in chord:
        a, b = chord.split('|')
        return [(0, 2, a), (2, 2, b)]
    return [(0, 4, chord)]


def drum_bar(drm, t, style, intensity=0):
    """One bar of drums in 'style'. intensity 1 adds a little more (the second A part)."""
    E, S = 12, 6
    for beat in range(4):
        b0 = t + beat * TPQ
        if style == 'rock':
            drm.note(b0, KICK if beat % 2 == 0 else SNARE, E, 106 if beat % 2 == 0 else 96)
            drm.note(b0, HIHAT, S, 46)
            drm.note(b0 + E, HIHAT, S, 58)
            if beat == 2:
                drm.note(b0 + E, KICK, S, 84)
        elif style == 'drive':
            drm.note(b0, KICK, E, 108 if beat % 2 == 0 else 92)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 100)
            for k in range(4):
                drm.note(b0 + k * S, HIHAT, S - 1, 56 if k % 2 == 0 else 40)
        elif style == 'epic':  # half time, big snare on 3, toms on 4
            if beat == 0:
                drm.note(b0, KICK, E, 112)
                drm.note(b0 + E + S, KICK, S, 90)
            if beat == 1:
                drm.note(b0 + E, KICK, S, 96)
            if beat == 2:
                drm.note(b0, SNARE, E, 110)
                drm.note(b0, CLAP, E, 80)
            if beat == 3:
                for k, n in enumerate(TOMS[2:6]):
                    drm.note(b0 + k * S, n, S, 78 + k * 6)
            drm.note(b0 + E, HIHAT, S, 48)
        elif style == 'march':  # military snare
            if beat % 2 == 0:
                drm.note(b0, KICK, E, 104)
            drm.note(b0, ORCH_SNARE, S, 92)
            drm.note(b0 + E, ORCH_SNARE, S, 66)
            drm.note(b0 + E + S, ORCH_SNARE, S, 58)
            if beat == 3:
                for k in range(4):
                    drm.note(b0 + k * S, SNARE, S, 70 + k * 8)
        elif style == 'break':  # syncopated breakbeat
            if beat == 0:
                drm.note(b0, KICK, E, 110)
                drm.note(b0 + E + S, KICK, S, 88)
            if beat == 2:
                drm.note(b0 + S, KICK, S, 96)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 104)
            if beat == 3:
                drm.note(b0 + 3 * S, SNARE, S, 52)
                drm.note(b0 + E, OPEN_HIHAT, E, 54)
            for k in range(4):
                if not (beat == 3 and k == 2):
                    drm.note(b0 + k * S, HIHAT, S - 1, 52 if k % 2 == 0 else 34)
        elif style == 'tribal':  # toms and claps
            low, mid, high = TOMS[5], TOMS[3], TOMS[1]
            if beat == 0:
                drm.note(b0, KICK, E, 110)
                drm.note(b0, low, E, 100)
                drm.note(b0 + E, low, S, 80)
            elif beat == 1:
                drm.note(b0, mid, E, 92)
                drm.note(b0 + E, mid, S, 74)
                drm.note(b0, CLAP, E, 70)
            elif beat == 2:
                drm.note(b0, KICK, E, 104)
                drm.note(b0, low, E, 98)
                drm.note(b0 + S, low, S, 70)
                drm.note(b0 + E, mid, S, 76)
            else:
                drm.note(b0, high, S, 88)
                drm.note(b0 + S, high, S, 72)
                drm.note(b0 + E, mid, S, 84)
                drm.note(b0 + E + S, low, S, 90)
                drm.note(b0, CLAP, E, 70)
        elif style == 'shuffle':  # swung hats and tambourine
            drm.note(b0, KICK if beat % 2 == 0 else SNARE, E, 102 if beat % 2 == 0 else 92)
            drm.note(b0, HIHAT, S, 50)
            drm.note(b0 + 16, HIHAT, S, 40)
            drm.note(b0 + 16, TAMB, S, 44)
        else:  # 'blast': double kick in sixteenths
            for k in range(4):
                drm.note(b0 + k * S, KICK, S - 1, 84 if k % 2 == 0 else 70)
            if beat % 2 == 1:
                drm.note(b0, SNARE, E, 106)
            drm.note(b0, HIHAT, S, 50)
            drm.note(b0 + E, HIHAT, S, 40)
        if intensity and beat in (1, 3) and style not in ('blast', 'march'):
            drm.note(b0 + E + S, KICK, S, 76)


def bass_part(bass, t, beats, r, fifth, third, style):
    E, S = 12, 6
    if style == 'eighth':
        pat = [r, r, r + 12, r, fifth, r, r + 12, r]
        for k in range(beats * 2):
            bass.note(t + k * E, pat[k % 8], E - 2, 88 if k % 2 == 0 else 72)
    elif style == 'gallop':
        for k in range(beats):
            for off, d, n in ((0, E, r), (E, S, r), (E + S, S, r + 12)):
                bass.note(t + k * TPQ + off, n, d - 1, 90 if off == 0 else 70)
    elif style == 'sixteenth':
        pat = [r, r, r + 12, r, r, fifth, r, r + 12]
        for k in range(beats * 4):
            bass.note(t + k * S, pat[k % 8], S - 1, 86 if k % 4 == 0 else 68)
    elif style == 'octave':
        for k in range(beats * 2):
            bass.note(t + k * E, r + (12 if k % 2 else 0), E - 2, 92 if k % 2 == 0 else 76)
    elif style == 'syncop':  # 3 + 3 + 2 eighths
        if beats == 4:
            for off, d, n, v in ((0, 3, r, 96), (3, 3, r + 12, 84), (6, 1, fifth, 80), (7, 1, r + 12, 74)):
                bass.note(t + off * E, n, d * E - 2, v)
        else:
            bass.note(t, r, 3 * E - 2, 96)
            bass.note(t + 3 * E, r + 12, E - 2, 80)
    else:  # 'walking': quarter notes through the chord
        pat = [r, third, fifth, r + 12]
        for k in range(beats):
            bass.note(t + k * TPQ, pat[k % 4], TPQ - 3, 90 if k == 0 else 78)


def arp_part(arp, t, beats, r, ct, style):
    S = 6
    if style == 'none':
        return
    if style == 'pulse':
        for k in range(beats * 2):
            arp.note(t + k * 12, ct[-1] + 12, 10, 64 if k % 2 == 0 else 50)
        return
    up = [r + 24] + [n + 12 for n in ct]
    seq = {'up': up, 'down': list(reversed(up)), 'updown': up + list(reversed(up))[1:-1]}[style]
    for k in range(beats * 4):
        arp.note(t + k * S, seq[k % len(seq)], S - 1, 66 if k % 4 == 0 else 52)


def stab_part(stab, t, beats, ct, style):
    E = 12
    if style == 'offbeat':
        for k in range(beats):
            stab.note(t + k * TPQ + E, ct[0], E - 3, 82)
            stab.note(t + k * TPQ + E, ct[1], E - 3, 74)
    elif style == 'push':
        for off in (0, 3 * E):
            if off < beats * TPQ:
                stab.note(t + off, ct[0], E, 88)
                stab.note(t + off, ct[1], E, 80)
    elif style == 'charleston':
        for half in range(0, beats, 2):
            for off in (0, 3 * E):
                stab.note(t + half * TPQ + off, ct[0], E - 2, 90)
                stab.note(t + half * TPQ + off, ct[1], E - 2, 82)
    elif style == 'hits':
        stab.note(t, ct[0], 2 * E, 96)
        stab.note(t, ct[1], 2 * E, 88)
        if beats == 4:
            stab.note(t + 7 * E, ct[0], E, 84)
            stab.note(t + 7 * E, ct[1], E, 76)


def harmony_line(trk, t, text, chord_at, unit, vel, transpose):
    """A second voice under a melody: for each note the nearest chord tone a third or more below."""
    for tok in text.split():
        n, d = tok.split(':')
        dur = int(float(d) * unit)
        if n != 'r':
            p = midi_note(n) + transpose
            tones = [pc(x) for x in CHORDS[chord_at(t)]]
            h = p - 3
            while h % 12 not in tones:
                h -= 1
            trk.note(t, h, max(1, int(dur * 0.85)), vel)
        t += dur


def compose_battle(path, spec):
    BAR, E, S = 96, 12, 6
    intro, loop_a = spec['intro'], spec['chords']
    loop_b = spec['b_chords']
    ni, na, nb = len(intro), len(loop_a), len(loop_b)
    chords = intro + loop_a + loop_b + loop_a
    for c in chords:
        for _, _, part in split_chord(c):
            ensure_chord(part)
    nbars = len(chords)
    a_start, b_start, a2_start = ni + 1, ni + na + 1, ni + na + nb + 1
    lt = spec.get('lead_transpose', 0)

    lead = Track(0, spec['lead'], spec.get('lead_vol', 96), 64, 'lead')
    cnt = Track(1, spec.get('counter_prog', 'horn'), 74, 44, 'counter')
    pad = Track(2, 'strings', 64, 84, 'strings')
    stab = Track(3, spec.get('stab', 'horn'), 70, 52, 'stabs')
    drm = Track(4, 'drums', 84, 64, 'drums')
    tim = Track(5, 'timp', 96, 64, 'timpani')
    bass = Track(6, 'wave', 74, 64, 'bass')
    arp = Track(7, spec.get('arp', 'sq1'), 30 if spec.get('arp', 'sq1') == 'sq1' else 72, 30, 'arpeggio')
    dbl = Track(8, spec.get('double', 'sq2'), 34 if spec.get('double', 'sq2') == 'sq2' else 64, 96, 'double')
    ext = Track(9, spec.get('extra', 'choir'), 60, 70, 'extra')
    tracks = [lead, cnt, pad, stab, drm, tim, bass, arp, dbl, ext]

    def bt(b, beat=0.0):
        return int((b - 1) * BAR + beat * TPQ)

    def section(b):
        if b < a_start:
            return 'intro'
        if b < b_start:
            return 'A'
        if b < a2_start:
            return 'B'
        return 'A2'

    def chord_at(t):
        b = t // BAR + 1
        beat = (t % BAR) / TPQ
        for off, beats, c in split_chord(chords[b - 1]):
            if off <= beat < off + beats:
                return c
        return split_chord(chords[b - 1])[-1][2]

    # --- melody
    dbl_tr = spec.get('double_transpose', 12)
    for i, m in enumerate(spec['intro_mel']):
        lead.line(bt(1 + i), m, E, 112, transpose=lt, gate=0.85)
        dbl.line(bt(1 + i), m, E, 72, transpose=lt + dbl_tr, gate=0.6)
    for i, m in enumerate(spec['mel']):
        lead.line(bt(a_start + i), m, E, 100, transpose=lt, gate=0.9)
        if (i // 4) in spec.get('double_phrases', (1, 3)):
            dbl.line(bt(a_start + i), m, E, 64, transpose=lt + dbl_tr, gate=0.6)
    if spec.get('b_lead'):
        lead.program(bt(b_start), spec['b_lead'])
        lead.program(bt(a2_start), spec['lead'])
    for i, m in enumerate(spec['b_mel']):
        lead.line(bt(b_start + i), m, E, 104, transpose=lt + spec.get('b_transpose', 0), gate=0.92)
        if i >= nb // 2:
            dbl.line(bt(b_start + i), m, E, 60, transpose=lt + spec.get('b_transpose', 0) + dbl_tr, gate=0.6)
    # the second A: the melody with everything, a harmony voice under it
    for i, m in enumerate(spec['mel']):
        lead.line(bt(a2_start + i), m, E, 108, transpose=lt, gate=0.9)
        dbl.line(bt(a2_start + i), m, E, 68, transpose=lt + dbl_tr, gate=0.6)
        harmony_line(cnt, bt(a2_start + i), m, chord_at, E, 74, lt)

    bass_style, arp_style = spec['bass'], spec.get('arp_style', 'up')
    for b, chord in enumerate(chords, start=1):
        sec = section(b)
        phrase = (b - a_start) // 4 if sec == 'A' else (b - a2_start) // 4 if sec == 'A2' else -1
        for beat, beats, c in split_chord(chord):
            t = bt(b, beat)
            r = tone(CHORDS[c][0], midi_note(spec.get('bass_top', 'B2')))
            ct = chord_tones(c, midi_note(spec.get('pad_low', 'G3')), 3)
            third = tone(CHORDS[c][1], r + 11)
            third = third if third > r else third + 12
            fifth = tone(CHORDS[c][2], r + 11)
            fifth = fifth if fifth > r else fifth + 12
            # strings hold two chord tones
            pad.note(t, ct[0], beats * TPQ - 2, 70)
            pad.note(t, ct[1], beats * TPQ - 2, 62)
            # counter voice: held chord tone in A (an octave up in the 2nd half) and B
            if sec == 'A' and spec.get('counter', True):
                cnt.note(t, ct[2] + (12 if phrase >= 2 else 0), beats * TPQ - 4, 70)
            elif sec == 'B' and spec.get('counter', True):
                cnt.note(t, ct[2], beats * TPQ - 4, 66)
            # brass stabs (not in the quiet start of B)
            if not (sec == 'B' and b - b_start < 2):
                stab_part(stab, t, beats, ct, spec.get('stabs', 'offbeat'))
            # bass
            if sec == 'B' and b - b_start < 2:
                bass.note(t, r, beats * TPQ - 4, 92)  # held in the breakdown
            else:
                bass_part(bass, t, beats, r, fifth, third, spec.get('b_bass', bass_style) if sec == 'B' else bass_style)
            # arpeggio
            arp_part(arp, t, beats, r, ct, spec.get('b_arp_style', arp_style) if sec == 'B' else arp_style)
            # choir (or bells) holds the chord: in A in the phrases the spec names, always in B and the 2nd A
            if (sec == 'A' and phrase in spec.get('extra_phrases', ())) or sec in ('B', 'A2'):
                ext.note(t, chord_tones(c, midi_note('B3'), 1)[0], beats * TPQ - 2, 72)
                ext.note(t, chord_tones(c, midi_note('E4'), 1)[0], beats * TPQ - 2, 66)

        t = bt(b)
        root = tone(CHORDS[split_chord(chord)[0][2]][0], midi_note('B2'))
        style = spec['drums'] if sec != 'B' else spec.get('b_drums', spec['drums'])
        # timpani
        if sec == 'intro' or style == 'epic' or sec == 'A2' or (b - a_start) % 4 == 0:
            tim.note(t, root, TPQ, 108)
            if style == 'epic' or sec in ('intro', 'A2'):
                tim.note(t + 2 * TPQ, root, TPQ, 92)
        if b in (b_start - 1, a2_start - 1):  # timpani roll into B and into the second A
            for k in range(8):
                tim.note(bt(b, 2) + k * S, root, S, 70 + k * 5)

        if sec == 'intro':
            if b == ni:  # snare roll into the loop
                for k in range(16):
                    drm.note(t + k * S, SNARE, S, 60 + k * 3)
            else:
                drm.note(t, CRASH if b == 1 else KICK, 2 * TPQ, 104)
            continue

        # drums: B starts with two quiet bars and a build-up
        if sec == 'B' and b - b_start < 2:
            drm.note(t, KICK, E, 100)
            drm.note(t + 2 * TPQ, KICK, E, 80)
            for beat in range(4):
                drm.note(t + beat * TPQ, HIHAT, S, 40)
            if b - b_start == 1:
                for k in range(8):
                    drm.note(bt(b, 2) + k * S, SNARE, S, 50 + k * 7)
        else:
            drum_bar(drm, t, style, intensity=1 if sec == 'A2' else 0)
        start = {'A': a_start, 'B': b_start, 'A2': a2_start}[sec]
        pos = (b - start) % 8
        if pos == 0 or (sec == 'A2' and pos == 4) or (sec == 'B' and b - b_start == 2):
            drm.note(t, CRASH, 2 * TPQ, 108)
        if pos == 7 or b in (b_start - 1, a2_start - 1, nbars):  # fill into the next phrase
            for k, n in enumerate([SNARE, SNARE, TOMS[0], TOMS[1], TOMS[2], TOMS[3], TOMS[4], TOMS[5]]):
                drm.note(bt(b, 2) + k * S, n, S, 84 + k * 4)
        if spec.get('bells') and pos in (0, 4) and sec != 'B':
            for k, n in enumerate(chord_tones(split_chord(chord)[0][2], midi_note('G5'), 3)):
                ext.note(t + k * 4, n, TPQ, 70 - k * 6)

    tempo = [tempo_ev(0, spec['bpm']), timesig_ev(0, 4, 2),
             (bt(a_start), b'\xff\x06\x01['), (bt(nbars + 1), b'\xff\x06\x01]')]
    write_midi(path, tracks, tempo)

BATTLE_THEMES = {
    # normal trainers: driving D minor, trumpet lead
    'mus_tm_vs_trainer': dict(
        bpm=152, lead='trumpet', drums='rock', bass='eighth', stabs='offbeat',
        intro=['A', 'A7'],
        intro_mel=['A5:1 G#5:1 G5:1 F#5:1 F5:1 E5:1 Eb5:1 D5:1', 'C#5:4 E5:2 A5:2'],
        chords=['Dm', 'Dm', 'Bb', 'C', 'Dm', 'Dm', 'Gm', 'A',
                'F', 'C', 'Bb', 'F', 'Gm', 'Bb', 'A', 'A7'],
        mel=['D5:2 A4:1 D5:1 F5:2 E5:1 D5:1', 'E5:3 F5:1 G5:2 A5:2', 'Bb5:2 A5:1 G5:1 F5:2 D5:2', 'E5:3 D5:1 C5:2 E5:2',
             'D5:2 A4:1 D5:1 F5:2 A5:2', 'D6:3 C6:1 A5:2 F5:2', 'G5:2 Bb5:2 D6:2 C6:1 Bb5:1', 'A5:6 r:2',
             'C6:3 A5:1 F5:2 A5:2', 'G5:3 E5:1 C5:2 E5:2', 'F5:2 D5:1 F5:1 Bb5:2 A5:1 G5:1', 'A5:6 r:2',
             'Bb5:2 A5:1 G5:1 D5:2 G5:2', 'F5:2 Bb5:2 D6:2 C6:1 Bb5:1', 'A5:2 C#6:2 E6:2 C#6:2', 'A5:2 G5:2 E5:2 C#5:2'],
        lead_transpose=-12, double_phrases=(1, 3), extra='glock', bells=True),
    # ace trainers and veterans: harder E minor, strings lead, galloping bass
    'mus_tm_vs_ace': dict(
        bpm=162, lead='strings', lead_vol=104, counter_prog='trumpet', drums='drive', bass='gallop', stabs='push',
        intro=['B', 'B7'],
        intro_mel=['B4:1 B4:1 B4:1 r:1 B4:1 B4:1 C5:1 D5:1', 'D#5:4 F#5:2 B5:2'],
        chords=['Em', 'Em', 'C', 'D', 'Em', 'Em', 'C', 'B',
                'Am', 'Am', 'Em', 'Em', 'C', 'D', 'B', 'B7'],
        mel=['E5:1 B4:1 E5:1 G5:1 F#5:2 E5:1 D5:1', 'E5:2 B5:2 A5:1 G5:1 F#5:2', 'G5:2 E5:1 G5:1 C6:2 B5:1 A5:1', 'A5:3 G5:1 F#5:2 D5:2',
             'E5:1 B4:1 E5:1 G5:1 B5:2 A5:1 G5:1', 'B5:2 E6:2 D6:1 B5:1 G5:2', 'C6:2 B5:1 A5:1 G5:2 E5:2', 'D#5:4 F#5:2 B5:2',
             'A5:2 C6:1 A5:1 E5:2 A5:2', 'G5:1 A5:1 B5:2 C6:2 E6:2', 'B5:3 A5:1 G5:2 E5:2', 'G5:2 F#5:2 E5:4',
             'C6:2 B5:1 C6:1 E6:2 C6:2', 'D6:2 C6:1 D6:1 F#6:2 D6:2', 'D#6:4 B5:4', 'F#5:2 A5:2 B5:2 D#6:2'],
        lead_transpose=-12, double_phrases=(0, 1, 2, 3), extra='choir', extra_phrases=(2, 3)),
    # wild Pokémon: quick A minor, square lead with xylophone
    'mus_tm_vs_wild': dict(
        bpm=158, lead='sq1', lead_vol=56, drums='rock', bass='eighth', stabs='offbeat', stab='pizz',
        arp='sq2', double='xylo', double_transpose=0, counter=False,
        intro=['E', 'E7'],
        intro_mel=['E5:1 E5:1 E5:1 r:1 E5:1 E5:1 r:1 E5:1', 'G#5:2 B5:2 E6:4'],
        chords=['Am', 'F', 'G', 'Am', 'Am', 'F', 'G', 'E',
                'F', 'G', 'Am', 'Am', 'Dm', 'G', 'E', 'E7'],
        mel=['A5:2 E5:1 A5:1 C6:2 B5:1 A5:1', 'A5:3 G5:1 F5:2 C5:2', 'D5:2 G5:1 B5:1 D6:2 C6:1 B5:1', 'C6:2 A5:2 E5:4',
             'A5:2 E5:1 A5:1 C6:2 E6:2', 'F6:3 E6:1 C6:2 A5:2', 'B5:2 D6:2 G5:2 B5:2', 'G#5:6 r:2',
             'A5:2 C6:2 F6:2 E6:1 C6:1', 'D6:2 B5:2 G5:2 B5:2', 'C6:3 B5:1 A5:2 E5:2', 'A5:6 r:2',
             'F5:2 A5:1 D6:1 F6:2 E6:1 D6:1', 'D6:2 B5:2 G5:2 F5:2', 'E5:2 G#5:2 B5:2 E6:2', 'D6:2 B5:2 G#5:2 E5:2'],
        lead_transpose=-12, double_phrases=(0, 1, 2, 3), extra='glock', bells=True),
    # raid bosses: dark C minor, choir, timpani and toms
    'mus_tm_vs_raid': dict(
        bpm=138, lead='trumpet', counter_prog='horn', drums='epic', bass='sixteenth', stabs='push', stab='tuba',
        intro=['Cm', 'Cm', 'Ab', 'G'],
        intro_mel=['C4:4 Eb4:2 G4:2', 'Ab4:4 G4:4', 'Ab4:2 C5:2 Eb5:4', 'D5:4 B4:4'],
        chords=['Cm', 'Cm', 'Ab', 'Ab', 'Fm', 'Fm', 'G', 'G',
                'Cm', 'Eb', 'Ab', 'Bb', 'Fm', 'G', 'Cm', 'G'],
        mel=['C5:3 G4:1 C5:2 Eb5:2', 'D5:3 C5:1 B4:2 G4:2', 'C5:3 Eb5:1 Ab5:2 G5:2', 'F5:4 Eb5:2 C5:2',
             'F5:3 Ab5:1 C6:2 Bb5:1 Ab5:1', 'G5:2 F5:2 Eb5:2 F5:2', 'D5:3 F5:1 B5:2 D6:2', 'C6:2 B5:2 G5:4',
             'G5:3 Eb5:1 C5:2 G5:2', 'Bb5:3 G5:1 Eb5:2 G5:2', 'C6:3 Ab5:1 Eb5:2 C6:2', 'D6:4 Bb5:2 F5:2',
             'Ab5:2 C6:2 F6:2 Eb6:1 C6:1', 'D6:2 B5:2 G5:2 D6:2', 'Eb6:4 D6:2 C6:2', 'B5:4 D6:2 G6:2'],
        lead_transpose=-12, double='choir', double_transpose=0, double_phrases=(2, 3),
        extra='bell', bells=True),
    # gym leaders: brass fanfare in G minor
    'mus_tm_vs_gym_leader': dict(
        bpm=164, lead='trumpet', counter_prog='horn', drums='drive', bass='gallop', stabs='offbeat',
        intro=['D', 'D7'],
        intro_mel=['D5:1 r:1 D5:1 D5:1 F#5:2 A5:2', 'D6:2 C6:1 Bb5:1 A5:4'],
        chords=['Gm', 'Gm', 'Eb', 'F', 'Gm', 'Gm', 'Cm', 'D',
                'Bb', 'F', 'Gm', 'Eb', 'Cm', 'F', 'D', 'D7'],
        mel=['G5:2 D5:1 G5:1 Bb5:2 A5:1 G5:1', 'A5:2 F5:2 D5:4', 'Eb5:2 G5:1 Bb5:1 Eb6:2 D6:1 C6:1', 'D6:3 C6:1 A5:2 F5:2',
             'G5:2 D5:1 G5:1 Bb5:2 D6:2', 'G6:3 F6:1 D6:2 Bb5:2', 'C6:2 Eb6:2 G6:2 F6:1 Eb6:1', 'D6:4 F#5:2 A5:2',
             'D6:3 Bb5:1 F5:2 Bb5:2', 'C6:3 A5:1 F5:2 A5:2', 'Bb5:2 G5:2 D6:2 Bb5:2', 'Eb6:4 D6:2 C6:2',
             'C6:2 Eb6:2 G6:2 Eb6:2', 'F6:2 C6:2 A5:2 F5:2', 'F#5:2 A5:2 D6:2 F#6:2', 'A6:2 F#6:2 D6:2 A5:2'],
        lead_transpose=-12, double_phrases=(1, 2, 3), extra='glock', bells=True),
    # the Elite Four: tense F minor, strings lead, piano ostinato, choir
    'mus_tm_vs_elite_four': dict(
        bpm=150, lead='strings', lead_vol=104, counter_prog='horn', drums='drive', bass='sixteenth', stabs='push',
        arp='piano', double='choir', double_transpose=0, double_phrases=(2, 3),
        intro=['C', 'C7'],
        intro_mel=['C5:1 Db5:1 C5:1 B4:1 C5:1 G5:1 F5:1 E5:1', 'C5:4 r:4'],
        chords=['Fm', 'Fm', 'Db', 'Db', 'Bbm', 'Bbm', 'C', 'C',
                'Fm', 'Ab', 'Db', 'Eb', 'Bbm', 'C', 'Fm', 'C7'],
        mel=['F5:3 C5:1 F5:2 Ab5:2', 'G5:3 F5:1 E5:2 C5:2', 'Db5:2 F5:1 Ab5:1 Db6:2 C6:1 Bb5:1', 'Ab5:6 r:2',
             'Bb5:3 Db6:1 F6:2 Eb6:1 Db6:1', 'C6:2 Bb5:2 Ab5:2 Bb5:2', 'C6:3 E6:1 G6:2 E6:2', 'C6:6 r:2',
             'F6:2 Eb6:1 C6:1 Ab5:2 C6:2', 'Eb6:3 C6:1 Ab5:2 Eb5:2', 'F5:2 Ab5:2 Db6:2 F6:2', 'Eb6:2 G5:2 Bb5:2 Eb6:2',
             'Db6:2 Bb5:2 F5:2 Db6:2', 'C6:2 E5:2 G5:2 C6:2', 'Ab5:2 G5:2 F5:4', 'G5:2 Bb5:2 C6:2 E6:2'],
        lead_transpose=-12, extra='bell', bells=True),
    # the Champion: heroic D major with trumpets and choir
    'mus_tm_vs_champion': dict(
        bpm=172, lead='trumpet', lead_vol=100, counter_prog='strings', drums='drive', bass='gallop', stabs='offbeat',
        double='choir', double_transpose=0, double_phrases=(1, 2, 3),
        intro=['Bm', 'G', 'A', 'A'],
        intro_mel=['B4:1 D5:1 F#5:1 B5:1 A5:2 F#5:2', 'G5:1 B5:1 D6:1 G6:1 F#6:2 D6:2',
                   'E6:2 C#6:2 A5:2 E5:2', 'A5:1 A5:1 A5:1 A5:1 C#6:2 E6:2'],
        chords=['D', 'A', 'Bm', 'G', 'D', 'A', 'G', 'A',
                'Bm', 'G', 'D', 'A', 'G', 'A', 'D', 'A7'],
        mel=['F#5:2 A5:1 D6:1 F#6:2 E6:1 D6:1', 'E6:3 C#6:1 A5:2 E5:2', 'F#5:2 B5:1 D6:1 F#6:2 E6:1 D6:1', 'D6:2 B5:2 G5:4',
             'A5:2 D6:1 F#6:1 A6:2 G6:1 F#6:1', 'E6:3 F#6:1 E6:2 C#6:2', 'D6:2 B5:2 G5:2 B5:2', 'A5:4 C#6:2 E6:2',
             'F#6:3 D6:1 B5:2 D6:2', 'G6:3 D6:1 B5:2 G5:2', 'A5:2 D6:2 F#6:2 A6:2', 'G6:2 E6:2 C#6:2 A5:2',
             'B5:2 D6:2 G6:2 B6:2', 'A6:2 E6:2 C#6:2 A5:2', 'D6:3 E6:1 F#6:2 A6:2', 'A6:2 G6:2 E6:2 C#6:2'],
        lead_transpose=-12, extra='glock', bells=True),
}


# ------------------------------------------------------------------ more battle themes
CHORDS.update({
    'F#7': ['F#', 'A#', 'C#', 'E'], 'F#m': ['F#', 'A', 'C#'], 'Gb': ['Gb', 'Bb', 'Db'],
    'Ebm': ['Eb', 'Gb', 'Bb'], 'F7': ['F', 'A', 'C', 'Eb'], 'C#7': ['C#', 'F', 'G#', 'B'],
    'C#m': ['C#', 'E', 'G#'], 'G#7': ['G#', 'C', 'D#', 'F#'],
})
for _name, _tones in {'F#': ['F#', 'A#', 'C#'], 'B': ['B', 'D#', 'F#'], 'B7': ['B', 'D#', 'F#', 'A'],
                      'E': ['E', 'G#', 'B'], 'E7': ['E', 'G#', 'B', 'D'], 'G#': ['G#', 'C', 'D#'],
                      'C#': ['C#', 'F', 'G#'], 'Db': ['Db', 'F', 'Ab'], 'Ab': ['Ab', 'C', 'Eb'],
                      'Fm': ['F', 'Ab', 'C'], 'Eb': ['Eb', 'G', 'Bb'], 'Cm': ['C', 'Eb', 'G']}.items():
    CHORDS.setdefault(_name, _tones)

BATTLE_THEMES.update({
    # the rival: bold B minor, trumpets and galloping bass
    'mus_tm_vs_rival': dict(
        bpm=170, lead='trumpet', counter_prog='strings', drums='drive', bass='gallop', stabs='offbeat',
        intro=['F#', 'F#7'],
        intro_mel=['F#5:1 F#5:1 r:1 F#5:1 A5:1 F#5:1 E5:1 C#5:1', 'A#4:4 C#5:2 F#5:2'],
        chords=['Bm', 'Bm', 'G', 'A', 'Bm', 'Bm', 'Em', 'F#',
                'G', 'A', 'F#m', 'Bm', 'Em', 'G', 'F#', 'F#7'],
        mel=['B4:2 F#5:1 B5:1 A5:2 F#5:2', 'D5:3 E5:1 F#5:2 B4:2', 'G5:2 F#5:1 E5:1 D5:2 B4:2', 'C#5:3 D5:1 E5:2 A5:2',
             'B5:2 F#5:1 B5:1 D6:2 C#6:1 B5:1', 'C#6:3 B5:1 A5:2 F#5:2', 'G5:2 B5:2 E6:2 D6:1 B5:1', 'A#5:6 r:2',
             'B5:3 G5:1 D5:2 G5:2', 'C#6:3 A5:1 E5:2 A5:2', 'A5:2 F#5:1 A5:1 C#6:2 B5:1 A5:1', 'B5:6 r:2',
             'E5:2 G5:2 B5:2 E6:2', 'D6:2 B5:2 G5:2 B5:2', 'A#5:2 C#6:2 F#6:2 C#6:2', 'E6:2 C#6:2 A#5:2 F#5:2'],
        lead_transpose=-12, double_phrases=(1, 3), extra='glock', bells=True),
    # legendary Pokémon: epic D minor, strings and choir, timpani
    'mus_tm_vs_legendary': dict(
        bpm=140, lead='strings', lead_vol=104, counter_prog='horn', drums='epic', bass='sixteenth', stabs='push',
        stab='tuba', double='choir', double_transpose=0, double_phrases=(1, 2, 3),
        intro=['Dm', 'Dm', 'Bb', 'A'],
        intro_mel=['D4:4 F4:2 A4:2', 'Bb4:4 A4:4', 'Bb4:2 D5:2 F5:4', 'E5:4 C#5:4'],
        chords=['Dm', 'Bb', 'Gm', 'A', 'Dm', 'Bb', 'C', 'A',
                'F', 'C', 'Dm', 'Bb', 'Gm', 'A', 'Dm', 'A7'],
        mel=['D5:3 A4:1 D5:2 F5:2', 'F5:3 D5:1 Bb4:2 D5:2', 'G5:2 Bb5:2 D6:2 C6:1 Bb5:1', 'A5:6 E5:2',
             'F5:3 E5:1 D5:2 A5:2', 'Bb5:3 A5:1 F5:2 D5:2', 'E5:2 G5:2 C6:2 Bb5:1 G5:1', 'A5:4 C#6:2 E6:2',
             'F6:3 E6:1 C6:2 A5:2', 'G5:3 A5:1 C6:2 E6:2', 'D6:2 A5:2 F5:2 A5:2', 'Bb5:3 C6:1 D6:4',
             'G6:2 F6:1 D6:1 Bb5:2 G5:2', 'A5:2 C#6:2 E6:2 G6:2', 'F6:4 E6:2 D6:2', 'C#6:4 E6:2 A6:2'],
        lead_transpose=-12, extra='bell', bells=True),
    # mythical Pokémon: mysterious, playful E minor, flute and xylophone
    'mus_tm_vs_mythical': dict(
        bpm=152, lead='flute', lead_vol=100, drums='rock', bass='eighth', stabs='offbeat', stab='pizz',
        arp='sq2', double='xylo', double_transpose=0, double_phrases=(0, 1, 2, 3), counter_prog='strings',
        intro=['B', 'B7'],
        intro_mel=['B5:1 F#5:1 D#5:1 B4:1 D#5:1 F#5:1 B5:1 D#6:1', 'F#6:4 r:4'],
        chords=['Em', 'C', 'Am', 'B', 'Em', 'C', 'D', 'B',
                'C', 'D', 'Bm', 'Em', 'Am', 'C', 'B', 'B7'],
        mel=['E5:1 G5:1 B5:2 A5:1 G5:1 F#5:1 G5:1', 'E5:2 C5:2 G5:4', 'A5:1 C6:1 E6:2 D6:1 C6:1 B5:1 A5:1', 'F#5:4 D#5:2 B4:2',
             'E5:1 G5:1 B5:2 E6:2 D6:1 B5:1', 'C6:2 G5:2 E5:2 G5:2', 'F#5:1 A5:1 D6:2 C6:1 A5:1 F#5:2', 'D#6:6 r:2',
             'E6:2 C6:1 G5:1 E5:2 G5:2', 'F#6:2 D6:1 A5:1 F#5:2 A5:2', 'B5:1 D6:1 F#6:2 D6:2 B5:2', 'G5:2 E5:2 B4:4',
             'A5:2 C6:1 E6:1 A6:2 G6:1 E6:1', 'G6:2 E6:2 C6:2 E6:2', 'D#6:2 F#6:2 B6:2 F#6:2', 'A6:2 F#6:2 D#6:2 B5:2'],
        lead_transpose=-12, extra='glock', bells=True),
    # Eternatus: menacing B-flat minor, low horns, choir and tolling bells
    'mus_tm_vs_eternatus': dict(
        bpm=146, lead='horn', lead_vol=110, counter_prog='strings', drums='epic', bass='sixteenth', stabs='push',
        stab='tuba', double='choir', double_transpose=12, double_phrases=(0, 1, 2, 3),
        intro=['Bbm', 'Gb', 'Bbm', 'F'],
        intro_mel=['Bb4:2 Bb4:1 Bb4:1 Db5:2 Bb4:2', 'Gb5:4 F5:4', 'Bb4:1 Db5:1 F5:1 Bb5:1 Db6:2 C6:2', 'A5:8'],
        chords=['Bbm', 'Bbm', 'Gb', 'Gb', 'Ebm', 'Ebm', 'F', 'F',
                'Bbm', 'Db', 'Gb', 'Ab', 'Ebm', 'F', 'Bbm', 'F7'],
        mel=['Bb5:3 F5:1 Bb5:2 Db6:2', 'C6:3 Bb5:1 A5:2 F5:2', 'Bb5:3 Db6:1 Gb6:2 F6:2', 'Eb6:4 Db6:2 Bb5:2',
             'Eb6:3 Gb6:1 Bb6:2 Ab6:1 Gb6:1', 'F6:2 Eb6:2 Db6:2 Eb6:2', 'C6:3 Eb6:1 A6:2 C7:2', 'A6:2 F6:2 C6:4',
             'F6:3 Db6:1 Bb5:2 F6:2', 'Ab6:3 F6:1 Db6:2 F6:2', 'Bb6:3 Gb6:1 Db6:2 Bb6:2', 'C7:4 Ab6:2 Eb6:2',
             'Gb6:2 Bb6:2 Eb7:2 Db7:1 Bb6:1', 'C7:2 A6:2 F6:2 C7:2', 'Db7:4 C7:2 Bb6:2', 'A6:4 C7:2 F7:2'],
        lead_transpose=-24, extra='bell', bells=True),
    # Zacian and Zamazenta: noble C minor, trumpet and choir
    'mus_tm_vs_heroes': dict(
        bpm=158, lead='trumpet', counter_prog='horn', drums='drive', bass='gallop', stabs='offbeat',
        double='choir', double_transpose=0, double_phrases=(1, 2, 3),
        intro=['G', 'G7'],
        intro_mel=['G4:1 G4:1 G4:1 r:1 B4:2 D5:2', 'G5:2 F5:1 D5:1 B4:4'],
        chords=['Cm', 'Ab', 'Eb', 'Bb', 'Cm', 'Ab', 'Fm', 'G',
                'Ab', 'Bb', 'Eb', 'Cm', 'Fm', 'Bb', 'G', 'G7'],
        mel=['C5:2 G5:2 Eb5:1 G5:1 C6:2', 'C6:3 Bb5:1 Ab5:2 Eb5:2', 'G5:2 Bb5:1 Eb6:1 G6:2 F6:1 Eb6:1', 'F6:4 D6:2 Bb5:2',
             'C6:3 D6:1 Eb6:2 G6:2', 'Ab6:3 G6:1 Eb6:2 C6:2', 'F6:2 Eb6:1 C6:1 Ab5:2 F5:2', 'G5:4 B5:2 D6:2',
             'Eb6:3 C6:1 Ab5:2 C6:2', 'D6:3 Bb5:1 F5:2 Bb5:2', 'G6:2 Eb6:2 Bb5:2 Eb6:2', 'C6:6 r:2',
             'Ab5:2 C6:2 F6:2 Ab6:2', 'G6:2 F6:2 D6:2 Bb5:2', 'B5:2 D6:2 G6:2 D6:2', 'F6:2 D6:2 B5:2 G5:2'],
        lead_transpose=-12, extra='glock', bells=True),
    # Team Licht grunts: shining A major with a dark F, square lead and xylophone
    'mus_tm_vs_licht': dict(
        bpm=160, lead='sq1', lead_vol=56, drums='rock', bass='eighth', stabs='offbeat', stab='pizz',
        arp='sq2', double='xylo', double_transpose=0, double_phrases=(0, 1, 2, 3), counter=False,
        intro=['E', 'E7'],
        intro_mel=['E5:1 F5:1 E5:1 D#5:1 E5:1 B5:1 A5:1 G#5:1', 'E5:4 B4:4'],
        chords=['A', 'F', 'D', 'E', 'A', 'F', 'D', 'E',
                'Dm', 'A', 'F', 'E', 'Dm', 'F', 'E', 'E7'],
        mel=['A5:2 C#6:1 E6:1 A6:2 G#6:1 E6:1', 'F6:2 C6:2 A5:2 C6:2', 'D6:1 F#6:1 A6:2 F#6:2 D6:2', 'E6:2 B5:2 G#5:4',
             'C#6:2 E6:1 A6:1 C#7:2 B6:1 A6:1', 'A6:2 F6:2 C6:2 F6:2', 'F#6:2 A6:2 D7:2 C#7:1 A6:1', 'B6:6 r:2',
             'D6:2 F6:2 A6:2 F6:2', 'E6:2 C#6:2 A5:2 C#6:2', 'C6:2 F6:2 A6:2 G6:1 F6:1', 'G#6:6 r:2',
             'A6:2 F6:2 D6:2 F6:2', 'C7:2 A6:2 F6:2 A6:2', 'G#6:2 B6:2 E7:2 B6:2', 'D7:2 B6:2 G#6:2 E6:2'],
        lead_transpose=-12, extra='glock', bells=True),
    # Team Licht's leader and admins: G minor with choir and timpani
    'mus_tm_vs_licht_boss': dict(
        bpm=144, lead='trumpet', counter_prog='horn', drums='epic', bass='sixteenth', stabs='push', stab='tuba',
        double='choir', double_transpose=0, double_phrases=(2, 3),
        intro=['Gm', 'Eb', 'Cm', 'D'],
        intro_mel=['G4:4 Bb4:2 D5:2', 'Eb5:4 D5:4', 'C5:2 Eb5:2 G5:4', 'F#5:4 D5:4'],
        chords=['Gm', 'Gm', 'Eb', 'Eb', 'Cm', 'Cm', 'D', 'D',
                'Gm', 'Bb', 'Eb', 'F', 'Cm', 'D', 'Gm', 'D7'],
        mel=['G5:3 D5:1 G5:2 Bb5:2', 'A5:3 G5:1 F#5:2 D5:2', 'Eb5:2 G5:1 Bb5:1 Eb6:2 D6:1 C6:1', 'Bb5:6 r:2',
             'C6:3 Eb6:1 G6:2 F6:1 Eb6:1', 'D6:2 C6:2 Bb5:2 C6:2', 'D6:3 F#6:1 A6:2 F#6:2', 'D6:6 r:2',
             'G6:2 F6:1 D6:1 Bb5:2 D6:2', 'F6:3 D6:1 Bb5:2 F5:2', 'G5:2 Bb5:2 Eb6:2 G6:2', 'F6:2 Eb6:2 C6:2 A5:2',
             'Eb6:2 G6:2 C7:2 G6:2', 'F#6:2 A6:2 D7:2 A6:2', 'Bb6:4 A6:2 G6:2', 'F#6:4 A6:2 C7:2'],
        lead_transpose=-12, extra='bell', bells=True),
    # Team Eternity grunts: restless F-sharp minor, trumpet over sixteenth bass
    'mus_tm_vs_eternity': dict(
        bpm=166, lead='trumpet', counter_prog='strings', drums='drive', bass='sixteenth', stabs='push',
        intro=['C#', 'C#7'],
        intro_mel=['C#5:1 C#5:1 r:1 C#5:1 F5:1 G#5:1 C#6:1 B5:1', 'G#5:4 F5:2 C#5:2'],
        chords=['F#m', 'F#m', 'D', 'E', 'F#m', 'F#m', 'Bm', 'C#',
                'D', 'E', 'A', 'F#m', 'Bm', 'D', 'C#', 'C#7'],
        mel=['F#5:1 F#5:1 C#6:1 F#5:1 A5:2 G#5:1 F#5:1', 'E5:2 F#5:2 A5:2 C#6:2', 'D6:3 C#6:1 A5:2 F#5:2', 'G#5:3 A5:1 B5:2 E5:2',
             'F#5:1 F#5:1 C#6:1 F#5:1 A5:2 C#6:2', 'F#6:3 E6:1 C#6:2 A5:2', 'B5:2 D6:1 F#6:1 B6:2 A6:1 F#6:1', 'F6:6 r:2',
             'F#6:3 D6:1 A5:2 D6:2', 'E6:3 B5:1 G#5:2 B5:2', 'C#6:2 E6:2 A6:2 E6:2', 'F#6:6 r:2',
             'D6:2 F#6:2 B6:2 F#6:2', 'A6:2 F#6:2 D6:2 A5:2', 'G#5:2 C#6:2 F6:2 G#6:2', 'B6:2 G#6:2 F6:2 C#6:2'],
        lead_transpose=-12, double_phrases=(1, 3), extra='glock', bells=True),
    # Team Eternity's leader and admins: dark C-sharp minor, strings, choir and toms
    'mus_tm_vs_eternity_boss': dict(
        bpm=150, lead='strings', lead_vol=104, counter_prog='trumpet', drums='epic', bass='sixteenth', stabs='push',
        stab='tuba', double='choir', double_transpose=0, double_phrases=(1, 2, 3),
        intro=['C#m', 'A', 'F#m', 'G#'],
        intro_mel=['C#4:4 E4:2 G#4:2', 'A4:4 G#4:4', 'A4:2 C#5:2 F#5:4', 'D#5:4 C5:4'],
        chords=['C#m', 'C#m', 'A', 'A', 'F#m', 'F#m', 'G#', 'G#',
                'C#m', 'E', 'A', 'B', 'F#m', 'G#', 'C#m', 'G#7'],
        mel=['C#5:3 G#4:1 C#5:2 E5:2', 'D#5:3 C#5:1 C5:2 G#4:2', 'C#5:3 E5:1 A5:2 G#5:2', 'F#5:4 E5:2 C#5:2',
             'F#5:3 A5:1 C#6:2 B5:1 A5:1', 'G#5:2 F#5:2 E5:2 F#5:2', 'D#5:3 F#5:1 C6:2 D#6:2', 'C6:2 G#5:2 D#5:4',
             'G#5:3 E5:1 C#5:2 G#5:2', 'B5:3 G#5:1 E5:2 G#5:2', 'C#6:3 A5:1 E5:2 C#6:2', 'D#6:4 B5:2 F#5:2',
             'A5:2 C#6:2 F#6:2 E6:1 C#6:1', 'D#6:2 C6:2 G#5:2 D#6:2', 'E6:4 D#6:2 C#6:2', 'C6:4 D#6:2 G#6:2'],
        lead_transpose=-12, extra='bell', bells=True),
})


# ------------------------------------------------------------------ each theme its own sound
# Every theme gets a B part (a bridge with its own melody and lead instrument) and its own mix of
# drum style, bass figure, arpeggio and brass rhythm. The loop is: A, B, then A again with
# everything (harmony voice, choir, more drums).
ARRANGEMENTS = {
    'mus_tm_vs_trainer': dict(
        drums='rock', b_drums='march', bass='eighth', arp_style='up', stabs='offbeat', b_lead='strings',
        b_chords=['Bb', 'C', 'Am', 'Dm', 'Bb', 'C', 'E', 'A'],
        b_mel=['F5:3 G5:1 A5:2 Bb5:2', 'G5:3 E5:1 C5:2 E5:2', 'A5:2 C6:2 E6:2 C6:2', 'D6:4 A5:2 F5:2',
               'Bb5:2 D6:2 F6:2 D6:1 Bb5:1', 'C6:2 E6:2 G6:2 E6:2', 'G#5:2 B5:2 E6:2 D6:2', 'C#6:4 E6:2 A6:2']),
    'mus_tm_vs_ace': dict(
        drums='drive', b_drums='break', bass='gallop', arp_style='down', stabs='push', b_lead='trumpet',
        b_chords=['C', 'D', 'Bm', 'Em', 'C', 'D', 'F#', 'B'],
        b_mel=['E5:2 G5:2 C6:2 B5:1 A5:1', 'F#5:2 A5:2 D6:2 C6:1 A5:1', 'B5:3 F#5:1 D5:2 F#5:2', 'G5:4 E5:2 B4:2',
               'C6:2 E6:2 G6:2 E6:2', 'D6:2 F#6:2 A6:2 F#6:2', 'F#6:3 E6:1 C#6:2 A#5:2', 'B5:4 D#6:2 F#6:2']),
    'mus_tm_vs_wild': dict(
        drums='break', b_drums='tribal', bass='octave', arp_style='updown', stabs='offbeat', b_lead='flute',
        b_chords=['F', 'G', 'Em', 'Am', 'F', 'G', 'Bb', 'E'],
        b_mel=['A5:1 C6:1 F6:2 E6:1 C6:1 A5:2', 'B5:1 D6:1 G6:2 F6:1 D6:1 B5:2', 'G5:2 B5:2 E6:2 B5:2', 'C6:4 A5:2 E5:2',
               'F5:1 A5:1 C6:1 F6:1 A6:2 F6:2', 'G5:1 B5:1 D6:1 G6:1 B6:2 G6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'E6:2 G#6:2 B6:2 G#6:2']),
    'mus_tm_vs_raid': dict(
        drums='epic', b_drums='tribal', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='horn',
        b_chords=['Ab', 'Bb', 'Gm', 'Cm', 'Ab', 'Bb', 'Db', 'G'],
        b_mel=['Eb5:3 C5:1 Ab5:2 C6:2', 'D6:3 Bb5:1 F5:2 D5:2', 'G5:2 Bb5:2 D6:2 Bb5:2', 'C6:4 G5:2 Eb5:2',
               'Ab5:2 C6:2 Eb6:2 C6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'Db6:3 F6:1 Ab6:2 F6:2', 'G6:4 D6:2 B5:2']),
    'mus_tm_vs_gym_leader': dict(
        drums='drive', b_drums='march', bass='gallop', arp_style='updown', stabs='charleston', b_lead='horn',
        b_chords=['Eb', 'F', 'Dm', 'Gm', 'Eb', 'F', 'A', 'D'],
        b_mel=['G5:2 Bb5:2 Eb6:2 D6:1 C6:1', 'C6:3 A5:1 F5:2 A5:2', 'D6:2 F6:2 A6:2 F6:2', 'G6:4 D6:2 Bb5:2',
               'Eb6:2 G6:2 Bb6:2 G6:2', 'F6:2 A6:2 C7:2 A6:2', 'A6:2 E6:2 C#6:2 E6:2', 'F#6:4 A6:2 D7:2']),
    'mus_tm_vs_elite_four': dict(
        drums='break', b_drums='epic', bass='sixteenth', arp_style='down', stabs='push', b_lead='choir',
        b_chords=['Db', 'Eb', 'Cm', 'Fm', 'Db', 'Eb', 'G', 'C'],
        b_mel=['F5:2 Ab5:2 Db6:2 C6:1 Ab5:1', 'G5:2 Bb5:2 Eb6:2 Bb5:2', 'C6:3 G5:1 Eb5:2 G5:2', 'F5:4 Ab5:2 C6:2',
               'Db6:2 F6:2 Ab6:2 F6:2', 'Eb6:2 G6:2 Bb6:2 G6:2', 'B5:2 D6:2 G6:2 D6:2', 'E6:4 G6:2 C7:2']),
    'mus_tm_vs_champion': dict(
        drums='drive', b_drums='blast', bass='gallop', arp_style='up', stabs='offbeat', b_lead='strings',
        b_chords=['G', 'A', 'F#m', 'Bm', 'G', 'A', 'C', 'A7'],
        b_mel=['B5:2 D6:2 G6:2 F#6:1 E6:1', 'E6:3 C#6:1 A5:2 C#6:2', 'F#6:2 C#6:2 A5:2 C#6:2', 'D6:4 B5:2 F#5:2',
               'G5:2 B5:2 D6:2 G6:2', 'A6:3 G6:1 E6:2 C#6:2', 'C6:2 E6:2 G6:2 E6:2', 'E6:2 G6:2 C#7:2 A6:2']),
    'mus_tm_vs_rival': dict(
        drums='blast', b_drums='drive', bass='syncop', arp_style='up', stabs='charleston', b_lead='horn',
        b_chords=['G', 'A', 'D', 'F#m', 'G', 'A', 'C#', 'F#'],
        b_mel=['D5:2 G5:2 B5:2 A5:1 G5:1', 'E5:2 A5:2 C#6:2 A5:2', 'F#5:3 A5:1 D6:2 F#6:2', 'C#6:4 A5:2 F#5:2',
               'B5:2 D6:2 G6:2 D6:2', 'C#6:2 E6:2 A6:2 E6:2', 'G#6:2 F6:2 C#6:2 F6:2', 'F#6:4 C#6:2 A#5:2']),
    'mus_tm_vs_legendary': dict(
        drums='epic', b_drums='tribal', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['Bb', 'F', 'C', 'Dm', 'Bb', 'F', 'Gm', 'A'],
        b_mel=['D5:3 F5:1 Bb5:4', 'C6:3 A5:1 F5:4', 'E5:2 G5:2 C6:2 E6:2', 'D6:4 A5:4',
               'F6:3 D6:1 Bb5:4', 'A5:2 C6:2 F6:2 A6:2', 'G6:3 F6:1 D6:2 Bb5:2', 'A5:2 C#6:2 E6:2 A6:2']),
    'mus_tm_vs_mythical': dict(
        drums='shuffle', b_drums='break', bass='walking', arp_style='updown', stabs='offbeat', b_lead='xylo',
        b_chords=['Am', 'D', 'G', 'C', 'Am', 'B', 'Em', 'B7'],
        b_mel=['A5:1 C6:1 E6:1 A6:1 G6:2 E6:2', 'F#6:1 A6:1 F#6:1 D6:1 A5:2 F#5:2', 'G5:1 B5:1 D6:1 G6:1 F#6:2 D6:2', 'E6:2 C6:2 G5:4',
               'C6:1 E6:1 A6:2 G6:1 E6:1 C6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'E6:2 G6:2 B6:2 G6:2', 'A6:2 F#6:2 D#6:2 B5:2']),
    'mus_tm_vs_eternatus': dict(
        drums='epic', b_drums='blast', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['Gb', 'Ab', 'Fm', 'Bbm', 'Gb', 'Ab', 'A', 'F'],
        b_mel=['Db6:2 Gb6:2 Bb6:2 Ab6:1 Gb6:1', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'F6:3 C6:1 Ab5:2 C6:2', 'Bb5:4 Db6:2 F6:2',
               'Gb6:3 F6:1 Db6:2 Bb5:2', 'Ab6:3 Gb6:1 Eb6:2 C6:2', 'A6:2 E6:2 C#6:2 E6:2', 'C7:4 A6:2 F6:2']),
    'mus_tm_vs_heroes': dict(
        drums='drive', b_drums='march', bass='gallop', arp_style='up', stabs='hits', b_lead='strings',
        b_chords=['Ab', 'Eb', 'Bb', 'Cm', 'Ab', 'Eb', 'F', 'G'],
        b_mel=['C6:2 Eb6:2 Ab6:2 G6:1 F6:1', 'G6:3 Eb6:1 Bb5:2 Eb6:2', 'F6:3 D6:1 Bb5:2 D6:2', 'Eb6:4 C6:2 G5:2',
               'Ab5:2 C6:2 Eb6:2 Ab6:2', 'G6:2 Bb6:2 Eb7:2 Bb6:2', 'A6:2 F6:2 C6:2 F6:2', 'G6:2 D6:2 B5:2 G5:2']),
    'mus_tm_vs_licht': dict(
        drums='rock', b_drums='shuffle', bass='eighth', arp_style='updown', stabs='offbeat', b_lead='flute',
        b_chords=['F', 'G', 'A', 'A', 'F', 'G', 'E', 'E7'],
        b_mel=['A5:2 C6:2 F6:2 E6:1 C6:1', 'B5:2 D6:2 G6:2 D6:2', 'C#6:2 E6:2 A6:2 E6:2', 'C#7:4 A6:4',
               'F6:2 A6:2 C7:2 A6:2', 'G6:2 B6:2 D7:2 B6:2', 'G#6:2 B6:2 E7:2 B6:2', 'D7:2 B6:2 G#6:2 E6:2'],
        ),
    'mus_tm_vs_licht_boss': dict(
        drums='epic', b_drums='march', bass='octave', arp_style='down', stabs='push', b_lead='strings',
        b_chords=['Cm', 'D', 'Gm', 'Eb', 'Cm', 'D', 'Eb', 'D'],
        b_mel=['C6:3 Eb6:1 G6:2 Eb6:2', 'D6:3 F#6:1 A6:2 F#6:2', 'G6:3 D6:1 Bb5:2 D6:2', 'Eb6:4 G6:2 Bb6:2',
               'C7:2 G6:2 Eb6:2 G6:2', 'A6:2 F#6:2 D6:2 F#6:2', 'G6:2 Bb6:2 Eb7:2 Bb6:2', 'A6:4 F#6:2 D6:2'],
        ),
    'mus_tm_vs_eternity': dict(
        drums='drive', b_drums='break', bass='sixteenth', arp_style='up', stabs='charleston', b_lead='horn',
        b_chords=['D', 'A', 'E', 'F#m', 'D', 'A', 'B', 'C#'],
        b_mel=['F#5:2 A5:2 D6:2 C#6:1 A5:1', 'E5:2 A5:2 C#6:2 E6:2', 'E6:3 B5:1 G#5:2 B5:2', 'A5:4 F#5:2 C#5:2',
               'D6:2 F#6:2 A6:2 F#6:2', 'C#6:2 E6:2 A6:2 E6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'F6:4 G#6:2 C#7:2']),
    'mus_tm_vs_eternity_boss': dict(
        drums='epic', b_drums='blast', bass='syncop', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['A', 'B', 'E', 'C#m', 'A', 'B', 'C', 'G#'],
        b_mel=['C#5:2 E5:2 A5:2 G#5:1 E5:1', 'D#5:2 F#5:2 B5:2 F#5:2', 'E5:3 G#5:1 B5:2 E6:2', 'C#6:4 G#5:2 E5:2',
               'A5:2 C#6:2 E6:2 C#6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'C6:2 E6:2 G6:2 E6:2', 'G#6:4 D#6:2 C6:2']),
}
for _name, _arr in ARRANGEMENTS.items():
    BATTLE_THEMES[_name].update(_arr)

# ------------------------------------------------------------------ five new themes
BATTLE_THEMES.update({
    # Team Magma and Team Aqua grunts and admins: sneaky, chromatic E minor
    'mus_tm_vs_evil_team': dict(
        bpm=176, lead='sq1', lead_vol=58, counter_prog='horn', drums='break', b_drums='blast', bass='syncop',
        arp_style='down', stabs='charleston', arp='sq2', double='xylo', double_transpose=0, b_lead='trumpet',
        intro=['B', 'B7'],
        intro_mel=['B4:1 C5:1 B4:1 A#4:1 B4:1 F5:1 E5:1 D#5:1', 'B4:4 r:4'],
        chords=['Em', 'Em', 'C', 'B', 'Em', 'Em', 'Am', 'B',
                'C', 'D', 'Em', 'Em', 'Am', 'C', 'B', 'B7'],
        mel=['E5:1 E5:1 G5:1 E5:1 B5:2 A#5:1 B5:1', 'G5:2 F#5:1 E5:1 D#5:2 E5:2', 'C6:1 C6:1 B5:1 C6:1 E6:2 C6:2', 'B5:3 A5:1 F#5:2 D#5:2',
             'E5:1 E5:1 G5:1 E5:1 B5:2 E6:2', 'D6:1 E6:1 D6:1 B5:1 G5:2 E5:2', 'A5:1 C6:1 E6:1 A6:1 G6:2 E6:2', 'F#6:4 D#6:2 B5:2',
             'G6:2 E6:1 C6:1 G5:2 C6:2', 'F#6:2 D6:1 A5:1 F#5:2 A5:2', 'B5:2 G5:2 E5:2 G5:2', 'E6:6 r:2',
             'C6:2 E6:2 A6:2 G6:1 E6:1', 'G6:2 E6:2 C6:2 E6:2', 'D#6:2 F#6:2 B6:2 F#6:2', 'A6:2 F#6:2 D#6:2 B5:2'],
        b_chords=['Am', 'B', 'Em', 'C', 'Am', 'B', 'C', 'B7'],
        b_mel=['A5:2 C6:1 E6:1 A6:2 E6:2', 'B5:2 D#6:1 F#6:1 B6:2 F#6:2', 'G6:3 E6:1 B5:2 G5:2', 'E6:2 G6:2 C7:2 G6:2',
               'A6:3 E6:1 C6:2 A5:2', 'F#6:2 D#6:2 B5:2 D#6:2', 'E6:2 G6:2 C7:2 B6:1 G6:1', 'A6:2 F#6:2 D#6:2 B5:2'],
        lead_transpose=-12, double_phrases=(0, 1, 2, 3), extra='glock', bells=True),
    # Maxie and Archie: a dark C minor march with choir
    'mus_tm_vs_evil_leader': dict(
        bpm=148, lead='horn', lead_vol=108, counter_prog='trumpet', drums='march', b_drums='epic', bass='octave',
        arp_style='pulse', stabs='hits', stab='tuba', double='choir', double_transpose=12, b_lead='strings',
        intro=['Cm', 'Ab', 'Fm', 'G'],
        intro_mel=['C4:2 C4:1 C4:1 Eb4:2 G4:2', 'Ab4:4 C5:4', 'F4:2 Ab4:2 C5:2 F5:2', 'D5:4 B4:4'],
        chords=['Cm', 'Cm', 'Fm', 'Fm', 'Ab', 'Ab', 'G', 'G',
                'Cm', 'Bb', 'Ab', 'G', 'Fm', 'Ab', 'G', 'G7'],
        mel=['G5:3 Eb5:1 C5:2 G5:2', 'Ab5:3 G5:1 F5:2 Eb5:2', 'F5:3 Ab5:1 C6:2 Ab5:2', 'G5:2 F5:2 Eb5:2 F5:2',
             'Eb5:2 Ab5:2 C6:2 Eb6:2', 'D6:3 C6:1 Ab5:4', 'G5:2 B5:2 D6:2 G6:2', 'F6:2 D6:2 B5:4',
             'C6:3 G5:1 Eb5:2 C6:2', 'D6:3 Bb5:1 F5:2 D6:2', 'Eb6:3 C6:1 Ab5:2 Eb6:2', 'D6:4 B5:2 G5:2',
             'C6:2 F6:2 Ab6:2 F6:2', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'G6:4 D6:2 B5:2', 'F6:2 D6:2 B5:2 G5:2'],
        b_chords=['Fm', 'G', 'Cm', 'Ab', 'Fm', 'Db', 'G', 'G7'],
        b_mel=['F5:3 Ab5:1 C6:4', 'G5:2 B5:2 D6:4', 'Eb6:3 C6:1 G5:4', 'Ab5:2 C6:2 Eb6:2 Ab6:2',
               'F6:3 C6:1 Ab5:2 F5:2', 'Db6:3 F6:1 Ab6:2 F6:2', 'D6:2 G6:2 B6:2 G6:2', 'F6:2 D6:2 B5:2 G5:2'],
        lead_transpose=-12, double_phrases=(2, 3), extra='bell', bells=True),
    # the Frontier Brains: proud E-flat major, trumpets and toms
    'mus_tm_vs_frontier_brain': dict(
        bpm=168, lead='trumpet', counter_prog='horn', drums='drive', b_drums='tribal', bass='gallop',
        arp_style='updown', stabs='offbeat', double='choir', double_transpose=0, b_lead='strings',
        intro=['Bb', 'Bb7'],
        intro_mel=['Bb4:1 Bb4:1 Bb4:1 r:1 D5:2 F5:2', 'Bb5:2 Ab5:1 F5:1 D5:4'],
        chords=['Eb', 'Bb', 'Cm', 'Ab', 'Eb', 'Bb', 'Ab', 'Bb',
                'Cm', 'Gm', 'Ab', 'Eb', 'Fm', 'Ab', 'Bb', 'Bb7'],
        mel=['Eb5:2 G5:1 Bb5:1 Eb6:2 D6:1 Eb6:1', 'F6:3 D6:1 Bb5:2 F5:2', 'G5:2 C6:1 Eb6:1 G6:2 F6:1 Eb6:1', 'Eb6:2 C6:2 Ab5:4',
             'Bb5:2 Eb6:1 G6:1 Bb6:2 Ab6:1 G6:1', 'F6:3 G6:1 F6:2 D6:2', 'C6:2 Eb6:2 Ab6:2 G6:1 F6:1', 'F6:4 D6:2 Bb5:2',
             'G6:3 Eb6:1 C6:2 Eb6:2', 'D6:3 Bb5:1 G5:2 Bb5:2', 'C6:2 Eb6:2 Ab6:2 C7:2', 'Bb6:6 r:2',
             'Ab6:2 F6:2 C6:2 F6:2', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'Bb6:3 Ab6:1 F6:2 D6:2', 'F6:2 Ab6:2 D7:2 Bb6:2'],
        b_chords=['Ab', 'Bb', 'Gm', 'Cm', 'Ab', 'Bb', 'C', 'F'],
        b_mel=['Ab5:2 C6:2 Eb6:2 C6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'G5:2 Bb5:2 D6:2 G6:2', 'Eb6:4 C6:2 G5:2',
               'Ab5:2 C6:2 Eb6:2 Ab6:2', 'Bb6:3 F6:1 D6:2 Bb5:2', 'C6:2 E6:2 G6:2 C7:2', 'A6:2 F6:2 C6:2 A5:2'],
        lead_transpose=-12, double_phrases=(1, 3), extra='glock', bells=True),
    # a shiny wild Pokémon: sparkling E major, flute and glockenspiel
    'mus_tm_vs_shiny': dict(
        bpm=160, lead='flute', lead_vol=100, counter_prog='strings', drums='shuffle', b_drums='rock', bass='walking',
        arp_style='updown', stabs='offbeat', stab='pizz', arp='sq2', double='glock', double_transpose=0, b_lead='xylo',
        intro=['B', 'B7'],
        intro_mel=['B5:1 D#6:1 F#6:1 B6:1 F#6:1 D#6:1 B5:1 F#5:1', 'D#6:4 r:4'],
        chords=['E', 'B', 'C#m', 'A', 'E', 'B', 'A', 'B',
                'C#m', 'G#m', 'A', 'E', 'F#m', 'A', 'B', 'B7'],
        mel=['E5:1 G#5:1 B5:1 E6:1 D#6:2 B5:2', 'D#6:1 F#6:1 B6:2 A6:1 F#6:1 D#6:2', 'C#6:1 E6:1 G#6:2 F#6:1 E6:1 C#6:2', 'A5:2 C#6:2 E6:4',
             'G#5:1 B5:1 E6:1 G#6:1 F#6:2 E6:2', 'F#6:2 D#6:2 B5:4', 'A5:1 C#6:1 E6:1 A6:1 G#6:2 F#6:2', 'F#6:4 D#6:2 B5:2',
             'E6:2 G#6:2 C#7:2 B6:1 G#6:1', 'B6:2 G#6:2 D#6:2 B5:2', 'C#6:2 E6:2 A6:2 E6:2', 'G#6:6 r:2',
             'F#6:2 A6:2 C#7:2 A6:2', 'E6:2 A6:2 C#7:2 E7:2', 'D#7:4 B6:2 F#6:2', 'A6:2 F#6:2 D#6:2 B5:2'],
        b_chords=['A', 'B', 'G#m', 'C#m', 'A', 'B', 'C', 'B7'],
        b_mel=['A5:1 C#6:1 E6:1 A6:1 C#7:2 A6:2', 'B5:1 D#6:1 F#6:1 B6:1 D#7:2 B6:2', 'G#6:2 D#6:2 B5:2 D#6:2', 'C#6:4 E6:2 G#6:2',
               'A6:2 E6:2 C#6:2 E6:2', 'F#6:2 D#6:2 B5:2 D#6:2', 'E6:2 G6:2 C7:2 G6:2', 'F#6:2 A6:2 D#7:2 B6:2'],
        lead_transpose=-12, double_phrases=(0, 2), extra='bell', bells=True),
    # double battles against trainers: a bright F major duet of trumpet and strings
    'mus_tm_vs_double': dict(
        bpm=170, lead='trumpet', counter_prog='strings', drums='blast', b_drums='drive', bass='octave',
        arp_style='up', stabs='push', double='strings', double_transpose=-12, b_lead='horn',
        intro=['C', 'C7'],
        intro_mel=['C5:1 E5:1 G5:1 C6:1 E5:1 G5:1 C6:1 E6:1', 'G6:4 r:4'],
        chords=['F', 'C', 'Dm', 'Bb', 'F', 'C', 'Bb', 'C',
                'Dm', 'Am', 'Bb', 'F', 'Gm', 'Bb', 'C', 'C7'],
        mel=['F5:2 A5:1 C6:1 F6:2 E6:1 C6:1', 'E6:3 C6:1 G5:2 E5:2', 'F5:2 A5:1 D6:1 F6:2 E6:1 D6:1', 'D6:2 Bb5:2 F5:4',
             'A5:2 C6:1 F6:1 A6:2 G6:1 F6:1', 'G6:3 E6:1 C6:2 G5:2', 'Bb5:2 D6:2 F6:2 D6:2', 'E6:4 G6:2 C7:2',
             'A6:3 F6:1 D6:2 A5:2', 'C6:3 A5:1 E5:2 A5:2', 'D6:2 F6:2 Bb6:2 F6:2', 'A6:6 r:2',
             'G6:2 Bb6:2 D7:2 Bb6:2', 'F6:2 D6:2 Bb5:2 D6:2', 'C6:2 E6:2 G6:2 C7:2', 'Bb6:2 G6:2 E6:2 C6:2'],
        b_chords=['Bb', 'C', 'Am', 'Dm', 'Bb', 'C', 'Db', 'C7'],
        b_mel=['D6:2 F6:2 Bb6:2 A6:1 G6:1', 'E6:2 G6:2 C7:2 G6:2', 'A6:3 E6:1 C6:2 E6:2', 'F6:4 D6:2 A5:2',
               'Bb5:2 D6:2 F6:2 Bb6:2', 'C7:3 G6:1 E6:2 C6:2', 'Db6:2 F6:2 Ab6:2 F6:2', 'E6:2 G6:2 Bb6:2 C7:2'],
        lead_transpose=-12, double_phrases=(1, 2, 3), extra='glock', bells=True),
})


def compose_battles():
    for name, spec in BATTLE_THEMES.items():
        for bar in spec['mel'] + spec['intro_mel'] + spec['b_mel']:
            total = sum(float(tok.split(':')[1]) for tok in bar.split())
            if total != 8:
                raise SystemExit('%s: bar "%s" has %s eighths' % (name, bar, total))
        compose_battle('sound/songs/midi/%s.mid' % name, spec)


if __name__ == '__main__':
    write_voicegroup()
    compose_title()
    compose_intro()
    compose_cute()
    compose_prof()
    # the battle themes come from battle_music_v4.py now (all newly composed)
    import battle_music_v4
    battle_music_v4.main()
    print('music written')
