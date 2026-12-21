#!/usr/bin/env python3
"""Tourmaline: every Gigantamax form becomes a Mega Evolution with its own Mega Stone.

- The G-Max form keeps its sprites but is a Mega form now: +100 base stats, a new ability,
  and it is reached with a new Mega Stone instead of Gigantamaxing.
- Pokemon that already have a Mega (Venusaur, Charizard, Blastoise, Gengar) get a "Z" one.
- Toxtricity gets two stones: Toxtricitite X (Amped) and Y (Low Key), German Riffexnit X/Y.
- The stones have German names (shown when the game is German) and come from the secret
  codes MEGASTEIN1 to MEGASTEIN5.
Run from the repository root. Writes nothing if a step fails.
"""
import re
import shutil
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def patch(path, old, new, count=1):
    s = load(path)
    if s.count(old) != count:
        sys.exit('%s: expected %d of %r, found %d' % (path, count, old[:70], s.count(old)))
    files[path] = s.replace(old, new)


if 'ITEM_VENUSAURITE_Z' in open('include/constants/items.h').read():
    sys.exit('already patched')

# species, stat deltas (HP, Atk, Def, Spe, SpA, SpD), types or None, ability,
# item const, English name, German name, helix colours (dark, light) x2
MEGAS = [
    ('VENUSAUR_GMAX', (0, 30, 10, 30, 20, 10), None, 'GRASSY_SURGE', 'VENUSAURITE_Z', 'Venusaurite Z', 'Bisaflornit Z', ((24, 120, 56), (112, 216, 96)), ((184, 72, 136), (248, 120, 200))),
    ('BLASTOISE_GMAX', (0, 20, 10, 20, 30, 20), None, 'WATER_BUBBLE', 'BLASTOISINITE_Z', 'Blastoisinite Z', 'Turtokit Z', ((32, 72, 168), (104, 160, 240)), ((136, 88, 40), (208, 168, 96))),
    ('CHARIZARD_GMAX', (0, 20, 10, 30, 30, 10), None, 'SPEED_BOOST', 'CHARIZARDITE_Z', 'Charizardite Z', 'Gluraknit Z', ((200, 72, 24), (248, 144, 48)), ((216, 168, 0), (248, 232, 96))),
    ('BUTTERFREE_GMAX', (0, 0, 20, 30, 30, 20), None, 'EFFECT_SPORE', 'BUTTERFREENITE', 'Butterfreenite', 'Smettbonit', ((96, 64, 160), (176, 144, 232)), ((176, 176, 192), (248, 248, 248))),
    ('PIKACHU_GMAX', (0, 30, 15, 25, 30, 0), None, 'ELECTRIC_SURGE', 'PIKACHUNITE', 'Pikachunite', 'Pikachunit', ((208, 168, 0), (248, 224, 64)), ((184, 32, 32), (240, 96, 80))),
    ('MEOWTH_GMAX', (0, 30, 15, 35, 10, 10), None, 'TECHNICIAN', 'MEOWTHITE', 'Meowthite', 'Mauzinit', ((176, 136, 24), (240, 208, 80)), ((120, 80, 40), (192, 144, 96))),
    ('MACHAMP_GMAX', (0, 40, 25, 10, 0, 25), None, 'IRON_FIST', 'MACHAMPITE', 'Machampite', 'Machomeinit', ((96, 112, 136), (160, 184, 208)), ((184, 40, 40), (240, 104, 88))),
    ('GENGAR_GMAX', (0, 10, 10, 30, 40, 10), None, 'TINTED_LENS', 'GENGARITE_Z', 'Gengarite Z', 'Gengarnit Z', ((88, 48, 136), (160, 112, 208)), ((176, 32, 64), (240, 88, 120))),
    ('KINGLER_GMAX', (0, 30, 20, 30, 0, 20), None, 'TOUGH_CLAWS', 'KINGLERITE', 'Kinglerite', 'Kinglerit', ((200, 80, 32), (248, 152, 88)), ((184, 184, 200), (248, 248, 248))),
    ('LAPRAS_GMAX', (0, 10, 20, 20, 30, 20), None, 'ICE_SCALES', 'LAPRASITE', 'Laprasite', 'Laprasit', ((40, 104, 176), (104, 176, 240)), ((176, 208, 224), (248, 248, 248))),
    ('EEVEE_GMAX', (0, 30, 20, 30, 10, 10), None, 'ADAPTABILITY', 'EEVITE', 'Eevite', 'Evolinit', ((136, 88, 40), (208, 160, 96)), ((216, 200, 160), (248, 240, 216))),
    ('SNORLAX_GMAX', (0, 35, 30, 0, 5, 30), None, 'PURIFYING_SALT', 'SNORLAXITE', 'Snorlaxite', 'Relaxonit', ((32, 96, 112), (80, 152, 168)), ((216, 200, 160), (248, 240, 216))),
    ('GARBODOR_GMAX', (0, 30, 30, 20, 0, 20), None, 'TOXIC_DEBRIS', 'GARBODORITE', 'Garbodorite', 'Deponitoxit', ((56, 120, 56), (120, 192, 96)), ((120, 88, 56), (184, 144, 104))),
    ('MELMETAL_GMAX', (0, 20, 20, 30, 10, 20), None, 'FULL_METAL_BODY', 'MELMETALITE', 'Melmetalite', 'Melmetalit', ((128, 128, 144), (200, 200, 216)), ((192, 144, 24), (248, 208, 80))),
    ('RILLABOOM_GMAX', (0, 30, 15, 25, 0, 30), None, 'PUNK_ROCK', 'RILLABOOMITE', 'Rillaboomite', 'Gortromit', ((32, 112, 48), (96, 184, 88)), ((120, 80, 40), (192, 144, 96))),
    ('CINDERACE_GMAX', (0, 30, 10, 30, 0, 30), None, 'RECKLESS', 'CINDERACITE', 'Cinderacite', 'Liberlonit', ((192, 40, 32), (248, 104, 72)), ((200, 200, 208), (248, 248, 248))),
    ('INTELEON_GMAX', (0, 10, 10, 30, 40, 10), None, 'MEGA_LAUNCHER', 'INTELEONITE', 'Inteleonite', 'Intelleonit', ((32, 88, 168), (96, 152, 232)), ((208, 168, 0), (248, 224, 64))),
    ('CORVIKNIGHT_GMAX', (0, 30, 20, 20, 0, 30), None, 'STAMINA', 'CORVIKNIGHTITE', 'Corviknightite', 'Krarmorit', ((40, 48, 96), (96, 104, 168)), ((176, 32, 48), (232, 88, 96))),
    ('ORBEETLE_GMAX', (0, 0, 20, 30, 30, 20), None, 'PSYCHIC_SURGE', 'ORBEETLITE', 'Orbeetlite', 'Maritellitit', ((168, 32, 48), (232, 96, 104)), ((96, 64, 160), (176, 144, 232))),
    ('DREDNAW_GMAX', (0, 30, 20, 30, 0, 20), None, 'SOLID_ROCK', 'DREDNAWITE', 'Drednawite', 'Kamalmit', ((40, 112, 120), (96, 184, 184)), ((136, 104, 72), (200, 168, 128))),
    ('COALOSSAL_GMAX', (0, 20, 20, 20, 20, 20), None, 'THERMAL_EXCHANGE', 'COALOSSALITE', 'Coalossalite', 'Montecarbit', ((56, 48, 56), (120, 112, 120)), ((216, 80, 24), (248, 160, 48))),
    ('FLAPPLE_GMAX', (0, 40, 10, 30, 0, 20), None, 'AERILATE', 'FLAPPLITE', 'Flapplite', 'Drapfelit', ((176, 32, 32), (240, 96, 80)), ((56, 136, 56), (128, 200, 96))),
    ('APPLETUN_GMAX', (0, 10, 30, 0, 30, 30), None, 'REGENERATOR', 'APPLETUNITE', 'Appletunite', 'Schlapfelit', ((176, 40, 32), (240, 112, 88)), ((216, 192, 120), (248, 232, 176))),
    ('SANDACONDA_GMAX', (0, 30, 30, 10, 0, 30), None, 'MOXIE', 'SANDACONDITE', 'Sandacondite', 'Sanaconit', ((168, 120, 56), (224, 184, 112)), ((96, 64, 40), (160, 120, 80))),
    ('TOXTRICITY_AMPED_GMAX', (0, 30, 10, 30, 30, 0), None, 'TRANSISTOR', 'TOXTRICITITE_X', 'Toxtricitite X', 'Riffexnit X', ((208, 168, 0), (248, 224, 64)), ((104, 56, 144), (176, 120, 216))),
    ('TOXTRICITY_LOW_KEY_GMAX', (0, 0, 20, 30, 40, 10), None, 'LIQUID_VOICE', 'TOXTRICITITE_Y', 'Toxtricitite Y', 'Riffexnit Y', ((48, 112, 184), (112, 176, 240)), ((104, 56, 144), (176, 120, 216))),
    ('CENTISKORCH_GMAX', (0, 30, 20, 20, 10, 20), None, 'SPEED_BOOST', 'CENTISKORCHITE', 'Centiskorchite', 'Infernopodit', ((184, 64, 24), (240, 128, 48)), ((216, 176, 32), (248, 224, 96))),
    ('HATTERENE_GMAX', (0, 0, 20, 20, 40, 20), None, 'NEUROFORCE', 'HATTERENITE', 'Hatterenite', 'Silembrimit', ((176, 64, 136), (240, 136, 200)), ((88, 152, 200), (152, 208, 240))),
    ('GRIMMSNARL_GMAX', (0, 40, 20, 20, 0, 20), None, 'TOUGH_CLAWS', 'GRIMMSNARLITE', 'Grimmsnarlite', 'Olangaarit', ((48, 40, 72), (104, 96, 136)), ((200, 72, 152), (248, 136, 200))),
    ('ALCREMIE_GMAX', (0, 0, 20, 30, 30, 20), None, 'FLUFFY', 'ALCREMITE', 'Alcremite', 'Pokusanit', ((224, 136, 168), (248, 200, 216)), ((200, 192, 176), (248, 248, 240))),
    ('COPPERAJAH_GMAX', (0, 30, 30, 0, 10, 30), None, 'STEELWORKER', 'COPPERAJITE', 'Copperajite', 'Patinarajit', ((48, 136, 120), (104, 200, 176)), ((176, 96, 48), (232, 152, 96))),
    ('DURALUDON_GMAX', (0, 20, 20, 20, 30, 10), None, 'STEELY_SPIRIT', 'DURALUDITE', 'Duraludite', 'Duraludonit', ((112, 120, 136), (184, 192, 208)), ((176, 40, 40), (232, 96, 88))),
    ('URSHIFU_SINGLE_STRIKE_GMAX', (0, 30, 20, 20, 0, 30), None, 'TOUGH_CLAWS', 'URSHIFITE', 'Urshifite', 'Wulaosunit', ((56, 48, 56), (128, 120, 128)), ((176, 56, 40), (232, 120, 88))),
    ('URSHIFU_RAPID_STRIKE_GMAX', (0, 30, 20, 20, 0, 30), None, 'TOUGH_CLAWS', 'URSHIFITE', None, None, None, None),
]
STAT_FIELDS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']

# the Pokemon a stone is for, in the description
def mon_name(species):
    base = species.replace('_GMAX', '').replace('_AMPED', '').replace('_LOW_KEY', '').replace('_SINGLE_STRIKE', '')
    return base.capitalize()

# ---------------------------------------------------------------- species: G-Max -> Mega
SPECIES_FILES = ['src/data/pokemon/species_info/gen_%d_families.h' % g for g in (1, 5, 7, 8)]
for species, deltas, types, ability, *_ in MEGAS:
    key = '    [SPECIES_%s] =\n' % species
    path = next((p for p in SPECIES_FILES if key in load(p)), None)
    if path is None:
        sys.exit('no entry for ' + species)
    s = load(path)
    start = s.index(key)
    end = s.index('\n    },\n', start) + len('\n    },\n')
    block = s[start:end]
    # stats hidden in a macro like ALCREMIE_MISC_INFO(color): write them out in this entry
    mm = re.search(r'^        (\w+_MISC_INFO)\((\w+)\),\n', block, re.M)
    if '.baseHP' not in block and mm:
        d = re.search(r'#define %s\((\w+)\)\s*\\\n((?:.*\\\n)*.*\n)' % mm.group(1), s)
        body = re.sub(r'\s*\\\n', '\n', d.group(2)).replace(d.group(1), mm.group(2)).rstrip()
        block = block.replace(mm.group(0), body + ',\n')
    for field, d in zip(STAT_FIELDS, deltas):
        pat = re.compile(r'(\.%s\s*=\s*)([^,\n]+),' % field)
        if not pat.search(block):
            sys.exit('%s: no %s' % (species, field))
        if d:
            def add(m, d=d):
                value = m.group(2).strip()
                new = str(int(value) + d) if value.isdigit() else '(%s) + %d' % (value, d)
                return m.group(1) + new + ','
            block = pat.sub(add, block)
    block, n = re.subn(r'\.abilities = (\{[^}]*\}|[A-Z_0-9]+)', '.abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s }' % ((ability,) * 3), block)
    if n < 1:
        sys.exit('%s: abilities' % species)
    if types:
        block, n = re.subn(r'\.types = MON_TYPES\([^)]*\)', '.types = MON_TYPES(%s)' % types, block)
    block, n = re.subn(r'\.isGigantamax = TRUE,', '.isMegaEvolution = TRUE, // Tourmaline: the G-Max form is a Mega form', block)
    if n != 1:
        sys.exit('%s: isGigantamax' % species)
    files[path] = s[:start] + block + s[end:]

# ---------------------------------------------------------------- form changes
FC = 'src/data/pokemon/form_change_tables.h'
s = load(FC)
for species, _, _, _, item, *_ in MEGAS:
    pat = re.compile(r'\{FORM_CHANGE_BATTLE_GIGANTAMAX,(\s*)SPECIES_%s\}' % species)
    s, n = pat.subn(lambda m: '{FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,%sSPECIES_%s, ITEM_%s}' % (m.group(1), species, item), s)
    if n < 1:
        sys.exit('no form change for ' + species)
files[FC] = s
if 'FORM_CHANGE_BATTLE_GIGANTAMAX' in re.sub(r'//.*', '', s):
    left = re.findall(r'FORM_CHANGE_BATTLE_GIGANTAMAX,\s*(SPECIES_\w+)', s)
    sys.exit('G-Max changes left: %s' % left)

# ---------------------------------------------------------------- items
STONES = [m for m in MEGAS if m[5] is not None]
first = 880
consts = ''.join('    ITEM_%s = %d,\n' % (m[4], first + i) for i, m in enumerate(STONES))
patch('include/constants/items.h', '    ITEM_INFINITY_ZINC = 879,\n', '    ITEM_INFINITY_ZINC = 879,\n' + consts)

entries = ''
pals = ''
externs = ''
for m in STONES:
    species, item, en, de = m[0], m[4], m[5], m[6]
    camel = ''.join(w.capitalize() for w in item.split('_'))
    who = mon_name(species)
    entries += '''
    [ITEM_%s] =
    {
        .name = ITEM_NAME("%s"),
        .price = 0,
        .holdEffect = HOLD_EFFECT_MEGA_STONE,
        .description = COMPOUND_STRING(
            "This stone enables\\n"
            "%s to Mega\\n"
            "Evolve in battle."),
        .pocket = POCKET_ITEMS,
        .sortType = ITEM_TYPE_MEGA_STONE,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .flingPower = 80,
        .iconPic = gItemIcon_TourmalineMegaStone,
        .iconPalette = gItemIconPalette_%s,
    },
''' % (item, en, who, camel)
    pals += 'const u16 gItemIconPalette_%s[] = INCGFX_U16("graphics/items/icon_palettes/%s.pal", ".gbapal");\n' % (camel, item.lower())
    externs += 'extern const u16 gItemIconPalette_%s[];\n' % camel

patch('src/data/items.h', '''        .iconPalette = gItemIconPalette_InfinityZinc,
    },
''', '''        .iconPalette = gItemIconPalette_InfinityZinc,
    },

// Tourmaline: the Mega Stones of the former Gigantamax forms
''' + entries)
patch('src/data/graphics/items.h',
      'const u16 gItemIconPalette_InfinityZinc[] = INCGFX_U16("graphics/items/icon_palettes/infinity_zinc.pal", ".gbapal");\n',
      'const u16 gItemIconPalette_InfinityZinc[] = INCGFX_U16("graphics/items/icon_palettes/infinity_zinc.pal", ".gbapal");\n'
      'const u32 gItemIcon_TourmalineMegaStone[] = INCGFX_U32("graphics/items/icons/tourmaline_mega_stone.png", ".4bpp.smol");\n' + pals)
patch('include/graphics.h', 'extern const u16 gItemIconPalette_InfinityZinc[];\n',
      'extern const u16 gItemIconPalette_InfinityZinc[];\nextern const u32 gItemIcon_TourmalineMegaStone[];\n' + externs)

# German names of the stones
table = ''.join('    { ITEM_%s, COMPOUND_STRING("%s") },\n' % (m[4], m[6]) for m in STONES)
patch('src/item.c', '''const u8 *GetItemName(enum Item itemId)
{
    const u8 *name = gItemsInfo[SanitizeItemId(itemId)].name;
''', '''// Tourmaline: German names of items, used when the game is German
static const struct { u16 item; const u8 *name; } sTourmalineGermanItemNames[] =
{
%s};

const u8 *GetItemName(enum Item itemId)
{
    const u8 *name = gItemsInfo[SanitizeItemId(itemId)].name;

    if (Tourmaline_IsGerman())
    {
        u32 i;
        for (i = 0; i < ARRAY_COUNT(sTourmalineGermanItemNames); i++)
        {
            if (sTourmalineGermanItemNames[i].item == itemId)
                return sTourmalineGermanItemNames[i].name;
        }
    }
''' % table)
if '#include "tourmaline_lang.h"' not in load('src/item.c'):
    patch('src/item.c', '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_lang.h"\n')

# ---------------------------------------------------------------- icons
shutil.copyfile('graphics/items/icons/venusaurite.png', 'graphics/items/icons/tourmaline_mega_stone.png')
base = open('graphics/items/icon_palettes/venusaurite.pal').read().split()
base = [tuple(map(int, base[3 + i * 3:6 + i * 3])) for i in range(16)]
for m in STONES:
    (a_dark, a_light), (b_dark, b_light) = m[7], m[8]
    pal = list(base)
    pal[10], pal[6] = a_dark, a_light       # one strand of the helix
    pal[3], pal[4] = b_dark, b_light        # the other strand
    pal[7] = tuple((x + y) // 2 for x, y in zip(a_light, b_light))
    pal[8] = tuple((x + y) // 2 for x, y in zip(a_dark, b_light))
    with open('graphics/items/icon_palettes/%s.pal' % m[4].lower(), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal))

# ---------------------------------------------------------------- secret codes for the stones
SCD = 'src/data/tourmaline_secret_codes.h'
s = load(SCD)
n = len(re.findall(r'^    // \d+$', s, re.M))
codes = ''
for k in range(0, len(STONES), 7):
    group = STONES[k:k + 7]
    rewards = ''.join('            GIFT_ITEM(ITEM_%s, 1),\n' % m[4] for m in group)
    if k == 0:  # the first code also has the Mega Ring, so the stones can be used at once
        rewards += '            GIFT_ITEM(ITEM_MEGA_RING, 1),\n'
    codes += '''    // %d
    {
        .code = COMPOUND_STRING("MEGASTEIN%d"),
        .rewards =
        {
%s        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\\nnutze die Mega-Entwicklung."),
    },
''' % (n, k // 7 + 1, rewards)
    n += 1
idx = s.rindex('};')
files[SCD] = s[:idx] + codes + s[idx:]
files[SCD] = files[SCD].replace('// Platz ist für 1024 Codes', '// Platz ist für 1280 Codes')

for path, s in files.items():
    open(path, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files;', len(STONES), 'stones')
