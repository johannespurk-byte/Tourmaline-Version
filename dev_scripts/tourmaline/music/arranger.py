"""Tourmaline: arranges the battle and encounter themes (the tunes are in themes.py, run make_battle_music.py).

A theme is a tune written by hand in scale degrees; everything around it is made here: harmony (found for the tune),
intro, bass, drums with fills, guitar, brass answers in the long notes, echo and arpeggios of the GBA channels.

Tune:  one string per bar, 'degree:length' with lengths in eighths. 8 = tonic an octave up, 0 = the step below the tonic,
'#7' / 'b2' alter a note, 'r' = rest, '-' = hold the note before.
Form:  intro, A (first time bare), A with second voice and answers, B, C (break, in another key), A' high, loop.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from make_music import Track, write_midi, tempo_ev, timesig_ev, TPQ  # noqa: E402

E, S = TPQ // 2, TPQ // 4  # eighth, sixteenth

SCALES = {
    'major': [0, 2, 4, 5, 7, 9, 11], 'lydian': [0, 2, 4, 6, 7, 9, 11], 'mixolydian': [0, 2, 4, 5, 7, 9, 10],
    'dorian': [0, 2, 3, 5, 7, 9, 10], 'aeolian': [0, 2, 3, 5, 7, 8, 10], 'phrygian': [0, 1, 3, 5, 7, 8, 10],
    'harmonic': [0, 2, 3, 5, 7, 8, 11], 'phrydom': [0, 1, 4, 5, 7, 8, 10], 'hungarian': [0, 2, 3, 6, 7, 8, 11],
    'locrian': [0, 1, 3, 5, 6, 8, 10],
}
PC = {'C': 0, 'C#': 1, 'Db': 1, 'D': 2, 'D#': 3, 'Eb': 3, 'E': 4, 'F': 5, 'F#': 6, 'Gb': 6, 'G': 7,
      'G#': 8, 'Ab': 8, 'A': 9, 'A#': 10, 'Bb': 10, 'B': 11}
MINOR = ('dorian', 'aeolian', 'phrygian', 'harmonic', 'hungarian', 'locrian')
# chords that may be found for a tune: (semitones above the tonic, 'm' / 'M', how gladly)
CH_MINOR = [(0, 'm', .5), (8, 'M', .45), (10, 'M', .45), (5, 'm', .3), (7, 'M', .2), (3, 'M', .3), (7, 'm', .1), (1, 'M', -.15), (2, 'd', -.4)]
CH_MAJOR = [(0, 'M', .5), (5, 'M', .45), (7, 'M', .4), (9, 'm', .4), (2, 'm', .3), (4, 'm', .2), (10, 'M', .0), (8, 'M', -.1)]
# who keeps playing when all 12 voices are in use. Never above 1: the sound effects begin at 2, and what is lower than the music is swallowed
PRIORITY = dict(lead=1, bass=1, drums=1, guitar=0, second=0, hits=0, answer=0, pad=0, sq1=0, sq2=0)
# instruments that can hold a note and let it swing
SINGERS = {'overdrive', 'fretless', 'strings', 'choir', 'voice', 'trumpet', 'horn', 'oboe', 'flute', 'shaku', 'whistle', 'accordion', 'sqs', 'saw', 'brass', 'sq25', 'sq50'}
IV = {'m': (0, 3, 7), 'M': (0, 4, 7), 'd': (0, 3, 6)}

# ------------------------------------------------------------------ instruments (voice group tourmaline_v5)
P = dict(drums=0, piano=1, epiano=4, glock=9, xylo=13, bell=14, organ=16, church=19, accordion=21, nylon=24, overdrive=29,
         fretless=35, slap=36, synth=38, acid=39, pizz=45, harp=46, timp=47, strings=48, choir=52, voice=54, trumpet=56,
         tuba=58, horn=60, conga=63, oboe=68, flute=73, shaku=77, whistle=78, sq50=80, sq25=81, wave=82, sq12=83, sqs=84,
         koto=107, gamelan=114, taiko=116, ridebell=122, noise=127,
         power=30, chug=31, bass=33, finger=34, saw=85, brass=61, hit=55)
KICK, CLAP, SNARE, ORCH, HAT, OHAT, TAMB, CRASH, RIDE = 36, 39, 38, 40, 42, 46, 54, 49, 51
TOMS = [50, 48, 47, 45, 43, 41]

# 16 steps each: kick, snare, closed hat, open hat. X = loud, x = normal, . = nothing, o = ghost note
GROOVES = {
    'drive':  ('X.....x.X.x.....', '....X..o.o..X..o', 'x.x.x.x.x.x.x.x.', '..............x.'),
    'rush':   ('X..x..x.X..x..x.', '....X.....o.X...', 'xoxoxoxoxoxoxoxo', '................'),
    'gallop': ('X.xxX.xxX.xxX.xx', '....X.......X...', 'x...x...x...x...', '..x...x...x...x.'),
    'metal':  ('XxXxXxXxXxXxXxXx', '....X.......X...', '................', 'x...x...x...x...'),
    'punk':   ('X..xX...X..xX...', '..X...X...X...X.', 'x...x...x...x...', '................'),
    'half':   ('X.....x...x.....', '........X......o', 'x.x.x.x.x.x.x.x.', '................'),
    'march':  ('X...x...X...x...', '..xxX.xx..xxXxxx', '................', '................'),
    'dance':  ('X...X...X...X...', '....X.......X...', '..x...x...x...x.', '..X...X...X...X.'),
    'dnb':    ('X.........X.....', '....X..o.o..X...', 'x.x.x.x.x.x.x.x.', '................'),
    'funk':   ('X..x..x...x..x..', '....X..o.o..X..o', 'xxxxxxxxxxxxxxxx', '......x.......x.'),
    'tribal': ('X..x..X...x.X...', '................', '..x...x...x...x.', '................'),
    'soft':   ('X.......x.......', '....o.......o...', 'o.o.o.o.o.o.o.o.', '................'),
    'none':   ('................',) * 4,
}
# bass: R root, r root soft, O octave up, 5 fifth, 3 third, 7 seventh, a step towards the next chord. 16 steps
BASSES = {
    'drive':  'R.R.R.R.R.R.R.a.',
    'octave': 'R.O.R.O.R.O.R.O.',
    'gallop': 'R.rrR.rrR.rrR.rr',
    'classic': 'R.rRO.R.R.rR5.a.',
    'sync':   'R..R..R.R..R..5.',
    'run':    'R.rrO.rrR.5.O.a.',
    'pump':   '..R...R...R...R.',
    'funk':   'R..O..R.r.O.7.O.',
    'long':   'R...............',
    'half':   'R.......5.......',
    'pulse':  'RrrrRrrrRrrrRrrr',
    'latin':  'R.....5...O.....',
}
# guitar / chords: X long accent, x short, m palm mute. 16 steps
RIFFS = {
    'chug':   'X.mmX.mmX.mmX.X.',
    'gallop': 'm.mmm.mmm.mmX...',
    'stabs':  'X..X..X.....X...',
    'sync':   'X.....X...X.....',
    'long':   'X...............',
    'eighth': 'm.m.X.m.m.m.X.m.',
    'off':    '..x...x...x...x.',
    'tresillo': 'X.....X.....X...',
}


def melody(bars):
    """-> [(start, length, degree, alteration)] in eighths, and the length of the whole"""
    out, t = [], 0.0
    for bar in bars:
        for tok in bar.split():
            n, d = tok.split(':')
            d = float(d)
            if n == '-':
                s, l, g, a = out[-1]
                out[-1] = (s, t + d - s, g, a)
            elif n != 'r':
                a = 1 if n[0] == '#' else -1 if n[0] == 'b' else 0
                out.append((t, d, int(n.lstrip('#b')), a))
            t += d
    return out, t


class Theme:
    def __init__(self, name, s):
        self.name, self.s = name, s
        self.root = PC[s['key']]
        self.scale = SCALES[s['mode']]
        self.minor = s['mode'] in MINOR
        self.bar = s.get('bar', 8) * E         # length of a bar in ticks
        self.nb = s.get('bar', 8)              # in eighths
        self.b = 0                             # the bar that is written now
        self.shift = 0                         # key of the section
        lead = s.get('lead', 'trumpet')
        self.tr = {}
        self.now = {'lead': s.get('lead', 'trumpet'), 'second': s.get('second', 'strings'), 'answer': s.get('answer', 'horn')}
        self.lfo = set()
        for ch, (n, prog, vol, pan) in enumerate((
                ('lead', lead, 127, 64), ('second', s.get('second', 'strings'), 100, 46), ('answer', s.get('answer', 'horn'), 104, 82),
                ('guitar', s.get('guitar', 'power'), s.get('guitar_vol', 68), 88), ('pad', s.get('pad', 'strings'), 70, 40),
                ('bass', s.get('bass', 'bass'), 112, 64), ('drums', 'drums', 94, 64), ('sq1', s.get('chip', 'sq25'), 58, 30),
                ('sq2', 'sq50', 50, 98), ('hits', 'timp', 112, 64))):
            self.tr[n] = Track(ch, P[prog], vol, pan, n)
            self.tr[n].cc(0, 33, PRIORITY[n])  # who keeps playing when all 12 voices are in use

    # ---- pitches
    def pitch(self, deg, acc=0, base=None):
        o, i = divmod(deg - 1, 7)
        base = self.s.get('base', 58) if base is None else base
        tonic = base + ((self.root - base) % 12)
        return tonic + 12 * o + self.scale[i] + acc + self.shift

    def near(self, pc, low):
        """the lowest note of this pitch class that is not below low"""
        return low + ((pc + self.root + self.shift - low) % 12)

    # ---- harmony
    def harmonise(self, bars, halves=False, last=None):
        """One chord for each bar (or half bar) that fits the tune, the best way through all of them."""
        mel, _ = melody(bars)
        step = self.nb / 2 if halves else self.nb
        n = int(round(sum(self.nb for _ in bars) / step))
        cands = CH_MINOR if self.minor else CH_MAJOR
        extra = [(1, 'M', .1)] if self.s['mode'] in ('phrygian', 'phrydom') else []
        cands = [c for c in cands if not (extra and c[0] == 1)] + extra
        if self.s['mode'] == 'phrydom':
            cands = [(0, 'M', .5)] + [c for c in cands if c[0] != 0]
        score = []
        for i in range(n):
            a, b = i * step, (i + 1) * step
            row = []
            for r, q, like in cands:
                v = like
                tones = [(r + x) % 12 for x in IV[q]]
                for s, l, g, acc in mel:
                    d = min(s + l, b) - max(s, a)
                    if d <= 0:
                        continue
                    w = d * (1.4 if s == a else 1.0) / step
                    pc = (self.scale[(g - 1) % 7] + acc) % 12
                    if pc in tones:
                        v += 2.0 * w
                    elif (pc - 1) % 12 in tones:
                        v -= 2.2 * w
                    elif (pc - 2) % 12 == tones[0] or (pc - 10) % 12 == tones[0]:
                        v -= .1 * w
                    else:
                        v -= .8 * w
                if i == 0 and r == 0:
                    v += .8
                if i == n - 1:
                    if last == 'dom':
                        v += {7: 1.2 if q == 'M' else .2, 10: .6, 1: .5}.get(r, 0)
                    elif r == 0:
                        v += .5
                row.append(v)
            score.append(row)

        def move(p, c):
            if p == c:
                return -.35 * (2 if halves else 1)
            d = (cands[c][0] - cands[p][0]) % 12
            return {5: .25, 7: .1, 2: .2, 10: .15, 8: .1, 9: .1, 1: .05, 3: .1, 4: .05, 11: .1}.get(d, -.4)
        best = [list(score[0])]
        back = []
        for i in range(1, n):
            row, bk = [], []
            for c in range(len(cands)):
                k = max(range(len(cands)), key=lambda p: best[-1][p] + move(p, c))
                bk.append(k)
                row.append(best[-1][k] + move(k, c) + score[i][c])
            best.append(row)
            back.append(bk)
        c = max(range(len(cands)), key=lambda x: best[-1][x])
        path = [c]
        for bk in reversed(back):
            path.append(bk[path[-1]])
        out = [cands[x][:2] for x in reversed(path)]
        return [(out[2 * i], out[2 * i + 1]) if halves else (out[i], out[i]) for i in range(len(bars))]

    # ---- the parts
    def t(self, bar=0, step=0.0):
        """tick; step counts sixteenths"""
        return int((self.b + bar) * self.bar + step * S)

    def tune(self, tr, bars, vel=112, up=0, third=False, gate=.94, at=0, delay=0, min_len=0, prog=None):
        mel, _ = melody(bars)
        T = self.tr[tr]
        if prog:
            T.program(self.t(at), P[prog])
        # played, not typed: louder where the tune climbs, a breath of vibrato on long notes, a grace note before a leap
        low = [self.pitch(g, a) for _, _, g, a in mel]
        middle, before = (sum(low) / len(low) if low else 0), None
        alive = tr in ('lead', 'second', 'answer')
        sings = alive and (prog or self.now.get(tr)) in SINGERS
        if prog:
            self.now[tr] = prog
        if alive and tr not in self.lfo:
            self.lfo.add(tr)
            T.cc(0, 21, 44)
        for s, l, g, a in mel:
            if l < min_len:
                continue
            if third:
                g, a = g - 2, 0
            p = self.pitch(g, a) + up
            while p > 96:
                p -= 12
            n = max(3, int(l * E * gate) - (1 if l >= 1 else 0))
            v = vel + (6 if s % self.nb == 0 else 0) - (8 if l < 1 else 0)
            v += max(-9, min(8, int((self.pitch(g, a) + (3 if third else 0) - middle) * .8)))
            t = self.t(at) + int(s * E) + delay
            if sings and not third and tr == 'lead' and l >= 2 and before is not None and p - before >= 4 and s % (4 * self.nb) >= self.nb and s % self.nb == 0:
                T.note(t, self.pitch(g - 1, 0) + up if p - self.pitch(g - 1, 0) - up in (1, 2) else p - 1, 2, v - 14)
                T.note(t + 3, p, n - 3, v)
            else:
                T.note(t, p, n, v)
            if sings and l >= 3:
                T.cc(t + n // 3, 1, 5)
                T.cc(t + n, 1, 0)
            before = p

    def answers(self, tr, bars, chords, vel=88, low=57, at=0):
        """short figures in the long notes and rests of the tune"""
        mel, total = melody(bars)
        T = self.tr[tr]
        ends = [m[0] for m in mel[1:]] + [total]
        k = 0
        for (s, l, g, a), e in zip(mel, ends):
            if e - s < 3:
                continue
            a0 = s + (2 if e - s >= 4 else 1)
            n = int(e - a0)
            ch = chords[min(len(chords) - 1, int(a0 // self.nb))][1 if a0 % self.nb >= self.nb / 2 else 0]
            tones = sorted(self.near((ch[0] + x) % 12, low) for x in IV[ch[1]])
            tones += [x + 12 for x in tones]
            figs = ([0, 1, 2, 3, 4, 3, 2, 3], [3, 2, 1, 2, 3, 4, 5, 4], [2, 3, 4, 2, 3, 4, 5, 3])
            fig = figs[k % 3]
            k += 1
            if n >= 2:
                for j in range(min(n * (2 if n <= 2 else 1), 6)):
                    d = E // 2 if n <= 2 else E
                    T.note(self.t(at) + int(a0 * E) + j * d, tones[fig[j]], d - 1, vel + 2 * j)
            else:
                T.note(self.t(at) + int(a0 * E), tones[2], E - 1, vel)

    def pads(self, tr, chords, vel=74, low=55, at=0, pulse=0):
        T = self.tr[tr]
        for i, pair in enumerate(chords):
            parts = [(0, self.bar, pair[0])] if pair[0] == pair[1] else [(0, self.bar // 2, pair[0]), (self.bar // 2, self.bar - self.bar // 2, pair[1])]
            for o, l, (r, q) in parts:
                for x in IV[q][:2]:  # the fifth is in the guitar
                    p = self.near((r + x) % 12, low)
                    if pulse:
                        for k in range(0, l, pulse):
                            T.note(self.t(at + i) + o + k, p, pulse - 2, vel + (8 if k % (2 * E) == 0 else -6))
                    else:
                        T.note(self.t(at + i) + o, p, l - 2, vel)

    def bassline(self, chords, pat, vel=112, at=0, following=None):
        T = self.tr['bass']
        pat = BASSES[pat]
        steps = self.nb * 2
        pat = (pat * 2)[:steps] if steps != 16 else pat
        low = self.s.get('bass_low', 33)
        for i, pair in enumerate(chords):
            nxt = chords[i + 1][0] if i + 1 < len(chords) else following or pair[0]
            for k, c in enumerate(pat):
                if c == '.':
                    continue
                r, q = pair[1 if k * 2 >= steps else 0]
                p = self.near(r, low)
                goal = self.near(nxt[0], low)
                p += {'R': 0, 'r': 0, 'O': 12, '5': 7 if q != 'd' else 6, '3': IV[q][1], '7': 10}.get(c, 0)
                if c == 'a':
                    p = p + 7 if goal == p else goal + (1 if goal < p else -1)
                l = 1
                while k + l < steps and pat[k + l] == '.':
                    l += 1
                T.note(self.t(at + i, k), p, max(4, int(l * S * (.8 if l < 6 else .97))), vel - (16 if c == 'r' else 0) + (6 if k == 0 else 0))

    def riff(self, chords, pat, vel=100, at=0, low=43, voices=1):
        """the guitar: the sample is a whole power chord, so one note is enough"""
        T = self.tr['guitar']
        pat = RIFFS[pat]
        steps = self.nb * 2
        pat = (pat * 2)[:steps] if steps != 16 else pat
        for i, pair in enumerate(chords):
            for k, c in enumerate(pat):
                if c == '.':
                    continue
                r, q = pair[1 if k * 2 >= steps else 0]
                p = self.near(r, low)
                l = 1
                while k + l < steps and pat[k + l] == '.':
                    l += 1
                t = self.t(at + i, k)
                if self.s.get('guitar', 'power') == 'power':
                    T.program(t, P['chug' if c == 'm' else 'power'])
                    T.note(t, p, l * S - 1 if c != 'x' else 5, vel - (4 if c == 'm' else 0))
                else:
                    for x in IV[q]:
                        T.note(t, self.near((r + x) % 12, low + 12), l * S - 1 if c == 'X' and l > 2 else 6, vel - 18)

    def groove(self, name, nbars, at=0, fill=True, crash=True, vel=1.0):
        T = self.tr['drums']
        k, s, h, o = GROOVES[name]
        steps = self.nb * 2
        V = {'X': 118, 'x': 98, 'o': 52}
        if self.nb in (12, 6):     # 12/8, 3/4 and 6/8: groups of three eighths
            g = 'X.....x.....X...x.......' if self.nb == 12 else 'X.......x...'
            k = g
            s = '......X...........X..o..' if self.nb == 12 else '....X...X...'
            h, o = 'x.x.x.' * 4, '.' * 24
        elif self.nb == 7:
            k, s, h, o = 'X.....X...x...', '....X.....X.o.', 'x.x.x.x.x.x.x.', '.' * 14
        for b in range(nbars):
            last = fill and b == nbars - 1
            half = fill and not last and b % 4 == 3
            for i in range(steps):
                if last and i >= steps // 2 or half and i >= steps - 4:
                    continue
                t = self.t(at + b, i)
                for part, key, f in ((k, KICK, 1), (s, SNARE, 1), (h, HAT, .62), (o, OHAT, .66)):
                    c = part[i]
                    if c != '.':
                        T.note(t, key, S if key != OHAT else 2 * S, V[c] * f * vel)
            if last:
                n = steps // 2
                for i in range(n):
                    t = self.t(at + b, steps - n + i)
                    T.note(t, SNARE if i < n // 2 else TOMS[min(5, (i - n // 2) * 6 // max(1, n - n // 2))], S, (78 + 5 * i) * vel)
                    if i % 4 == 0:
                        T.note(t, KICK, S, 104 * vel)
            elif half:
                for i, (key, v) in enumerate(((SNARE, 88), (SNARE, 70), (TOMS[1], 96), (TOMS[3], 104))):
                    T.note(self.t(at + b, steps - 4 + i), key, S, v * vel)
        if crash:
            T.note(self.t(at), CRASH, 8 * S, 106 * vel)
            if nbars >= 8:
                T.note(self.t(at + 4), CRASH, 8 * S, 84 * vel)

    def arps(self, tr, chords, vel=84, low=67, at=0, kind='up', rate=1):
        T = self.tr[tr]
        steps = self.nb * 2 // rate
        fig = {'up': [0, 1, 2, 3], 'down': [3, 2, 1, 0], 'wide': [0, 2, 1, 2, 3, 2, 1, 2], 'pedal': [0, 3, 0, 2, 0, 3, 0, 1]}[kind]
        for i, pair in enumerate(chords):
            for k in range(steps):
                r, q = pair[1 if k * 2 >= steps else 0]
                tn = sorted(self.near((r + x) % 12, low) for x in IV[q])
                tn.append(tn[0] + 12)
                T.note(self.t(at + i, k * rate), tn[fig[k % len(fig)]], S * rate - 1, vel + (10 if k % 4 == 0 else 0))

    def hits(self, chords, pat='X.......X.......', vel=108, at=0):
        T = self.tr['hits']
        for i, pair in enumerate(chords):
            for k in range(self.nb * 2):
                if pat[k % len(pat)] == '.':
                    continue
                r, _ = pair[1 if k >= self.nb else 0]
                T.note(self.t(at + i, k), self.near(r, 41), 5, vel - (18 if pat[k % len(pat)] == 'x' else 0))

    # ---- intros: each four bars long (two for the short ones)
    def intro(self, kind, first):
        D, H, L, X2, B, G = (self.tr[k] for k in ('drums', 'hits', 'lead', 'second', 'bass', 'guitar'))
        steps = self.nb * 2
        ton = self.pitch(1)
        lowt = self.near(0, self.s.get('bass_low', 33))
        one = ((0, 'M' if not self.minor else 'm'),) * 2
        flat2 = ((1, 'M'),) * 2
        chips = (self.tr['sq1'], self.tr['sq2'])

        def roll(bar, a, b, key=SNARE, v0=50, v1=112):
            for i in range(a, b):
                D.note(self.t(bar, i), key, S, v0 + (v1 - v0) * (i - a) / max(1, b - a))
        if kind in ('fall', 'rise'):
            # two bars of rushing sixteenths, then two bars of hits
            n = 2 * steps
            for i in range(n):
                turn = (0, -1, 1, 0)[i % 4]
                p = (ton + 19 - i * 19 // n + turn) if kind == 'fall' else (ton - 5 + i * 19 // n + turn)
                L.note(self.t(0, i), p, S - 1, 84 + 26 * i // n)
                X2.note(self.t(0, i), p - 12, S - 1, 80 + 26 * i // n)
                chips[0].note(self.t(0, i), p, S - 1, 96)
            D.note(self.t(0), CRASH, 12 * S, 110)
            for k in range(0, n, 8):
                H.note(self.t(0, k), self.near(0, 41), 5, 96 + k)
                B.note(self.t(0, k), lowt, 8 * S - 2, 110)
                G.note(self.t(0, k), lowt + 12, 8 * S - 2, 92)
                D.note(self.t(0, k), KICK, S, 110)
            roll(1, 0, steps)
            self.hitbars(2, (one, flat2 if self.minor else ((10, 'M'),) * 2), 'X..X..X...X.X...')
        elif kind == 'alarm':
            # two notes a half step apart that press forward
            for i in range(4 * steps):
                p = lowt + 12 + (1 if i // 2 % 8 in (3, 6) else 0)
                if i % 2 == 0:
                    B.note(self.t(0, i), p - 12, 2 * S - 2, 108)
                    G.program(self.t(0, i), P['chug'])
                    G.note(self.t(0, i), p, 2 * S - 2, 96)
                    chips[1].note(self.t(0, i), p + 24, 2 * S - 2, 80)
            for b in range(4):
                D.note(self.t(b), KICK, S, 118)
                D.note(self.t(b, 6), KICK, S, 100)
                D.note(self.t(b, 8 if steps > 8 else 4), SNARE, S, 112)
                H.program(self.t(b), P['hit'])
                H.note(self.t(b), self.near(0 if b < 2 else (1 if self.minor else 10) if b == 2 else 7, 48), 6 * S, 108)
            D.note(self.t(0), CRASH, 12 * S, 110)
            for b in (1, 3):
                L.line(self.t(b), ' '.join('r:%d' % x for x in ()), E)
                for j, (d, x) in enumerate(((8, 3), (7, 3), (5, 2))):
                    st = sum((3, 3, 2)[:j]) * 2
                    if st < steps:
                        L.note(self.t(b, st), self.pitch(d), x * E - 2, 104)
                        X2.note(self.t(b, st), self.pitch(d) - 12, x * E - 2, 92)
            roll(3, steps - 8, steps)
        elif kind == 'fanfare':
            # brass calls, then the drums come in
            call = ((1, 0, 3), (1, 3, 1), (5, 4, 4)), ((5, 0, 3), (6, 3, 1), (8, 4, 4)), ((8, 0, 3), (9, 3, 1), (10, 4, 4)), ((9, 0, 2), (8, 2, 2), (7, 4, 4))
            for b, notes in enumerate(call):
                for d, o, l in notes:
                    if o >= self.nb:
                        continue
                    acc = 1 if self.minor and d == 7 and self.scale[6] == 10 else 0
                    for T, u, v in ((L, 0, 110), (X2, -12, 92), (chips[0], 0, 90)):
                        T.note(self.t(b, o * 2), self.pitch(d, acc) + u, l * E - 2, v)
                r = (0, 8 if self.minor else 9, 5, 7)[b]
                H.note(self.t(b), self.near(r, 41), 6, 112)
                H.note(self.t(b, steps - 4), self.near(r, 41), 6, 92)
                B.note(self.t(b), self.near(r, self.s.get('bass_low', 33)), self.bar - 3, 108)
                G.note(self.t(b), self.near(r, 43), self.bar - 3, 88)
                D.note(self.t(b), CRASH, 10 * S, 104 - 6 * b)
                D.note(self.t(b), KICK, S, 116)
                roll(b, steps - 8, steps, ORCH, 50 + 8 * b, 84 + 9 * b)
        elif kind == 'dark':
            # deep octaves and a choir, the pulse grows
            for b in range(4):
                r = (0, 0, 1 if self.minor else 10, 7)[b]
                for i in range(0, steps, 2):
                    B.note(self.t(b, i), self.near(r, 28), 2 * S - 2, 84 + 6 * b + (12 if i == 0 else 0))
                self.tr['pad'].note(self.t(b), self.near(r, 55), self.bar - 2, 78 + 6 * b)
                self.tr['pad'].note(self.t(b), self.near((r + (3 if self.minor and b < 2 else 4)) % 12, 55), self.bar - 2, 78 + 6 * b)
                H.note(self.t(b), self.near(r, 36), 6, 110)
                H.note(self.t(b, 6), self.near(r, 36), 6, 84)
                D.note(self.t(b), KICK, S, 116)
                D.note(self.t(b, 6), KICK, S, 90)
                chips[0].note(self.t(b), self.near(r, 79), S * 2, 90)
                chips[0].note(self.t(b, steps // 2), self.near((r + 7) % 12, 79), S * 2, 84)
            D.note(self.t(0), CRASH, 12 * S, 100)
            roll(2, 0, steps, ORCH, 30, 70)
            roll(3, 0, steps, SNARE, 56, 118)
        elif kind == 'groove':
            # the band starts: drums, then bass, then the guitar
            ch = [one, ((8 if self.minor else 5, 'M'),) * 2, ((10, 'M'),) * 2 if self.minor else ((7, 'M'),) * 2, ((7, 'M'),) * 2]
            self.groove(self.s.get('drums', 'drive'), 4, fill=True)
            self.bassline(ch, self.s.get('bass_a', 'drive'))
            for b in range(4):
                if b >= 2:
                    self.riff([ch[b]], self.s.get('riff_a', 'chug'), at=b)
            self.arps('sq2', ch, 74, kind='pedal')
            for b in (1, 3):
                for j in range(4):
                    L.note(self.t(b, steps - 8 + j * 2), self.pitch((5, 6, 7, 8)[j] if b == 3 else (8, 7, 5, 4)[j]), E - 2, 100)
        self.b += 4

    def hitbars(self, at, chords, pat):
        for i, pair in enumerate(chords):
            for k in range(self.nb * 2):
                if pat[k % 16] == '.' or k >= self.nb * 2:
                    continue
                r, q = pair[0]
                t = self.t(at + i, k)
                l = 3 * S - 2
                self.tr['bass'].note(t, self.near(r, self.s.get('bass_low', 33)), l, 118)
                self.tr['guitar'].note(t, self.near(r, 43), l, 104)
                self.tr['drums'].note(t, KICK, S, 118)
                self.tr['drums'].note(t, SNARE, S, 104)
                self.tr['hits'].program(t, P['hit'])
                self.tr['hits'].note(t, self.near(r, 53), l, 104)
                for x in IV[q]:
                    self.tr['pad'].note(t, self.near((r + x) % 12, 58), l, 96)
                self.tr['lead'].note(t, self.near((r + IV[q][2]) % 12, 65), l, 106)
                self.tr['second'].note(t, self.near((r + IV[q][1]) % 12, 65), l, 96)
            self.tr['drums'].note(self.t(at + i), CRASH, 8 * S, 104)

    # ---- the whole
    def build(self):
        s = self.s
        A, B = s['A'], s['B']
        ha = s.get('halves', False)
        cA = self.harmonise(A, ha, 'dom')
        cB = self.harmonise(B, ha, 'dom')
        self.chords = (cA, cB)
        T = self.tr
        self.intro(s.get('intro', 'fall'), cA[0])
        loop = self.b
        T['hits'].program(self.t(), P['timp'])
        T['lead'].program(self.t(), P[s.get('lead', 'trumpet')])
        dr, bs, rf = s.get('drums', 'drive'), s.get('bass_a', 'classic'), s.get('riff_a', 'chug')

        def section(tune, ch, full, drums=dr, bass=bs, riff=rf, lead=None, up=0, follow=None):
            n = len(tune)
            self.groove(drums, n)
            self.bassline(ch, bass, following=follow)
            if riff:
                self.riff(ch, riff)
            self.tune('lead', tune, prog=lead or s.get('lead', 'trumpet'), up=up)
            self.tune('sq1', tune, 88, up=up, delay=int(1.5 * E) if not full else 0, gate=.7)
            self.hits(ch, s.get('timp', 'X.....x.x.......'))
            if full:
                self.tune('second', tune, 98, third=True, up=up)
                self.answers('answer', tune, ch, 100)
                self.arps('sq2', ch, 80, kind=s.get('arp', 'wide'))
                self.pads('pad', ch, 74)
            else:
                self.tune('second', tune, 90, up=up - 12)
                self.pads('pad', ch, 78, pulse=E if s.get('pulse', True) else 0)
                self.answers('answer', tune, ch, 86)
            self.b += n

        section(A, cA, False, follow=cA[0][0])
        section(A, cA, True, follow=cB[0][0])
        # B: the other tune, broader; its second half has the full band
        self.shift = s.get('b_shift', 0)
        n = len(B)
        lead_b = s.get('lead_b', 'strings')
        h = n // 2
        self.groove(s.get('drums_b', 'half'), h, fill=False)
        self.groove(s.get('drums_b2', dr), n - h, at=h)
        self.bassline(cB, s.get('bass_b', 'octave'), following=cA[0][0])
        self.riff(cB, s.get('riff_b', 'long'))
        self.tune('lead', B, 114, prog=lead_b)
        self.tune('second', B, 96, up=-12, prog=s.get('second_b', 'horn'))
        self.answers('answer', B, cB, 96, low=60)
        self.arps('sq2', cB, 84, kind='up')
        self.tune('sq1', B, 84, gate=.7, delay=E)
        self.pads('pad', cB, 82)
        self.hits(cB, 'X...............')
        self.b += n
        self.shift = 0
        # C: the break. Its own riff or the head of A as call and response, a third higher
        C = s.get('C')
        self.shift = s.get('c_shift', 3 if self.minor else 0)
        if C:
            cC = self.harmonise(C, ha, 'dom')
            n = len(C)
            self.groove(s.get('drums_c', 'rush'), n)
            self.bassline(cC, s.get('bass_c', 'gallop'), following=cA[0][0])
            self.riff(cC, s.get('riff_c', 'gallop'))
            self.tune('lead', C, 114, prog=s.get('lead_c', 'saw'))
            self.tune('second', C, 100, third=True, prog=s.get('lead_c', 'saw'))
            self.tune('sq1', C, 92, up=12, gate=.6)
            self.arps('sq2', cC, 86, kind='down')
            self.pads('pad', cC, 78)
            self.answers('answer', C, cC, 96)
            self.hits(cC, 'X.....X.....X...')
            self.b += n
        else:
            head = A[:2]
            cH = cA[:2]
            for k in range(2):
                self.groove(s.get('drums_c', 'tribal'), 2, fill=False)
                self.bassline(cH, s.get('bass_c', 'gallop'))
                self.riff(cH, s.get('riff_c', 'eighth'))
                self.tune('answer' if k == 0 else 'lead', head, 112, up=-12 if k == 0 else 0, prog='horn' if k == 0 else lead_b)
                self.arps('sq2', cH, 84, kind='pedal')
                self.tune('sq1', head, 80, up=12, gate=.5, delay=2 * E)
                self.hits(cH, 'X..x..X.x..x..X.')
                self.pads('pad', cH, 74)
                self.b += 2
                self.shift += 2 if k == 0 else 0
        self.shift = 0
        # two bars that lead back: a rising run over the dominant with a roll
        steps = self.nb * 2
        dom = ((7, 'M'),) * 2
        for b in range(2):
            for i in range(steps):
                t = self.t(b, i)
                p = self.pitch(1) - 5 + (b * steps + i) * 24 // (2 * steps) + (0, 1, 0, -1)[i % 4]
                T['second'].note(t, p, S - 1, 80 + 18 * (b * steps + i) // steps)
                T['sq1'].note(t, p, S - 1, 84)
                T['drums'].note(t, SNARE if b else ORCH, S, 52 + 32 * (b * steps + i) // steps)
                if i % 4 == 0:
                    T['drums'].note(t, KICK, S, 108)
            T['bass'].note(self.t(b), self.near(7, s.get('bass_low', 33)), self.bar - 2, 116)
            T['guitar'].program(self.t(b), P[s.get('guitar', 'power')])
            T['guitar'].note(self.t(b), self.near(7, 43), self.bar - 2, 100)
            T['hits'].note(self.t(b), self.near(7, 41), 6, 112)
            T['lead'].note(self.t(b), self.pitch(5) if b == 0 else self.pitch(7, 1 if self.scale[6] == 10 else 0), self.bar - 2, 106)
        T['drums'].note(self.t(0), CRASH, 8 * S, 100)
        self.pads('pad', [dom, dom], 84)
        self.b += 2
        T['second'].program(self.t(), P[s.get('second', 'strings')])
        self.write(loop)

    def write(self, loop):
        s = self.s
        # every track starts the loop with its first instrument
        for n, T in self.tr.items():
            if n in ('second', 'answer', 'guitar'):
                T.program(self.t(0) - self.b * self.bar + loop * self.bar, P[s.get(n, {'second': 'strings', 'answer': 'horn', 'guitar': 'power'}[n])])
        num, den = {8: (4, 2), 12: (12, 3), 6: (3, 2), 7: (7, 3)}[self.nb]
        write_midi('sound/songs/midi/%s.mid' % self.name, list(self.tr.values()),
                   [tempo_ev(0, s['bpm']), timesig_ev(0, num, den), (loop * self.bar, b'\xff\x06\x01['), (self.b * self.bar, b'\xff\x06\x01]')])

    def encounter(self):
        """four bars of introduction, then eight bars that come again: the head of A, thin and tense"""
        s = self.s
        A = s['A'][:4] + s['A'][:3] + [s.get('E_end', s['A'][3])]
        ch = self.harmonise(A, s.get('halves', False), 'dom')
        T = self.tr
        steps = self.nb * 2
        lead = s.get('enc_lead', s.get('lead', 'trumpet'))
        T['lead'].program(0, P[lead])
        # one bar: a hit and a pick-up
        r = self.near(0, 41)
        for k in (0, 3, 6):
            T['bass'].note(self.t(0, k), self.near(0, 33), 2 * S, 116)
            T['guitar'].note(self.t(0, k), self.near(0, 43), 2 * S, 96)
            T['drums'].note(self.t(0, k), KICK, S, 116)
            T['drums'].note(self.t(0, k), SNARE, S, 96)
            T['hits'].note(self.t(0, k), r, 5, 108)
        T['drums'].note(self.t(0), CRASH, 8 * S, 98)
        for i in range(8, steps):
            T['drums'].note(self.t(0, i), SNARE, S, 60 + 6 * (i - 8))
            T['second'].note(self.t(0, i), self.pitch(1) - 8 + (i - 8) + (0, 1)[i % 2], S - 1, 92)
        self.b = 1
        self.groove(s.get('enc_drums', s.get('drums', 'drive')), 8)
        self.bassline(ch, s.get('enc_bass', s.get('bass_a', 'classic')), following=ch[0][0])
        self.riff(ch, s.get('enc_riff', 'off'), 92)
        self.tune('lead', A, 108)
        self.tune('second', A[:4], 88, up=-12)
        self.b += 4
        self.tune('second', A[4:], 94, third=True)
        self.b -= 4
        self.answers('answer', A, ch, 90)
        self.arps('sq2', ch, 74, kind=s.get('arp', 'wide'))
        self.tune('sq1', A, 78, gate=.6, delay=int(1.5 * E))
        self.pads('pad', ch, 70)
        self.hits(ch, 'X...............')
        self.b += 8
        T['guitar'].program(self.bar, P[s.get('guitar', 'power')])
        self.write(1)


def write_voices():
    from battle_music_v4 import VOICES, voicegroup_lines
    filler = '\tvoice_square_1 60, 0, 0, 2, 0, 0, 15, 0'
    ds = '\tvoice_directsound 60, 0, DirectSoundWaveData_%s, %d, %d, %d, %d'
    new = {
        0: '\tvoice_keysplit_all voicegroup_tm_drumset',
        30: ds % ('tm_i_power', 255, 253, 200, 150), 31: ds % ('tm_i_chug', 255, 0, 255, 120),
        33: ds % ('tm_i_bass', 255, 250, 190, 120), 34: ds % ('sc88pro_fingered_bass', 255, 253, 0, 149),
        55: ds % ('tm_i_hit', 255, 0, 255, 200), 61: ds % ('tm_i_brass', 200, 251, 200, 140), 85: ds % ('tm_i_saw', 255, 251, 190, 130),
        80: '\tvoice_square_2_alt 60, 0, 2, 0, 2, 9, 1', 81: '\tvoice_square_1_alt 60, 0, 0, 1, 0, 2, 8, 1',
        83: '\tvoice_square_1_alt 60, 0, 0, 0, 0, 2, 9, 1', 84: '\tvoice_square_1_alt 60, 0, 0, 2, 0, 1, 2, 1',
    }
    new[122] = ds % ('tm_waves', 255, 0, 255, 0)  # waves on the beach
    cache, out = {}, ['voice_group tourmaline_v5']
    for prog in range(128):
        if prog in new:
            out.append(new[prog])
        elif prog in VOICES and prog != 55:
            src, what = VOICES[prog]
            cache.setdefault(src, voicegroup_lines(src))
            if isinstance(what, int):
                out.append(cache[src][what].rstrip())
            else:
                out.append([l for l in cache[src] if 'DirectSoundWaveData_' in l and l.split('DirectSoundWaveData_')[1].split(',')[0].endswith(what)][0].rstrip())
        else:
            out.append(filler)
    open('sound/voicegroups/tourmaline_v5.inc', 'w').write('\n'.join(out) + '\n')
    d = [l for l in open('sound/voicegroups/drumsets/rs.inc').read().split('\n')[1:] if 'voice_' in l]
    d += [filler] * (40 - len(d))
    raw = '\tvoice_directsound_no_resample 60, %d, DirectSoundWaveData_%s, 255, %s'

    def put(k, name, pan=64, env='0, 255, 242'):
        d[k - 36] = raw % (pan, name, env)
    put(36, 'tm_i_kick')
    put(38, 'tm_i_snare')
    put(39, 'sc88pro_tr909_hand_clap')
    put(40, 'sc88pro_orchestra_snare')
    put(42, 'tm_i_hat', 80)
    put(46, 'tm_i_ohat', 80)
    put(49, 'tm_i_crash', 46, '0, 255, 230')
    put(51, 'dance_drums_ride_bell', 84)
    put(54, 'sc88pro_tambourine', 40)
    put(57, 'sc88pro_orchestra_cymbal_crash', 78, '246, 0, 216')
    put(63, 'sc88pro_mute_high_conga', 100)
    put(65, 'sc88pro_open_low_conga', 92)
    for k, note, pan in ((41, 50, 40), (43, 53, 50), (45, 56, 60), (47, 60, 70), (48, 63, 78), (50, 67, 86)):
        d[k - 36] = '\tvoice_directsound %d, %d, DirectSoundWaveData_tm_i_tom, 255, 0, 255, 230' % (note, pan)
    open('sound/voicegroups/drumsets/tm.inc', 'w').write('voice_group tm_drumset, 36\n' + '\n'.join(d) + '\n')
    p = 'sound/voice_groups.inc'
    t = open(p).read()
    for l, near in (('.include "sound/voicegroups/drumsets/tm.inc"', 'drumsets/rs.inc"'), ('.include "sound/voicegroups/tourmaline_v5.inc"', 'voicegroups/tourmaline_battle.inc"')):
        if l not in t:
            k = [x for x in t.split('\n') if near in x][0]
            t = t.replace(k, k + '\n' + l)
    open(p, 'w').write(t)
