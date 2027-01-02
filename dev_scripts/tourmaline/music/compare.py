#!/usr/bin/env python3
"""Tourmaline: how alike are the themes? Compares every pair of songs: beat, drums, bass, tune, harmony, instruments, form, tempo.
   python3 dev_scripts/tourmaline/music/compare.py [git revision]     100 = the same, above 75 one would mix them up"""
import glob
import itertools
import os
import re
import subprocess
import sys
import tempfile

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def features(path):
    tpq, ev = load(path)
    bpm, num = 120, (4, 4)
    for t, e in ev:
        if e[0] == 'tempo':
            bpm = e[1]
            break
    drums = np.zeros((3, 48))
    bass, lead = np.zeros(48), np.zeros(48)
    inst, pcs, dens = {}, np.zeros(12), {}
    prog, tune = {}, []
    for t, e in ev:
        if e[0] == 'prog':
            prog[e[1]] = e[2]
        elif e[0] == 'on':
            ch, k = e[1], e[2]
            beat = t / tpq
            inst[prog.get(ch, 0)] = inst.get(prog.get(ch, 0), 0) + 1
            dens[int(beat // 16)] = dens.get(int(beat // 16), 0) + 1
            pos = int(round(beat * 4)) % 48
            if ch == 6:
                drums[0 if k in (36, 41, 43) else 1 if k in (38, 39, 40, 65) else 2, pos] += 1
            else:
                pcs[k % 12] += 1
                if ch == 5:
                    bass[pos] += 1
                if ch == 0:
                    lead[pos] += 1
                    tune.append((beat, k))
    steps = {}
    for (a, p), (b, q) in zip(tune, tune[1:]):
        g = (max(-12, min(12, q - p)), min(8, round((b - a) * 2)))
        steps[g] = steps.get(g, 0) + 1
    d = np.array([dens.get(i, 0) for i in range(16)], float)
    return dict(bpm=bpm, drums=drums.ravel(), bass=bass, lead=lead, inst=inst, pcs=pcs, steps=steps, dens=d)


def load(path):
    """-> ticks per quarter, [(tick, event)] sorted; events: ('tempo', bpm), ('prog', channel, n), ('on', channel, key)"""
    b = open(path, 'rb').read()
    tpq, i, out = int.from_bytes(b[12:14], 'big'), 14, []
    while i < len(b):
        n = int.from_bytes(b[i + 4:i + 8], 'big')
        p, end, t, st = i + 8, i + 8 + n, 0, 0

        def var():
            nonlocal p
            v = 0
            while True:
                c = b[p]
                p += 1
                v = v << 7 | c & 127
                if c < 128:
                    return v
        while p < end:
            t += var()
            if b[p] >= 128:
                st = b[p]
                p += 1
            if st == 255:
                k = b[p]
                p += 1
                n2 = var()
                if k == 0x51:
                    out.append((t, ('tempo', 6e7 / int.from_bytes(b[p:p + n2], 'big'))))
                p += n2
                continue
            if st in (0xF0, 0xF7):
                p += var()
                continue
            x = b[p]
            p += 1
            if st >> 4 in (12, 13):
                if st >> 4 == 12:
                    out.append((t, ('prog', st & 15, x)))
                continue
            y = b[p]
            p += 1
            if st >> 4 == 9 and y:
                out.append((t, ('on', st & 15, x)))
        i = end
    out.sort(key=lambda x: (x[0], x[1][0] == 'on'))
    return tpq, out


def cos(a, b):
    if isinstance(a, dict):
        k = sorted(set(a) | set(b), key=str)
        a, b = np.array([a.get(x, 0) for x in k], float), np.array([b.get(x, 0) for x in k], float)
    n = np.linalg.norm(a) * np.linalg.norm(b)
    return float(a @ b / n) if n else 0.


def alike(a, b):
    w = dict(drums=2, bass=1.5, lead=1.5, inst=2, steps=1.5, dens=.5)
    s = sum(v * cos(a[k], b[k]) for k, v in w.items())
    s += .7 * max(cos(a['pcs'], np.roll(b['pcs'], r)) for r in range(12))
    s += 1.3 * max(0, 1 - abs(a['bpm'] - b['bpm']) / 30)
    return 100 * s / (sum(w.values()) + 2)


def main():
    here, tmp = 'sound/songs/midi/', None
    names = sorted(os.path.basename(f) for pat in ('mus_tm_vs_*', 'mus_tm_enc_*', 'mus_tm_victory_*', 'mus_vs_*', 'mus_encounter_*', 'mus_victory_*') for f in glob.glob(here + pat + '.mid'))
    songs = re.findall(r'^\tsong (\w+)', open('sound/song_table.inc').read(), re.M)
    from place_themes import PLACES
    world = [x.get('name', 'mus_tm_' + n) + '.mid' for n, x in PLACES.items()] + ['mus_gym.mid', 'mus_poke_center.mid', 'mus_poke_mart.mid']
    names = [n for n in names + world if n[:-4] in songs]
    if len(sys.argv) > 1:
        tmp = tempfile.mkdtemp()
        for n in names:
            open(tmp + '/' + n, 'wb').write(subprocess.run(['git', 'show', '%s:%s%s' % (sys.argv[1], here, n)], capture_output=True).stdout)
        here = tmp + '/'
    f = {n: features(here + n) for n in names}
    for title, group in (('world', world), ('battle', [n for n in names if '_vs_' in n]), ('encounter', [n for n in names if 'enc' in n]), ('victory', [n for n in names if 'victory' in n])):
        v = sorted(((alike(f[a], f[b]), a[4:-4], b[4:-4]) for a, b in itertools.combinations(group, 2)), reverse=True)
        x = np.array([y[0] for y in v])
        print('%-9s %3d songs: %.0f on average, %d of %d pairs above 75' % (title, len(group), x.mean(), (x > 75).sum(), len(x)))
        for y in v[:8]:
            print('          %.0f  %s / %s' % y)


if __name__ == '__main__':
    main()
