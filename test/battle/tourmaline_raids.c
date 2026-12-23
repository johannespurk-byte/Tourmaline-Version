#include "global.h"
#include "test/battle.h"
#include "tourmaline_raid.h"
#include "constants/tourmaline_raids.h"

// Tourmaline: every raid must start, change its phases and end without getting stuck.
WILD_BATTLE_TEST("Tourmaline raids start and change phases without getting stuck")
{
    u32 raid = 0;

    for (u32 j = 0; j < RAID_COUNT; j++)
        PARAMETRIZE { raid = j; }

    GIVEN {
        Tourmaline_TestStartRaid(raid);
        PLAYER(SPECIES_RAYQUAZA) { Level(100); Item(ITEM_CHOICE_SPECS); Moves(MOVE_MOONBLAST); }
        OPPONENT(Tourmaline_TestGetRaidSpecies(raid)) { Level(15); Item(Tourmaline_TestGetRaidItem(raid)); Moves(MOVE_CELEBRATE); }
    } WHEN {
        for (u32 t = 0; t <= Tourmaline_TestGetRaidPhases(raid); t++)
            TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    } THEN {
        EXPECT_EQ(Tourmaline_TestGetRaidPhase(), Tourmaline_TestGetRaidPhases(raid));
    }
}

WILD_BATTLE_TEST("Tourmaline raids: a phase gives the boss its new ability")
{
    GIVEN {
        Tourmaline_TestStartRaid(RAID_MEGA_ABSOL);
        PLAYER(SPECIES_RAYQUAZA) { Level(100); Item(ITEM_CHOICE_SPECS); Moves(MOVE_MOONBLAST); }
        OPPONENT(SPECIES_ABSOL) { Level(15); Item(ITEM_ABSOLITE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_MOONBLAST); MOVE(opponent, MOVE_CELEBRATE); }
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
        OPPONENT(Tourmaline_TestGetRaidSpecies(raid)) { Level(15); Item(Tourmaline_TestGetRaidItem(raid)); Moves(MOVE_CELEBRATE); }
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
        OPPONENT(Tourmaline_TestGetRaidSpecies(raid)) { Level(60); Item(Tourmaline_TestGetRaidItem(raid)); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    }
}
