#!/usr/bin/env python3
"""Tourmaline: battle music, each theme its own sound, plus five new themes.

Puts the new battle engine (battle_music_v2.py) and the arrangements (battle_themes_v2.py) into
dev_scripts/tourmaline/make_music.py, registers the new songs and plays them:
  mus_tm_vs_evil_team       Team Magma and Team Aqua grunts and admins
  mus_tm_vs_evil_leader     Maxie and Archie
  mus_tm_vs_frontier_brain  the Frontier Brains
  mus_tm_vs_shiny           a shiny wild Pokemon
  mus_tm_vs_double          double battles against trainers
Run from the repository root, then run make_music.py.
"""
import re
import sys

HERE = '/mnt/c/Users/johan/AppData/Local/Temp/claude/s/903333721591/scratchpad/tm/'
NEW = ['evil_team', 'evil_leader', 'frontier_brain', 'shiny', 'double']
NOTES = {'evil_team': 'Team Magma and Team Aqua grunts and admins', 'evil_leader': 'Maxie and Archie',
         'frontier_brain': 'the Frontier Brains', 'shiny': 'shiny wild Pokémon',
         'double': 'double battles against trainers'}

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]

def patch(p, old, new):
    s = load(p)
    if s.count(old) != 1:
        sys.exit('%s: %r found %d times' % (p, old[:60], s.count(old)))
    files[p] = s.replace(old, new)

MM = 'dev_scripts/tourmaline/make_music.py'
s = load(MM)
if 'def drum_bar' in s:
    sys.exit('already patched')
a = s.index('def compose_battle(path, spec):')
b = s.index('\n\nBATTLE_THEMES = {')
s = s[:a] + open(HERE + 'battle_music_v2.py', encoding='utf-8').read().rstrip() + s[b:]
c = s.index('\n\ndef compose_battles():')
s = s[:c] + '\n' + open(HERE + 'battle_themes_v2.py', encoding='utf-8').read().rstrip() + '\n' + s[c:]
s = s.replace("""        for bar in spec['mel'] + spec['intro_mel']:""", """        for bar in spec['mel'] + spec['intro_mel'] + spec['b_mel']:""")
s = s.replace("""                                        Zacian and Zamazenta, Team Licht, Team Eternity)""",
              """                                        Zacian and Zamazenta, Team Licht, Team Eternity,
                                        Team Magma/Aqua, their leaders, Frontier Brains,
                                        shiny wild Pokémon, double battles)""")
files[MM] = s

# songs.h: five new songs after MUS_TM_VS_ETERNITY_BOSS (575); the phonemes move up by five
SH = 'include/constants/songs.h'
s = load(SH)
s = re.sub(r'(#define PH_\w+\s+)(\d+)', lambda m: m.group(1) + str(int(m.group(2)) + 5), s)
defs = ''.join('#define %-27s %d // Tourmaline: %s\n' % ('MUS_TM_VS_' + n.upper(), 576 + i, NOTES[n]) for i, n in enumerate(NEW))
s = s.replace("#define MUS_TM_VS_ETERNITY_BOSS     575 // Tourmaline: Team Eternity leader and admins\n",
              "#define MUS_TM_VS_ETERNITY_BOSS     575 // Tourmaline: Team Eternity leader and admins\n" + defs)
s = s.replace('#define END_MUS                     575', '#define END_MUS                     580')
assert 'MUS_TM_VS_DOUBLE' in s and 'END_MUS                     580' in s
files[SH] = s

patch('sound/song_table.inc', '\tsong mus_tm_vs_eternity_boss, MUSIC_PLAYER_BGM, 0\n',
      '\tsong mus_tm_vs_eternity_boss, MUSIC_PLAYER_BGM, 0\n' +
      ''.join('\tsong mus_tm_vs_%s, MUSIC_PLAYER_BGM, 0\n' % n for n in NEW))
patch('sound/songs/midi/midi.cfg', 'mus_tm_vs_eternity_boss.mid:   -E -R50 -G_tourmaline -V100\n',
      'mus_tm_vs_eternity_boss.mid:   -E -R50 -G_tourmaline -V100\n' +
      ''.join('%-31s-E -R50 -G_tourmaline -V100\n' % ('mus_tm_vs_%s.mid:' % n) for n in NEW))

# play them
P = 'src/pokemon.c'
patch(P, '''        case TRAINER_CLASS_AQUA_LEADER:
        case TRAINER_CLASS_MAGMA_LEADER:
            return MUS_VS_AQUA_MAGMA_LEADER;
        case TRAINER_CLASS_TEAM_AQUA:
        case TRAINER_CLASS_TEAM_MAGMA:
        case TRAINER_CLASS_AQUA_ADMIN:
        case TRAINER_CLASS_MAGMA_ADMIN:
            return MUS_VS_AQUA_MAGMA;''', '''        case TRAINER_CLASS_AQUA_LEADER:
        case TRAINER_CLASS_MAGMA_LEADER:
            return MUS_TM_VS_EVIL_LEADER;
        case TRAINER_CLASS_TEAM_AQUA:
        case TRAINER_CLASS_TEAM_MAGMA:
        case TRAINER_CLASS_AQUA_ADMIN:
        case TRAINER_CLASS_MAGMA_ADMIN:
            return MUS_TM_VS_EVIL_TEAM;''')
patch(P, '''        case TRAINER_CLASS_PYRAMID_KING:
            return MUS_VS_FRONTIER_BRAIN;
        default:
            return MUS_TM_VS_TRAINER;''', '''        case TRAINER_CLASS_PYRAMID_KING:
            return MUS_TM_VS_FRONTIER_BRAIN;
        default:
            if (HasAnyBattleFlags(BATTLE_TYPE_DOUBLE))
                return MUS_TM_VS_DOUBLE;
            return MUS_TM_VS_TRAINER;''')
patch(P, '''    else
    {
        return Tourmaline_GetLegendMusic(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), MUS_TM_VS_WILD);
    }''', '''    else
    {
        struct Pokemon *wild = &gParties[B_TRAINER_OPPONENT_A][0];
        // a shiny wild Pokémon has its own theme
        return Tourmaline_GetLegendMusic(GetMonData(wild, MON_DATA_SPECIES),
                                         IsMonShiny(wild) ? MUS_TM_VS_SHINY : MUS_TM_VS_WILD);
    }''')

for p, s in files.items():
    open(p, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files')
