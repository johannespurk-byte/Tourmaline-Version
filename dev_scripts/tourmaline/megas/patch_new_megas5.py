#!/usr/bin/env python3
"""Tourmaline: five dragon Megas (fifth batch): Haxorus (Dragon/Steel, Sharpness), Dragapult
(Barrage), Hydreigon (Night Fury), Kingdra (Drizzle) and Crescendrake (Crescendo).

Sprites: make_dragon_megas.py; Crescendrake comes from ../eternia_mons (make_mons.py). Cries:
../eternia_mons/make_cries.py. The secret code MEGASTEIN11 gives the five stones.
Run from the repository root. Writes nothing if a step fails.
"""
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

if 'SPECIES_HAXORUS_MEGA' in load('include/constants/species.h'):
    sys.exit('already patched')

# key, base, gen, gfx name, base gfx name, gfx dir, front file, stats (HP Atk Def Spe SpA SpD), types, ability,
# stone, stone EN, stone DE, family (#if), EN dex text, DE dex text, icon colours (2 pairs), who EN, who DE
MEGAS = [
    ('HAXORUS_MEGA', 'HAXORUS', 5, 'HaxorusMega', 'Haxorus', 'haxorus/mega', 'anim_front',
     [76, 187, 130, 97, 60, 90], 'TYPE_DRAGON, TYPE_STEEL', 'SHARPNESS',
     'HAXORITE', 'Haxorite', 'Maxaxnit', 'P_FAMILY_AXEW',
     ['Its scales have turned to steel, and', 'axe blades grow from its back and its', 'arms. They glow red when it swings', 'them.'],
     'Seine Schuppen sind zu Stahl geworden, und aus Rücken und Armen wachsen Axtklingen. Beim Schwung glühen sie rot auf.',
     ((56, 64, 88), (184, 200, 224)), ((176, 40, 16), (248, 136, 56)), 'Haxorus', 'Maxax'),
    ('DRAGAPULT_MEGA', 'DRAGAPULT', 8, 'DragapultMega', 'Dragapult', 'dragapult/mega', 'front',
     [88, 160, 85, 172, 110, 85], 'TYPE_DRAGON, TYPE_GHOST', 'BARRAGE',
     'DRAGAPULTITE', 'Dragapultite', 'Katapuldranit', 'P_FAMILY_DREEPY',
     ['Ghost fire drives it through the night', 'without a sound. Its Dreepy fly out in', 'swarms and strike again and again.'],
     'Geisterfeuer treibt es lautlos durch die Nacht. Seine Grolldra fliegen in Schwärmen aus und schlagen immer wieder zu.',
     ((64, 40, 120), (144, 168, 248)), ((168, 24, 120), (255, 120, 208)), 'Dragapult', 'Katapuldra'),
    ('HYDREIGON_MEGA', 'HYDREIGON', 5, 'HydreigonMega', 'Hydreigon', 'hydreigon/mega', 'anim_front',
     [92, 115, 110, 118, 165, 100], 'TYPE_DARK, TYPE_DRAGON', 'NIGHT_FURY',
     'HYDREIGONITE', 'Hydreigonite', 'Trikephalonit', 'P_FAMILY_DEINO',
     ['A core of burning rage beats in its', 'chest. The three heads no longer fight', 'each other. They only want to burn.'],
     'In seiner Brust schlägt ein Kern aus brennender Wut. Die drei Köpfe streiten nicht mehr. Sie wollen nur noch alles verbrennen.',
     ((40, 28, 88), (128, 104, 208)), ((144, 16, 48), (248, 104, 72)), 'Hydreigon', 'Trikephalo'),
    ('KINGDRA_MEGA', 'KINGDRA', 1, 'KingdraMega', 'Kingdra', 'kingdra/mega', 'anim_front',
     [75, 105, 115, 105, 125, 115], 'TYPE_WATER, TYPE_DRAGON', 'DRIZZLE',
     'KINGDRANITE', 'Kingdranite', 'Seedrakingnit', 'P_FAMILY_HORSEA',
     ['The crowned ruler of the deep sea. When', 'it rises to the surface, the clouds', 'gather and bow to it with rain.'],
     'Der gekrönte Herrscher der Tiefsee. Steigt es zur Oberfläche auf, sammeln sich die Wolken und verneigen sich mit Regen vor ihm.',
     ((32, 72, 168), (112, 200, 240)), ((160, 104, 24), (255, 224, 120)), 'Kingdra', 'Seedraking'),
    ('CRESCENDRAKE_MEGA', 'CRESCENDRAKE', 0, 'CrescendrakeMega', 'Crescendrake', 'crescendrake/mega', 'anim_front',
     [95, 105, 110, 105, 170, 115], 'TYPE_DRAGON, TYPE_SOUND', 'CRESCENDO',
     'CRESCENDRAKITE', 'Crescendrakite', 'Crescendraknit', '1',
     ['Organ pipes grow from its back, and its', 'heart beats like a drum. Whoever hears', 'the final chord will remember it for a', 'lifetime.'],
     'Aus seinem Rücken wachsen Orgelpfeifen, und sein Herz schlägt wie eine Trommel. Den Schlussakkord vergisst niemand mehr.',
     ((72, 56, 144), (176, 160, 240)), ((168, 40, 112), (255, 168, 216)), 'Crescendrake', 'Crescendrak'),
]
STATS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']
OWN_SPECIES_TABLE_SKIP = ()
ICONS = {'HAXORUS_MEGA': 1, 'DRAGAPULT_MEGA': 2, 'HYDREIGON_MEGA': 2, 'KINGDRA_MEGA': 3}

def wrap_de(text, width=38):
    lines, cur = [], ''
    for w in text.split():
        if cur and len(cur) + 1 + len(w) > width:
            lines.append(cur); cur = w
        else:
            cur = (cur + ' ' + w).strip()
    lines.append(cur)
    assert len(lines) <= 4, text
    return lines

def c_lines(lines, indent):
    return '\n'.join(indent + '"%s%s"' % (l.replace('"', '\\"'), '\\n' if i < len(lines) - 1 else '') for i, l in enumerate(lines))

def change_table(m):
    return 's%sFormChangeTable' % m[4]

# ---------------------------------------------------------------- species constants
first = 1623
sub('include/constants/species.h', '    SPECIES_CRESCENDRAKE = 1622,\n',
    '    SPECIES_CRESCENDRAKE = 1622,\n' + ''.join('    SPECIES_%s = %d,\n' % (m[0], first + i) for i, m in enumerate(MEGAS)))

# ---------------------------------------------------------------- graphics
G = 'src/data/graphics/pokemon.h'
gfx = '\n// Tourmaline: the dragon Megas\n'
for m in MEGAS:
    n, d, f = m[3], m[5], m[6]
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/%s.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % (n, d, f, n, d, n, d, n, d, n, d)
files[G] = load(G).rstrip('\n') + '\n' + gfx

def make_entry(e, key, gname, bname, stats, types, ability, dex, table):
    e = e.replace(e.split('\n', 1)[0], '    [SPECIES_%s] =' % key, 1)
    # a Mega has no female sprites
    e = re.sub(r'#if P_GENDER_DIFFERENCES\n(?:(?!#endif).*\n)*?#endif //P_GENDER_DIFFERENCES\n', '', e)
    for kind in ('FrontPic', 'BackPic', 'Palette', 'ShinyPalette', 'Icon'):
        e, n = re.subn(r'gMon%s_%s\b' % (kind, bname), 'gMon%s_%s' % (kind, gname), e)
        assert n == 1, (key, kind, n)
    for f, v in zip(STATS, stats):
        e, n = re.subn(r'(\.%s\s*=\s*)[^,\n]+,' % f, lambda mm: mm.group(1) + str(v) + ',', e)
        assert n == 1, (key, f)
    e, n = re.subn(r'\.types = (MON_TYPES\([^)]*\)|\w+)', '.types = MON_TYPES(%s)' % types, e)
    assert n == 1, (key, 'types')
    e, n = re.subn(r'\.abilities = \{[^}]*\}', '.abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s }' % ((ability,) * 3), e)
    assert n >= 1, (key, 'abilities')
    e = re.sub(r'P_GBA_STYLE_SPECIES_GFX \? \d+ : (\d+)', r'\1', e)
    e = re.sub(r'P_GBA_STYLE_SPECIES_GFX \? (MON_COORDS_SIZE\(\d+, \d+\)) : (MON_COORDS_SIZE\(\d+, \d+\))', r'\2', e)
    e, n = re.subn(r'\.description = (COMPOUND_STRING\(\n.*?\)|\w+),\n', lambda mm: '.description = COMPOUND_STRING(\n%s),\n' % c_lines(dex, '            '), e, count=1, flags=re.S)
    assert n == 1, (key, 'description')
    e = re.sub(r'        \.formChangeTable = \w+,\n', '', e)
    e = e.replace('\n    },\n', '\n        .formChangeTable = %s,\n        .isMegaEvolution = TRUE,\n    },\n' % table)
    e, n = re.subn(r'\.cryId = \w+', '.cryId = CRY_' + key, e)
    assert n == 1, (key, 'cry')
    e, n = re.subn(r'\.iconPalIndex = \d+', '.iconPalIndex = %d' % ICONS[key], e)
    assert n == 1, (key, 'icon')
    if key == 'KINGDRA_MEGA':
        e, n = re.subn(r'\.frontPicYOffset = \d+', '.frontPicYOffset = 0', e)
        assert n == 1
    if '.formSpeciesIdTable' not in e:
        e = e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    return e

# ---------------------------------------------------------------- species entries
for m in MEGAS:
    if m[2] == 0:   # written by eternia_mons/make_mons.py
        continue
    key, base, gen, gname, bname, stats, types, ability, dex = m[0], m[1], m[2], m[3], m[4], m[7], m[8], m[9], m[14]
    S = 'src/data/pokemon/species_info/gen_%d_families.h' % gen
    s = load(S)
    a = s.index('    [SPECIES_%s] =\n' % base)
    b = s.index('\n    },\n', a) + len('\n    },\n')
    table = change_table(m)
    e = make_entry(s[a:b], key, gname, bname, stats, types, ability, dex, table)
    base_e = s[a:b]
    if '.formChangeTable' not in base_e:
        base_e = base_e.replace('\n    },\n', '\n        .formChangeTable = %s,\n    },\n' % table)
    if '.formSpeciesIdTable' not in base_e:
        base_e = base_e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    files[S] = s[:a] + base_e + '\n#if P_MEGA_EVOLUTIONS\n' + e + '#endif //P_MEGA_EVOLUTIONS\n' + s[b:]

# ---------------------------------------------------------------- form tables
def revert_table(name, base, mega, stone, family):
    return '''
#if %s
static const struct FormChange %s[] =
{
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_%s, ITEM_%s},
#if B_FAINTING_KEEPS_FORM >= GEN_CHAMPIONS
    {FORM_CHANGE_FAINT,                      SPECIES_%s, DONT_REVERT_FORM_AFTER_FAINTING_IN_BATTLE},
#else
    {FORM_CHANGE_FAINT,                      SPECIES_%s},
#endif
    {FORM_CHANGE_END_BATTLE,                 SPECIES_%s},
    {FORM_CHANGE_TERMINATOR},
};
#endif
''' % (family, name, mega, stone, base, base, base)

FC = 'src/data/pokemon/form_change_tables.h'
new = '\n// Tourmaline: the dragon Megas\n'
for m in MEGAS:
    new += revert_table(change_table(m), m[1], m[0], m[10], m[13])
sub(FC, '\n#undef WHEN_LEARNED\n', new + '\n#undef WHEN_LEARNED\n')

FS = 'src/data/pokemon/form_species_tables.h'
add = '\n// Tourmaline: the dragon Megas\n'
for m in MEGAS:
    if m[0] in OWN_SPECIES_TABLE_SKIP:
        continue
    add += '#if %s\nstatic const u16 s%sFormSpeciesIdTable[] = {\n    SPECIES_%s,\n    SPECIES_%s,\n    FORM_SPECIES_END,\n};\n#endif\n\n' % (m[13], m[4], m[1], m[0])
files[FS] = load(FS).rstrip('\n') + '\n' + add

# ---------------------------------------------------------------- Mega Stones
IT = 'include/constants/items.h'
stones = [m[10] for m in MEGAS]
sub(IT, '    ITEM_TOXOLOTLITE = 940,\n', '    ITEM_TOXOLOTLITE = 940,\n' + ''.join('    ITEM_%s = %d,\n' % (st, 941 + i) for i, st in enumerate(stones)))
entries, pals, externs, de_names, de_descs = '', '', '', '', ''
for m in MEGAS:
    stone, en, de, who_en, who_de = m[10], m[11], m[12], m[18], m[19]
    camel = ''.join(w.capitalize() for w in stone.split('_'))
    entries += '''
    [ITEM_%s] =
    {
        .name = ITEM_NAME("%s"),
        .price = 0,
        .holdEffect = HOLD_EFFECT_MEGA_STONE,
        .description = COMPOUND_STRING(
            "This stone enables\\n"
            "%s to\\n"
            "Mega Evolve in battle."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_MEGA_STONE,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .flingPower = 80,
        .iconPic = gItemIcon_TourmalineMegaStone,
        .iconPalette = gItemIconPalette_%s,
    },
''' % (stone, en, who_en, camel)
    pals += 'const u16 gItemIconPalette_%s[] = INCGFX_U16("graphics/items/icon_palettes/%s.pal", ".gbapal");\n' % (camel, stone.lower())
    externs += 'extern const u16 gItemIconPalette_%s[];\n' % camel
    de_names += '    { ITEM_%s, COMPOUND_STRING("%s") },\n' % (stone, de)
    de_descs += '    [ITEM_%s] = COMPOUND_STRING(\n        "{FONT_NARROWER}Mit diesem Stein kann\\n"\n        "%s\\n"\n        "die Mega-Entwicklung vollziehen."),\n' % (stone, who_de)
sub('src/data/items.h', '        .iconPalette = gItemIconPalette_JadeOrb,\n    },\n', '        .iconPalette = gItemIconPalette_JadeOrb,\n    },\n' + entries)
sub('src/data/graphics/items.h', 'const u16 gItemIconPalette_JadeOrb[]', pals + 'const u16 gItemIconPalette_JadeOrb[]')
sub('include/graphics.h', 'extern const u16 gItemIconPalette_JadeOrb[];\n', 'extern const u16 gItemIconPalette_JadeOrb[];\n' + externs)
sub('src/item.c', '    { ITEM_TOXOLOTLITE, COMPOUND_STRING("Toxolotlnit") },\n', '    { ITEM_TOXOLOTLITE, COMPOUND_STRING("Toxolotlnit") },\n' + de_names)
sub('src/tourmaline_descs_de.c', '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(', de_descs + '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(')

def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]
basepal = read_pal('graphics/items/icon_palettes/venusaurite.pal')
for m in MEGAS:
    (a_dark, a_light), (b_dark, b_light) = m[16], m[17]
    pal = list(basepal)
    pal[10], pal[6] = a_dark, a_light
    pal[3], pal[4] = b_dark, b_light
    pal[7] = tuple((x + y) // 2 for x, y in zip(a_light, b_light))
    pal[8] = tuple((x + y) // 2 for x, y in zip(a_dark, b_light))
    files['graphics/items/icon_palettes/%s.pal' % m[10].lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal)

# ---------------------------------------------------------------- German names and Pokedex texts
NDE = 'src/tourmaline_names_de.c'
for m in MEGAS:
    base_de = re.search(r'    \[SPECIES_%s\] = COMPOUND_STRING\("([^"]*)"\),\n' % m[1], load(NDE))
    if base_de:
        line = base_de.group(0)
        sub(NDE, line, line + '    [SPECIES_%s] = COMPOUND_STRING("%s"),\n' % (m[0], base_de.group(1)))
dex_de = ''.join('    [SPECIES_%s] = COMPOUND_STRING(\n%s),\n' % (m[0], c_lines(wrap_de(m[15]), '        ')) for m in MEGAS)
sub('src/tourmaline_descs_de.c', '    [SPECIES_ZARUDE] = COMPOUND_STRING(', dex_de + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = (load(H).rstrip('\n') + '\n\n# Tourmaline: the dragon Megas\nHAND_SPECIES.update({\n'
            + ''.join("    '%s': %r,\n" % (m[0], m[15]) for m in MEGAS) + '})\n')

# ---------------------------------------------------------------- secret code MEGASTEIN11
SCD = 'src/data/tourmaline_secret_codes.h'
s = load(SCD)
n = len(re.findall(r'^    // \d+$', s, re.M))
code = '''    // %d
    {
        .code = COMPOUND_STRING("MEGASTEIN11"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
''' % (n, ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % it for it in stones))
i = s.rindex('};')
files[SCD] = s[:i] + code + '};' + s[i + 2:]

# ---------------------------------------------------------------- cries
camel = lambda k: ''.join(w.capitalize() for w in k.split('_'))
sub('include/constants/cries.h', '    CRY_TOXOLOTL_MEGA,\n', '    CRY_TOXOLOTL_MEGA,\n' + ''.join('    CRY_%s,\n' % m[0] for m in MEGAS))
D = 'sound/direct_sound_data.inc'
key = '\t.incbin "sound/direct_sound_samples/cries/toxolotl_mega.bin"\n\t.endif\n'
if key not in load(D):
    key = re.search(r'[^\n]*cries/toxolotl_mega.bin"\n[ \t]*\.endif[^\n]*\n', load(D)).group(0)
sub(D, key, key + ''.join('\n\t.align 2\nCry_%s::\n\t.if TESTING == FALSE\n\t.incbin "sound/direct_sound_samples/cries/%s.bin"\n\t.endif\n' % (camel(m[0]), m[0].lower()) for m in MEGAS))
for k in ('cry', 'cry_reverse'):
    sub('sound/cry_tables.inc', '\t%s Cry_ToxolotlMega\n' % k, '\t%s Cry_ToxolotlMega\n' % k + ''.join('\t%s Cry_%s\n' % (k, camel(m[0])) for m in MEGAS))
MC = 'dev_scripts/tourmaline/eternia_mons/mega_cries.txt'
files[MC] = load(MC).rstrip('\n') + '\n' + ''.join('%s %s\n' % (m[0], m[1]) for m in MEGAS)
MD = 'dev_scripts/tourmaline/eternia_mons/mon_data.py'
sub(MD, "cat='Maestro', h=22, w=1980, color='BLUE',", "cat='Maestro', h=22, w=1980, color='BLUE', mega='CRESCENDRAKE_MEGA',")
c = MEGAS[-1]
sub(MD, "]\nBY = {", " dict(key='CRESCENDRAKE_MEGA', base='CRESCENDRAKE', camel='CrescendrakeMega', stats=%r, ability='CRESCENDO', stone='CRESCENDRAKITE', h=26, w=2240, icon=%r, icon2=%r,\n      dex=%r,\n      dexde=%r),\n]\nBY = {" % (tuple(c[7]), c[16], c[17], c[14], c[15]))

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files')
