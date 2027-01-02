#!/usr/bin/env python3
"""Tourmaline: writes the music of the world (place_themes.py). Run from the main folder.
   python3 dev_scripts/tourmaline/music/make_place_music.py [names]      then level.py for the loudness, then make"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from arranger import P, E, S, KICK, SNARE, CLAP, HAT, OHAT, TAMB, ORCH, CRASH, TOMS, BASSES  # noqa: E402
from forms import Song  # noqa: E402
from make_scene_music import Scene, PERC, CONGA, CONGA_LOW  # noqa: E402
from songs import register  # noqa: E402
import place_themes as pt  # noqa: E402

PERC.update({
    'jig': [(KICK, 'X...........x...........', .5), (CONGA_LOW, 'x.....x.....x.....x.....', .5), (TAMB, '....x.....x.....x.....x.', .45), (HAT, 'x.o.x.x.o.x.x.o.x.x.o.x.', .35)],
    'polka': [(KICK, 'X.......X.......', .55), (CLAP, '....x.......x...', .5), (TAMB, '..x...x...x.x.x.', .42), (CONGA, '............x.xx', .4)],
    'clog': [(KICK, 'X.....o.....X.....o.....', .55), (CLAP, '......x...........x.....', .5), (TAMB, 'x...x.x...x.x...x.x...x.', .4), (CONGA, '............x...x.x.x.x.', .45)],
    'five': [(CONGA_LOW, 'X..x..X.....X...x...', .6), (CONGA, '..x...x.x.x...x...x.', .45), (TAMB, '........x.......x...', .35), (KICK, 'X...........X.......', .5)],
    'reggae': [(KICK, '........X.......', .8), (CLAP, '........x.......', .55), (HAT, '..x.o.x...x.o.x.', .5), (CONGA, '......x.......xx', .5), (TAMB, 'x...x...x...x...', .3)],
    'pop': [(KICK, 'X.....x.X.......', .7), (SNARE, '....x.......x..o', .55), (HAT, 'x.x.x.x.x.x.x.x.', .42), (TAMB, '..x...x...x...x.', .4)],
    'limp': [(KICK, 'X.x...........', .85), (HAT, '......o.....x.', .35)],
    'waltz': [(KICK, 'X...........', .5), (HAT, '....x...x...', .5), (TAMB, '....o...x...', .5)],
})

BASSES['polka'] = 'R.......5.......'


class Place(Scene, Song):
    def __init__(self, name, s):
        Song.__init__(self, name, dict(s, guitar=s.get('guitar', s['comp_v']), bass=s.get('bass', 'fretless' if not s.get('loud') else 'bass')))

    def comp(self, kind, chords, vel=80, at=0, low=55):
        """more ways to accompany than the older scenes knew"""
        T = self.tr['guitar']
        if kind not in ('jig', 'bossa', 'skank', 'polka') and not (kind in ('arp', 'strum', 'rock') and self.nb != 8):
            return Scene.comp(self, kind, chords, vel, at, low)
        steps = self.nb * 2
        for i, pair in enumerate(chords):
            def tones(k):
                r, q = pair[1 if k >= self.nb else 0]
                tn = sorted(self.near((r + x) % 12, low) for x in ((0, 3, 7) if q == 'm' else (0, 4, 7)))
                return tn + [tn[0] + 12]
            if kind == 'jig':               # the two small beats of every three
                for k in range(0, steps, 6):
                    for d, n in ((2, 1), (4, 3)):
                        for x in tones(k)[1:n]:
                            T.note(self.t(at + i, k + d), x, S + 4, vel - (8 if d == 2 else 0))
            elif kind == 'bossa':           # two bars belong together
                for k in ((0, 3, 6, 10, 13), (2, 5, 8, 11, 14))[i % 2]:
                    for x in tones(k)[:3]:
                        T.note(self.t(at + i, k), x, 2 * S, vel - (0 if k in (0, 6, 8) else 12))
            elif kind == 'polka':           # oom - pah
                for k in (4, 12):
                    for x in tones(k)[1:4]:
                        T.note(self.t(at + i, k), x, S + 6, vel + 4)
            elif kind == 'skank':           # always beside the beat
                for k in (2, 6, 10, 14):
                    for x in tones(k)[:3]:
                        T.note(self.t(at + i, k), x, S - 2, vel + 6)
                    T.note(self.t(at + i, k + 1), tones(k)[0], S - 2, vel - 26)
            else:                           # broken chords in any meter
                fig = (0, 2, 1, 3, 1, 2) if i % 2 == 0 else (0, 1, 2, 3, 2, 1)
                for k in range(self.nb):
                    T.note(self.t(at + i, 2 * k), tones(2 * k)[fig[k % 6]], 3 * S, vel + (8 if k == 0 else 0))

    def waves(self, n):
        if self.s.get('sea'):
            for b in range(0, n, 2):
                self.tr['hits'].note(self.t(b), 60, min(2, n - b) * self.bar - 3, 88)

    def bassline(self, chords, pat, vel=104, at=0, following=None):
        Song.bassline(self, chords, pat, vel, at, following)

    def groove(self, name, nbars, at=0, fill=True, crash=True, vel=1.0):
        Song.groove(self, name, nbars, at, fill, crash, vel if self.s.get('loud') else vel * .8)

    def section(self, text, follow=None):
        s, w = self.s, text.split()
        what, who, o = w[0], w[1] if len(w) > 1 and '=' not in w[1] else '', dict(x.split('=') for x in w[1:] if '=' in x)
        tune = {'A': s['A'], '?': s['A'], 'B': s['B'], 'C': s.get('C') or s['B'][-4:], 'H': s['A'][:4]}.get(what)
        n = int(o.get('n', len(tune) if tune else 8))
        ch = (self.chord_sets['C' if what == 'C' else 'B' if what == 'B' else 'A'] * 4)[:n]
        self.shift = int(o.get('key', 0))
        if 'k' in who:
            self.tr['guitar'].program(self.t(), P[s['comp_v']])
            self.comp(o.get('comp', s['comp']), ch, 80)
            s['guitar'] = s['comp_v']
        elif 'g' in who:
            s['guitar'] = self.riff_v
        if 'r' in who:
            self.perc(o.get('perc', s['perc']), n, fill=self.nb == 8)
        self.waves(n)
        if 'd' not in who and 'walk' in s and 'bass' not in o:
            text += ' bass=' + s['walk']
        Song.section(self, text, follow)

    def intro(self, kind, first):
        T, steps = self.tr, self.nb * 2
        one = ((0, 'm' if self.minor else 'M'),) * 2
        dom = ((7, 'M'),) * 2
        if kind == 'none':
            return
        if kind == 'comp':                  # the accompaniment alone, a few bells
            T['guitar'].program(0, P[self.s['comp_v']])
            self.comp(self.s['comp'], [one, dom], 74)
            if self.s['perc'] != 'none':
                self.perc(self.s['perc'], 2)
            self.bassline([one, dom], self.s['walk'], 88, following=0)
            T['answer'].program(0, P[self.s['answer']])
            self.answers('answer', ['5:%d' % self.nb, '9:%d' % self.nb], [one, dom], 74, low=67)
            self.waves(2)
            self.b += 2
        elif kind == 'swell':               # out of the silence: kettledrums, strings, the motif in the horns
            ch = [one, ((5, 'M'),) * 2, ((2, 'm'),) * 2, dom]
            self.pads('pad', ch, 84)
            self.arps('sq2', ch, 70, kind='up', rate=2)
            T['second'].program(0, P['strings'])
            self.longnotes('second', ch, 96)
            self.tune('answer', ['5:1 6:1 8:6', '5:1 6:1 8:2 9:4', '5:1 6:1 8:2 11:4', '9:8'][:4], 108, up=-12, prog='horn')
            for b in range(4):
                T['hits'].note(self.t(b), self.near(0 if b < 3 else 7, 36), 10, 90 + 8 * b)
                for i in range(steps // 2 if b == 3 else steps, steps):
                    T['drums'].note(self.t(b, i), SNARE, S, 50 + 60 * i // steps)
            T['drums'].note(self.t(3, steps // 2), ORCH, 8 * S, 90)
            T['bass'].note(self.t(), self.near(0, 33), 3 * self.bar - 2, 92)
            T['bass'].note(self.t(3), self.near(7, 33), self.bar - 2, 104)
            self.b += 4
        else:
            Song.intro(self, kind, first)
        T['lead'].program(self.t(), P[self.lead_name])

    def place(self):
        s = self.s
        self.riff_v = s['guitar']
        loud = s.get('loud') or s.get('drums')
        mix = dict(lead=118, second=90, answer=80, guitar=s.get('guitar_vol', 88), pad=60, bass=100, drums=88 if loud else 80, sq1=40, sq2=36)
        for n, v in mix.items():
            self.tr[n].cc(0, 7, v)
        if s.get('sea'):
            self.tr['hits'].program(0, 122)
            self.tr['hits'].cc(0, 7, 80)
        self.build()


def main():
    only = sys.argv[1:]
    names = []
    for n, s in pt.PLACES.items():
        if only and n not in only:
            continue
        x = Place(s.get('name', 'mus_tm_' + n), dict(s))
        x.place()
        names.append(x.name)
        print('%-16s %3d bars  %s' % (n, x.b, '  '.join(' '.join('%d%s' % p[0] for p in x.chord_sets[k]) for k in 'AB')))
    register(names, '-E -R50 -G_tourmaline_v5 -V080')


if __name__ == '__main__':
    main()
