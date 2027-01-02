#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "item.h"
#include "tourmaline_boss.h"
#include "rtc.h"
#include "tourmaline_raid.h"
#include "tourmaline_totem.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/tourmaline_boss.h"
#include "constants/tourmaline_raids.h"

void CreateBossMon(void);
#define CreateBossMonForTest CreateBossMon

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
        [RAID_TERA_RALTS] = 2, [RAID_DYNAMAX_STARYU] = 1, [RAID_TEMPLE_LAIRON] = 3,
    };

    for (u32 j = 0; j < RAID_FIRST_NEST; j++)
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
        u32 stages = 0;

        for (u32 i = 0; i < MAX_BOSS_STAGES; i++)
            stages += Tourmaline_TestGetRaid(raid)->stages[i].belowHp != 0 || Tourmaline_TestGetRaid(raid)->stages[i].lastStand;
        EXPECT_EQ(Tourmaline_TestGetStagesDone(), stages);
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

    for (u32 j = 0; j < RAID_FIRST_NEST; j++)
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
    for (u32 j = 0; j < RAID_FIRST_NEST; j++)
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
    .species = SPECIES_WOBBUFFET,
    .charge = { .everyTurns = 9, .firstTurn = 1, .breakPercent = 15, .action = { .playerDamage = 50 } },
    .stun = { .moves = 1, .onInterrupt = TRUE, .extraDamage = 50, .stats = { [STAT_DEF] = -1 } },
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
    static const struct RaidBoss sRaid = { .species = SPECIES_WOBBUFFET, .superEffectiveHits = 2, .opening = { .shield = 50, .shieldHits = 2 } };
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

WILD_BATTLE_TEST("Tourmaline raids: what is not in the file does not exist")
{
    static const struct RaidBoss sPlain = { .species = SPECIES_WOBBUFFET, .opening = { .shield = 50, .shieldHits = 1 } };
    GIVEN {
        Tourmaline_TestStartRaidData(&sPlain);
        HERO; FOE(1000, 1000);
    } WHEN {
        HIT; HIT;
    } SCENE {
        HP_BAR(opponent, damage: 50);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_SHATTER, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_STUN, opponent); // no .stun
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        HP_BAR(opponent, damage: 100);
    } THEN {
        EXPECT(!Tourmaline_TestIsRaidStunned());
        EXPECT(!Tourmaline_BossAllowsRun());
        EXPECT(!Tourmaline_BossAllowsBag());
    }
}

WILD_BATTLE_TEST("Tourmaline raids: stun for two moves, own strength")
{
    static const struct RaidBoss sRaid =
    {
        .species = SPECIES_WOBBUFFET, .opening = { .shield = 50, .shieldHits = 1 },
        .stun = { .moves = 2, .onShatter = TRUE, .extraDamage = 100 },
    };
    GIVEN {
        Tourmaline_TestStartRaidData(&sRaid);
        HERO; FOE(2000, 2000);
    } WHEN {
        HIT; HIT; HIT;
    } SCENE {
        HP_BAR(opponent, damage: 50);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_STUN, opponent);
        HP_BAR(opponent, damage: 200);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_STUN, opponent);
        HP_BAR(opponent, damage: 100);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    } THEN {
        EXPECT_EQ(BOSS.statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

WILD_BATTLE_TEST("Tourmaline raids: the charge can take longer, ignore Protect and leave the moves")
{
    static const struct RaidBoss sRaid =
    {
        .species = SPECIES_WOBBUFFET,
        .charge = { .everyTurns = 9, .firstTurn = 1, .gatherTurns = 2, .keepsAttacking = TRUE, .ignoresProtect = TRUE, .action = { .playerDamage = 50 } },
    };
    GIVEN {
        Tourmaline_TestStartRaidData(&sRaid);
        HERO; FOE(5000, 5000);
    } WHEN {
        WAIT;
        HIT; // no .breakPercent: nothing interrupts it
        TURN { MOVE(player, MOVE_PROTECT); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_CHARGE, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_BLAST, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_BLAST, opponent);
    } THEN {
        EXPECT_EQ(player->hp, 450);
    }
}

WILD_BATTLE_TEST("Tourmaline raids: weather, terrain and room can end after some turns")
{
    static const struct RaidBoss sRaid =
    {
        .species = SPECIES_WOBBUFFET,
        .opening = { .weather = BOSS_WEATHER_RAIN, .weatherTurns = 2, .terrain = BOSS_TERRAIN_MISTY, .terrainTurns = 2, .room = BOSS_ROOM_TRICK, .roomTurns = 2 },
    };
    u32 turns;
    PARAMETRIZE { turns = 1; }
    PARAMETRIZE { turns = 2; }
    GIVEN {
        Tourmaline_TestStartRaidData(&sRaid);
        HERO; FOE(500, 500);
    } WHEN {
        for (u32 t = 0; t < turns; t++)
            TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
    } THEN {
        EXPECT_EQ((gBattleWeather & B_WEATHER_RAIN) != 0, turns == 1);
        EXPECT_EQ(gFieldTimers.terrain == B_TERRAIN_MISTY, turns == 1);
        EXPECT_EQ((gFieldStatuses & STATUS_FIELD_TRICK_ROOM) != 0, turns == 1);
    }
}

TEST("Tourmaline raids: the first win, the loot and the bonus")
{
    const struct RaidBoss *raid = Tourmaline_TestGetRaid(RAID_MEGA_ABSOL);

    memset(gSaveBlock1Ptr->tourmalineRaidBits, 0, sizeof(gSaveBlock1Ptr->tourmalineRaidBits));
    ClearBag();
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, FALSE, 5, 5);
    EXPECT(!Tourmaline_FinishRaid());
    EXPECT(!CheckBagHasItem(ITEM_ABSOLITE, 1));
    EXPECT_EQ(Tourmaline_GetRaidDaysLeft(RAID_MEGA_ABSOL), 0);
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, TRUE, 5, 0);
    EXPECT_EQ(Tourmaline_TestGetRaidRolls(), raid->rolls + raid->bonusTurnRolls + raid->bonusNoFaintRolls);
    EXPECT(Tourmaline_FinishRaid());
    EXPECT(CheckBagHasItem(ITEM_ABSOLITE, 1));
    EXPECT_EQ(Tourmaline_GetRaidDaysLeft(RAID_MEGA_ABSOL), raid->respawnDays);
    // the screen shows it, so there is nothing left for the message box
    EXPECT(Tourmaline_TestCountLoot(TRUE) > 0);
    EXPECT(Tourmaline_TestCountLoot(FALSE) > Tourmaline_TestCountLoot(TRUE));
    EXPECT_EQ(Tourmaline_BufferWonText(), raid->wonText != NULL);
    // the first reward comes only once, the loot every time
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, TRUE, 40, 4);
    EXPECT_EQ(Tourmaline_TestGetRaidRolls(), raid->rolls);
    EXPECT(Tourmaline_FinishRaid());
    EXPECT(!CheckBagHasItem(ITEM_ABSOLITE, 2));
    EXPECT_EQ(Tourmaline_TestCountLoot(TRUE), 0);
    EXPECT(Tourmaline_TestCountLoot(FALSE) > 0);
    Tourmaline_RaidsNewDay(255);
    Tourmaline_TestEndBoss();
}

TEST("Tourmaline raids: a harder tier gives the boss more HP and levels, and more loot")
{
    struct Pokemon *boss = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 hp, level, days = Tourmaline_TestGetRaid(RAID_MEGA_ABSOL)->respawnDays;

    ClearBag();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 30, 0, OTID_STRUCT_PLAYER_ID);
    memset(gSaveBlock3Ptr->tourmalineRaidRecords, 0, sizeof(gSaveBlock3Ptr->tourmalineRaidRecords));
    Tourmaline_TestCreateRaid(RAID_MEGA_ABSOL);
    hp = GetMonData(boss, MON_DATA_MAX_HP);
    level = GetMonData(boss, MON_DATA_LEVEL);
    Tourmaline_TestSetRaidChoice(RAID_TIER_EXTREME, RAID_HELPER_NONE);
    Tourmaline_TestFinishRaid(RAID_MEGA_ABSOL, TRUE, 40, 4);
    Tourmaline_TestUseRaidChoice();
    CreateBossMonForTest();
    EXPECT_EQ(GetMonData(boss, MON_DATA_LEVEL), level + 2 * RAID_TIER_LEVELS);
    EXPECT_GT(GetMonData(boss, MON_DATA_MAX_HP), hp * 3 / 2);
    // two rolls for the tier, one for being alone
    EXPECT_EQ(Tourmaline_TestGetRaidRolls(), Tourmaline_TestGetRaid(RAID_MEGA_ABSOL)->rolls + 3);
    EXPECT(Tourmaline_FinishRaid());
    EXPECT_EQ(gSaveBlock3Ptr->tourmalineRaidRecords[RAID_MEGA_ABSOL].wins, 1);
    EXPECT_EQ(gSaveBlock3Ptr->tourmalineRaidRecords[RAID_MEGA_ABSOL].bestTurns + 0, 40);
    EXPECT_EQ(gSaveBlock3Ptr->tourmalineRaidRecords[RAID_MEGA_ABSOL].tier + 0, RAID_TIER_EXTREME);
    EXPECT_EQ(Tourmaline_GetRaidDaysLeft(RAID_MEGA_ABSOL), days);
    Tourmaline_RaidsNewDay(255);
    Tourmaline_TestEndBoss();
}

TEST("Tourmaline raids: every helper comes with a team as strong as the player's")
{
    static const u8 sLevels[] = { 8, 30, 70 };

    for (u32 helper = RAID_HELPER_PROF; helper < RAID_HELPER_COUNT; helper++)
    {
        for (u32 k = 0; k < ARRAY_COUNT(sLevels); k++)
        {
            CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, sLevels[k], 0, OTID_STRUCT_PLAYER_ID);
            Tourmaline_TestCreateHelper(helper);
            for (u32 slot = 0; slot < 3; slot++)
            {
                struct Pokemon *mon = &gParties[B_TRAINER_PARTNER][slot];

                EXPECT_NE(GetMonData(mon, MON_DATA_SPECIES), SPECIES_NONE);
                EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), sLevels[k]);
                EXPECT_NE(GetMonData(mon, MON_DATA_MOVE3), MOVE_NONE);
                EXPECT_NE(GetMonData(mon, MON_DATA_HP), 0);
            }
        }
    }
    ZeroPartyMons(gParties[B_TRAINER_PARTNER]);
}

TEST("Tourmaline raid nests: whatever the dice say, it is a whole raid")
{
    for (u32 seed = 0; seed < 300; seed++)
    {
        u32 badges = seed % (NUM_BADGES + 1);
        const struct RaidBoss *raid = Tourmaline_TestMakeNest(seed * 7919, badges);

        EXPECT(IsSpeciesEnabled(raid->species));
        EXPECT(raid->stars >= 1 && raid->stars <= min(5, 3 + badges / 2));
        EXPECT_NE(raid->auraColor, 0);
        EXPECT_NE(raid->drops[0].item, ITEM_NONE);
        EXPECT_EQ(raid->stages[0].belowHp, 60);
        EXPECT_EQ(raid->respawnDays, 1);
    }
}

WILD_BATTLE_TEST("Tourmaline raid nests: the battle runs through its phases")
{
    u32 seed = 0;

    for (u32 j = 0; j < 40; j++)
        PARAMETRIZE { seed = j * 7919; }
    GIVEN {
        const struct RaidBoss *raid = Tourmaline_TestMakeNest(seed, 18);

        Tourmaline_TestStartRaidData(raid);
        PLAYER(SPECIES_RAYQUAZA) { Level(100); HP(9000); MaxHP(9000); SpAttack(4000); Speed(400); Moves(MOVE_MOONBLAST, MOVE_DAZZLING_GLEAM, MOVE_ENERGY_BALL); }
        OPPONENT(raid->species) { Level(15); HP(1000); MaxHP(1000); Speed(1); Item(raid->heldItem); Moves(MOVE_POUND); }
    } WHEN {
        // three different moves: Cursed Body may disable one
        TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(player, MOVE_DAZZLING_GLEAM); MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(player, MOVE_ENERGY_BALL); MOVE(opponent, MOVE_POUND); }
    } SCENE {
    }
}

TEST("Tourmaline places: a raid disappears after the win and is back some days later")
{
    u32 last = TOURMALINE_MAX_RAIDS - 1;

    FlagSet(FLAG_TOURMALINE_ALL_RAIDS);
    Tourmaline_RaidsNewDay(255);
    ClearBag();
    EXPECT(Tourmaline_TestIsThere(RAID_MEGA_MEWTWO, 0));
    Tourmaline_TestFinishRaid(RAID_MEGA_MEWTWO, TRUE, 5, 0);
    EXPECT(Tourmaline_FinishRaid());
    for (u32 day = 0; day < Tourmaline_TestGetRaid(RAID_MEGA_MEWTWO)->respawnDays; day++)
    {
        EXPECT(!Tourmaline_TestIsThere(RAID_MEGA_MEWTWO, 0));
        Tourmaline_RaidsNewDay(1);
    }
    EXPECT(Tourmaline_TestIsThere(RAID_MEGA_MEWTWO, 0));
    EXPECT_EQ(Tourmaline_GetRaidDaysLeft(last), 0);
    FlagClear(FLAG_TOURMALINE_ALL_RAIDS);
    Tourmaline_TestEndBoss();
}

TEST("Tourmaline places: badges, one place per day, totems only once")
{
    struct Time offset = gSaveBlock2Ptr->localTimeOffset;
    u32 i, day, seen = 0, absolPlaces = 0;

    // the places in the file of the boss; without any, it does not choose one for the day
    while (absolPlaces < MAX_BOSS_PLACES && Tourmaline_TestGetRaid(RAID_MEGA_ABSOL)->places[absolPlaces].x != 0)
        absolPlaces++;
    FlagClear(FLAG_TOURMALINE_ALL_RAIDS);
    for (i = 0; i < NUM_BADGES; i++)
        FlagClear(gBadgeFlags[i]);
    Tourmaline_RaidsNewDay(255);
    // .showLocked: it is there, but the battle is refused
    EXPECT(Tourmaline_TestIsThere(RAID_MEGA_MEWTWO, 0));
    gSpecialVar_0x8004 = RAID_MEGA_MEWTWO;
    Tourmaline_ChooseRaid();
    EXPECT_EQ(Tourmaline_GetPlaceState(), PLACE_STATE_LOCKED);
    for (i = 0; i < NUM_BADGES; i++)
        FlagSet(gBadgeFlags[i]);
    EXPECT_EQ(Tourmaline_GetPlaceState(), PLACE_STATE_OPEN);
    for (day = 0; day < 40 && absolPlaces != 0; day++)
    {
        u32 places = 0;

        gSaveBlock2Ptr->localTimeOffset.days--;
        for (i = 0; i < absolPlaces; i++)
        {
            if (Tourmaline_TestIsThere(RAID_MEGA_ABSOL, i))
            {
                places++;
                seen |= 1 << i;
            }
        }
        EXPECT_EQ(places, 1);
    }
    gSaveBlock2Ptr->localTimeOffset.days += day;
    EXPECT_EQ(seen, (1 << absolPlaces) - 1);

    memset(gSaveBlock1Ptr->tourmalineTotemBits, 0, sizeof(gSaveBlock1Ptr->tourmalineTotemBits));
    gSaveBlock1Ptr->tourmalineRaidBits[0] = 0;
    // only at night, and without its badge it cannot even be seen
    RtcInitLocalTimeOffset(12, 0);
    EXPECT(!Tourmaline_TestIsThere(RAID_COUNT + TOTEM_GENGAR, 0));
    RtcInitLocalTimeOffset(22, 0);
    for (i = 0; i < NUM_BADGES; i++)
        FlagClear(gBadgeFlags[i]);
    EXPECT(!Tourmaline_TestIsThere(RAID_COUNT + TOTEM_GENGAR, 0));
    FlagSet(gBadgeFlags[0]);
    EXPECT(Tourmaline_TestIsThere(RAID_COUNT + TOTEM_GENGAR, 0));
    Tourmaline_TestFinishTotem(TOTEM_GENGAR, TRUE);
    EXPECT(Tourmaline_FinishTotem());
    EXPECT(!Tourmaline_TestIsThere(RAID_COUNT + TOTEM_GENGAR, 0));
    Tourmaline_RaidsNewDay(255);
    EXPECT(!Tourmaline_TestIsThere(RAID_COUNT + TOTEM_GENGAR, 0));
    gSaveBlock2Ptr->localTimeOffset = offset;
    Tourmaline_TestEndBoss();
}

// the templates in src/data/tourmaline must always compile
#undef MESSAGE // here it is the message of an action again
#define RAID_MEIN_BOSS   0
#define TOTEM_MEIN_BOSS  0
#include "../../src/data/tourmaline/boss_macros.h"
static const struct RaidBoss sRaidTemplate[] =
{
    #include "../../src/data/tourmaline/raids/VORLAGE.txt"
};
static const struct TotemBattle sTotemTemplate[] =
{
    #include "../../src/data/tourmaline/totems/VORLAGE.txt"
};

WILD_BATTLE_TEST("Tourmaline raids and totems: the templates work")
{
    bool32 totem;
    PARAMETRIZE { totem = FALSE; }
    PARAMETRIZE { totem = TRUE; }
    GIVEN {
        if (totem)
            Tourmaline_TestStartTotemData(&sTotemTemplate[0]);
        else
            Tourmaline_TestStartRaidData(&sRaidTemplate[0]);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(9000); MaxHP(9000); Speed(1); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ABSOL) { Level(20); HP(5000); MaxHP(5000); Speed(100); Item(ITEM_ABSOLITE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
    }
}
