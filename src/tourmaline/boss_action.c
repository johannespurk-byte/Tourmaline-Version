#include "boss_internal.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "pokemon.h"
#include "random.h"
#include "sound.h"
#include "util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

// Tourmaline: carries out what a raid boss or a totem does (struct BossAction). The order is in
// data/tourmaline/boss_battle_scripts.inc: every "bossstep" there calls RunStep. A step returns
// FALSE if there is nothing to do; the script then jumps on.

// ---------------------------------------------------------------- weather, terrain, rooms, status

#define TX(_en, _de) { COMPOUND_STRING(_en), COMPOUND_STRING(_de) }

static const struct { u8 id; const u8 *text[2]; } sWeather[] =
{
    [BOSS_WEATHER_RAIN]         = { BATTLE_WEATHER_RAIN,            TX("{B_OPPONENT_MON1_NAME} called down\na raging downpour!", "{B_OPPONENT_MON1_NAME} ruft einen\nheftigen Regen herbei!") },
    [BOSS_WEATHER_SUN]          = { BATTLE_WEATHER_SUN,             TX("{B_OPPONENT_MON1_NAME} made the\nsunlight burn harshly!", "{B_OPPONENT_MON1_NAME} lässt die Sonne\ngnadenlos brennen!") },
    [BOSS_WEATHER_SANDSTORM]    = { BATTLE_WEATHER_SANDSTORM,       TX("{B_OPPONENT_MON1_NAME} whipped up\na sandstorm!", "{B_OPPONENT_MON1_NAME} entfacht\neinen Sandsturm!") },
    [BOSS_WEATHER_HAIL]         = { BATTLE_WEATHER_HAIL,            TX("{B_OPPONENT_MON1_NAME} summoned\na fierce hailstorm!", "{B_OPPONENT_MON1_NAME} beschwört\neinen Hagelsturm!") },
    [BOSS_WEATHER_SNOW]         = { BATTLE_WEATHER_SNOW,            TX("{B_OPPONENT_MON1_NAME} made\nthe snow fall!", "{B_OPPONENT_MON1_NAME} lässt\nSchnee fallen!") },
    [BOSS_WEATHER_FOG]          = { BATTLE_WEATHER_FOG,             TX("{B_OPPONENT_MON1_NAME} shrouded\nthe field in fog!", "{B_OPPONENT_MON1_NAME} hüllt das\nFeld in Nebel!") },
    [BOSS_WEATHER_THUNDERSTORM] = { BATTLE_WEATHER_TM_THUNDERSTORM, TX("{B_OPPONENT_MON1_NAME} called down\na raging thunderstorm!", "{B_OPPONENT_MON1_NAME} ruft ein\ntosendes Gewitter herbei!") },
    [BOSS_WEATHER_AURORA]       = { BATTLE_WEATHER_TM_AURORA,       TX("{B_OPPONENT_MON1_NAME} lit up\nthe sky with an aurora!", "{B_OPPONENT_MON1_NAME} lässt ein\nPolarlicht erstrahlen!") },
    [BOSS_WEATHER_ECLIPSE]      = { BATTLE_WEATHER_TM_ECLIPSE,      TX("{B_OPPONENT_MON1_NAME} shrouds\nthe sun in darkness!", "{B_OPPONENT_MON1_NAME} hüllt\ndie Sonne in Finsternis!") },
};

static const struct { u8 id; const u8 *text[2]; } sTerrain[] =
{
    [BOSS_TERRAIN_GRASSY]   = { B_TERRAIN_GRASSY,   TX("{B_OPPONENT_MON1_NAME} made grass\ngrow all over the arena!", "{B_OPPONENT_MON1_NAME} lässt in der\nArena Gras sprießen!") },
    [BOSS_TERRAIN_MISTY]    = { B_TERRAIN_MISTY,    TX("{B_OPPONENT_MON1_NAME} covered the\narena in mist!", "{B_OPPONENT_MON1_NAME} bedeckt die\nArena mit Nebel!") },
    [BOSS_TERRAIN_ELECTRIC] = { B_TERRAIN_ELECTRIC, TX("{B_OPPONENT_MON1_NAME} charged the\narena with electricity!", "{B_OPPONENT_MON1_NAME} lädt die Arena\nmit Elektrizität auf!") },
    [BOSS_TERRAIN_PSYCHIC]  = { B_TERRAIN_PSYCHIC,  TX("{B_OPPONENT_MON1_NAME} made the\narena feel strange!", "{B_OPPONENT_MON1_NAME} erfüllt die\nArena mit Psycho-Kraft!") },
    [BOSS_TERRAIN_TOXIC]    = { B_TERRAIN_TOXIC,    TX("{B_OPPONENT_MON1_NAME} flooded the\narena with toxic acid!", "{B_OPPONENT_MON1_NAME} flutet die\nArena mit giftiger Säure!") },
    [BOSS_TERRAIN_MAGMA]    = { B_TERRAIN_MAGMA,    TX("{B_OPPONENT_MON1_NAME} covered the\narena in molten magma!", "{B_OPPONENT_MON1_NAME} bedeckt die\nArena mit glühendem Magma!") },
};

static const u8 *const sText_Room[][2] =
{
    [BOSS_ROOM_TRICK]  = TX("{B_OPPONENT_MON1_NAME} twisted\nthe dimensions!", "{B_OPPONENT_MON1_NAME} verzerrt\ndie Dimensionen!"),
    [BOSS_ROOM_WONDER] = TX("{B_OPPONENT_MON1_NAME} created\na Wonder Room!", "{B_OPPONENT_MON1_NAME} erschafft\neinen Wunderraum!"),
    [BOSS_ROOM_MAGIC]  = TX("{B_OPPONENT_MON1_NAME} created\na Magic Room!", "{B_OPPONENT_MON1_NAME} erschafft\neinen Magieraum!"),
};

static const u8 *const sText_PlayerStatus[][2] =
{
    [BOSS_STATUS_POISON]    = TX("{B_BUFF1} was poisoned!", "{B_BUFF1} wurde\nvergiftet!"),
    [BOSS_STATUS_TOXIC]     = TX("{B_BUFF1} was badly\npoisoned!", "{B_BUFF1} wurde\nschwer vergiftet!"),
    [BOSS_STATUS_BURN]      = TX("{B_BUFF1} was burned!", "{B_BUFF1} wurde\nverbrannt!"),
    [BOSS_STATUS_PARALYSIS] = TX("{B_BUFF1} was paralyzed!", "{B_BUFF1} wurde\nparalysiert!"),
    [BOSS_STATUS_SLEEP]     = TX("{B_BUFF1} fell asleep!", "{B_BUFF1} ist\neingeschlafen!"),
    [BOSS_STATUS_FREEZE]    = TX("{B_BUFF1} was frozen\nsolid!", "{B_BUFF1} wurde\neingefroren!"),
    [BOSS_STATUS_FROSTBITE] = TX("{B_BUFF1} got frostbite!", "{B_BUFF1} hat\nErfrierungen!"),
};

static const u8 *PickPair(const u8 *const text[2])
{
    return TM_TEXT(text[0], text[1]);
}

u32 GetStatus1(u32 status)
{
    switch (status)
    {
    case BOSS_STATUS_POISON:    return STATUS1_POISON;
    case BOSS_STATUS_TOXIC:     return STATUS1_TOXIC_POISON;
    case BOSS_STATUS_BURN:      return STATUS1_BURN;
    case BOSS_STATUS_PARALYSIS: return STATUS1_PARALYSIS;
    case BOSS_STATUS_SLEEP:     return STATUS1_SLEEP_TURN(2 + Random() % 3);
    case BOSS_STATUS_FREEZE:    return STATUS1_FREEZE;
    case BOSS_STATUS_FROSTBITE: return STATUS1_FROSTBITE;
    default:                    return 0;
    }
}

// ---------------------------------------------------------------- helpers

// own: from .anims or the action; normal: what is played if that is 0
bool32 PickAnim(u32 own, u32 normal)
{
    u32 anim = own != 0 ? own : normal;

    gBattleScripting.animArg1 = anim;
    gBattleScripting.animArg2 = 0;
    return anim != BOSS_ANIM_NONE;
}

bool32 AddStages(u32 battler, const s8 *stages)
{
    bool32 changed = FALSE;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        s32 stage = gBattleMons[battler].statStages[stat] + stages[stat];

        stage = min(MAX_STAT_STAGE, max(MIN_STAT_STAGE, stage));
        if (stage != gBattleMons[battler].statStages[stat])
            changed = TRUE;
        gBattleMons[battler].statStages[stat] = stage;
    }
    return changed;
}

static s32 SumStages(const s8 *stages)
{
    s32 sum = 0;
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
        sum += stages[stat];
    return sum;
}

void SetStatAnim(s32 sum)
{
    gBattleScripting.animArg1 = sum < 0 ? STAT_ANIM_MULTIPLE_MINUS1 : STAT_ANIM_MULTIPLE_PLUS1;
    gBattleScripting.animArg2 = 0;
}

void SetStatus(u32 battler, u32 status1)
{
    gBattleMons[battler].status1 = status1;
    BtlController_EmitSetMonData(battler, B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0,
                                 sizeof(gBattleMons[battler].status1), &gBattleMons[battler].status1);
    MarkBattlerForControllerExec(battler);
}

// ---------------------------------------------------------------- the boss itself

static bool32 Step_Aura(void)
{
    const struct BossCommon *data = gTmBoss.data;
    bool32 changed;

    if (IsTotem() && gTmBoss.partnerOut && IsPartnerAlive())
        AddStages(PartnerBattler(), gTmBoss.totem->partners[gTmBoss.partner].aura);
    changed = AddStages(BossBattler(), data->aura);
    SetStatAnim(SumStages(data->aura));
    gTmBossMessage = PickText(data->auraText, data->auraTextDE, BossText(BT_AURA));
    return changed || data->auraText != NULL;
}

static void OrderPartner(u32 order)
{
    if (order == BOSS_NEXT_PARTNER)
    {
        u32 partner = PickPartner();

        if (partner != 0xFF)
            gTmBoss.orderedPartner = partner + 1;
    }
    else if (order != 0 && order <= CountPartners())
    {
        gTmBoss.orderedPartner = order;
    }
}

static bool32 Step_Begin(void)
{
    const struct BossAction *action = gTmBoss.action;
    u32 boss = BossBattler();

    gTmBossMessage = PickText(action->message, action->messageDE, gTmBoss.actionText);
    if (action->music != 0 && action->music != gTmBoss.music)
    {
        gTmBoss.music = action->music;
        PlayBGM(action->music);
    }
    if (IsTotem())
        OrderPartner(action->callPartner);
    if (action->cureStatus && gBattleMons[boss].status1 != 0)
        SetStatus(boss, 0);
    return PickAnim(action->anim, gTmBoss.actionAnim);
}

static bool32 Step_Species(void)
{
    u16 species = gTmBoss.action->species;
    u32 boss = BossBattler();
    struct Pokemon *mon = BossMon();

    if (species == SPECIES_NONE || species >= NUM_SPECIES || species == gBattleMons[boss].species)
        return FALSE;
    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[boss].species);
    PREPARE_SPECIES_BUFFER(gBattleTextBuff2, species);
    if (GetBattlerPartyState(boss)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(boss)->changedSpecies = gBattleMons[boss].species;
    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(species));
    gBattleMons[boss].species = species;
    RecalcBattlerStats(boss, mon, FALSE);
    gTmBossMessage = BossText(BT_SPECIES);
    return TRUE;
}

static bool32 Step_Heal(void)
{
    u32 boss = BossBattler();
    u32 heal = gBattleMons[boss].maxHP * gTmBoss.action->healPercent / 100;

    heal = min(heal, gBattleMons[boss].maxHP - gBattleMons[boss].hp);
    if (heal == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[boss] = -(s32)heal;
    return TRUE;
}

static bool32 Step_Item(void)
{
    u16 item = gTmBoss.action->heldItem;
    u32 boss = BossBattler();

    if (item == ITEM_NONE || item == gBattleMons[boss].item)
        return FALSE;
    gBattleMons[boss].item = item;
    SetMonData(BossMon(), MON_DATA_HELD_ITEM, &item);
    gLastUsedItem = item;
    gTmBossMessage = BossText(BT_ITEM);
    return TRUE;
}

static bool32 Step_Mega(void)
{
    u32 boss = BossBattler();

    // a Terastallized or Dynamaxed boss cannot Mega Evolve
    if (!gTmBoss.action->megaEvolve || GetActiveGimmick(boss) != GIMMICK_NONE)
        return FALSE;
    gLastUsedItem = gBattleMons[boss].item;
    SetActiveGimmick(boss, GIMMICK_MEGA);
    if (!TryBattleFormChange(boss, FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, GetBattlerAbility(boss)))
    {
        SetActiveGimmick(boss, GIMMICK_NONE);
        return FALSE;
    }
    SetGimmickAsActivated(boss, GIMMICK_MEGA);
    gTmBossMessage = BossText(BT_MEGA);
    return TRUE;
}

static bool32 Step_Ability(void)
{
    u32 ability = gTmBoss.action->ability;
    u32 boss = BossBattler();

    if (ability == ABILITY_NONE || gBattleMons[boss].ability == ability)
        return FALSE;
    gBattleMons[boss].ability = ability;
    PREPARE_ABILITY_BUFFER(gBattleTextBuff1, ability);
    gTmBossMessage = BossText(BT_ABILITY);
    return TRUE;
}

static bool32 Step_Stats(void)
{
    const struct BossAction *action = gTmBoss.action;
    u32 stat, boss = BossBattler();
    bool32 recovered = FALSE;
    s32 sum = SumStages(action->stats);

    for (stat = STAT_ATK; action->clearDrops && stat < NUM_BATTLE_STATS; stat++)
    {
        if (gBattleMons[boss].statStages[stat] < DEFAULT_STAT_STAGE)
        {
            gBattleMons[boss].statStages[stat] = DEFAULT_STAT_STAGE;
            recovered = TRUE;
        }
    }
    SetStatAnim(sum);
    if (AddStages(boss, action->stats))
        gTmBossMessage = BossText(sum < 0 ? BT_STATS_DOWN : BT_STATS);
    else if (recovered)
        gTmBossMessage = BossText(BT_RECOVER);
    else
        return FALSE;
    return TRUE;
}

static bool32 Step_Moves(void)
{
    u32 i, boss = BossBattler();
    bool32 changed = FALSE;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gTmBoss.action->moves[i];
        u8 pp;

        if (move == MOVE_NONE)
            continue;
        pp = GetMovePP(move);
        gBattleMons[boss].moves[i] = move;
        gBattleMons[boss].pp[i] = pp;
        SetMonData(BossMon(), MON_DATA_MOVE1 + i, &move);
        SetMonData(BossMon(), MON_DATA_PP1 + i, &pp);
        changed = TRUE;
    }
    gTmBossMessage = BossText(BT_MOVES);
    return changed;
}

static bool32 Step_Shield(void)
{
    u32 shield = gTmBoss.action->shield;

    if (shield == 0 || (shield == BOSS_SHIELD_OFF && gTmBoss.shield == 0))
        return FALSE;
    gTmBoss.shieldBroken = FALSE;
    gTmBoss.shield = shield == BOSS_SHIELD_OFF ? 0 : min(shield, 90);
    gTmBoss.shieldHits = shield == BOSS_SHIELD_OFF ? 0 : gTmBoss.action->shieldHits;
    gTmBoss.shieldMaxHits = gTmBoss.shieldHits;
    gTmBossMessage = BossText(shield == BOSS_SHIELD_OFF ? BT_SHATTER : BT_SHIELD);
    RedrawBossHpBar();
    return TRUE;
}

static bool32 Step_ShieldAnim(void)
{
    if (gTmBoss.shield != 0)
        return PickAnim(gTmBoss.data->anims.shield, IsTotem() ? B_ANIM_TM_TOTEM_SHIELD : B_ANIM_TM_RAID_SHIELD);
    return PickAnim(gTmBoss.data->anims.shatter, IsTotem() ? B_ANIM_TM_TOTEM_SHATTER : B_ANIM_TM_RAID_SHATTER);
}

// ---------------------------------------------------------------- the field

// These three are also used by src/tourmaline/trainer_extras.c. turns 0: until something else changes it
bool32 SetBossWeather(u32 battler, u32 weather, u32 turns)
{
    if (weather == BOSS_WEATHER_KEEP || weather >= ARRAY_COUNT(sWeather))
        return FALSE;
    // the ability only decides which animation and text the engine picks
    if (TryChangeBattleWeather(battler, sWeather[weather].id, ABILITY_DRIZZLE) != WEATHER_FAILURE_SUCCESS)
        return FALSE;
    gBattleStruct->weatherDuration = turns;
    gBattleStruct->weatherDurationTotal = turns;
    gTmBossMessage = PickPair(sWeather[weather].text);
    return TRUE;
}

static bool32 Step_Weather(void)
{
    return SetBossWeather(BossBattler(), gTmBoss.action->weather, gTmBoss.action->weatherTurns);
}

bool32 SetBossTerrain(u32 battler, u32 terrain, u32 turns)
{
    if (terrain == BOSS_TERRAIN_KEEP || terrain >= ARRAY_COUNT(sTerrain)
     || !TryChangeBattleTerrain(battler, sTerrain[terrain].id))
        return FALSE;
    gFieldTimers.terrainTimer = turns;
    gFieldTimers.terrainTimerTotal = turns;
    gTmBossMessage = PickPair(sTerrain[terrain].text);
    return TRUE;
}

static bool32 Step_Terrain(void)
{
    return SetBossTerrain(BossBattler(), gTmBoss.action->terrain, gTmBoss.action->terrainTurns);
}

// (a timer of 0 never runs out)
bool32 SetBossRoom(u32 room, u32 turns)
{
    u32 status;

    switch (room)
    {
    case BOSS_ROOM_TRICK:
        status = STATUS_FIELD_TRICK_ROOM;
        gBattleScripting.animArg1 = B_ANIM_TRICK_ROOM;
        break;
    case BOSS_ROOM_WONDER:
        status = STATUS_FIELD_WONDER_ROOM;
        gBattleScripting.animArg1 = B_ANIM_WONDER_ROOM;
        break;
    case BOSS_ROOM_MAGIC:
        status = STATUS_FIELD_MAGIC_ROOM;
        gBattleScripting.animArg1 = B_ANIM_MAGIC_ROOM;
        break;
    default:
        return FALSE;
    }
    if (gFieldStatuses & status)
        return FALSE;
    gFieldStatuses |= status;
    if (room == BOSS_ROOM_TRICK)
        gFieldTimers.trickRoomTimer = turns;
    else if (room == BOSS_ROOM_WONDER)
        gFieldTimers.wonderRoomTimer = turns;
    else
        gFieldTimers.magicRoomTimer = turns;
    gTmBossMessage = PickPair(sText_Room[room]);
    return TRUE;
}

static bool32 Step_Room(void)
{
    return SetBossRoom(gTmBoss.action->room, gTmBoss.action->roomTurns);
}

// ---------------------------------------------------------------- the player's Pokémon

static u32 GetPlayerDamage(u32 target)
{
    const struct BossAction *action = gTmBoss.action;
    u32 damage = gBattleMons[target].maxHP * action->playerDamage / 100;

    if (action->playerDamage == 0 || GetBattlerAbility(target) == ABILITY_MAGIC_GUARD)
        return 0;
    damage = max(1, damage);
    return action->playerDeadly ? damage : min(damage, gBattleMons[target].hp - 1u);
}

static u32 GetPlayerHeal(u32 target)
{
    u32 heal = gBattleMons[target].maxHP * gTmBoss.action->playerHeal / 100;

    return min(heal, gBattleMons[target].maxHP - gBattleMons[target].hp);
}

static bool32 CanGetStatus(u32 target)
{
    u32 boss = BossBattler();
    u32 abilityBoss = GetBattlerAbility(boss);
    u32 abilityTarget = GetBattlerAbility(target);

    if (!IsBattlerAlive(target) || (gBattleMons[target].status1 & STATUS1_ANY))
        return FALSE;
    switch (gTmBoss.action->playerStatus)
    {
    case BOSS_STATUS_POISON:
    case BOSS_STATUS_TOXIC:
        return CanBePoisoned(boss, target, abilityBoss, abilityTarget);
    case BOSS_STATUS_BURN:
        return CanBeBurned(boss, target, abilityTarget);
    case BOSS_STATUS_PARALYSIS:
        return CanBeParalyzed(boss, target, abilityTarget);
    case BOSS_STATUS_SLEEP:
        return CanBeSlept(boss, target, abilityTarget, NOT_BLOCKED_BY_SLEEP_CLAUSE);
    case BOSS_STATUS_FREEZE:
    case BOSS_STATUS_FROSTBITE:
        return CanBeFrozen(boss, target, abilityTarget);
    }
    return FALSE;
}

static bool32 HasPlayerBoosts(u32 target)
{
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (gBattleMons[target].statStages[stat] > DEFAULT_STAT_STAGE)
            return TRUE;
    }
    return FALSE;
}

static bool32 ChangesPlayerStats(void)
{
    u32 stat;

    for (stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
    {
        if (gTmBoss.action->playerStats[stat] != 0)
            return TRUE;
    }
    return FALSE;
}

// what the action does to it is bad (its animation is an attack)
static bool32 IsHarmful(u32 target)
{
    const struct BossAction *action = gTmBoss.action;

    return GetPlayerDamage(target) != 0 || CanGetStatus(target) || SumStages(action->playerStats) < 0
        || (action->clearPlayerBoosts && HasPlayerBoosts(target));
}

// picks the next of the player's Pokémon the action does something to
static bool32 Step_PlayerHit(void)
{
    const struct BossAction *action = gTmBoss.action;

    while (gTmBoss.target < gBattlersCount)
    {
        u32 target = gTmBoss.target++;

        if (!IsOnPlayerSide(target) || !IsBattlerAlive(target))
            continue;
        if (!IsHarmful(target) && !ChangesPlayerStats() && GetPlayerHeal(target) == 0
         && !(action->playerCure && gBattleMons[target].status1 != 0))
            continue;
        gBattlerTarget = target;
        PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, target, gBattlerPartyIndexes[target]);
        return TRUE;
    }
    return FALSE;
}

static bool32 Step_PlayerDamage(void)
{
    u32 damage = GetPlayerDamage(gBattlerTarget);

    if (damage == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[gBattlerTarget] = damage;
    gTmBossMessage = BossText(BT_PLAYER_DAMAGE);
    return TRUE;
}

static bool32 Step_PlayerHeal(void)
{
    u32 heal = IsBattlerAlive(gBattlerTarget) ? GetPlayerHeal(gBattlerTarget) : 0;

    if (heal == 0)
        return FALSE;
    gBattleStruct->passiveHpUpdate[gBattlerTarget] = -(s32)heal;
    gTmBossMessage = BossText(BT_PLAYER_HEAL);
    return TRUE;
}

static bool32 Step_PlayerCure(void)
{
    if (!gTmBoss.action->playerCure || !IsBattlerAlive(gBattlerTarget) || gBattleMons[gBattlerTarget].status1 == 0)
        return FALSE;
    SetStatus(gBattlerTarget, 0);
    gTmBossMessage = BossText(BT_PLAYER_CURE);
    return TRUE;
}

static bool32 Step_PlayerStatus(void)
{
    const struct BossAction *action = gTmBoss.action;

    if (!CanGetStatus(gBattlerTarget))
        return FALSE;
    if (action->playerStatusChance != 0 && (Random() % 100) >= action->playerStatusChance)
        return FALSE;
    SetStatus(gBattlerTarget, GetStatus1(action->playerStatus));
    gTmBossMessage = PickPair(sText_PlayerStatus[action->playerStatus]);
    return TRUE;
}

static bool32 Step_PlayerStats(void)
{
    const struct BossAction *action = gTmBoss.action;
    u32 stat, target = gBattlerTarget;
    bool32 cleared = action->clearPlayerBoosts && HasPlayerBoosts(target);
    s32 sum = SumStages(action->playerStats);

    if (!IsBattlerAlive(target))
        return FALSE;
    for (stat = STAT_ATK; cleared && stat < NUM_BATTLE_STATS; stat++)
        gBattleMons[target].statStages[stat] = min(gBattleMons[target].statStages[stat], DEFAULT_STAT_STAGE);
    if (AddStages(target, action->playerStats))
        gTmBossMessage = BossText(sum < 0 ? BT_PLAYER_DOWN : BT_PLAYER_UP);
    else if (cleared)
        gTmBossMessage = BossText(BT_PLAYER_CLEAR);
    else
        return FALSE;
    SetStatAnim(sum == 0 ? -1 : sum);
    return TRUE;
}

// ---------------------------------------------------------------- the steps

static bool32 Step_End(void)
{
    gBattleScripting.battler = gTmBoss.savedBattler;
    gBattlerAttacker = gTmBoss.savedAttacker;
    gBattlerTarget = gTmBoss.savedTarget;
    gTmBossMessage = NULL;
    gTmBoss.helping = FALSE;
    if (gTmBoss.chargeState == CHARGE_BLASTING)
        gTmBoss.chargeState = CHARGE_NONE;
    RedrawBossHpBar();
    return TRUE;
}

static bool32 RunStep(u32 step)
{
    const struct BossCommon *data = gTmBoss.data;
    bool32 totem = IsTotem();

    if (step == BOSS_STEP_END)
        return Step_End();
    if (step >= BOSS_STEP_CALL)
        return totem && RunTotemStep(step);

    gBattleScripting.battler = BossBattler();
    switch (step)
    {
    case BOSS_STEP_OPEN:
        return PickAnim(data->anims.awaken, totem ? B_ANIM_TM_TOTEM_AWAKEN : B_ANIM_TM_RAID_AWAKEN);
    case BOSS_STEP_AURA:
        return Step_Aura();
    case BOSS_STEP_HAS_OPENING:
        return HasAction(&data->opening);
    case BOSS_STEP_BEGIN:
        return Step_Begin();
    case BOSS_STEP_SPECIES:
        return Step_Species();
    case BOSS_STEP_HEAL:
        return Step_Heal();
    case BOSS_STEP_ITEM:
        return Step_Item();
    case BOSS_STEP_MEGA:
        return Step_Mega();
    case BOSS_STEP_MEGA_DONE:
        gTmBossMessage = BossText(BT_MEGA_DONE);
        return TRUE;
    case BOSS_STEP_ABILITY:
        return Step_Ability();
    case BOSS_STEP_STATS:
        return Step_Stats();
    case BOSS_STEP_MOVES:
        return Step_Moves();
    case BOSS_STEP_SHIELD:
        return Step_Shield();
    case BOSS_STEP_SHIELD_ANIM:
        return Step_ShieldAnim();
    case BOSS_STEP_WEATHER:
        return Step_Weather();
    case BOSS_STEP_TERRAIN:
        return Step_Terrain();
    case BOSS_STEP_ROOM:
        return Step_Room();
    case BOSS_STEP_PLAYER_HIT:
        return Step_PlayerHit();
    case BOSS_STEP_PLAYER_ANIM:
        return IsHarmful(gBattlerTarget)
            && PickAnim(data->anims.playerHit, totem ? B_ANIM_TM_TOTEM_PULSE : B_ANIM_TM_RAID_AURA);
    case BOSS_STEP_PLAYER_DAMAGE:
        return Step_PlayerDamage();
    case BOSS_STEP_PLAYER_HEAL:
        return Step_PlayerHeal();
    case BOSS_STEP_PLAYER_CURE:
        return Step_PlayerCure();
    case BOSS_STEP_PLAYER_STATUS:
        return Step_PlayerStatus();
    case BOSS_STEP_PLAYER_STATS:
        return Step_PlayerStats();
    case BOSS_STEP_VICTORY:
        gTmBossMessage = PickText(data->victoryText, data->victoryTextDE, BossText(BT_VICTORY));
        return TRUE;
    case BOSS_STEP_VICTORY_ANIM:
        return PickAnim(data->anims.victory, totem ? B_ANIM_TM_TOTEM_VICTORY : B_ANIM_TM_RAID_VICTORY);
    case BOSS_STEP_LEAVE:
        if (gTmBoss.leaveByFaints)
            gTmBossMessage = BossText(BT_FAINTS_UP);
        else
            gTmBossMessage = PickText(data->turnLimitText, data->turnLimitTextDE, BossText(BT_TIME_UP));
        gBattleOutcome = B_OUTCOME_MON_TELEPORTED;
        return TRUE;
    default:
        return !totem && RunRaidStep(step);
    }
}

// bossstep: .byte opcode, .4byte function, .byte step, .4byte where to go if there is nothing to do
void BS_TourmalineBossStep(void)
{
    if (RunStep(gBattlescriptCurrInstr[5]))
        gBattlescriptCurrInstr += 10;
    else
        gBattlescriptCurrInstr = T2_READ_PTR(gBattlescriptCurrInstr + 6);
}
