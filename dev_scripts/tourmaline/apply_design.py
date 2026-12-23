#!/usr/bin/env python3
"""Tourmaline: apply a hand-made generation design (dev_scripts/tourmaline/design/genN.py).
Run from the repository root: python3 dev_scripts/tourmaline/apply_design.py 1"""
import importlib.util, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
from species_lib import Data
from macro_lib import read_macro, patch_macro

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

# Species whose data sits in a shared #define (types are never changed there).
path = 'src/data/pokemon/species_info/gen_%s_families.h' % gen
macros = getattr(mod, 'MACROS', [])
if macros:
    text = open(path, encoding='utf-8').read()
    for note, members in macros:
        for name, (label, types, stats, abil) in members.items():
            if types:
                bad.append((name, 'types in a macro are not supported', types))
            text = patch_macro(text, name, stats, abil)
            n += 1
    open(path, 'w', encoding='utf-8').write(text)
    text = open(path, encoding='utf-8').read()
    for note, members in macros:
        for name, (label, types, stats, abil) in members.items():
            st, ty, ab = read_macro(text, name)
            if stats and st != stats: bad.append((name, 'stats', st))
            if abil and ab != ['ABILITY_' + a for a in abil]: bad.append((name, 'abil', ab))
print('applied', n, 'bad', bad)
