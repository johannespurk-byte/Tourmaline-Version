#include "boss_internal.h"
#include "data.h"
#include "event_data.h"
#include "pokemon.h"
#include "rtc.h"
#include "constants/event_objects.h"
#include "constants/form_change_types.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "../data/tourmaline/boss_macros.h"

// Tourmaline: the raid nests. Where they are: src/data/tourmaline/raids/nests.h. What waits in one
// is made up here: the same for the whole day, something new on the next day and after every win.
// The more badges, the more stars. After a win the nest is empty until tomorrow or until the
// player throws in a Wishing Piece.

#define NO_NEST       0xFF
#define MAX_STARS     5
#define RARE_CHANCE   12    // % : a violet pillar, one star more, hidden ability, sure to be caught
#define SHINY_ONE_IN  100

// ---------------------------------------------------------------- who can wait there, by stars

#define S(name) SPECIES_##name

static const u16 sOneStar[] =
{
    S(BULBASAUR), S(CHARMANDER), S(SQUIRTLE), S(CHIKORITA), S(CYNDAQUIL), S(TOTODILE), S(TREECKO), S(TORCHIC), S(MUDKIP),
    S(TURTWIG), S(CHIMCHAR), S(PIPLUP), S(SNIVY), S(TEPIG), S(OSHAWOTT), S(FROAKIE), S(ROWLET), S(SCORBUNNY), S(SPRIGATITO),
    S(PIKACHU), S(EEVEE), S(GROWLITHE), S(ABRA), S(MACHOP), S(GASTLY), S(SANDSHREW), S(VULPIX), S(MAREEP), S(SWINUB), S(SHROOMISH),
    S(MAKUHITA), S(ELECTRIKE), S(SNORUNT), S(SPHEAL), S(SHINX), S(BRONZOR), S(CROAGUNK), S(DRILBUR), S(SANDILE), S(JOLTIK),
    S(LITWICK), S(FLETCHLING), S(HONEDGE), S(ROCKRUFF), S(YAMPER), S(ROOKIDEE), S(HATENNA), S(IMPIDIMP),
};
static const u16 sTwoStars[] =
{
    S(IVYSAUR), S(CHARMELEON), S(WARTORTLE), S(QUILAVA), S(CROCONAW), S(GROVYLE), S(COMBUSKEN), S(MARSHTOMP), S(MONFERNO), S(PRINPLUP),
    S(KADABRA), S(MACHOKE), S(HAUNTER), S(FLAAFFY), S(KIRLIA), S(LUXIO), S(LARVITAR), S(DRATINI), S(BAGON), S(BELDUM), S(GIBLE), S(AXEW),
    S(DEINO), S(GOOMY), S(JANGMO_O), S(DREEPY), S(VULPIX_ALOLA), S(SANDSHREW_ALOLA), S(PONYTA_GALAR), S(GROWLITHE_HISUI), S(SCYTHER),
    S(MAGMAR), S(ELECTABUZZ), S(RHYDON), S(SNEASEL), S(MURKROW), S(MISDREAVUS), S(ROSELIA), S(LAIRON), S(DUSCLOPS),
};
static const u16 sThreeStars[] =
{
    S(ARCANINE), S(NINETALES), S(ALAKAZAM), S(MACHAMP), S(GENGAR), S(STARMIE), S(LAPRAS), S(VAPOREON), S(JOLTEON), S(FLAREON), S(ESPEON),
    S(UMBREON), S(LEAFEON), S(GLACEON), S(SYLVEON), S(AMPHAROS), S(HERACROSS), S(SKARMORY), S(HOUNDOOM), S(BRELOOM), S(MANECTRIC),
    S(ALTARIA), S(MILOTIC), S(ABSOL), S(STARAPTOR), S(LUXRAY), S(ROSERADE), S(WEAVILE), S(TOGEKISS), S(KROOKODILE), S(ZOROARK),
    S(CHANDELURE), S(GALVANTULA), S(TALONFLAME), S(AEGISLASH_SHIELD), S(LYCANROC), S(MIMIKYU), S(CORVIKNIGHT), S(TOXTRICITY_AMPED), S(DRAGONAIR),
};
static const u16 sFourStars[] =
{
    S(VENUSAUR), S(CHARIZARD), S(BLASTOISE), S(MEGANIUM), S(TYPHLOSION), S(FERALIGATR), S(SCEPTILE), S(BLAZIKEN), S(SWAMPERT),
    S(TORTERRA), S(INFERNAPE), S(EMPOLEON), S(SERPERIOR), S(EMBOAR), S(SAMUROTT), S(GRENINJA), S(DECIDUEYE), S(CINDERACE), S(MEOWSCARADA),
    S(GARDEVOIR), S(GALLADE), S(LUCARIO), S(AGGRON), S(SCIZOR), S(ELECTIVIRE), S(MAGMORTAR), S(RHYPERIOR), S(MAMOSWINE), S(GLISCOR),
    S(EXCADRILL), S(CONKELDURR), S(NINETALES_ALOLA), S(ARCANINE_HISUI), S(GRIMMSNARL), S(HATTERENE), S(SNORLAX), S(GYARADOS),
};
static const u16 sFiveStars[] =
{
    S(DRAGONITE), S(TYRANITAR), S(SALAMENCE), S(METAGROSS), S(GARCHOMP), S(HYDREIGON), S(GOODRA), S(KOMMO_O), S(DRAGAPULT), S(HAXORUS),
    S(VOLCARONA), S(SLAKING), S(MILOTIC), S(TOGEKISS), S(CHARIZARD), S(GENGAR), S(SNORLAX), S(URSALUNA), S(KINGAMBIT), S(BAXCALIBUR),
};
// the nests of the FROSTHORN: two out of three times one of these
static const u16 sFrost[MAX_STARS][8] =
{
    {S(SWINUB), S(SNORUNT), S(SNOVER), S(BERGMITE), S(CUBCHOO), S(SPHEAL_ETERNIA), S(VANILLITE), S(DARUMAKA_GALAR)},
    {S(PILOSWINE), S(SNEASEL), S(VULPIX_ALOLA), S(SANDSHREW_ALOLA), S(AMAURA), S(CETODDLE), S(JYNX), S(CRYOGONAL)},
    {S(LAPRAS), S(GLACEON), S(FROSLASS), S(GLALIE), S(BEARTIC), S(ABOMASNOW), S(CLOYSTER), S(FROSMOTH)},
    {S(MAMOSWINE), S(WEAVILE), S(NINETALES_ALOLA), S(AURORUS), S(AVALUGG), S(CETITAN), S(WALREIN), S(DARMANITAN_GALAR)},
    {S(BAXCALIBUR), S(MAMOSWINE), S(AURORUS), S(CETITAN), S(WALREIN), S(NINETALES_ALOLA), S(AVALUGG), S(WEAVILE)},
};
// with the stone they hold; they Mega Evolve in the middle of the battle
static const struct { u16 species, stone; } sMegas[] =
{
    {S(VENUSAUR), ITEM_VENUSAURITE}, {S(BLASTOISE), ITEM_BLASTOISINITE}, {S(CHARIZARD), ITEM_CHARIZARDITE_X}, {S(CHARIZARD), ITEM_CHARIZARDITE_Y},
    {S(ALAKAZAM), ITEM_ALAKAZITE}, {S(GENGAR), ITEM_GENGARITE}, {S(GYARADOS), ITEM_GYARADOSITE}, {S(AMPHAROS), ITEM_AMPHAROSITE},
    {S(SCIZOR), ITEM_SCIZORITE}, {S(HERACROSS), ITEM_HERACRONITE}, {S(HOUNDOOM), ITEM_HOUNDOOMINITE}, {S(TYRANITAR), ITEM_TYRANITARITE},
    {S(SCEPTILE), ITEM_SCEPTILITE}, {S(BLAZIKEN), ITEM_BLAZIKENITE}, {S(SWAMPERT), ITEM_SWAMPERTITE}, {S(GARDEVOIR), ITEM_GARDEVOIRITE},
    {S(AGGRON), ITEM_AGGRONITE}, {S(MANECTRIC), ITEM_MANECTITE}, {S(ALTARIA), ITEM_ALTARIANITE}, {S(SALAMENCE), ITEM_SALAMENCITE},
    {S(METAGROSS), ITEM_METAGROSSITE}, {S(GARCHOMP), ITEM_GARCHOMPITE}, {S(LUCARIO), ITEM_LUCARIONITE},
};
#undef S

static const struct { const u16 *species; u32 count; } sLists[MAX_STARS] =
{
    {sOneStar, ARRAY_COUNT(sOneStar)}, {sTwoStars, ARRAY_COUNT(sTwoStars)}, {sThreeStars, ARRAY_COUNT(sThreeStars)},
    {sFourStars, ARRAY_COUNT(sFourStars)}, {sFiveStars, ARRAY_COUNT(sFiveStars)},
};

// ---------------------------------------------------------------- what it leaves behind

static const u16 sCandy[MAX_STARS] = {ITEM_EXP_CANDY_S, ITEM_EXP_CANDY_S, ITEM_EXP_CANDY_M, ITEM_EXP_CANDY_L, ITEM_EXP_CANDY_XL};
static const u16 sHealing[MAX_STARS] = {ITEM_SUPER_POTION, ITEM_HYPER_POTION, ITEM_REVIVE, ITEM_MAX_POTION, ITEM_MAX_REVIVE};
static const u16 sTreasures[] =
{
    ITEM_BIG_PEARL, ITEM_STAR_PIECE, ITEM_NUGGET, ITEM_BALM_MUSHROOM, ITEM_RARE_BONE, ITEM_COMET_SHARD,
};
static const u16 sStones[] =
{
    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE, ITEM_ICE_STONE, ITEM_SUN_STONE, ITEM_MOON_STONE,
    ITEM_SHINY_STONE, ITEM_DUSK_STONE, ITEM_DAWN_STONE, ITEM_LINKING_CORD, ITEM_LINKING_CORD,
};
static const u16 sTraining[] =
{
    ITEM_HP_UP, ITEM_PROTEIN, ITEM_IRON, ITEM_CALCIUM, ITEM_ZINC, ITEM_CARBOS, ITEM_PP_UP,
};
static const u16 sBattleItems[] =
{
    ITEM_LIFE_ORB, ITEM_LEFTOVERS, ITEM_FOCUS_SASH, ITEM_CHOICE_BAND, ITEM_CHOICE_SPECS, ITEM_CHOICE_SCARF, ITEM_ASSAULT_VEST,
    ITEM_EXPERT_BELT, ITEM_ROCKY_HELMET, ITEM_EVIOLITE, ITEM_WEAKNESS_POLICY, ITEM_SHELL_BELL,
};

// ---------------------------------------------------------------- the dice

static EWRAM_DATA struct RaidBoss sNest = {0};  // what waits in the nest that was touched last
static EWRAM_DATA u32 sSeed = 0;
static EWRAM_DATA u8 sNestId = 0;               // its number + 1

static u32 Roll(u32 count) // 0 to count - 1, always the same row for the same seed
{
    sSeed = sSeed * 1103515245u + 12345;
    return (sSeed >> 16) % count;
}

#define PICK(list) (list)[Roll(ARRAY_COUNT(list))]

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_BADGES; i++)
        count += FlagGet(gBadgeFlags[i]) != FALSE;
    return count;
}

static void StartDice(u32 id)
{
    u32 n;

    RtcCalcLocalTime();
    n = (gLocalTime.days + 1) * 2654435761u ^ (id + 1) * 0x9E3779B1u ^ gSaveBlock3Ptr->tourmalineRaidRecords[id].wins * 0x85EBCA6Bu;
    n = (n ^ (n >> 15)) * 0xC2B2AE35u;
    sSeed = n ^ (n >> 13);
}

// ---------------------------------------------------------------- making up a raid

static void MakeStages(struct RaidBoss *raid, u32 stars)
{
    static const struct RaidStun sStun =
    {
        .moves = 1, .onShatter = TRUE, .onInterrupt = TRUE, .extraDamage = 50, .stats = { [STAT_DEF] = -1, [STAT_SPDEF] = -1 },
    };
    struct BossStage *stage = raid->stages;

    raid->stun = sStun;
    stage->belowHp = 60;
    stage->holdAtHp = TRUE;
    stage->action.shield = 30 + 5 * stars;
    stage->action.shieldHits = min(5, 1 + stars);
    if (stars == 1)
        return;
    stage++;
    if (raid->raidType == RAID_TYPE_MEGA) // it falls, and its stone answers
    {
        stage->lastStand = TRUE;
        stage->action.megaEvolve = TRUE;
        stage->action.healPercent = 70;
        stage->action.cureStatus = TRUE;
        stage->action.clearDrops = TRUE;
        stage->action.music = MUS_TM_VS_RAID_FINAL;
    }
    else
    {
        stage->belowHp = 30;
        stage->holdAtHp = TRUE;
        stage->action.healPercent = 5 * stars;
        stage->action.cureStatus = TRUE;
        stage->action.stats[Roll(2) ? STAT_ATK : STAT_SPATK] = 1;
        stage->action.stats[STAT_SPEED] = 1;
        if (raid->raidType == RAID_TYPE_TERA && stars >= 4) // it becomes one with its crystal
            stage->action.teraType = TYPE_STELLAR;
    }
    if (stars < 3)
        return;
    raid->charge.everyTurns = 5;
    raid->charge.firstTurn = 3 + Roll(2);
    raid->charge.breakPercent = 8 + stars;
    raid->charge.action.playerDamage = 25 + 8 * stars;
    raid->charge.action.playerDeadly = stars == MAX_STARS;
    if (stars < 4)
        return;
    stage++;
    stage->belowHp = raid->raidType == RAID_TYPE_MEGA ? 35 : 15;
    stage->holdAtHp = TRUE;
    stage->action.clearPlayerBoosts = TRUE;
    stage->action.shield = 50;
    stage->action.shieldHits = 3;
}

static void AddDrop(struct RaidBoss *raid, u32 item, u32 count, u32 chance)
{
    u32 i;

    for (i = 0; i < MAX_RAID_DROPS; i++)
    {
        if (raid->drops[i].item != ITEM_NONE)
            continue;
        raid->drops[i].item = item;
        raid->drops[i].count = count;
        raid->drops[i].chance = chance;
        return;
    }
}

static void MakeDrops(struct RaidBoss *raid, u32 stars, bool32 rare)
{
    AddDrop(raid, sCandy[stars - 1], 1 + stars / 2, 100);
    AddDrop(raid, sHealing[stars - 1], 1, 60);
    AddDrop(raid, PICK(sTreasures), 1, 20 + 8 * stars);
    AddDrop(raid, ITEM_WISHING_PIECE, 1, rare ? 60 : 30);
    AddDrop(raid, Roll(2) ? PICK(sStones) : PICK(sTraining), 1, 20 + 5 * stars);
    AddDrop(raid, ITEM_RARE_CANDY, 1, 10 * stars);
    if (raid->raidType == RAID_TYPE_MEGA)
        AddDrop(raid, raid->heldItem, 1, 30);
    else if (stars >= 3)
        AddDrop(raid, PICK(sBattleItems), 1, 10 + 5 * stars);
    if (stars >= 4)
        AddDrop(raid, stars == MAX_STARS && Roll(3) == 0 ? ITEM_ABILITY_PATCH : Roll(2) ? ITEM_BOTTLE_CAP : ITEM_ABILITY_CAPSULE, 1, 25);
    raid->money = 400 * stars;
    raid->rolls = 1;
    raid->bonusTurns = 5 + 2 * stars;
    raid->bonusTurnRolls = 1;
    raid->bonusNoFaintRolls = 1;
}

static bool32 CanGigantamax(u32 species)
{
    const struct FormChange *form = GetSpeciesFormChanges(species);

    for (; form != NULL && form->method != FORM_CHANGE_TERMINATOR; form++)
    {
        if (form->method == FORM_CHANGE_BATTLE_GIGANTAMAX)
            return TRUE;
    }
    return FALSE;
}

static void MakeRaid(struct RaidBoss *raid, u32 id, u32 badges)
{
    static const struct { u16 music; u8 arena, gimmick; } sTypes[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = { MUS_TM_VS_RAID,         RAID_ARENA_DEN,     BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z },
        [RAID_TYPE_MEGA]    = { MUS_TM_VS_RAID_MEGA,    RAID_ARENA_MEGA,    BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z },
        [RAID_TYPE_TERA]    = { MUS_TM_VS_RAID_TERA,    RAID_ARENA_TERA,    BOSS_GIMMICK_TERA },
        [RAID_TYPE_DYNAMAX] = { MUS_TM_VS_RAID_DYNAMAX, RAID_ARENA_DYNAMAX, BOSS_GIMMICK_DYNAMAX },
    };
    static const u8 sNatures[] = { NATURE_ADAMANT, NATURE_MODEST, NATURE_JOLLY, NATURE_TIMID, NATURE_BOLD, NATURE_CALM };
    u32 i, type, least = min(3, 1 + badges / 3), most = min(MAX_STARS, 2 + badges / 2);
    bool32 rare = Roll(100) < RARE_CHANCE;
    u32 stars = least + Roll(most - least + 1);

    *raid = *GetRaidData(id);
    if (rare)
        stars = min(MAX_STARS, stars + 1);
    i = Roll(100);
    type = i < 38 ? RAID_TYPE_TERA : i < 76 ? RAID_TYPE_DYNAMAX : stars >= 4 ? RAID_TYPE_MEGA : RAID_TYPE_NORMAL;
    raid->raidType = type;
    raid->stars = stars;
    if (type == RAID_TYPE_MEGA)
    {
        i = Roll(ARRAY_COUNT(sMegas));
        raid->species = sMegas[i].species;
        raid->heldItem = sMegas[i].stone;
    }
    else
    {
        if (id >= RAID_NEST_FROSTHORN && id <= RAID_NEST_SUMMIT && Roll(3))
            raid->species = PICK(sFrost[stars - 1]);
        else
            raid->species = sLists[stars - 1].species[Roll(sLists[stars - 1].count)];
        raid->heldItem = stars >= 4 ? ITEM_LEFTOVERS : stars >= 2 ? ITEM_SITRUS_BERRY : ITEM_ORAN_BERRY;
    }
    if (type == RAID_TYPE_TERA)
    {
        do
            raid->teraType = TYPE_NORMAL + Roll(NUMBER_OF_MON_TYPES - TYPE_NORMAL);
        while (raid->teraType == TYPE_MYSTERY || raid->teraType == TYPE_STELLAR);
    }
    raid->gigantamax = type == RAID_TYPE_DYNAMAX && stars >= 4 && CanGigantamax(raid->species);
    raid->name = raid->nameDE = GetSpeciesName(raid->species);
    raid->levelOffset = (s32)stars - 3;
    raid->nature = sNatures[Roll(ARRAY_COUNT(sNatures))];
    raid->abilityNum = rare ? 2 : Roll(2);
    raid->shiny = Roll(SHINY_ONE_IN) == 0;
    for (i = 0; i < NUM_STATS; i++)
        raid->ivs[i] = 31;
    raid->hpPercent = 110 + 20 * stars;
    raid->damageCap = stars >= 4 ? 50 : 0;
    raid->superEffectiveHits = 2;
    raid->arena = sTypes[type].arena;
    raid->music = sTypes[type].music;
    raid->auraColor = rare ? RGB(24, 9, 31) : gTypesInfo[type == RAID_TYPE_TERA ? raid->teraType : GetSpeciesType(raid->species, 0)].teraTypeRGBValue;
    raid->playerGimmicks = sTypes[type].gimmick;
    raid->noTiers = TRUE;
    raid->allowBag = stars <= 2;
    raid->simpleAi = stars <= 2;
    raid->maxFaints = stars >= 4 ? 5 : 0;
    raid->catchMode = rare || stars <= 3 ? BOSS_CATCH_GUARANTEED : BOSS_CATCH_RANDOM;
    MakeStages(raid, stars);
    MakeDrops(raid, stars, rare);
}

// ---------------------------------------------------------------- for the other files

bool32 IsRaidNest(u32 id)
{
    return IS_RAID_NEST(id);
}

bool32 IsNestEmpty(u32 id)
{
    return Tourmaline_GetRaidDaysLeft(id) != 0;
}

void PrepareNest(u32 id)
{
    StartDice(id);
    MakeRaid(&sNest, id, CountBadges());
    sNestId = id + 1;
}

const struct RaidBoss *GetRaidForBattle(u32 id)
{
    if (!IsRaidNest(id))
        return GetRaidData(id);
    if (sNestId != id + 1)
        PrepareNest(id);
    return &sNest;
}

u16 GetNestGraphics(u32 id)
{
    if (IsNestEmpty(id))
        return OBJ_EVENT_GFX_RAID_NEST_EMPTY;
    StartDice(id);
    return Roll(100) < RARE_CHANCE ? OBJ_EVENT_GFX_RAID_NEST_RARE : OBJ_EVENT_GFX_RAID_NEST; // the first roll of MakeRaid
}

void FillNest(u32 id)
{
    EmptyRaidDays(id);
    sNestId = 0;
}

#if TESTING
const struct RaidBoss *Tourmaline_TestMakeNest(u32 seed, u32 badges)
{
    sSeed = seed;
    sNestId = 0;
    MakeRaid(&sNest, RAID_FIRST_NEST, badges);
    return &sNest;
}
#endif
