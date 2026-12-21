#!/usr/bin/env python3
"""Tourmaline: show the German descriptions (src/tourmaline_descs_de.c) when the game runs in German.

GetMoveDescription, GetItemDescription, GetSpeciesPokedexDescription and a new
GetAbilityDescription look into the German tables. A German text that needs a narrower font
starts with a font code; the HGSS Pokédex prints with its own small font and skips that code.
Run from the repository root, after patch_german_names.py.
"""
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

if 'gTourmalineMoveDescsDe' in load('include/tourmaline_names.h'):
    sys.exit('already patched')

patch('include/tourmaline_names.h', '''// The German name if the game runs in German and there is one, else NULL.''', '''// German descriptions (src/tourmaline_descs_de.c), NULL where there is none.
extern const u8 *const gTourmalineSpeciesDescsDe[];
extern const u8 *const gTourmalineMoveDescsDe[];
extern const u8 *const gTourmalineItemDescsDe[];
extern const u8 *const gTourmalineAbilityDescsDe[];

const u8 *Tourmaline_GermanMoveDescription(u32 move);
// The description of an ability in the chosen language.
const u8 *GetAbilityDescription(u32 ability);
// A German text may start with a font code; this skips it, for screens with their own font.
const u8 *Tourmaline_SkipFontCode(const u8 *str);

// The German name if the game runs in German and there is one, else NULL.''')

patch('src/tourmaline_names.c', '''const u8 *GetAbilityName(u32 ability)''', '''const u8 *Tourmaline_GermanMoveDescription(u32 move)
{
    if (move < MOVES_COUNT_ALL && Tourmaline_IsGerman())
        return gTourmalineMoveDescsDe[move];
    return NULL;
}

const u8 *GetAbilityDescription(u32 ability)
{
    if (ability >= ABILITIES_COUNT)
        ability = ABILITY_NONE;
    if (Tourmaline_IsGerman() && gTourmalineAbilityDescsDe[ability] != NULL)
        return gTourmalineAbilityDescsDe[ability];
    return gAbilitiesInfo[ability].description;
}

const u8 *Tourmaline_SkipFontCode(const u8 *str)
{
    if (str != NULL && str[0] == EXT_CTRL_CODE_BEGIN && str[1] == EXT_CTRL_CODE_FONT)
        return str + 3;
    return str;
}

const u8 *GetAbilityName(u32 ability)''')
patch('src/tourmaline_names.c', '#include "move.h"\n', '#include "move.h"\n#include "constants/characters.h"\n')

patch('include/move.h', '''    moveId = SanitizeMoveId(moveId);
    if (GetMoveEffect(moveId) == EFFECT_PLACEHOLDER)
        return gNotDoneYetDescription;
    return gMovesInfo[moveId].description;''', '''    const u8 *german;
    moveId = SanitizeMoveId(moveId);
    if (GetMoveEffect(moveId) == EFFECT_PLACEHOLDER)
        return gNotDoneYetDescription;
    german = Tourmaline_GermanMoveDescription(moveId);
    if (german != NULL)
        return german;
    return gMovesInfo[moveId].description;''')
patch('include/move.h', '''const u8 *Tourmaline_GermanMoveName(u32 move);''', '''const u8 *Tourmaline_GermanMoveName(u32 move);
const u8 *Tourmaline_GermanMoveDescription(u32 move);''')

patch('src/item.c', '''const u8 *GetItemDescription(enum Item itemId)
{
    return gItemsInfo[SanitizeItemId(itemId)].description;''', '''const u8 *GetItemDescription(enum Item itemId)
{
    itemId = SanitizeItemId(itemId);
    if (Tourmaline_IsGerman() && gTourmalineItemDescsDe[itemId] != NULL)
        return gTourmalineItemDescsDe[itemId];
    return gItemsInfo[itemId].description;''')

patch('src/pokemon.c', '''    if (gSpeciesInfo[species].description == NULL)
        return gSpeciesInfo[SPECIES_NONE].description;
    return gSpeciesInfo[species].description;''', '''    if (gSpeciesInfo[species].description == NULL)
        return gSpeciesInfo[SPECIES_NONE].description;
    if (Tourmaline_IsGerman() && gTourmalineSpeciesDescsDe[species] != NULL)
        return gTourmalineSpeciesDescsDe[species];
    return gSpeciesInfo[species].description;''')

patch('src/pokemon_summary_screen.c', 'gAbilitiesInfo[ability].description, 0, 17, 0, 0);',
      'GetAbilityDescription(ability), 0, 17, 0, 0);')
H = 'src/pokedex_plus_hgss.c'
for a in ('ability0', 'ability1', 'abilityHidden'):
    patch(H, 'gAbilitiesInfo[%s].description,' % a, 'Tourmaline_SkipFontCode(GetAbilityDescription(%s)),' % a)
patch(H, 'StringCopy(gStringVar4, GetMoveDescription(move));',
      'StringCopy(gStringVar4, Tourmaline_SkipFontCode(GetMoveDescription(move)));')

for p, s in files.items():
    open(p, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files')
