#!/usr/bin/env python3
"""Tourmaline: the guest characters with an overworld sprite become templates of the character builder.
Edits tools/paperdoll/generate.py; run tools/paperdoll/generate.py afterwards. Run from the repository root."""
import sys

p = 'tools/paperdoll/generate.py'
t = open(p, encoding='utf-8').read()
if '"people/guests/' in t:
    sys.exit('already patched')
# id, builder name (German), sheet, female, bike/surf/fish template, front pic, front symbol, back pic, back symbol
G = [
    ('marnie', 'MARY', 'marnie', True, 'gloria', 'MARNIE', 'Marnie', 'GLORIA', 'Gloria'),
    ('hop', 'HOP', 'hop', False, 'victor', 'HOP', 'Hop', 'VICTOR', 'Victor'),
    ('lillie', 'LILLY', 'lillie', True, 'selene', 'LILLIE', 'Lillie', 'SELENE', 'Selene'),
    ('shelly', 'SHELLY', 'shelly', True, 'may', 'SHELLY', 'Shelly', 'MAY', 'May'),
    ('diantha', 'DIANTHA', 'diantha', True, 'serena', 'DIANTHA', 'Diantha', 'SERENA', 'Serena'),
    ('leon', 'DELION', 'leon', False, 'victor', 'LEON', 'Leon', 'VICTOR', 'Victor'),
    ('zinnia', 'AMALIA', 'zinnia', True, 'may', 'ZINNIA', 'Zinnia', 'MAY', 'May'),
    ('n', 'N', 'n', False, 'hilbert', 'N', 'N', 'HILBERT', 'Hilbert'),
    ('xerosic', 'XEROS', 'xerosic', False, 'calem', 'XEROSIC', 'Xerosic', 'STEVEN', 'Steven'),
    ('plumeria', 'FRAN', 'plumeria', True, 'selene', 'PLUMERIA', 'Plumeria', 'SELENE', 'Selene'),
    ('lusamine', 'SAMANTHA', 'lusamine', True, 'selene', 'LUSAMINE', 'Lusamine', 'SELENE', 'Selene'),
    ('gladion', 'GLADIO', 'gladion', False, 'elio', 'GLADION', 'Gladion', 'STEVEN', 'Steven'),
    ('faba', 'FABIAN', 'faba', False, 'elio', 'FABA', 'Faba', 'STEVEN', 'Steven'),
]


def sub(old, new):
    global t
    if t.count(old) != 1:
        sys.exit('generate.py: no unique match for %r' % old[:60])
    t = t.replace(old, new)


sub('    ("galactic_b", "GALACTIC", "people/galactic_grunt_2.png", False, "lucas"),\n]\n',
    '    ("galactic_b", "GALACTIC", "people/galactic_grunt_2.png", False, "lucas"),\n'
    '    # Tourmaline guest characters (nine 32x32 frames, made by dev_scripts/tourmaline/make_guest_gfx.py)\n'
    + ''.join('    ("%s", "%s", "people/guests/%s.png", %s, "%s"),\n' % (i, n, s, f, h) for i, n, s, f, h, *_ in G) + ']\n')
sub('WIDE_SHEETS = {"piers", "yell_m", "guzma", "skull", "lysandre", "galactic_b"}',
    'WIDE_SHEETS = {"piers", "yell_m", "guzma", "skull", "lysandre", "galactic_b",\n               '
    + ', '.join('"%s"' % g[0] for g in G) + '}')
sub('    "galactic_b": ("GALACTIC_GRUNT_M", "GalacticGruntM", "STEVEN", "Steven"),\n}\n',
    '    "galactic_b": ("GALACTIC_GRUNT_M", "GalacticGruntM", "STEVEN", "Steven"),\n'
    '    # guests: their own battle picture; the back pic of a hero of their region (men without a hat: Steven)\n'
    + ''.join('    "%s": ("%s", "%s", "%s", "%s"),\n' % (g[0], g[5], g[6], g[7], g[8]) for g in G) + '}\n')
open(p, 'w', encoding='utf-8').write(t)
print('builder templates added:', len(G))
