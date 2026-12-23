#!/usr/bin/env python3
"""Tourmaline: the second round of guests with walking frames as character builder templates
(after patch_paperdoll_guests.py). Run tools/paperdoll/generate.py afterwards. Run from the repository root."""
import sys

p = 'tools/paperdoll/generate.py'
t = open(p, encoding='utf-8').read()
if '"people/guests/courtney.png"' in t:
    sys.exit('already patched')
G = [
    ('courtney', 'COURTNEY', 'courtney', True, 'may', 'COURTNEY', 'Courtney', 'MAY', 'May'),
    ('mars', 'MARS', 'mars', True, 'dawn', 'MARS', 'Mars', 'DAWN', 'Dawn'),
    ('saturn', 'SATURN', 'saturn', False, 'lucas', 'SATURN', 'Saturn', 'STEVEN', 'Steven'),
    ('barry', 'BARRY', 'barry', False, 'lucas', 'BARRY', 'Barry', 'LUCAS', 'Lucas'),
    ('cynthia', 'CYNTHIA', 'cynthia', True, 'dawn', 'CYNTHIA', 'Cynthia', 'DAWN', 'Dawn'),
    ('hugh', 'MATISSE', 'hugh', False, 'nate', 'HUGH', 'Hugh', 'NATE', 'Nate'),
]


def sub(old, new):
    global t
    if t.count(old) != 1:
        sys.exit('generate.py: no unique match for %r' % old[:60])
    t = t.replace(old, new)


sub('    ("faba", "FABIAN", "people/guests/faba.png", False, "elio"),\n',
    '    ("faba", "FABIAN", "people/guests/faba.png", False, "elio"),\n'
    + ''.join('    ("%s", "%s", "people/guests/%s.png", %s, "%s"),\n' % (i, n, s, f, h) for i, n, s, f, h, *_ in G))
sub('"gladion", "faba"}', '"gladion", "faba",\n               ' + ', '.join('"%s"' % g[0] for g in G) + '}')
sub('    "faba": ("FABA", "Faba", "STEVEN", "Steven"),\n',
    '    "faba": ("FABA", "Faba", "STEVEN", "Steven"),\n'
    + ''.join('    "%s": ("%s", "%s", "%s", "%s"),\n' % (g[0], g[5], g[6], g[7], g[8]) for g in G))
open(p, 'w', encoding='utf-8').write(t)
print('builder templates added:', len(G))
