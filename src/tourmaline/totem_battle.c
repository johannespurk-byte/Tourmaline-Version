#include "boss_internal.h"
#include "battle_anim.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "pokemon.h"
#include "random.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/species.h"

// Tourmaline: what only totems can do in battle: calling partners, rage, an aura that adapts to
// the player's moves and cracks at its weakness. The player fights with one Pokémon.

static EWRAM_DATA struct BossAction sHealAction = {0};

u32 PartnerBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
}

bool32 IsPartnerAlive(void)
{
    return IsDoubleBattle() && IsBattlerAlive(PartnerBattler());
}

// ---------------------------------------------------------------- the player fights alone

bool32 Tourmaline_TotemPlayerSolo(void)
{
    return Tourmaline_IsTotemActive() && !gTmBoss.totem->playerDouble;
}

// The player's empty place always points to the same Pokémon as the one that fights. Otherwise the
// party menu would say that a Pokémon which has been switched out is still in battle.
void Tourmaline_TotemSyncSolo(void)
{
    if (Tourmaline_TotemPlayerSolo() && IsDoubleBattle())
        gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT)] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
}

// battle_main.c, FIRST_TURN_EVENTS_START: set abilities; in a totem battle the player fights alone
void Tourmaline_BossOnBattleStart(void)
{
    u32 battler;

    if (!gTmBoss.active)
        return;
    if (IsTotem())
    {
        if (IsDoubleBattle() && !gTmBoss.totem->playerDouble)
        {
            battler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
            gAbsentBattlerFlags |= 1u << battler;
            gBattleMons[battler].hp = 0;
        }
        if (gTmBoss.partnerOut && IsPartnerAlive() && gTmBoss.totem->partners[gTmBoss.partner].ability != ABILITY_NONE)
            gBattleMons[PartnerBattler()].ability = gTmBoss.totem->partners[gTmBoss.partner].ability;
    }
    if (IsDoubleBattle())
    {
        // an empty place is not on the field: nothing may hit it or make it faint
        for (battler = 0; battler < gBattlersCount; battler++)
        {
            if (gAbsentBattlerFlags & (1u << battler))
                gBattleStruct->battlerState[battler].notOnField = TRUE;
        }
    }
    if (gTmBoss.data->ability != ABILITY_NONE)
        gBattleMons[BossBattler()].ability = gTmBoss.data->ability;
}

// pokeball.c: a partner comes without a Poké Ball
bool32 Tourmaline_TotemHidesBall(u32 battler)
{
    return Tourmaline_IsTotemActive() && gTmBoss.arriving && battler == PartnerBattler();
}

// battle_anim_mons.c: where the totem stands
bool32 Tourmaline_TotemStandsAside(u32 battler)
{
    return Tourmaline_IsTotemActive() && gTmBoss.aside && battler == BossBattler();
}

// The battle script waits until the totem has walked to its place.
void BS_TourmalineTotemStep(void)
{
    struct Sprite *sprite = &gSprites[gBattlerSpriteIds[BossBattler()]];
    s32 x = GetBattlerSpriteCoord(BossBattler(), BATTLER_COORD_X_2);

    if (sprite->x != x && IsBattlerSpritePresent(BossBattler()))
    {
        sprite->x += sprite->x < x ? min(2, x - sprite->x) : -min(2, sprite->x - x);
        return;
    }
    gBattlescriptCurrInstr += 5;
}

// NoAliveMonsForOpponent: once the totem is beaten, its partners flee
bool32 Tourmaline_TotemOpponentLost(void)
{
    if (!Tourmaline_IsTotemActive() || gTmBoss.totem->partnersStay)
        return FALSE;
    return GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HP) == 0;
}

// ---------------------------------------------------------------- the aura

// part of Tourmaline_BossAdjustDamage
s32 TotemAdjustDamage(s32 damage, bool32 isMove)
{
    const struct TotemBattle *totem = gTmBoss.totem;

    if (gTmBoss.partnerOut && IsPartnerAlive())
        damage = damage * (100 - min(totem->partnerGuard, 100)) / 100;
    if (isMove && IsOnPlayerSide(gBattlerAttacker))
    {
        u32 type = GetBattleMoveType(gCurrentMove);

        if (gBattleTurnCounter != gTmBoss.lastHitTurn || type + 1 != gTmBoss.lastHitType)
        {
            gTmBoss.adapting = (totem->adapt != 0 && type + 1 == gTmBoss.lastHitType);
            gTmBoss.lastHitType = type + 1;
            gTmBoss.lastHitTurn = gBattleTurnCounter;
            if (!gTmBoss.adapting)
                gTmBoss.adaptShown = FALSE;
            else if (!gTmBoss.adaptShown)
                gTmBoss.adaptShown = gTmBoss.adaptPending = TRUE;
        }
        if (gTmBoss.adapting)
            damage = damage * (100 - min(totem->adapt, 100)) / 100;
        if (totem->weakness != TYPE_NONE && type == totem->weakness && (!gTmBoss.cracked || totem->crackRepeats))
            gTmBoss.cracked = gTmBoss.crackPending = TRUE;
    }
    return damage;
}

// after a move. TRUE = a battle script was started
bool32 TotemEventPending(void)
{
    if (gTmBoss.crackPending)
    {
        gTmBoss.crackPending = FALSE;
        SaveBattlers();
        BattleScriptCall(BattleScript_TourmalineTotemCrack);
        return TRUE;
    }
    if (gTmBoss.adaptPending)
    {
        gTmBoss.adaptPending = FALSE;
        SaveBattlers();
        PREPARE_TYPE_BUFFER(gBattleTextBuff1, gTmBoss.lastHitType - 1);
        gTmBossMessage = BossText(BT_ADAPT);
        BattleScriptCall(BattleScript_TourmalineBossMessage);
        return TRUE;
    }
    return FALSE;
}

// a crack in the aura: everything that is raised falls, and the next pulse may fail
static bool32 Step_Crack(void)
{
    const struct TotemBattle *totem = gTmBoss.totem;
    u32 stat, boss = BossBattler();

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (gBattleMons[boss].statStages[stat] > DEFAULT_STAT_STAGE)
            gBattleMons[boss].statStages[stat] = max(DEFAULT_STAT_STAGE, gBattleMons[boss].statStages[stat] - totem->crackStages);
    }
    gTmBoss.skipPulse = totem->crackStopsPulse;
    PREPARE_TYPE_BUFFER(gBattleTextBuff1, gTmBoss.totem->weakness);
    gBattleScripting.battler = boss;
    gTmBossMessage = BossText(BT_CRACK);
    return TRUE;
}

// ---------------------------------------------------------------- partners

u32 CountPartners(void)
{
    u32 n = 0;

    while (n < MAX_TOTEM_PARTNERS && gTmBoss.totem->partners[n].species != SPECIES_NONE)
        n++;
    return n;
}

// the next partner to call, or 0xFF if none
u32 PickPartner(void)
{
    u32 partners = CountPartners();

    if (partners == 0)
        return 0xFF;
    switch (gTmBoss.totem->callOrder)
    {
    case TOTEM_CALL_RANDOM:
        return Random() % partners;
    case TOTEM_CALL_CYCLE:
        return gTmBoss.nextPartner % partners;
    case TOTEM_CALL_IN_ORDER:
    default:
        return gTmBoss.nextPartner < partners ? gTmBoss.nextPartner : 0xFF;
    }
}

void CreatePartner(const struct TotemPartner *p, u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][slot];
    struct BossMonData data;
    s32 level = p->level;
    u32 status = GetStatus1(p->status);

    if (level == 0)
        level = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_LEVEL) + p->levelOffset;
    data.species = p->species;
    data.heldItem = p->heldItem;
    data.nature = p->nature;
    data.abilityNum = p->abilityNum;
    data.gender = p->gender;
    data.shiny = p->shiny;
    data.ivs = p->ivs;
    data.evs = p->evs;
    data.moves = p->moves;
    data.hpPercent = p->hpPercent;
    CreateMonFromData(mon, &data, level);
    if (status != 0)
        SetMonData(mon, MON_DATA_STATUS, &status);
}

// a free place in the enemy party: empty, or a partner that was beaten
static u32 FindPartnerSlot(void)
{
    u32 i, inBattle = gBattlerPartyIndexes[PartnerBattler()];

    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES) == SPECIES_NONE)
            return i;
    }
    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_HP) == 0
         && (i != inBattle || !IsPartnerAlive()))
            return i;
    }
    return PARTY_SIZE;
}

static bool32 MayCall(void)
{
    const struct TotemBattle *totem = gTmBoss.totem;

    if (!IsDoubleBattle() || IsPartnerAlive() || FindPartnerSlot() >= PARTY_SIZE)
        return FALSE;
    if (gTmBoss.orderedPartner != 0)
        return TRUE;
    if ((totem->maxCalls != BOSS_UNLIMITED && gTmBoss.calls >= totem->maxCalls) || PickPartner() == 0xFF)
        return FALSE;
    if (gBattleTurnCounter < totem->firstCallTurn)
        return FALSE;
    if (gTmBoss.called && gBattleTurnCounter < gTmBoss.lastCallTurn + totem->turnsBetweenCalls)
        return FALSE;
    if (totem->callBelowHp != 0 && !IsBossBelowHp(totem->callBelowHp))
        return FALSE;
    return totem->callChance == 0 || (Random() % 100) < totem->callChance;
}

// the last thing at the end of a turn. TRUE = a battle script was started
bool32 TotemCalls(void)
{
    if (!MayCall())
        return FALSE;
    if (gTmBoss.orderedPartner != 0)
    {
        gTmBoss.partner = gTmBoss.orderedPartner - 1;
        gTmBoss.orderedPartner = 0;
        if (gTmBoss.partner == gTmBoss.nextPartner)
            gTmBoss.nextPartner++;
    }
    else
    {
        gTmBoss.partner = PickPartner();
        gTmBoss.calls++;
        gTmBoss.nextPartner++;
    }
    gTmBoss.slot = FindPartnerSlot();
    gTmBoss.called = TRUE;
    gTmBoss.lastCallTurn = gBattleTurnCounter;
    CreatePartner(&gTmBoss.totem->partners[gTmBoss.partner], gTmBoss.slot);
    SaveBattlers();
    BattleScriptCall(BattleScript_TourmalineTotemCall);
    return TRUE;
}

// the first thing at the end of a turn. TRUE = a battle script was started
bool32 TotemEndTurnBegin(void)
{
    const struct TotemBattle *totem = gTmBoss.totem;
    u32 boss = BossBattler();

    if (gTmBoss.partnerOut && !IsPartnerAlive())
    {
        gTmBoss.partnerOut = FALSE;
        gTmBoss.partnersDown++;
        gTmBoss.ragePending = HasAction(&totem->rage);
    }
    if (!IsBattlerAlive(boss))
        return FALSE;
    if (gTmBoss.aside && !gTmBoss.partnerOut)
    {
        gTmBoss.aside = FALSE; // back to the middle
        SaveBattlers();
        BattleScriptCall(BattleScript_TourmalineTotemStepsBack);
        return TRUE;
    }
    if (gTmBoss.ragePending)
    {
        gTmBoss.ragePending = FALSE;
        StartAction(&totem->rage, BT_RAGE, totem->anims.rage, B_ANIM_TM_TOTEM_RAGE);
        BattleScriptCall(BattleScript_TourmalineBossAction);
        return TRUE;
    }
    if (totem->partnerHeal != 0 && gTmBoss.partnerOut && gTmBoss.partnerHealTurn != gBattleTurnCounter
     && gBattleMons[boss].hp < gBattleMons[boss].maxHP)
    {
        gTmBoss.partnerHealTurn = gBattleTurnCounter;
        sHealAction.healPercent = totem->partnerHeal;
        PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[PartnerBattler()].species);
        StartAction(&sHealAction, BT_PARTNER_HEAL, 0, BOSS_ANIM_NONE);
        BattleScriptCall(BattleScript_TourmalineBossAction);
        return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- the steps of the scripts

static bool32 Step_SendOut(void)
{
    const struct TotemPartner *p = &gTmBoss.totem->partners[gTmBoss.partner];
    u32 battler = PartnerBattler();

    gAbsentBattlerFlags &= ~(1u << battler);
    gBattleStruct->battlerState[battler].notOnField = FALSE;
    gBattleStruct->monToSwitchIntoId[battler] = gTmBoss.slot;
    gBattleScripting.battler = battler;
    gTmBoss.arriving = TRUE;
    gTmBoss.aside = TRUE;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
    gTmBossMessage = PickText(p->arriveText, p->arriveTextDE, BossText(BT_ARRIVE));
    return TRUE;
}

static bool32 Step_Arrived(void)
{
    const struct TotemPartner *p = &gTmBoss.totem->partners[gTmBoss.partner];
    u32 battler = PartnerBattler();

    gTmBoss.arriving = FALSE;
    gTmBoss.partnerOut = TRUE;
    gBattleScripting.battler = gBattlerAttacker = battler;
    if (p->ability != ABILITY_NONE)
        gBattleMons[battler].ability = p->ability;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, p->species);
    return TRUE;
}

bool32 RunTotemStep(u32 step)
{
    const struct TotemBattle *totem = gTmBoss.totem;
    const struct TotemPartner *p = &totem->partners[gTmBoss.partner];

    switch (step)
    {
    case BOSS_STEP_CALL:
        gBattleScripting.battler = gBattlerAttacker = BossBattler();
        gTmBossMessage = PickText(p->callText, p->callTextDE, BossText(BT_CALL));
        return TRUE;
    case BOSS_STEP_CALL_ANIM:
        gBattleScripting.battler = BossBattler();
        return PickAnim(totem->anims.call, B_ANIM_TM_TOTEM_CALL);
    case BOSS_STEP_SEND_OUT:
        return Step_SendOut();
    case BOSS_STEP_ARRIVED:
        return Step_Arrived();
    case BOSS_STEP_ARRIVE_ANIM:
        return PickAnim(totem->anims.arrive, B_ANIM_TM_TOTEM_ARRIVE);
    case BOSS_STEP_PARTNER_AURA:
        gTmBossMessage = BossText(BT_PARTNER_AURA);
        return AddStages(PartnerBattler(), p->aura);
    case BOSS_STEP_CRACK:
        return Step_Crack();
    }
    return FALSE;
}
