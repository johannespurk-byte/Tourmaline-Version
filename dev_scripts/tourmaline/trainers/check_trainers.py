#!/usr/bin/env python3
"""Tourmaline: checks the teams of all trainers: python3 dev_scripts/tourmaline/trainers/check_trainers.py"""
import collections
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_trainers import *

bad, uses, moves, items = [], collections.Counter(), collections.Counter(), collections.Counter()
modes = collections.defaultdict(set)
for path in FILES:
    for name, head, mons, tail in split(path)[1]:
        text = None
        mode = field(head, 'Difficulty', 'Normal')
        modes[name, is_boss(name, head)].add(mode)
        where = name + ' ' + mode
        if name == 'NONE':
            continue
        if not 1 <= len(mons) <= 6:
            bad.append(where + ': %d POKeMON' % len(mons))
        if len({line(m['species']) for m in mons}) < len(mons) and not name.startswith('ISLE_'):
            bad.append(where + ': one line twice')
        held = [m['item'] for m in mons if m['item']]
        if mode == 'Extreme' and (len(held) < len(mons) or len(set(held)) < len(held)):
            bad.append(where + ': items %s' % held)
        for m in mons:
            n = m['species']
            uses[n] += 1; moves.update(m['moves']); items[m['item']] += 1
            if n not in SPECIES:
                bad.append(where + ': no POKeMON ' + n); continue
            s = SPECIES[n]
            learns = {x for k in lineage(n) for x in [y for _, y in SPECIES[k]['level']] + SPECIES[k]['teach'] + SPECIES[k]['egg']}
            if len(set(m['moves'])) != 4:
                bad.append('%s: %s has %d moves' % (where, n, len(set(m['moves']))))
            for x in m['moves']:
                if x not in MOVES or x not in learns and not name.startswith('ISLE_S'):
                    bad.append('%s: %s cannot learn %s' % (where, n, x))
            if not any(MOVES[x]['cat'] != 'STATUS' for x in m['moves'] if x in MOVES):
                bad.append('%s: %s has no attack' % (where, n))
            if m['ability'] not in s['abilities']:
                bad.append('%s: %s has not the ability %s' % (where, n, m['ability']))
            if m['item'] and m['item'] not in ITEMS:
                bad.append('%s: no item %s' % (where, m['item']))
            if mode != 'Normal' and set(m['iv']) != {31} or mode == 'Extreme' and sum(m['evs']) < 500:
                bad.append('%s: %s IVs %s EVs %s' % (where, n, m['iv'], m['evs']))
for (n, b), v in modes.items():
    if b and len(v) != 3:
        bad.append(n + ' has only ' + ', '.join(v))
print(len(modes), 'trainers,', sum(b for _, b in modes), 'important ones with three teams,', sum(uses.values()), 'POKeMON of', len(uses), 'kinds')
if '-v' in sys.argv:
    print('most frequent:', uses.most_common(25)); print('moves:', moves.most_common(40)); print('items:', items.most_common(30))
print('\n'.join(bad) or 'everything all right')
sys.exit(bool(bad))
