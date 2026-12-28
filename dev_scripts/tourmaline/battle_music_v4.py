#!/usr/bin/env python3
"""OLD: the battle music now comes from dev_scripts/tourmaline/music/make_battle_music.py, which still uses the lists
of instruments (VOICES) here and the motifs of the guests in battle_themes_v4.py. Do not run this file any more.

Tourmaline: battle and encounter music, version 4 (all themes newly composed, battle_themes_v4.py).

Version 4 adds a solo / bridge section D (its own progression, motif, lead and groove) and an
octave doubling of the melody in the last chorus.

Based on version 3:

Every song is its own piece: its own key and mode, tempo, meter (4/4, 3/4, 12/8, 7/8), form,
instruments (distortion guitar, church organ, slap bass, acid bass, accordion, koto, taiko, ...),
drum groove, bass figure and accompaniment. Each melody grows out of a short motif written for
that song alone; all melodies and harmonies are original.

Run from the repository root:  python3 dev_scripts/tourmaline/battle_music_v4.py

Writes:
  sound/voicegroups/tourmaline_battle.inc   the instruments of all these songs
  sound/songs/midi/mus_tm_vs_*.mid           battle themes
  sound/songs/midi/mus_tm_enc_*.mid          encounter themes (the music when a trainer spots you)
The songs themselves are listed in battle_themes_v4.py.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_music import Track, write_midi, tempo_ev, timesig_ev, TPQ, voicegroup_lines  # noqa: E402

# ------------------------------------------------------------------ instruments
# program -> ('tourmaline', program there) or (voicegroup file, name of the sample)
VOICES = {
    0: ('tourmaline', 0),             # drum kit
    1: ('tourmaline', 1),             # piano
    4: ('rg_celadon', 'detuned_ep1_high'),      # electric piano
    9: ('tourmaline', 9),             # glockenspiel
    13: ('tourmaline', 13),           # xylophone
    14: ('tourmaline', 14),           # tubular bells
    16: ('aqua_magma_hideout', 'organ2'),       # rock organ
    19: ('rayquaza_appears', 'church_organ3_high'),  # church organ
    21: ('petalburg', 'accordion'),             # accordion
    24: ('b_frontier', 'nylon_str_guitar'),     # nylon guitar
    29: ('b_dome', 'overdrive_guitar'),         # overdrive guitar
    30: ('b_dome', 'distortion_guitar_high'),   # distortion guitar, lead
    31: ('b_dome', 'distortion_guitar_low'),    # distortion guitar, riffs
    35: ('tourmaline', 35),           # fretless bass
    36: ('b_factory', 'slap_bass'),             # slap bass
    38: ('b_factory', 'synth_bass'),            # synth bass
    39: ('rs_sfx_2', '30303_mega_bass'),        # acid bass
    45: ('tourmaline', 45),           # pizzicato
    46: ('tourmaline', 46),           # harp
    47: ('tourmaline', 47),           # timpani
    48: ('tourmaline', 48),           # strings
    52: ('tourmaline', 52),           # choir
    54: ('b_pike', 'female_voice'),             # solo voice
    55: ('contest_lobby', 'tr909_hand_clap'),   # hand clap
    56: ('tourmaline', 56),           # trumpet
    58: ('tourmaline', 58),           # tuba
    60: ('tourmaline', 60),           # french horn
    63: ('frlg_sfx', 'open_low_conga'),         # conga
    68: ('tourmaline', 68),           # oboe
    73: ('tourmaline', 73),           # flute
    77: ('b_arena', 'shakuhachi'),              # shakuhachi
    78: ('rg_lavender', 'whistle'),             # whistle
    80: ('tourmaline', 80),           # square 2
    81: ('tourmaline', 81),           # square 1
    82: ('tourmaline', 82),           # wave
    107: ('b_arena', 'koto_high'),              # koto
    114: ('b_palace', 'gamelan'),              # gamelan
    116: ('frlg_sfx', 'taiko'),                # taiko
    122: ('frlg_sfx', 'ride_bell'),            # ride bell
    127: ('tourmaline', 127),         # noise
}
P = dict(drums=0, piano=1, epiano=4, glock=9, xylo=13, bell=14, organ=16, church=19, accordion=21,
         nylon=24, overdrive=29, guitar=30, riff=31, fretless=35, slap=36, synth=38, acid=39, pizz=45,
         harp=46, timp=47, strings=48, choir=52, voice=54, clap=55, trumpet=56, tuba=58, horn=60,
         conga=63, oboe=68, flute=73, shaku=77, whistle=78, sq2=80, sq1=81, wave=82, koto=107,
         gamelan=114, taiko=116, ridebell=122, noise=127)
PSG = {80, 81, 82, 127}


def write_voicegroup():
    filler = '\tvoice_square_1 60, 0, 0, 2, 0, 0, 15, 0'
    cache = {}
    out = ['voice_group tourmaline_battle']
    for prog in range(128):
        if prog not in VOICES:
            out.append(filler)
            continue
        src, what = VOICES[prog]
        if src not in cache:
            cache[src] = voicegroup_lines(src)
        if isinstance(what, int):
            line = cache[src][what]
        else:
            found = [l for l in cache[src] if 'DirectSoundWaveData_' in l and l.split('DirectSoundWaveData_')[1].split(',')[0].endswith(what)]
            if not found:
                raise SystemExit('no %s in %s' % (what, src))
            line = found[0]
        if line.strip() == filler.strip():
            raise SystemExit('voice %d is empty' % prog)
        out.append(line.rstrip())
    open('sound/voicegroups/tourmaline_battle.inc', 'w').write('\n'.join(out) + '\n')


# ------------------------------------------------------------------ keys, scales, chords
SCALES = {
    'major': [0, 2, 4, 5, 7, 9, 11], 'lydian': [0, 2, 4, 6, 7, 9, 11], 'mixolydian': [0, 2, 4, 5, 7, 9, 10],
    'dorian': [0, 2, 3, 5, 7, 9, 10], 'aeolian': [0, 2, 3, 5, 7, 8, 10], 'phrygian': [0, 1, 3, 5, 7, 8, 10],
    'harmonic': [0, 2, 3, 5, 7, 8, 11], 'phrydom': [0, 1, 4, 5, 7, 8, 10], 'hungarian': [0, 2, 3, 6, 7, 8, 11],
    'locrian': [0, 1, 3, 5, 6, 8, 10],
}
PC = {'C': 0, 'C#': 1, 'Db': 1, 'D': 2, 'D#': 3, 'Eb': 3, 'E': 4, 'F': 5, 'F#': 6, 'Gb': 6, 'G': 7,
      'G#': 8, 'Ab': 8, 'A': 9, 'A#': 10, 'Bb': 10, 'B': 11}
QUAL = {'M': [0, 4, 7], 'm': [0, 3, 7], 'd': [0, 3, 6], 'a': [0, 4, 8], 's': [0, 5, 7], '5': [0, 7, 12]}


class Key:
    def __init__(self, root, mode):
        self.root = PC[root]
        self.scale = SCALES[mode]

    def pitch(self, deg, base, acc=0):
        """Scale degree (1 = tonic, 8 = tonic an octave up, 0 = the step below the tonic)."""
        o, i = divmod(deg - 1, 7)
        return base + 12 * o + self.scale[i] + acc

    def tonic_near(self, midi):
        """The tonic closest above or at 'midi'."""
        t = midi + ((self.root - midi) % 12)
        return t

    def chord(self, token):
        """'1', '5M', '4m7', 'b7M', '2d' -> (root pitch class offset from tonic, intervals)."""
        acc = 0
        if token[0] in 'b#':
            acc = -1 if token[0] == 'b' else 1
            token = token[1:]
        deg = int(token[0])
        rest = token[1:]
        seventh = rest.endswith('7')
        if seventh:
            rest = rest[:-1]
        root = self.scale[deg - 1] + acc
        if rest in QUAL:
            iv = list(QUAL[rest])
        else:  # diatonic triad
            iv = [0, (self.scale[(deg + 1) % 7] - self.scale[deg - 1]) % 12,
                  (self.scale[(deg + 3) % 7] - self.scale[deg - 1]) % 12]
        if seventh:
            iv.append((self.scale[(deg + 5) % 7] - self.scale[deg - 1]) % 12 if not rest else 10)
        return root % 12, iv


def parse_bar(text):
    """'5:2 b6:1 r:1 8:4' -> [(deg or None, acc, units)]"""
    out = []
    for tok in text.split():
        n, d = tok.split(':')
        if n == 'r':
            out.append((None, 0, float(d)))
            continue
        acc = 0
        while n[0] in 'b#':
            acc += -1 if n[0] == 'b' else 1
            n = n[1:]
        out.append((int(n), acc, float(d)))
    return out


def shift_bar(bar, k):
    return [(None if d is None else d + k, a, u) for d, a, u in bar]


def invert_bar(bar):
    first = next((d for d, _, _ in bar if d is not None), None)
    if first is None:
        return bar
    return [(None if d is None else 2 * first - d, a, u) for d, a, u in bar]


def long_note(deg, units):
    return [(deg, 0, units)]


def to_bar(bar_units, notes):
    """Clip or pad a note list to exactly one bar."""
    out, total = [], 0
    for d, a, u in notes:
        if total + u > bar_units:
            u = bar_units - total
        if u <= 0:
            break
        out.append((d, a, u))
        total += u
    if total < bar_units:
        out.append((None, 0, bar_units - total))
    return out


# ------------------------------------------------------------------ rhythm helpers
METERS = {'4/4': (8, 12, 4, 2), '3/4': (6, 12, 3, 2), '12/8': (12, 8, 12, 3), '7/8': (7, 12, 7, 3),
          '6/8': (6, 12, 6, 3)}
# meter -> (units per bar, ticks per unit, time signature numerator, denominator power)

KICK, SNARE, CLAP, ORCH_SNARE, HIHAT, OPEN_HAT, TAMB, CRASH, RIDE = 36, 38, 39, 40, 42, 46, 54, 57, 53
TOMS = [50, 48, 47, 45, 43, 41]


class Song:
    def __init__(self, name, spec, encounter=False):
        self.name, self.spec, self.encounter = name, spec, encounter
        self.key = Key(spec['key'], spec['mode'])
        self.units, self.tpu, self.tsn, self.tsd = METERS[spec.get('meter', '4/4')]
        self.bar = self.units * self.tpu
        self.beat_units = 2 if self.tsd == 2 else 3       # units per beat
        if spec.get('meter') == '7/8':
            self.beats = [0, 2, 4]                         # 2+2+3
        else:
            self.beats = list(range(0, self.units, self.beat_units))
        self.lead_base = self.key.tonic_near(spec.get('lead_low', 64))
        self.bass_base = self.key.tonic_near(spec.get('bass_low', 33))
        self.pad_base = self.key.tonic_near(55)
        self.tracks = {}
        self.chords = []   # per bar: list of (start unit, units, token)
        self.sections = []  # per bar: section name

    # -------------------------------------------------------------- tracks
    def track(self, role, prog, vol, pan=64):
        if role not in self.tracks:
            ch = len(self.tracks)
            if ch >= 10:
                raise SystemExit('%s: too many tracks' % self.name)
            self.tracks[role] = Track(ch, P[prog] if isinstance(prog, str) else prog, vol, pan, role)
        return self.tracks[role]

    def t(self, bar, unit=0):
        return int(bar * self.bar + unit * self.tpu)

    # -------------------------------------------------------------- harmony
    def chord_at(self, bar, unit):
        for s, u, tok in self.chords[bar]:
            if s <= unit < s + u:
                return tok
        return self.chords[bar][-1][2]

    def chord_pcs(self, tok):
        r, iv = self.key.chord(tok)
        return {(self.key.root + r + i) % 12 for i in iv}

    def chord_notes(self, tok, low, count):
        r, iv = self.key.chord(tok)
        pcs = [(self.key.root + r + i) % 12 for i in iv]
        notes, n = [], low
        while len(notes) < count:
            if n % 12 in pcs:
                notes.append(n)
            n += 1
        return notes

    def chord_root(self, tok, low):
        r, _ = self.key.chord(tok)
        pc = (self.key.root + r) % 12
        return low + ((pc - low) % 12)

    def set_chords(self, bar, tokens):
        if '|' in tokens:
            parts = tokens.split('|')
            n = len(parts)
            size = self.units / n
            self.chords[bar] = [(i * size, size, p) for i, p in enumerate(parts)]
        else:
            self.chords[bar] = [(0, self.units, tokens)]

    # -------------------------------------------------------------- melody
    def play_melody(self, trk, bar, notes, vel, base, gate=0.9, snap=True, transpose=0, low=None, high=None):
        u = 0
        for d, acc, units in notes:
            if d is not None:
                p = self.key.pitch(d, base, acc) + transpose
                if snap and acc == 0 and self.is_strong(u):
                    p = self.snap(p, self.chord_at(bar, u), d, base)
                if low is not None:
                    while p < low:
                        p += 12
                if high is not None:
                    while p > high:
                        p -= 12
                accent = 10 if self.is_strong(u) else 0
                trk.note(self.t(bar, u), p, max(2, int(units * self.tpu * gate)), vel + accent)
            u += units

    def is_strong(self, u):
        return abs(u - round(u)) < 1e-6 and int(round(u)) in self.beats

    def snap(self, p, tok, deg, base):
        pcs = self.chord_pcs(tok)
        if p % 12 in pcs:
            return p
        for step in (-1, 1):
            q = self.key.pitch(deg + step, base)
            if q % 12 in pcs:
                return q
        return p


# ------------------------------------------------------------------ accompaniment
def comp_part(s, trk, bar, style, vel):
    for start, units, tok in s.chords[bar]:
        t0 = s.t(bar, start)
        span = int(units * s.tpu)
        u8 = s.tpu  # one unit
        low = s.spec.get('comp_low', 52)
        ct = s.chord_notes(tok, low, 3)
        root = s.chord_root(tok, s.spec.get('riff_low', 40))
        if style == 'power8':      # palm-muted power chords in eighths, accent on the beat
            for k in range(int(units)):
                v = vel + (12 if k in s.beats else 0)
                trk.note(t0 + k * u8, root, u8 - 2, v)
                trk.note(t0 + k * u8, root + 7, u8 - 2, v - 10)
        elif style == 'power_sync':  # syncopated hits: 1, the and of 2, 4
            for k in [0, 3, 6]:
                if k < units:
                    trk.note(t0 + k * u8, root, int(1.5 * u8), vel + 10)
                    trk.note(t0 + k * u8, root + 7, int(1.5 * u8), vel)
                    trk.note(t0 + k * u8, root + 12, int(1.5 * u8), vel - 8)
        elif style == 'gallop':    # eighth + two sixteenths
            for k in range(0, int(units), 2):
                for off, d in ((0, u8), (u8, u8 // 2), (u8 + u8 // 2, u8 // 2)):
                    trk.note(t0 + k * u8 + off, root, d - 1, vel + (10 if off == 0 else 0))
        elif style == 'hold':
            for n, v in zip(ct, (vel, vel - 6, vel - 10)):
                trk.note(t0, n, span - 2, v)
        elif style == 'restrike':  # organ: chord again every beat group
            step = s.beat_units * (2 if s.tsd == 2 else 1)
            for k in range(0, int(units), step):
                for n in ct:
                    trk.note(t0 + k * u8, n, step * u8 - 3, vel)
        elif style == 'stabs':     # short brass hits on the offbeats
            for k in range(1, int(units), 2):
                for n in ct[:2]:
                    trk.note(t0 + k * u8, n, u8 // 2, vel)
        elif style == 'ep_sync':   # funky electric piano: the and of 1, 2, and of 3
            for k in (1, 3.5 if units >= 4 else None, 5, 7):
                if k is not None and k < units:
                    for n in ct:
                        trk.note(t0 + int(k * u8), n, u8 - 2, vel - (6 if k == 7 else 0))
        elif style == 'skank':     # ska / reggae chops on every offbeat
            for k in range(1, int(units), 2):
                for n in ct:
                    trk.note(t0 + k * u8, n, u8 // 2, vel)
        elif style == 'oompah':    # waltz: chord on beats 2 and 3 (or every non-first beat)
            for b in s.beats[1:]:
                if b < units:
                    for n in ct:
                        trk.note(t0 + b * u8, n, s.beat_units * u8 - 4, vel)
        elif style == 'arp16':     # sixteenth arpeggio up and down
            notes = ct + [ct[0] + 12] + [ct[1] + 12] + [ct[0] + 12, ct[2], ct[1]]
            for k in range(int(units * 2)):
                trk.note(t0 + k * u8 // 2, notes[k % len(notes)], u8 // 2 - 1, vel - (0 if k % 4 == 0 else 14))
        elif style == 'arp8':      # eighth broken chord
            notes = [ct[0], ct[1], ct[2], ct[0] + 12, ct[2], ct[1]]
            for k in range(int(units)):
                trk.note(t0 + k * u8, notes[k % len(notes)], u8 - 2, vel - (0 if k in s.beats else 10))
        elif style == 'pluck':     # koto / harp / guitar: up the chord and ring
            notes = [ct[0], ct[1], ct[2], ct[0] + 12, ct[1] + 12, ct[2] + 12]
            for k in range(int(units)):
                trk.note(t0 + k * u8, notes[k % 6], 3 * u8, vel - k)
        elif style == 'tremolo':   # strings in sixteenth tremolo
            for k in range(int(units * 2)):
                for n in ct[:2]:
                    trk.note(t0 + k * u8 // 2, n, u8 // 2 - 1, vel - (0 if k % 2 == 0 else 12))
        elif style == 'tango':     # dotted eighth, sixteenth, eighth, eighth with a rest
            for off, d in ((0, 1.5), (1.5, 0.5), (2, 1), (4, 1), (6, 1)):
                if off < units:
                    for n in ct:
                        trk.note(t0 + int(off * u8), n, int(d * u8) - 2, vel + (10 if off == 0 else 0))
        elif style == 'six8':      # 12/8: chords on every dotted quarter, pulse in eighths
            for k in range(int(units)):
                if k % 3 == 0:
                    for n in ct:
                        trk.note(t0 + k * u8, n, 2 * u8, vel)
                else:
                    trk.note(t0 + k * u8, ct[2] + 12, u8 - 2, vel - 22)


def bass_part(s, trk, bar, style, vel):
    for start, units, tok in s.chords[bar]:
        t0 = s.t(bar, start)
        u8 = s.tpu
        r = s.chord_root(tok, s.bass_base)
        _, iv = s.key.chord(tok)
        fifth, third = r + iv[2], r + iv[1]
        nxt = None
        if style == 'pedal8':
            for k in range(int(units)):
                trk.note(t0 + k * u8, r, u8 - 2, vel + (8 if k in s.beats else 0))
        elif style == 'octave8':
            for k in range(int(units)):
                trk.note(t0 + k * u8, r + (12 if k % 2 else 0), u8 - 2, vel)
        elif style == 'gallop':
            for k in range(0, int(units), 2):
                trk.note(t0 + k * u8, r, u8 - 1, vel + 6)
                trk.note(t0 + k * u8 + u8, r, u8 // 2 - 1, vel - 6)
                trk.note(t0 + k * u8 + u8 + u8 // 2, r + (12 if k == 6 else 0), u8 // 2 - 1, vel - 6)
        elif style == 'walking':   # quarter notes: root, third, fifth, a step towards the next chord
            line = [r, third, fifth, fifth + 2 if k_odd(bar) else r + 11]
            for k, b in enumerate(s.beats):
                if b < units:
                    trk.note(t0 + b * u8, line[k % 4], s.beat_units * u8 - 3, vel)
        elif style == 'slap':      # thumb on 1, octave pops, ghost notes
            pat = [(0, r, 1.5, 10), (1.5, r + 12, 0.5, 0), (2.5, r, 0.5, -16), (3, r + 12, 1, 6),
                   (4.5, r, 0.5, -10), (5, fifth, 1, 0), (6, r + 12, 0.5, 4), (6.5, r + 10, 0.5, -6), (7, r + 12, 1, 0)]
            for off, n, d, dv in pat:
                if off < units:
                    trk.note(t0 + int(off * u8), n, int(d * u8) - 1, vel + dv)
        elif style == 'acid16':    # 303: sixteenths with octave jumps and accents
            pat = [0, 0, 12, 0, 0, 10, 0, 12, 0, 0, 7, 0, 12, 0, 3, 0]
            for k in range(int(units * 2)):
                trk.note(t0 + k * u8 // 2, r + pat[k % 16], u8 // 2 - 1, vel + (14 if k % 4 == 2 else 0))
        elif style == 'half':
            half = max(1, int(units / 2))
            trk.note(t0, r, half * u8 - 2, vel + 6)
            trk.note(t0 + half * u8, fifth - 12 if fifth - 12 >= s.bass_base - 5 else fifth, half * u8 - 2, vel)
        elif style == 'tumbao':    # latin: anticipated root on the and of 2 and on 4
            for off, n, d in ((1.5, r, 1), (3, fifth, 1), (5.5, r, 1), (7, fifth, 1)):
                if off < units:
                    trk.note(t0 + int(off * u8), n, int(d * u8) - 2, vel)
        elif style == 'waltz':     # one root per bar and the fifth on beat 3
            trk.note(t0, r, s.beat_units * u8 - 2, vel + 6)
            if len(s.beats) >= 3:
                trk.note(t0 + s.beats[2] * u8, fifth - 12, s.beat_units * u8 - 2, vel - 4)
        elif style == 'six8':      # 12/8: dotted quarter, eighth pickup
            for k in range(0, int(units), 6):
                trk.note(t0 + k * u8, r, 4 * u8 - 2, vel + 6)
                trk.note(t0 + (k + 4) * u8, fifth - 12, u8 - 1, vel - 6)
                trk.note(t0 + (k + 5) * u8, r + 12 if k else third, u8 - 1, vel - 6)
        elif style == 'seven':     # 7/8: 2+2+3
            for off, n, d in ((0, r, 2), (2, r + 12, 2), (4, fifth, 1), (5, r, 1), (6, r + 12, 1)):
                trk.note(t0 + off * u8, n, d * u8 - 2, vel + (8 if off == 0 else 0))
        elif style == 'disco':     # octaves on the offbeat eighths
            for k in range(int(units)):
                trk.note(t0 + k * u8, r + (12 if k % 2 else 0), u8 - 2, vel + (6 if k % 2 else 0))
        del nxt


def k_odd(bar):
    return bar % 2 == 1


def drum_bar(s, trk, bar, style, fill=False, crash=False):
    t0 = s.t(bar)
    u8 = s.tpu
    S = u8 // 2
    n = s.units

    def hit(u, note, vel, d=None):
        trk.note(t0 + int(u * u8), note, d or S, vel)

    if crash:
        hit(0, CRASH, 108, 2 * u8)
    if style == 'rock':
        for k in range(n):
            hit(k, HIHAT, 52 if k % 2 == 0 else 40)
        for b in (0, 4.5 if n >= 8 else None):
            if b is not None:
                hit(b, KICK, 104)
        hit(2, SNARE, 100)
        hit(6, SNARE, 100)
        hit(5, KICK, 88)
    elif style == 'metal':     # double kick in sixteenths, snare on 2 and 4
        for k in range(n * 2):
            hit(k / 2, KICK, 92 if k % 2 == 0 else 78)
        for b in (2, 6):
            hit(b, SNARE, 108)
        for k in range(0, n, 2):
            hit(k, CRASH if k == 0 and crash else RIDE, 62)
    elif style == 'punk':      # fast: kick/snare alternate every eighth, open hats
        for k in range(n):
            hit(k, KICK if k % 2 == 0 else SNARE, 100 if k % 2 == 0 else 94)
            hit(k, OPEN_HAT if k % 4 == 1 else HIHAT, 50)
    elif style == 'dnb':       # breakbeat: kick 1 and the and of 3, snare 2 and 4, sixteenth hats
        for k in range(n * 2):
            hit(k / 2, HIHAT, 46 if k % 2 == 0 else 34)
        for u, note, v in ((0, KICK, 108), (2, SNARE, 104), (3.5, KICK, 92), (4.5, KICK, 96), (6, SNARE, 104),
                           (7.5, SNARE, 60)):
            hit(u, note, v)
    elif style == 'halftime':  # heavy: kick 1, snare 3, big
        hit(0, KICK, 112)
        hit(1.5, KICK, 88)
        hit(4, SNARE, 112)
        hit(4, CLAP, 84)
        hit(5.5, KICK, 90)
        for k in range(0, n, 2):
            hit(k, RIDE, 54)
    elif style == 'trap':      # halftime with hi-hat rolls
        hit(0, KICK, 112)
        hit(3, KICK, 96)
        hit(4, CLAP, 104)
        hit(4, SNARE, 90)
        hit(6.5, KICK, 92)
        for k in range(n * 2):
            if k in (12, 13, 14, 15):
                for r in range(2):
                    trk.note(t0 + k * S + r * S // 2, HIHAT, S // 2, 48 + r * 6)
            else:
                hit(k / 2, HIHAT, 50 if k % 2 == 0 else 36)
    elif style == 'swing':     # ride swing pattern, kick feathers, snare comping
        for b in range(0, n, 2):
            hit(b, RIDE, 64)
            if b in (2, 6):
                hit(b, HIHAT, 46)
                trk.note(t0 + b * u8 + int(u8 * 1.33), RIDE, S, 50)
        hit(0, KICK, 72)
        hit(4, KICK, 66)
        hit(3.33, SNARE, 54)
        hit(7.33, SNARE, 64)
    elif style == 'disco':     # four on the floor, open hats on the offbeat, clap 2 and 4
        for b in range(0, n, 2):
            hit(b, KICK, 108)
            hit(b + 1, OPEN_HAT, 56)
        for b in (2, 6):
            hit(b, CLAP, 96)
            hit(b, SNARE, 70)
        for k in range(n * 2):
            if k % 4 in (1, 3):
                hit(k / 2, HIHAT, 32)
    elif style == 'industrial':  # four on the floor, clap, sixteenth hats
        for b in range(0, n, 2):
            hit(b, KICK, 112)
        hit(2, CLAP, 100)
        hit(6, CLAP, 100)
        hit(7.5, KICK, 84)
        for k in range(n * 2):
            hit(k / 2, HIHAT, 44 if k % 2 else 30)
    elif style == 'march':
        for b in range(0, n, 2):
            hit(b, KICK if b % 4 == 0 else ORCH_SNARE, 98)
            hit(b + 1, ORCH_SNARE, 64)
            hit(b + 1.5, ORCH_SNARE, 56)
        hit(6, CRASH if crash else ORCH_SNARE, 90)
    elif style == 'tribal':    # toms and kick, no snare
        for u, note, v in ((0, KICK, 110), (1, TOMS[4], 84), (1.5, TOMS[4], 70), (2, TOMS[2], 92), (3, TOMS[5], 96),
                           (4, KICK, 104), (5, TOMS[3], 84), (6, TOMS[1], 90), (6.5, TOMS[2], 80), (7, TOMS[4], 96)):
            if u < n:
                hit(u, note, v)
    elif style == 'tango':
        for u, note, v in ((0, KICK, 104), (1.5, SNARE, 66), (2, KICK, 96), (4, KICK, 100), (6, SNARE, 92), (7, SNARE, 70)):
            hit(u, note, v)
        for k in range(0, n, 2):
            hit(k, TAMB, 48)
    elif style == 'waltz':     # 3/4: kick on 1, snare + hat on 2 and 3
        hit(0, KICK, 104)
        for b in s.beats[1:]:
            hit(b, SNARE, 72)
            hit(b, HIHAT, 50)
        hit(s.beats[-1] + 1, KICK, 70)
    elif style == 'fastwaltz':  # 3/4 driven: hats on every eighth, snare on 3
        for k in range(n):
            hit(k, HIHAT, 50 if k % 2 == 0 else 36)
        hit(0, KICK, 108)
        hit(3, KICK, 80)
        hit(4, SNARE, 100)
    elif style == 'six8':      # 12/8: kick 1 and 7 (of 12), snare 4 and 10
        for k in range(n):
            hit(k, HIHAT, 50 if k % 3 == 0 else 34)
        hit(0, KICK, 108)
        hit(6, KICK, 98)
        hit(8, KICK, 80)
        hit(3, SNARE, 100)
        hit(9, SNARE, 100)
    elif style == 'gallop68':  # 12/8 driving: toms on the triplets
        for k in range(n):
            hit(k, KICK if k % 3 == 0 else TOMS[2 + k % 3], 104 if k % 3 == 0 else 74)
        hit(3, SNARE, 104)
        hit(9, SNARE, 104)
    elif style == 'seven':     # 7/8: 2+2+3
        for u, note, v in ((0, KICK, 108), (2, SNARE, 98), (4, KICK, 100), (5, KICK, 80), (6, SNARE, 96)):
            hit(u, note, v)
        for k in range(n):
            hit(k, HIHAT, 44)
    elif style == 'samba':
        for k in range(n * 2):
            hit(k / 2, HIHAT, 40 if k % 4 else 52)
        for u in (0, 1.5, 2, 3.5, 4, 5.5, 6, 7.5):
            hit(u, KICK, 92 if u % 2 == 0 else 72)
        for u in (1, 3, 4.5, 6.5):
            hit(u, SNARE, 70)
    elif style == 'blast':     # blast beat: kick and snare on every sixteenth pair
        for k in range(n * 2):
            hit(k / 2, KICK if k % 2 == 0 else SNARE, 96 if k % 2 == 0 else 86)
            if k % 2 == 0:
                hit(k / 2, RIDE, 54)
    elif style == 'shuffle':   # triplet feel in 4/4
        for b in range(0, n, 2):
            hit(b, HIHAT, 54)
            trk.note(t0 + b * u8 + int(u8 * 1.33), HIHAT, S, 40)
        hit(0, KICK, 100)
        hit(4, KICK, 96)
        trk.note(t0 + 5 * u8 + int(u8 * 0.33), KICK, S, 80)
        hit(2, SNARE, 96)
        hit(6, SNARE, 96)
    elif style == 'light':     # encounter: kick, hat and a soft snare
        for k in range(n):
            hit(k, HIHAT, 40 if k % 2 else 48)
        hit(0, KICK, 92)
        if n >= 8:
            hit(4, KICK, 84)
            hit(2, SNARE, 72)
            hit(6, SNARE, 72)
        else:
            hit(s.beats[-1], SNARE, 70)
    if fill:                   # fill into the next section
        start = max(0, n - 4)
        for k in range(8):
            u = start + k * 0.5
            if u < n:
                trk.note(t0 + int(u * u8), [SNARE, SNARE, TOMS[0], TOMS[1], TOMS[2], TOMS[3], TOMS[4], TOMS[5]][k], S,
                         82 + k * 4)


def perc_part(s, trk, bar, style):
    t0 = s.t(bar)
    u8 = s.tpu
    if style == 'taiko':
        for u, v in ((0, 118), (3, 90), (4, 104), (6, 96), (6.5, 84), (7, 110)):
            if u < s.units:
                trk.note(t0 + int(u * u8), 48, u8, v)
    elif style == 'conga':
        for u, p, v in ((0, 60, 90), (1, 67, 70), (1.5, 67, 64), (3, 60, 84), (4, 67, 76), (5, 60, 70), (6, 67, 86), (7, 60, 70)):
            if u < s.units:
                trk.note(t0 + int(u * u8), p, u8 // 2, v)
    elif style == 'clap':
        for b in (2, 6):
            if b < s.units:
                trk.note(t0 + b * u8, 60, u8, 96)
    elif style == 'ridebell':
        for k in range(0, s.units, 2):
            trk.note(t0 + (k + 1) * u8, 60, u8 // 2, 70)
    elif style == 'gamelan':
        for k in range(s.units):
            trk.note(t0 + k * u8, s.key.pitch(1 + (k * 2) % 5, s.key.tonic_near(72)), u8, 54 + (10 if k % 2 == 0 else 0))


# ------------------------------------------------------------------ the songs
def build_lead_a(s, spec):
    """16 bars out of the 4-bar motif: statement, sequence, climax, return with a half cadence."""
    m = [to_bar(s.units, parse_bar(b)) for b in spec['motif']]
    k = spec.get('seq', 1)
    U = s.units
    bars = [m[0], m[1], m[2], m[3],
            shift_bar(m[0], k), shift_bar(m[1], k), m[2], to_bar(U, long_note(1, U - 1)),
            shift_bar(m[0], 2 + k), shift_bar(m[1], 2 + k), shift_bar(invert_bar(m[2]), 2), shift_bar(m[3], 2),
            m[0], m[1], shift_bar(m[2], -1), to_bar(U, long_note(5, U - 2) + [(7, 0, 1), (8, 0, 1)])]
    return bars


def build_lead_b(s, spec):
    b = [to_bar(s.units, parse_bar(x)) for x in spec['b_motif']]
    U = s.units
    run = [(d, 0, U / 8) for d in (1, 2, 3, 4, 5, 6, 7, 8)] if U == 8 else [(d, 0, 1) for d in range(1, U + 1)]
    return [b[0], b[1], shift_bar(b[0], 1), shift_bar(b[1], 1),
            shift_bar(b[0], 3), shift_bar(b[1], 2), to_bar(U, run), to_bar(U, long_note(5, U))]


def build_encounter(s, spec):
    m = [to_bar(s.units, parse_bar(b)) for b in spec['motif']]
    U = s.units
    return [m[0], m[1], shift_bar(m[0], 2), shift_bar(m[1], 2),
            m[2], m[3], shift_bar(m[0], -1), to_bar(U, long_note(5, U))]


def compose(name, spec, encounter=False):
    s = Song(name, spec, encounter)
    U = s.units
    st = spec
    lead_vol = st.get('lead_vol', 100)
    lead_prog = st['lead']
    lead = s.track('lead', lead_prog, lead_vol, 64)
    pad = s.track('pad', st.get('pad', 'strings'), st.get('pad_vol', 58), 84)
    comp = s.track('comp', st['comp'][0], st.get('comp_vol', 72), 44)
    bass = s.track('bass', st['bass'][0], st.get('bass_vol', 84), 64)
    drm = s.track('drums', 'drums', st.get('drum_vol', 84), 64)
    counter = s.track('counter', st.get('counter', 'horn'), st.get('counter_vol', 70), 90) if not encounter else None
    perc = s.track('perc', st['perc'][0], st.get('perc_vol', 76), 40) if st.get('perc') else None
    chip = s.track('chip', st.get('chip', 'sq1'), st.get('chip_vol', 34), 30) if st.get('chip') else None
    arp = s.track('arp', st['arp'][0], st.get('arp_vol', 48), 100) if st.get('arp') else None
    extra = s.track('extra', st.get('extra', 'timp'), st.get('extra_vol', 90), 64) if not encounter else None

    # ---------- the form
    prog_a = st['prog']
    prog_b = st['b_prog']
    intro = st.get('intro', [prog_a[0], prog_a[-1]])
    if encounter:
        sections = [('intro', [intro[-1]])] + [('E', (prog_a * 2)[:8])]
    else:
        form = st.get('form', ['A', 'B', 'A2'])
        sections = [('intro', intro)]
        for f in form:
            if f in ('A', 'A2'):
                sections.append((f, (prog_a * 4)[:16]))
            elif f == 'B':
                sections.append(('B', (prog_b * 2)[:8]))
            elif f == 'C':        # breakdown: the riff alone over a pedal, then a build-up
                sections.append(('C', [prog_a[0]] * 6 + [prog_b[-1]] * 2))
            elif f == 'D':        # solo / bridge: its own progression and motif
                sections.append(('D', (st['d_prog'] * 4)[:8]))
    bars = []
    for sec, prog in sections:
        for p in prog:
            bars.append((sec, p))
    s.chords = [None] * len(bars)
    for i, (sec, p) in enumerate(bars):
        s.set_chords(i, p)
        s.sections.append(sec)
    loop_start = len(sections[0][1])
    nbars = len(bars)

    # ---------- melodies
    lead_a = build_lead_a(s, st)
    lead_b = build_lead_b(s, st)
    lead_d = build_lead_b(s, dict(st, b_motif=st['d_motif'])) if 'D' in st.get('form', ()) else None
    enc = build_encounter(s, st) if encounter else None
    lb = s.lead_base + st.get('lead_shift', 0)
    hi = lb + 24
    sec_pos = {}
    for i, sec in enumerate(s.sections):
        pos = sec_pos.get(sec + str(_sec_index(s.sections, i)), 0)
        sec_pos[sec + str(_sec_index(s.sections, i))] = pos + 1
        start_of_section = i == 0 or s.sections[i - 1] != sec
        end_of_section = i == nbars - 1 or s.sections[i + 1] != sec
        if sec == 'intro':
            mel = to_bar(U, parse_bar(st['intro_mel'][i % len(st['intro_mel'])])) if st.get('intro_mel') else None
            if mel:
                s.play_melody(lead, i, mel, lead_vol + 6, lb, gate=0.8, snap=False, high=hi)
        elif sec == 'E':
            s.play_melody(lead, i, enc[pos], lead_vol - 4, lb, gate=0.85, high=hi)
            if chip and pos >= 4:
                s.play_melody(chip, i, enc[pos], 64, lb + 12, gate=0.5, high=hi + 12)
        elif sec in ('A', 'A2'):
            s.play_melody(lead, i, lead_a[pos], lead_vol, lb, gate=st.get('gate', 0.9), high=hi)
            if chip and (sec == 'A2' or pos >= 8):
                s.play_melody(chip, i, lead_a[pos], 64, lb + 12, gate=0.5, high=hi + 12)
            if sec == 'A2' and counter:   # a third (in the scale) below the melody
                s.play_melody(counter, i, shift_bar(lead_a[pos], -2), 72, lb, gate=0.85, snap=False, high=hi)
            if sec == 'A2' and pos >= 8 and not chip and st.get('double', True):   # last chorus: octave up
                s.play_melody(pad, i, lead_a[pos], 60, lb + 12, gate=0.8, high=hi + 12)
        elif sec == 'B':
            if start_of_section and st.get('lead_b'):
                lead.program(s.t(i), P[st['lead_b']])
            s.play_melody(lead, i, lead_b[pos], lead_vol + 4, lb, gate=0.92, high=hi)
            if counter and pos >= 4:
                s.play_melody(counter, i, shift_bar(lead_b[pos], -7), 70, lb, gate=0.9, snap=False)
            if end_of_section and st.get('lead_b'):
                lead.program(s.t(i + 1), P[lead_prog])
        elif sec == 'D':
            if start_of_section and st.get('d_lead'):
                lead.program(s.t(i), P[st['d_lead']])
            s.play_melody(lead, i, lead_d[pos], lead_vol + 6, lb + st.get('d_shift', 0), gate=st.get('d_gate', 0.85),
                          high=hi + 12)
            if counter and pos >= 4:   # the counter answers a sixth below
                s.play_melody(counter, i, shift_bar(lead_d[pos], -5), 68, lb, gate=0.9, snap=False, high=hi)
            if end_of_section and st.get('d_lead'):
                lead.program(s.t(i + 1), P[lead_prog])
        elif sec == 'C':
            if counter and pos < 6:   # held long notes over the riff
                n = s.chord_notes(s.chord_at(i, 0), lb, 1)[0]
                counter.note(s.t(i), n, s.bar - 4, 66)

        # ---------- accompaniment
        comp_style = st['comp'][1] if sec not in ('B', 'D') else st.get('%s_comp' % sec.lower(), st['comp'][1])
        quiet = (sec == 'B' and pos < 2) or sec == 'intro' and st.get('quiet_intro')
        if sec == 'C':
            comp_part(s, comp, i, st.get('c_comp', 'arp16'), 74)
        elif not quiet:
            comp_part(s, comp, i, comp_style, 72 if sec != 'E' else 64)
        else:
            comp_part(s, comp, i, 'hold', 60)
        # pad
        if sec in ('B', 'A2', 'C', 'D') or (sec == 'A' and pos >= 8) or sec == 'E':
            for start, units, tok in s.chords[i]:
                ct = s.chord_notes(tok, s.pad_base, 2)
                for n in ct:
                    pad.note(s.t(i, start), n, int(units * s.tpu) - 2, 66)
        # bass
        bstyle = st['bass'][1] if sec not in ('B', 'D') else st.get('%s_bass' % sec.lower(), st['bass'][1])
        if sec == 'C' or (sec == 'B' and pos < 2):
            for start, units, tok in s.chords[i]:
                bass.note(s.t(i, start), s.chord_root(tok, s.bass_base), int(units * s.tpu) - 3, 90)
        elif sec == 'intro' and st.get('quiet_intro'):
            pass
        else:
            bass_part(s, bass, i, bstyle, 92)
        # arpeggio
        if arp and sec in ('A', 'A2', 'C', 'E', 'B', 'D'):
            comp_part(s, arp, i, st['arp'][1], 64)
        # drums
        dstyle = st['drums'] if sec not in ('B', 'C', 'D', 'E') else st.get(sec.lower() + '_drums', st['drums'])
        if sec == 'E':
            dstyle = st.get('e_drums', 'light' if st['drums'] not in ('six8', 'gallop68', 'seven', 'waltz', 'fastwaltz') else st['drums'])
        if sec == 'C' and pos < 4:
            drm.note(s.t(i), KICK, s.tpu, 100)
            if pos == 3:
                for k in range(8):
                    drm.note(s.t(i, U / 2) + k * s.tpu // 2, SNARE, s.tpu // 2, 56 + k * 7)
        elif sec == 'B' and pos < 2:
            drm.note(s.t(i), KICK, s.tpu, 100)
            drm.note(s.t(i, U / 2), KICK, s.tpu, 80)
        elif sec == 'intro':
            if i == loop_start - 1:
                for k in range(U * 2):
                    drm.note(s.t(i) + k * s.tpu // 2, SNARE, s.tpu // 2, 56 + k * 4)
            else:
                drm.note(s.t(i), CRASH if i == 0 else KICK, s.tpu * 2, 104)
        else:
            drum_bar(s, drm, i, dstyle, fill=end_of_section or (pos % 8 == 7), crash=start_of_section or pos % 8 == 0)
        if perc and sec not in ('intro',) and not (sec == 'B' and pos < 2):
            perc_part(s, perc, i, st['perc'][1])
        # timpani / hits
        if extra and sec in ('intro', 'A2', 'C') and st.get('extra', 'timp') == 'timp':
            r = s.chord_root(s.chord_at(i, 0), s.key.tonic_near(40))
            extra.note(s.t(i), r, s.tpu * 2, 104)
            if sec == 'C' and pos >= 6:
                for k in range(U * 2):
                    extra.note(s.t(i) + k * s.tpu // 2, r, s.tpu // 2, 64 + k * 3)
        elif extra and sec in ('A2', 'B', 'C', 'D'):
            for start, units, tok in s.chords[i]:
                ct = s.chord_notes(tok, s.key.tonic_near(60), 2)
                for n in ct:
                    extra.note(s.t(i, start), n, int(units * s.tpu) - 2, 64)

    tempo = [tempo_ev(0, st['bpm'] if not encounter else st.get('enc_bpm', st['bpm'])),
             timesig_ev(0, s.tsn, s.tsd),
             (s.t(loop_start), b'\xff\x06\x01['), (s.t(nbars), b'\xff\x06\x01]')]
    write_midi('sound/songs/midi/%s.mid' % name, list(s.tracks.values()), tempo)


def _sec_index(sections, i):
    """Which occurrence of its section bar i belongs to (A, B, A2 can come more than once)."""
    count, prev = 0, None
    for k in range(i + 1):
        if sections[k] != prev:
            if sections[k] == sections[i]:
                count += 1
            prev = sections[k]
    return count


def main():
    from battle_themes_v4 import THEMES, ENCOUNTERS
    write_voicegroup()
    for name, spec in THEMES.items():
        if len(spec['motif']) != 4 or len(spec['b_motif']) != 2:
            raise SystemExit('%s: motif needs 4 bars, b_motif 2' % name)
        if 'D' in spec.get('form', ()) and (len(spec.get('d_motif', ())) != 2 or not spec.get('d_prog')):
            raise SystemExit('%s: section D needs d_motif (2 bars) and d_prog' % name)
        compose('mus_tm_vs_' + name, spec)
        if name in ENCOUNTERS:
            compose('mus_tm_enc_' + name, dict(spec, **ENCOUNTERS[name]), encounter=True)
    for name, spec in ENCOUNTERS.items():
        if name not in THEMES:
            compose('mus_tm_enc_' + name, spec, encounter=True)
    print('battle music v4 written:', len(THEMES), 'battle themes,', len(ENCOUNTERS), 'encounter themes')


if __name__ == '__main__':
    main()
