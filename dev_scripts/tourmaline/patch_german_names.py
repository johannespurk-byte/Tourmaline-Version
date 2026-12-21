#!/usr/bin/env python3
"""Tourmaline: show the German names (src/tourmaline_names_de.c) when the game runs in German.

GetSpeciesName, GetMoveName, GetItemName and a new GetAbilityName look into the German tables;
direct uses of the English name fields go through those functions. Run from the repository root.
"""
import re
import sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]

def patch(p, old, new):
    s = load(p)
    if s.count(old) != 1:
        sys.exit('%s: %r found %d times' % (p, old[:70], s.count(old)))
    files[p] = s.replace(old, new)

if 'tourmaline_names.h' in load('src/pokemon.c'):
    sys.exit('already patched')

open('include/tourmaline_names.h', 'w', encoding='utf-8').write('''#ifndef GUARD_TOURMALINE_NAMES_H
#define GUARD_TOURMALINE_NAMES_H

// Tourmaline: German names for Pokémon, moves, items and abilities (src/tourmaline_names_de.c).
// An entry is NULL where the German name is the same as the English one.
extern const u8 *const gTourmalineSpeciesNamesDe[];
extern const u8 *const gTourmalineMoveNamesDe[];
extern const u8 *const gTourmalineItemNamesDe[];
extern const u8 *const gTourmalineAbilityNamesDe[];

// The German name if the game runs in German and there is one, else NULL.
const u8 *Tourmaline_GermanMoveName(u32 move);
// The name of an ability in the chosen language.
const u8 *GetAbilityName(u32 ability);

#endif // GUARD_TOURMALINE_NAMES_H
''')

open('src/tourmaline_names.c', 'w', encoding='utf-8').write('''#include "global.h"
#include "pokemon.h"
#include "move.h"
#include "tourmaline_lang.h"
#include "tourmaline_names.h"

// Tourmaline: pick German or English names.

const u8 *Tourmaline_GermanMoveName(u32 move)
{
    if (move < MOVES_COUNT_ALL && Tourmaline_IsGerman())
        return gTourmalineMoveNamesDe[move];
    return NULL;
}

const u8 *GetAbilityName(u32 ability)
{
    if (ability >= ABILITIES_COUNT)
        ability = ABILITY_NONE;
    if (Tourmaline_IsGerman() && gTourmalineAbilityNamesDe[ability] != NULL)
        return gTourmalineAbilityNamesDe[ability];
    return gAbilitiesInfo[ability].name;
}
''')

# species
patch('src/pokemon.c', '#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_names.h"\n#include "tourmaline_lang.h"\n')
patch('src/pokemon.c', '''    species = SanitizeSpeciesId(species);
    if (gSpeciesInfo[species].speciesName[0] == 0)
        return gSpeciesInfo[SPECIES_NONE].speciesName;
    return gSpeciesInfo[species].speciesName;''', '''    species = SanitizeSpeciesId(species);
    if (gSpeciesInfo[species].speciesName[0] == 0)
        return gSpeciesInfo[SPECIES_NONE].speciesName;
    if (Tourmaline_IsGerman() && gTourmalineSpeciesNamesDe[species] != NULL)
        return gTourmalineSpeciesNamesDe[species];
    return gSpeciesInfo[species].speciesName;''')

# moves: GetMoveName is inline in move.h
patch('include/move.h', '''static inline const u8 *GetMoveName(enum Move moveId)
{
    return gMovesInfo[SanitizeMoveId(moveId)].name;''', '''const u8 *Tourmaline_GermanMoveName(u32 move);

static inline const u8 *GetMoveName(enum Move moveId)
{
    const u8 *german = Tourmaline_GermanMoveName(moveId);
    if (german != NULL)
        return german;
    return gMovesInfo[SanitizeMoveId(moveId)].name;''')

# items
patch('src/item.c', '''    return name == NULL ? gQuestionMarksItemName : name;
}''', '''    if (Tourmaline_IsGerman() && itemId < ITEMS_COUNT && gTourmalineItemNamesDe[itemId] != NULL)
        return gTourmalineItemNamesDe[itemId];

    return name == NULL ? gQuestionMarksItemName : name;
}''')
patch('src/item.c', '''    if (quantity == 1)
    {''', '''    if (quantity == 1 || Tourmaline_IsGerman()) // German: the name as it is, without an English plural
    {''')
s = load('src/item.c')
first_inc = s.index('\n', s.index('#include')) + 1
files['src/item.c'] = s[:first_inc] + '#include "tourmaline_names.h"\n' + s[first_inc:]

# direct uses of the English fields
def replace_field(text, array, field, func):
    out, i, n = [], 0, 0
    key = array + '['
    while True:
        j = text.find(key, i)
        if j < 0:
            break
        k, depth = j + len(key), 1
        while depth:
            depth += {'[': 1, ']': -1}.get(text[k], 0)
            k += 1
        if text.startswith('.' + field, k) and not re.match(r'\w', text[k + 1 + len(field)]):
            out.append(text[i:j] + '%s(%s)' % (func, text[j + len(key):k - 1]))
            i = k + 1 + len(field)
            n += 1
        else:
            out.append(text[i:k])
            i = k
    out.append(text[i:])
    return ''.join(out), n

import glob
total = 0
for p in sorted(glob.glob('src/*.c')):
    if p in ('src/tourmaline_names.c', 'src/tourmaline_names_de.c'):
        continue
    s = load(p)
    s2, a = replace_field(s, 'gAbilitiesInfo', 'name', 'GetAbilityName')
    s2, b = replace_field(s2, 'gMovesInfo', 'name', 'GetMoveName')
    s2, c = replace_field(s2, 'gSpeciesInfo', 'speciesName', 'GetSpeciesName')
    if p == 'src/pokemon.c':  # GetSpeciesName itself reads the field
        s2, c = s, 0
        s2, a = replace_field(s, 'gAbilitiesInfo', 'name', 'GetAbilityName')
        s2, b = replace_field(s2, 'gMovesInfo', 'name', 'GetMoveName')
    if a or b or c:
        if a and 'tourmaline_names.h' not in s2:
            first_inc = s2.index('\n', s2.index('#include')) + 1
            s2 = s2[:first_inc] + '#include "tourmaline_names.h"\n' + s2[first_inc:]
        files[p] = s2
        total += a + b + c
        print('%-36s abilities %2d  moves %d  species %d' % (p, a, b, c))
    elif p not in ('src/pokemon.c', 'src/item.c'):  # those two were patched above
        del files[p]

for p, s in files.items():
    open(p, 'w', encoding='utf-8').write(s)
print('replaced', total, 'direct uses')
