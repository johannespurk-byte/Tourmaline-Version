#!/usr/bin/env python3
"""Tourmaline: twelve more Mega Evolutions and Primal Rayquaza.

Megas: Flygon, Vivillon (one Mega for all patterns), Gogoat, Volcanion, Eternatus, Lunatone,
Solrock, Ho-Oh (new ability Phoenix Ash), Lugia, Groudon, Kyogre, Regigigas. Primal Rayquaza
comes with the new Jade Orb. Sprites come from make_new_megas.py. The secret codes
MEGASTEIN7 and MEGASTEIN8 give the stones and the orb.
Run from the repository root. Writes nothing if a step fails.
"""
import colorsys, re, sys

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

if 'SPECIES_FLYGON_MEGA' in load('include/constants/species.h'):
    sys.exit('already patched')

# key, base, gen, gfx name, base gfx name, gfx dir, front file, stats (HP Atk Def Spe SpA SpD), types, ability,
# stone, stone EN, stone DE, family, EN dex text, DE dex text, helix colours (2), who EN, who DE
MEGAS = [
    ('FLYGON_MEGA', 'FLYGON', 3, 'FlygonMega', 'Flygon', 'flygon/mega', 'anim_front',
     [80, 140, 95, 125, 100, 80], 'TYPE_DRAGON, TYPE_BUG', 'TINTED_LENS',
     'FLYGONITE', 'Flygonite', 'Libelldranit', 'P_FAMILY_TRAPINCH',
     ['Its red lenses grow into great compound', 'eyes. Its wings beat so fast that they', 'sing like a swarm of a thousand bugs.'],
     'Seine roten Linsen werden zu großen Facettenaugen. Seine Flügel schlagen so schnell, dass sie wie ein Schwarm aus tausend Käfern singen.',
     ((40, 120, 48), (152, 232, 120)), ((160, 24, 24), (248, 120, 96)), 'Flygon', 'Libelldra'),
    ('VIVILLON_MEGA', 'VIVILLON_MEADOW', 6, 'VivillonMega', 'VivillonMeadow', 'vivillon/mega', 'anim_front',
     [80, 50, 80, 130, 145, 75], 'TYPE_BUG, TYPE_FLYING', 'MULTISCALE',
     'VIVILLONITE', 'Vivillonite', 'Vivillonit', 'P_FAMILY_SCATTERBUG',
     ['Its wings shine in the colours of every', 'land at once. The scales it scatters', 'shield it from any first blow.'],
     'Seine Flügel leuchten in den Farben aller Länder zugleich. Die Schuppen, die es verstreut, schützen es vor jedem ersten Treffer.',
     ((176, 48, 128), (248, 168, 216)), ((40, 104, 200), (136, 200, 248)), 'Vivillon', 'Vivillon'),
    ('GOGOAT_MEGA', 'GOGOAT', 6, 'GogoatMega', 'Gogoat', 'gogoat/mega', 'anim_front',
     [133, 135, 92, 78, 107, 86], 'TYPE_GRASS, TYPE_GROUND', 'GRASSY_SURGE',
     'GOGOATITE', 'Gogoatite', 'Chevrummnit', 'P_FAMILY_SKIDDO',
     ['Its horns grow into a crown of roots.', 'Wherever it stamps, grass shoots up', 'and the ground itself rises with it.'],
     'Seine Hörner werden zu einer Krone aus Wurzeln. Wo es aufstampft, sprießt Gras, und der Boden selbst erhebt sich mit ihm.',
     ((48, 112, 40), (144, 216, 96)), ((112, 72, 40), (208, 160, 104)), 'Gogoat', 'Chevrumm'),
    ('VOLCANION_MEGA', 'VOLCANION', 6, 'VolcanionMega', 'Volcanion', 'volcanion/mega', 'anim_front',
     [80, 120, 130, 90, 165, 115], 'TYPE_FIRE, TYPE_WATER', 'MEGA_LAUNCHER',
     'VOLCANIONITE', 'Volcanionite', 'Volcanionit', 'P_FAMILY_VOLCANION',
     ['Its arm turns into a great steam cannon.', 'A single blast is hot enough to melt', 'rock and strong enough to split a hill.'],
     'Sein Arm wird zur Dampfkanone. Ein Schuss schmilzt Stein und spaltet einen Hügel.',
     ((176, 40, 24), (248, 136, 72)), ((32, 88, 176), (128, 192, 248)), 'Volcanion', 'Volcanion'),
    ('ETERNATUS_MEGA', 'ETERNATUS', 8, 'EternatusMega', 'Eternatus', 'eternatus/mega', 'front',
     [140, 95, 115, 150, 175, 115], 'TYPE_DRAGON, TYPE_POISON', 'TOXIC_SURGE',
     'ETERNATUSITE', 'Eternatusite', 'Endynalosnit', 'P_FAMILY_ETERNATUS',
     ['Its core burns brighter than a star.', 'The poison it gives off covers the', 'whole field and eats away at its foes.'],
     'Sein Kern brennt heller als ein Stern. Das Gift, das es verströmt, bedeckt das ganze Kampffeld und zehrt an seinen Gegnern.',
     ((96, 24, 120), (208, 96, 232)), ((176, 24, 48), (248, 112, 120)), 'Eternatus', 'Endynalos'),
    ('LUNATONE_MEGA', 'LUNATONE', 3, 'LunatoneMega', 'Lunatone', 'lunatone/mega', 'anim_front',
     [90, 55, 90, 95, 145, 105], 'TYPE_ROCK, TYPE_GHOST', 'ECLIPSE_CALL',
     'LUNATONITE', 'Lunatonite', 'Lunasteinit', 'P_FAMILY_LUNATONE',
     ['On the night of the new moon it turns', 'dark as a shadow. Its eye glows, and', 'every light around it goes out.'],
     'In Neumondnächten wird es dunkel wie ein Schatten. Sein Auge glüht, und jedes Licht um es herum erlischt.',
     ((48, 40, 96), (168, 152, 232)), ((176, 160, 64), (248, 232, 144)), 'Lunatone', 'Lunastein'),
    ('SOLROCK_MEGA', 'SOLROCK', 3, 'SolrockMega', 'Solrock', 'solrock/mega', 'anim_front',
     [90, 145, 105, 95, 55, 90], 'TYPE_ROCK, TYPE_FIRE', 'DROUGHT',
     'SOLROCKITE', 'Solrockite', 'Sonnfelnit', 'P_FAMILY_SOLROCK',
     ['Its rays burn like the midday sun.', 'The heat it gives off dries up rivers', 'and makes the air above it shimmer.'],
     'Seine Strahlen brennen wie die Mittagssonne. Die Hitze, die es abgibt, lässt Flüsse austrocknen und die Luft über ihm flimmern.',
     ((184, 72, 16), (248, 176, 64)), ((128, 88, 48), (216, 176, 120)), 'Solrock', 'Sonnfel'),
    ('HO_OH_MEGA', 'HO_OH', 2, 'HoOhMega', 'HoOh', 'ho_oh/mega', 'anim_front',
     [106, 150, 100, 100, 150, 174], 'TYPE_FIRE, TYPE_FAIRY', 'PHOENIX_ASH',
     'HO_OHNITE', 'Ho-Ohnite', 'Ho-Ohnit', 'P_FAMILY_HO_OH',
     ['Its feathers glow in rainbow fire.', 'Even when it falls, it rises again', 'from its own ashes, shining brighter.'],
     'Seine Federn glühen in Regenbogenfeuer. Fällt es, erhebt es sich aus seiner Asche und strahlt heller als zuvor.',
     ((200, 48, 24), (248, 160, 72)), ((232, 112, 184), (248, 216, 240)), 'Ho-Oh', 'Ho-Oh'),
    ('LUGIA_MEGA', 'LUGIA', 2, 'LugiaMega', 'Lugia', 'lugia/mega', 'anim_front',
     [106, 90, 160, 120, 120, 184], 'TYPE_PSYCHIC, TYPE_WATER', 'PSYCHIC_SURGE',
     'LUGIANITE', 'Lugianite', 'Lugianit', 'P_FAMILY_LUGIA',
     ['It sleeps at the bottom of the sea and', 'calms the waves with its mind. Its', 'thoughts can be felt across the ocean.'],
     'Es schläft am Grund des Meeres und beruhigt die Wellen mit seinem Geist. Seine Gedanken sind über den ganzen Ozean zu spüren.',
     ((64, 88, 168), (176, 200, 248)), ((40, 136, 176), (144, 224, 240)), 'Lugia', 'Lugia'),
    ('GROUDON_MEGA', 'GROUDON', 3, 'GroudonMega', 'Groudon', 'groudon/mega', 'anim_front',
     [100, 170, 150, 110, 120, 120], 'TYPE_GROUND, TYPE_FIRE', 'MAGMA_SURGE',
     'GROUDONITE', 'Groudonite', 'Groudonit', 'P_FAMILY_GROUDON',
     ['Magma flows through the cracks of its', 'body. With each step the ground melts', 'into a sea of glowing rock.'],
     'Durch die Risse seines Körpers fließt Magma. Mit jedem Schritt schmilzt der Boden zu einem Meer aus glühendem Gestein.',
     ((160, 32, 24), (248, 112, 48)), ((88, 72, 64), (176, 152, 136)), 'Groudon', 'Groudon'),
    ('KYOGRE_MEGA', 'KYOGRE', 3, 'KyogreMega', 'Kyogre', 'kyogre/mega', 'anim_front',
     [100, 110, 100, 100, 170, 190], 'TYPE_WATER, TYPE_ICE', 'SNOW_WARNING',
     'KYOGRITE', 'Kyogrite', 'Kyogrenit', 'P_FAMILY_KYOGRE',
     ['It dives into the polar sea and its', 'body turns to ice. Where it swims, the', 'waves freeze and snow begins to fall.'],
     'Es taucht ins Polarmeer, und sein Körper wird zu Eis. Wo es schwimmt, gefrieren die Wellen, und es beginnt zu schneien.',
     ((24, 64, 160), (112, 168, 248)), ((144, 200, 232), (232, 248, 248)), 'Kyogre', 'Kyogre'),
    ('REGIGIGAS_MEGA', 'REGIGIGAS', 4, 'RegigigasMega', 'Regigigas', 'regigigas/mega', 'anim_front',
     [110, 190, 130, 110, 90, 140], 'TYPE_GRASS, TYPE_NORMAL', 'SHEER_FORCE',
     'REGIGIGASITE', 'Regigigasite', 'Regigigasnit', 'P_FAMILY_REGIGIGAS',
     ['Moss and ancient trees grow on its', 'body. It is said to have pulled whole', 'continents with the strength of roots.'],
     'Auf seinem Körper wachsen Moos und uralte Bäume. Es soll ganze Kontinente mit der Kraft seiner Wurzeln gezogen haben.',
     ((56, 112, 48), (160, 216, 112)), ((176, 168, 144), (240, 232, 208)), 'Regigigas', 'Regigigas'),
]
PRIMAL = ('RAYQUAZA_PRIMAL', 'RAYQUAZA', 3, 'RayquazaPrimal', 'Rayquaza', 'rayquaza/primal', 'anim_front',
          [105, 170, 100, 120, 180, 105], 'TYPE_DRAGON, TYPE_ELECTRIC', 'STORM_BRINGER',
          ['Through the power of the Jade Orb it', 'returns to its oldest form. Thunder', 'follows it wherever it flies.'],
          'Durch die Kraft der Jadekugel kehrt es zu seiner ältesten Form zurück. Wohin es auch fliegt, folgt ihm der Donner.')
STATS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']
SKIP_OWN_TABLE = ('VIVILLON_MEGA', 'GROUDON_MEGA', 'KYOGRE_MEGA')        # use an existing change table
SKIP_OWN_SPECIES_TABLE = ('VIVILLON_MEGA', 'ETERNATUS_MEGA', 'GROUDON_MEGA', 'KYOGRE_MEGA')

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
    if m[0] in ('GROUDON_MEGA', 'KYOGRE_MEGA'):
        return 's%sFormChangeTable' % m[4]
    if m[0] == 'VIVILLON_MEGA':
        return 'sVivillonMegaFormChangeTable'
    return 's%sFormChangeTable' % m[4]

# ---------------------------------------------------------------- species constants
ALL = MEGAS + [PRIMAL]
first = 1583
sub('include/constants/species.h', '    SPECIES_XERNEAS_MEGA = 1582,\n',
    '    SPECIES_XERNEAS_MEGA = 1582,\n' + ''.join('    SPECIES_%s = %d,\n' % (m[0], first + i) for i, m in enumerate(ALL)))

# ---------------------------------------------------------------- graphics
G = 'src/data/graphics/pokemon.h'
gfx = '\n// Tourmaline: more Mega forms and Primal Rayquaza\n'
for m in ALL:
    n, d, f = m[3], m[5], m[6]
    gfx += ('    const u32 gMonFrontPic_%s[] = INCGFX_U32("graphics/pokemon/%s/%s.png", ".4bpp.smol");\n'
            '    const u16 gMonPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/normal.pal", ".gbapal");\n'
            '    const u32 gMonBackPic_%s[] = INCGFX_U32("graphics/pokemon/%s/back.png", ".4bpp.smol");\n'
            '    const u16 gMonShinyPalette_%s[] = INCGFX_U16("graphics/pokemon/%s/shiny.pal", ".gbapal");\n'
            '    const u8 gMonIcon_%s[] = INCGFX_U8("graphics/pokemon/%s/icon.png", ".4bpp.rlfast");\n') % (n, d, f, n, d, n, d, n, d, n, d)
files[G] = load(G).rstrip('\n') + '\n' + gfx

def make_entry(e, key, gname, bname, stats, types, ability, dex, flag, table):
    e = e.replace(e.split('\n', 1)[0], '    [SPECIES_%s] =' % key, 1)
    for kind in ('FrontPic', 'BackPic', 'Palette', 'ShinyPalette', 'Icon'):
        e, n = re.subn(r'gMon%s_%s\b' % (kind, bname), 'gMon%s_%s' % (kind, gname), e)
        assert n == 1, (key, kind, n)
    for f, v in zip(STATS, stats):
        e, n = re.subn(r'(\.%s\s*=\s*)[^,\n]+,' % f, lambda mm: mm.group(1) + str(v) + ',', e)
        assert n == 1, (key, f)
    e, n = re.subn(r'\.types = (MON_TYPES\([^)]*\)|\w+)', '.types = MON_TYPES(%s)' % types, e)
    assert n == 1, (key, 'types')
    e, n = re.subn(r'\.abilities = \{[^}]*\}', '.abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s }' % ((ability,) * 3), e)
    assert n == 1, (key, 'abilities')
    e = re.sub(r'P_GBA_STYLE_SPECIES_GFX \? \d+ : (\d+)', r'\1', e)
    e, n = re.subn(r'\.description = (COMPOUND_STRING\(\n.*?\)|\w+),\n', lambda mm: '.description = COMPOUND_STRING(\n%s),\n' % c_lines(dex, '            '), e, count=1, flags=re.S)
    assert n == 1, (key, 'description')
    e = re.sub(r'        \.formChangeTable = \w+,\n', '', e)
    e = e.replace('\n    },\n', '\n        .formChangeTable = %s,\n        .%s = TRUE,\n    },\n' % (table, flag))
    if '.formSpeciesIdTable' not in e:
        e = e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    return e

# ---------------------------------------------------------------- species entries (Vivillon below)
for m in MEGAS:
    key, base, gen, gname, bname, stats, types, ability, dex = m[0], m[1], m[2], m[3], m[4], m[7], m[8], m[9], m[14]
    if key == 'VIVILLON_MEGA':
        continue
    S = 'src/data/pokemon/species_info/gen_%d_families.h' % gen
    s = load(S)
    a = s.index('    [SPECIES_%s] =\n' % base)
    b = s.index('\n    },\n', a) + len('\n    },\n')
    table = change_table(m)
    e = make_entry(s[a:b], key, gname, bname, stats, types, ability, dex, 'isMegaEvolution', table)
    base_e = s[a:b]
    if '.formChangeTable' not in base_e:
        base_e = base_e.replace('\n    },\n', '\n        .formChangeTable = %s,\n    },\n' % table)
    if '.formSpeciesIdTable' not in base_e:
        base_e = base_e.replace('        .formChangeTable', '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable' % bname)
    files[S] = s[:a] + base_e + '\n' + e + s[b:]

# Primal Rayquaza: right after Mega Rayquaza
S = 'src/data/pokemon/species_info/gen_3_families.h'
s = load(S)
a = s.index('    [SPECIES_RAYQUAZA] =\n')
b = s.index('\n    },\n', a) + len('\n    },\n')
e = make_entry(s[a:b], PRIMAL[0], PRIMAL[3], PRIMAL[4], PRIMAL[7], PRIMAL[8], PRIMAL[9], PRIMAL[10], 'isPrimalReversion', 'sRayquazaFormChangeTable')
m_ = s.index('    [SPECIES_RAYQUAZA_MEGA] =\n')
end = s.index('#endif //P_MEGA_EVOLUTIONS', m_) + len('#endif //P_MEGA_EVOLUTIONS\n')
files[S] = s[:end] + '\n#if P_PRIMAL_REVERSIONS\n' + e + '#endif //P_PRIMAL_REVERSIONS\n' + s[end:]

# Vivillon: one Mega for every pattern, written out from VIVILLON_MISC_INFO
S = 'src/data/pokemon/species_info/gen_6_families.h'
s = load(S)
i = s.index('#define VIVILLON_MISC_INFO(form, color, iconPal)')
tail = '        .formSpeciesIdTable = sVivillonFormSpeciesIdTable\n'
j = s.index(tail, i) + len(tail)
macro = s[i:j]
body = macro.split('\n', 1)[1]
body = re.sub(r'\s*\\$', '', body, flags=re.M)
body = body.replace(' ##form', 'Meadow').replace('= color,', '= BODY_COLOR_PINK,').replace('= iconPal,', '= 0,')
body = body.replace('.formSpeciesIdTable = sVivillonFormSpeciesIdTable', '.formSpeciesIdTable = sVivillonFormSpeciesIdTable,')
entry = '    [SPECIES_VIVILLON_MEADOW] =\n    {\n' + body + '        .description = COMPOUND_STRING(\n            "x"),\n    },\n'
mv = MEGAS[1]
e = make_entry(entry, mv[0], mv[3], mv[4], mv[7], mv[8], mv[9], mv[14], 'isMegaEvolution', 'sVivillonMegaFormChangeTable')
new_macro = macro.replace(tail, '        .formSpeciesIdTable = sVivillonFormSpeciesIdTable,                                  \\\n'
                                '        .formChangeTable = sVivillonFormChangeTable\n')
s = s.replace(macro, new_macro)
k = s.index('    [SPECIES_VIVILLON_MEADOW] =\n')
kb = s.index('\n    },\n', k) + len('\n    },\n')
files[S] = s[:kb] + '\n' + e + s[kb:]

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
new = '\n// Tourmaline: more Mega forms\n'
for m in MEGAS:
    if m[0] in SKIP_OWN_TABLE:
        continue
    new += revert_table(change_table(m), m[1], m[0], m[10], m[13])
new += '''
#if P_FAMILY_SCATTERBUG
// Every Vivillon pattern Mega Evolves into the same Mega. Afterwards it goes back to its own
// pattern (TryRevertPartyMonFormChange in battle_util.c).
static const struct FormChange sVivillonFormChangeTable[] =
{
    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_VIVILLON_MEGA, ITEM_VIVILLONITE},
    {FORM_CHANGE_TERMINATOR},
};

static const struct FormChange sVivillonMegaFormChangeTable[] =
{
    {FORM_CHANGE_END_BATTLE,                 SPECIES_VIVILLON_MEADOW},
    {FORM_CHANGE_TERMINATOR},
};
#endif
'''
sub(FC, '\n#undef WHEN_LEARNED\n', new + '\n#undef WHEN_LEARNED\n')
sub(FC, '    {FORM_CHANGE_BATTLE_PRIMAL_REVERSION, SPECIES_KYOGRE_PRIMAL, ITEM_BLUE_ORB},\n#endif\n',
    '    {FORM_CHANGE_BATTLE_PRIMAL_REVERSION, SPECIES_KYOGRE_PRIMAL, ITEM_BLUE_ORB},\n#endif\n'
    '    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_KYOGRE_MEGA, ITEM_KYOGRITE},\n')
sub(FC, '    {FORM_CHANGE_BATTLE_PRIMAL_REVERSION, SPECIES_GROUDON_PRIMAL, ITEM_RED_ORB},\n#endif\n',
    '    {FORM_CHANGE_BATTLE_PRIMAL_REVERSION, SPECIES_GROUDON_PRIMAL, ITEM_RED_ORB},\n#endif\n'
    '    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_GROUDON_MEGA, ITEM_GROUDONITE},\n')
sub(FC, '    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE,    SPECIES_RAYQUAZA_MEGA, MOVE_DRAGON_ASCENT},\n#endif\n',
    '    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE,    SPECIES_RAYQUAZA_MEGA, MOVE_DRAGON_ASCENT},\n#endif\n'
    '#if P_PRIMAL_REVERSIONS\n    {FORM_CHANGE_BATTLE_PRIMAL_REVERSION,       SPECIES_RAYQUAZA_PRIMAL, ITEM_JADE_ORB},\n#endif\n')

FS = 'src/data/pokemon/form_species_tables.h'
sub(FS, '    SPECIES_VIVILLON_POKEBALL,\n    FORM_SPECIES_END,', '    SPECIES_VIVILLON_POKEBALL,\n    SPECIES_VIVILLON_MEGA,\n    FORM_SPECIES_END,')
sub(FS, '    SPECIES_ETERNATUS_ETERNAMAX,\n    FORM_SPECIES_END,', '    SPECIES_ETERNATUS_ETERNAMAX,\n    SPECIES_ETERNATUS_MEGA,\n    FORM_SPECIES_END,')
sub(FS, '    SPECIES_RAYQUAZA_MEGA,\n#endif\n    FORM_SPECIES_END,', '    SPECIES_RAYQUAZA_MEGA,\n#endif\n#if P_PRIMAL_REVERSIONS\n    SPECIES_RAYQUAZA_PRIMAL,\n#endif\n    FORM_SPECIES_END,')
for sp in ('Groudon', 'Kyogre'):
    s = load(FS)
    i = s.index('static const u16 s%sFormSpeciesIdTable[] = {' % sp)
    j = s.index('    FORM_SPECIES_END,', i)
    files[FS] = s[:j] + '    SPECIES_%s_MEGA,\n' % sp.upper() + s[j:]
add = '\n// Tourmaline: more Mega forms\n'
for m in MEGAS:
    if m[0] in SKIP_OWN_SPECIES_TABLE:
        continue
    add += '#if %s\nstatic const u16 s%sFormSpeciesIdTable[] = {\n    SPECIES_%s,\n    SPECIES_%s,\n    FORM_SPECIES_END,\n};\n#endif\n\n' % (m[13], m[4], m[1], m[0])
files[FS] = load(FS).rstrip('\n') + '\n' + add

# ---------------------------------------------------------------- Mega Stones and the Jade Orb
IT = 'include/constants/items.h'
stones = [m[10] for m in MEGAS]
sub(IT, '    ITEM_XERNEASITE = 917,\n', '    ITEM_XERNEASITE = 917,\n' + ''.join('    ITEM_%s = %d,\n' % (st, 918 + i) for i, st in enumerate(stones))
    + '    ITEM_JADE_ORB = %d,\n' % (918 + len(stones)))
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
entries += '''
    [ITEM_JADE_ORB] =
    {
        .name = ITEM_NAME("Jade Orb"),
        .price = 0,
        .holdEffect = HOLD_EFFECT_PRIMAL_ORB,
        .description = COMPOUND_STRING(
            "A green, glowing orb\\n"
            "said to hold the\\n"
            "power of the sky."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_SPECIAL_HELD_ITEM,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .iconPic = gItemIcon_RedOrb,
        .iconPalette = gItemIconPalette_JadeOrb,
    },
'''
pals += 'const u16 gItemIconPalette_JadeOrb[] = INCGFX_U16("graphics/items/icon_palettes/jade_orb.pal", ".gbapal");\n'
externs += 'extern const u16 gItemIconPalette_JadeOrb[];\n'
de_names += '    { ITEM_JADE_ORB, COMPOUND_STRING("Jadekugel") },\n'
de_descs += ('    [ITEM_JADE_ORB] = COMPOUND_STRING(\n        "{FONT_NARROWER}Eine grün leuchtende Kugel,\\n"\n'
             '        "in der die Kraft des Himmels\\n"\n        "ruhen soll."),\n')
sub('src/data/items.h', '        .iconPalette = gItemIconPalette_Xerneasite,\n    },\n', '        .iconPalette = gItemIconPalette_Xerneasite,\n    },\n' + entries)
sub('src/data/graphics/items.h', 'const u16 gItemIconPalette_Xerneasite[]', pals + 'const u16 gItemIconPalette_Xerneasite[]')
sub('include/graphics.h', 'extern const u16 gItemIconPalette_Xerneasite[];\n', 'extern const u16 gItemIconPalette_Xerneasite[];\n' + externs)
sub('src/item.c', '    { ITEM_XERNEASITE, COMPOUND_STRING("Xerneasnit") },\n', '    { ITEM_XERNEASITE, COMPOUND_STRING("Xerneasnit") },\n' + de_names)
sub('src/tourmaline_descs_de.c', '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(', de_descs + '    [ITEM_NORMAL_GEM] = COMPOUND_STRING(')

def read_pal(p):
    v = open(p).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(16)]
base = read_pal('graphics/items/icon_palettes/venusaurite.pal')
for m in MEGAS:
    (a_dark, a_light), (b_dark, b_light) = m[16], m[17]
    pal = list(base)
    pal[10], pal[6] = a_dark, a_light
    pal[3], pal[4] = b_dark, b_light
    pal[7] = tuple((x + y) // 2 for x, y in zip(a_light, b_light))
    pal[8] = tuple((x + y) // 2 for x, y in zip(a_dark, b_light))
    files['graphics/items/icon_palettes/%s.pal' % m[10].lower()] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal)
# the Jade Orb: the Red Orb with every red turned jade green
jade = []
for i, c in enumerate(read_pal('graphics/items/icon_palettes/red_orb.pal')):
    h, s_, v = colorsys.rgb_to_hsv(*(x / 255 for x in c))
    if i and s_ > 0.2 and (h < 0.12 or h > 0.85):
        c = tuple(min(248, round(x * 255 / 8) * 8) for x in colorsys.hsv_to_rgb(0.40, s_ * 0.85, v))
    jade.append(c)
files['graphics/items/icon_palettes/jade_orb.pal'] = 'JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in jade)

# ---------------------------------------------------------------- German names and Pokedex texts
NDE = 'src/tourmaline_names_de.c'
for m in MEGAS:
    base_de = re.search(r'    \[SPECIES_%s\] = COMPOUND_STRING\("([^"]*)"\),\n' % m[1], load(NDE))
    if base_de:
        line = base_de.group(0)
        sub(NDE, line, line + '    [SPECIES_%s] = COMPOUND_STRING("%s"),\n' % (m[0], base_de.group(1)))
dex_de = ''.join('    [SPECIES_%s] = COMPOUND_STRING(\n%s),\n' % (m[0], c_lines(wrap_de(m[15]), '        ')) for m in MEGAS)
dex_de += '    [SPECIES_%s] = COMPOUND_STRING(\n%s),\n' % (PRIMAL[0], c_lines(wrap_de(PRIMAL[11]), '        '))
sub('src/tourmaline_descs_de.c', '    [SPECIES_ZARUDE] = COMPOUND_STRING(', dex_de + '    [SPECIES_ZARUDE] = COMPOUND_STRING(')
H = 'dev_scripts/tourmaline/german_hand_species.py'
files[H] = (load(H).rstrip('\n') + '\n\n# Tourmaline: more Mega forms and Primal Rayquaza\nHAND_SPECIES.update({\n'
            + ''.join("    '%s': %r,\n" % (m[0], m[15]) for m in MEGAS) + "    '%s': %r,\n" % (PRIMAL[0], PRIMAL[11]) + '})\n')

# ---------------------------------------------------------------- the ability Phoenix Ash
sub('include/constants/abilities.h', '    ABILITY_SWORD_OATH,\n', '    ABILITY_SWORD_OATH,\n    ABILITY_PHOENIX_ASH,\n')
sub('src/data/abilities.h', '''        .description = COMPOUND_STRING("Stronger slicing moves; a KO raises its Attack."),
        .aiRating = 9,
    },
''', '''        .description = COMPOUND_STRING("Stronger slicing moves; a KO raises its Attack."),
        .aiRating = 9,
    },

    [ABILITY_PHOENIX_ASH] =
    {
        .name = _("Phoenix Ash"),
        .description = COMPOUND_STRING("Once per battle, rises again with full HP instead of fainting."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },
''')
sub(NDE, '    [ABILITY_SWORD_OATH] = COMPOUND_STRING("Schwerteid"),\n', '    [ABILITY_SWORD_OATH] = COMPOUND_STRING("Schwerteid"),\n    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING("Phönixasche"),\n')
sub('src/tourmaline_descs_de.c', '''    [ABILITY_SWORD_OATH] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Schneide-Attacken, ein K.O. erhöht den Angriff."),
''', '''    [ABILITY_SWORD_OATH] = COMPOUND_STRING(
        "{FONT_NARROWER}Stärkere Schneide-Attacken, ein K.O. erhöht den Angriff."),
    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Steht einmal pro Kampf mit vollen KP wieder auf, statt zu fallen."),
''')

# ---------------------------------------------------------------- secret codes MEGASTEIN7 and MEGASTEIN8
SCD = 'src/data/tourmaline_secret_codes.h'
s = load(SCD)
n = len(re.findall(r'^    // \d+$', s, re.M))
def code(no, name, items):
    return '''    // %d
    {
        .code = COMPOUND_STRING("%s"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
''' % (no, name, ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % it for it in items))
i = s.rindex('};')
files[SCD] = s[:i] + code(n, 'MEGASTEIN7', stones[:7]) + code(n + 1, 'MEGASTEIN8', stones[7:] + ['JADE_ORB']) + '};' + s[i + 2:]

for p, t in files.items():
    open(p, 'w', encoding='utf-8', newline='\r\n' if p.endswith('.pal') else None).write(t)
print('patched', len(files), 'files')
