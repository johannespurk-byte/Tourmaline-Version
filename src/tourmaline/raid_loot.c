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
#include "constants/characters.h"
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
TEXT2(sText_NoRoom,  "There is no room for your rewards.\nMake room and try again!", "Für deine Belohnung ist kein Platz.\nMach Platz und versuch es noch mal!");
static const u8 sText_Paragraph[] = _("\p");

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

void EmptyRaidDays(u32 id) // a nest: it is full again
{
    *GetDaysPointer(id) = 0;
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

EWRAM_DATA struct RaidChoice gTmRaidChoice = {0};

// after SetBossState: what was picked on the screen before the raid
static void UseChoice(void)
{
    if (!gTmRaidChoice.used)
        return;
    gTmBoss.tier = gTmBoss.raid->noTiers ? 0 : min(gTmRaidChoice.tier, RAID_TIER_COUNT - 1);
    gTmBoss.helper = gTmBoss.raid->noHelpers ? 0 : gTmRaidChoice.helper;
    gTmBoss.alone = !gTmBoss.raid->noHelpers && gTmBoss.helper == RAID_HELPER_NONE;
    gTmBoss.ally = (gTmBoss.helper != RAID_HELPER_NONE);
    gTmBoss.hpPercent = gTmBoss.hpPercent * (100 + RAID_TIER_HP * gTmBoss.tier + RAID_ALLY_HP * gTmBoss.ally) / 100;
    gTmRaidChoice.used = FALSE;
}

static void SaveRecord(u32 id)
{
    typeof(gSaveBlock3Ptr->tourmalineRaidRecords[0]) *record = &gSaveBlock3Ptr->tourmalineRaidRecords[id];
    u32 turns = min(63, gBattleResults.battleTurnCounter + 1u);

    if (IsRaidNest(id))
        record->wins = (record->wins + 1) % 256; // the next Pokémon depends on it: raid_nests.c
    else if (record->wins < 255)
        record->wins++;
    if (record->bestTurns == 0 || turns < record->bestTurns)
        record->bestTurns = turns;
    if (gTmBoss.tier > record->tier)
        record->tier = gTmBoss.tier;
}

// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= RAID_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ContinueScriptLater();
        return;
    }
    SetBossState(GetRaidForBattle(id), NULL, id);
    UseChoice();
    CreateBossMon();
    if (RaidHasAlly())
    {
        CreateRaidHelperParty(gTmBoss.helper);
        gPartnerTrainerId = TRAINER_PARTNER(RaidHelperPartner(gTmBoss.helper));
        BattleSetup_StartScriptedMultiWildBattle();
        return;
    }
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
    u32 rolls = raid->rolls + gTmBoss.tier + gTmBoss.alone;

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
            if (gTmBoss.tier >= raid->drops[i].minTier && Random() % 100 < raid->drops[i].chance)
                AddDrop(list, raid->drops[i].item, max(1, raid->drops[i].count));
        }
    }
}

// Hands out a list and writes it down for the screen. FALSE if there is no room; then nothing was given.
static bool32 GiveLoot(const struct SecretCodeReward *list)
{
    struct RaidLoot *loot = &gTmRaidLoot;
    bool32 partyFull = CalculatePlayerPartyCount() >= PARTY_SIZE;
    u32 i;

    if (!Tourmaline_HasRoomForRewards(list))
        return FALSE;
    gStringVar4[0] = EOS;
    if (!Tourmaline_GiveRewards(list, gStringVar4))
        return FALSE;
    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        if (list[i].type == CODE_REWARD_NONE || list[i].type == CODE_REWARD_FLAG)
            continue;
        if (list[i].type == CODE_REWARD_MON && partyFull)
            loot->toPC |= 1 << loot->count;
        loot->rewards[loot->count++] = list[i];
    }
    return TRUE;
}

// TRUE if the raid just fought was won. Gives the loot; Tourmaline_ShowRaidRewards shows it.
bool8 Tourmaline_FinishRaid(void)
{
    struct SecretCodeReward drops[MAX_SECRET_CODE_REWARDS];
    struct RaidLoot *loot = &gTmRaidLoot;
    const struct RaidBoss *raid = gTmBoss.raid;
    bool32 won = gTmBoss.finished && gTmBoss.won && raid != NULL;

    gTmBoss.finished = FALSE;
    gTmBoss.won = FALSE;
    memset(loot, 0, sizeof(*loot));
    if (!won)
        return FALSE;

    loot->species = gTmBoss.beatenSpecies != SPECIES_NONE ? gTmBoss.beatenSpecies : raid->species;
    loot->shiny = raid->shiny;
    loot->alone = gTmBoss.alone;
    loot->tier = gTmBoss.tier;
    loot->turns = min(99, gBattleResults.battleTurnCounter + 1u);
    loot->faints = min(99, gBattleResults.playerFaintCounter);
    loot->name = PickText(raid->name, raid->nameDE, raid->name);
    if (!Tourmaline_IsRaidWon(gTmBoss.id))
    {
        if (raid->rewards[0].type != CODE_REWARD_NONE && !GiveLoot(raid->rewards))
        {
            loot->noRoom = TRUE;
            return TRUE;
        }
        loot->firstCount = loot->count;
        SetRaidWon(gTmBoss.id);
    }
    RollDrops(drops, raid, GetRolls(raid));
    if (drops[0].type != CODE_REWARD_NONE)
    {
        if (!GiveLoot(drops))
        {
            loot->noRoom = TRUE;
            return TRUE;
        }
        loot->fast = WasFast(raid);
        loot->noFaint = WasWithoutFaints(raid);
    }
    SaveRecord(gTmBoss.id);
    // only now it is gone: without room for the loot it stays
    if (raid->respawnDays != RAID_NEVER_AGAIN)
        *GetDaysPointer(gTmBoss.id) = raid->respawnDays;
    return TRUE;
}

// specialvar, after the screen with the rewards: is there something left to say? (gStringVar4)
bool8 Tourmaline_BufferWonText(void)
{
    const struct RaidBoss *raid = gTmBoss.raid;
    // the screen has said that the raid is won; without rewards there was no screen
    const u8 *text;

    if (raid == NULL)               // a totem: Tourmaline_FinishTotem has already written it
        return gStringVar4[0] != EOS;
    text = PickText(raid->wonText, raid->wonTextDE, gTmRaidLoot.count == 0 ? T2(sText_Won) : NULL);
    gStringVar4[0] = EOS;
    if (text != NULL)
        StringCopy(gStringVar4, text);
    if (gTmRaidLoot.noRoom)
    {
        if (text != NULL)
            StringAppend(gStringVar4, sText_Paragraph);
        StringAppend(gStringVar4, T2(sText_NoRoom));
    }
    return gStringVar4[0] != EOS;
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

void Tourmaline_TestSetRaidChoice(u32 tier, u32 helper)
{
    gTmRaidChoice.tier = tier;
    gTmRaidChoice.helper = helper;
    gTmRaidChoice.used = TRUE;
}

void Tourmaline_TestUseRaidChoice(void)
{
    UseChoice();
}

u32 Tourmaline_TestCountLoot(bool32 firstWin)
{
    return firstWin ? gTmRaidLoot.firstCount : gTmRaidLoot.count;
}

u32 Tourmaline_TestGetRaidRolls(void)
{
    return GetRolls(gTmBoss.raid);
}
#endif
