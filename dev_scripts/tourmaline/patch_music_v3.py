#!/usr/bin/env python3
"""Tourmaline: register the battle and encounter themes of battle_music_v3.py.

- songs.h, song_table.inc, midi.cfg: the new songs (and the phoneme songs move up)
- voice_groups.inc: the voicegroup tourmaline_battle
- trainers.h, trainer_approach_music.h: new encounter music styles, one per team and character
- data.h: encounterMusic gets one more bit (more than 32 styles)
- pokemon.c GetBattleBGM: battle music by trainer picture (team grunts and bosses), else by the
  trainer's encounter music style ("Music: Gladion" in trainers.party also gives Gladion's battle theme)
- make_music.py: no longer writes the old battle themes
Run from the repository root.
"""
import re
import sys

sys.path.insert(0, 'dev_scripts/tourmaline')
from battle_themes_v3 import THEMES, ENCOUNTERS  # noqa: E402

OLD = ['trainer', 'ace', 'wild', 'raid', 'gym_leader', 'elite_four', 'champion', 'rival', 'legendary', 'mythical',
       'eternatus', 'heroes', 'licht', 'licht_boss', 'eternity', 'eternity_boss', 'evil_team', 'evil_leader',
       'frontier_brain', 'shiny', 'double']
NEW_VS = [n for n in THEMES if n not in OLD]
NEW_ENC = list(ENCOUNTERS)
NEW_SONGS = ['mus_tm_vs_' + n for n in NEW_VS] + ['mus_tm_enc_' + n for n in NEW_ENC]
FIRST = 581

files = {}


def read(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = read(path)
    if text.count(old) != 1:
        raise SystemExit('%s: expected one match for %r, found %d' % (path, old[:60], text.count(old)))
    files[path] = text.replace(old, new)


if 'MUS_TM_ENC_' in read('include/constants/songs.h'):
    raise SystemExit('already patched')

# ---------------------------------------------------------------- songs.h
DESC = {
    'flare': 'Team Flare grunts and admins', 'flare_boss': 'Lysandre', 'skull': 'Team Skull grunts',
    'skull_boss': 'Guzma and Plumeria', 'aether': 'the Aether Foundation', 'aether_boss': 'Lusamine',
    'galactic': 'Team Galactic grunts and commanders', 'galactic_boss': 'Cyrus', 'plasma': 'Team Plasma',
    'plasma_boss': 'Ghetsis and Colress', 'cosmos': 'Macro Cosmos', 'cosmos_boss': 'Chairman Rose',
    'rocket': 'Team Rocket grunts and executives', 'rocket_boss': 'Giovanni', 'gladion': 'Gladion',
    'marnie': 'Marnie, Piers and Team Yell', 'hop': 'Hop (tournament)', 'barry': 'Barry', 'cynthia': 'Cynthia',
    'leon': 'Leon', 'diantha': 'Diantha', 'alder': 'Alder', 'n': 'N', 'mustard': 'Mustard', 'zinnia': 'Zinnia',
    'lillie': 'Lillie',
}
defs = []
for i, song in enumerate(NEW_SONGS):
    name = song.upper()
    kind, who = ('battle', song[10:]) if song.startswith('mus_tm_vs_') else ('encounter', song[11:])
    defs.append('#define %-28s%d // Tourmaline: %s theme, %s' % (name, FIRST + i, kind, DESC[who]))
last = FIRST + len(NEW_SONGS) - 1
text = read('include/constants/songs.h')
line = next(l for l in text.split('\n') if l.startswith('#define MUS_TM_VS_DOUBLE'))
sub('include/constants/songs.h', line + '\n', line + '\n' + '\n'.join(defs) + '\n')
sub('include/constants/songs.h', '#define END_MUS                     580', '#define END_MUS                     %d' % last)
files['include/constants/songs.h'] = re.sub(
    r'(#define PH_\w+\s+)(\d+)', lambda m: m.group(1) + str(int(m.group(2)) + len(NEW_SONGS)),
    files['include/constants/songs.h'])

# ---------------------------------------------------------------- song_table.inc, midi.cfg, voice_groups.inc
sub('sound/song_table.inc', '\tsong mus_tm_vs_double, MUSIC_PLAYER_BGM, 0\n',
    '\tsong mus_tm_vs_double, MUSIC_PLAYER_BGM, 0\n' + ''.join('\tsong %s, MUSIC_PLAYER_BGM, 0\n' % s for s in NEW_SONGS))
cfg = read('sound/songs/midi/midi.cfg')
cfg, n = re.subn(r'^(mus_tm_vs_\w+\.mid:\s+.*)-G_tourmaline\b', r'\1-G_tourmaline_battle', cfg, flags=re.M)
if n != len(OLD):
    raise SystemExit('midi.cfg: %d battle themes found' % n)
files['sound/songs/midi/midi.cfg'] = cfg
dline = next(l for l in cfg.split('\n') if l.startswith('mus_tm_vs_double.mid:'))
sub('sound/songs/midi/midi.cfg', dline + '\n', dline + '\n' + ''.join(
    '%-31s-E -R50 -G_tourmaline_battle -V%s\n' % (s + '.mid:', '100' if 'vs' in s else '090') for s in NEW_SONGS))
sub('sound/voice_groups.inc', '.include "sound/voicegroups/tourmaline.inc"\n',
    '.include "sound/voicegroups/tourmaline.inc"\n.include "sound/voicegroups/tourmaline_battle.inc"\n')

# ---------------------------------------------------------------- encounter music styles
sub('include/data.h', '    u16 encounterMusic:5;\n', '    u16 encounterMusic:6;\n')
sub('include/data.h', '    u16 noBag:1; // Tourmaline: "Bag Use: No" in the party file\n    u16 padding:3;\n',
    '    u16 noBag:1; // Tourmaline: "Bag Use: No" in the party file\n    u16 padding:2;\n')
enum = ''.join('    TRAINER_ENCOUNTER_MUSIC_%s,%s\n' % (n.upper(), '      // Tourmaline' if i == 0 else '') for i, n in enumerate(NEW_ENC))
sub('include/constants/trainers.h',
    'Super Nerds and Rockets\n\n    TRAINER_ENCOUNTER_MUSIC_COUNT\n',
    'Super Nerds and Rockets\n' + enum + '\n    TRAINER_ENCOUNTER_MUSIC_COUNT\n')
sub('src/data/trainer_approach_music.h', 'const u16 gTrainerApproachMusicStyles',
    '// encounterMusic in struct Trainer has 6 bits\n'
    'STATIC_ASSERT(TRAINER_ENCOUNTER_MUSIC_COUNT <= 64, TooManyEncounterMusicStyles);\n\n'
    'const u16 gTrainerApproachMusicStyles')
sub('src/data/trainer_approach_music.h', '    [TRAINER_ENCOUNTER_MUSIC_DANGEROUS]   = MUS_RG_ENCOUNTER_ROCKET,\n',
    '    [TRAINER_ENCOUNTER_MUSIC_DANGEROUS]   = MUS_RG_ENCOUNTER_ROCKET,\n' + ''.join(
        '    [TRAINER_ENCOUNTER_MUSIC_%s] = MUS_TM_ENC_%s,\n' % (n.upper(), n.upper()) for n in NEW_ENC))

# ---------------------------------------------------------------- battle music
PIC_MUSIC = [
    (['FLARE_GRUNT_M', 'FLARE_ADMIN_F', 'FLARE_ADMIN_M'], 'FLARE'), (['LYSANDRE'], 'FLARE_BOSS'),
    (['SKULL_GRUNT_M', 'SKULL_GRUNT_F'], 'SKULL'), (['GUZMA'], 'SKULL_BOSS'),
    (['GALACTIC_GRUNT_M', 'GALACTIC_GRUNT_F'], 'GALACTIC'), (['CYRUS'], 'GALACTIC_BOSS'),
    (['PLASMA_GRUNT_M_BW2', 'PLASMA_GRUNT_F_BW2', 'PLASMA_SAGE', 'ZINZOLIN', 'SHADOW_TRIAD'], 'PLASMA'),
    (['GHETSIS_BW2', 'COLRESS'], 'PLASMA_BOSS'),
    (['ROCKET_GRUNT_M_FRLG', 'ROCKET_GRUNT_F_FRLG', 'ARCHER'], 'ROCKET'), (['LEADER_GIOVANNI_FRLG'], 'ROCKET_BOSS'),
    (['MARNIE', 'PIERS', 'YELL_GRUNT_M', 'YELL_GRUNT_F'], 'MARNIE'),
]
cases = ''
for pics, song in PIC_MUSIC:
    cases += ''.join('    case TRAINER_PIC_%s:\n' % p for p in pics) + '        return MUS_TM_VS_%s;\n' % song
enc_cases = ''.join('    case TRAINER_ENCOUNTER_MUSIC_%s:\n        return MUS_TM_VS_%s;\n' % (n.upper(), n.upper())
                    for n in NEW_ENC if n in THEMES)
func = '''// Tourmaline: the villain teams and the guest characters have their own battle themes. Grunts and
// bosses are found by their picture; everyone else by the encounter music set in trainers.party
// ("Music: Gladion" gives Gladion's encounter theme and his battle theme). 0 = no special theme.
static u16 Tourmaline_GetTrainerBattleMusic(u16 trainerId)
{
    switch (GetTrainerPicFromId(trainerId))
    {
%s    default:
        break;
    }
    switch (GetTrainerEncounterMusicId(trainerId))
    {
%s    case TRAINER_ENCOUNTER_MUSIC_LILLIE:
    default:
        return 0;
    }
}

u16 GetBattleBGM(void)
''' % (cases, enc_cases)
sub('src/pokemon.c', '\nu16 GetBattleBGM(void)\n', '\n' + func)
sub('src/pokemon.c', '''        else
            trainerClass = GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA);

        switch (trainerClass)
        {
        case TRAINER_CLASS_AQUA_LEADER:''', '''        else
            trainerClass = GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA);

        if (!HasAnyBattleFlags(BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL))
        {
            u16 song = Tourmaline_GetTrainerBattleMusic(TRAINER_BATTLE_PARAM.opponentA);
            if (song)
                return song;
        }

        switch (trainerClass)
        {
        case TRAINER_CLASS_TEAM_ROCKET_FRLG:
            return MUS_TM_VS_ROCKET;
        case TRAINER_CLASS_BOSS_FRLG:
            return MUS_TM_VS_ROCKET_BOSS;
        case TRAINER_CLASS_AQUA_LEADER:''')

# ---------------------------------------------------------------- make_music.py
sub('dev_scripts/tourmaline/make_music.py', '    compose_prof()\n    compose_battles()\n',
    '    compose_prof()\n'
    '    # the battle themes come from battle_music_v3.py now (each one its own style)\n'
    '    import battle_music_v3\n'
    '    battle_music_v3.main()\n')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched:', len(NEW_SONGS), 'songs,', len(NEW_ENC), 'encounter styles')
