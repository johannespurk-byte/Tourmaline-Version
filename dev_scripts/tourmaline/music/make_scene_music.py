#!/usr/bin/env python3
"""Tourmaline: writes the music of the maps, the victories, the fanfares and the evolution (scene_themes.py). Run from the main folder."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from arranger import *  # noqa: E402,F403
from arranger import Theme, BASSES, IV, P, E, S, TPQ  # noqa: E402
from songs import register  # noqa: E402
import scene_themes as st  # noqa: E402

BASSES.update({'tres': 'R.....R.....5...', 'pulse8': 'R...r...R...r...', 'heart': 'R.r.............'})
CONGA, CONGA_LOW = 63, 65
# percussion: (key, pattern of 16 steps, loudness)
PERC = {
    'none': [], 'shaker': [(HAT, 'x.o.X.o.x.o.X.oo', .5)],
    'light': [(HAT, '..x...x...x...x.', .5), (KICK, 'X.......x.......', .5), (TAMB, '....x.......x...', .4)],
    'island': [(CONGA, '...x..x....x..x.', .6), (CONGA_LOW, 'X.....x.x.....x.', .6), (HAT, 'x.xxx.xxx.xxx.xx', .35), (KICK, 'X.......X.......', .5)],
    'calypso': [(KICK, 'X.....x.X.....x.', .62), (CONGA, '...x..x...x.x...', .7), (CONGA_LOW, 'x.......x.....xx', .6), (HAT, 'x.xxx.xxx.xxx.xx', .42), (CLAP, '....x.......x...', .4)],
    'bossa': [(KICK, 'X..x....X..x....', .55), (CONGA, 'x..x..x...x..x..', .55), (HAT, 'x.x.x.x.x.x.x.x.', .4), (CLAP, '....o.......o..o', .6)],
    'waltz': [(KICK, 'X...........', .5), (HAT, '....x...x...', .5), (TAMB, '....o...x...', .5)],
    'dance': [(KICK, 'X...X...X...X...', .55), (HAT, '..x...x...x...x.', .5), (CLAP, '....x.......x...', .5), (TAMB, 'x.oox.oox.oox.oo', .3)],
    'electro': [(KICK, 'X.....x...X.....', .6), (CLAP, '....x.......x...', .45), (HAT, 'x.x.xxx.x.x.x.xx', .4)],
    'tribal': [(KICK, 'X.....X.....X...', .55), (CONGA_LOW, 'x..x..x..x..x.x.', .6), (CONGA, '..x..x....x..x.x', .5)],
    'clock': [(TAMB, 'x.......o.......', .35), (HAT, 'X...o...x...o...', .5)],
    'heart': [(KICK, 'X.x.............', .8)],
    'march': [(KICK, 'X.......X...x...', .6), (ORCH, '....x..xx.x.xxxx', .42), (TAMB, '....x.......x...', .5)],
    'raid': [(KICK, 'X.....X.....X...', .7), (41, 'x..x..x..x..x.x.', .6), (HAT, 'x.x.x.x.x.x.x.x.', .4), (CLAP, '........x.......', .5)],
    'pop': [(KICK, 'X.....x.X.......', .8), (SNARE, '....X.......X..o', .8), (HAT, 'x.x.x.x.x.x.x.x.', .5), (TAMB, '..x...x...x...x.', .5)],
    'drive': [(KICK, 'X.....x.X.x.....', .9), (SNARE, '....X.......X..o', .85), (HAT, 'x.x.x.x.x.x.x.x.', .5)],
    'punk': [(KICK, 'X..xX...X..xX...', .85), (SNARE, '..X...X...X...X.', .8), (HAT, 'x...x...x...x...', .5)],
}


class Scene(Theme):
    def perc(self, name, n, at=0, fill=False, vel=1.0):
        T = self.tr['drums']
        steps = self.nb * 2
        for b in range(n):
            for key, pat, f in PERC[name]:
                for i in range(steps):
                    if fill and b == n - 1 and i >= steps - 4:
                        continue
                    c = pat[i % len(pat)]
                    if c != '.':
                        T.note(self.t(at + b, i), key, S, {'X': 116, 'x': 96, 'o': 60}[c] * f * vel)
            if fill and b == n - 1 and PERC[name]:
                for i in range(4):
                    T.note(self.t(at + b, steps - 4 + i), CONGA if name in ('island', 'calypso', 'bossa', 'tribal') else SNARE, S, (56 + 12 * i) * vel)

    def comp(self, kind, chords, vel=80, at=0, low=55):
        T = self.tr['guitar']
        steps = self.nb * 2
        for i, pair in enumerate(chords):
            for half in (0, 1):
                r, q = pair[half]
                h0 = half * self.nb                        # in sixteenths
                tn = sorted(self.near((r + x) % 12, low) for x in IV[q])
                tn += [tn[0] + 12]
                t = lambda k: self.t(at + i, h0 + k)
                if kind == 'arp':
                    fig = (0, 2, 1, 3) if (i + half) % 2 == 0 else (3, 2, 1, 2)
                    for k in range(self.nb // 2):
                        T.note(t(2 * k), tn[fig[k % 4]] + (0 if half == 0 or k else 0), 3 * S, vel + (8 if k == 0 else 0))
                elif kind == 'rock':
                    for k in range(self.nb // 2):
                        T.note(t(2 * k), tn[(0, 2, 1, 2)[k % 4]], 2 * S, vel + (8 if k == 0 else -4))
                elif kind == 'strum':
                    for k, l in ((2, 1), (3, 1), (6, 2)) if half else ((2, 2), (6, 2)):
                        for x in tn[:3]:
                            T.note(t(k), x, l * S, vel - (0 if k == 6 else 10))
                elif kind == 'tick':
                    for k in range(self.nb):
                        if k % 4 != 3:
                            T.note(t(k), tn[(0, 2, 1, 3)[(k + half) % 4]], S - 1, vel + (10 if k % 4 == 0 else -14))
                elif kind == 'trem':
                    for k in range(self.nb):
                        T.note(t(k), tn[0] + (k % 2), S - 1, vel - 30 + 5 * k)
            if kind == 'waltz':
                r, q = pair[0]
                tn = sorted(self.near((r + x) % 12, low) for x in IV[q])
                for k in (4, 8):
                    for x in tn[:2]:
                        T.note(self.t(at + i, k), x, 3 * S, vel - (0 if k == 4 else 10))

    def map(self):
        s = self.s
        A, B = s['A'], s['B']
        cA, cB = self.harmonise(A, False, None), self.harmonise(B, False, 'dom')
        self.chords = (cA, cB)
        T = self.tr
        for n, v in (('lead', 112), ('second', 82), ('answer', 72), ('guitar', 80), ('pad', 56), ('bass', 96), ('drums', 74), ('sq1', 34), ('sq2', 30)):
            T[n].cc(0, 7, v)
        lead, lead2 = s['lead'], s.get('lead2', s['lead'])
        T['guitar'].program(0, P[s['comp_v']])
        T['answer'].program(0, P[s['answer']])
        T['second'].program(0, P[s['second']])
        tonic = cA[0]
        dom = ((7, 'M'),) * 2
        self.sea = []

        def waves(n):
            if s.get('sea'):
                for b in range(0, n, 2):
                    T['hits'].note(self.t(b), 60, 2 * self.bar - 3, 88)
        T['hits'].program(0, 122)
        T['hits'].cc(0, 7, 84)
        # two bars: the accompaniment alone
        self.comp(s['comp'], [tonic, dom], 74)
        self.bassline([tonic, dom], s['walk'], 92, following=0)
        self.perc(s['perc'], 2)
        self.answers('answer', ['r:%d' % self.nb] * 2 if False else ['5:%d' % self.nb, '9:%d' % self.nb], [tonic, dom], 74, low=67)
        waves(2)
        self.b += 2
        loop = self.b

        def part(tune, ch, prog, second=None, full=False, follow=None, answers=True, third=True, up=0):
            n = len(tune)
            self.comp(s['comp'], ch, 80)
            self.bassline(ch, s['walk'], 96, following=follow)
            self.perc(s['perc'], n, fill=full)
            waves(n)
            self.tune('lead', tune, 100, prog=prog, up=up)
            if second:
                self.tune('second', tune, 88, prog=second, third=third, up=0 if third else -12)
            else:
                self.tune('sq1', tune, 74, gate=.6, delay=E)
            if answers:
                self.answers('answer', tune, ch, 78, low=64)
            self.pads('pad', ch, 70 if full else 58)
            self.b += n
        lb = s.get('lift', 0)
        part(A, cA, lead, follow=cA[0][0])
        part(A, cA, lead2, second=s['second'], full=True, follow=cB[0][0])
        part(B, cB, lead, second='strings' if s['second'] != 'strings' else 'horn', third=False, follow=cB[0][0])
        self.shift = lb
        self.arps('sq2', cB, 70)
        part(B, cB, lead2, second=s['second'], full=True, follow=cA[0][0])
        self.shift = 0
        # the first tune once more, two instruments an octave apart
        self.tune('second', A, 84, prog=lead2, up=-12)
        part(A, cA, lead, follow=cA[0][0], full=True)
        # two bars to breathe
        self.comp(s['comp'], [cA[0], dom], 74)
        self.bassline([cA[0], dom], s['walk'], 92, following=cA[0][0])
        self.perc(s['perc'], 2, fill=True)
        self.answers('answer', ['5:%d' % self.nb, '9:%d' % self.nb], [cA[0], dom], 74, low=67)
        self.pads('pad', [cA[0], dom], 60)
        waves(2)
        self.b += 2
        T['lead'].program(0, P[lead])
        self.write(loop)

    def victory(self):
        s = self.s
        A, F = s['A'], s['F']
        cA = self.harmonise(A, True, 'dom')
        cA[-1] = (cA[-1][0], (7, 'M'))
        T = self.tr
        D = T['drums']
        cF = [((0, 'M'), (5, 'M')), ((0, 'M'), (0, 'M'))]
        # two bars of triumph
        self.tune('lead', F, 118)
        self.tune('second', F, 104, third=True)
        self.tune('sq1', F, 96)
        self.tune('answer', F, 100, up=-12)
        T['hits'].program(0, P['hit'])
        for b in (0, 1):
            for k in (0, 8) if b == 0 else (0,):
                r = cF[b][k // 8][0]
                T['bass'].note(self.t(b, k), self.near(r, 33), 6 * S if b == 0 else 12 * S, 112)
                T['guitar'].note(self.t(b, k), self.near(r, 43), 6 * S if b == 0 else 12 * S, 100)
                T['hits'].note(self.t(b, k), self.near(r, 53), 6 * S, 104)
                D.note(self.t(b, k), CRASH, 8 * S, 108)
                D.note(self.t(b, k), KICK, S, 116)
        self.pads('pad', cF, 92)
        for i in range(8, 16):
            D.note(self.t(0, i), SNARE, S, 64 + 6 * (i - 8))
            D.note(self.t(1, i), SNARE if i < 12 else TOMS[i - 11], S, 60 + 7 * (i - 8))
        self.b = 2
        T['hits'].program(self.t(), P['timp'])
        n = len(A)
        self.perc(s['perc'], n, fill=True, vel=.95)
        self.bassline(cA, s['walk'], 104, following=0)
        self.riff(cA, s.get('riff', 'off' if s.get('guitar') != 'power' else 'sync'), 84)
        self.tune('lead', A, 110)
        self.tune('sq1', A, 84, gate=.6)
        self.b += 4
        self.tune('second', A[4:], 98, third=True)
        self.b -= 4
        self.answers('answer', A, cA, 92)
        self.arps('sq2', cA, 74)
        self.pads('pad', cA, 78)
        self.hits(cA, 'X.......x.......', 96)
        self.b += n
        self.write(2)

    def fanfare(self):
        s = self.s
        mel, total = melody(s['T'])
        T = self.tr
        deg = {1: 0, 2: 2, 3: 4, 4: 5, 5: 7, 6: 9}
        minor = s.get('minor')
        for i, (a, d) in enumerate(s['H']):
            b = s['H'][i + 1][0] if i + 1 < len(s['H']) else total
            q = 'm' if (d in (2, 6)) != bool(minor and d in (1, 4)) else 'M'
            r = deg[d]
            t, l = int(a * E), int((b - a) * E)
            for x in IV[q]:
                T['pad'].note(t, self.near((r + x) % 12, 58), l - 1, 92)
            T['bass'].note(t, self.near(r, 33), l - 1, 108)
            T['hits'].note(t, self.near(r, 41), 5, 96)
            tn = sorted(self.near((r + x) % 12, 72) for x in IV[q])
            tn.append(tn[0] + 12)
            for k in range(l // S):
                T['sq2'].note(t + k * S, tn[k % 4], S - 1, 84)
        self.tune('lead', s['T'], 118)
        self.tune('second', s['T'], 98, third=True)
        self.tune('sq1', s['T'], 92)
        last = mel[-1][0]
        r = self.near(0, 60)
        for k, x in enumerate((0, 4 if not minor else 3, 7, 12)):
            T['answer'].note(int(last * E) + k * S, r + x, E, 88)
        D = T['drums']
        if s['bpm'] > 125 and s['lead'] not in ('glock', 'xylo', 'sq25', 'epiano'):
            for i in range(int(last * 2)):
                D.note(i * S, SNARE, S, 44 + 50 * i // max(1, int(last * 2)))
            D.note(int(last * E), CRASH, 12 * S, 100)
            D.note(int(last * E), KICK, S, 112)
        else:
            D.note(int(last * E), TAMB, S, 80)
        end = int(total * E)
        # the last chord fades out
        for n in ('lead', 'second', 'pad', 'sq1', 'sq2', 'bass'):
            v = {'lead': 127, 'second': 100, 'pad': 70, 'sq1': 58, 'sq2': 50, 'bass': 112}[n]
            a = int(last * E) + E
            for k in range(8):
                T[n].cc(a + (end - a) * k // 8, 7, v * (8 - k) // 8)
        tracks = [T[n] for n in ('lead', 'second', 'answer', 'pad', 'bass', 'drums', 'sq1', 'sq2', 'hits')]
        write_midi('sound/songs/midi/%s.mid' % self.name, tracks, [tempo_ev(0, s['bpm']), timesig_ev(0, 4, 2)])
        return end / TPQ * 60 / s['bpm']


def evolution():
    """the light grows: four rounds of four bars, each a step higher and with more of the orchestra"""
    x = Scene('mus_evolution', dict(key='C', mode='lydian', bpm=152, lead='choir', second='strings', answer='bell', guitar='saw', guitar_vol=44, bass='bass', base=60))
    T = x.tr
    tune = ['1:4 5:4', '4:3 5:1 3:4', '1:4 8:4', '7:3 6:1 5:4']
    high = ['8:3 9:1 10:2 12:2', '11:3 10:1 9:4', '10:3 9:1 8:2 5:2', '6:4 7:4']
    ch = [((0, 'M'),) * 2, ((2, 'M'),) * 2, ((9, 'm'),) * 2, ((7, 'M'),) * 2]
    loop = 0
    for k, sh in enumerate((0, 2, 4, 0, 3, 5)):
        x.shift = sh
        if k == 3:
            loop = x.b
        full = k >= 3
        x.arps('sq1', ch, 88, low=72, kind='wide')
        x.arps('sq2', ch, 76 if k else 60, low=60, kind='up')
        x.pads('pad', ch, 74 + 4 * k)
        for b in range(4):
            r = ch[b][0][0]
            for i in range(0, 16, 2 if k else 4):
                T['bass'].note(x.t(b, i), x.near(r, 33) + (12 if full and i % 4 == 2 else 0), 2 * S - 2, 88 + 4 * k)
            T['answer'].note(x.t(b, 0), x.near(r, 72), 8 * S, 84)
            T['answer'].note(x.t(b, 6), x.near((r + 7) % 12, 72), 8 * S, 74)
            T['hits'].note(x.t(b), x.near(r, 41), 6, 92 + 4 * k)
            if k in (1, 2):
                for i in (0, 8):
                    T['drums'].note(x.t(b, i), KICK, S, 100)
        x.tune('lead', high if full else tune, 100 + 2 * k, prog='trumpet' if full else 'choir')
        x.tune('second', high if full else tune, 88 + 3 * k, up=-12 if full else 0, third=full)
        if full:
            x.groove('dance', 4, fill=True)
            x.riff(ch, 'off', 92)
        elif k == 2:
            for i in range(32):
                T['drums'].note(x.t(2, i), SNARE, S, 36 + 2.4 * i)
        else:
            T['drums'].note(x.t(), CRASH, 8 * S, 70)
        x.b += 4
    x.shift = 0
    T['lead'].program(0, P['choir'])
    x.write(loop)
    # what is happening? a glimmer that runs upwards
    i = Scene('mus_evolution_intro', dict(key='C', mode='lydian', bpm=152, lead='bell', second='strings', answer='choir'))
    for k in range(20):
        i.tr['lead' if k % 2 else 'sq1'].note(k * S, i.pitch(1 + k * 5 // 7) + 12, 2 * S, 56 + 3 * k)
        i.tr['second'].note(k * S, 60 + (k % 2) + k // 4, S, 50 + 3 * k)
    for n in (67, 72, 76):
        i.tr['answer'].note(0, n, 24 * S, 90)
    i.tr['hits'].note(0, 48, 6, 110)
    i.tr['drums'].note(20 * S, CRASH, 8 * S, 96)
    write_midi('sound/songs/midi/mus_evolution_intro.mid', [i.tr[n] for n in ('lead', 'second', 'answer', 'sq1', 'hits', 'drums')], [tempo_ev(0, 152), timesig_ev(0, 4, 2)])


def main():
    names = []
    for n, s in st.MAPS.items():
        names.append('mus_tm_' + n)
        x = Scene(names[-1], dict(s, guitar=s['comp_v'], bass='fretless'))
        x.map()
        print('%-16s' % n, '  '.join(' '.join('%d%s' % p[0] for p in c) for c in x.chords))
    register(names, '-E -R50 -G_tourmaline_v5 -V092')
    names = []
    for n, s in st.VICTORY.items():
        names.append('mus_tm_victory_' + n)
        Scene(names[-1], dict(dict(guitar='epiano', guitar_vol=60), **s)).victory()
    register(names, '-E -R50 -G_tourmaline_v5 -V052')
    evolution()
    register(['mus_evolution', 'mus_evolution_intro'], '-E -R50 -G_tourmaline_v5 -V056')
    # fanfares: their length in frames goes into sound.c
    p = 'src/sound.c'
    c = open(p).read()
    for n, s in st.FANFARES.items():
        sec = Scene('mus_' + n, dict(s, mode='aeolian' if s.get('minor') else 'major')).fanfare()
        c, k = re.subn(r'(\{ MUS_%s, +)\d+( \})' % n.upper(), lambda m: '%s%3d%s' % (m[1], int(sec * 59.7275) + 1, m[2]), c)
        print(n, '%.2f s' % sec, '' if k else '- not in the table')
    open(p, 'w').write(c)
    register(['mus_' + n for n in st.FANFARES], '-E -R50 -G_tourmaline_v5 -V060 -P5')


if __name__ == '__main__':
    main()
