#!/usr/bin/env python3
"""Tourmaline: distils sets.json, the usual tournament set of every POKeMON, from the npm package @smogon/sets (2.0.0):
     npm pack @smogon/sets && tar xzf *.tgz && python3 dev_scripts/tourmaline/trainers/make_sets.py package
   ONLY the part "stats" is used (usage on the official Pokemon Showdown server, MIT License). The part "dex" are the
   written analyses of smogon.com, which must not be used without permission."""
import json
import os
import re
import sys

ORDER = 'nationaldex ou uu ru nu pu zu lc battlestadiumsingles battlespotsingles monotype doublesou ubers anythinggoes'.split()


def const(name):
    name = name.replace("’", '').replace("'", '').replace('é', 'e').replace('.', '').replace(':', '').replace('%', '')
    return re.sub(r'[^A-Z0-9]+', '_', name.upper()).strip('_')


FIX = {'MR_MIME': 'MR_MIME', 'NIDORAN_F': 'NIDORAN_F', 'FARFETCHD': 'FARFETCHD', 'HYPE_VOICE': 'HYPER_VOICE'}
out = {}
for gen in (8, 7, 6, 5, 4):
    d = json.load(open(os.path.join(sys.argv[1], 'gen%d.json' % gen)))
    for form in ORDER:
        for mon, sets in d.get('gen%d%s' % (gen, form), {}).get('stats', {}).items():
            for s in sets.values():
                first = lambda v: v[0] if isinstance(v, list) else v
                moves = [const(first(m)) for m in s['moves']]
                e = first(s.get('evs', {})) or {}
                out.setdefault(FIX.get(const(mon), const(mon)), []).append(dict(src='gen%d%s' % (gen, form), ability=const(first(s.get('ability', '')) or ''), item=const(first(s.get('item', '')) or ''),
                    nature=first(s.get('nature', 'Hardy')), evs=[e.get(k, 0) for k in ('hp', 'atk', 'def', 'spa', 'spd', 'spe')], moves=moves))
path = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'sets.json')
with open(path, 'w') as f:
    f.write('{\n' + ',\n'.join('%s: %s' % (json.dumps(k), json.dumps(v[:6])) for k, v in sorted(out.items())) + '\n}\n')
print(len(out), 'species', os.path.getsize(path))
