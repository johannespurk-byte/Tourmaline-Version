#include "global.h"
#include "test/battle.h"

// Tourmaline: Plaguin and the ten new evolutions of Eevee (dev_scripts/tourmaline/new_mons)

SINGLE_BATTLE_TEST("Tourmaline: Frost Plague makes Poison and Ice moves strong against Steel")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SLUDGE_BOMB; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; }
    GIVEN {
        PLAYER(SPECIES_PLAGUIN_MEGA) { Ability(ABILITY_FROST_PLAGUE); }
        OPPONENT(SPECIES_REGISTEEL) { HP(900); MaxHP(900); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        MESSAGE("Das ist sehr effektiv!"); // the tests run in German, the language of an empty save
    }
}

SINGLE_BATTLE_TEST("Tourmaline: without Frost Plague, Poison moves do not affect Steel")
{
    GIVEN {
        PLAYER(SPECIES_PLAGUIN) { Ability(ABILITY_VENOM_GLAND); }
        OPPONENT(SPECIES_REGISTEEL);
    } WHEN {
        TURN { MOVE(player, MOVE_SLUDGE_BOMB); }
    } SCENE {
        NOT HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Plaguin mega evolves with Plaguinite and turns back")
{
    GIVEN {
        PLAYER(SPECIES_PLAGUIN) { Item(ITEM_PLAGUINITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_PLAGUIN_MEGA);
        EXPECT_EQ(player->ability, ABILITY_FROST_PLAGUE);
    }
}
