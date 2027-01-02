#!/usr/bin/env python3
"""Tourmaline: registers every Pokemon of new_data.py that the game does not know yet.

Constants, Pokedex orders, cries, graphics, Mega Stones and German texts. Run make_new.py and
cries_voices.py as well. Can be run again when new_data.py has grown. From the repository root.
Writes nothing if a step fails.
"""
import os, re, sys, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'eternia_mons')]
from new_data import *
from make_new import wrap

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit('%s: expected %d, found %d:\n%s' % (p, count, n, old[:300]))
    files[p] = files[p].replace(old, new)

SP = 'include/constants/species.h'
known = set(re.findall(r'SPECIES_(\w+)', load(SP)))
new = [m for m in MONS if m['key'] not in known]
megas = [m for m in MEGAS if m['key'] not in known]
every = new + megas
if not every:
    sys.exit('nothing new')
first = max(int(x) for x in re.findall(r'^    SPECIES_\w+ = (\d+),', load(SP), re.M)) + 1
sub(SP, '    SPECIES_CUSTOM_END,\n', ''.join('    SPECIES_%s = %d,\n' % (m['key'], first + i) for i, m in enumerate(every)) + '    SPECIES_CUSTOM_END,\n')

# ------------------------------------------------------------------ Pokedex: species with a number of their own
own = [m for m in new if 'dexkey' not in m]
if own:
    D = 'include/constants/pokedex.h'
    last = re.search(r'#define NATIONAL_DEX_COUNT  NATIONAL_DEX_(\w+) // Tourmaline', load(D)).group(1)
    sub(D, '    NATIONAL_DEX_%s,\n};' % last, '    NATIONAL_DEX_%s,\n' % last + ''.join('    NATIONAL_DEX_%s,\n' % m['key'] for m in own) + '};')
    sub(D, 'NATIONAL_DEX_COUNT  NATIONAL_DEX_%s //' % last, 'NATIONAL_DEX_COUNT  NATIONAL_DEX_%s //' % own[-1]['key'])
    sub(D, '    F(%s) \\\n' % last, '    F(%s) \\\n' % last + ''.join('    F(%s) \\\n' % m['key'] for m in own))
    val = {'weight': {}, 'height': {}}
    for f in glob.glob('src/data/pokemon/species_info/*.h'):
        for q in re.finditer(r'\n    \[SPECIES_\w+\] *=\s*\{(.*?)\n    \},', open(f, encoding='utf-8').read(), re.S):
            n = re.search(r'\.natDexNum = NATIONAL_DEX_(\w+)', q[1])
            for k in val:
                v = re.search(r'\.%s = (\d+),' % k, q[1])
                if n and v:
                    val[k].setdefault(n[1], int(v[1]))
    O = 'src/data/pokemon/pokedex_orders.h'
    parts = re.split(r'(const enum NationalDexOrder gPokedexOrder_(\w+)\[\] =\n\{\n)', load(O))
    assert len(parts) == 10, len(parts)
    for j in (1, 4, 7):
        kind = parts[j + 1]
        lines = parts[j + 2].split('\n')
        for m in own:
            for i, ln in enumerate(lines):
                q = re.match(r'    NATIONAL_DEX_(\w+),', ln)
                if q and (q[1] > m['key'] if kind == 'Alphabetical' else val[kind.lower()].get(q[1], -1) > m[kind[0].lower()]):
                    lines.insert(i, '    NATIONAL_DEX_%s,' % m['key'])
                    break
            else:
                sys.exit('%s: %s' % (kind, m['key']))
        parts[j + 2] = '\n'.join(lines)
    files[O] = ''.join(p for i, p in enumerate(parts) if i % 3 != 2)

# ------------------------------------------------------------------ cries
sub('include/constants/cries.h', '    CRY_COUNT,\n', ''.join('    CRY_%s,\n' % m['key'] for m in every) + '    CRY_COUNT,\n')
files['sound/direct_sound_data.inc'] = load('sound/direct_sound_data.inc').rstrip('\n') + '\n' + ''.join(
    '\n\t.align 2\nCry_%s::\n\t.if TESTING == FALSE\n\t.incbin "sound/direct_sound_samples/cries/%s.bin"\n\t.endif\n' % (m['camel'], m['key'].lower()) for m in every)
CT = 'sound/cry_tables.inc'
for k in ('cry', 'cry_reverse'):
    line = re.findall(r'^\t%s Cry_\w+\n' % k, load(CT), re.M)[-1]
    sub(CT, line, line + ''.join('\t%s Cry_%s\n' % (k, m['camel']) for m in every))

# ------------------------------------------------------------------ graphics
gfx = '\n// Tourmaline: more Pokemon of Eternia (dev_scripts/tourmaline/new_mons)\n'
for m in every:
    n, d = m['camel'], m['folder']
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/anim_front.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % ((n, d) * 5)
    if m in new:
        gfx += ('#if P_FOOTPRINTS\n    const u8 gMonFootprint_%s[] = INCGFX_U8("graphics/pokemon/%s/footprint.png", ".1bpp");\n#endif\n'
                '#if OW_POKEMON_OBJECT_EVENTS\n    const u32 gObjectEventPic_%s[] = INCGFX_COMP("graphics/pokemon/%s/overworld.png", ".4bpp", "-mwidth 4 -mheight 4");\n'
                '#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE\n    const u16 gOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_normal.pal", ".gbapal");\n'
                '    const u16 gShinyOverworldPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/overworld_shiny.pal", ".gbapal");\n#endif\n#endif\n') % ((n, d) * 4)
G = 'src/data/graphics/pokemon.h'
files[G] = load(G).rstrip('\n') + '\n' + gfx
if 'tourmaline_new_mons' not in load('src/data/pokemon/species_info.h'):
    sub('src/data/pokemon/species_info.h', '    #include "species_info/tourmaline_starters.h"\n', '    #include "species_info/tourmaline_starters.h"\n    #include "species_info/tourmaline_new_mons.h"\n')
    sub('src/pokemon.c', '#include "data/pokemon/tourmaline_starters_data.h"\n', '#include "data/pokemon/tourmaline_starters_data.h"\n#include "data/pokemon/tourmaline_new_mons_data.h"\n')

# ------------------------------------------------------------------ Mega Stones
if megas:
    IT = 'include/constants/items.h'
    megas = [m for m in megas if 'ITEM_%s =' % m['stone'] not in load(IT)] # forms use the stone of the original
if megas:
    q = re.search(r'    ITEM_(\w+) = (\d+),\n\n    ITEMS_COUNT,', load(IT))
    after, num = q[1], int(q[2])
    sub(IT, '    ITEM_%s = %d,\n' % (after, num), '    ITEM_%s = %d,\n' % (after, num) + ''.join('    ITEM_%s = %d,\n' % (m['stone'], num + 1 + i) for i, m in enumerate(megas)))
    entries = pals = externs = dn = dd = ''
    v = open('graphics/items/icon_palettes/venusaurite.pal').read().split()
    base = [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]
    names = {m['key']: m for m in MONS}
    for m in megas:
        st, cm, b = m['stone'], m['stone'].capitalize(), names[m['base']]
        entries += ('\n    [ITEM_%s] =\n    {\n        .name = ITEM_NAME("%s"),\n        .price = 0,\n        .holdEffect = HOLD_EFFECT_MEGA_STONE,\n        .description = COMPOUND_STRING(\n'
                    '            "This stone enables\\n"\n            "%s to\\n"\n            "Mega Evolve in battle."),\n        .pocket = POCKET_ITEMS,\n        .sortType = ITEM_TYPE_MEGA_STONE,\n        .type = ITEM_USE_BAG_MENU,\n'
                    '        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,\n        .flingPower = 80,\n        .iconPic = gItemIcon_TourmalineMegaStone,\n        .iconPalette = gItemIconPalette_%s,\n    },\n') % (st, m['stone_en'], b['camel'], cm)
        pals += 'const u16 gItemIconPalette_%s[] = INCGFX_U16("graphics/items/icon_palettes/%s.pal", ".gbapal");\n' % (cm, st.lower())
        externs += 'extern const u16 gItemIconPalette_%s[];\n' % cm
        dn += '    { ITEM_%s, COMPOUND_STRING("%s") },\n' % (st, m['stone_de'])
        dd += '    [ITEM_%s] = COMPOUND_STRING(\n        "{FONT_NARROWER}Mit diesem Stein kann\\n"\n        "%s\\n"\n        "die Mega-Entwicklung vollziehen."),\n' % (st, b['de'])
        (ad, al), (bd, bl) = m['icon'], m['icon2']
        p = list(base)
        p[10], p[6], p[3], p[4] = ad, al, bd, bl
        p[7] = tuple((x + y) // 2 for x, y in zip(al, bl)); p[8] = tuple((x + y) // 2 for x, y in zip(ad, bl))
        files['graphics/items/icon_palettes/%s.pal' % st.lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in p)
    sub('src/data/items.h', '        .iconPalette = gItemIconPalette_JadeOrb,\n    },\n', '        .iconPalette = gItemIconPalette_JadeOrb,\n    },\n' + entries)
    sub('src/data/graphics/items.h', 'const u16 gItemIconPalette_JadeOrb[]', pals + 'const u16 gItemIconPalette_JadeOrb[]')
    sub('include/graphics.h', 'extern const u16 gItemIconPalette_JadeOrb[];\n', 'extern const u16 gItemIconPalette_JadeOrb[];\n' + externs)
    sub('src/item.c', '    { ITEM_TOXOLOTLITE, COMPOUND_STRING("Toxolotlnit") },\n', '    { ITEM_TOXOLOTLITE, COMPOUND_STRING("Toxolotlnit") },\n' + dn)
    sub('src/tourmaline_descs_de.c', '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(', dd + '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(')

# ------------------------------------------------------------------ German names and texts
NDE, DDE = 'src/tourmaline_names_de.c', 'src/tourmaline_descs_de.c'
names = {m['key']: m['de'] for m in MONS}
de = lambda m: names[m.get('base', m['key'])]
line = '    [SPECIES_CRESCENDRAKE_MEGA] = COMPOUND_STRING("Crescendrak"),\n'
sub(NDE, line, line + ''.join('    [SPECIES_%s] = COMPOUND_STRING("%s"),\n' % (m['key'], de(m)) for m in every))
desc = lambda key, l: '    [SPECIES_%s] = COMPOUND_STRING(\n' % key + '\n'.join('        "%s%s"' % (x, '\\n' if i < len(l) - 1 else '') for i, x in enumerate(l)) + '),\n'
sub(DDE, '    [SPECIES_ZARUDE] = COMPOUND_STRING(', ''.join(desc(m['key'], wrap(m['dexde'])) for m in every) + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = load(H).rstrip('\n') + '\n\n# Tourmaline: texts from new_mons/new_data.py\nHAND_SPECIES.update({\n' + ''.join("    '%s': %r,\n" % (m['key'], m['dexde']) for m in every) + '})\n'
H = 'dev_scripts/tourmaline/german_hand_names.py'
files[H] = load(H).rstrip('\n') + '\n\n# Tourmaline: names from new_mons/new_data.py\nHAND_NAMES.update({\n' + ''.join("    'SPECIES_%s': %r,\n" % (m['key'], de(m)) for m in every) + ''.join("    'ITEM_%s': %r,\n" % (m['stone'], m['stone_de']) for m in megas) + '})\n'

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('registered:', ', '.join(m['key'] for m in every))
