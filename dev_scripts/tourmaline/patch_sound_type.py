#!/usr/bin/env python3
"""Tourmaline: the Sound type and a reworked type chart.

- TYPE_SOUND (21, after Stellar, so saved Tera types keep their values), with its icons
  (make_sound_icons.py), Type info, battle/summary/menu icon entries
- type chart: a column and row for Sound, and changes that make weak types more useful
  (see CHANGES below)
- every Normal-type sound move becomes a Sound move; -ate abilities also convert Sound moves
- Sound Pokémon: Whismur line, Chatot, Kricketot line, Igglybuff line, Meloetta (Aria)
Run from the repository root. Writes nothing if any patch does not apply.
"""
import re
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new, count=1):
    n = load(path).count(old)
    if n != count:
        sys.exit(f'{path}: expected {count} match(es), found {n}:\n{old[:200]}')
    files[path] = files[path].replace(old, new)


if 'TYPE_SOUND' in load('include/constants/pokemon.h'):
    sys.exit('already patched')

sub('include/constants/pokemon.h', '    TYPE_STELLAR = 20,\n', '    TYPE_STELLAR = 20,\n    TYPE_SOUND = 21,     // Tourmaline\n')

# ---------------------------------------------------------------- type chart
t = 'src/data/types_info.h'
text = load(t)
NAMES = ['None', 'Normal', 'Fighting', 'Flying', 'Poison', 'Ground', 'Rock', 'Bug', 'Ghost', 'Steel', 'Mystery',
         'Fire', 'Water', 'Grass', 'Electric', 'Psychic', 'Ice', 'Dragon', 'Dark', 'Fairy', 'Stellar', 'Sound']
CONST = ['TYPE_' + n.upper() for n in NAMES]
rows = {}
for m in re.finditer(r'^    \[(TYPE_\w+)\]\s*= \{(.*)\},$', text, re.M):
    rows[m.group(1)] = [c.strip() for c in m.group(2).split(',')]
assert len(rows) == 21 and all(len(v) == 21 for v in rows.values()), 'unexpected chart'
for k in rows:
    rows[k].append('______')
rows['TYPE_SOUND'] = ['______'] * 22
IDX = {c: i for i, c in enumerate(CONST)}
CHANGES = [  # attacker, defender, multiplier, why
    ('SOUND', 'PSYCHIC', 'X(2.0)', 'noise breaks concentration'),
    ('SOUND', 'ICE', 'X(2.0)', 'resonance shatters ice'),
    ('SOUND', 'STEEL', 'X(2.0)', 'metal resonates'),
    ('SOUND', 'GROUND', 'X(0.5)', 'earth swallows sound'),
    ('SOUND', 'GRASS', 'X(0.5)', 'leaves muffle sound'),
    ('SOUND', 'SOUND', 'X(0.5)', ''),
    ('ELECTRIC', 'SOUND', 'X(2.0)', 'feedback'),
    ('DARK', 'SOUND', 'X(2.0)', 'silence'),
    ('GROUND', 'SOUND', 'X(2.0)', 'earth swallows sound'),
    ('NORMAL', 'SOUND', 'X(0.5)', ''),
    ('FLYING', 'SOUND', 'X(0.5)', 'wind carries sound'),
    ('PSYCHIC', 'SOUND', 'X(0.5)', ''),
    ('GROUND', 'ICE', 'X(0.5)', 'frozen ground holds'),
    ('WATER', 'ICE', 'X(0.5)', 'water freezes on ice'),
    ('BUG', 'FAIRY', 'X(2.0)', 'bugs feed on flowers and fairies'),
    ('BUG', 'FIGHTING', '______', ''),
    ('BUG', 'POISON', '______', ''),
    ('GRASS', 'BUG', '______', ''),
    ('POISON', 'GROUND', '______', ''),
    ('ICE', 'WATER', '______', 'ice cools water'),
]
for atk, dfn, mult, _ in CHANGES:
    rows['TYPE_' + atk][IDX['TYPE_' + dfn]] = mult
head = ('{//                   Defender -->\n //  Attacker           ' +
        ' '.join(f'{n[:7]:<7}' for n in NAMES).rstrip() + '\n')
body = ''.join(f'    [{c}]{" " * (9 - len(c) + 5)}= {{{", ".join(rows[c])}}},\n' for c in CONST)
a = text.index('{//                   Defender -->')
b = text.index('};', a)
text = text[:a] + head + body + text[b:]
files[t] = text
sub(t, '// Type matchup updates.', '// Tourmaline changes (patch_sound_type.py): a Sound column and row; Ground and Water are resisted by Ice;\n'
       '// Bug hits Fairy hard and is no longer resisted by Fighting and Poison; Grass hits Bug, Poison hits\n'
       '// Ground and Ice hits Water normally.\n// Type matchup updates.')
sub(t, '''        // .teraShard = ITEM_STELLAR_TERA_SHARD,
    },
};''', '''        // .teraShard = ITEM_STELLAR_TERA_SHARD,
    },
    [TYPE_SOUND] =  // Tourmaline
    {
        .name = _("Sound"),
        .generic = _("a SOUND move"),
        .palette = 15,
        .zMove = MOVE_BREAKNECK_BLITZ,
        .maxMove = MOVE_MAX_STRIKE,
        .teraTypeRGBValue = RGB(6, 24, 21),
        .damageCategory = DAMAGE_CATEGORY_SPECIAL,
        .paletteTMHM = gItemIconPalette_NormalTMHM,
        .useSecondTypeIconPalette = TRUE,
        .isSpecialCaseType = FALSE,
        .isHiddenPowerType = FALSE,
    },
};''')

# ---------------------------------------------------------------- graphics
sub('graphics_file_rules.mk', 'dragon dark fairy stellar\n', 'dragon dark fairy stellar sound\n')
p3 = 'graphics/types/move_types_3.pal'
lines = load(p3).split('\n')
assert lines[3 + 13].strip() == '0 0 0', lines[3 + 13]
lines[3 + 13] = '48 192 168'
files[p3] = '\n'.join(lines)
b2 = 'graphics/types/battle_icons2.pal'
lines = load(b2).rstrip('\n').split('\n')
assert lines[2] == '12'
lines[2] = '13'
lines.append('48 192 168')
files[b2] = '\n'.join(lines) + '\n'

ti = 'src/type_icons.c'
sub(ti, 'const union AnimCmd *const sSpriteAnimTable_TypeIcons[] =',
    'const union AnimCmd sSpriteAnim_TypeIcon_Sound[] =  // Tourmaline: the free last frame of the second sheet\n{\n'
    '    ANIMCMD_FRAME(18, 0),\n    ANIMCMD_END\n};\n\nconst union AnimCmd *const sSpriteAnimTable_TypeIcons[] =')
sub(ti, '    [TYPE_STELLAR] =    sSpriteAnim_TypeIcon_Mystery,\n',
    '    [TYPE_STELLAR] =    sSpriteAnim_TypeIcon_Mystery,\n    [TYPE_SOUND] =      sSpriteAnim_TypeIcon_Sound,\n')
sub(ti, '    .size = (8*16) * 9,\n    .tag = TYPE_ICON_TAG_2,', '    .size = (8*16) * 10,\n    .tag = TYPE_ICON_TAG_2,')

ss = 'src/pokemon_summary_screen.c'
sub(ss, '''static const union AnimCmd sSpriteAnim_TypeStellar[] = {
    ANIMCMD_FRAME(TYPE_STELLAR * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};''', '''static const union AnimCmd sSpriteAnim_TypeStellar[] = {
    ANIMCMD_FRAME(TYPE_STELLAR * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeSound[] = {
    ANIMCMD_FRAME(TYPE_SOUND * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};''')
sub(ss, '    [TYPE_STELLAR] = sSpriteAnim_TypeStellar,\n', '    [TYPE_STELLAR] = sSpriteAnim_TypeStellar,\n    [TYPE_SOUND] = sSpriteAnim_TypeSound,\n')

bx = 'src/bxpy_interface.c'
sub(bx, '    sAnim_MonTypeStellar,\n};', '    sAnim_MonTypeStellar,\n    sAnim_MonTypeMystery,   // Tourmaline: TYPE_SOUND has no frame in this sheet\n};')
sub('src/menu.c', '    [TYPE_FAIRY + 1]    = { 32, 12, 0x4  },\n',
    '    [TYPE_FAIRY + 1]    = { 32, 12, 0x4  },\n    [TYPE_SOUND + 1]    = { 32, 12, 0xA4 }, // Tourmaline: no icon in this sheet, Mystery\'s\n')

# ---------------------------------------------------------------- -ate abilities also convert Sound moves
sub('src/battle_main.c', '''    else if (moveType == TYPE_NORMAL
          && ability != ABILITY_NORMALIZE''', '''    else if ((moveType == TYPE_NORMAL || moveType == TYPE_SOUND)  // Tourmaline: Sound moves too
          && ability != ABILITY_NORMALIZE''')

# ---------------------------------------------------------------- Normal-type sound moves become Sound moves
mv = 'src/data/moves_info.h'
text = load(mv)
blocks = re.split(r'(?=^    \[MOVE_\w+\] =$)', text, flags=re.M)
changed = []
for i, blk in enumerate(blocks):
    m = re.match(r'    \[(MOVE_\w+)\] =', blk)
    if m and '.soundMove = TRUE' in blk and re.search(r'\.type = TYPE_NORMAL,', blk):
        blocks[i] = blk.replace('.type = TYPE_NORMAL,', '.type = TYPE_SOUND,', 1)
        changed.append(m.group(1))
files[mv] = ''.join(blocks)

# ---------------------------------------------------------------- Sound Pokémon
SPECIES = {
    'WHISMUR': 'MON_TYPES(TYPE_SOUND)', 'LOUDRED': 'MON_TYPES(TYPE_SOUND)', 'EXPLOUD': 'MON_TYPES(TYPE_SOUND)',
    'CHATOT': 'MON_TYPES(TYPE_SOUND, TYPE_FLYING)',
    'KRICKETOT': 'MON_TYPES(TYPE_BUG, TYPE_SOUND)', 'KRICKETUNE': 'MON_TYPES(TYPE_BUG, TYPE_SOUND)',
    'MELOETTA_ARIA': 'MON_TYPES(TYPE_SOUND, TYPE_PSYCHIC)',

}
import glob
done = set()
for path in glob.glob('src/data/pokemon/species_info/gen_*_families.h'):
    text = load(path)
    for sp, types in SPECIES.items():
        pat = re.compile(r'(    \[SPECIES_' + sp + r'\] =\n    \{\n(?:(?!\n    \},).)*?\.types = )MON_TYPES\([^)]*\)', re.S)
        text, n = pat.subn(lambda m: m.group(1) + types, text)
        if n:
            done.add(sp)
    files[path] = text
# the Igglybuff line takes its types from a macro
sub('src/data/pokemon/species_info/gen_1_families.h', '    #define JIGGLYPUFF_FAMILY_TYPES { TYPE_NORMAL, TYPE_FAIRY}\n',
    '    #define JIGGLYPUFF_FAMILY_TYPES { TYPE_SOUND, TYPE_FAIRY}  // Tourmaline\n')
sub('src/data/pokemon/species_info/gen_1_families.h', '    #define JIGGLYPUFF_FAMILY_TYPES { TYPE_NORMAL, TYPE_NORMAL}\n',
    '    #define JIGGLYPUFF_FAMILY_TYPES { TYPE_SOUND, TYPE_SOUND}  // Tourmaline\n')
missing = set(SPECIES) - done
if missing:
    sys.exit(f'species not found: {missing}')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('Sound moves:', ', '.join(changed))
print('patched', len(files), 'files')
