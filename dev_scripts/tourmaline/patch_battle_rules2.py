# Tourmaline: battle rules, part 2. Run from the repository root.
# - Terastallization and Dynamax only in raids and boss battles (Gym Leaders, Elite Four,
#   Champion, team leaders, rivals); no random trainer and no wild battle has them
# - the Smart Trainer AI knows everything about the player and plays its best move
# - wild Pokémon are 2 levels below the player's strongest Pokémon
# - raid bosses take the level of the player's strongest Pokémon


def edit(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    assert s.count(old) == count, (path, old[:70], s.count(old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


# ---------------------------------------------------------------- shared helpers
edit('src/tourmaline_difficulty.c', 'static u32 GetPlayerMaxLevel(void)\n', 'u32 Tourmaline_GetPlayerMaxLevel(void)\n')
edit('src/tourmaline_difficulty.c', '    level = GetPlayerMaxLevel();\n', '    level = Tourmaline_GetPlayerMaxLevel();\n')
s = open('src/tourmaline_difficulty.c', encoding='utf-8').read()
s += '''
// ---------------------------------------------------------------- wild levels
// Wild Pokémon are 2 levels below the player's strongest Pokémon.
u32 Tourmaline_GetWildLevel(void)
{
    u32 level = Tourmaline_GetPlayerMaxLevel();

    if (level == 0)
        return 0;
    if (level <= 2)
        return 1;
    return level - 2;
}

// ---------------------------------------------------------------- Terastallization and Dynamax
static bool32 IsBossTrainer(u16 trainerId)
{
    if (trainerId == 0 || trainerId == 0xFFFF)
        return FALSE;
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_RIVAL:
        return TRUE;
    default:
        return FALSE;
    }
}

// Terastallization and Dynamax are for raids and boss battles only.
bool32 Tourmaline_BattleAllowsTeraAndDynamax(void)
{
    if (Tourmaline_IsRaidActive())
        return TRUE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return TRUE;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return FALSE;
    if (IsBossTrainer(TRAINER_BATTLE_PARAM.opponentA))
        return TRUE;
    if ((gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS) && IsBossTrainer(TRAINER_BATTLE_PARAM.opponentB))
        return TRUE;
    return FALSE;
}
'''
s = s.replace('#include "tourmaline_lang.h"\n', '#include "tourmaline_lang.h"\n#include "tourmaline_raid.h"\n#include "constants/trainers.h"\n', 1)
open('src/tourmaline_difficulty.c', 'w', encoding='utf-8').write(s)

edit('include/tourmaline_difficulty.h', 'const u8 *Tourmaline_GetBannedMoveMessage(void);\n',
     'const u8 *Tourmaline_GetBannedMoveMessage(void);\n'
     'u32 Tourmaline_GetPlayerMaxLevel(void);\n'
     'u32 Tourmaline_GetWildLevel(void);\n'
     'bool32 Tourmaline_BattleAllowsTeraAndDynamax(void);\n')

# ---------------------------------------------------------------- Tera and Dynamax
edit('src/battle_terastal.c', '''    // Tourmaline: the raid type decides who may Terastallize
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_TERA))
        return FALSE;
''', '''    // Tourmaline: the raid type decides who may Terastallize
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_TERA))
        return FALSE;

    // Tourmaline: only raids and boss battles allow Terastallization
    if (!TESTING && !Tourmaline_BattleAllowsTeraAndDynamax())
        return FALSE;
''')
edit('src/battle_dynamax.c', '''    // Tourmaline: the raid type decides who may Dynamax
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_DYNAMAX))
        return FALSE;
''', '''    // Tourmaline: the raid type decides who may Dynamax
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_DYNAMAX))
        return FALSE;

    // Tourmaline: only raids and boss battles allow Dynamax
    if (!TESTING && !Tourmaline_BattleAllowsTeraAndDynamax())
        return FALSE;
''')
for path in ('src/battle_terastal.c', 'src/battle_dynamax.c'):
    s = open(path, encoding='utf-8').read()
    if '#include "tourmaline_difficulty.h"' not in s:
        s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_difficulty.h"\n', 1)
        open(path, 'w', encoding='utf-8').write(s)

# ---------------------------------------------------------------- strongest Smart Trainer AI
edit('include/constants/battle_ai.h',
     '#define AI_FLAG_SMART_TRAINER         (AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT | AI_FLAG_SMART_SWITCHING | AI_FLAG_SMART_MON_CHOICES | AI_FLAG_PP_STALL_PREVENTION | AI_FLAG_SMART_TERA | AI_FLAG_RANDOMIZE_SWITCHIN)',
     '// Tourmaline: the strongest AI. It knows the whole player party with moves, abilities and items,\n'
     '// predicts switches and moves and always picks the best option.\n'
     '#define AI_FLAG_SMART_TRAINER         (AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT | AI_FLAG_ABILITY_OMNISCIENCE | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_MOVE_OMNISCIENCE \\\n'
     '                                     | AI_FLAG_KNOW_OPPONENT_PARTY | AI_FLAG_SMART_SWITCHING | AI_FLAG_SMART_MON_CHOICES | AI_FLAG_PP_STALL_PREVENTION | AI_FLAG_SMART_TERA \\\n'
     '                                     | AI_FLAG_TRY_TO_2HKO | AI_FLAG_HP_AWARE | AI_FLAG_PREDICT_SWITCH | AI_FLAG_PREDICT_INCOMING_MON | AI_FLAG_PREDICT_MOVE)')

# ---------------------------------------------------------------- wild levels
edit('src/wild_encounter.c', '''u8 ChooseWildMonLevel(const struct WildPokemon *wildPokemon, u8 wildMonIndex, enum WildPokemonArea area)
{
    u8 min;
    u8 max;
    u8 range;
    u8 rand;
''', '''u8 ChooseWildMonLevel(const struct WildPokemon *wildPokemon, u8 wildMonIndex, enum WildPokemonArea area)
{
    u8 min;
    u8 max;
    u8 range;
    u8 rand;
    u32 tmLevel = Tourmaline_GetWildLevel(); // Tourmaline: 2 below the strongest party Pokémon

    if (tmLevel != 0)
        return tmLevel;
''')
s = open('src/wild_encounter.c', encoding='utf-8').read()
if '#include "tourmaline_difficulty.h"' not in s:
    s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_difficulty.h"\n', 1)
    open('src/wild_encounter.c', 'w', encoding='utf-8').write(s)

# ---------------------------------------------------------------- raid levels
edit('src/tourmaline_raid.c', '    template.level = raid->level;\n',
     '    template.level = Tourmaline_GetPlayerMaxLevel() ? Tourmaline_GetPlayerMaxLevel() : raid->level; // Tourmaline: like the strongest party Pokémon\n')
s = open('src/tourmaline_raid.c', encoding='utf-8').read()
if '#include "tourmaline_difficulty.h"' not in s:
    s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_difficulty.h"\n', 1)
    open('src/tourmaline_raid.c', 'w', encoding='utf-8').write(s)
print('battle rules 2 patched')
