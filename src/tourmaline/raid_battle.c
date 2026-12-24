#include "boss_internal.h"
#include "battle_gimmick.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/moves.h"

// Tourmaline: what only raid bosses can do in battle: Dynamax and Tera, the charged attack, being
// stunned when their barrier shatters, and the spectators who cheer for the player.

// what the stars set, as far as the raid itself says nothing else
static const u16 sHpByStars[MAX_RAID_STARS + 1]     = { 0, 120, 150, 180, 220, 270, 330, 400 };
static const u8 sDamageCapByStars[MAX_RAID_STARS + 1] = { 0, 0, 0, 0, 60, 50, 45, 40 }; // % of max HP
static const u8 sMaxFaintsByStars[MAX_RAID_STARS + 1] = { 0, 0, 0, 0, 5, 5, 4, 4 };     // 0 = no limit
static const u8 sCheersByStars[MAX_RAID_STARS + 1]  = { 0, 3, 3, 2, 2, 2, 1, 1 };

// what the spectators do, in turn
static const struct BossAction sCheerActions[] =
{
    { .playerHeal = 30, .playerCure = TRUE },
    { .playerStats = { [STAT_ATK] = 1, [STAT_SPATK] = 1, [STAT_SPEED] = 1 } },
    { .playerHeal = 20, .playerStats = { [STAT_DEF] = 1, [STAT_SPDEF] = 1 } },
};

u32 GetRaidStars(const struct RaidBoss *raid)
{
    return min(MAX_RAID_STARS, max(1, raid->stars));
}

// SetBossState, before the Pokémon is made
void InitRaid(void)
{
    const struct RaidBoss *raid = gTmBoss.raid;
    u32 stars = GetRaidStars(raid);

    if (gTmBoss.hpPercent == 0)
        gTmBoss.hpPercent = sHpByStars[stars];
    if (gTmBoss.damageCap == 0)
        gTmBoss.damageCap = sDamageCapByStars[stars];
    gTmBoss.maxFaints = raid->maxFaints != 0 ? raid->maxFaints : sMaxFaintsByStars[stars];
    if (gTmBoss.maxFaints == RAID_NONE_AT_ALL)
        gTmBoss.maxFaints = 0;
    gTmBoss.cheersLeft = raid->cheers != 0 ? raid->cheers : sCheersByStars[stars];
    if (gTmBoss.cheersLeft == RAID_NONE_AT_ALL)
        gTmBoss.cheersLeft = 0;
}

// ---------------------------------------------------------------- what happens when

// a phase begins: it comes to its senses, and a charged attack is forgotten
void RaidStageStarts(void)
{
    gTmBoss.stunTurns = 0;
    if (gTmBoss.chargeState != CHARGE_BLASTING)
        gTmBoss.chargeState = CHARGE_NONE;
}

// after a move: enough damage has interrupted the charged attack
bool32 RaidEventPending(void)
{
    if (gTmBoss.chargeState != CHARGE_BROKEN)
        return FALSE;
    gTmBoss.chargeState = CHARGE_NONE;
    SaveBattlers();
    BattleScriptCall(BattleScript_TourmalineRaidInterrupt);
    return TRUE;
}

// battle_move_resolution.c: TRUE if the boss does not get to use its move
bool32 Tourmaline_BossSkipsMove(u32 battler)
{
    if (!Tourmaline_IsRaidActive() || battler != BossBattler())
        return FALSE;
    if (gTmBoss.stunTurns != 0)
    {
        if (gBattleTurnCounter >= gTmBoss.stunTurn)
            gTmBoss.stunSkipped = TRUE;
        gTmBossMessage = BossText(BT_STUNNED);
        return TRUE;
    }
    if (gTmBoss.chargeState == CHARGE_GATHERING)
    {
        gTmBossMessage = BossText(BT_GATHERING);
        return TRUE;
    }
    return FALSE;
}

static void StartCheer(u32 faints)
{
    u32 cheer = (faints - 1) % ARRAY_COUNT(sCheerActions);

    gTmBoss.cheersLeft--;
    StartAction(&sCheerActions[cheer], BT_CHEER, 0, B_ANIM_TM_RAID_CHEER);
    gTmBoss.cheering = TRUE;
    BattleScriptCall(BattleScript_TourmalineBossAction);
}

// at the end of a turn, after the phases. TRUE = a battle script was started
bool32 RaidEndTurn(void)
{
    u32 player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    u32 faints = gBattleResults.playerFaintCounter;

    if (gTmBoss.stunTurns != 0 && gTmBoss.stunSkipped && gBattleTurnCounter >= gTmBoss.stunTurn)
        gTmBoss.stunTurns = 0;

    if (gTmBoss.maxFaints != 0 && faints >= gTmBoss.maxFaints)
    {
        gTmBoss.leaveByFaints = TRUE;
        SaveBattlers();
        BattleScriptCall(BattleScript_TourmalineBossLeaves);
        return TRUE;
    }
    if (gTmBoss.chargeState == CHARGE_GATHERING && gBattleTurnCounter > gTmBoss.chargeTurn)
    {
        gTmBoss.chargeState = CHARGE_BLASTING;
        StartAction(&gTmBoss.raid->charge.action, BT_BLAST, gTmBoss.data->anims.blast, B_ANIM_TM_RAID_BLAST);
        BattleScriptCall(BattleScript_TourmalineBossAction);
        return TRUE;
    }
    if (faints > gTmBoss.faintsCheered && IsBattlerAlive(player))
    {
        gTmBoss.faintsCheered = faints;
        if (gTmBoss.cheersLeft != 0)
        {
            StartCheer(faints);
            return TRUE;
        }
    }
    return FALSE;
}

// the last thing at the end of a turn: it starts to charge
bool32 RaidStartsCharge(void)
{
    const struct RaidCharge *charge = &gTmBoss.raid->charge;
    u32 first = charge->firstTurn != 0 ? charge->firstTurn : charge->everyTurns;

    if (charge->everyTurns == 0 || gTmBoss.chargeState != CHARGE_NONE || gTmBoss.stunTurns != 0
     || gBattleTurnCounter < first || (gBattleTurnCounter - first) % charge->everyTurns != 0
     || (gTmBoss.charged && gTmBoss.chargeTurn == gBattleTurnCounter))
        return FALSE;
    if (charge->onlyBelowHp != 0 && !IsBossBelowHp(charge->onlyBelowHp))
        return FALSE;
    if (!IsBattlerAlive(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)))
        return FALSE;
    gTmBoss.chargeState = CHARGE_GATHERING;
    gTmBoss.charged = TRUE;
    gTmBoss.chargeTurn = gBattleTurnCounter;
    gTmBoss.chargeDamage = 0;
    SaveBattlers();
    BattleScriptCall(BattleScript_TourmalineRaidCharge);
    return TRUE;
}

// ---------------------------------------------------------------- the steps of the scripts

// Dynamax raid: the boss Dynamaxes at the start and stays Dynamaxed
static bool32 Step_Dynamax(void)
{
    u32 boss = BossBattler();

    if (gTmBoss.raid->raidType != RAID_TYPE_DYNAMAX || !gTmBoss.inOpening || GetActiveGimmick(boss) != GIMMICK_NONE)
        return FALSE;
    if (gTmBoss.raid->gigantamax)
    {
        bool8 factor = TRUE;

        SetMonData(BossMon(), MON_DATA_GIGANTAMAX_FACTOR, &factor);
    }
    SetActiveGimmick(boss, GIMMICK_DYNAMAX);
    SetGimmickAsActivated(boss, GIMMICK_DYNAMAX);
    gBattleStruct->dynamax.dynamaxTurns[boss] = 0; // 0: the end of turn never takes it away
    gBattleStruct->choicedMove[boss] = MOVE_NONE;
    if (gTmBoss.raid->gigantamax)
        TryBattleFormChange(boss, FORM_CHANGE_BATTLE_GIGANTAMAX, GetBattlerAbility(boss));
    gTmBossMessage = BossText(BT_DYNAMAX);
    return TRUE;
}

// Tera raid: the boss Terastallizes at the start; later actions can change its Tera type
static bool32 Step_Tera(void)
{
    u32 boss = BossBattler();
    u32 type = gTmBoss.action->teraType;

    if (gTmBoss.raid->raidType != RAID_TYPE_TERA)
        return FALSE;
    if (GetActiveGimmick(boss) != GIMMICK_TERA)
    {
        if (type == TYPE_NONE)
            type = gTmBoss.raid->teraType;
        if (type == TYPE_NONE)
            type = GetMonData(BossMon(), MON_DATA_TERA_TYPE);
        SetActiveGimmick(boss, GIMMICK_TERA);
        SetGimmickAsActivated(boss, GIMMICK_TERA);
        gTmBossMessage = BossText(BT_TERA_START);
    }
    else
    {
        if (type == TYPE_NONE || type == GetMonData(BossMon(), MON_DATA_TERA_TYPE))
            return FALSE;
        gTmBossMessage = BossText(BT_TERA_CHANGE);
    }
    SetMonData(BossMon(), MON_DATA_TERA_TYPE, &type);
    PREPARE_TYPE_BUFFER(gBattleTextBuff1, type);
    gBattlerAttacker = boss; // applyterastallization works on the attacker
    return TRUE;
}

// (the turn counter goes up between the moves and the end of a turn)
// It is stunned until it has lost its next move. A turn in which it was only gathering energy
// does not count.
static bool32 Step_Stun(bool32 interrupted)
{
    static const s8 sStunStages[NUM_BATTLE_STATS] = { [STAT_DEF] = -1, [STAT_SPDEF] = -1 };
    u32 boss = BossBattler();

    if (!IsBattlerAlive(boss) || gTmBoss.stagesPending != 0)
        return FALSE;
    gTmBoss.stunTurns = 1;
    gTmBoss.stunSkipped = FALSE;
    gTmBoss.stunTurn = gBattleTurnCounter + (interrupted && !gTmBoss.inEndTurn ? 1 : 0);
    if (gTmBoss.chargeState == CHARGE_GATHERING)
        gTmBoss.chargeState = CHARGE_NONE;
    AddStages(boss, sStunStages);
    gTmBossMessage = BossText(BT_STUN);
    return TRUE;
}

bool32 RunRaidStep(u32 step)
{
    const struct RaidCharge *charge = &gTmBoss.raid->charge;

    switch (step)
    {
    case BOSS_STEP_DYNAMAX:
        return Step_Dynamax();
    case BOSS_STEP_TERA:
        return Step_Tera();
    case BOSS_STEP_CHARGE:
        gTmBossMessage = PickText(charge->message, charge->messageDE, BossText(BT_CHARGE));
        return PickAnim(gTmBoss.data->anims.charge, B_ANIM_TM_RAID_CHARGE);
    case BOSS_STEP_CHARGE_HINT:
        gTmBossMessage = BossText(BT_CHARGE_HINT);
        return TRUE;
    case BOSS_STEP_INTERRUPT:
        gTmBoss.interrupted = TRUE;
        gTmBossMessage = BossText(BT_INTERRUPT);
        return TRUE;
    case BOSS_STEP_STUN:
    {
        bool32 interrupted = gTmBoss.interrupted;

        gTmBoss.interrupted = FALSE;
        return Step_Stun(interrupted);
    }
    case BOSS_STEP_PLAYER_GUARDED:
        if (gTmBoss.chargeState != CHARGE_BLASTING || !(gTmBoss.guarded & (1u << gBattlerTarget)))
            return FALSE;
        gTmBossMessage = BossText(BT_GUARDED);
        return TRUE;
    }
    return FALSE;
}

#if TESTING
bool32 Tourmaline_TestIsRaidStunned(void)
{
    return gTmBoss.stunTurns != 0;
}
#endif
