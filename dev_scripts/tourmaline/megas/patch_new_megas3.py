#!/usr/bin/env python3
"""Tourmaline: seven more Mega Evolutions (third batch).

Megas: Zoroark (Ghost, Phantom Mirage), Hisuian Zoroark (Ghost/Dark, Supreme Overlord),
Luxray (Dark/Electric, X-Ray Eyes), Galvantula (Electric/Bug, Charged Web), Tropius
(Grass/Dragon, Drought), Furret (Normal/Fighting, Speed Boost) and Flamigo (Fighting/Flying,
Tough Claws). The abilities come from patch_mega_abilities3.py, the sprites from
make_new_megas.py. The secret code MEGASTEIN9 gives the seven stones.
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

if 'SPECIES_ZOROARK_MEGA' in load('include/constants/species.h'):
    sys.exit('already patched')

# key, base, gen, gfx name, base gfx name, gfx dir, front file, stats (HP Atk Def Spe SpA SpD), types, ability,
# stone, stone EN, stone DE, family (#if), EN dex text, DE dex text, icon colours (2 pairs), who EN, who DE
MEGAS = [
    ('ZOROARK_MEGA', 'ZOROARK', 5, 'ZoroarkMega', 'Zoroark', 'zoroark/mega', 'anim_front',
     [60, 125, 60, 135, 155, 75], 'TYPE_GHOST', 'PHANTOM_MIRAGE',
     'ZOROARKITE', 'Zoroarkite', 'Zoroarknit', 'P_FAMILY_ZORUA',
     ['Its illusions become real ghosts. Foes', 'strike at its shadow, and the true', 'Zoroark laughs at them from behind.'],
     'Seine Illusionen werden zu echten Geistern. Gegner schlagen nach seinem Schatten, während das echte Zoroark hinter ihnen lacht.',
     ((72, 40, 120), (176, 120, 232)), ((40, 40, 56), (128, 128, 152)), 'Zoroark', 'Zoroark'),
    ('ZOROARK_HISUI_MEGA', 'ZOROARK_HISUI', 5, 'ZoroarkHisuiMega', 'ZoroarkHisui', 'zoroark/hisui_mega', 'front',
     [55, 115, 70, 135, 160, 75], 'TYPE_GHOST, TYPE_DARK', 'SUPREME_OVERLORD',
     'HISUI_ZOROARKITE', 'Hisui Zoroarkite', 'Hisui-Zoroarknit', 'P_FAMILY_ZORUA && P_HISUIAN_FORMS',
     ['The grudge of its fallen kin burns in', 'its mane. With every friend it loses,', 'its curses grow more terrible.'],
     'In seiner Mähne brennt der Groll seiner gefallenen Gefährten. Mit jedem Freund, den es verliert, werden seine Flüche schrecklicher.',
     ((160, 32, 72), (240, 120, 160)), ((56, 40, 72), (168, 152, 192)), 'Hisuian Zoroark', 'Hisui-Zoroark'),
    ('LUXRAY_MEGA', 'LUXRAY', 4, 'LuxrayMega', 'Luxray', 'luxray/mega', 'anim_front',
     [80, 150, 90, 95, 105, 103], 'TYPE_DARK, TYPE_ELECTRIC', 'X_RAY_EYES',
     'LUXRAYITE', 'Luxrayite', 'Luxtranit', 'P_FAMILY_SHINX',
     ['Its golden eyes see through walls and', 'through every trick. Nothing its foes', 'hide can stay hidden from it.'],
     'Seine goldenen Augen sehen durch Wände und jede List. Nichts, was seine Gegner verbergen, bleibt vor ihm verborgen.',
     ((32, 48, 104), (96, 136, 224)), ((176, 144, 24), (248, 216, 80)), 'Luxray', 'Luxtra'),
    ('GALVANTULA_MEGA', 'GALVANTULA', 5, 'GalvantulaMega', 'Galvantula', 'galvantula/mega', 'anim_front',
     [70, 80, 80, 135, 145, 97], 'TYPE_ELECTRIC, TYPE_BUG', 'CHARGED_WEB',
     'GALVANTULITE', 'Galvantulite', 'Voltulanit', 'P_FAMILY_JOLTIK',
     ['It spins a web of pure lightning over', 'the whole battlefield. Nothing can tear', 'it down while Galvantula is near.'],
     'Es spinnt ein Netz aus reinem Blitz über das ganze Kampffeld. Solange Voltula in der Nähe ist, kann es niemand zerreißen.',
     ((176, 144, 24), (248, 224, 80)), ((32, 72, 160), (112, 176, 248)), 'Galvantula', 'Voltula'),
    ('TROPIUS_MEGA', 'TROPIUS', 3, 'TropiusMega', 'Tropius', 'tropius/mega', 'anim_front',
     [105, 90, 110, 75, 100, 80], 'TYPE_GRASS, TYPE_DRAGON', 'DROUGHT',
     'TROPIUSITE', 'Tropiusite', 'Tropiusnit', 'P_FAMILY_TROPIUS',
     ['Its leaves grow into dragon wings. The', 'fruit on its neck shines like a small', 'sun and makes the air shimmer.'],
     'Seine Blätter werden zu Drachenflügeln. Die Früchte an seinem Hals leuchten wie eine kleine Sonne und lassen die Luft flimmern.',
     ((40, 112, 48), (136, 208, 96)), ((40, 120, 136), (112, 200, 200)), 'Tropius', 'Tropius'),
    ('FURRET_MEGA', 'FURRET', 2, 'FurretMega', 'Furret', 'furret/mega', 'anim_front',
     [90, 110, 80, 125, 50, 60], 'TYPE_NORMAL, TYPE_FIGHTING', 'SPEED_BOOST',
     'FURRETITE', 'Furretite', 'Wieseniornit', 'P_FAMILY_SENTRET',
     ['It wraps its long body into a coil and', 'springs at its foe. It moves faster', 'with every blow until no eye can follow.'],
     'Es rollt seinen langen Körper ein und schnellt auf den Gegner zu. Mit jedem Schlag wird es schneller, bis ihm kein Auge mehr folgen kann.',
     ((112, 72, 40), (208, 160, 104)), ((176, 40, 32), (248, 128, 96)), 'Furret', 'Wiesenior'),
    ('FLAMIGO_MEGA', 'FLAMIGO', 9, 'FlamigoMega', 'Flamigo', 'flamigo/mega', 'front',
     [82, 145, 84, 110, 75, 104], 'TYPE_FIGHTING, TYPE_FLYING', 'TOUGH_CLAWS',
     'FLAMIGONITE', 'Flamigonite', 'Flaminknonit', 'P_FAMILY_FLAMIGO',
     ['Standing on one leg, it strikes with', 'the other faster than the eye can see.', 'Its claws can split a boulder.'],
     'Auf einem Bein stehend, tritt es mit dem anderen schneller zu, als das Auge sehen kann. Seine Krallen spalten einen Felsbrocken.',
     ((176, 40, 96), (248, 136, 184)), ((200, 96, 24), (248, 184, 88)), 'Flamigo', 'Flaminkno'),
]
STATS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']
OWN_SPECIES_TABLE_SKIP = ('ZOROARK_MEGA', 'ZOROARK_HISUI_MEGA')   # they go into sZoroarkFormSpeciesIdTable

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
first = 1596
sub('include/constants/species.h', '    SPECIES_RAYQUAZA_PRIMAL = 1595,\n',
    '    SPECIES_RAYQUAZA_PRIMAL = 1595,\n' + ''.join('    SPECIES_%s = %d,\n' % (m[0], first + i) for i, m in enumerate(MEGAS)))

# ---------------------------------------------------------------- graphics
G = 'src/data/graphics/pokemon.h'
gfx = '\n// Tourmaline: the third batch of Mega forms\n'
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
    if '.formSpeciesIdTable' not in e:
        e = e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    return e

# ---------------------------------------------------------------- species entries
for m in MEGAS:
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
new = '\n// Tourmaline: the third batch of Mega forms\n'
for m in MEGAS:
    new += revert_table(change_table(m), m[1], m[0], m[10], m[13])
sub(FC, '\n#undef WHEN_LEARNED\n', new + '\n#undef WHEN_LEARNED\n')

FS = 'src/data/pokemon/form_species_tables.h'
sub(FS, '''static const u16 sZoroarkFormSpeciesIdTable[] = {
    SPECIES_ZOROARK,
#if P_HISUIAN_FORMS
    SPECIES_ZOROARK_HISUI,
#endif
    FORM_SPECIES_END,''', '''static const u16 sZoroarkFormSpeciesIdTable[] = {
    SPECIES_ZOROARK,
#if P_HISUIAN_FORMS
    SPECIES_ZOROARK_HISUI,
#endif
    SPECIES_ZOROARK_MEGA,
#if P_HISUIAN_FORMS
    SPECIES_ZOROARK_HISUI_MEGA,
#endif
    FORM_SPECIES_END,''')
add = '\n// Tourmaline: the third batch of Mega forms\n'
for m in MEGAS:
    if m[0] in OWN_SPECIES_TABLE_SKIP:
        continue
    add += '#if %s\nstatic const u16 s%sFormSpeciesIdTable[] = {\n    SPECIES_%s,\n    SPECIES_%s,\n    FORM_SPECIES_END,\n};\n#endif\n\n' % (m[13], m[4], m[1], m[0])
files[FS] = load(FS).rstrip('\n') + '\n' + add

# ---------------------------------------------------------------- Mega Stones
IT = 'include/constants/items.h'
stones = [m[10] for m in MEGAS]
sub(IT, '    ITEM_JADE_ORB = 930,\n', '    ITEM_JADE_ORB = 930,\n' + ''.join('    ITEM_%s = %d,\n' % (st, 931 + i) for i, st in enumerate(stones)))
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
sub('src/item.c', '    { ITEM_JADE_ORB, COMPOUND_STRING("Jadekugel") },\n', '    { ITEM_JADE_ORB, COMPOUND_STRING("Jadekugel") },\n' + de_names)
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
files[H] = (load(H).rstrip('\n') + '\n\n# Tourmaline: the third batch of Mega forms\nHAND_SPECIES.update({\n'
            + ''.join("    '%s': %r,\n" % (m[0], m[15]) for m in MEGAS) + '})\n')

# ---------------------------------------------------------------- secret code MEGASTEIN9
SCD = 'src/data/tourmaline_secret_codes.h'
s = load(SCD)
n = len(re.findall(r'^    // \d+$', s, re.M))
code = '''    // %d
    {
        .code = COMPOUND_STRING("MEGASTEIN9"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
''' % (n, ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % it for it in stones))
i = s.rindex('};')
files[SCD] = s[:i] + code + '};' + s[i + 2:]

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files')
