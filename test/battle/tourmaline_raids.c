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

