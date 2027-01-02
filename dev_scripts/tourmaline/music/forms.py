"""Tourmaline: forms, grooves, riffs and intros, so that no two battle themes are built alike.

arranger.py knows how to play a tune with a band. This file decides what the band does, one section after the other.
A theme says (styles.py):  form (a list of sections or a name from FORMS), intro, turn (how it leads back), ost (its own riff,
one or two bars in scale degrees like a tune), band (who plays), drums / bass_a / riff_a and the meter (bar = eighths in a bar).

A section:  'A dbg2a drums=half lead=flute up=12 key=3 n=4'
  first   the tune: A, B, C, H (the first half of A), or - for none (the chords of A), ! = a solo over the chords of A, ? = trade: A, bar by bar
  then    who plays:  d drums  b bass  g guitar or chords  o the riff (ost) instead of bass and guitar  O the riff on the guitar only
                      2 second voice in thirds  u second voice an octave lower  c second voice with long notes  a answers
                      p pads  P pulsing pads  q arpeggio  e echo  x chip doubles the tune  h chip an octave higher  t kettledrums  s hit samples
"""
import random

from arranger import (write_midi, tempo_ev, timesig_ev, Theme, GROOVES, BASSES, RIFFS, P, E, S, IV, melody, KICK, CLAP, SNARE, ORCH, HAT, OHAT, TAMB, CRASH, RIDE, TOMS)

GROOVES.update({
    'break':  ('X.x.......xx....', '....X..o.o..X..o', 'x.x.x.x.x.x.x.x.', '..............x.'),
    'stomp':  ('X...X.......X...', '........X.......', '................', '................'),
    'house':  ('X...X...X...X...', '....X.......X..o', 'o.xoo.xoo.xoo.xo', '..x...x...x...x.'),
    'trap':   ('X.....x...X..x..', '........X.......', 'x.x.xxx.x.x.xoxo', '................'),
    'samba':  ('X..xX..xX..xX..x', 'x..x..x...x.x...', 'xoxxxoxxxoxxxoxx', '................'),
    'ska':    ('X.......X.......', '....X.......X...', '..x...x...x...x.', '................'),
    'surf':   ('X...X.X.X...X.X.', '....X.X.....X...', 'x.x.x.x.x.x.x.x.', '................'),
    'bolero': ('X.......X.......', 'x.xxx.x.x.xxxxxx', '................', '................'),
    'electro': ('X..X....X..X..x.', '....X.......X...', 'x.xxx.xxx.xxx.xx', '......x.......x.'),
    'blast':  ('X.x.X.x.X.x.X.x.', '.x.x.x.x.x.x.x.x', 'x...x...x...x...', '................'),
    'latin':  ('X.....x.X.....x.', '...x..x...x.x...', 'x.xxx.xxx.xxx.xx', '................'),
    'tick':   ('X...............', '................', 'X.o.x.o.x.o.x.o.', '................'),
    'motor':  ('X...X...X...X...', '..........X.....', 'xxxxxxxxxxxxxxxx', '................'),
    'garage': ('X.........x.....', '....X.......X..o', 'x..xx..xx..xx..x', '..x.......x.....'),
    'broken': ('X..X..X...X..X..', '....X.......X.X.', 'x...x...x...x...', '..x.......x.....'),
})
# the same for other meters: (name, eighths in a bar)
GROOVES_N = {
    ('jig', 12): ('X.....x.....X.....x.....', '......X...........X..oo.', 'x.oox.oox.oox.oox.oox.oo', '.' * 24),
    ('swing', 12): ('X...........X.........x.', '......X...........X.....', 'X.....x...x.X.....x...x.', '.' * 24),
    ('tribal', 12): ('X...x...X.....x.X...x...', '....o.X.....o.....X.o...', 'x.x.x.x.x.x.x.x.x.x.x.x.', '.' * 24),
    ('gallop', 12): ('X...x.X...x.X...x.X...x.', '......X...........X.....', 'x.....x.....x.....x.....', '.' * 24),
    ('doom', 12): ('X...........x.....x.....', '............X...........', 'x.x.x.x.x.x.x.x.x.x.x.x.', '.' * 24),
    ('march', 12): ('X.....X.....X.....X.....', 'x...xxx...xxx...xxx.xxxx', '.' * 24, '.' * 24),
    ('tick', 12): ('X.......................', '.' * 24, 'x...x.x...x.x...x.x...x.', '.' * 24),
    ('waltz', 6): ('X...........', '....x...x...', '....x...x...', '.' * 12),
    ('drive', 6): ('X...x.X...x.', '......X....o', 'x.x.x.x.x.x.', '.' * 12),
    ('metal', 6): ('XxXxXxXxXxXx', '......X.....', '.' * 12, 'x...x...x...'),
    ('tick', 6): ('X...........', '.' * 12, 'x.o.x.o.x.o.', '.' * 12),
    ('tribal', 6): ('X..x..X.x...', '....o.....X.', 'x.x.x.x.x.x.', '.' * 12),
    ('drive', 7): ('X.....X...X...', '....X.......X.', 'x.x.x.x.x.x.x.', '.' * 14),
    ('motor', 7): ('X.X.X.X.X.X.X.', '......X.....X.', 'xxxxxxxxxxxxxx', '.' * 14),
    ('broken', 7): ('X..X....X.....', '......X.....Xo', 'x.x.x.x.x.x.x.', '............x.'),
    ('tick', 7): ('X.............', '.' * 14, 'X.o.o.X.o.X.o.', '.' * 14),
    ('drive', 10): ('X.....X...X...X.....', '....X.......X.....X.', 'x.x.x.x.x.x.x.x.x.x.', '.' * 20),
    ('taiko', 10): ('X..x..X..x..X...X.x.', '............o.....X.', 'x...x...x...x...x...', '.' * 20),
    ('metal', 10): ('XxXxXxXxXxXxXxXxXxXx', '......X.....X.....X.', '.' * 20, 'x...x...x...x...x...'),
    ('tick', 10): ('X...................', '.' * 20, 'X.o.o.X.o.o.X.o.X.o.', '.' * 20),
    ('tribal', 10): ('X..x..X.....X.x.....', '....o.....X.....o.X.', '..x...x...x...x...x.', '.' * 20),
}
BASSES.update({
    'walk':   'R...3...5...a...',
    'skank':  'R...5...R...3.a.',
    'reggae': '....R.R.....5.3.',
    'house':  '..R...R...R.O.R.',
    'acid':   'R.RO.R.7R.O.7.5.',
    'tango':  'R.....O.5...3...',
    'stomp':  'R.......R...R...',
    'pedal':  'R.R.R.R.R.R.R.R.',
    'jump':   'R..O..R..O..R.O.',
    'synco':  'R..r..5..O..7.5.',
    'hold5':  'R.......5...O...',
    'sub':    'R.....R.........',
})
BASSES_N = {
    ('jig', 12): 'R...5.O...5.R...5.O.7.5.', ('swing', 12): 'R.....3.....5.....7...a.', ('gallop', 12): 'R...r.R...r.R...r.5...a.', ('long', 12): 'R...........5...........',
    ('doom', 12): 'R.................R.5...', ('pulse', 12): 'R.r.r.R.r.r.R.r.r.R.r.r.', ('waltz', 6): 'R...5...5...', ('drive', 6): 'R.r.R.r.5.a.', ('pulse', 6): 'RrrrRrrrRrrr', ('long', 6): 'R...........',
    ('drive', 7): 'R.r.R.r.R.5.a.', ('motor', 7): 'R.R.O.R.R.O.a.', ('long', 7): 'R.............', ('pulse', 7): 'RrrrRrrrRrRrrr',
    ('drive', 10): 'R.r.R.r.R.r.O.5.O.a.', ('taiko', 10): 'R.....R.....5...R...', ('long', 10): 'R...................', ('pulse', 10): 'RrrrrrRrrrrrRrrrRrrr',
}
RIFFS.update({
    'skank':  '..x...x...x...x.',
    'push':   'X...X..X..X.X...',
    'stomp':  'X.......X.......',
    'chop':   'x...x...x...x...',
    'sixt':   'xxx.xxx.xxx.xxx.',
    'clave':  'X..x..x...x.x...',
    'late':   '....X.......X...',
    'tremolo': 'mmmmmmmmmmmmmmmm',
})
RIFFS_N = {
    ('jig', 12): '....x.....x.....x.....x.', ('swing', 12): '......x.........x.......', ('gallop', 12): 'X...m.X...m.X...m.X...m.', ('long', 12): 'X.......................', ('half', 12): 'X...........X...........',
    ('waltz', 6): '....x...x...', ('drive', 6): 'X.m.m.X.m.m.', ('long', 6): 'X...........', ('tremolo', 6): 'mmmmmmmmmmmm',
    ('drive', 7): 'X.m.X.m.X.m.m.', ('motor', 7): 'X...X...X.....', ('long', 7): 'X.............',
    ('drive', 10): 'X.m.m.X.m.m.X.m.X.m.', ('taiko', 10): 'X.....X.....X...X...', ('long', 10): 'X...................',
}

# how a theme runs. Every theme may write its own; these are the ones that several share (never with the same band and groove)
FORMS = {
    'classic':  ['A dbgPuae', 'A dbg2apqxt', 'B dbgpua drums=half', 'C dbg2pqh', 'A dbg2apqxt key=2'],
    'rock':     ['- do n=4', 'A dbgua', 'A dbg2xa', 'B dbg2p', '- do n=4', '! dbgx', 'A dbg2xat key=2'],
    'build':    ['A pu lead=LB', 'A dbPe drums=tick', 'A dbg2apq', 'B dbgpuqt', 'A dbg2apqxt key=2'],
    'club':     ['- doq n=4', 'A doqe', 'B pqc', 'H dP drums=bolero key=2', 'A dog2qx key=2', '- doq n=4'],
    'epic':     ['B dbpct drums=DB', 'A dbgut', 'A dbg2apt', 'H pu lead=LB', 'B dbg2ptqs key=3', 'A dbg2aptx key=3'],
    'rondo':    ['A dbgua', 'B dbgp2', 'H dbg2x', 'C dbgq2', 'A dbg2apx', '! dbgp'],
    'duel':     ['A dbge', 'A dbgux lead=LB up=-12', '? dbgp', 'B dbg2p', '? dbgpqt key=2', 'A dbg2xt key=2'],
    'jam':      ['A dbgc', '! dbgp', 'B dbg2', '! dbg2p lead=LB key=2', 'A dbg2ax'],
    'ballad':   ['B pq lead=LB', 'B dbpqu drums=DB', 'A dbg2at', 'A dbg2aptx', 'H d drums=bolero', 'B dbg2ptxs key=2'],
    'siege':    ['- dot n=4', 'A dotu', '- dbsgt n=2', 'A dbg2pts', 'B dbgpct drums=DB', 'C do2h', '- dot n=4 key=1'],
    'song':     ['A dbgp', 'B dbgp2', 'A dbg2pa', 'C bpq2', 'B dbg2pxt key=2', 'A dbg2apqx key=2'],
}


class Song(Theme):
    def __init__(self, name, s):
        Theme.__init__(self, name, s)
        self.rnd = random.Random(sum(ord(c) * (i + 3) for i, c in enumerate(name)))
        self.ost = s.get('ost')
        self.lead_name = s.get('lead', 'trumpet')

    def other(self, table, name):
        """a pattern for this meter when the named one is only made for four beats: always the same for the same theme"""
        k = sorted(k for k in table if k[1] == self.nb and k[0] not in ('tick', 'long'))
        return k[(sum(map(ord, self.name)) * 7 + sum(map(ord, name))) % len(k)]

    # ---- drums with four kinds of fills
    def groove(self, name, nbars, at=0, fill=True, crash=True, vel=1.0):
        pat = GROOVES_N.get((name, self.nb)) or (GROOVES[name] if self.nb == 8 else None)
        if pat is None:
            pat = GROOVES_N[self.other(GROOVES_N, name)]
        T = self.tr['drums']
        steps = self.nb * 2
        V = {'X': 118, 'x': 96, 'o': 50}
        kit = self.s.get('kit', {})
        keys = (kit.get('k', KICK), kit.get('s', SNARE), kit.get('h', HAT), kit.get('o', OHAT))
        kind = self.s.get('fill') or self.rnd.choice(('roll', 'toms', 'stop', 'burst'))
        for b in range(nbars):
            last = fill and b == nbars - 1
            cut = steps // 2 if last else steps
            if last and kind == 'stop':
                cut = steps - 4
            for i in range(cut):
                t = self.t(at + b, i)
                for part, key, f in zip(pat, keys, (1, 1, .62, .66)):
                    if part[i] != '.':
                        T.note(t, key, S if key != OHAT else 2 * S, V[part[i]] * f * vel)
            if not last:
                if fill and b % 4 == 3:
                    for i, v in ((-3, 80), (-2, 70), (-1, 100)):
                        T.note(self.t(at + b, steps + i), TOMS[3 + i], S, v * vel)
                continue
            n = steps - cut
            for i in range(n):
                t = self.t(at + b, cut + i)
                if kind == 'roll':
                    T.note(t, SNARE, S, (64 + 52 * i // n) * vel)
                elif kind == 'toms':
                    T.note(t, TOMS[min(5, i * 6 // n)], S, (88 + 24 * i // n) * vel)
                elif kind == 'burst' and i % 4 != 3:
                    T.note(t, (SNARE, TOMS[1], KICK)[i % 4], S, 104 * vel)
                elif kind == 'stop' and i == n - 2:
                    T.note(t, SNARE, 2 * S, 112 * vel)
                if i % 4 == 0 and kind != 'stop':
                    T.note(t, KICK, S, 104 * vel)
        if crash:
            T.note(self.t(at), CRASH, 8 * S, 104 * vel)

    def bassline(self, chords, pat, vel=112, at=0, following=None):
        key = (pat, self.nb)
        if self.nb != 8:
            if key not in BASSES_N:
                key = self.other(BASSES_N, pat)
            BASSES['_'] = BASSES_N[key]
            pat = '_'
        Theme.bassline(self, chords, pat, vel, at, following)

    def riff(self, chords, pat, vel=100, at=0, low=43, voices=1):
        key = (pat, self.nb)
        if self.nb != 8:
            if key not in RIFFS_N:
                key = self.other(RIFFS_N, pat)
            RIFFS['_'] = RIFFS_N[key]
            pat = '_'
        Theme.riff(self, chords, pat, vel, at, self.s.get('riff_low', low), voices)

    # ---- the riff of this theme. It moves with the harmony unless the theme wants a pedal
    def ostinato(self, n, chords, bass=True, guitar=True, vel=104):
        bars = self.ost if isinstance(self.ost, list) else [self.ost]
        inst = self.s.get('ost_v', 'chug')
        T, G = self.tr['bass'], self.tr['guitar']
        G.program(self.t(), P[inst])
        low = self.s.get('bass_low', 33)
        degree = {x: i for i, x in enumerate(self.scale)}
        for b in range(n):
            mel, _ = melody([bars[b % len(bars)]])
            for s, l, g, a in mel:
                half = 1 if s >= self.nb / 2 else 0
                r = chords[b % len(chords)][half][0]
                if self.s.get('ost_move', True) and r in degree:
                    p = self.pitch(g + degree[r], a, base=low)
                    if degree[r] > 3:
                        p -= 12
                else:
                    p = self.pitch(g, a, base=low) + (r if self.s.get('ost_move', True) else 0)
                while p < 28:
                    p += 12
                d = max(4, int(l * E * .86))
                v = vel + (8 if s == 0 else 0) - (6 if l < 1 else 0)
                if bass:
                    T.note(self.t(b) + int(s * E), p, d, v)
                if guitar:
                    G.note(self.t(b) + int(s * E), p + 12 + (12 if inst not in ('chug', 'power', 'saw', 'acid', 'tuba', 'organ', 'slap') else 0), d, v - 6)

    def longnotes(self, tr, chords, vel=92, low=62):
        """a second voice of long notes that goes the shortest way from chord to chord"""
        T, last = self.tr[tr], None
        for i, pair in enumerate(chords):
            r, q = pair[0]
            c = [self.near((r + x) % 12, low + o) for x in IV[q] for o in (0, 6)]
            p = min(c, key=lambda x: abs(x - (last if last is not None else low + 5)) + (.5 if x == last else 0))
            T.note(self.t(i), p, self.bar - 3, vel)
            last = p

    def solo(self, chords, inst, n):
        """runs over the chords: every theme gets its own, made from three cells"""
        T = self.tr['lead']
        cells = [[0, 1, 2, 3, 2, 1, 2, 4], [4, 3, 2, 3, 1, 2, 0, 1], [0, 2, 1, 3, 2, 4, 3, 5], [5, 4, 3, 2, 3, 2, 1, 0], [0, 0, 3, 0, 4, 0, 3, 2], [0, 4, 3, 4, 2, 4, 1, 4]]
        pick = [self.rnd.choice(cells) for _ in range(3)]
        rhythm = self.rnd.choice(('xxxxxxxx', 'x.xxx.xx', 'xx.xx.x.', 'x-xxx-xx'))
        for b in range(n):
            pair = chords[b % len(chords)]
            for k in range(self.nb):
                c = rhythm[k % 8]
                if c != 'x' or (b % 4 == 3 and k >= self.nb - 3):
                    continue
                r, q = pair[1 if k >= self.nb / 2 else 0]
                tones = sorted(self.near((r + x) % 12, 64) for x in IV[q])
                tones = tones + [x + 12 for x in tones]
                fig = pick[(0, 1, 0, 2)[b % 4]]
                p = tones[fig[k % 8]]
                long = k + 1 < self.nb and rhythm[(k + 1) % 8] != 'x'
                if b % 2 and not long and k % 4 == 3:       # two sixteenths
                    T.note(self.t(b, k * 2), p, S - 1, 100)
                    T.note(self.t(b, k * 2 + 1), tones[(fig[k % 8] + 1) % 6], S - 1, 94)
                else:
                    T.note(self.t(b, k * 2), p, (2 * E if long else E) - 2, 104 + (8 if k % 4 == 0 else 0))
            if b % 4 == 3:
                r, q = pair[1]
                T.note(self.t(b, (self.nb - 3) * 2), self.near((r + IV[q][2]) % 12, 70), 3 * E - 3, 110)

    def trade(self, bars, a, b):
        """bar by bar from one instrument to the other"""
        groups = []
        for i, bar in enumerate(bars):
            if bar.startswith('-') and groups:       # a note that is held over the bar line stays with its player
                groups[-1][1].append(bar)
            else:
                groups.append((i, [bar]))
        for k, (i, g) in enumerate(groups):
            self.tune(('lead', 'second')[k % 2], g, 114 + 4 * (k % 2), at=i, prog=(a, b)[k % 2])

    # ---- one section
    def section(self, text, follow=None):
        s = self.s
        w = text.split()
        what, who, o = w[0], w[1] if len(w) > 1 and '=' not in w[1] else '', dict(x.split('=') for x in w[1:] if '=' in x)
        lead = o.get('lead', {'B': s.get('lead_b', 'strings'), 'C': s.get('lead_c', s.get('lead_b', 'saw')), '!': s.get('solo', s.get('lead_b', 'saw'))}.get(what, self.lead_name))
        lead = s.get('lead_b', 'strings') if lead == 'LB' else lead
        tune = {'A': s['A'], '?': s['A'], 'B': s['B'], 'C': s.get('C') or s['B'][-4:], 'H': s['A'][:4], '-': None, '!': None}[what]
        ch = self.chord_sets['C' if what == 'C' else 'B' if what == 'B' else 'A']
        n = int(o.get('n', len(tune) if tune else 8))
        ch = (ch * 4)[:n]
        self.shift = int(o.get('key', 0))
        up = int(o.get('up', 0))
        drums = o.get('drums', {'B': s.get('drums_b2', s.get('drums')), 'C': s.get('drums_c', s.get('drums'))}.get(what, s.get('drums', 'drive')))
        drums = s.get('drums_b', 'half') if drums == 'DB' else drums
        bass = o.get('bass', s.get('bass_b') if what == 'B' and s.get('bass_b') else s.get('bass_a', 'drive'))
        riff = o.get('riff', s.get('riff_b') if what == 'B' and s.get('riff_b') else s.get('riff_a', 'chug'))
        T, t0 = self.tr, self.t()
        for k, name in (('second', s.get('second', 'strings')), ('answer', s.get('answer', 'horn')), ('guitar', s.get('guitar', 'power'))):
            T[k].program(t0, P[name])
        if 'd' in who:
            self.groove(drums, n)
        if 'o' in who:
            self.ostinato(n, ch)
        elif 'O' in who:
            self.ostinato(n, ch, bass=False)
        if 'b' in who:
            self.bassline(ch, bass, following=follow)
        if 'g' in who and 'o' not in who:
            self.riff(ch, riff)
        if what == '!':
            T['lead'].program(t0, P[lead])
            self.solo(ch, lead, n)
        elif what == '?':
            self.trade(tune, self.lead_name, s.get('lead_b', 'strings'))
        elif tune:
            self.tune('lead', tune[:n], 114 if 'd' in who else 104, prog=lead, up=up)
            if '2' in who:
                self.tune('second', tune[:n], 98, third=True, up=up)
            elif 'u' in who:
                self.tune('second', tune[:n], 90, up=up - 12)
            if 'a' in who:
                self.answers('answer', tune[:n], ch, 94)
            if 'e' in who:
                self.tune('sq1', tune[:n], 84, up=up, delay=int(s.get('echo', 1.5) * E), gate=.7)
            elif 'x' in who:
                self.tune('sq1', tune[:n], 88, up=up, gate=.7)
            elif 'h' in who:
                self.tune('sq1', tune[:n], 84, up=up + 12, gate=.5)
        if 'c' in who and '2' not in who:
            self.longnotes('second', ch)
        if 'p' in who:
            self.pads('pad', ch, 78)
        elif 'P' in who:
            self.pads('pad', ch, 76, pulse=E)
        if 'q' in who:
            self.arps('sq2', ch, 82, kind=s.get('arp', 'wide'), rate=s.get('arp_rate', 1))
        if 't' in who:
            T['hits'].program(t0, P['timp'])
            self.hits(ch, s.get('timp', 'X.....x.x.......'))
        elif 's' in who:
            T['hits'].program(t0, P['hit'])
            self.hits(ch, s.get('hitpat', 'X...............'), 100)
        self.b += n
        self.shift = 0

    # ---- new beginnings
    def intro(self, kind, first):
        if kind in ('fall', 'rise', 'alarm', 'fanfare', 'dark', 'groove'):
            return Theme.intro(self, kind, first)
        T, steps, s = self.tr, self.nb * 2, self.s
        D, cA = T['drums'], self.chord_sets['A']
        drums = s.get('drums', 'drive')
        one = ((0, 'm' if self.minor else 'M'),) * 2
        T['lead'].program(0, P[self.lead_name])
        if kind == 'riff':                  # the riff alone, then with drums
            self.ostinato(2, [one] * 2, bass=False)
            D.note(self.t(1, steps - 4), SNARE, S, 100)
            D.note(self.t(1, steps - 2), SNARE, S, 112)
            self.b += 2
            self.ostinato(2, [one] * 2)
            self.groove(drums, 2)
            self.b += 2
        elif kind == 'taiko':               # only drums, two groups that answer
            for b in range(4):
                for i in range(steps):
                    c = ('X..X..X.X.......', 'X..X..X.xxxxxxxx')[b % 2][i % 16]
                    if c != '.':
                        D.note(self.t(b, i), TOMS[5] if c == 'X' else TOMS[(i // 2) % 4], S, 112 if c == 'X' else 70 + 3 * i)
                        if c == 'X':
                            T['hits'].note(self.t(b, i), self.near(0, 36), 6, 112)
                            D.note(self.t(b, i), KICK, S, 110)
            self.b += 4
        elif kind == 'solo':                # the second tune alone over a pad
            self.pads('pad', self.chord_sets['B'][:4], 74)
            self.tune('lead', s['B'][:4], 104, prog=s.get('lead_b', 'strings'))
            self.arps('sq2', self.chord_sets['B'][:4], 70, kind='up', rate=2)
            for i in range(steps):
                D.note(self.t(3, i), ORCH, S, 30 + 70 * i // steps)
            self.b += 4
        elif kind == 'bells':               # a bell tolls, a pulse below
            for b in range(4):
                r = (0, 0, 8 if self.minor else 5, 7)[b]
                T['answer'].program(self.t(b), P['bell'])
                T['answer'].note(self.t(b), self.near(r, 60), self.bar - 4, 116)
                T['second'].program(self.t(b), P['glock'])
                for i in range(0, steps, 2):
                    T['second'].note(self.t(b, i), self.near((r + (0, 7, 12, 3 if self.minor else 4)[(i // 2) % 4]) % 12, 76), 2 * S - 2, 64 + 8 * b)
                    T['bass'].note(self.t(b, i), self.near(r, 28), 2 * S - 2, 70 + 10 * b)
                if b > 1:
                    D.note(self.t(b), KICK, S, 110)
                    D.note(self.t(b, steps // 2), KICK, S, 100)
            self.b += 4
        elif kind == 'riser':               # a synthesiser climbs, the snare gets faster
            for b in range(4):
                div = (4, 4, 2, 1)[b]
                for i in range(0, steps, div):
                    D.note(self.t(b, i), SNARE, S, 54 + 14 * b + i)
                for i in range(steps):
                    k = b * steps + i
                    T['lead'].note(self.t(b, i), self.pitch(1) - 12 + k * 24 // (4 * steps) + (0, 7, 12, 7)[i % 4], S - 1, 66 + 10 * b)
                T['bass'].note(self.t(b), self.near(0, 33), self.bar - 2, 90 + 6 * b)
                D.note(self.t(b), KICK, S, 110)
            T['lead'].program(0, P['saw'])
            self.b += 4
        elif kind == 'crash':               # one blow, a breath, off we go
            self.hitbars(0, (one, ((7, 'M'),) * 2), 'X...............')
            for i in range(steps // 2, steps):
                D.note(self.t(1, i), SNARE, S, 60 + 50 * i // steps)
            self.b += 2
        elif kind == 'count':               # the band counts in, all together
            for i in range(0, steps, 4):
                D.note(self.t(0, i), RIDE, S, 110)
            self.b += 1
            self.hitbars(0, (cA[0], cA[1]), 'X..X..X.X.X.....')
            self.b += 2
        elif kind == 'chip':                # a game console awakes
            self.arps('sq1', cA[:4], 92, low=72, kind='up')
            self.arps('sq2', cA[2:4], 84, low=60, at=2, kind='down')
            self.groove('tick', 2, at=2, fill=True)
            self.b += 4
        elif kind == 'choir':               # voices, then thunder
            for b in range(2):
                r = (0, 1 if self.minor else 5)[b]
                T['lead'].program(self.t(b), P['choir'])
                for i, x in enumerate((0, 3 if self.minor or b else 4, 7)):
                    T[('lead', 'pad', 'second')[i]].note(self.t(b), self.near((r + x) % 12, 60), self.bar - 2, 110)
                T['second'].program(self.t(b), P['choir'])
                T['hits'].note(self.t(b), self.near(r, 36), 8, 118)
                D.note(self.t(b), CRASH, 10 * S, 108)
                D.note(self.t(b), KICK, S, 118)
            for i in range(steps):
                D.note(self.t(1, i), TOMS[5 - i * 6 // steps], S, 60 + 56 * i // steps)
            self.b += 2
        elif kind == 'call':                # the head of the tune from far away, answered by all
            self.tune('answer', s['A'][:1], 104, up=-12, prog='horn')
            self.hitbars(1, (cA[1],), 'X..X..X.........')
            self.tune('answer', s['A'][2:3], 110, at=2, up=-12, prog='horn')
            self.hitbars(3, (((7, 'M'),) * 2,), 'X..X..X.X.X.XXXX')
            self.b += 4
        else:
            raise ValueError(kind)

    # ---- how it leads back
    def turn(self, kind):
        T, steps = self.tr, self.nb * 2
        D = T['drums']
        if kind == 'none':
            return
        if kind == 'stop':
            self.hitbars(0, (((7, 'M'),) * 2,), 'X..X..X.........')
            for i, d in enumerate((5, 6, 7)):
                T['lead'].note(self.t(0, steps - 6 + 2 * i), self.pitch(d, 1 if d == 7 and self.scale[6] == 10 else 0), E - 2, 106)
            self.b += 1
        elif kind == 'drums':
            for b in range(2):
                for i in range(steps):
                    if (i * 5 + b * 3) % 8 in (0, 3, 5, 6):
                        D.note(self.t(b, i), TOMS[(i * 3 + b) % 6], S, 84 + 20 * (i % 4 == 0))
                    if i % 4 == 0:
                        D.note(self.t(b, i), KICK, S, 110)
            T['bass'].note(self.t(), self.near(0, 33), self.bar - 2, 110)
            self.b += 2
        elif kind == 'riser':
            for b in range(2):
                for i in range(0, steps, (2, 1)[b]):
                    D.note(self.t(b, i), SNARE, S, 50 + 30 * b + 2 * i)
                for i in range(steps):
                    T['sq1'].note(self.t(b, i), self.pitch(1) + (b * steps + i) * 24 // (2 * steps), S - 1, 76)
                self.pads('pad', [((7, 'M'),) * 2], 84, at=b, pulse=E)
            self.b += 2
        elif kind == 'breath':
            self.pads('pad', [((0, 'm' if self.minor else 'M'),) * 2, ((7, 'M'),) * 2], 80)
            self.arps('sq2', [((0, 'm' if self.minor else 'M'),) * 2, ((7, 'M'),) * 2], 70, kind='up', rate=2)
            for i in range(steps // 2, steps):
                D.note(self.t(1, i), ORCH, S, 40 + 60 * i // steps)
            self.b += 2
        elif kind == 'run':
            for b in range(2):
                for i in range(steps):
                    k = b * steps + i
                    p = self.pitch(1) - 5 + k * 24 // (2 * steps) + (0, 1, 0, -1)[i % 4]
                    T['second'].note(self.t(b, i), p, S - 1, 80 + 18 * k // steps)
                    T['sq1'].note(self.t(b, i), p, S - 1, 84)
                    D.note(self.t(b, i), SNARE if b else ORCH, S, 52 + 32 * k // steps)
                T['bass'].note(self.t(b), self.near(7, self.s.get('bass_low', 33)), self.bar - 2, 114)
                T['guitar'].note(self.t(b), self.near(7, 43), self.bar - 2, 92)
            self.b += 2

    def prepare(self):
        s, ha = self.s, self.s.get('halves', False)
        A, B, C = s['A'], s['B'], s.get('C') or s['B'][-4:]
        self.chord_sets = {k: self.fixed(s['ch' + k]) if s.get('ch' + k) else self.harmonise(x, ha, 'dom') for k, x in (('A', A), ('B', B), ('C', C))}
        self.chords = (self.chord_sets['A'], self.chord_sets['B'])

    def fixed(self, text):
        """chords by hand: semitones above the tonic and m / M, one for each bar, or two with a slash: '0m 8M 10M/7M'"""
        one = lambda x: (int(x[:-1]), x[-1])
        return [(one(x.split('/')[0]), one(x.split('/')[-1])) for x in text.split()]

    def build(self):
        s = self.s
        self.prepare()
        self.intro(s.get('intro', 'fall'), self.chord_sets['A'][0])
        loop = self.b
        form = s.get('form', 'classic')
        form = FORMS[form] if isinstance(form, str) else form
        for i, x in enumerate(form):
            self.section(x, self.chord_sets['A'][0][0] if i == len(form) - 1 else None)
        self.turn(s.get('turn', 'run'))
        self.write(loop)

    def encounter(self):
        """somebody has seen you: a short beginning of its own, then the head of the tune in a smaller, more curious form"""
        s = self.s = dict(self.s, **self.s.get('enc', {}))
        self.lead_name = s.get('lead', 'trumpet')
        self.prepare()
        self.intro(s.get('enc_intro', 'crash'), self.chord_sets['A'][0])
        loop = self.b
        for x in s.get('enc_form', ['H dbgu', 'H dbg2a']):
            self.section(x)
        self.write(loop)

    def victory(self):
        """two bars of triumph (F), then a short piece that comes again"""
        s = self.s
        self.prepare()
        T, steps, F = self.tr, self.nb * 2, s['F']
        kind = s.get('triumph', 'brass')
        T['lead'].program(0, P[self.lead_name])
        for n, name in (('second', s.get('second', 'strings')), ('answer', s.get('answer', 'horn'))):
            T[n].program(0, P[name])
        self.tune('lead', F, 118)
        self.tune('second', F, 102, third=kind != 'solo', up=-12 if kind == 'solo' else 0)
        cF = self.harmonise(F, True, None)
        if kind == 'brass':                 # everybody
            self.tune('answer', F, 100, up=-12)
            self.hitbars(0, cF, 'X.......X.......')
        elif kind == 'drums':               # the tune over drums
            self.groove(s.get('drums', 'drive'), 2, fill=True)
            self.tune('answer', F, 96, up=-12)
            for b in (0, 1):
                T['bass'].note(self.t(b), self.near(0, 33), self.bar - 2, 108)
        elif kind == 'chip':
            self.tune('sq1', F, 100)
            self.arps('sq2', cF, 88, kind='up')
            T['drums'].note(0, CRASH, 8 * S, 90)
        else:                               # one voice, a chord below
            self.pads('pad', cF, 92)
            T['drums'].note(0, CRASH, 8 * S, 84)
            for i in range(steps // 2, steps):
                T['drums'].note(self.t(1, i), ORCH, S, 30 + 60 * i // steps)
        self.b = 2
        for x in s['form']:
            self.section(x)
        self.write(2)

    def write(self, loop):
        s = self.s
        at = loop * self.bar
        num, den = {8: (4, 2), 12: (12, 3), 6: (3, 2), 7: (7, 3), 10: (5, 2)}[self.nb]
        write_midi('sound/songs/midi/%s.mid' % self.name, list(self.tr.values()),
                   [tempo_ev(0, s['bpm']), timesig_ev(0, num, den), (at, b'\xff\x06\x01['), (self.b * self.bar, b'\xff\x06\x01]')])
