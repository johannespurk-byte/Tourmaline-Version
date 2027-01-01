#!/usr/bin/env python3
"""Tourmaline: finds songs that the game wants to play although sound/song_table.inc leaves them out (they would be silent).
   python3 dev_scripts/tourmaline/music/check_songs.py"""
import glob
import json
import os
import re
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
out = {m.upper() for m in re.findall(r'@ not used: (\w+)', open('sound/song_table.inc').read())}
use = {}
# not counted: the list of the debug menu and the intro of FireRed
files = [f for d in ('src', 'src/tourmaline', 'data', 'data/scripts', 'data/maps/*', 'src/data', 'src/data/tourmaline/*') for e in ('c', 'h', 'inc', 's', 'party') for f in glob.glob('%s/*.%s' % (d, e))]
files = [f for f in files if f not in ('src/debug.c', 'src/intro_frlg.c')]
for f in files:
    t = open(f, encoding='utf-8').read()
    t = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), t, flags=re.S) if not f.endswith('.party') else re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    for i, l in enumerate(t.split('\n'), 1):
        for s in re.findall(r'\b(?:MUS|SE|PH)_\w+', l.split('//')[0]):
            if s in out:
                use.setdefault(s, []).append('%s:%d' % (f, i))
for f in glob.glob('data/maps/*/map.json'):
    s = json.load(open(f)).get('music')
    if s in out:
        use.setdefault(s, []).append(f)
for s, w in sorted(use.items()):
    print('%-34s %s' % (s, ', '.join(w[:5]) + (' ...' if len(w) > 5 else '')))
print('%d songs are left out, %d of them are wanted%s' % (len(out), len(use), ': they would be silent!' if use else '. All right'))
sys.exit(bool(use))
