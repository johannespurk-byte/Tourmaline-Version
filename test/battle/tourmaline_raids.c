#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "item.h"
#include "tourmaline_boss.h"
#include "tourmaline_raid.h"
#include "constants/tourmaline_boss.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: every raid must start, change its phases and end without getting stuck.
WILD_BATTLE_TEST("Tourmaline raids start and change phases without getting stuck")
{
    u32 raid = 0;
    // so many of the strongest hits (the damage cap!) lead to its last phase
    static const u8 sHits[RAID_COUNT] =
    {
        [RAID_TRAINING_AUDINO] = 1, [RAID_HIVE_VESPIQUEN] = 2, [RAID_TERA_LAPRAS] = 2, [RAID_GMAX_SNORLAX] = 2,
        [RAID_MEGA_ABSOL] = 3, [RAID_DYNAMAX_CHARIZARD] = 2, [RAID_TERA_DRAGONITE] = 3, [RAID_MEGA_FENRIGORE] = 4,
        [RAID_PRIMAL_GROUDON] = 6, [RAID_PRIMAL_KYOGRE] = 6, [RAID_MEGA_CRESCENDRAKE] = 5, [RAID_MEGA_MEWTWO] = 5,
    };

    for (u32 j = 0; j < RAID_COUNT; j++)
        PARAMETRIZE { raid = j; }

    // no status move: it would become Max Guard
    GIVEN {
        Tourmaline_TestStartRaid(raid);
        PLAYER(SPECIES_RAYQUAZA) { Level(100); HP(9000); MaxHP(9000); SpAttack(4000); Speed(400); Moves(MOVE_MOONBLAST); }
        OPPONENT(Tourmaline_TestGetRaid(raid)->species) { Level(15); HP(1000); MaxHP(1000); Speed(1); Item(Tourmaline_TestGetRaid(raid)->heldItem); Moves(MOVE_POUND); }
    } WHEN {
        for (u32 t = 0; t < sHits[raid]; t++)
            TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_POUND); }
    } SCENE {
    } THEN {
        EXPECT_EQ(Tourmaline_TestGetStagesDone(), Tourmaline_TestGetRaid(raid)->numStages);
    }
}

WILD_BATTLE_TEST("Tourmaline raids: a phase gives the boss its new ability")
{
    GIVEN {
        Tourmaline_TestStartRaid(RAID_MEGA_ABSOL);
        PLAYER(SPECIES_RAYQUAZA) { Level(100); HP(9000); MaxHP(9000); SpAttack(4000); Speed(400); Moves(MOVE_MOONBLAST); }
        OPPONENT(SPECIES_ABSOL) { Level(15); HP(1000); MaxHP(1000); Speed(1); Item(ITEM_ABSOLITE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        for (u32 t = 0; t < 3; t++)
            TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    } THEN {
        EXPECT_EQ(gBattleMons[B_POSITION_OPPONENT_LEFT].ability, ABILITY_TOUGH_CLAWS);
        EXPECT_EQ(gBattleMons[B_POSITION_OPPONENT_LEFT].species, SPECIES_ABSOL_MEGA);
    }
}


// Tourmaline: the player's switch-in abilities must not freeze a raid.
WILD_BATTLE_TEST("Tourmaline raids survive the player's switch-in abilities")
{
    u32 raid = 0, ability = 0;
    static const u16 sAbilities[] = {
        ABILITY_INTIMIDATE, ABILITY_DRIZZLE, ABILITY_DROUGHT, ABILITY_SAND_STREAM, ABILITY_SNOW_WARNING,
        ABILITY_ELECTRIC_SURGE, ABILITY_PSYCHIC_SURGE, ABILITY_TOXIC_SURGE, ABILITY_MAGMA_SURGE, ABILITY_STORM_BRINGER,
        ABILITY_AURORA_GLOW, ABILITY_ECLIPSE_CALL, ABILITY_TRACE, ABILITY_IMPOSTER, ABILITY_PRESSURE, ABILITY_DOWNLOAD,
        ABILITY_FRISK, ABILITY_ANTICIPATION, ABILITY_FOREWARN, ABILITY_MIND_MENACE, ABILITY_DREAD_AURA, ABILITY_UNNERVE,
        ABILITY_AIR_LOCK, ABILITY_NEUTRALIZING_GAS, ABILITY_INTREPID_SWORD, ABILITY_SCREEN_CLEANER, ABILITY_CURIOUS_MEDICINE,
        ABILITY_SUPERSWEET_SYRUP, ABILITY_HOSPITALITY, ABILITY_ARCANE_SPARK, ABILITY_SPRINT_START, ABILITY_MOLD_BREAKER,
        ABILITY_COMATOSE, ABILITY_ILLUSION, ABILITY_SLOW_START, ABILITY_DELTA_STREAM, ABILITY_PRIMORDIAL_SEA,
    };

    for (u32 j = 0; j < RAID_COUNT; j++)
        for (u32 k = 0; k < ARRAY_COUNT(sAbilities); k++)
            PARAMETRIZE { raid = j; ability = sAbilities[k]; }

    GIVEN {
        Tourmaline_TestStartRaid(raid);
        PLAYER(SPECIES_MEW) { Level(30); Ability(ability); Moves(MOVE_CELEBRATE); }
        OPPONENT(Tourmaline_TestGetRaid(raid)->species) { Level(15); Item(Tourmaline_TestGetRaid(raid)->heldItem); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    }
}

WILD_BATTLE_TEST("Tourmaline raids survive switching the player's Pokemon")
{
    u32 raid = 0;
    for (u32 j = 0; j < RAID_COUNT; j++)
        PARAMETRIZE { raid = j; }
    GIVEN {
        Tourmaline_TestStartRaid(raid);
        PLAYER(SPECIES_WOBBUFFET) { Level(30); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_MEW) { Level(30); Ability(ABILITY_INTIMIDATE); Moves(MOVE_CELEBRATE); }
        OPPONENT(Tourmaline_TestGetRaid(raid)->species) { Level(60); Item(Tourmaline_TestGetRaid(raid)->heldItem); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    }
}

#define BOSS gBattleMons[B_POSITION_OPPONENT_LEFT]
#define HERO PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(900); MaxHP(900); Speed(100); Moves(MOVE_SEISMIC_TOSS, MOVE_CELEBRATE, MOVE_PROTECT, MOVE_BITE); }
#define FOE(_hp, _max) OPPONENT(SPECIES_WOBBUFFET) { Level(100); HP(_hp); MaxHP(_max); Speed(1); Moves(MOVE_CELEBRATE); }
#define HIT TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); }
#define WAIT TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }

static const struct RaidBoss sCharger =
{
    .species = SPECIES_WOBBUFFET, .stars = 1,
    .charge = { .everyTurns = 9, .firstTurn = 1, .breakPercent = 15, .action = { .playerDamage = 50 } },
};

WILD_BATTLE_TEST("Tourmaline raids: the charged attack hits after one turn, unless the player protects itself")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        Tourmaline_TestStartRaidData(&sCharger);
        HERO; FOE(1000, 1000);
    } WHEN {
        WAIT;
        TURN { MOVE(player, protect ? MOVE_PROTECT : MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_CHARGE, opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_BLAST, opponent);
    } THEN {
        EXPECT_EQ(player->hp, protect ? 900 : 450);
    }
}

WILD_BATTLE_TEST("Tourmaline raids: enough damage interrupts the charged attack and stuns the boss")
{
    s16 d[3];
    GIVEN {
        Tourmaline_TestStartRaidData(&sCharger);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(900); MaxHP(900); Speed(100); Moves(MOVE_SEISMIC_TOSS, MOVE_CELEBRATE); }
        FOE(500, 500);
    } WHEN {
        WAIT; HIT; HIT; HIT;
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_CHARGE, opponent);
        HP_BAR(opponent, captureDamage: &d[0]);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_STUN, opponent);
        HP_BAR(opponent, captureDamage: &d[1]);
        HP_BAR(opponent, captureDamage: &d[2]);
    } THEN {
        EXPECT_EQ(d[0], 100);
        EXPECT_EQ(d[1], 150); // stunned: it takes more, and loses its move
        EXPECT_EQ(d[2], 100);
        EXPECT_EQ(player->hp, 900);
        EXPECT(!Tourmaline_TestIsRaidStunned());
        EXPECT_EQ(BOSS.statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
    }
}

WILD_BATTLE_TEST("Tourmaline raids: a very effective hit counts twice for the shield")
{
    static const struct RaidBoss sRaid = { .species = SPECIES_WOBBUFFET, .stars = 1, .hasOpening = TRUE, .opening = { .shield = 50, .shieldHits = 2 } };
    u32 move;
    PARAMETRIZE { move = MOVE_BITE; }
    PARAMETRIZE { move = MOVE_SEISMIC_TOSS; }
    GIVEN {
        Tourmaline_TestStartRaidData(&sRaid);
        HERO; FOE(2000, 2000);
    } WHEN {
        TURN { MOVE(player, move, secondaryEffect: FALSE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_SHIELD, opponent);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(Tourmaline_TestGetShieldHits(), move == MOVE_BITE ? 0 : 1);
        EXPECT_EQ(Tourmaline_TestGetShield(), move == MOVE_BITE ? 0 : 50);
    }
}

TEST("Tourmaline raids: rank, reward and the first win")
{
    memset(gSaveBlock1Ptr->tourmalineRaidBits, 0, sizeof(gSaveBlock1Ptr->tourmalineRaidBits));
    ClearBag();
    gSpecialVar_0x8004 = RAID_MEGA_ABSOL;
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, FALSE, 5, 5);
    EXPECT(!Tourmaline_FinishRaid());
    EXPECT(!CheckBagHasItem(ITEM_ABSOLITE, 1));
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, TRUE, 5, 0);
    EXPECT(Tourmaline_FinishRaid());
    EXPECT_EQ(Tourmaline_TestGetRaidRank(), RAID_RANK_S);
    EXPECT(CheckBagHasItem(ITEM_ABSOLITE, 1));
    // the first reward comes only once, the loot every time
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, TRUE, 40, 4);
    EXPECT(Tourmaline_FinishRaid());
    EXPECT_EQ(Tourmaline_TestGetRaidRank(), RAID_RANK_C);
    EXPECT(!CheckBagHasItem(ITEM_ABSOLITE, 2));
    Tourmaline_TestEndBoss();
}

TEST("Tourmaline raids: every raid can be the raid of the day")
{
    u32 day, i, seen = 0;

    for (i = 0; i < NUM_BADGES; i++)
        FlagSet(gBadgeFlags[i]);
    for (day = 0; day < 200; day++)
    {
        u32 raid = Tourmaline_GetDailyRaid(day);
        EXPECT_LT(raid, RAID_COUNT);
        seen |= 1 << raid;
    }
    EXPECT_EQ(seen, (1 << RAID_COUNT) - 1);
}
