// Tourmaline: which music plays in and after a battle. The songs are made by dev_scripts/tourmaline/music/.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "difficulty.h"
#include "pokemon.h"
#include "tourmaline_boss.h"
#include "tourmaline_music.h"
#include "tourmaline_trainer.h"
#include "constants/songs.h"
#include "constants/trainers.h"

// The remixes of Emerald and the new themes take turns: a trainer always has the same one, a wild Pokémon by chance.
bool32 Tourmaline_PlaysRemix(void)
{
    if (IsTrainerBattle())
        return TRAINER_BATTLE_PARAM.opponentA & 1;
    return (GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_PERSONALITY) >> 8) & 1;
}

// after a wild battle, a raid or a totem battle
u16 Tourmaline_GetWildVictoryMusic(void)
{
    if (Tourmaline_IsBossActive())
        return Tourmaline_IsTotemActive() ? MUS_TM_VICTORY_TOTEM : MUS_TM_VICTORY_RAID;
    return Tourmaline_PlaysRemix() ? MUS_VICTORY_WILD : MUS_TM_VICTORY_WILD;
}

// after a battle with a trainer of trainers.party
u16 Tourmaline_GetTrainerVictoryMusic(u16 trainerId)
{
    if (Tourmaline_GetOwnVictoryMusic(trainerId) != 0)
        return Tourmaline_GetOwnVictoryMusic(trainerId);
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_ELITE_FOUR:
        return MUS_VICTORY_LEAGUE;
    case TRAINER_CLASS_CHAMPION:
        return MUS_TM_VICTORY_CHAMPION;
    case TRAINER_CLASS_TEAM_AQUA:
    case TRAINER_CLASS_TEAM_MAGMA:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
        return MUS_VICTORY_AQUA_MAGMA;
    case TRAINER_CLASS_TEAM_LICHT:
    case TRAINER_CLASS_LICHT_ADMIN:
    case TRAINER_CLASS_LICHT_LEADER:
        return MUS_TM_VICTORY_LICHT;
    case TRAINER_CLASS_TEAM_ETERNITY:
    case TRAINER_CLASS_ETERNITY_ADMIN:
    case TRAINER_CLASS_ETERNITY_LEADER:
        return MUS_TM_VICTORY_ETERNITY;
    case TRAINER_CLASS_LEADER:
        return MUS_TM_VICTORY_GYM;
    case TRAINER_CLASS_RIVAL:
        return MUS_TM_VICTORY_RIVAL;
    default:
        return Tourmaline_PlaysRemix() ? MUS_VICTORY_TRAINER : MUS_TM_VICTORY_TRAINER;
    }
}
