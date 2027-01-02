#include "global.h"
#include "test/battle.h"

// Tourmaline: tests for the data-driven abilities and the reworked old ones.

SINGLE_BATTLE_TEST("Tourmaline: Mind Menace lowers the foe's Sp. Atk on entry")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_MIND_MENACE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_MIND_MENACE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Kindling boosts Fire moves by 50%", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_KINDLING; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(1.5), results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Ember Eater makes Fire moves heal")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_EMBER_EATER); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EMBER); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_EMBER_EATER);
    } THEN {
        EXPECT_GT(player->hp, 1);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Blaze boosts Fire moves by 30% at high HP and 80% in a pinch", s16 damage)
{
    u32 hp;
    PARAMETRIZE { hp = 300; }
    PARAMETRIZE { hp = 100; }
    GIVEN {
        PLAYER(SPECIES_CHARMANDER) { Ability(ABILITY_BLAZE); MaxHP(300); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage * 10, results[0].damage * 13);
        EXPECT_LT(results[1].damage * 10, results[0].damage * 15);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Truant can use Slack Off on the loafing turn without loafing after it")
{
    GIVEN {
        PLAYER(SPECIES_SLAKING) { Ability(ABILITY_TRUANT); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SLACK_OFF); }
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_POUND); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLACK_OFF, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, player);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Quick Start makes the user faster for five turns")
{
    GIVEN {
        PLAYER(SPECIES_REGIGIGAS) { Ability(ABILITY_SLOW_START); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(120); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Honey Gather heals at the end of the turn")
{
    GIVEN {
        PLAYER(SPECIES_COMBEE) { Ability(ABILITY_HONEY_GATHER); MaxHP(120); HP(60); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HONEY_GATHER);
    } THEN {
        EXPECT_EQ(player->hp, 70);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Ember Touch can burn on contact")
{
    PASSES_RANDOMLY(30, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_EMBER_TOUCH); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_EMBER_TOUCH);
        STATUS_ICON(opponent, burn: TRUE);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Momentum raises Speed after a KO")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_MOMENTUM); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_MOMENTUM);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Pure Spirit blocks status")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_PURE_SPIRIT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_THUNDER_WAVE); }
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}
