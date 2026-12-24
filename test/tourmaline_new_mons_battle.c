#include "global.h"
#include "test/battle.h"

// Tourmaline: the forms of Eternia use the Mega Stones of the originals

SINGLE_BATTLE_TEST("Tourmaline: Coalossal and Butterfree of Eternia Mega Evolve into their own Megas")
{
    u32 species, item, mega;
    PARAMETRIZE { species = SPECIES_COALOSSAL_ETERNIA;  item = ITEM_COALOSSALITE;   mega = SPECIES_COALOSSAL_ETERNIA_MEGA; }
    PARAMETRIZE { species = SPECIES_BUTTERFREE_ETERNIA; item = ITEM_BUTTERFREENITE; mega = SPECIES_BUTTERFREE_ETERNIA_MEGA; }
    PARAMETRIZE { species = SPECIES_COALOSSAL;          item = ITEM_COALOSSALITE;   mega = SPECIES_COALOSSAL_GMAX; }
    PARAMETRIZE { species = SPECIES_BUTTERFREE;         item = ITEM_BUTTERFREENITE; mega = SPECIES_BUTTERFREE_GMAX; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}
