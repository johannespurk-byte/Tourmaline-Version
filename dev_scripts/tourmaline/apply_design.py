#!/usr/bin/env python3
"""Tourmaline: apply a hand-made generation design (dev_scripts/tourmaline/design/genN.py).
Run from the repository root: python3 dev_scripts/tourmaline/apply_design.py 1"""
import importlib.util, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
from species_lib import Data

gen = sys.argv[1]
spec = importlib.util.spec_from_file_location('design', 'dev_scripts/tourmaline/design/gen%s.py' % gen)
mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)
d = Data()
n = 0
for note, members in mod.FAMILIES:
    for name, (types, stats, abil) in members.items():
        sp = d.species[name]
        sp.set_stats(stats)
        if types:
            sp.set_types(['TYPE_' + t for t in types])
        if abil:
            sp.set_abilities(['ABILITY_' + a for a in abil])
        n += 1
d.save()
d2 = Data()
bad = []
for note, members in mod.FAMILIES:
    for name, (types, stats, abil) in members.items():
        sp = d2.species[name]
        if sp.stats != stats: bad.append((name, 'stats', sp.stats))
        if types and [t.strip() for t in sp.types] != ['TYPE_' + t for t in types]: bad.append((name, 'types', sp.types))
        if abil and sp.abilities != ['ABILITY_' + a for a in abil]: bad.append((name, 'abil', sp.abilities))
print('applied', n, 'bad', bad)
