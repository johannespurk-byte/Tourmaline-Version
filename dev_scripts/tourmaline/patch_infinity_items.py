#!/usr/bin/env python3
# Tourmaline: the Infinity vitamins (never used up, max out the EVs of one stat) and the
# secret code INFINITYUP that hands them all out. Run once from the repository root.
import colorsys
import sys

def edit(path, old, new, count=1):
    with open(path, encoding='utf-8') as f:
        text = f.read()
    if new in text and old not in text:
        return
    if text.count(old) != count:
        sys.exit(f'{path}: expected {count}x {old[:60]!r}, found {text.count(old)}')
    text = text.replace(old, new)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)

# name, constant, stat (secondaryId), icon, palette of the normal vitamin, EN text, DE stat
VITAMINS = [
    ('HP Up',   'HP_UP',   0, 'gItemIcon_HPUp',    'hp_up',   'HP'),
    ('Protein', 'PROTEIN', 1, 'gItemIcon_Vitamin', 'protein', 'Attack'),
    ('Iron',    'IRON',    2, 'gItemIcon_Vitamin', 'iron',    'Defense'),
    ('Carbos',  'CARBOS',  3, 'gItemIcon_Vitamin', 'carbos',  'Speed'),
    ('Calcium', 'CALCIUM', 4, 'gItemIcon_Vitamin', 'calcium', 'Sp. Atk'),
    ('Zinc',    'ZINC',    5, 'gItemIcon_Vitamin', 'zinc',    'Sp. Def'),
]

# ---------------------------------------------------------------- constants
consts = ''
for i, v in enumerate(VITAMINS):
    consts += f'    ITEM_INFINITY_{v[1]} = {874 + i},\n'
edit('include/constants/items.h', '    ITEM_GLIMMORANITE = 873,\n', '    ITEM_GLIMMORANITE = 873,\n' + consts)

# ---------------------------------------------------------------- palettes: a deep violet with gold
def read_pal(path):
    with open(path) as f:
        lines = f.read().split('\n')
    return [tuple(int(x) for x in l.split()) for l in lines[3:3 + int(lines[2])]]

def write_pal(path, colors):
    with open(path, 'w') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in colors:
            f.write('%d %d %d\n' % c)

for v in VITAMINS:
    colors = read_pal(f'graphics/items/icon_palettes/{v[4]}.pal')
    out = [colors[0]]
    for r, g, b in colors[1:]:
        h, l, s = colorsys.rgb_to_hls(r / 255, g / 255, b / 255)
        if s > 0.25 and l < 0.9 and l > 0.1:
            # the colored parts turn violet (dark) to gold (light)
            h = 0.78 if l < 0.55 else 0.13
            s = min(1.0, s + 0.25)
        r2, g2, b2 = colorsys.hls_to_rgb(h, l, s)
        out.append((round(r2 * 255) // 8 * 8, round(g2 * 255) // 8 * 8, round(b2 * 255) // 8 * 8))
    write_pal(f'graphics/items/icon_palettes/infinity_{v[4]}.pal', out)

decls = '\n// Tourmaline: the Infinity vitamins\n'
for v in VITAMINS:
    pal = 'gItemIconPalette_Infinity' + v[0].replace(' ', '')
    decls += f'const u16 {pal}[] = INCGFX_U16("graphics/items/icon_palettes/infinity_{v[4]}.pal", ".gbapal");\n'
p = 'src/data/graphics/items.h'
with open(p, encoding='utf-8') as f:
    text = f.read()
if 'gItemIconPalette_InfinityProtein' not in text:
    anchor = 'const u16 gItemIconPalette_Protein[] = INCGFX_U16("graphics/items/icon_palettes/protein.pal", ".gbapal");\n'
    if anchor not in text:
        sys.exit('items graphics anchor not found')
    text = text.replace(anchor, anchor + decls, 1)
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)

edit('include/graphics.h', 'extern const u16 gItemIconPalette_Protein[];\n',
     'extern const u16 gItemIconPalette_Protein[];\n'
     + ''.join('extern const u16 gItemIconPalette_Infinity%s[];\n' % v[0].replace(' ', '') for v in VITAMINS))

# ---------------------------------------------------------------- item data
entries = ''
for v in VITAMINS:
    pal = 'gItemIconPalette_Infinity' + v[0].replace(' ', '')
    entries += f'''
    [ITEM_INFINITY_{v[1]}] =
    {{
        .name = ITEM_NAME("Infinity {v[0]}"),
        .price = 0,
        .importance = 1,
        .description = COMPOUND_STRING(
            "Never runs out.\\n"
            "Maxes out the\\n"
            "{v[5]} EVs."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_STAT_BOOST_DRINK,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TourmalineInfinityVitamin,
        .secondaryId = {v[2]},
        .iconPic = {v[3]},
        .iconPalette = {pal},
    }},
'''
edit('src/data/items.h',
     '        .iconPalette = gItemIconPalette_Glimmoranite,\n    },\n',
     '        .iconPalette = gItemIconPalette_Glimmoranite,\n    },\n\n    // Tourmaline: the Infinity vitamins' + entries)

# ---------------------------------------------------------------- use
edit('include/item_use.h', 'void ItemUseOutOfBattle_ReduceEV(u8 taskId);',
     'void ItemUseOutOfBattle_ReduceEV(u8 taskId);\nvoid ItemUseOutOfBattle_TourmalineInfinityVitamin(u8 taskId);')
edit('include/party_menu.h', 'void ItemUseCB_ReduceEV(u8 taskId, TaskFunc task);',
     'void ItemUseCB_ReduceEV(u8 taskId, TaskFunc task);\nvoid ItemUseCB_TourmalineInfinityVitamin(u8 taskId, TaskFunc task);')
edit('src/item_use.c', 'void ItemUseOutOfBattle_ReduceEV(u8 taskId)\n',
     '// Tourmaline: src/tourmaline_items.c\nvoid ItemUseOutOfBattle_TourmalineInfinityVitamin(u8 taskId)\n{\n'
     '    gItemUseCB = ItemUseCB_TourmalineInfinityVitamin;\n    SetUpItemUseCallback(taskId);\n}\n\n'
     'void ItemUseOutOfBattle_ReduceEV(u8 taskId)\n')

# ---------------------------------------------------------------- the code
edit('src/data/tourmaline_secret_codes.h',
     '        .messageDE = COMPOUND_STRING("Es sieht dich an, als würde\\nes dich kennen."),\n    },\n',
     '        .messageDE = COMPOUND_STRING("Es sieht dich an, als würde\\nes dich kennen."),\n    },\n'
     '    // 3\n    {\n        .code = COMPOUND_STRING("INFINITYUP"),\n        .rewards =\n        {\n'
     + ''.join(f'            GIFT_ITEM(ITEM_INFINITY_{v[1]}, 1),\n' for v in VITAMINS)
     + '        },\n'
     '        .message = COMPOUND_STRING("These vitamins never run out.\\nUse them from the BAG!"),\n'
     '        .messageDE = COMPOUND_STRING("Diese Vitamine gehen nie aus.\\nBenutze sie im BEUTEL!"),\n'
     '    },\n')
print('infinity items patched')
