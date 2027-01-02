"""Tourmaline: enters songs in songs.h, song_table.inc and midi.cfg. New ones get the next free number."""
import json
import os
import re


def register(names, options, player='MUSIC_PLAYER_BGM', after=None):
    p = 'sound/songs/midi/midi.cfg'
    t = open(p).read()
    v = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'volumes.json')
    vol = json.load(open(v)) if os.path.exists(v) else {}   # measured by level.py
    for n in names:
        o = re.sub(r'-V\d+', '-V%03d' % vol[n], options) if n in vol else options
        l = '%-30s %s\n' % (n + '.mid:', o)
        new = re.sub(r'^%s\.mid:.*\n' % n, l, t, flags=re.M)
        t = new if re.search(r'^%s\.mid:' % n, t, re.M) else t.rstrip('\n') + '\n' + l
    open(p, 'w').write(t)
    h, tab = 'include/constants/songs.h', 'sound/song_table.inc'
    for n in names:
        s, u = open(h).read(), open(tab).read()
        if re.search(r'#define %s\s' % n.upper(), s):
            continue
        num = u.count('\tsong ')
        last = [x for x in re.findall(r'#define (\w+) +(\d+)', s) if int(x[1]) == num - 1][-1][0]
        s = re.sub(r'(#define %s +\d+.*\n)' % last, lambda m: m[1] + '#define %-27s %d\n' % (n.upper(), num), s)
        open(h, 'w').write(s)
        k = u.rindex('\tsong ')
        e = u.index('\n', k) + 1
        open(tab, 'w').write(u[:e] + '\tsong %s, %s, 0\n' % (n, player) + u[e:])
