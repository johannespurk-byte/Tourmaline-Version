#include "global.h"
#include "test/battle.h"
#include "battle_setup.h"
#include "data.h"
#include "item.h"
#include "malloc.h"
#include "event_data.h"
#include "tourmaline_boss.h"
#include "tourmaline_trainer.h"
#include "constants/flags.h"

// Tourmaline: the additional settings of the party files, src/tourmaline/trainer_extras.c.
// Seismic Toss from level 100 takes off exactly 100 HP.
#define HERO PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(900); MaxHP(900); Speed(100); Moves(MOVE_SEISMIC_TOSS, MOVE_CELEBRATE, MOVE_LEER, MOVE_DOUBLE_KICK); }
#define FOE(_hp, _max) OPPONENT(SPECIES_WOBBUFFET) { Level(100); HP(_hp); MaxHP(_max); Speed(1); Moves(MOVE_CELEBRATE, MOVE_TACKLE); }
#define HIT TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); }
#define WAIT TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
#define EFFECTS(...) .effects = (const struct TrainerEffectSetting[]) { __VA_ARGS__ }, .effectCount = ARRAY_COUNT(((const struct TrainerEffectSetting[]) { __VA_ARGS__ }))

static const struct TrainerEvent sEntry1_1 = { EFFECTS({ TRAINER_EFFECT_SUN, 3 }, { TRAINER_EFFECT_ELECTRIC_TERRAIN }, { TRAINER_EFFECT_TRICK_ROOM, TRAINER_EFFECT_ALWAYS },
    { TRAINER_EFFECT_REFLECT }, { TRAINER_EFFECT_LIGHT_SCREEN, 8 }, { TRAINER_EFFECT_AURORA_VEIL }, { TRAINER_EFFECT_TAILWIND }, { TRAINER_EFFECT_SAFEGUARD }) };
static const struct TrainerEvent sEntry2_1 = { EFFECTS({ TRAINER_EFFECT_MIST }, { TRAINER_EFFECT_STEALTH_ROCK }, { TRAINER_EFFECT_SPIKES, 3 }, { TRAINER_EFFECT_TOXIC_SPIKES, 2 },
    { TRAINER_EFFECT_STICKY_WEB }, { TRAINER_EFFECT_HEAL, 10 }, { TRAINER_EFFECT_FOCUS_ENERGY }, { TRAINER_EFFECT_AQUA_RING }) };
static const struct TrainerMonExtra sExtra1_1 = { .entry = &sEntry1_1 }, sExtra2_1 = { .entry = &sEntry2_1 };

SINGLE_BATTLE_TEST("Tourmaline trainers: every entry effect works, one after the other")
{
    bool32 second = FALSE;

    PARAMETRIZE { second = FALSE; }
    PARAMETRIZE { second = TRUE; }
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, second ? &sExtra2_1 : &sExtra1_1);
        HERO; FOE(500, 900);
    } WHEN {
        WAIT;
    } SCENE {
        if (second)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_MIST, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_STEALTH_ROCK, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SPIKES, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_TOXIC_SPIKES, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_STICKY_WEB, opponent);
            HP_BAR(opponent, damage: -90);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_FOCUS_ENERGY, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_AQUA_RING, opponent);
        }
        else
        {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TRICK_ROOM);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_REFLECT, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_LIGHT_SCREEN, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_AURORA_VEIL, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_TAILWIND, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SAFEGUARD, opponent);
        }
    } THEN {
        if (second)
        {
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].mistTimer, 4);
            EXPECT_EQ(gSideTimers[B_SIDE_PLAYER].spikesAmount + 0, 3);
            EXPECT_EQ(gSideTimers[B_SIDE_PLAYER].toxicSpikesAmount + 0, 2);
            EXPECT(IsHazardOnSide(B_SIDE_PLAYER, HAZARDS_STEALTH_ROCK));
            EXPECT(IsHazardOnSide(B_SIDE_PLAYER, HAZARDS_STICKY_WEB));
            EXPECT(!AreAnyHazardsOnSide(B_SIDE_OPPONENT));
            EXPECT_EQ(opponent->volatiles.criticalHitBoost + 0, CRIT_BOOST_TWO_STAGES);
            EXPECT(opponent->volatiles.aquaRing);
        }
        else
        {
            EXPECT(gBattleWeather & B_WEATHER_SUN);
            EXPECT_EQ(gBattleStruct->weatherDuration, 2);
            EXPECT_EQ(gFieldTimers.terrain + 0, B_TERRAIN_ELECTRIC);
            EXPECT_EQ(gFieldTimers.terrainTimer, 4);
            EXPECT(gFieldStatuses & STATUS_FIELD_TRICK_ROOM);
            EXPECT_EQ(gFieldTimers.trickRoomTimer, 0);
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].reflectTimer, 4);
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].lightscreenTimer, 7);
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].auroraVeilTimer, 4);
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].tailwindTimer, 3);
            EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].safeguardTimer, 4);
        }
    }
}

static const struct TrainerEvent sEntries[] =
{
    { EFFECTS({ TRAINER_EFFECT_RAIN }) }, { EFFECTS({ TRAINER_EFFECT_SUN }) }, { EFFECTS({ TRAINER_EFFECT_SANDSTORM }) }, { EFFECTS({ TRAINER_EFFECT_HAIL }) },
    { EFFECTS({ TRAINER_EFFECT_SNOW }) }, { EFFECTS({ TRAINER_EFFECT_FOG }) }, { EFFECTS({ TRAINER_EFFECT_THUNDERSTORM }) }, { EFFECTS({ TRAINER_EFFECT_AURORA }) },
    { EFFECTS({ TRAINER_EFFECT_ECLIPSE }) }, { EFFECTS({ TRAINER_EFFECT_GRASSY_TERRAIN }) }, { EFFECTS({ TRAINER_EFFECT_MISTY_TERRAIN }) }, { EFFECTS({ TRAINER_EFFECT_ELECTRIC_TERRAIN }) },
    { EFFECTS({ TRAINER_EFFECT_PSYCHIC_TERRAIN }) }, { EFFECTS({ TRAINER_EFFECT_TOXIC_TERRAIN }) }, { EFFECTS({ TRAINER_EFFECT_MAGMA_TERRAIN }) }, { EFFECTS({ TRAINER_EFFECT_WONDER_ROOM }) },
    { EFFECTS({ TRAINER_EFFECT_MAGIC_ROOM }) },
};

SINGLE_BATTLE_TEST("Tourmaline trainers: every weather, terrain and room can be set")
{
    static struct TrainerMonExtra sExtra;
    u32 n = 0;

    for (u32 j = 0; j < ARRAY_COUNT(sEntries); j++)
        PARAMETRIZE { n = j; }
    GIVEN {
        sExtra = (struct TrainerMonExtra) { .entry = &sEntries[n] };
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra);
        HERO; FOE(900, 900);
    } WHEN {
        WAIT;
    } THEN {
        EXPECT_EQ(gBattleWeather != 0, n < 9);
        EXPECT_EQ(gFieldTimers.terrain != 0, n >= 9 && n < 15);
        EXPECT_EQ((gFieldStatuses & (STATUS_FIELD_WONDER_ROOM | STATUS_FIELD_MAGIC_ROOM)) != 0, n >= 15);
    }
}

static const struct TrainerEvent sEntry_3 = { EFFECTS({ TRAINER_EFFECT_SPIKES }) };
static const struct TrainerMonExtra sAlways_3 = { .entry = &sEntry_3 }, sOnce_3 = { .entry = &sEntry_3, .entryOnce = TRUE };

SINGLE_BATTLE_TEST("Tourmaline trainers: entry effects come back with every switch, or only once")
{
    bool32 once = FALSE;

    PARAMETRIZE { once = FALSE; }
    PARAMETRIZE { once = TRUE; }
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(1, once ? &sOnce_3 : &sAlways_3);
        HERO; FOE(900, 900); FOE(900, 900);
    } WHEN {
        TURN { SWITCH(opponent, 1); }
        TURN { SWITCH(opponent, 0); }
        TURN { SWITCH(opponent, 1); }
    } THEN {
        EXPECT_EQ(gSideTimers[B_SIDE_PLAYER].spikesAmount + 0, once ? 1 : 2);
    }
}

static const struct TrainerEvent sPhases[] =
{
    { .belowHp = 80, .stages = { 0, -1, 1, 0, 0, 0, 0 }, EFFECTS({ TRAINER_EFFECT_RAIN }) },
    { .belowHp = 40, .ability = ABILITY_LEVITATE, .moves = { MOVE_TACKLE, MOVE_CELEBRATE }, EFFECTS({ TRAINER_EFFECT_HEAL, 50 }) },
};
static const struct TrainerMonExtra sExtra_4 = { .phases = sPhases, .phaseCount = 2 };

SINGLE_BATTLE_TEST("Tourmaline trainers: phases happen once each, in their order")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_4);
        HERO; FOE(500, 500);
    } WHEN {
        HIT; HIT; HIT;
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); } // the first move, now TACKLE
    } SCENE {
        HP_BAR(opponent, damage: 100);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponent);
        HP_BAR(opponent, damage: 100);
        HP_BAR(opponent, damage: 100);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponent);
        HP_BAR(opponent, damage: -250);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
    } THEN {
        EXPECT_EQ(opponent->hp, 350);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponent->ability, ABILITY_LEVITATE);
        EXPECT_EQ(opponent->moves[0], MOVE_TACKLE);
        EXPECT_EQ(opponent->moves[1], MOVE_CELEBRATE);
        EXPECT_EQ(opponent->moves[2], MOVE_NONE);
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
    }
}

static const struct TrainerEvent sPhases_5[] = { { .belowHp = 90, EFFECTS({ TRAINER_EFFECT_CURE }, { TRAINER_EFFECT_HEAL, 100 }) } };
static const struct TrainerMonExtra sExtra_5 = { .phases = sPhases_5, .phaseCount = 1 };

SINGLE_BATTLE_TEST("Tourmaline trainers: a phase also starts at the end of a turn, and never after the battle is won")
{
    bool32 beaten = FALSE;

    PARAMETRIZE { beaten = FALSE; }
    PARAMETRIZE { beaten = TRUE; }
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_5);
        HERO;
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); HP(beaten ? 100 : 460); MaxHP(500); Speed(1); Status1(STATUS1_POISON); Moves(MOVE_CELEBRATE); }
    } WHEN {
        if (beaten)
            TURN { MOVE(player, MOVE_SEISMIC_TOSS); }
        else
            WAIT;
    } SCENE {
        if (beaten)
        {
            HP_BAR(opponent, damage: 100);
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponent);
        }
    } THEN {
        if (!beaten)
        {
            EXPECT_EQ(opponent->hp, 500);
            EXPECT_EQ(opponent->status1, 0);
        }
    }
}

static const struct TrainerMonExtra sExtra_6 = { .lastStand = TRUE };

SINGLE_BATTLE_TEST("Tourmaline trainers: Last Stand survives one blow, with all its hits, but not the next")
{
    u32 move = MOVE_NONE;

    PARAMETRIZE { move = MOVE_SEISMIC_TOSS; }
    PARAMETRIZE { move = MOVE_DOUBLE_KICK; }
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_6);
        HERO; FOE(5, 500);
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        HP_BAR(opponent, hp: 0);
    }
}

static const struct TrainerEvent sPhases_7[] = { { .belowHp = 50, EFFECTS({ TRAINER_EFFECT_HEAL, 50 }) } };
static const struct TrainerMonExtra sExtra_7 = { .lastStand = TRUE, .phases = sPhases_7, .phaseCount = 1 };

SINGLE_BATTLE_TEST("Tourmaline trainers: Last Stand and a phase work together")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_7);
        HERO; FOE(100, 100);
    } WHEN {
        HIT;
    } SCENE {
        HP_BAR(opponent, damage: 99);
        HP_BAR(opponent, damage: -50);
    } THEN {
        EXPECT_EQ(opponent->hp, 51);
    }
}

static const struct TrainerMonExtra sExtra_8 = { .types = { TYPE_GHOST, TYPE_GHOST } };

SINGLE_BATTLE_TEST("Tourmaline trainers: own types replace those of the species, also after a switch")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_8);
        HERO; FOE(900, 900); FOE(900, 900);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 0); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->types[0], TYPE_GHOST);
        EXPECT_EQ(opponent->types[1], TYPE_GHOST);
    }
}

static const struct TrainerEvent sEntry_9 = { EFFECTS({ TRAINER_EFFECT_CLEAR_HAZARDS }, { TRAINER_EFFECT_HAZE }, { TRAINER_EFFECT_HEAL_TEAM, 50 }) };
static const struct TrainerMonExtra sExtra_9 = { .entry = &sEntry_9 };

SINGLE_BATTLE_TEST("Tourmaline trainers: Clear Hazards, Haze and Heal Team")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(1, &sExtra_9);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(100); Moves(MOVE_SPIKES, MOVE_SWORDS_DANCE); }
        FOE(100, 500); FOE(500, 500);
    } WHEN {
        TURN { MOVE(player, MOVE_SPIKES); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_SPIKES); }
    } THEN {
        EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].spikesAmount + 0, 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HP), 350);
    }
}

static const struct TrainerEvent sStart_10 = { EFFECTS({ TRAINER_EFFECT_STICKY_WEB }) };
static const struct TrainerExtra sPlain_10 = { .exp = 0 }, sHalf_10 = { .start = &sStart_10, .exp = 300 };

SINGLE_BATTLE_TEST("Tourmaline trainers: Start Effects happen once, Exp changes the experience")
{
    u32 exp = 0;

    PARAMETRIZE { exp = 0; }
    PARAMETRIZE { exp = 300; }
    GIVEN {
        Tourmaline_TestSetTrainerExtra(exp != 0 ? &sHalf_10 : &sPlain_10);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(100); Moves(MOVE_CELEBRATE); }
        FOE(900, 900);
    } WHEN {
        WAIT;
    } THEN {
        EXPECT_EQ(IsHazardOnSide(B_SIDE_PLAYER, HAZARDS_STICKY_WEB), exp != 0);
        EXPECT_EQ(Tourmaline_AdjustTrainerExp(B_BATTLER_1, 100), exp != 0 ? 300 : 100);
        EXPECT_EQ(Tourmaline_AdjustTrainerExp(B_BATTLER_0, 100), 100);
    }
}

static const struct TrainerMonExtra sExtra_11 = { .maxHp = 200 };
static const struct TrainerMon sParty[] =
{
    { .species = SPECIES_WOBBUFFET, .lvl = 20, .gender = TRAINER_MON_RANDOM_GENDER, .extra = &sExtra_11 },
    { .species = SPECIES_WOBBUFFET, .lvl = 15, .gender = TRAINER_MON_RANDOM_GENDER, .preHp = 50 },
};
static const struct TrainerExtra sMatch_11 = { .matchLevel = TRUE, .levelOffset = -5 };

TEST("Tourmaline trainers: Match Level lifts the whole team, Max HP and Pre HP count afterwards")
{
    struct Trainer trainer = { .party = sParty, .partySize = 2, .extra = &sMatch_11 };
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A], *mine = &gParties[B_TRAINER_PLAYER][0], plain;

    for (u32 level = 60; level != 0; level = (level == 60) ? 10 : 0) // with 10: the trainer is never weaker than in the file
    {
        ZeroPlayerPartyMons();
        CreateRandomMon(mine, SPECIES_WOBBUFFET, level);
        CreateNPCTrainerPartyFromTrainer(party, &trainer);
        Tourmaline_FinishTrainerParty(party, &trainer);
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_LEVEL), level == 60 ? 55 : 20);
        EXPECT_EQ(GetMonData(&party[1], MON_DATA_LEVEL), level == 60 ? 50 : 15);
        plain = party[0];
        CalculateMonStats(&plain);
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_MAX_HP), GetMonData(&plain, MON_DATA_MAX_HP) * 2);
        EXPECT_EQ(GetMonData(&party[0], MON_DATA_HP), GetMonData(&party[0], MON_DATA_MAX_HP));
        EXPECT_EQ(GetMonData(&party[1], MON_DATA_HP), GetMonData(&party[1], MON_DATA_MAX_HP) / 2);
    }
}

static const struct TrainerEvent sPhases_12[] = { { .belowHp = 50, EFFECTS({ TRAINER_EFFECT_REFLECT }) } };
static const struct TrainerEvent sEntry_12 = { EFFECTS({ TRAINER_EFFECT_TAILWIND }) };
static const struct TrainerMonExtra sExtra_12 = { .phases = sPhases_12, .phaseCount = 1, .entry = &sEntry_12 };

DOUBLE_BATTLE_TEST("Tourmaline trainers: phases and entry effects in a double battle")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(1, &sExtra_12);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(100); Moves(MOVE_SEISMIC_TOSS); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(50); }
        FOE(900, 900);
        FOE(200, 200);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SEISMIC_TOSS, target: opponentRight); MOVE(opponentLeft, MOVE_CELEBRATE); MOVE(opponentRight, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAILWIND, opponentRight);
        HP_BAR(opponentRight, damage: 100);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_RAID_PHASE, opponentRight);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REFLECT, opponentRight);
    }
}

static const struct TrainerEvent sPhases_Moves[] = { { .belowHp = 50, .moves = { MOVE_LEER, MOVE_TACKLE } } };
static const struct TrainerMonExtra sExtra_Moves = { .phases = sPhases_Moves, .phaseCount = 1 };

SINGLE_BATTLE_TEST("Tourmaline trainers: Phase Moves take the first slots and leave the other moves alone")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_Moves);
        HERO;
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); HP(500); MaxHP(1000); Speed(1); Moves(MOVE_CELEBRATE, MOVE_SURF, MOVE_TACKLE, MOVE_GROWL); }
    } WHEN {
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); } // the first slot, now LEER
    } THEN {
        EXPECT_EQ(opponent->moves[0], MOVE_LEER);
        EXPECT_EQ(opponent->moves[1], MOVE_TACKLE);
        EXPECT_EQ(opponent->moves[2], MOVE_SURF);
        EXPECT_EQ(opponent->moves[3], MOVE_GROWL);
    }
}

// CELEBRATE raises ATTACK and SP. ATK in this game: only the other stats tell something
static const struct TrainerEvent sEvery_13 = { .stages = { 0, 1 } };
static const struct TrainerExtra sTrainer_13 = { .every = &sEvery_13, .everyTurns = 2, .teamBoosts = { 0, 0, 1 } };
static const struct TrainerEvent sMonEvery_13 = { EFFECTS({ TRAINER_EFFECT_HEAL, 10 }) };
static const struct TrainerMonExtra sExtra_13 = { .every = &sMonEvery_13, .everyTurns = 3 };

SINGLE_BATTLE_TEST("Tourmaline trainers: Every happens again and again, Team Boosts at the start")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_13);
        Tourmaline_TestSetTrainerExtra(&sTrainer_13);
        HERO; FOE(500, 900);
    } WHEN {
        WAIT; WAIT; WAIT; WAIT;
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 2); // after turn 2 and 4
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->hp, 590);                                      // after turn 3
    }
}

static const struct TrainerEvent sLegacy_14 = { .stages = { 0, 0, 2 } }, sFinal_14 = { EFFECTS({ TRAINER_EFFECT_TAILWIND, 9 }), .text = COMPOUND_STRING("The last one!") };
static const struct TrainerMonExtra sExtra_14 = { .legacy = &sLegacy_14 };
static const struct TrainerExtra sTrainer_14 = { .final = &sFinal_14 };

SINGLE_BATTLE_TEST("Tourmaline trainers: a beaten Pokemon leaves its Legacy, Final comes with the last one")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_14);
        Tourmaline_TestSetTrainerExtra(&sTrainer_14);
        HERO; FOE(100, 900); FOE(100, 900); FOE(900, 900);
    } WHEN {
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); SEND_OUT(opponent, 1); }
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); SEND_OUT(opponent, 2); }
        WAIT;
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The last one!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAILWIND, opponent);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE); // only for the second one
        EXPECT(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_TAILWIND);
    }
}

static const struct TrainerMonExtra sExtra_15 = { .damageCap = 5, .immune = BOSS_IMMUNE_STATUS | BOSS_IMMUNE_STAT_DROPS };

SINGLE_BATTLE_TEST("Tourmaline trainers: Damage Cap and Immune")
{
    GIVEN {
        Tourmaline_TestSetTrainerMonExtra(0, &sExtra_15);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(900); MaxHP(900); Speed(100); Moves(MOVE_SEISMIC_TOSS, MOVE_LEER, MOVE_THUNDER_WAVE); }
        FOE(900, 900);
    } WHEN {
        HIT;
        TURN { MOVE(player, MOVE_LEER); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_THUNDER_WAVE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, damage: 45);
    } THEN {
        EXPECT_GE(opponent->hp, 810); // LEER hits as well in this game
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

static const enum Item sItems_16[] = { ITEM_LEFTOVERS, ITEM_LIFE_ORB };
static const enum Move sMoves_16[] = { MOVE_SURF, MOVE_FLAMETHROWER, MOVE_THUNDERBOLT };
static const struct TrainerMonExtra sExtra_16 = { .items = sItems_16, .itemCount = 2, .moves = sMoves_16, .moveCount = 3, .noEvolve = TRUE };
static const struct TrainerExtra sBest_16 = { .lead = TRAINER_LEAD_BEST, .badgeLevels = 2 };

TEST("Tourmaline trainers: Random Item, More Moves, Evolve, Badge Level and Lead")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    const struct TrainerMon mons[3] =
    {
        { .species = SPECIES_CHARMANDER, .gender = TRAINER_MON_RANDOM_GENDER, .lvl = 40, .moves = { MOVE_EMBER }, .extra = &sExtra_16 },
        { .species = SPECIES_SQUIRTLE, .gender = TRAINER_MON_RANDOM_GENDER, .lvl = 10, .moves = { MOVE_WATER_GUN } },
        { .species = SPECIES_BULBASAUR, .gender = TRAINER_MON_RANDOM_GENDER, .lvl = 10, .moves = { MOVE_VINE_WHIP } },
    };
    struct Trainer trainer = { .party = mons, .partySize = 3, .extra = &sBest_16 };
    u32 item, level;

    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_NUMEL, 10, 0, OTID_STRUCT_PLAYER_ID);
    FlagSet(FLAG_BADGE01_GET);
    CreateNPCTrainerPartyFromTrainer(party, &trainer);
    item = GetMonData(&party[0], MON_DATA_HELD_ITEM);
    EXPECT(item == ITEM_LEFTOVERS || item == ITEM_LIFE_ORB);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE1), MOVE_EMBER);
    EXPECT_NE(GetMonData(&party[0], MON_DATA_MOVE4), MOVE_NONE);
    EXPECT_NE(GetMonData(&party[0], MON_DATA_MOVE2), GetMonData(&party[0], MON_DATA_MOVE3));
    level = GetMonData(&party[1], MON_DATA_LEVEL);
    Tourmaline_FinishTrainerParty(party, &trainer);
    FlagClear(FLAG_BADGE01_GET);
    // water against Numel; BULBASAUR is the ace and stays the last one
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_SQUIRTLE);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_LEVEL), level + 2);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_CHARMANDER);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_BULBASAUR);
}
