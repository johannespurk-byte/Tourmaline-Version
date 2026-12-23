#!/usr/bin/env python3
"""Tourmaline: German names for Pokémon, moves, items and abilities.

Reads the name tables of the PokeAPI project (https://github.com/PokeAPI/pokeapi, folder
data/v2/csv: pokemon_species(_names), moves/move_names, items/item_names, abilities/ability_names)
and writes src/tourmaline_names_de.c with one table per kind, indexed by the game's constants.
Each game entry is matched by its constant (MOVE_THUNDER_PUNCH <-> thunder-punch) or, failing
that, by its English name, so forms like SPECIES_VENUSAUR_MEGA get the base name too.
Names longer than the game allows are left out (listed at the end) and stay English.

Usage, from the repository root:  python3 dev_scripts/tourmaline/make_german_names.py <csv folder>
"""
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from german_hand_names import HAND_NAMES  # noqa: E402

DE, EN = '6', '9'
CSV = sys.argv[1]
LIMITS = {'species': 12, 'move': 16, 'item': 20, 'ability': 16}

# characters the game can show (single characters from charmap.txt)
ALLOWED = set()
for line in open('charmap.txt', encoding='utf-8'):
    m = re.match(r"^'(.)'\s*=", line)
    if m:
        ALLOWED.add(m.group(1))
ALLOWED.add(' ')
FIX = {'\u2019': '’', "'": '’', '\u00a0': ' ', '♀': '♀', '♂': '♂'}


def norm(s):
    s = s.lower().replace('é', 'e').replace('♀', 'f').replace('♂', 'm')
    return re.sub(r'[^a-z0-9]', '', s)


def read(name):
    with open(os.path.join(CSV, name + '.csv'), encoding='utf-8') as f:
        return list(csv.DictReader(f))


def tables(kind_csv, names_csv, id_col):
    ident = {r['id']: r['identifier'] for r in read(kind_csv)}
    de, en = {}, {}
    for r in read(names_csv):
        if r['local_language_id'] == DE:
            de[r[id_col]] = r['name']
        elif r['local_language_id'] == EN:
            en[r[id_col]] = r['name']
    by_ident = {}
    by_en = {}
    for i, idf in ident.items():
        if i in de:
            by_ident[re.sub(r'[^a-z0-9]', '_', idf.lower())] = de[i]
            if i in en:
                by_en.setdefault(norm(en[i]), de[i])
    return by_ident, by_en


def game_entries(path, prefix, field):
    """(constant, English name) pairs from a data file."""
    text = open(path, encoding='utf-8').read()
    out = []
    for m in re.finditer(r'\[(' + prefix + r'\w+)\]\s*=\s*\{', text):
        body = text[m.end():m.end() + 3000]
        f = re.search(r'\.' + field + r'\s*=\s*(?:_|COMPOUND_STRING|ITEM_NAME)\("((?:[^"\\]|\\.)*)"', body)
        nxt = re.search(r'\[' + prefix + r'\w+\]\s*=\s*\{', body)
        if f and (not nxt or f.start() < nxt.start()):
            out.append((m.group(1), f.group(1)))
    return out


def clean(name):
    s = ''.join(FIX.get(c, c) for c in name)
    if any(c not in ALLOWED for c in s) or '"' in s:
        return None
    return s


def build(kind, entries, prefix, by_ident, by_en):
    rows, too_long, missing, seen = [], [], 0, set()
    for const, english in entries:
        if const in seen:
            continue
        seen.add(const)
        key = const[len(prefix):].lower()
        de = HAND_NAMES.get(const) or by_ident.get(key) or by_en.get(norm(english))
        if de is None:
            missing += 1
            continue
        de = clean(de)
        if de is None or de == english:
            continue
        if len(de) > LIMITS[kind]:
            too_long.append('%s: %s' % (const, de))
            continue
        rows.append((const, de))
    return rows, too_long, missing


species = []
for fn in sorted(os.listdir('src/data/pokemon/species_info')):
    species += game_entries('src/data/pokemon/species_info/' + fn, 'SPECIES_', 'speciesName')
parts = {
    'species': (species, 'SPECIES_', tables('pokemon_species', 'pokemon_species_names', 'pokemon_species_id')),
    'move': (game_entries('src/data/moves_info.h', 'MOVE_', 'name'), 'MOVE_', tables('moves', 'move_names', 'move_id')),
    'item': (game_entries('src/data/items.h', 'ITEM_', 'name'), 'ITEM_', tables('items', 'item_names', 'item_id')),
    'ability': (game_entries('src/data/abilities.h', 'ABILITY_', 'name'), 'ABILITY_', tables('abilities', 'ability_names', 'ability_id')),
}
ARRAYS = {'species': ('gTourmalineSpeciesNamesDe', 'NUM_SPECIES'), 'move': ('gTourmalineMoveNamesDe', 'MOVES_COUNT_ALL'),
          'item': ('gTourmalineItemNamesDe', 'ITEMS_COUNT'), 'ability': ('gTourmalineAbilityNamesDe', 'ABILITIES_COUNT')}

out = ['// Tourmaline: German names, made by dev_scripts/tourmaline/make_german_names.py',
       '// from the PokeAPI name tables and german_hand_names.py. Do not edit by hand.',
       '#include "global.h"', '#include "constants/species.h"', '#include "constants/moves.h"',
       '#include "constants/items.h"', '#include "constants/abilities.h"', '#include "tourmaline_names.h"', '']
report = []
for kind, (entries, prefix, (by_ident, by_en)) in parts.items():
    rows, too_long, missing = build(kind, entries, prefix, by_ident, by_en)
    arr, count = ARRAYS[kind]
    out.append('const u8 *const %s[%s] =' % (arr, count))
    out.append('{')
    out += ['    [%s] = COMPOUND_STRING("%s"),' % (c, n) for c, n in rows]
    out.append('};')
    out.append('')
    report.append('%-8s %4d of %4d German, %3d not in PokeAPI, %d too long' % (kind, len(rows), len(entries), missing, len(too_long)))
    report += ['    too long: ' + t for t in too_long]
open('src/tourmaline_names_de.c', 'w', encoding='utf-8').write('\n'.join(out))
print('\n'.join(report))
