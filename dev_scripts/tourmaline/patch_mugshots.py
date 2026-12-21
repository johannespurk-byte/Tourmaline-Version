#!/usr/bin/env python3
"""Tourmaline mugshots: 11 more colours, the new banner, and mugshots for the bosses.

Run from the repository root after make_mugshot_gfx.py. Safe to run again.
"""
import re

NEW = ['BROWN', 'GOLD', 'SILVER', 'RED', 'ORANGE', 'WHITE', 'BLACK', 'LIGHT_BLUE', 'DARK_GREEN', 'BRONZE', 'PLATINUM']


def patch(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    if new in s:
        print(f'{path}: already done')
        return
    assert s.count(old) == count, (path, old[:60], s.count(old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))
    print(f'{path}: ok')


# the colour list
patch('include/battle_transition.h', '    MUGSHOT_COLOR_YELLOW,\n    MUGSHOT_COLOR_COUNT',
      '    MUGSHOT_COLOR_YELLOW,\n' + ''.join(f'    MUGSHOT_COLOR_{c},\n' for c in NEW) + '    MUGSHOT_COLOR_COUNT')

# 17 values do not fit in 3 bits: the colour gets the free byte after the trainer class
patch('include/data.h', '    u8 trainerClass;\n    u16 encounterMusic:5;',
      '    u8 trainerClass;\n    u8 mugshotColor;\n    u16 encounterMusic:5;')
patch('include/data.h', '    u16 mugshotColor:3;\n    u16 partySize:3;\n    u16 padding:1;',
      '    u16 partySize:3;\n    u16 padding:4;')

# the palettes and the bigger banner tile set
c = 'src/battle_transition.c'
patch(c, 'static const u16 sMugshotPal_Brendan[]',
      ''.join(f'static const u16 sMugshotPal_{n.title().replace("_", "")}[] = INCGFX_U16("graphics/battle_transitions/{n.lower()}_bg.pal", ".gbapal");\n' for n in NEW)
      + 'static const u16 sMugshotPal_Brendan[]')
patch(c, '    [MUGSHOT_COLOR_YELLOW] = sMugshotPal_Yellow\n',
      '    [MUGSHOT_COLOR_YELLOW] = sMugshotPal_Yellow,\n'
      + ''.join(f'    [MUGSHOT_COLOR_{n}] = sMugshotPal_{n.title().replace("_", "")},\n' for n in NEW))
patch(c, '    CpuSet(sEliteFour_Tileset, tileset, 0xF0);',
      '    CpuSet(sEliteFour_Tileset, tileset, sizeof(sEliteFour_Tileset) / 2);')

# who gets which mugshot
BOSSES = [
    (r'ROXANNE_\d', 'Brown'), (r'BRAWLY_\d', 'Orange'), (r'WATTSON_\d', 'Yellow'), (r'FLANNERY_\d', 'Red'),
    (r'NORMAN_\d', 'Bronze'), (r'WINONA_\d', 'White'), (r'TATE_AND_LIZA_\d', 'Pink'), (r'JUAN_\d', 'Blue'),
    (r'SIDNEY', 'Black'), (r'PHOEBE', 'Purple'), (r'GLACIA', 'Light Blue'), (r'DRAKE', 'Dark Green'),
    (r'WALLACE', 'Platinum'),
    (r'(BRENDAN|MAY)_(ROUTE|RUSTBORO|LILYCOVE)_\d*_?\w+', 'Gold'),
    (r'WALLY_\w+', 'Green'), (r'MAXIE_\w+', 'Red'), (r'ARCHIE', 'Silver'),
]
p = 'src/data/trainers.party'
s = open(p, encoding='utf-8').read()
blocks = re.split(r'(?m)^(?==== TRAINER_)', s)
n = 0
for i, b in enumerate(blocks):
    m = re.match(r'=== TRAINER_(\w+) ===', b)
    if not m:
        continue
    color = next((col for pat, col in BOSSES if re.fullmatch(pat, m.group(1))), None)
    if color is None:
        continue
    head, sep, rest = b.partition('\n\n')
    head = '\n'.join(l for l in head.split('\n') if not l.startswith('Mugshot:'))
    blocks[i] = head + f'\nMugshot: {color}' + sep + rest
    n += 1
open(p, 'w', encoding='utf-8').write(''.join(blocks))
print(f'{p}: {n} trainers with a mugshot')
