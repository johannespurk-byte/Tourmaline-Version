#include "boss_internal.h"
#include "battle_controllers.h"
#include "battle_scripts.h"
#include "data.h"
#include "pokemon.h"
#include "tourmaline_trainer.h"
#include "constants/battle.h"
#include "constants/trainers.h"

// Tourmaline: what the party files can say about a trainer and their Pokémon besides the usual:
// "Pre Status:", "Pre HP:", "Stat Boosts:", "Boost Once:", "Boost Text:" and "Environment:".
// "Text ...:" is in src/trainer_slide.c, "Money:" in Cmd_getmoneyreward, "Level Scaling:" in
// src/tourmaline_difficulty.c. How to write them: TOURMALINE_GUIDE.md.

struct PendingBoosts
{
    u32 personality; // so that nothing is left over from another battle
    const struct TrainerMonBoosts *boosts;
    bool8 done;
};

static EWRAM_DATA struct PendingBoosts sBoosts[MAX_BATTLE_TRAINERS][PARTY_SIZE] = {0};

static const u32 sPreStatus[] =
{
    [PRE_STATUS_NONE]      = STATUS1_NONE,
    [PRE_STATUS_POISON]    = STATUS1_POISON,
    [PRE_STATUS_TOXIC]     = STATUS1_TOXIC_POISON,
    [PRE_STATUS_BURN]      = STATUS1_BURN,
    [PRE_STATUS_PARALYSIS] = STATUS1_PARALYSIS,
    [PRE_STATUS_SLEEP]     = STATUS1_SLEEP_TURN(3),
    [PRE_STATUS_FREEZE]    = STATUS1_FREEZE,
    [PRE_STATUS_FROSTBITE] = STATUS1_FROSTBITE,
    [PRE_STATUS_DAZE]      = STATUS1_DAZE,
};

// CreateNPCTrainerPartyFromTrainer: party[slot] has just been made from trainerMon
void Tourmaline_SetUpTrainerMon(struct Pokemon *party, u32 slot, const struct TrainerMon *trainerMon)
{
    struct Pokemon *mon = &party[slot];

    if (trainerMon->preStatus != PRE_STATUS_NONE && trainerMon->preStatus < ARRAY_COUNT(sPreStatus))
        SetMonData(mon, MON_DATA_STATUS, &sPreStatus[trainerMon->preStatus]);
    if (trainerMon->preHp != 0 && trainerMon->preHp < 100)
    {
        u32 hp = max(1, GetMonData(mon, MON_DATA_MAX_HP) * trainerMon->preHp / 100);

        SetMonData(mon, MON_DATA_HP, &hp);
    }
    for (u32 trainer = 0; trainer < MAX_BATTLE_TRAINERS; trainer++)
    {
        if (party == gParties[trainer])
        {
            sBoosts[trainer][slot].personality = GetMonData(mon, MON_DATA_PERSONALITY);
            sBoosts[trainer][slot].boosts = trainerMon->boosts;
            sBoosts[trainer][slot].done = FALSE;
        }
    }
}

static const u8 sText_Boost[] = _("{TM_DE}{B_SCR_NAME_WITH_PREFIX} is brimming\nwith power!${B_SCR_NAME_WITH_PREFIX} strotzt\nvor Kraft!");

// DoSwitchInEvents: a Pokémon has entered the battle. TRUE = a battle script was started
bool32 Tourmaline_TryTrainerMonBoosts(u32 battler)
{
    struct PendingBoosts *pending;
    const struct TrainerMonBoosts *boosts;
    s8 stages[NUM_BATTLE_STATS] = {0};
    s32 sum = 0;

    if (!HasAnyBattleFlags(BATTLE_TYPE_TRAINER) || HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return FALSE;
    if (BattlerIsPlayer(battler) || !IsBattlerAlive(battler))
        return FALSE;
    pending = &sBoosts[GetBattlerTrainer(battler)][gBattlerPartyIndexes[battler]];
    boosts = pending->boosts;
    if (boosts == NULL || (pending->done && boosts->once))
        return FALSE;
    if (pending->personality != GetMonData(GetBattlerMon(battler), MON_DATA_PERSONALITY))
        return FALSE;
    pending->done = TRUE;
    for (u32 i = 0; i < ARRAY_COUNT(boosts->stages); i++)
    {
        stages[STAT_ATK + i] = boosts->stages[i];
        sum += boosts->stages[i];
    }
    if (!AddStages(battler, stages))
        return FALSE;
    SetStatAnim(sum);
    gBattleScripting.battler = battler;
    gTmBossMessage = boosts->text != NULL ? boosts->text : sText_Boost;
    BattleScriptCall(BattleScript_TourmalineTrainerBoost);
    return TRUE;
}

// "Environment:" of the trainer, BATTLE_ENVIRONMENT_COUNT if there is none
u32 Tourmaline_GetTrainerEnvironment(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER)
     && !HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_EREADER_TRAINER)
     && !IsSpecialTrainer(TRAINER_BATTLE_PARAM.opponentA))
    {
        u32 environment = GetTrainerStructFromId(TRAINER_BATTLE_PARAM.opponentA)->environment;

        if (environment != 0)
            return environment - 1;
    }
    return BATTLE_ENVIRONMENT_COUNT;
}
