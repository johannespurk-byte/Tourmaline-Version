#include "boss_internal.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_interface.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "test_runner.h"
#include "util.h"
#include "tourmaline_difficulty.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "boss_texts.h"

// Tourmaline: the heart of the raid and totem battles: whatever both have in common.
// include/tourmaline_boss.h has a map of all files.

EWRAM_DATA struct BossState gTmBoss = {0};
EWRAM_DATA const u8 *gTmBossMessage = NULL;
static EWRAM_DATA u8 sIntro[240] = {0};

// ---------------------------------------------------------------- helpers

bool32 IsRaid(void)
{
    return gTmBoss.raid != NULL;
}

bool32 IsTotem(void)
{
    return gTmBoss.totem != NULL;
}

static u32 ByKind(u32 raid, u32 totem)
{
    return IsTotem() ? totem : raid;
}

u32 BossBattler(void)
{
    return GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
}

struct Pokemon *BossMon(void)
{
    return &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[BossBattler()]];
}

const u8 *PickText(const u8 *en, const u8 *de, const u8 *fallback)
{
    if (de != NULL && Tourmaline_IsGerman())
        return de;
    return en != NULL ? en : fallback;
}

const u8 *BossText(u32 text)
{
    const u8 *const *t = sTexts[ByKind(KIND_RAID, KIND_TOTEM)][text];

    return TM_TEXT(t[0], t[1]);
}

void SaveBattlers(void)
{
    gTmBoss.savedBattler = gBattleScripting.battler;
    gTmBoss.savedAttacker = gBattlerAttacker;
    gTmBoss.savedTarget = gBattlerTarget;
}

// text: BT_*, shown if the action has none of its own; ownAnim: from .anims; anim: the normal one
void StartAction(const struct BossAction *action, u32 text, u32 ownAnim, u32 anim)
{
    gTmBoss.action = action;
    gTmBoss.actionText = BossText(text);
    gTmBoss.actionAnim = ownAnim != 0 ? ownAnim : anim;
    gTmBoss.inOpening = FALSE;
    gTmBoss.target = 0;
    SaveBattlers();
}

bool32 IsBossBelowHp(u32 percent)
{
    u32 boss = BossBattler();

    return gBattleMons[boss].hp * 100 <= gBattleMons[boss].maxHP * percent;
}

// the marks and the shield on the HP bar
void RedrawBossHpBar(void)
{
    if (gTmBoss.active && IsBattlerAlive(BossBattler()))
        UpdateHealthboxAttribute(gHealthboxSpriteIds[BossBattler()], BossMon(), HEALTHBOX_HEALTH_BAR);
}

// ---------------------------------------------------------------- the start and the end

void SetBossState(const struct RaidBoss *raid, const struct TotemBattle *totem, u32 id)
{
    memset(&gTmBoss, 0, sizeof(gTmBoss));
    gTmBossMessage = NULL;
    gTmBoss.raid = raid;
    gTmBoss.totem = totem;
    gTmBoss.data = raid != NULL ? (const struct BossCommon *)raid : (const struct BossCommon *)totem;
    gTmBoss.id = id;
    gTmBoss.active = TRUE;
    gTmBoss.opening = TRUE;
    gTmBoss.hpPercent = gTmBoss.data->hpPercent;
    gTmBoss.damageCap = gTmBoss.data->damageCap;
    if (raid != NULL)
        InitRaid();
    if (gTmBoss.hpPercent == 0)
        gTmBoss.hpPercent = 100;
}

void CreateMonFromData(struct Pokemon *mon, const struct BossMonData *data, s32 level)
{
    struct PokemonTemplate template = {0};
    u32 i;

    template.species = data->species;
    template.level = min(MAX_LEVEL, max(1, level));
    template.heldItem = data->heldItem;
    template.nature = data->nature;
    template.abilityNum = data->abilityNum;
    template.isShiny = data->shiny;
    template.gender = MON_GENDER_RANDOM;
    template.origin = STATIC_WILDMON_ORIGIN;
    template.doNotUseDefaultAbility = TRUE;
    template.ignoreTotalEvCheck = TRUE;
    template.doNotUseDefaultShinyness = TRUE;
    for (i = 0; i < NUM_STATS; i++)
    {
        template.ivs[i] = data->ivs[i];
        template.evs[i] = data->evs[i];
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        template.moves[i] = data->moves[0] == MOVE_NONE ? MOVE_DEFAULT : data->moves[i];

    ZeroMonData(mon);
    CreateMonFromTemplate(mon, &template);

    if (data->hpPercent != 0 && data->hpPercent != 100)
    {
        u32 hp = GetMonData(mon, MON_DATA_MAX_HP) * data->hpPercent / 100;

        hp = min(0xFFFF, max(1, hp));
        SetMonData(mon, MON_DATA_MAX_HP, &hp);
        SetMonData(mon, MON_DATA_HP, &hp);
    }
}

// after SetBossState
void CreateBossMon(void)
{
    static const u8 sIvsByStars[MAX_RAID_STARS + 1] = { 0, 5, 10, 15, 20, 25, 31, 31 };
    static const s8 sLevelsByStars[MAX_RAID_STARS + 1] = { 0, -2, 0, 0, 1, 2, 3, 4 };
    const struct BossCommon *boss = gTmBoss.data;
    struct BossMonData data;
    u8 ivs[NUM_STATS];
    s32 level = boss->level, party = Tourmaline_GetPlayerMaxLevel();
    u32 i, sum = 0;

    data.species = boss->species;
    data.heldItem = boss->heldItem;
    data.nature = boss->nature;
    data.abilityNum = boss->abilityNum;
    data.shiny = boss->shiny;
    data.ivs = boss->ivs;
    data.evs = boss->evs;
    data.moves = boss->moves;
    data.hpPercent = gTmBoss.hpPercent;

    if (party != 0 && (boss->levelMode == BOSS_LEVEL_PARTY || (boss->levelMode == BOSS_LEVEL_AT_LEAST && party > level)))
        level = party;
    if (IsRaid())
    {
        u32 stars = GetRaidStars(gTmBoss.raid);

        for (i = 0; i < NUM_STATS; i++)
        {
            sum += boss->ivs[i];
            ivs[i] = sIvsByStars[stars];
        }
        if (sum == 0)
            data.ivs = ivs;
        if (boss->levelMode == BOSS_LEVEL_PARTY && boss->levelOffset == 0)
            level += sLevelsByStars[stars];
    }
    ZeroEnemyPartyMons();
    CreateMonFromData(&gParties[B_TRAINER_OPPONENT_A][0], &data, level + boss->levelOffset);
}

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnBossBattleEnd(void)
{
    if (!gTmBoss.active)
        return;
    gTmBoss.active = FALSE;
    gTmBoss.arriving = FALSE;
    gTmBoss.catching = FALSE;
    gTmBoss.finished = TRUE;
    gTmBoss.won = (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT);
}

// ---------------------------------------------------------------- rules

bool32 Tourmaline_IsBossActive(void)
{
    return gTmBoss.active;
}

bool32 Tourmaline_IsRaidActive(void)
{
    return gTmBoss.active && IsRaid();
}

bool32 Tourmaline_IsTotemActive(void)
{
    return gTmBoss.active && IsTotem();
}

// Totems: never. Raids: only if the raid says so.
bool32 Tourmaline_BossAllowsBag(void)
{
    return IsRaid() && gTmBoss.raid->allowBag;
}

bool32 Tourmaline_BossAllowsRun(void)
{
    return IsTotem() && gTmBoss.totem->allowRun;
}

bool32 Tourmaline_BossIsSmart(void)
{
    return gTmBoss.active && !gTmBoss.data->simpleAi;
}

static u32 GetPlayerGimmicks(void)
{
    u32 gimmicks = gTmBoss.data->playerGimmicks;

    if (gimmicks != 0)
        return gimmicks & BOSS_GIMMICK_ALL;
    if (IsRaid() && gTmBoss.raid->raidType == RAID_TYPE_TERA)
        return BOSS_GIMMICK_TERA;
    if (IsRaid() && gTmBoss.raid->raidType == RAID_TYPE_DYNAMAX)
        return BOSS_GIMMICK_DYNAMAX;
    return BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST;
}

static u32 GetGimmickBit(u32 gimmick)
{
    switch (gimmick)
    {
    case GIMMICK_MEGA:        return BOSS_GIMMICK_MEGA;
    case GIMMICK_Z_MOVE:      return BOSS_GIMMICK_Z;
    case GIMMICK_ULTRA_BURST: return BOSS_GIMMICK_ULTRA_BURST;
    case GIMMICK_DYNAMAX:     return BOSS_GIMMICK_DYNAMAX;
    case GIMMICK_TERA:        return BOSS_GIMMICK_TERA;
    }
    return 0;
}

bool32 Tourmaline_BossAllowsTeraAndDynamax(void)
{
    return gTmBoss.active && (IsRaid() || (GetPlayerGimmicks() & (BOSS_GIMMICK_DYNAMAX | BOSS_GIMMICK_TERA)));
}

// TRUE: the battler may not use this gimmick. The boss never uses one on its own.
bool32 Tourmaline_BossBlocksGimmick(u32 battler, u32 gimmick)
{
    if (!gTmBoss.active)
        return FALSE;
    return !IsOnPlayerSide(battler) || !(GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

// TRUE: the player gets this power without a Dynamax Band or a charged Tera Orb
bool32 Tourmaline_BossGrantsGimmick(u32 battler, u32 gimmick)
{
    return gTmBoss.active && IsOnPlayerSide(battler)
        && (gimmick == GIMMICK_DYNAMAX || gimmick == GIMMICK_TERA)
        && (GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

// ---------------------------------------------------------------- looks

u32 Tourmaline_GetBossEnvironment(void)
{
    static const u8 sTotemArenas[TOTEM_ARENA_COUNT] =
    {
        [TOTEM_ARENA_NIGHT]  = BATTLE_ENVIRONMENT_TOTEM_NIGHT,
        [TOTEM_ARENA_JUNGLE] = BATTLE_ENVIRONMENT_TOTEM_JUNGLE,
        [TOTEM_ARENA_FIRE]   = BATTLE_ENVIRONMENT_TOTEM_FIRE,
        [TOTEM_ARENA_SEA]    = BATTLE_ENVIRONMENT_TOTEM_SEA,
        [TOTEM_ARENA_STORM]  = BATTLE_ENVIRONMENT_TOTEM_STORM,
        [TOTEM_ARENA_ICE]    = BATTLE_ENVIRONMENT_TOTEM_ICE,
    };
    static const u8 sRaidArenas[RAID_ARENA_COUNT] =
    {
        [RAID_ARENA_DEN]     = BATTLE_ENVIRONMENT_RAID,
        [RAID_ARENA_MEGA]    = BATTLE_ENVIRONMENT_RAID_MEGA,
        [RAID_ARENA_TERA]    = BATTLE_ENVIRONMENT_RAID_TERA,
        [RAID_ARENA_DYNAMAX] = BATTLE_ENVIRONMENT_RAID_DYNAMAX,
        [RAID_ARENA_PRIMAL]  = BATTLE_ENVIRONMENT_RAID_PRIMAL,
    };
    static const u8 sTypeArenas[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = RAID_ARENA_DEN,
        [RAID_TYPE_MEGA]    = RAID_ARENA_MEGA,
        [RAID_TYPE_TERA]    = RAID_ARENA_TERA,
        [RAID_TYPE_DYNAMAX] = RAID_ARENA_DYNAMAX,
    };
    u32 arena = gTmBoss.data->arena;

    if (IsTotem())
        return (arena == TOTEM_ARENA_MAP || arena >= TOTEM_ARENA_COUNT) ? gBattleEnvironment : sTotemArenas[arena];
    if (arena == RAID_ARENA_TYPE)
        arena = sTypeArenas[gTmBoss.raid->raidType];
    return arena >= RAID_ARENA_MAP ? gBattleEnvironment : sRaidArenas[arena];
}

u16 Tourmaline_GetBossMusic(void)
{
    static const u16 sRaidMusic[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = MUS_TM_VS_RAID,
        [RAID_TYPE_MEGA]    = MUS_TM_VS_RAID_MEGA,
        [RAID_TYPE_TERA]    = MUS_TM_VS_RAID_TERA,
        [RAID_TYPE_DYNAMAX] = MUS_TM_VS_RAID_DYNAMAX,
    };

    if (gTmBoss.music != 0)
        return gTmBoss.music;
    if (gTmBoss.data->music != 0)
        return gTmBoss.data->music;
    return IsTotem() ? MUS_TM_VS_TOTEM : sRaidMusic[gTmBoss.raid->raidType];
}

u16 Tourmaline_GetBossAuraColor(void)
{
    static const u16 sRaidColors[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = RGB(31, 10, 22),
        [RAID_TYPE_MEGA]    = RGB(22, 9, 31),
        [RAID_TYPE_TERA]    = RGB(5, 25, 31),
        [RAID_TYPE_DYNAMAX] = RGB(31, 5, 12),
    };

    if (gTmBoss.data == NULL)
        return RGB(31, 22, 6);
    if (gTmBoss.data->auraColor != 0)
        return gTmBoss.data->auraColor;
    return IsTotem() ? RGB(31, 22, 6) : sRaidColors[gTmBoss.raid->raidType];
}

// battle_bg.c: the text box and the menus take on the colour of the aura
void Tourmaline_BossTintPalettes(u32 firstPalette, u32 numPalettes)
{
    if (!gTmBoss.active)
        return;
    BlendPalette(BG_PLTT_ID(firstPalette), numPalettes * 16, 5, Tourmaline_GetBossAuraColor());
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(firstPalette)], &gPlttBufferUnfaded[BG_PLTT_ID(firstPalette)],
              PLTT_SIZEOF(numPalettes * 16));
}

// battle_bg.c: a terrain colours the arena instead of replacing it
void Tourmaline_BossTintArena(u32 firstPalette, u32 numPalettes, u32 terrain)
{
    u32 color;

    switch (terrain)
    {
    case B_TERRAIN_GRASSY:   color = RGB(6, 27, 8);   break;
    case B_TERRAIN_ELECTRIC: color = RGB(31, 28, 6);  break;
    case B_TERRAIN_PSYCHIC:  color = RGB(25, 8, 31);  break;
    default:                 color = RGB(31, 19, 27); break;
    }
    BlendPalette(BG_PLTT_ID(firstPalette), numPalettes * 16, 5, color);
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(firstPalette)], &gPlttBufferUnfaded[BG_PLTT_ID(firstPalette)],
              PLTT_SIZEOF(numPalettes * 16));
}

static void SetTilePixel(u8 *tile, u32 x, u32 y, u32 color)
{
    u8 *b = &tile[y * 4 + x / 2];

    if (x & 1)
        *b = (*b & 0x0F) | (color << 4);
    else
        *b = (*b & 0xF0) | color;
}

// battle_interface.c: tile is one of the 6 tiles of the HP bar (48 pixels), 8x8 pixels at 4 bits
// each. Yellow marks show where the next turning points are. While its shield is up, a line lies
// on the bar: one piece for every hit that the shield still takes.
#define MARK_COLOR   12
#define SHIELD_COLOR 1
void Tourmaline_BossMarkHpBar(u32 battler, u32 tileId, u8 *tile)
{
    u32 i, x, y;

    if (!gTmBoss.active || gTmBoss.catching || battler != BossBattler())
        return;
    for (i = 0; i < gTmBoss.data->numStages; i++)
    {
        const struct BossStage *stage = &gTmBoss.data->stages[i];
        u32 px = stage->belowHp * 48 / 100;

        if (gTmBoss.stagesDone & (1 << i))
            continue;
        if (stage->lastStand)
            break; // what comes after it belongs to the next bar
        if (stage->belowHp == 0 || stage->belowHp >= 100 || px / 8 != tileId)
            continue;
        for (y = 1; y <= 6; y++)
            SetTilePixel(tile, px % 8, y, MARK_COLOR);
    }
    if (gTmBoss.shield == 0)
        return;
    for (x = 0; x < 8; x++)
    {
        u32 px = tileId * 8 + x;
        u32 hits = max(1, gTmBoss.shieldMaxHits);
        u32 piece = px * hits / 48;

        if (gTmBoss.shieldMaxHits != 0 && (piece >= gTmBoss.shieldHits || (px + 1) * hits / 48 != piece))
            continue;
        SetTilePixel(tile, x, 2, SHIELD_COLOR);
        SetTilePixel(tile, x, 3, SHIELD_COLOR);
    }
}

const u8 *Tourmaline_GetBossIntroMessage(void)
{
    u8 *end = sIntro;

    if (IsRaid())
    {
        const u8 *const (*t)[2] = sText_RaidBegins[gTmBoss.raid->raidType];

        end = StringCopy(end, TM_TEXT(t[0][0], t[0][1]));
        end = ConvertIntToDecimalStringN(end, GetRaidStars(gTmBoss.raid), STR_CONV_MODE_LEFT_ALIGN, 1);
        end = StringCopy(end, TM_TEXT(t[1][0], t[1][1]));
    }
    StringCopy(end, PickText(gTmBoss.data->intro, gTmBoss.data->introDE, BossText(BT_INTRO)));
    return sIntro;
}

const u8 *Tourmaline_GetBossBattleMessage(void)
{
    return gTmBossMessage != NULL ? gTmBossMessage : BossText(BT_PROTECT);
}

// ---------------------------------------------------------------- damage

// the turning point with .belowHp or .lastStand that comes next, or -1
static s32 GetNextHpStage(void)
{
    u32 i;

    for (i = 0; i < gTmBoss.data->numStages; i++)
    {
        if (!(gTmBoss.stagesDone & (1 << i)) && (gTmBoss.data->stages[i].belowHp != 0 || gTmBoss.data->stages[i].lastStand))
            return i;
    }
    return -1;
}

static void ShieldTakesHit(u32 battler)
{
    u32 hits = 1;

    // raids: a very effective hit counts twice
    if (IsRaid() && (gBattleStruct->moveResultFlags[battler] & MOVE_RESULT_HIGH_EFFECTIVENESS))
        hits = 2;
    if (gTmBoss.shieldHits > hits)
    {
        gTmBoss.shieldHits -= hits;
        return;
    }
    gTmBoss.shieldHits = 0;
    gTmBoss.shield = 0; // this hit still meets the shield, the next one does not
    gTmBoss.shieldBroken = TRUE;
}

// Called wherever the boss loses HP, for each hit first for the HP bar and then for the real HP.
// Shield, damage cap and the like take something off; turning points that are still to come keep
// it alive and start after the current move.
s32 Tourmaline_BossAdjustDamage(u32 battler, s32 damage, bool32 isMove)
{
    s32 hp, maxHp, next;

    if (!gTmBoss.active || gTmBoss.catching || damage <= 0 || battler != BossBattler())
        return damage;
    hp = gBattleMons[battler].hp;
    maxHp = gBattleMons[battler].maxHP;
    if (hp == 0)
        return damage;

    if (gTmBoss.counted && damage == gTmBoss.countedDamage && hp == gTmBoss.countedHp)
    {
        gTmBoss.counted = FALSE; // the second time for the same hit
        return damage;
    }

    if (gTmBoss.stunTurns != 0)
        damage = damage * 3 / 2;
    if (gTmBoss.shield != 0)
    {
        damage = damage * (100 - gTmBoss.shield) / 100;
        if (isMove && gTmBoss.shieldHits != 0)
            ShieldTakesHit(battler);
    }
    if (IsTotem())
        damage = TotemAdjustDamage(damage, isMove);
    if (gTmBoss.damageCap != 0)
        damage = min(damage, maxHp * gTmBoss.damageCap / 100);
    damage = max(1, damage);

    next = GetNextHpStage();
    if (next >= 0)
    {
        const struct BossStage *stage = &gTmBoss.data->stages[next];
        bool32 beaten = (damage >= hp);
        s32 floor = 1;

        if (stage->belowHp != 0 && (stage->holdAtHp || IsRaid()))
            floor = max(1, maxHp * stage->belowHp / 100);
        if (hp - damage < floor)
            damage = max(0, hp - floor);
        if ((stage->lastStand && beaten)
         || (stage->belowHp != 0 && (hp - damage) * 100 <= maxHp * stage->belowHp))
            gTmBoss.stagesPending |= 1 << next;
    }

    if (gTmBoss.chargeState == CHARGE_GATHERING)
    {
        s32 percent = gTmBoss.raid->charge.breakPercent;

        gTmBoss.chargeDamage += damage;
        if (gTmBoss.chargeDamage * 100 >= maxHp * (percent != 0 ? percent : 10))
            gTmBoss.chargeState = CHARGE_BROKEN;
    }
    gTmBoss.counted = TRUE;
    gTmBoss.countedDamage = damage;
    gTmBoss.countedHp = hp;
    return damage;
}

bool32 Tourmaline_BossIsImmune(u32 battler, u32 immunity)
{
    return gTmBoss.active && !gTmBoss.catching && battler == BossBattler() && (gTmBoss.data->immune & immunity);
}

// battle_util.c, RecalcBattlerStats: a Mega Evolution or another form must not take the raised HP away
void Tourmaline_BossKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp)
{
    if (!gTmBoss.active || gTmBoss.catching || battler != BossBattler() || gTmBoss.hpPercent == 100)
        return;
    SetMonData(mon, MON_DATA_MAX_HP, &maxHp);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// ---------------------------------------------------------------- what happens when

// battle_main.c, before the first turn: TRUE once
bool32 Tourmaline_BossOpeningPending(void)
{
    if (!gTmBoss.active || !gTmBoss.opening || !IsBattlerAlive(BossBattler()))
        return FALSE;
    gTmBoss.opening = FALSE;
    StartAction(&gTmBoss.data->opening, BT_OPENING, 0, BOSS_ANIM_NONE);
    gTmBoss.inOpening = TRUE;
    return TRUE;
}

// after a move and at the end of a turn, again and again. TRUE = a battle script was started
bool32 Tourmaline_BossStagePending(void)
{
    u32 i;

    if (!gTmBoss.active || gTmBoss.catching || gBattleOutcome != 0 || !IsBattlerAlive(BossBattler()))
        return FALSE;
    if (gTmBoss.shieldBroken)
    {
        gTmBoss.shieldBroken = FALSE;
        SaveBattlers();
        gBattleScripting.battler = BossBattler();
        gTmBossMessage = BossText(BT_SHATTER);
        BattleScriptCall(BattleScript_TourmalineBossShatter);
        return TRUE;
    }
    if (IsRaid() && RaidEventPending())
        return TRUE;
    if (IsTotem() && TotemEventPending())
        return TRUE;
    for (i = 0; i < gTmBoss.data->numStages; i++)
    {
        if (!(gTmBoss.stagesPending & (1 << i)))
            continue;
        gTmBoss.stagesPending &= ~(1 << i);
        if (gTmBoss.stagesDone & (1 << i))
            continue;
        gTmBoss.stagesDone |= 1 << i;
        gTmBoss.cracked = FALSE;
        if (IsRaid())
            RaidStageStarts();
        StartAction(&gTmBoss.data->stages[i].action, BT_STAGE, gTmBoss.data->anims.stage, ByKind(B_ANIM_TM_RAID_PHASE, B_ANIM_TM_TOTEM_STAGE));
        BattleScriptCall(BattleScript_TourmalineBossAction);
        return TRUE;
    }
    return FALSE;
}

static bool32 IsPulseDue(void)
{
    const struct BossPulse *pulse = &gTmBoss.data->pulse;
    u32 first = pulse->firstTurn != 0 ? pulse->firstTurn : pulse->everyTurns;

    if (pulse->everyTurns == 0 || gTmBoss.pulseTurn == gBattleTurnCounter || gBattleTurnCounter < first)
        return FALSE;
    if ((gBattleTurnCounter - first) % pulse->everyTurns != 0)
        return FALSE;
    if (pulse->onlyBelowHp != 0 && !IsBossBelowHp(pulse->onlyBelowHp))
        return FALSE;
    return !pulse->onlyWithPartner || IsPartnerAlive();
}

// battle_main.c, before the values of the turn are cleared (runs several times)
void Tourmaline_BossBeforeEndTurn(void)
{
    u32 battler;

    for (battler = 0; gTmBoss.active && battler < gBattlersCount; battler++)
    {
        if (gProtectStructs[battler].protected != PROTECT_NONE)
            gTmBoss.guarded |= 1u << battler;
    }
}

static bool32 BossEndTurn(void)
{
    const struct BossCommon *data = gTmBoss.data;
    s32 next;
    u32 i;

    if (!gTmBoss.active || gBattleOutcome != 0)
        return FALSE;
    if (IsTotem() && TotemEndTurnBegin())
        return TRUE;
    if (!IsBattlerAlive(BossBattler()))
        return FALSE;

    for (i = 0; i < data->numStages; i++)
    {
        const struct BossStage *stage = &data->stages[i];

        if ((stage->atTurn != 0 && gBattleTurnCounter >= stage->atTurn)
         || (stage->partnersDown != 0 && gTmBoss.partnersDown >= stage->partnersDown))
            gTmBoss.stagesPending |= (1 << i) & ~gTmBoss.stagesDone;
    }
    next = GetNextHpStage();
    if (next >= 0 && data->stages[next].belowHp != 0 && IsBossBelowHp(data->stages[next].belowHp))
        gTmBoss.stagesPending |= 1 << next;
    if (Tourmaline_BossStagePending())
        return TRUE;

    if (IsRaid() && RaidEndTurn())
        return TRUE;
    if (data->turnLimit != 0 && gBattleTurnCounter >= data->turnLimit)
    {
        SaveBattlers();
        BattleScriptCall(BattleScript_TourmalineBossLeaves);
        return TRUE;
    }
    if (IsPulseDue())
    {
        gTmBoss.pulseTurn = gBattleTurnCounter;
        if (!gTmBoss.skipPulse)
        {
            StartAction(&data->pulse.action, BT_PULSE, data->anims.pulse, ByKind(B_ANIM_TM_RAID_PULSE, B_ANIM_TM_TOTEM_WAVE));
            BattleScriptCall(BattleScript_TourmalineBossAction);
            return TRUE;
        }
        gTmBoss.skipPulse = FALSE; // the aura was cracked: this pulse fails
    }
    gTmBoss.guarded = 0;
    if (IsRaid())
        return RaidStartsCharge();
    return TotemCalls();
}

// battle_end_turn.c: at the end of every turn, again and again until it returns FALSE.
// TRUE = a battle script was started
bool32 Tourmaline_BossEndTurn(void)
{
    gTmBoss.inEndTurn = TRUE;
    if (BossEndTurn())
        return TRUE;
    gTmBoss.inEndTurn = FALSE;
    return FALSE;
}

// battle_script_commands.c, when a Pokémon faints: TRUE once, for the boss
bool32 Tourmaline_BossVictoryPending(u32 battler)
{
    if (!gTmBoss.active || gTmBoss.victoryShown || battler != BossBattler())
        return FALSE;
    gTmBoss.victoryShown = TRUE;
    SaveBattlers();
    return TRUE;
}

// ---------------------------------------------------------------- catching it

bool32 Tourmaline_BossVictoryCatch(void)
{
    return gTmBoss.active && gTmBoss.data->catchMode != BOSS_CATCH_NONE
        && (gTmBoss.catching || gBattleMons[BossBattler()].hp == 0);
}

bool32 Tourmaline_BossVictoryCatchGuaranteed(void)
{
    return Tourmaline_BossVictoryCatch() && gTmBoss.data->catchMode == BOSS_CATCH_GUARANTEED;
}

// It has been beaten and may be caught: a partner flees, and from now on it has its normal HP again.
void Tourmaline_BossPrepareCatch(u32 battler)
{
    u32 partner = PartnerBattler();

    if (!gTmBoss.active || battler != BossBattler())
        return;
    gTmBoss.catching = TRUE;
    if (!IsPartnerAlive())
        return;
    gAbsentBattlerFlags |= 1u << partner;
    gBattleStruct->battlerState[partner].notOnField = TRUE;
    gBattleMons[partner].hp = 0;
    SetMonData(GetBattlerMon(partner), MON_DATA_HP, &gBattleMons[partner].hp);
    SetHealthboxSpriteInvisible(gHealthboxSpriteIds[partner]);
    gSprites[gBattlerSpriteIds[partner]].invisible = TRUE;
}

bool32 Tourmaline_BossCatching(void)
{
    return gTmBoss.active && gTmBoss.catching;
}

// ---------------------------------------------------------------- tests

#if TESTING
void Tourmaline_TestEndBoss(void)
{
    memset(&gTmBoss, 0, sizeof(gTmBoss));
    gTmBossMessage = NULL;
}

u32 Tourmaline_TestGetStagesDone(void)
{
    u32 i, n = 0;

    for (i = 0; i < MAX_BOSS_STAGES; i++)
        n += (gTmBoss.stagesDone >> i) & 1;
    return n;
}

u32 Tourmaline_TestGetShield(void)
{
    return gTmBoss.shield;
}

u32 Tourmaline_TestGetShieldHits(void)
{
    return gTmBoss.shieldHits;
}
#endif
