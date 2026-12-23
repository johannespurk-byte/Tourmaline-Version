#!/usr/bin/env python3
"""Tourmaline: five new Mega Evolutions with their own Mega Stones.

- Mega Calyrex Shadow Rider (Ghost/Fairy, Shadow Shield), stone Calyrexite S
- Mega Calyrex Ice Rider (Ice/Fighting, Moxie), stone Calyrexite I
- Mega Exploud (Normal/Sound, Punk Rock), stone Exploudite
- Mega Yveltal (Dark/Flying, Eclipse Call), stone Yveltalite
- Mega Xerneas (Fairy/Grass, Aurora Glow), stone Xerneasite
Sprites come from make_new_megas.py. The secret code MEGASTEIN6 gives the stones.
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

if 'SPECIES_EXPLOUD_MEGA' in load('include/constants/species.h'):
    sys.exit('already patched')

# key, base, gen file, gfx name, base gfx name, gfx dir, front file, stats (HP Atk Def Spe SpA SpD), types, ability,
# stone, stone EN, stone DE, form table, English dex text, German dex text, helix colours
MEGAS = [
    ('CALYREX_SHADOW_MEGA', 'CALYREX_SHADOW', 8, 'CalyrexShadowMega', 'CalyrexShadow', 'calyrex/shadow_mega', 'front',
     [100, 85, 90, 170, 205, 130], 'TYPE_GHOST, TYPE_FAIRY', 'SHADOW_SHIELD',
     'CALYREXITE_S', 'Calyrexite S', 'Coronospanit S', 'sCalyrexShadowFormChangeTable',
     ['Its bond with Spectrier glows in a pale', 'pink light. The king rides so fast that', 'foes see only its shining after-image.'],
     'Das Band zu Phantoross leuchtet in zartem Rosa. Der König reitet so schnell, dass Gegner nur sein leuchtendes Nachbild sehen.',
     ((96, 40, 128), (240, 128, 200)), ((24, 24, 40), (120, 96, 200))),
    ('CALYREX_ICE_MEGA', 'CALYREX_ICE', 8, 'CalyrexIceMega', 'CalyrexIce', 'calyrex/ice_mega', 'front',
     [110, 195, 185, 40, 85, 165], 'TYPE_ICE, TYPE_FIGHTING', 'MOXIE',
     'CALYREXITE_I', 'Calyrexite I', 'Coronospanit I', 'sCalyrexIceFormChangeTable',
     ['Glastrier\'s ice armor grows thick as a', 'glacier. It moves slowly, but each of', 'its kicks can shatter a mountain.'],
     'Der Eispanzer von Polaross wird so dick wie ein Gletscher. Es bewegt sich langsam, doch jeder Tritt zertrümmert einen Berg.',
     ((40, 96, 176), (200, 240, 248)), ((160, 32, 32), (240, 120, 96))),
    ('EXPLOUD_MEGA', 'EXPLOUD', 3, 'ExploudMega', 'Exploud', 'exploud/mega', 'anim_front',
     [126, 89, 89, 75, 144, 93], 'TYPE_NORMAL, TYPE_SOUND', 'PUNK_ROCK',
     'EXPLOUDITE', 'Exploudite', 'Krawummsnit', 'sExploudFormChangeTable',
     ['Its speaker pipes glow with sound energy.', 'A single shout from it is louder than a', 'storm and can be heard across the sea.'],
     'Seine Lautsprecher-Röhren glühen vor Schallenergie. Ein einziger Schrei ist lauter als ein Sturm und über das ganze Meer zu hören.',
     ((88, 64, 160), (184, 160, 240)), ((16, 120, 112), (88, 224, 200))),
    ('YVELTAL_MEGA', 'YVELTAL', 6, 'YveltalMega', 'Yveltal', 'yveltal/mega', 'anim_front',
     [126, 151, 105, 129, 161, 108], 'TYPE_DARK, TYPE_FLYING', 'ECLIPSE_CALL',
     'YVELTALITE', 'Yveltalite', 'Yveltalnit', 'sYveltalFormChangeTable',
     ['When it spreads its blood-red wings, the', 'sun goes dark. In the eclipse it calls', 'forth, its power has no end.'],
     'Breitet es seine blutroten Flügel aus, verdunkelt sich die Sonne. In der Finsternis, die es herbeiruft, kennt seine Kraft keine Grenzen.',
     ((120, 16, 32), (232, 72, 72)), ((32, 32, 40), (112, 112, 128))),
    ('XERNEAS_MEGA', 'XERNEAS_ACTIVE', 6, 'XerneasMega', 'XerneasActive', 'xerneas/mega', 'anim_front',
     [126, 111, 115, 109, 181, 138], 'TYPE_FAIRY, TYPE_GRASS', 'AURORA_GLOW',
     'XERNEASITE', 'Xerneasite', 'Xerneasnit', 'sXerneasFormChangeTable',
     ['Its body turns the green of an old forest.', 'Wherever it walks, flowers bloom, and an', 'aurora lights up the night sky.'],
     'Sein Körper nimmt das Grün eines uralten Waldes an. Wo es geht, blühen Blumen, und ein Polarlicht erhellt den Nachthimmel.',
     ((32, 104, 48), (128, 224, 112)), ((176, 72, 144), (248, 176, 224))),
]
STATS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']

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

# ---------------------------------------------------------------- species constants
first = 1578
sub('include/constants/species.h', '    SPECIES_ROTOM_JUKEBOX = 1577,\n',
    '    SPECIES_ROTOM_JUKEBOX = 1577,\n' + ''.join('    SPECIES_%s = %d,\n' % (m[0], first + i) for i, m in enumerate(MEGAS)))

# ---------------------------------------------------------------- graphics
G = 'src/data/graphics/pokemon.h'
gfx = '\n// Tourmaline: new Mega forms\n'
for m in MEGAS:
    n, d, f = m[3], m[5], m[6]
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/%s.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % (n, d, f, n, d, n, d, n, d, n, d)
files[G] = load(G).rstrip('\n') + '\n' + gfx

# ---------------------------------------------------------------- species entries
for key, base, gen, gname, bname, _, _, stats, types, ability, stone, _, _, table, dex, *_ in MEGAS:
    S = 'src/data/pokemon/species_info/gen_%d_families.h' % gen
    s = load(S)
    a = s.index('    [SPECIES_%s] =\n' % base)
    b = s.index('\n    },\n', a) + len('\n    },\n')
    e = s[a:b].replace('[SPECIES_%s]' % base, '[SPECIES_%s]' % key)
    for kind in ('FrontPic', 'BackPic', 'Palette', 'ShinyPalette', 'Icon'):
        e, n = re.subn(r'gMon%s_%s\b' % (kind, bname), 'gMon%s_%s' % (kind, gname), e)
        assert n == 1, (key, kind, n)
    for f, v in zip(STATS, stats):
        e, n = re.subn(r'(\.%s\s*=\s*)[^,\n]+,' % f, lambda mm: mm.group(1) + str(v) + ',', e)
        assert n == 1, (key, f)
    e, n = re.subn(r'\.types = MON_TYPES\([^)]*\)', '.types = MON_TYPES(%s)' % types, e)
    assert n == 1, (key, 'types')
    e, n = re.subn(r'\.abilities = \{[^}]*\}', '.abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s }' % ((ability,) * 3), e)
    assert n == 1, (key, 'abilities')
    e = re.sub(r'P_GBA_STYLE_SPECIES_GFX \? \d+ : (\d+)', r'\1', e)
    e, n = re.subn(r'\.description = (COMPOUND_STRING\(\n.*?\)|\w+),\n', lambda mm: '.description = COMPOUND_STRING(\n%s),\n' % c_lines(dex, '            '), e, count=1, flags=re.S)
    assert n == 1, (key, 'description')
    e = re.sub(r'        \.formChangeTable = \w+,\n', '', e)
    e = e.replace('\n    },\n', '\n        .formChangeTable = %s,\n        .isMegaEvolution = TRUE,\n    },\n' % table)
    if '.formSpeciesIdTable' not in e:
        tname = 's%sFormSpeciesIdTable' % bname
        e = e.replace('        .formChangeTable', '        .formSpeciesIdTable = %s,\n        .formChangeTable' % tname)
    # the base form: form tables of its own where it had none
    base_e = s[a:b]
    if '.formChangeTable' not in base_e:
        base_e = base_e.replace('\n    },\n', '\n        .formChangeTable = %s,\n    },\n' % table)
    if '.formSpeciesIdTable' not in base_e:
        base_e = base_e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    files[S] = s[:a] + base_e + '\n' + e + s[b:]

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
new = '\n// Tourmaline: new Mega forms\n'
new += revert_table('sCalyrexShadowFormChangeTable', 'CALYREX_SHADOW', 'CALYREX_SHADOW_MEGA', 'CALYREXITE_S', 'P_FAMILY_CALYREX && P_FUSION_FORMS')
new += revert_table('sCalyrexIceFormChangeTable', 'CALYREX_ICE', 'CALYREX_ICE_MEGA', 'CALYREXITE_I', 'P_FAMILY_CALYREX && P_FUSION_FORMS')
new += revert_table('sExploudFormChangeTable', 'EXPLOUD', 'EXPLOUD_MEGA', 'EXPLOUDITE', 'P_FAMILY_WHISMUR')
new += revert_table('sYveltalFormChangeTable', 'YVELTAL', 'YVELTAL_MEGA', 'YVELTALITE', 'P_FAMILY_YVELTAL')
sub(FC, '\n#undef WHEN_LEARNED\n', new + '\n#undef WHEN_LEARNED\n')
sub(FC, '''    {FORM_CHANGE_BEGIN_BATTLE, SPECIES_XERNEAS_ACTIVE},
    {FORM_CHANGE_END_BATTLE,   SPECIES_XERNEAS_NEUTRAL},
''', '''    {FORM_CHANGE_BEGIN_BATTLE, SPECIES_XERNEAS_ACTIVE},
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_XERNEAS_MEGA, ITEM_XERNEASITE},
    {FORM_CHANGE_FAINT,        SPECIES_XERNEAS_ACTIVE},
    {FORM_CHANGE_END_BATTLE,   SPECIES_XERNEAS_NEUTRAL},
''')

FS = 'src/data/pokemon/form_species_tables.h'
sub(FS, '    SPECIES_XERNEAS_ACTIVE,\n    FORM_SPECIES_END,', '    SPECIES_XERNEAS_ACTIVE,\n    SPECIES_XERNEAS_MEGA,\n    FORM_SPECIES_END,')
sub(FS, '    SPECIES_CALYREX_SHADOW,\n    FORM_SPECIES_END,', '    SPECIES_CALYREX_SHADOW,\n#if P_FUSION_FORMS\n    SPECIES_CALYREX_ICE_MEGA,\n    SPECIES_CALYREX_SHADOW_MEGA,\n#endif\n    FORM_SPECIES_END,')
files[FS] = load(FS).rstrip('\n') + '''

// Tourmaline: new Mega forms
#if P_FAMILY_WHISMUR
static const u16 sExploudFormSpeciesIdTable[] = {
    SPECIES_EXPLOUD,
    SPECIES_EXPLOUD_MEGA,
    FORM_SPECIES_END,
};
#endif

#if P_FAMILY_YVELTAL
static const u16 sYveltalFormSpeciesIdTable[] = {
    SPECIES_YVELTAL,
    SPECIES_YVELTAL_MEGA,
    FORM_SPECIES_END,
};
#endif
'''

# ---------------------------------------------------------------- Mega Stones
IT = 'include/constants/items.h'
sub(IT, '    ITEM_URSHIFITE = 912,\n', '    ITEM_URSHIFITE = 912,\n' + ''.join('    ITEM_%s = %d,\n' % (m[10], 913 + i) for i, m in enumerate(MEGAS)))
EN_WHO = {'CALYREX_SHADOW_MEGA': 'Calyrex (Shadow)', 'CALYREX_ICE_MEGA': 'Calyrex (Ice)', 'EXPLOUD_MEGA': 'Exploud',
          'YVELTAL_MEGA': 'Yveltal', 'XERNEAS_MEGA': 'Xerneas'}
DE_WHO = {'CALYREX_SHADOW_MEGA': 'Coronospa (Rappenreiter)', 'CALYREX_ICE_MEGA': 'Coronospa (Schimmelreiter)',
          'EXPLOUD_MEGA': 'Krawumms', 'YVELTAL_MEGA': 'Yveltal', 'XERNEAS_MEGA': 'Xerneas'}
entries, pals, externs, de_names, de_descs = '', '', '', '', ''
for m in MEGAS:
    key, stone, en, de = m[0], m[10], m[11], m[12]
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
''' % (stone, en, EN_WHO[key], camel)
    pals += 'const u16 gItemIconPalette_%s[] = INCGFX_U16("graphics/items/icon_palettes/%s.pal", ".gbapal");\n' % (camel, stone.lower())
    externs += 'extern const u16 gItemIconPalette_%s[];\n' % camel
    de_names += '    { ITEM_%s, COMPOUND_STRING("%s") },\n' % (stone, de)
    de_descs += '    [ITEM_%s] = COMPOUND_STRING(\n        "{FONT_NARROWER}Mit diesem Stein kann\\n"\n        "%s\\n"\n        "die Mega-Entwicklung vollziehen."),\n' % (stone, DE_WHO[key])
sub('src/data/items.h', '        .iconPalette = gItemIconPalette_Urshifite,\n    },\n', '        .iconPalette = gItemIconPalette_Urshifite,\n    },\n' + entries)
sub('src/data/graphics/items.h', 'const u16 gItemIconPalette_Urshifite[]', pals + 'const u16 gItemIconPalette_Urshifite[]')
sub('include/graphics.h', 'extern const u16 gItemIconPalette_Urshifite[];\n', 'extern const u16 gItemIconPalette_Urshifite[];\n' + externs)
sub('src/item.c', '    { ITEM_URSHIFITE, COMPOUND_STRING("Wulaosunit") },\n', '    { ITEM_URSHIFITE, COMPOUND_STRING("Wulaosunit") },\n' + de_names)
sub('src/tourmaline_descs_de.c', '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(', de_descs + '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(')

base = open('graphics/items/icon_palettes/venusaurite.pal').read().split()
base = [tuple(map(int, base[3 + i * 3:6 + i * 3])) for i in range(16)]
for m in MEGAS:
    (a_dark, a_light), (b_dark, b_light) = m[16], m[17]
    pal = list(base)
    pal[10], pal[6] = a_dark, a_light
    pal[3], pal[4] = b_dark, b_light
    pal[7] = tuple((x + y) // 2 for x, y in zip(a_light, b_light))
    pal[8] = tuple((x + y) // 2 for x, y in zip(a_dark, b_light))
    files['graphics/items/icon_palettes/%s.pal' % m[10].lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal)

# ---------------------------------------------------------------- German names and Pokedex texts
NDE = 'src/tourmaline_names_de.c'
sub(NDE, '    [SPECIES_CALYREX_SHADOW] = COMPOUND_STRING("Coronospa"),\n',
    '    [SPECIES_CALYREX_SHADOW] = COMPOUND_STRING("Coronospa"),\n'
    '    [SPECIES_CALYREX_SHADOW_MEGA] = COMPOUND_STRING("Coronospa"),\n'
    '    [SPECIES_CALYREX_ICE_MEGA] = COMPOUND_STRING("Coronospa"),\n')
sub(NDE, '    [SPECIES_EXPLOUD] = COMPOUND_STRING("Krawumms"),\n',
    '    [SPECIES_EXPLOUD] = COMPOUND_STRING("Krawumms"),\n    [SPECIES_EXPLOUD_MEGA] = COMPOUND_STRING("Krawumms"),\n')
dex_de = ''.join('    [SPECIES_%s] = COMPOUND_STRING(\n%s),\n' % (m[0], c_lines(wrap_de(m[15]), '        ')) for m in MEGAS)
sub('src/tourmaline_descs_de.c', '    [SPECIES_ZARUDE] = COMPOUND_STRING(', dex_de + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = load(H).rstrip('\n') + '\n\n# Tourmaline: new Mega forms\nHAND_SPECIES.update({\n' + ''.join("    '%s': %r,\n" % (m[0], m[15]) for m in MEGAS) + '})\n'

# ---------------------------------------------------------------- secret code MEGASTEIN6
SCD = 'src/data/tourmaline_secret_codes.h'
s = load(SCD)
n = len(re.findall(r'^    // \d+$', s, re.M))
code = '''    // %d
    {
        .code = COMPOUND_STRING("MEGASTEIN6"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
};''' % (n, ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % m[10] for m in MEGAS))
i = s.rindex('};')
files[SCD] = s[:i] + code + s[i + 2:]

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files')
