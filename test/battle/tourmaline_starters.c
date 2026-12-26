#include "global.h"
#include "test/battle.h"

// Tourmaline: the new starters of Eternia, their Megas and their hidden abilities.

SINGLE_BATTLE_TEST("Tourmaline Starters: the final forms Mega Evolve with their own stones")
{
    u32 base, mega, item;
    PARAMETRIZE { base = SPECIES_ORACERVID; mega = SPECIES_ORACERVID_MEGA; item = ITEM_ORACERVIDITE; }
    PARAMETRIZE { base = SPECIES_FENRIGORE; mega = SPECIES_FENRIGORE_MEGA; item = ITEM_FENRIGORITE; }
    PARAMETRIZE { base = SPECIES_TOXOLOTL;   mega = SPECIES_TOXOLOTL_MEGA;   item = ITEM_TOXOLOTLITE; }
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

SINGLE_BATTLE_TEST("Tourmaline Starters: Mega Oracervid sets Psychic Terrain when it Mega Evolves")
{
    GIVEN {
        PLAYER(SPECIES_ORACERVID) { Item(ITEM_ORACERVIDITE); }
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
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_FERNAWN)[0].param, 16);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_FERNAWN)[0].targetSpecies, SPECIES_STAGLADE);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_STAGLADE)[0].targetSpecies, SPECIES_ORACERVID);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_KINDLUP)[0].targetSpecies, SPECIES_RIMEWULF);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_RIMEWULF)[0].param, 36);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_RIMEWULF)[0].targetSpecies, SPECIES_FENRIGORE);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_GILLKIN)[0].targetSpecies, SPECIES_AXOLURK);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_AXOLURK)[0].targetSpecies, SPECIES_TOXOLOTL);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Enlighten: a status move makes the next attack 1.5x stronger", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_OVERGROW; }
    PARAMETRIZE { ability = ABILITY_ENLIGHTEN; }
    GIVEN {
        PLAYER(SPECIES_ORACERVID) { Ability(ability); }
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
        PLAYER(SPECIES_ORACERVID) { Ability(ability); }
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
        OPPONENT(SPECIES_FENRIGORE) { Ability(ability); }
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
        PLAYER(SPECIES_FENRIGORE) { Ability(ABILITY_FROSTFIRE); }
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
        PLAYER(SPECIES_FENRIGORE) { Ability(ABILITY_FROSTFIRE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_SHARD); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FROSTFIRE);
    } THEN {
        EXPECT(opponent->status1 & STATUS1_BURN);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Venom Gills badly poisons attackers that make contact")
{
    PASSES_RANDOMLY(30, 100, RNG_POISON_POINT);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_TOXOLOTL) { Ability(ABILITY_VENOM_GILLS); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_VENOM_GILLS);
    } THEN {
        EXPECT(player->status1 & STATUS1_TOXIC_POISON);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Venom Gills: its Water moves can poison the target")
{
    PASSES_RANDOMLY(30, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_TOXOLOTL) { Ability(ABILITY_VENOM_GILLS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_VENOM_GILLS);
    } THEN {
        EXPECT(opponent->status1 & STATUS1_POISON);
    }
}

SINGLE_BATTLE_TEST("Tourmaline Eternia: types, evolutions and signature moves of the new lines")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(GetSpeciesType(SPECIES_STAGLADE, 1), TYPE_PSYCHIC);
        EXPECT_EQ(GetSpeciesType(SPECIES_RIMEWULF, 1), TYPE_ICE);
        EXPECT_EQ(GetSpeciesType(SPECIES_AXOLURK, 1), TYPE_POISON);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_TOXIKIT)[0].targetSpecies, SPECIES_STRAYVENN);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_STRAYVENN)[0].targetSpecies, SPECIES_BELLADONYX);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_HOOPLET)[0].targetSpecies, SPECIES_PHAROOPOE);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_CHIMELET)[0].targetSpecies, SPECIES_ARPEGGON);
        EXPECT_EQ(GetSpeciesEvolutions(SPECIES_ARPEGGON)[0].targetSpecies, SPECIES_CRESCENDRAKE);
        // level 0: learned on evolving
        EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_ORACERVID)[0].move, MOVE_FATEBLOOM);
        EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_FENRIGORE)[0].move, MOVE_RAGNAROK_FANG);
        EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_TOXOLOTL)[0].move, MOVE_ELIXIR_SURGE);
        EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_CRESCENDRAKE)[0].move, MOVE_GRAND_FINALE);
        EXPECT_EQ(GetSpeciesLevelUpLearnset(SPECIES_CRESCENDRAKE)[0].level, 0);
    }
}

// The cries of their own take a lot of space, P_MODIFIED_MEGA_CRIES switches them on: then no form may be without one
SINGLE_BATTLE_TEST("Tourmaline Eternia: every Mega, Gigantamax and Primal form has a cry")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        u32 species;
        for (species = 1; species < NUM_SPECIES; species++)
        {
            const struct SpeciesInfo *info = &gSpeciesInfo[species];
            if (!info->isMegaEvolution && !info->isGigantamax && !info->isPrimalReversion)
                continue;
            if (info->cryId == CRY_NONE || (P_MODIFIED_MEGA_CRIES && info->cryId == gSpeciesInfo[GetFormSpeciesId(species, 0)].cryId))
                Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, ":Lspecies %d has no cry", species);
        }
    }
}

SINGLE_BATTLE_TEST("Tourmaline Eternia: the two-typed signature moves count both types")
{
    enum Move move;
    u32 target;
    PARAMETRIZE { move = MOVE_FATEBLOOM;     target = SPECIES_MACHOP; }    // Psychic
    PARAMETRIZE { move = MOVE_RAGNAROK_FANG; target = SPECIES_BAGON; }     // Fire x0.5, Ice x2: neutral
    PARAMETRIZE { move = MOVE_GRAND_FINALE;  target = SPECIES_BAGON; }     // Dragon
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(target) { HP(900); MaxHP(900); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        // the tests run in German, the language of an empty save
        if (move != MOVE_RAGNAROK_FANG)
            MESSAGE("Das ist sehr effektiv!");
        else
            NOT MESSAGE("Das ist nicht sehr effektiv…");
    }
}

SINGLE_BATTLE_TEST("Tourmaline Eternia: Elixir Surge heals half of the damage")
{
    s16 damage, healed;
    GIVEN {
        PLAYER(SPECIES_TOXOLOTL) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ELIXIR_SURGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELIXIR_SURGE, player);
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.5), healed);
    }
}

DOUBLE_BATTLE_TEST("Tourmaline Eternia: Grand Finale strikes both foes")
{
    GIVEN {
        PLAYER(SPECIES_CRESCENDRAKE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_GRAND_FINALE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GRAND_FINALE, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Sound Cascade: Sound moves in a row grow stronger up to 60%")
{
    s16 dmg[5];
    GIVEN {
        ASSUME(GetMoveType(MOVE_HYPER_VOICE) == TYPE_SOUND);
        PLAYER(SPECIES_CRESCENDRAKE) { Ability(ABILITY_SOUND_CASCADE); SpAttack(80); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(9999); MaxHP(9999); SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &dmg[0]);
        HP_BAR(opponent, captureDamage: &dmg[1]);
        HP_BAR(opponent, captureDamage: &dmg[2]);
        HP_BAR(opponent, captureDamage: &dmg[3]);
        HP_BAR(opponent, captureDamage: &dmg[4]);
    } THEN {
        EXPECT_MUL_EQ(dmg[0], Q_4_12(1.2), dmg[1]);
        EXPECT_MUL_EQ(dmg[0], Q_4_12(1.4), dmg[2]);
        EXPECT_MUL_EQ(dmg[0], Q_4_12(1.6), dmg[3]);
        EXPECT_EQ(dmg[3], dmg[4]);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Sound Cascade: another move ends the chain")
{
    s16 dmg[2];
    GIVEN {
        PLAYER(SPECIES_CRESCENDRAKE) { Ability(ABILITY_SOUND_CASCADE); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(9999); MaxHP(9999); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_HYPER_VOICE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &dmg[0]);
        HP_BAR(opponent); // Splash does damage in Tourmaline
        HP_BAR(opponent, captureDamage: &dmg[1]);
    } THEN {
        EXPECT_EQ(dmg[0], dmg[1]);
    }
}
