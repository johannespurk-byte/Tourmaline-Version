#!/usr/bin/env python3
"""Tourmaline: battle music version 4.

- every battle and encounter theme newly composed (battle_themes_v4.py, battle_music_v4.py): a theme
  for each rival, for every villain team one for the grunts, one for the admins and one for the boss,
  and an extra theme for Colress
- songs.h, song_table.inc, midi.cfg: the battle and encounter songs are listed again (the phoneme
  songs move up); the old Magma/Aqua themes evil_team and evil_leader are gone
- trainers.party: the new field "Battle Music: Gladion" (or any song constant, "Battle Music:
  MUS_VS_WILD") picks the battle theme of a trainer; it wins over everything else
- GetBattleBGM: Battle Music field, then the trainer's picture, then its class, then its encounter
  music, then the class defaults
Run from the repository root. Refuses to run twice.
"""
import os
import re
import sys

sys.path.insert(0, 'dev_scripts/tourmaline')
from battle_themes_v4 import THEMES, ENCOUNTERS  # noqa: E402

files = {}


def read(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = read(path)
    if text.count(old) != 1:
        raise SystemExit('%s: expected one match for %r, found %d' % (path, old[:70], text.count(old)))
    files[path] = text.replace(old, new)


if 'battleMusic' in read('include/data.h'):
    raise SystemExit('already patched')

DESC = {
    'trainer': 'normal trainer battles', 'ace': 'ace trainers and veterans', 'wild': 'wild Pokémon',
    'raid': 'raid bosses', 'gym_leader': 'gym leaders', 'elite_four': 'the Elite Four', 'champion': 'the Champion',
    'legendary': 'legendary Pokémon', 'mythical': 'mythical Pokémon', 'eternatus': 'Eternatus',
    'heroes': 'Zacian and Zamazenta', 'frontier_brain': 'the Frontier Brains', 'shiny': 'shiny wild Pokémon',
    'double': 'double battles against trainers', 'rival': 'the rival (May / Brendan)', 'wally': 'Wally',
    'barry': 'Barry', 'hop': 'Hop', 'gladion': 'Gladion', 'marnie': 'Marnie', 'hugh': 'Hugh', 'n': 'N',
    'aqua': 'Team Aqua grunts', 'aqua_admin': 'Team Aqua admins', 'aqua_boss': 'Archie',
    'magma': 'Team Magma grunts', 'magma_admin': 'Team Magma admins', 'magma_boss': 'Maxie',
    'rocket': 'Team Rocket grunts', 'rocket_admin': 'Team Rocket executives', 'rocket_boss': 'Giovanni',
    'galactic': 'Team Galactic grunts', 'galactic_admin': 'Team Galactic commanders', 'galactic_boss': 'Cyrus',
    'plasma': 'Team Plasma grunts', 'plasma_admin': 'the Seven Sages and the Shadow Triad', 'plasma_boss': 'Ghetsis',
    'colress': 'Colress', 'flare': 'Team Flare grunts', 'flare_admin': 'Team Flare admins and scientists',
    'flare_boss': 'Lysandre', 'skull': 'Team Skull grunts', 'skull_admin': 'Plumeria', 'skull_boss': 'Guzma',
    'yell': 'Team Yell grunts', 'yell_admin': 'Team Yell captains', 'yell_boss': 'Piers',
    'aether': 'the Aether Foundation', 'aether_admin': 'Faba', 'aether_boss': 'Lusamine',
    'cosmos': 'Macro Cosmos staff', 'cosmos_admin': 'Oleana', 'cosmos_boss': 'Chairman Rose',
    'licht': 'Team Licht grunts', 'licht_admin': 'Team Licht admins', 'licht_boss': 'the Team Licht leader',
    'eternity': 'Team Eternity grunts', 'eternity_admin': 'Team Eternity admins',
    'eternity_boss': 'the Team Eternity leader', 'cynthia': 'Cynthia', 'leon': 'Leon', 'diantha': 'Diantha',
    'alder': 'Alder', 'mustard': 'Mustard', 'zinnia': 'Zinnia', 'lillie': 'Lillie',
}
SONGS = [('vs', n) for n in THEMES] + [('enc', n) for n in ENCOUNTERS]
missing = [n for _, n in SONGS if n not in DESC]
if missing:
    raise SystemExit('no description: %s' % missing)
FIRST = 560

# ---------------------------------------------------------------- songs.h
text = read('include/constants/songs.h')
old_block = re.search(r'#define MUS_TM_VS_TRAINER .*?#define MUS_TM_ENC_LILLIE[^\n]*\n', text, re.S).group(0)
old_count = len(old_block.strip().split('\n'))
defs = []
for i, (kind, n) in enumerate(SONGS):
    what = 'battle theme' if kind == 'vs' else 'encounter theme'
    defs.append('#define %-28s%d // Tourmaline: %s, %s' % ('MUS_TM_%s_%s' % (kind.upper(), n.upper()), FIRST + i,
                                                          what, DESC[n]))
last = FIRST + len(SONGS) - 1
text = text.replace(old_block, '\n'.join(defs) + '\n')
text = re.sub(r'#define END_MUS(\s+)\d+', lambda m: '#define END_MUS%s%d' % (m.group(1), last), text)
delta = len(SONGS) - old_count
text = re.sub(r'(#define PH_\w+\s+)(\d+)', lambda m: m.group(1) + str(int(m.group(2)) + delta), text)
files['include/constants/songs.h'] = text

# ---------------------------------------------------------------- song_table.inc, midi.cfg
names = ['mus_tm_%s_%s' % s for s in SONGS]
t = read('sound/song_table.inc')
blk = re.search(r'\tsong mus_tm_vs_trainer, .*?\tsong mus_tm_enc_lillie, MUSIC_PLAYER_BGM, 0\n', t, re.S).group(0)
files['sound/song_table.inc'] = t.replace(blk, ''.join('\tsong %s, MUSIC_PLAYER_BGM, 0\n' % n for n in names))
c = read('sound/songs/midi/midi.cfg')
blk = re.search(r'mus_tm_vs_trainer\.mid:.*?mus_tm_enc_lillie\.mid:[^\n]*\n', c, re.S).group(0)
files['sound/songs/midi/midi.cfg'] = c.replace(blk, ''.join(
    '%-31s-E -R50 -G_tourmaline_battle -V%s\n' % (n + '.mid:', '100' if '_vs_' in n else '090') for n in names))

# ---------------------------------------------------------------- struct Trainer and trainerproc
sub('include/data.h', '    u16 overrideTrainer;\n};',
    '    u16 overrideTrainer;\n    u16 battleMusic; // Tourmaline: "Battle Music:" in the party file, 0 = chosen by the game\n};')
TP = 'tools/trainerproc/main.c'
sub(TP, '    struct String mugshot;\n    int mugshot_line;\n',
    '    struct String mugshot;\n    int mugshot_line;\n\n    struct String battle_music;\n    int battle_music_line;\n')
sub(TP, '''        else if (is_literal_token(&key, "Mugshot"))
        {''', '''        else if (is_literal_token(&key, "Battle Music"))
        {
            if (trainer->battle_music_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Battle Music'");
            trainer->battle_music_line = value.location.line;
            trainer->battle_music = token_string(&value);
        }
        else if (is_literal_token(&key, "Mugshot"))
        {''')
sub(TP, "'Gender', 'Music', 'Items',", "'Gender', 'Music', 'Battle Music', 'Items',")
sub(TP, '''        if (!is_empty_string(trainer->mugshot))
        {''', '''        if (!is_empty_string(trainer->battle_music))
        {
            // "Battle Music: Gladion" -> MUS_TM_VS_GLADION, "Battle Music: MUS_VS_WILD" stays as it is
            fprintf(f, "#line %d\\n", trainer->battle_music_line);
            fprintf(f, "        .battleMusic = ");
            if (is_constant(trainer->battle_music, "MUS"))
                fprint_constant(f, "MUS", trainer->battle_music);
            else
                fprint_constant(f, "MUS_TM_VS", trainer->battle_music);
            fprintf(f, ",\\n");
        }

        if (!is_empty_string(trainer->mugshot))
        {''')

# ---------------------------------------------------------------- GetBattleBGM
PICS = [
    (['AQUA_GRUNT_M', 'AQUA_GRUNT_F'], 'AQUA'), (['AQUA_ADMIN_M', 'AQUA_ADMIN_F', 'SHELLY'], 'AQUA_ADMIN'),
    (['AQUA_LEADER_ARCHIE'], 'AQUA_BOSS'),
    (['MAGMA_GRUNT_M', 'MAGMA_GRUNT_F'], 'MAGMA'), (['MAGMA_ADMIN', 'TABITHA', 'COURTNEY'], 'MAGMA_ADMIN'),
    (['MAGMA_LEADER_MAXIE'], 'MAGMA_BOSS'),
    (['ROCKET_GRUNT_M_FRLG', 'ROCKET_GRUNT_F_FRLG'], 'ROCKET'), (['ARCHER'], 'ROCKET_ADMIN'),
    (['LEADER_GIOVANNI_FRLG'], 'ROCKET_BOSS'),
    (['GALACTIC_GRUNT_M', 'GALACTIC_GRUNT_F'], 'GALACTIC'), (['MARS', 'SATURN'], 'GALACTIC_ADMIN'),
    (['CYRUS'], 'GALACTIC_BOSS'),
    (['PLASMA_GRUNT_M_BW2', 'PLASMA_GRUNT_F_BW2'], 'PLASMA'), (['PLASMA_SAGE', 'ZINZOLIN', 'SHADOW_TRIAD'], 'PLASMA_ADMIN'),
    (['GHETSIS_BW2'], 'PLASMA_BOSS'), (['COLRESS'], 'COLRESS'),
    (['FLARE_GRUNT_M'], 'FLARE'), (['FLARE_ADMIN_F', 'FLARE_ADMIN_M', 'XEROSIC', 'BRYONY', 'CELOSIA', 'ALIANA', 'MABLE'],
                                   'FLARE_ADMIN'), (['LYSANDRE'], 'FLARE_BOSS'),
    (['SKULL_GRUNT_M', 'SKULL_GRUNT_F'], 'SKULL'), (['PLUMERIA'], 'SKULL_ADMIN'), (['GUZMA'], 'SKULL_BOSS'),
    (['YELL_GRUNT_M', 'YELL_GRUNT_F'], 'YELL'), (['PIERS'], 'YELL_BOSS'),
    (['FABA'], 'AETHER_ADMIN'), (['LUSAMINE'], 'AETHER_BOSS'),
    (['LICHT_GRUNT_M', 'LICHT_GRUNT_F'], 'LICHT'), (['LICHT_ADMIN_M', 'LICHT_ADMIN_F'], 'LICHT_ADMIN'),
    (['LICHT_LEADER'], 'LICHT_BOSS'),
    (['ETERNITY_GRUNT_M', 'ETERNITY_GRUNT_F'], 'ETERNITY'), (['ETERNITY_ADMIN'], 'ETERNITY_ADMIN'),
    (['ETERNITY_LEADER'], 'ETERNITY_BOSS'),
    (['WALLY', 'WALLY_ORAS'], 'WALLY'), (['HUGH'], 'HUGH'), (['N'], 'N'), (['GLADION'], 'GLADION'),
    (['MARNIE'], 'MARNIE'),
]
known_pics = set(re.findall(r'TRAINER_PIC_(\w+)', read('include/constants/trainers.h')))
CLASSES = [(['TEAM_AQUA'], 'AQUA'), (['AQUA_ADMIN'], 'AQUA_ADMIN'), (['AQUA_LEADER'], 'AQUA_BOSS'),
           (['TEAM_MAGMA'], 'MAGMA'), (['MAGMA_ADMIN'], 'MAGMA_ADMIN'), (['MAGMA_LEADER'], 'MAGMA_BOSS'),
           (['TEAM_ROCKET_FRLG'], 'ROCKET'), (['BOSS_FRLG'], 'ROCKET_BOSS'),
           (['TEAM_LICHT'], 'LICHT'), (['LICHT_ADMIN'], 'LICHT_ADMIN'), (['LICHT_LEADER'], 'LICHT_BOSS'),
           (['TEAM_ETERNITY'], 'ETERNITY'), (['ETERNITY_ADMIN'], 'ETERNITY_ADMIN'),
           (['ETERNITY_LEADER'], 'ETERNITY_BOSS')]
ENC = [(n, n) for n in ('flare', 'skull', 'aether', 'galactic', 'plasma', 'cosmos', 'rocket', 'gladion', 'marnie',
                        'hop', 'barry', 'cynthia', 'leon', 'diantha', 'alder', 'n', 'mustard', 'zinnia')]
for _, song in PICS + CLASSES:
    assert song.lower() in THEMES, song
pic_cases = ''
for pics, song in PICS:
    pics = [p for p in pics if p in known_pics]
    if pics:
        pic_cases += ''.join('    case TRAINER_PIC_%s:\n' % p for p in pics) + '        return MUS_TM_VS_%s;\n' % song
class_cases = ''.join(''.join('    case TRAINER_CLASS_%s:\n' % c for c in cl) + '        return MUS_TM_VS_%s;\n' % song
                      for cl, song in CLASSES)
enc_cases = ''.join('    case TRAINER_ENCOUNTER_MUSIC_%s:\n        return MUS_TM_VS_%s;\n' % (e.upper(), s.upper())
                    for e, s in ENC)

pk = read('src/pokemon.c')
start = pk.index('// Tourmaline: the villain teams and the guest characters have their own battle themes.')
end = pk.index('void PlayBattleBGM(void)')
new = '''// Tourmaline: "Battle Music:" of a trainer in trainers.party, 0 if it has none
static u16 GetTrainerBattleMusicFromId(u16 trainerOpponentId)
{
    u32 sanitizedTrainerId = SanitizeTrainerId(trainerOpponentId);
    enum DifficultyLevel difficulty = GetTrainerDifficultyLevel(sanitizedTrainerId);

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE || InTrainerHillChallenge())
        return 0;
    return gTrainers[difficulty][sanitizedTrainerId].battleMusic;
}

// Tourmaline: the battle theme of a trainer (patch_music_v4.py). In this order: the "Battle Music:"
// field of trainers.party; the trainer's picture (team grunts, admins and bosses, the rivals); its
// class (Aqua, Magma, Rocket, Licht, Eternity); its encounter music ("Music: Gladion"). 0 = none.
static u16 Tourmaline_GetTrainerBattleMusic(u16 trainerId)
{
    u16 song = GetTrainerBattleMusicFromId(trainerId);

    if (song)
        return song;
    switch (GetTrainerPicFromId(trainerId))
    {
%s    default:
        break;
    }
    switch (GetTrainerClassFromId(trainerId))
    {
%s    default:
        break;
    }
    switch (GetTrainerEncounterMusicId(trainerId))
    {
%s    default:
        return 0;
    }
}

u16 GetBattleBGM(void)
{
    if (Tourmaline_IsRaidActive())
        return Tourmaline_GetRaidMusic();
    if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))
    {
        return Tourmaline_GetLegendMusic(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), MUS_TM_VS_LEGENDARY);
    }
    else if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
    {
        return MUS_VS_TRAINER;
    }
    else if (IsTrainerBattle())
    {
        enum TrainerClassID trainerClass;

        if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
            trainerClass = GetFrontierOpponentClass(TRAINER_BATTLE_PARAM.opponentA);
        else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
            trainerClass = TRAINER_CLASS_EXPERT;
        else
            trainerClass = GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA);

        if (!HasAnyBattleFlags(BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL))
        {
            u16 song = Tourmaline_GetTrainerBattleMusic(TRAINER_BATTLE_PARAM.opponentA);
            if (song)
                return song;
        }

        switch (trainerClass)
        {
        case TRAINER_CLASS_LEADER:
        case TRAINER_CLASS_LEADER_FRLG:
            return MUS_TM_VS_GYM_LEADER;
        case TRAINER_CLASS_CHAMPION:
        case TRAINER_CLASS_CHAMPION_FRLG:
            return MUS_TM_VS_CHAMPION;
        case TRAINER_CLASS_RIVAL:
            if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
                return MUS_VS_RIVAL;
            if (!StringCompare(GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA), gText_BattleWallyName))
                return MUS_TM_VS_WALLY;
            return MUS_TM_VS_RIVAL;
        case TRAINER_CLASS_ELITE_FOUR:
        case TRAINER_CLASS_ELITE_FOUR_FRLG:
            return MUS_TM_VS_ELITE_FOUR;
        case TRAINER_CLASS_COOLTRAINER:
        case TRAINER_CLASS_COOLTRAINER_2:
        case TRAINER_CLASS_COOLTRAINER_FRLG:
        case TRAINER_CLASS_EXPERT:
            return MUS_TM_VS_ACE;
        case TRAINER_CLASS_SALON_MAIDEN:
        case TRAINER_CLASS_DOME_ACE:
        case TRAINER_CLASS_PALACE_MAVEN:
        case TRAINER_CLASS_ARENA_TYCOON:
        case TRAINER_CLASS_FACTORY_HEAD:
        case TRAINER_CLASS_PIKE_QUEEN:
        case TRAINER_CLASS_PYRAMID_KING:
            return MUS_TM_VS_FRONTIER_BRAIN;
        default:
            if (HasAnyBattleFlags(BATTLE_TYPE_DOUBLE))
                return MUS_TM_VS_DOUBLE;
            return MUS_TM_VS_TRAINER;
        }
    }
    else
    {
        struct Pokemon *wild = &gParties[B_TRAINER_OPPONENT_A][0];
        // a shiny wild Pokémon has its own theme
        return Tourmaline_GetLegendMusic(GetMonData(wild, MON_DATA_SPECIES),
                                         IsMonShiny(wild) ? MUS_TM_VS_SHINY : MUS_TM_VS_WILD);
    }
}

''' % (pic_cases, class_cases, enc_cases)
files['src/pokemon.c'] = pk[:start] + new + pk[end:]

# ---------------------------------------------------------------- make_music.py
sub('dev_scripts/tourmaline/make_music.py',
    '    # the battle themes come from battle_music_v3.py now (each one its own style)\n'
    '    import battle_music_v3\n    battle_music_v3.main()\n',
    '    # the battle themes come from battle_music_v4.py now (all newly composed)\n'
    '    import battle_music_v4\n    battle_music_v4.main()\n')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
for gone in ('evil_team', 'evil_leader'):
    p = 'sound/songs/midi/mus_tm_vs_%s.mid' % gone
    if os.path.exists(p):
        os.remove(p)
print('patched: %d songs (%d battle themes, %d encounter themes)' % (len(SONGS), len(THEMES), len(ENCOUNTERS)))
