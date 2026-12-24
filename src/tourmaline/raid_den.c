#include "boss_internal.h"
#include "battle_setup.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "item.h"
#include "list_menu.h"
#include "malloc.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "script.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: everything about raids outside of the battle: the list of the raid guide, which raids
// are open, the raid of the day, the start, the rank and the rewards.
// The people: data/tourmaline/raid_people.inc

#include "../data/tourmaline/raids.h"

STATIC_ASSERT(RAID_COUNT <= TOURMALINE_MAX_RAIDS, TooManyRaids_RaiseTourmalineMaxRaids);

TEXT2(sText_Welcome,  "Welcome to the raid board!\nWhich boss do you want to challenge?", "Willkommen am Raid-Brett!\nWelchen Boss willst du fordern?");
TEXT2(sText_Exit,     "Not now", "Lieber nicht");
TEXT2(sText_Today,    "Today: ", "Heute: ");
TEXT2(sText_Unknown,  "???", "???");
TEXT2(sText_Offer1,   "Level ", "Stufe ");
TEXT2(sText_Offer2,   ": ", ": ");
TEXT2(sText_Offer3,   "!\pIt goes through several phases and\nraises barriers. Break them!\p", "!\pEr durchläuft mehrere Phasen und\nbaut Barrieren auf. Zerbrich sie!\p");
TEXT2(sText_OfferDay, "It is the raid of the day:\ntoday it drops twice as much!\p", "Es ist der Raid des Tages:\nHeute gibt es doppelte Beute!\p");
TEXT2(sText_Offer4,   "Do you want to take it on?", "Willst du es mit ihm aufnehmen?");
TEXT2(sText_Decline,  "Come back when you are ready!", "Komm wieder, wenn du bereit bist!");
TEXT2(sText_Go,       "Good luck! There is no running\nfrom a raid boss!", "Viel Glück! Vor einem Raid-Boss\ngibt es kein Entkommen!");
TEXT2(sText_Cleared,  "You have already conquered\n", "Du hast schon gemeistert:\n");
TEXT2(sText_Cleared2, ".\nWell done!", ".\nRespekt!");
TEXT2(sText_Locked,   "This raid is still too dangerous!\nBadges you need for it: ", "Dieser Raid ist noch zu gefährlich!\nNötige Orden: ");
TEXT2(sText_Locked2,  ".", ".");
TEXT2(sText_Lost,     "The boss was too strong this time.\nTry again!", "Diesmal war der Boss zu stark.\nVersuch es noch einmal!");
TEXT2(sText_Won,      "Amazing! You conquered the raid!", "Wahnsinn! Du hast den Raid\ngemeistert!");
TEXT2(sText_Rank,     "\pYour rank: ", "\pDeine Wertung: ");
TEXT2(sText_First,    "\pFor your first win:", "\pFür deinen ersten Sieg:");
TEXT2(sText_Drops,    "\pThe boss left something behind:", "\pDer Boss hat etwas zurückgelassen:");
TEXT2(sText_NoRoom,   "\pThere is no room for your rewards.\nMake room and try again!", "\pFür deine Belohnung ist kein Platz.\nMach Platz und versuch es noch mal!");

static const u8 sText_RankNames[][2] = { [RAID_RANK_C] = _("C"), [RAID_RANK_B] = _("B"), [RAID_RANK_A] = _("A"), [RAID_RANK_S] = _("S") };
static const u8 sText_Won_Mark[] = _(" {EMOJI_BALL}");
static const u8 sText_Bracket[] = _(" ");

// what the stars set, as far as the raid itself says nothing else
static const u8 sBadgesByStars[MAX_RAID_STARS + 1] = { 0, 0, 1, 2, 4, 5, 6, 8 };
static const u8 sParByStars[MAX_RAID_STARS + 1]    = { 0, 6, 8, 10, 12, 14, 17, 20 };
static const u8 sRollsByRank[] = { [RAID_RANK_C] = 1, [RAID_RANK_B] = 1, [RAID_RANK_A] = 2, [RAID_RANK_S] = 3 };

static const struct RaidDrop sDropsByStars[MAX_RAID_STARS + 1][MAX_RAID_DROPS] =
{
    [1] = { { ITEM_EXP_CANDY_S, 2, 100 }, { ITEM_SUPER_POTION, 1, 60 }, { ITEM_REVIVE, 1, 25 }, { ITEM_RARE_CANDY, 1, 10 } },
    [2] = { { ITEM_EXP_CANDY_S, 3, 100 }, { ITEM_HYPER_POTION, 1, 50 }, { ITEM_REVIVE, 1, 35 }, { ITEM_RARE_CANDY, 1, 20 } },
    [3] = { { ITEM_EXP_CANDY_M, 2, 100 }, { ITEM_REVIVE, 2, 50 }, { ITEM_NUGGET, 1, 25 }, { ITEM_RARE_CANDY, 1, 35 }, { ITEM_PP_UP, 1, 15 } },
    [4] = { { ITEM_EXP_CANDY_M, 3, 100 }, { ITEM_MAX_POTION, 1, 50 }, { ITEM_NUGGET, 1, 40 }, { ITEM_RARE_CANDY, 1, 50 }, { ITEM_PP_UP, 1, 20 }, { ITEM_BOTTLE_CAP, 1, 10 } },
    [5] = { { ITEM_EXP_CANDY_L, 2, 100 }, { ITEM_MAX_REVIVE, 1, 40 }, { ITEM_RARE_CANDY, 2, 60 }, { ITEM_BOTTLE_CAP, 1, 20 }, { ITEM_ABILITY_CAPSULE, 1, 10 } },
    [6] = { { ITEM_EXP_CANDY_L, 3, 100 }, { ITEM_MAX_REVIVE, 1, 60 }, { ITEM_RARE_CANDY, 3, 60 }, { ITEM_BOTTLE_CAP, 1, 35 }, { ITEM_ABILITY_CAPSULE, 1, 20 }, { ITEM_ABILITY_PATCH, 1, 5 } },
    [7] = { { ITEM_EXP_CANDY_XL, 2, 100 }, { ITEM_MAX_REVIVE, 2, 60 }, { ITEM_RARE_CANDY, 5, 60 }, { ITEM_BOTTLE_CAP, 2, 50 }, { ITEM_ABILITY_PATCH, 1, 15 }, { ITEM_GOLD_BOTTLE_CAP, 1, 10 } },
};
#define MONEY_PER_STAR 400 // times the rank (C = 1 ... S = 4)

// ---------------------------------------------------------------- save data

static bool32 IsRaidWon(u32 id)
{
    Tourmaline_MoveOldTotemWin();
    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        return (gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] >> (id % 8)) & 1;
    }
    return (gSaveBlock1Ptr->tourmalineRaidBits[id / 8] >> (id % 8)) & 1;
}

static void SetRaidWon(u32 id)
{
    if (id >= TOURMALINE_FIRST_RAIDS)
    {
        id -= TOURMALINE_FIRST_RAIDS;
        gSaveBlock1Ptr->tourmalineRaidBits2[id / 8] |= 1 << (id % 8);
        return;
    }
    gSaveBlock1Ptr->tourmalineRaidBits[id / 8] |= 1 << (id % 8);
}

// ---------------------------------------------------------------- which raids are open

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_BADGES; i++)
        count += FlagGet(gBadgeFlags[i]) != FALSE;
    return count;
}

static u32 GetNeededBadges(u32 id)
{
    if (sRaids[id].minBadges != 0)
        return sRaids[id].minBadges;
    return sBadgesByStars[GetRaidStars(&sRaids[id])];
}

static u32 GetState(u32 id)
{
    if (sRaids[id].oneTime && IsRaidWon(id))
        return RAID_STATE_CLEARED;
    if (CountBadges() < GetNeededBadges(id) && !FlagGet(FLAG_TOURMALINE_ALL_RAIDS))
        return RAID_STATE_LOCKED;
    return RAID_STATE_OPEN;
}

// one of the open raids, another one every day; RAID_COUNT if none is open
u32 Tourmaline_GetDailyRaid(u32 day)
{
    u32 id, open = 0, pick;

    for (id = 0; id < RAID_COUNT; id++)
        open += GetState(id) == RAID_STATE_OPEN;
    if (open == 0)
        return RAID_COUNT;
    pick = ((day * 2654435761u) >> 8) % open; // mixes the numbers of the days well
    for (id = 0; id < RAID_COUNT; id++)
    {
        if (GetState(id) == RAID_STATE_OPEN && pick-- == 0)
            break;
    }
    return id;
}

static u32 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

static u32 GetRaidId(void)
{
    return gSpecialVar_0x8004 < RAID_COUNT ? gSpecialVar_0x8004 : 0;
}

// specialvar, VAR_0x8004 = raid id
u16 Tourmaline_GetRaidState(void)
{
    return GetState(GetRaidId());
}

// ---------------------------------------------------------------- the list and the texts

static const u8 *GetRaidName(u32 id)
{
    return PickText(sRaids[id].name, sRaids[id].nameDE, sRaids[id].name);
}

static void PushEntry(u32 id, bool32 daily)
{
    struct ListMenuItem item;
    u8 *name = Alloc(100);
    u8 *end = name;

    if (name == NULL)
        return;
    if (daily)
        end = StringCopy(end, T2(sText_Today));
    end = ConvertIntToDecimalStringN(end, GetRaidStars(&sRaids[id]), STR_CONV_MODE_LEFT_ALIGN, 1);
    end = StringCopy(end, sText_Bracket);
    end = StringCopy(end, GetState(id) == RAID_STATE_LOCKED ? T2(sText_Unknown) : GetRaidName(id));
    if (IsRaidWon(id))
        StringCopy(end, sText_Won_Mark);
    item.name = name;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// special, before dynmultistack: the raid of the day, then all raids from 1 to 7 stars
void Tourmaline_PushRaidList(void)
{
    struct ListMenuItem item;
    u32 id, stars, daily = Tourmaline_GetDailyRaid(GetToday());
    u8 *name;

    if (daily < RAID_COUNT)
        PushEntry(daily, TRUE);
    for (stars = 1; stars <= MAX_RAID_STARS; stars++)
    {
        for (id = 0; id < RAID_COUNT; id++)
        {
            if (id != daily && GetRaidStars(&sRaids[id]) == stars)
                PushEntry(id, FALSE);
        }
    }
    name = Alloc(100);
    if (name == NULL)
        return;
    StringCopy(name, T2(sText_Exit));
    item.name = name;
    item.id = RAID_LIST_CANCEL;
    MultichoiceDynamic_PushElement(item);
}

// special, VAR_0x8004 = raid id, VAR_0x8005 = RAID_TEXT_*: puts the text into gStringVar4
void Tourmaline_BufferRaidText(void)
{
    u32 id = GetRaidId();
    const struct RaidBoss *raid = &sRaids[id];
    const u8 *own;
    u8 *end = gStringVar4;

    switch (gSpecialVar_0x8005)
    {
    case RAID_TEXT_WELCOME:
        StringCopy(end, T2(sText_Welcome));
        break;
    case RAID_TEXT_OFFER:
        end = StringCopy(end, T2(sText_Offer1));
        end = ConvertIntToDecimalStringN(end, GetRaidStars(raid), STR_CONV_MODE_LEFT_ALIGN, 1);
        end = StringCopy(end, T2(sText_Offer2));
        end = StringCopy(end, GetRaidName(id));
        end = StringCopy(end, T2(sText_Offer3));
        if (Tourmaline_GetDailyRaid(GetToday()) == id)
            end = StringCopy(end, T2(sText_OfferDay));
        own = PickText(raid->offerText, raid->offerTextDE, T2(sText_Offer4));
        StringCopy(end, own);
        break;
    case RAID_TEXT_DECLINE:
        StringCopy(end, PickText(raid->declineText, raid->declineTextDE, T2(sText_Decline)));
        break;
    case RAID_TEXT_GO:
        StringCopy(end, PickText(raid->goText, raid->goTextDE, T2(sText_Go)));
        break;
    case RAID_TEXT_LOCKED:
        end = StringCopy(end, T2(sText_Locked));
        end = ConvertIntToDecimalStringN(end, GetNeededBadges(id), STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(end, T2(sText_Locked2));
        break;
    case RAID_TEXT_LOST:
        StringCopy(end, T2(sText_Lost));
        break;
    case RAID_TEXT_CLEARED:
    default:
        own = PickText(raid->clearedText, raid->clearedTextDE, NULL);
        if (own != NULL)
        {
            StringCopy(end, own);
            break;
        }
        end = StringCopy(end, T2(sText_Cleared));
        end = StringCopy(end, GetRaidName(id));
        StringCopy(end, T2(sText_Cleared2));
        break;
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

static u32 GetRank(const struct RaidBoss *raid)
{
    u32 par = raid->parTurns != 0 ? raid->parTurns : sParByStars[GetRaidStars(raid)];
    bool32 fast = gBattleResults.battleTurnCounter + 1u <= par;
    u32 faints = gBattleResults.playerFaintCounter;

    if (fast && faints == 0)
        return RAID_RANK_S;
    if (fast || faints == 0)
        return RAID_RANK_A;
    return faints <= 2 ? RAID_RANK_B : RAID_RANK_C;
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

static void RollDrops(struct SecretCodeReward *list, const struct RaidBoss *raid, u32 rank, u32 rolls)
{
    const struct RaidDrop *drops = raid->drops[0].item != ITEM_NONE ? raid->drops : sDropsByStars[GetRaidStars(raid)];
    u32 i;

    memset(list, 0, sizeof(*list) * MAX_SECRET_CODE_REWARDS);
    list[0].type = CODE_REWARD_MONEY;
    list[0].amount = MONEY_PER_STAR * GetRaidStars(raid) * (rank + 1);
    while (rolls-- != 0)
    {
        for (i = 0; i < MAX_RAID_DROPS && drops[i].item != ITEM_NONE; i++)
        {
            if (Random() % 100 < drops[i].chance)
                AddDrop(list, drops[i].item, max(1, drops[i].count));
        }
    }
}

// specialvar: TRUE if the raid just fought was won. Gives the rewards; gStringVar4 tells about them.
bool8 Tourmaline_FinishRaid(void)
{
    struct SecretCodeReward drops[MAX_SECRET_CODE_REWARDS];
    const struct RaidBoss *raid = gTmBoss.raid;
    bool32 won = gTmBoss.finished && gTmBoss.won && raid != NULL;
    bool32 daily = FALSE;
    u32 rank;

    gTmBoss.finished = FALSE;
    gTmBoss.won = FALSE;
    if (!won)
        return FALSE;

    rank = GetRank(raid);
    StringCopy(gStringVar4, PickText(raid->wonText, raid->wonTextDE, T2(sText_Won)));
    StringAppend(gStringVar4, T2(sText_Rank));
    StringAppend(gStringVar4, sText_RankNames[rank]);

    if (gTmBoss.id < RAID_COUNT)
        daily = Tourmaline_GetDailyRaid(GetToday()) == gTmBoss.id;
    if (!IsRaidWon(gTmBoss.id))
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
    RollDrops(drops, raid, rank, sRollsByRank[rank] * (daily ? 2 : 1));
    if (!Tourmaline_HasRoomForRewards(drops))
    {
        StringAppend(gStringVar4, T2(sText_NoRoom));
        return TRUE;
    }
    StringAppend(gStringVar4, T2(sText_Drops));
    Tourmaline_GiveRewards(drops, gStringVar4);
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

u32 Tourmaline_TestGetRaidRank(void)
{
    return GetRank(gTmBoss.raid);
}
#endif
