#!/usr/bin/env python3
# Tourmaline: registers the seven battle themes of make_music.py and plays them in battle.
# Run from the repository root. Writes nothing if any patch does not apply.
import re
import sys

SONGS = [
    ('MUS_TM_VS_TRAINER', 'mus_tm_vs_trainer', 'normal trainer battles'),
    ('MUS_TM_VS_ACE', 'mus_tm_vs_ace', 'ace trainers and veterans'),
    ('MUS_TM_VS_WILD', 'mus_tm_vs_wild', 'wild Pokémon'),
    ('MUS_TM_VS_RAID', 'mus_tm_vs_raid', 'raid bosses'),
    ('MUS_TM_VS_GYM_LEADER', 'mus_tm_vs_gym_leader', 'gym leaders'),
    ('MUS_TM_VS_ELITE_FOUR', 'mus_tm_vs_elite_four', 'the Elite Four'),
    ('MUS_TM_VS_CHAMPION', 'mus_tm_vs_champion', 'the Champion'),
]
files = {}


def load(path):
    if path not in files:
        with open(path, encoding='utf-8') as f:
            files[path] = f.read()
    return files[path]


def sub(path, old, new):
    text = load(path)
    n = text.count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = text.replace(old, new)


# --- song ids: after the professor theme; the bard phonemes move up
h = 'include/constants/songs.h'
text = load(h)
if 'MUS_TM_VS_TRAINER' in text:
    sys.exit('the battle themes are already registered')
m = re.search(r'#define MUS_TOURMALINE_PROF\s+(\d+).*\n', text)
first = int(m.group(1)) + 1
lines = ''.join('#define %-27s %d // Tourmaline: %s\n' % (c, first + i, d) for i, (c, _, d) in enumerate(SONGS))
text = text.replace(m.group(0), m.group(0) + lines)
last = first + len(SONGS) - 1
text = re.sub(r'#define END_MUS(\s+)\d+', lambda mm: '#define END_MUS%s%d' % (mm.group(1), last), text)
text = re.sub(r'(#define PH_\w+\s+)(\d+)', lambda mm: mm.group(1) + str(int(mm.group(2)) + len(SONGS)), text)
files[h] = text

sub('sound/song_table.inc', '\tsong mus_tourmaline_prof, MUSIC_PLAYER_BGM, 0\n',
    '\tsong mus_tourmaline_prof, MUSIC_PLAYER_BGM, 0\n' +
    ''.join('\tsong %s, MUSIC_PLAYER_BGM, 0\n' % s for _, s, _ in SONGS))

cfg = 'sound/songs/midi/midi.cfg'
text = load(cfg)
m = re.search(r'mus_tourmaline_prof\.mid:.*\n', text)
files[cfg] = text.replace(m.group(0), m.group(0) + ''.join(
    '%-31s-E -R50 -G_tourmaline -V100\n' % (s + '.mid:') for _, s, _ in SONGS))

# --- which battle plays which theme
p = 'src/pokemon.c'
if 'return MUS_TM_VS_RAID;' not in load(p):  # patch_raids.py already names the raid theme
    sub(p, 'return MUS_VS_REGI;\n    if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))',
        'return MUS_TM_VS_RAID;\n    if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))')
sub(p, '            return MUS_VS_GYM_LEADER;', '            return MUS_TM_VS_GYM_LEADER;')
sub(p, '            return MUS_VS_CHAMPION;', '            return MUS_TM_VS_CHAMPION;')
sub(p, '            return MUS_VS_ELITE_FOUR;', '            return MUS_TM_VS_ELITE_FOUR;')
sub(p, '            return MUS_RG_VS_CHAMPION;', '            return MUS_TM_VS_CHAMPION;')
sub(p, '        case TRAINER_CLASS_LEADER_FRLG:\n        case TRAINER_CLASS_ELITE_FOUR_FRLG:\n            return MUS_RG_VS_GYM_LEADER;',
    '        case TRAINER_CLASS_LEADER_FRLG:\n            return MUS_TM_VS_GYM_LEADER;\n'
    '        case TRAINER_CLASS_ELITE_FOUR_FRLG:\n            return MUS_TM_VS_ELITE_FOUR;\n'
    '        case TRAINER_CLASS_COOLTRAINER:\n        case TRAINER_CLASS_COOLTRAINER_2:\n'
    '        case TRAINER_CLASS_COOLTRAINER_FRLG:\n        case TRAINER_CLASS_EXPERT:\n'
    '            return MUS_TM_VS_ACE;')
sub(p, '''        default:
            if (GetCurrentRegion() == REGION_KANTO)
                return MUS_RG_VS_TRAINER;
            else
                return MUS_VS_TRAINER;''', '''        default:
            return MUS_TM_VS_TRAINER;''')
sub(p, '''    else
    {
        if (GetCurrentRegion() == REGION_KANTO)
            return MUS_RG_VS_WILD;
        else
            return MUS_VS_WILD;
    }''', '''    else
    {
        return MUS_TM_VS_WILD;
    }''')

for path, text in files.items():
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
print('patched', len(files), 'files')
