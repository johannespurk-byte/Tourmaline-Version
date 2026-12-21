#!/usr/bin/env python3
# Tourmaline: registers the second set of battle themes of make_music.py and plays them:
# the rival, every legendary and mythical Pokémon, Eternatus, Zacian and Zamazenta.
# The Team Licht and Team Eternity themes are hooked up by patch_teams.py.
# Run from the repository root. Writes nothing if any patch does not apply.
import re
import sys

SONGS = [
    ('MUS_TM_VS_RIVAL', 'mus_tm_vs_rival', 'the rival'),
    ('MUS_TM_VS_LEGENDARY', 'mus_tm_vs_legendary', 'legendary Pokémon'),
    ('MUS_TM_VS_MYTHICAL', 'mus_tm_vs_mythical', 'mythical Pokémon'),
    ('MUS_TM_VS_ETERNATUS', 'mus_tm_vs_eternatus', 'Eternatus'),
    ('MUS_TM_VS_HEROES', 'mus_tm_vs_heroes', 'Zacian and Zamazenta'),
    ('MUS_TM_VS_LICHT', 'mus_tm_vs_licht', 'Team Licht grunts'),
    ('MUS_TM_VS_LICHT_BOSS', 'mus_tm_vs_licht_boss', 'Team Licht leader and admins'),
    ('MUS_TM_VS_ETERNITY', 'mus_tm_vs_eternity', 'Team Eternity grunts'),
    ('MUS_TM_VS_ETERNITY_BOSS', 'mus_tm_vs_eternity_boss', 'Team Eternity leader and admins'),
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


h = 'include/constants/songs.h'
text = load(h)
if 'MUS_TM_VS_RIVAL' in text:
    sys.exit('the themes are already registered')
m = re.search(r'#define MUS_TM_VS_CHAMPION\s+(\d+).*\n', text)
first = int(m.group(1)) + 1
lines = ''.join('#define %-27s %d // Tourmaline: %s\n' % (c, first + i, d) for i, (c, _, d) in enumerate(SONGS))
text = text.replace(m.group(0), m.group(0) + lines)
last = first + len(SONGS) - 1
text = re.sub(r'#define END_MUS(\s+)\d+', lambda mm: '#define END_MUS%s%d' % (mm.group(1), last), text)
text = re.sub(r'(#define PH_\w+\s+)(\d+)', lambda mm: mm.group(1) + str(int(mm.group(2)) + len(SONGS)), text)
files[h] = text

sub('sound/song_table.inc', '\tsong mus_tm_vs_champion, MUSIC_PLAYER_BGM, 0\n',
    '\tsong mus_tm_vs_champion, MUSIC_PLAYER_BGM, 0\n' +
    ''.join('\tsong %s, MUSIC_PLAYER_BGM, 0\n' % s for _, s, _ in SONGS))

cfg = 'sound/songs/midi/midi.cfg'
text = load(cfg)
m = re.search(r'mus_tm_vs_champion\.mid:.*\n', text)
files[cfg] = text.replace(m.group(0), m.group(0) + ''.join(
    '%-31s-E -R50 -G_tourmaline -V100\n' % (s + '.mid:') for _, s, _ in SONGS))

p = 'src/pokemon.c'
sub(p, 'u16 GetBattleBGM(void)\n{', '''// Tourmaline: the theme of a legendary or mythical Pokémon, or 'fallback' for any other
static u16 Tourmaline_GetLegendMusic(u16 species, u16 fallback)
{
    switch (species)
    {
    case SPECIES_ETERNATUS:
    case SPECIES_ETERNATUS_ETERNAMAX:
        return MUS_TM_VS_ETERNATUS;
    case SPECIES_ZACIAN:
    case SPECIES_ZACIAN_CROWNED:
    case SPECIES_ZAMAZENTA:
    case SPECIES_ZAMAZENTA_CROWNED:
        return MUS_TM_VS_HEROES;
    default:
        break;
    }
    if (gSpeciesInfo[species].isMythical)
        return MUS_TM_VS_MYTHICAL;
    if (gSpeciesInfo[species].isRestrictedLegendary || gSpeciesInfo[species].isSubLegendary)
        return MUS_TM_VS_LEGENDARY;
    return fallback;
}

u16 GetBattleBGM(void)
{''')
sub(p, '''        switch (GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES))
        {
        case SPECIES_RAYQUAZA:
            return MUS_VS_RAYQUAZA;
        case SPECIES_KYOGRE:
        case SPECIES_GROUDON:
            return MUS_VS_KYOGRE_GROUDON;
        case SPECIES_REGIROCK:
        case SPECIES_REGICE:
        case SPECIES_REGISTEEL:
        case SPECIES_REGIGIGAS:
        case SPECIES_REGIELEKI:
        case SPECIES_REGIDRAGO:
            return MUS_VS_REGI;
        default:
            return MUS_RG_VS_LEGEND;
        }''', '''        return Tourmaline_GetLegendMusic(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), MUS_TM_VS_LEGENDARY);''')
sub(p, '''            if (!StringCompare(GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA), gText_BattleWallyName))
                return MUS_VS_TRAINER;
            return MUS_VS_RIVAL;''', '''            if (!StringCompare(GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA), gText_BattleWallyName))
                return MUS_TM_VS_ACE;
            return MUS_TM_VS_RIVAL;''')
sub(p, '''    else
    {
        return MUS_TM_VS_WILD;
    }''', '''    else
    {
        return Tourmaline_GetLegendMusic(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), MUS_TM_VS_WILD);
    }''')

for path, text in files.items():
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
print('patched', len(files), 'files')
