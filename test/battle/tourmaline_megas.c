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

SINGLE_BATTLE_TEST("Tourmaline Megas: the second batch of Megas evolve with their own stones")
{
    u32 base, mega, item;
    PARAMETRIZE { base = SPECIES_FLYGON;             mega = SPECIES_FLYGON_MEGA;     item = ITEM_FLYGONITE; }
    PARAMETRIZE { base = SPECIES_VIVILLON_MEADOW;    mega = SPECIES_VIVILLON_MEGA;   item = ITEM_VIVILLONITE; }
    PARAMETRIZE { base = SPECIES_VIVILLON_POKEBALL;  mega = SPECIES_VIVILLON_MEGA;   item = ITEM_VIVILLONITE; }
    PARAMETRIZE { base = SPECIES_GOGOAT;             mega = SPECIES_GOGOAT_MEGA;     item = ITEM_GOGOATITE; }
    PARAMETRIZE { base = SPECIES_VOLCANION;          mega = SPECIES_VOLCANION_MEGA;  item = ITEM_VOLCANIONITE; }
    PARAMETRIZE { base = SPECIES_ETERNATUS;          mega = SPECIES_ETERNATUS_MEGA;  item = ITEM_ETERNATUSITE; }
    PARAMETRIZE { base = SPECIES_LUNATONE;           mega = SPECIES_LUNATONE_MEGA;   item = ITEM_LUNATONITE; }
    PARAMETRIZE { base = SPECIES_SOLROCK;            mega = SPECIES_SOLROCK_MEGA;    item = ITEM_SOLROCKITE; }
    PARAMETRIZE { base = SPECIES_HO_OH;              mega = SPECIES_HO_OH_MEGA;      item = ITEM_HO_OHNITE; }
    PARAMETRIZE { base = SPECIES_LUGIA;              mega = SPECIES_LUGIA_MEGA;      item = ITEM_LUGIANITE; }
    PARAMETRIZE { base = SPECIES_GROUDON;            mega = SPECIES_GROUDON_MEGA;    item = ITEM_GROUDONITE; }
    PARAMETRIZE { base = SPECIES_KYOGRE;             mega = SPECIES_KYOGRE_MEGA;     item = ITEM_KYOGRITE; }
    PARAMETRIZE { base = SPECIES_REGIGIGAS;          mega = SPECIES_REGIGIGAS_MEGA;  item = ITEM_REGIGIGASITE; }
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

SINGLE_BATTLE_TEST("Tourmaline Megas: Rayquaza holding the Jade Orb undergoes Primal Reversion")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Item(ITEM_JADE_ORB); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RAYQUAZA_PRIMAL);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Megas: Phoenix Ash revives once with full HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_PHOENIX_ASH); HP(10); MaxHP(200); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        ABILITY_POPUP(player, ABILITY_PHOENIX_ASH);
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Megas: Phoenix Ash works only once per battle")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_PHOENIX_ASH); HP(1); MaxHP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(opponent, MOVE_TACKLE); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_PHOENIX_ASH);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        NOT ABILITY_POPUP(player, ABILITY_PHOENIX_ASH);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WOBBUFFET);
    }
}
