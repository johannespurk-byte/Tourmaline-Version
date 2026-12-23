#include "global.h"
#include "test/battle.h"

// Tourmaline: the new starters of Eternia, their Megas and their hidden abilities.

SINGLE_BATTLE_TEST("Tourmaline Starters: the final forms Mega Evolve with their own stones")
{
    u32 base, mega, item;
    PARAMETRIZE { base = SPECIES_MANDALOTUS; mega = SPECIES_MANDALOTUS_MEGA; item = ITEM_MANDALOTUSITE; }
    PARAMETRIZE { base = SPECIES_FROSTBLAZE; mega = SPECIES_FROSTBLAZE_MEGA; item = ITEM_FROSTBLAZITE; }
    PARAMETRIZE { base = SPECIES_TOXIRION;   mega = SPECIES_TOXIRION_MEGA;   item = ITEM_TOXIRIONITE; }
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

SINGLE_BATTLE_TEST("Tourmaline Starters: Mega Mandalotus sets Psychic Terrain when it Mega Evolves")
{
    GIVEN {
        PLAYER(SPECIES_MANDALOTUS) { Item(ITEM_MANDALOTUSITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_PSYCHIC_SURGE);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Starters: the starters evolve at level 16 and 36")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_LOTLING)[0].param, 16);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_LOTLING)[0].targetSpecies, SPECIES_LOTARI);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_LOTARI)[0].targetSpecies, SPECIES_MANDALOTUS);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_EMBERKIT)[0].targetSpecies, SPECIES_CINDERLYNX);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_CINDERLYNX)[0].param, 36);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_CINDERLYNX)[0].targetSpecies, SPECIES_FROSTBLAZE);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_FINNIP)[0].targetSpecies, SPECIES_REEFLANCE);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_REEFLANCE)[0].targetSpecies, SPECIES_TOXIRION);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Enlighten: a status move makes the next attack 1.5x stronger", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_OVERGROW; }
    PARAMETRIZE { ability = ABILITY_ENLIGHTEN; }
    GIVEN {
        PLAYER(SPECIES_MANDALOTUS) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Enlighten: only the first attack after the status move is boosted", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_OVERGROW; }
    PARAMETRIZE { ability = ABILITY_ENLIGHTEN; }
    GIVEN {
        PLAYER(SPECIES_MANDALOTUS) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Frostfire halves Fire and Ice damage", s16 damage)
{
    enum Ability ability;
    enum Move move;
    PARAMETRIZE { ability = ABILITY_BLAZE;     move = MOVE_EMBER; }
    PARAMETRIZE { ability = ABILITY_FROSTFIRE; move = MOVE_EMBER; }
    PARAMETRIZE { ability = ABILITY_BLAZE;     move = MOVE_ICE_SHARD; }
    PARAMETRIZE { ability = ABILITY_FROSTFIRE; move = MOVE_ICE_SHARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_FROSTBLAZE) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(0.5), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Frostfire: Fire moves can freeze the target")
{
    PASSES_RANDOMLY(20, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_FROSTBLAZE) { Ability(ABILITY_FROSTFIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_LASH); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FROSTFIRE);
    } THEN {
        EXPECT(opponent->status1 & (STATUS1_FREEZE | STATUS1_FROSTBITE));
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Frostfire: Ice moves can burn the target")
{
    PASSES_RANDOMLY(20, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_FROSTBLAZE) { Ability(ABILITY_FROSTFIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_SHARD); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FROSTFIRE);
    } THEN {
        EXPECT(opponent->status1 & STATUS1_BURN);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Venom Spines badly poisons attackers that make contact")
{
    PASSES_RANDOMLY(30, 100, RNG_POISON_POINT);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_TOXIRION) { Ability(ABILITY_VENOM_SPINES); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_VENOM_SPINES);
    } THEN {
        EXPECT(player->status1 & STATUS1_TOXIC_POISON);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Venom Spines: its Water moves can poison the target")
{
    PASSES_RANDOMLY(30, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_TOXIRION) { Ability(ABILITY_VENOM_SPINES); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_VENOM_SPINES);
    } THEN {
        EXPECT(opponent->status1 & STATUS1_POISON);
    }
}
