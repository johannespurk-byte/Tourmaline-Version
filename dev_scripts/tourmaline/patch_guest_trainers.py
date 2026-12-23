#!/usr/bin/env python3
"""Tourmaline: the guest characters as opponents.

- battle pictures for the guests that only had an overworld sprite (made by make_guest_gfx.py)
- trainers TRAINER_GUEST_* (from 864 on) with their teams in trainers.party
- their "defeated" flags use the unused flags 0x020-0x04F, so the system flags after the trainer
  flags do not move and old saves stay valid (TRAINER_FLAG_ID in constants/flags.h)
- battle music by picture for Plumeria, Lusamine and the Team Flare scientists
Run from the repository root. Writes nothing if any patch does not apply.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new, count=1):
    n = load(path).count(old)
    if n != count:
        sys.exit(f'{path}: expected {count} match(es), found {n}:\n{old}')
    files[path] = files[path].replace(old, new)


if 'TRAINER_GUESTS_START' in load('include/constants/opponents.h'):
    sys.exit('already patched')

# ---------------------------------------------------------------- battle pictures from the overworld sprites
PICS = [('HOP', 'Hop', 'hop'), ('LILLIE', 'Lillie', 'lillie'), ('DIANTHA', 'Diantha', 'diantha'), ('LEON', 'Leon', 'leon'),
        ('PLUMERIA', 'Plumeria', 'plumeria'), ('LUSAMINE', 'Lusamine', 'lusamine'), ('FABA', 'Faba', 'faba')]
sub('include/constants/trainers.h', '    TRAINER_PIC_PHYCO,\n',
    '    TRAINER_PIC_PHYCO,\n' + ''.join(f'    TRAINER_PIC_{c},\n' for c, _, _ in PICS))
g = 'src/data/graphics/trainers.h'
old = 'const u16 gTrainerPalette_Phyco[] = INCGFX_U16("graphics/trainers/front_pics/phyco.png", ".gbapal");\n'
sub(g, old, old + ''.join(
    f'const u32 gTrainerFrontPic_{s}[] = INCGFX_U32("graphics/trainers/front_pics/{f}.png", ".4bpp.smol");\n'
    f'const u16 gTrainerPalette_{s}[] = INCGFX_U16("graphics/trainers/front_pics/{f}.png", ".gbapal");\n'
    for _, s, f in PICS))
old = '        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_Phyco, gTrainerPalette_Phyco),\n    },\n'
sub(g, old, old + ''.join(f'''    [TRAINER_PIC_{c}] =
    {{
        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{s}, gTrainerPalette_{s}),
    }},
''' for c, s, _ in PICS))

# ---------------------------------------------------------------- the trainers
# id, name, class, pic, gender, music, AI, items, party [(species @ item, level)]
FULL = 'Full Restore / Full Restore'
GUESTS = [
    ('MARNIE', 'MARY', 'Pkmn Trainer 1', 'Marnie', 'Female', 'Marnie', 'Smart Trainer', FULL,
     [('Liepard', 47), ('Toxicroak', 47), ('Scrafty', 48), ('Morpeko', 48), ('Grimmsnarl', 50)]),
    ('HOP', 'HOP', 'Pkmn Trainer 1', 'Hop', 'Male', 'Hop', 'Smart Trainer', FULL,
     [('Dubwool', 47), ('Pincurchin', 47), ('Corviknight', 48), ('Snorlax', 48), ('Inteleon', 50)]),
    ('LILLIE', 'LILLY', 'Pkmn Trainer 1', 'Lillie', 'Female', 'Lillie', 'Basic Trainer', 'Super Potion / Super Potion',
     [('Ribombee', 44), ('Comfey', 44), ('Lilligant', 45), ('Clefable', 46)]),
    ('SHELLY', 'SHELLY', 'Aqua Admin', 'Shelly', 'Female', 'Aqua', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Mightyena', 40), ('Crawdaunt', 40), ('Walrein', 41), ('Sharpedo', 42)]),
    ('DIANTHA', 'DIANTHA', 'Champion', 'Diantha', 'Female', 'Diantha', 'Smart Trainer', FULL,
     [('Hawlucha', 60), ('Tyrantrum', 60), ('Aurorus', 60), ('Sylveon', 61), ('Goodra', 61), ('Gardevoir @ Gardevoirite', 63)]),
    ('LEON', 'DELION', 'Champion', 'Leon', 'Male', 'Leon', 'Smart Trainer', FULL,
     [('Aegislash', 62), ('Dragapult', 62), ('Haxorus', 62), ('Seismitoad', 63), ('Mr. Rime', 63), ('Charizard @ Charizardite Y', 65)]),
    ('ZINNIA', 'AMALIA', 'Pkmn Trainer 1', 'Zinnia', 'Female', 'Zinnia', 'Smart Trainer', FULL,
     [('Tyranitar', 55), ('Altaria', 55), ('Goodra', 55), ('Noivern', 56), ('Salamence @ Salamencite', 58)]),
    ('N', 'N', 'Pkmn Trainer 1', 'N', 'Male', 'N', 'Smart Trainer', FULL,
     [('Zoroark', 54), ('Carracosta', 54), ('Vanilluxe', 54), ('Archeops', 54), ('Klinklang', 55), ('Zekrom', 57)]),
    ('XEROSIC', 'XEROS', 'Scientist Frlg', 'Xerosic', 'Male', 'Flare', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Electrode', 48), ('Malamar', 49), ('Crobat', 50)]),
    ('BRYONY', 'BRYONY', 'Scientist Frlg', 'Bryony', 'Female', 'Flare', 'Basic Trainer', 'Super Potion',
     [('Liepard', 46), ('Bisharp', 47)]),
    ('CELOSIA', 'CELOSIA', 'Scientist Frlg', 'Celosia', 'Female', 'Flare', 'Basic Trainer', 'Super Potion',
     [('Manectric', 46), ('Drapion', 47)]),
    ('ALIANA', 'ALIANA', 'Scientist Frlg', 'Aliana', 'Female', 'Flare', 'Basic Trainer', 'Super Potion',
     [('Mightyena', 46), ('Druddigon', 47)]),
    ('MABLE', 'MABLE', 'Scientist Frlg', 'Mable', 'Female', 'Flare', 'Basic Trainer', 'Super Potion',
     [('Houndoom', 46), ('Weavile', 47)]),
    ('PLUMERIA', 'FRAN', 'Pkmn Trainer 1', 'Plumeria', 'Female', 'Skull', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Golbat', 46), ('Toxapex', 46), ('Salazzle', 48)]),
    ('LUSAMINE', 'SAMANTHA', 'Pkmn Trainer 1', 'Lusamine', 'Female', 'Aether', 'Smart Trainer', FULL,
     [('Clefable', 57), ('Lilligant', 57), ('Mismagius', 57), ('Milotic', 58), ('Bewear', 59)]),
    ('GLADION', 'GLADIO', 'Pkmn Trainer 1', 'Gladion', 'Male', 'Gladion', 'Smart Trainer', FULL,
     [('Zoroark', 50), ('Weavile', 50), ('Lucario', 51), ('Crobat', 51), ('Silvally', 53)]),
    ('FABA', 'FABIAN', 'Scientist Frlg', 'Faba', 'Male', 'Aether', 'Basic Trainer', 'Hyper Potion',
     [('Claydol', 46), ('Bruxish', 46), ('Hypno', 47)]),
    ('ALDER', 'LAURO', 'Champion', 'Alder', 'Male', 'Alder', 'Smart Trainer', FULL,
     [('Accelgor', 60), ('Bouffalant', 60), ('Druddigon', 60), ('Vanilluxe', 60), ('Escavalier', 61), ('Volcarona', 63)]),
    ('MUSTARD', 'MASTRICH', 'Champion', 'Mustard', 'Male', 'Mustard', 'Smart Trainer', FULL,
     [('Luxray', 60), ('Corviknight', 60), ('Lucario', 61), ('Kommo-o', 61), ('Urshifu', 63)]),
    ('DULSE', 'DULSE', 'Pkmn Trainer 1', 'Dulse', 'Male', 'Cool', 'Smart Trainer', 'Hyper Potion / Hyper Potion',
     [('Porygon-Z', 52), ('Dragonite', 53)]),
    ('ZOSSIE', 'ZOSSIE', 'Pkmn Trainer 1', 'Zossie', 'Female', 'Cool', 'Smart Trainer', 'Hyper Potion',
     [('Togekiss', 51), ('Magnezone', 52)]),
    ('SOLIERA', 'SOLIERA', 'Pkmn Trainer 1', 'Soliera', 'Female', 'Cool', 'Smart Trainer', 'Hyper Potion',
     [('Lunatone', 51), ('Beheeyem', 52)]),
    ('PHYCO', 'PHYCO', 'Pkmn Trainer 1', 'Phyco', 'Male', 'Cool', 'Smart Trainer', 'Hyper Potion',
     [('Solrock', 51), ('Claydol', 52)]),
]
FIRST = 864
N_GUESTS = len(GUESTS)
if N_GUESTS > 48:
    sys.exit('only 48 free flags (0x020-0x04F)')
o = 'include/constants/opponents.h'
old = '#define TRAINER_ETERNITY_LEADER_AEON            863\n'
sub(o, old, old + '// Tourmaline: guest characters (their defeated flags are FLAG_GUEST_TRAINERS_START + n, see constants/flags.h)\n'
    f'#define TRAINER_GUESTS_START                    {FIRST}\n' + ''.join(
        f'#define TRAINER_GUEST_{gid:<26}{FIRST + i}\n' for i, (gid, *_) in enumerate(GUESTS)))
sub(o, '#define TRAINERS_COUNT_EMERALD     864\n#define MAX_TRAINERS_COUNT_EMERALD 864\n',
    f'#define TRAINERS_COUNT_EMERALD     {FIRST + N_GUESTS}\n#define MAX_TRAINERS_COUNT_EMERALD {FIRST + N_GUESTS}\n')

f = 'include/constants/flags.h'
sub(f, '#define TRAINER_FLAGS_END                                           (TRAINER_FLAGS_START + MAX_TRAINERS_COUNT - 1) // 0x85F\n',
    '#define TRAINER_FLAGS_END                                           (TRAINER_FLAGS_START + TRAINER_GUESTS_START - 1) // 0x85F\n'
    '// Tourmaline: the guest trainers (constants/opponents.h) have no room here; their flags are the unused 0x020-0x04F.\n'
    '// Use TRAINER_FLAG_ID(trainer) for the flag of any trainer.\n'
    '#define FLAG_GUEST_TRAINERS_START                                   0x20\n'
    '#define FLAG_GUEST_TRAINERS_END                                     0x4F\n'
    '#define TRAINER_FLAG_ID(trainer) ((trainer) >= TRAINER_GUESTS_START && (trainer) < TRAINERS_COUNT_EMERALD \\\n'
    '                                  ? FLAG_GUEST_TRAINERS_START + (trainer) - TRAINER_GUESTS_START \\\n'
    '                                  : TRAINER_FLAGS_START + (trainer))\n')

b = 'src/battle_setup.c'
sub(b, 'return TRAINER_FLAGS_START + TRAINER_BATTLE_PARAM.opponentA;', 'return TRAINER_FLAG_ID(TRAINER_BATTLE_PARAM.opponentA);')
sub(b, 'return TRAINER_FLAGS_START + TRAINER_BATTLE_PARAM.opponentB;', 'return TRAINER_FLAG_ID(TRAINER_BATTLE_PARAM.opponentB);')
sub(b, 'return FlagGet(TRAINER_FLAGS_START + temp->params.opponentA);', 'return FlagGet(TRAINER_FLAG_ID(temp->params.opponentA));')
sub(b, 'return FlagGet(TRAINER_FLAGS_START + trainerId);', 'return FlagGet(TRAINER_FLAG_ID(trainerId));')
sub(b, '    FlagSet(TRAINER_FLAGS_START + trainerId);', '    FlagSet(TRAINER_FLAG_ID(trainerId));')
sub(b, '    FlagClear(TRAINER_FLAGS_START + trainerId);', '    FlagClear(TRAINER_FLAG_ID(trainerId));')
sub(b, '\nstatic u16 GetTrainerAFlag(void)\n',
    '\nSTATIC_ASSERT(TRAINER_GUESTS_START + FLAG_GUEST_TRAINERS_END - FLAG_GUEST_TRAINERS_START + 1 >= TRAINERS_COUNT_EMERALD, TooManyGuestTrainers);\n'
    '\nstatic u16 GetTrainerAFlag(void)\n')
sub('src/caps.c', '#define TRAINER_FLAG(trainer) (TRAINER_FLAGS_START + (trainer))', '#define TRAINER_FLAG(trainer) TRAINER_FLAG_ID(trainer)')
d = 'src/debug.c'
sub(d, 'FlagToggle(TRAINER_FLAGS_START + sDebugMenuListData->data[0]);', 'FlagToggle(TRAINER_FLAG_ID(sDebugMenuListData->data[0]));')
sub(d, 'FlagToggle(TRAINER_FLAGS_START + gRematchTable[rematchId].trainerIds[i]);',
    'FlagToggle(TRAINER_FLAG_ID(gRematchTable[rematchId].trainerIds[i]));', count=2)

party = '\n'
for gid, name, cls, pic, gender, music, ai, items, mons in GUESTS:
    party += f'=== TRAINER_GUEST_{gid} ===\nName: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: {music}\n'
    party += f'Items: {items}\nDouble Battle: No\nAI: {ai}\n'
    for species, level in mons:
        party += f'\n{species}\nLevel: {level}\n'
    party += '\n'
p = 'src/data/trainers.party'
files[p] = load(p).rstrip('\n') + '\n' + party.rstrip('\n') + '\n'

# ---------------------------------------------------------------- battle music by picture
pm = 'src/pokemon.c'
sub(pm, '''        return MUS_TM_VS_MARNIE;
    default:
        break;
    }''', '''        return MUS_TM_VS_MARNIE;
    case TRAINER_PIC_XEROSIC:
    case TRAINER_PIC_BRYONY:
    case TRAINER_PIC_CELOSIA:
    case TRAINER_PIC_ALIANA:
    case TRAINER_PIC_MABLE:
        return MUS_TM_VS_FLARE;
    case TRAINER_PIC_PLUMERIA:
        return MUS_TM_VS_SKULL_BOSS;
    case TRAINER_PIC_LUSAMINE:
        return MUS_TM_VS_AETHER_BOSS;
    default:
        break;
    }''')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files,', N_GUESTS, 'guest trainers')
