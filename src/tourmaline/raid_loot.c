#include "boss_internal.h"
#include "battle_setup.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: the raids outside of the battle: the start, the loot, saving the win and the days
// until the boss is back. Where they stand: boss_place.c

#include "../data/tourmaline/raids.h"

STATIC_ASSERT(RAID_COUNT <= TOURMALINE_MAX_RAIDS, TooManyRaids);

TEXT2(sText_Won,     "Amazing! You conquered the raid!", "Wahnsinn! Du hast den Raid\ngemeistert!");
TEXT2(sText_First,   "\pFor your first win:", "\pFür deinen ersten Sieg:");
TEXT2(sText_Fast,    "\pA quick win: bonus loot!", "\pSchneller Sieg: Bonus-Beute!");
TEXT2(sText_NoFaint, "\pNone of your Pokémon fainted:\nbonus loot!", "\pKeins deiner Pokémon wurde besiegt:\nBonus-Beute!");
TEXT2(sText_Drops,   "\pThe boss left something behind:", "\pDer Boss hat etwas zurückgelassen:");
TEXT2(sText_NoRoom,  "\pThere is no room for your rewards.\nMake room and try again!", "\pFür deine Belohnung ist kein Platz.\nMach Platz und versuch es noch mal!");

const struct RaidBoss *GetRaidData(u32 id)
{
    return &sRaids[id];
}

// ---------------------------------------------------------------- save data

bool32 Tourmaline_IsRaidWon(u32 id)
{
    Tourmaline_MoveOldTotemWin();
    return (gSaveBlock1Ptr->tourmalineRaidBits[id / 8] >> (id % 8)) & 1;
}

static void SetRaidWon(u32 id)
{
    gSaveBlock1Ptr->tourmalineRaidBits[id / 8] |= 1 << (id % 8);
}

// the days until the boss is back; they are in two parts, where older saves have nothing
static u8 *GetDaysPointer(u32 id)
{
    if (id < TOURMALINE_FIRST_RAID_DAYS)
        return &gSaveBlock1Ptr->tourmalineRaidDays[id];
    return &gSaveBlock1Ptr->tourmalineRaidDays2[id - TOURMALINE_FIRST_RAID_DAYS];
}

u32 Tourmaline_GetRaidDaysLeft(u32 id)
{
    return *GetDaysPointer(id);
}

// clock.c, when a new day begins
void Tourmaline_RaidsNewDay(u32 days)
{
    u32 id;

    for (id = 0; id < TOURMALINE_MAX_RAIDS; id++)
    {
        u8 *left = GetDaysPointer(id);

        *left = *left > days ? *left - days : 0;
    }
}

// ---------------------------------------------------------------- the battle

// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ScriptContext_Enable();
        return;
    }
    SetBossState(&sRaids[id], NULL, id);
    CreateBossMon();
    BattleSetup_StartScriptedWildBattle();
}

// ---------------------------------------------------------------- the loot

static bool32 WasFast(const struct RaidBoss *raid)
{
    return raid->bonusTurnRolls != 0 && raid->bonusTurns != 0 && gBattleResults.battleTurnCounter + 1u <= raid->bonusTurns;
}

static bool32 WasWithoutFaints(const struct RaidBoss *raid)
{
    return raid->bonusNoFaintRolls != 0 && gBattleResults.playerFaintCounter == 0;
}

static u32 GetRolls(const struct RaidBoss *raid)
{
    u32 rolls = raid->rolls;

    if (WasFast(raid))
        rolls += raid->bonusTurnRolls;
    if (WasWithoutFaints(raid))
        rolls += raid->bonusNoFaintRolls;
    return rolls;
}

static void AddDrop(struct SecretCodeReward *list, u32 item, u32 count)
{
    u32 i;

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        if (list[i].type == CODE_REWARD_ITEM && list[i].id == item)
        {
            list[i].amount += count;
            return;
        }
        if (list[i].type == CODE_REWARD_NONE)
        {
            list[i].type = CODE_REWARD_ITEM;
            list[i].id = item;
            list[i].amount = count;
            return;
        }
    }
}

static void RollDrops(struct SecretCodeReward *list, const struct RaidBoss *raid, u32 rolls)
{
    u32 i;

    memset(list, 0, sizeof(*list) * MAX_SECRET_CODE_REWARDS);
    if (raid->money != 0 && rolls != 0)
    {
        list[0].type = CODE_REWARD_MONEY;
        list[0].amount = raid->money * rolls;
    }
    while (rolls-- != 0)
    {
        for (i = 0; i < MAX_RAID_DROPS && raid->drops[i].item != ITEM_NONE; i++)
        {
            if (Random() % 100 < raid->drops[i].chance)
                AddDrop(list, raid->drops[i].item, max(1, raid->drops[i].count));
        }
    }
}

// TRUE if the raid just fought was won. Gives the loot; gStringVar4 tells about it.
bool8 Tourmaline_FinishRaid(void)
{
    struct SecretCodeReward drops[MAX_SECRET_CODE_REWARDS];
    const struct RaidBoss *raid = gTmBoss.raid;
    bool32 won = gTmBoss.finished && gTmBoss.won && raid != NULL;

    gTmBoss.finished = FALSE;
    gTmBoss.won = FALSE;
    if (!won)
        return FALSE;

    StringCopy(gStringVar4, PickText(raid->wonText, raid->wonTextDE, T2(sText_Won)));
    if (!Tourmaline_IsRaidWon(gTmBoss.id))
    {
        if (raid->rewards[0].type != CODE_REWARD_NONE)
        {
            if (!Tourmaline_HasRoomForRewards(raid->rewards))
            {
                StringAppend(gStringVar4, T2(sText_NoRoom));
                return TRUE;
            }
            StringAppend(gStringVar4, T2(sText_First));
            if (!Tourmaline_GiveRewards(raid->rewards, gStringVar4))
            {
                StringAppend(gStringVar4, T2(sText_NoRoom));
                return TRUE;
            }
        }
        SetRaidWon(gTmBoss.id);
    }
    RollDrops(drops, raid, GetRolls(raid));
    if (drops[0].type != CODE_REWARD_NONE)
    {
        if (!Tourmaline_HasRoomForRewards(drops))
        {
            StringAppend(gStringVar4, T2(sText_NoRoom));
            return TRUE;
        }
        if (WasFast(raid))
            StringAppend(gStringVar4, T2(sText_Fast));
        if (WasWithoutFaints(raid))
            StringAppend(gStringVar4, T2(sText_NoFaint));
        StringAppend(gStringVar4, T2(sText_Drops));
        Tourmaline_GiveRewards(drops, gStringVar4);
    }
    // only now it is gone: without room for the loot it stays
    if (raid->respawnDays != RAID_NEVER_AGAIN)
        *GetDaysPointer(gTmBoss.id) = raid->respawnDays;
    return TRUE;
}

// ---------------------------------------------------------------- tests

#if TESTING
void Tourmaline_TestStartRaid(u32 id)
{
    SetBossState(&sRaids[id], NULL, id);
}

void Tourmaline_TestStartRaidData(const struct RaidBoss *raid)
{
    SetBossState(raid, NULL, 0);
}

void Tourmaline_TestCreateRaid(u32 id)
{
    SetBossState(&sRaids[id], NULL, id);
    CreateBossMon();
}

const struct RaidBoss *Tourmaline_TestGetRaid(u32 id)
{
    return &sRaids[id];
}

void Tourmaline_TestFinishRaid(u32 id, bool32 won, u32 turns, u32 faints)
{
    SetBossState(&sRaids[id], NULL, id);
    gTmBoss.active = FALSE;
    gTmBoss.finished = TRUE;
    gTmBoss.won = won;
    gBattleResults.battleTurnCounter = turns - 1;
    gBattleResults.playerFaintCounter = faints;
}

u32 Tourmaline_TestGetRaidRolls(void)
{
    return GetRolls(gTmBoss.raid);
}
#endif
