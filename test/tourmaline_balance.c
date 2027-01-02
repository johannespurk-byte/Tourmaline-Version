#include "global.h"
#include "battle.h"
#include "item.h"
#include "move.h"
#include "pokemon.h"
#include "test/battle.h"
#include "test/test.h"

// Tourmaline: the fourth balance pass (dev_scripts/tourmaline/rebalance4.py)

static const u16 sSenselessMoves[] =
{
    MOVE_MUD_SPORT, MOVE_WATER_SPORT, MOVE_FORESIGHT, MOVE_MIMIC, MOVE_BIDE, MOVE_ATTRACT, MOVE_TELEKINESIS, MOVE_EMBARGO,
    MOVE_SNATCH, MOVE_CAMOUFLAGE, MOVE_SECRET_POWER, MOVE_RETURN, MOVE_FRUSTRATION, MOVE_HIDDEN_POWER, MOVE_PRESENT, MOVE_LOCK_ON,
    MOVE_BARRAGE, MOVE_CONSTRICT, MOVE_SPITE, MOVE_DOUBLE_TEAM, MOVE_KINESIS, MOVE_FLASH,
};

TEST("Tourmaline: 100 TMs, each teaches another move that somebody can learn")
{
    u32 i, j, species, learners;

    EXPECT_EQ(NUM_TECHNICAL_MACHINES, 100);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM51), MOVE_SILK_SNARE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM61), MOVE_WILL_O_WISP);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM62), MOVE_FROST_WISP);
    for (i = 1; i <= NUM_TECHNICAL_MACHINES; i++)
    {
        enum Move move = GetTMHMMoveId(i);
        EXPECT_NE(move, MOVE_NONE);
        for (j = 1; j < i; j++)
            EXPECT_NE(move, GetTMHMMoveId(j));
        for (species = 1, learners = 0; species < NUM_SPECIES && learners < 5; species++)
        {
            if (IsSpeciesEnabled(species) && CanLearnTeachableMove(species, move))
                learners++;
        }
        EXPECT_EQ(learners, 5);
    }
}

TEST("Tourmaline: nobody learns the senseless moves by level")
{
    u32 species, i, j;

    for (species = 1; species < NUM_SPECIES; species++)
    {
        const struct LevelUpMove *learnset;
        if (!IsSpeciesEnabled(species))
            continue;
        learnset = GetSpeciesLevelUpLearnset(species);
        for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            for (j = 0; j < ARRAY_COUNT(sSenselessMoves); j++)
                EXPECT_NE(learnset[i].move, sSenselessMoves[j]);
        }
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Frost Wisp inflicts frostbite, which halves special damage", s16 damage)
{
    bool32 frost;
    PARAMETRIZE { frost = FALSE; }
    PARAMETRIZE { frost = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, frost ? MOVE_FROST_WISP : MOVE_CELEBRATE); MOVE(opponent, MOVE_SWIFT); }
    } SCENE {
        if (frost)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_FROST_WISP, player);
            STATUS_ICON(opponent, frostbite: TRUE);
        }
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Ice Shatter doubles against frostbite", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_SHATTER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(2.0), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: the new quick moves strike first")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FAIRY_DASH; }
    PARAMETRIZE { move = MOVE_WYRM_SNAP; }
    PARAMETRIZE { move = MOVE_QUICK_STING; }
    PARAMETRIZE { move = MOVE_MIND_FLASH; }
    PARAMETRIZE { move = MOVE_MUD_DASH; }
    PARAMETRIZE { move = MOVE_QUICK_VINE; }
    PARAMETRIZE { move = MOVE_EMBER_DASH; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, opponent);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Night Drain and Frost Drain give back half the damage")
{
    s16 damage, healed;
    enum Move move;
    PARAMETRIZE { move = MOVE_NIGHT_DRAIN; }
    PARAMETRIZE { move = MOVE_FROST_DRAIN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_MACHOP);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.5), healed);
    }
}

SINGLE_BATTLE_TEST("Tourmaline: Thunder Tail powers up Electric moves", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_STATIC; }
    PARAMETRIZE { ability = ABILITY_THUNDER_TAIL; }
    GIVEN {
        PLAYER(SPECIES_RAICHU) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDERBOLT); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GE(results[1].damage * 100, results[0].damage * 128); // 1.3, rounded several times
        EXPECT_LE(results[1].damage * 100, results[0].damage * 132);
    }
}

AI_SINGLE_BATTLE_TEST("Tourmaline: AI uses Frost Wisp against special attackers only")
{
    enum Move move;
    u32 species;
    bool32 uses;
    PARAMETRIZE { species = SPECIES_ALAKAZAM; move = MOVE_PSYCHIC; uses = TRUE; }
    PARAMETRIZE { species = SPECIES_MACHAMP; move = MOVE_ROCK_SLIDE; uses = FALSE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_OMNISCIENT);
        PLAYER(species) { Moves(move); }
        OPPONENT(SPECIES_BLISSEY) { Moves(MOVE_FROST_WISP, MOVE_POUND); }
    } WHEN {
        TURN { MOVE(player, move); EXPECT_MOVE(opponent, uses ? MOVE_FROST_WISP : MOVE_POUND); }
    }
}

TEST("Tourmaline: fully evolved Pokemon are strong enough")
{
    EXPECT_GE(GetSpeciesBaseSpeed(SPECIES_GARCHOMP_MEGA), GetSpeciesBaseSpeed(SPECIES_GARCHOMP));
    EXPECT_EQ(GetSpeciesType(SPECIES_RAICHU, 0), TYPE_ELECTRIC);
    EXPECT_EQ(GetSpeciesType(SPECIES_RAICHU, 1), TYPE_GROUND);
    EXPECT_EQ(GetSpeciesType(SPECIES_MEGANIUM, 1), TYPE_FAIRY);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MEGANIUM, 1), ABILITY_TRIAGE);
}
