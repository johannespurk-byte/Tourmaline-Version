#!/usr/bin/env python3
"""Tourmaline: Jukebox Rotom (Electric/Sound), chosen with the Rotom Catalog. Run from the repository root."""
import re, sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:200]}')
    files[p] = files[p].replace(old, new)

SP = 'include/constants/species.h'
if 'SPECIES_ROTOM_JUKEBOX' in load(SP):
    sys.exit('already patched')
sub(SP, '    SPECIES_CASTFORM_ECLIPSE = 1576,\n', '    SPECIES_CASTFORM_ECLIPSE = 1576,\n    SPECIES_ROTOM_JUKEBOX = 1577,\n')

G = 'src/data/graphics/pokemon.h'
out = []
for line in load(G).splitlines(True):
    out.append(line)
    if 'RotomMow' in line:
        out.append(line.replace('RotomMow', 'RotomJukebox').replace('rotom/mow/', 'rotom/jukebox/'))
files[G] = ''.join(out)

F = 'src/data/object_events/object_event_pic_tables_followers.h'
old = 'static const struct SpriteFrameImage sPicTable_RotomMow[] = {\n    overworld_ascending_frames(gObjectEventPic_RotomMow, 4, 4),\n};\n'
sub(F, old, old + old.replace('RotomMow', 'RotomJukebox'))

S = 'src/data/pokemon/species_info/gen_4_families.h'
s = load(S)
a = s.index('    [SPECIES_ROTOM_MOW] =\n')
b = s.index('    },\n', s.index('.formChangeTable = sRotomFormChangeTable', a)) + len('    },\n')
e = s[a:b].replace('ROTOM_MOW', 'ROTOM_JUKEBOX').replace('RotomMow', 'RotomJukebox')
e = re.sub(r'    #if P_UPDATED_TYPES >= GEN_5\n        \.types = MON_TYPES\(TYPE_ELECTRIC, TYPE_GRASS\),\n    #else\n        \.types = ROTOM_FAMILY_TYPES,\n    #endif\n',
           '        .types = MON_TYPES(TYPE_ELECTRIC, TYPE_SOUND),\n', e)
assert 'TYPE_SOUND' in e, 'types not replaced'
e = e.replace('ABILITY_LEAF_CATCHER', 'ABILITY_PUNK_ROCK')
e = e.replace('.bodyColor = BODY_COLOR_RED', '.bodyColor = BODY_COLOR_BROWN')
e = re.sub(r'\.description = COMPOUND_STRING\(\n.*?\),\n', lambda m: (
    '.description = COMPOUND_STRING(\n'
    '            "Rotom has slipped into an old jukebox.\\n"\n'
    '            "It plays loud music day and night and\\n"\n'
    '            "flashes its lights to the beat. Its notes\\n"\n'
    '            "carry enough charge to shake the ground."),\n'), e, count=1, flags=re.S)
e = re.sub(r'\.frontPicSize = MON_COORDS_SIZE\(\d+, \d+\)', '.frontPicSize = MON_COORDS_SIZE(64, 56)', e, count=1)
e = re.sub(r'\.frontPicYOffset = \d+', '.frontPicYOffset = 4', e, count=1)
e = re.sub(r'\.backPicSize = MON_COORDS_SIZE\(\d+, \d+\)', '.backPicSize = MON_COORDS_SIZE(64, 56)', e, count=1)
e = re.sub(r'\.backPicYOffset = \d+', '.backPicYOffset = 6', e, count=1)
e = e.replace('.iconPalIndex = 0,', '.iconPalIndex = 3,')
files[S] = s[:b] + e + s[b:]

FS = 'src/data/pokemon/form_species_tables.h'
sub(FS, '    SPECIES_ROTOM_MOW,\n    FORM_SPECIES_END,', '    SPECIES_ROTOM_MOW,\n    SPECIES_ROTOM_JUKEBOX,\n    FORM_SPECIES_END,')
FC = 'src/data/pokemon/form_change_tables.h'
sub(FC, '    {FORM_CHANGE_ITEM_USE_MULTICHOICE, SPECIES_ROTOM_MOW,   ITEM_ROTOM_CATALOG, 5},\n',
    '    {FORM_CHANGE_ITEM_USE_MULTICHOICE, SPECIES_ROTOM_MOW,   ITEM_ROTOM_CATALOG, 5},\n'
    '    {FORM_CHANGE_ITEM_USE_MULTICHOICE, SPECIES_ROTOM_JUKEBOX, ITEM_ROTOM_CATALOG, 6},\n')

P = 'src/party_menu.c'
sub(P, '    MENU_CATALOG_MOWER,\n', '    MENU_CATALOG_MOWER,\n    MENU_CATALOG_JUKEBOX,\n')
sub(P, 'static void CursorCb_CatalogMower(u8);\n', 'static void CursorCb_CatalogMower(u8);\nstatic void CursorCb_CatalogJukebox(u8);\n')
sub(P, '''static void CursorCb_CatalogMower(u8 taskId)
{
    gSpecialVar_Result = 5;
    gSpecialVar_0x8000 = ROTOM_MOW_MOVE;
    TryMultichoiceFormChange(taskId);
}
''', '''static void CursorCb_CatalogMower(u8 taskId)
{
    gSpecialVar_Result = 5;
    gSpecialVar_0x8000 = ROTOM_MOW_MOVE;
    TryMultichoiceFormChange(taskId);
}

static void CursorCb_CatalogJukebox(u8 taskId)
{
    gSpecialVar_Result = 6;
    gSpecialVar_0x8000 = ROTOM_JUKEBOX_MOVE;
    TryMultichoiceFormChange(taskId);
}
''')
PD = 'src/data/party_menu.h'
sub(PD, '    [MENU_CATALOG_MOWER]   = {COMPOUND_STRING("Lawn mower"),      CursorCb_CatalogMower},\n',
    '    [MENU_CATALOG_MOWER]   = {COMPOUND_STRING("Lawn mower"),      CursorCb_CatalogMower},\n'
    '    [MENU_CATALOG_JUKEBOX] = {COMPOUND_STRING("Jukebox"),         CursorCb_CatalogJukebox},\n')
sub(PD, 'MENU_CATALOG_FAN, MENU_CATALOG_MOWER, MENU_CANCEL1};', 'MENU_CATALOG_FAN, MENU_CATALOG_MOWER, MENU_CATALOG_JUKEBOX, MENU_CANCEL1};')
sub(PD, '#define ROTOM_MOW_MOVE   MOVE_LEAF_STORM\n', '#define ROTOM_MOW_MOVE   MOVE_LEAF_STORM\n#define ROTOM_JUKEBOX_MOVE MOVE_BOOMBURST\n')
sub(PD, 'static const u16 sRotomFormChangeMoves[5] =', 'static const u16 sRotomFormChangeMoves[6] =')
sub(PD, '    ROTOM_MOW_MOVE,\n};', '    ROTOM_MOW_MOVE,\n    ROTOM_JUKEBOX_MOVE,\n};')

D = 'src/tourmaline_descs_de.c'
old = '    [SPECIES_ROTOM_MOW] = COMPOUND_STRING(\n        "Es mäht Gras und Blumen und stolziert\\n"\n        "danach stolz herum."),\n'
sub(D, old, old + '    [SPECIES_ROTOM_JUKEBOX] = COMPOUND_STRING(\n'
    '        "Es steckt in einer alten Jukebox, spielt\\n"\n'
    '        "Tag und Nacht laute Musik und blinkt im\\n"\n'
    '        "Takt. Seine Noten sind elektrisch geladen."),\n')

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')

# the catalog window gets one more line; 11 tiles wide so it ends before the message window's tiles (0x39D)
files.clear()
sub(PD, '''static const struct WindowTemplate sCatalogSelectWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 17,
    .tilemapTop = 5,
    .width = 12,
    .height = 14,''', '''static const struct WindowTemplate sCatalogSelectWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 18,
    .tilemapTop = 3,
    .width = 11,
    .height = 16,''')
for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
