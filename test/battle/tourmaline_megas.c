#include "global.h"
#include "test/battle.h"

// Tourmaline: every Mega form must come from the right base form and go back to it.

SINGLE_BATTLE_TEST("Tourmaline Megas: each form evolves into its own Mega form")
{
    u32 base, mega, item;
    PARAMETRIZE { base = SPECIES_TOXTRICITY_AMPED;      mega = SPECIES_TOXTRICITY_AMPED_GMAX;      item = ITEM_TOXTRICITITE_X; }
    PARAMETRIZE { base = SPECIES_TOXTRICITY_LOW_KEY;    mega = SPECIES_TOXTRICITY_LOW_KEY_GMAX;    item = ITEM_TOXTRICITITE_Y; }
    PARAMETRIZE { base = SPECIES_URSHIFU_SINGLE_STRIKE; mega = SPECIES_URSHIFU_SINGLE_STRIKE_GMAX; item = ITEM_URSHIFITE; }
    PARAMETRIZE { base = SPECIES_URSHIFU_RAPID_STRIKE;  mega = SPECIES_URSHIFU_RAPID_STRIKE_GMAX;  item = ITEM_URSHIFITE; }
    GIVEN {
        PLAYER(base) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Megas: the wrong Toxtricity stone does nothing")
{
    u32 base, item;
    PARAMETRIZE { base = SPECIES_TOXTRICITY_AMPED;   item = ITEM_TOXTRICITITE_Y; }
    PARAMETRIZE { base = SPECIES_TOXTRICITY_LOW_KEY; item = ITEM_TOXTRICITITE_X; }
    GIVEN {
        PLAYER(base) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, base);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Megas: the new Mega forms evolve with their own stones")
{
    u32 base, mega, item;
    PARAMETRIZE { base = SPECIES_CALYREX_SHADOW; mega = SPECIES_CALYREX_SHADOW_MEGA; item = ITEM_CALYREXITE_S; }
    PARAMETRIZE { base = SPECIES_CALYREX_ICE;    mega = SPECIES_CALYREX_ICE_MEGA;    item = ITEM_CALYREXITE_I; }
    PARAMETRIZE { base = SPECIES_EXPLOUD;        mega = SPECIES_EXPLOUD_MEGA;        item = ITEM_EXPLOUDITE; }
    PARAMETRIZE { base = SPECIES_YVELTAL;        mega = SPECIES_YVELTAL_MEGA;        item = ITEM_YVELTALITE; }
    PARAMETRIZE { base = SPECIES_XERNEAS;        mega = SPECIES_XERNEAS_MEGA;        item = ITEM_XERNEASITE; }
    GIVEN {
        PLAYER(base) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Megas: a Calyrex stone only works for its own rider")
{
    u32 base, item;
    PARAMETRIZE { base = SPECIES_CALYREX_SHADOW; item = ITEM_CALYREXITE_I; }
    PARAMETRIZE { base = SPECIES_CALYREX_ICE;    item = ITEM_CALYREXITE_S; }
    PARAMETRIZE { base = SPECIES_CALYREX;        item = ITEM_CALYREXITE_S; }
    GIVEN {
        PLAYER(base) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, base);
    }
}
