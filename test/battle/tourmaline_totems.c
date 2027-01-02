#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "tourmaline_boss.h"
#include "tourmaline_totem.h"
#include "constants/tourmaline_boss.h"
#include "constants/tourmaline_totems.h"

// Tourmaline: the totem battles. Seismic Toss from level 100 takes off exactly 100 HP.
#define TOTEM_LEFT gBattleMons[B_POSITION_OPPONENT_LEFT]
#define HERO PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(900); MaxHP(900); Speed(100); Moves(MOVE_SEISMIC_TOSS, MOVE_CELEBRATE, MOVE_LEER, MOVE_TOXIC); }
#define FOE(_hp, _max) OPPONENT(SPECIES_WOBBUFFET) { Level(100); HP(_hp); MaxHP(_max); Speed(1); Moves(MOVE_CELEBRATE); }
#define HIT TURN { MOVE(player, MOVE_SEISMIC_TOSS); MOVE(opponent, MOVE_CELEBRATE); }
#define WAIT TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }

static const struct TotemBattle sPlain = { .species = SPECIES_WOBBUFFET };

static u32 CountStages(const struct TotemBattle *totem)
{
    u32 i, n = 0;

    for (i = 0; i < MAX_BOSS_STAGES; i++)
        n += totem->stages[i].belowHp != 0 || totem->stages[i].lastStand;
    return n;
}

WILD_BATTLE_TEST("Tourmaline totems: every totem passes through its turning points and can be beaten")
{
    u32 totem = 0;
    const struct TotemBattle *data;

    for (u32 j = 0; j < TOTEM_COUNT; j++)
        PARAMETRIZE { totem = j; }
    data = Tourmaline_TestGetTotem(totem);
    // without its Berry: what it eats between two turning points would take one more hit
    GIVEN {
        Tourmaline_TestStartTotem(totem);
        PLAYER(SPECIES_MEW) { Level(100); HP(900); MaxHP(900); SpAttack(4000); Speed(200); Ability(ABILITY_NEUTRALIZING_GAS); Moves(MOVE_DARK_PULSE); }
        OPPONENT(data->species) { Level(30); HP(1000); MaxHP(1000); Speed(1); Item(GetItemPocket(data->heldItem) == POCKET_BERRIES ? ITEM_NONE : data->heldItem); Moves(MOVE_CELEBRATE); }
    } WHEN {
        for (u32 t = 0; t < CountStages(data); t++)
            TURN { MOVE(player, MOVE_DARK_PULSE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    } THEN {
        EXPECT(!Tourmaline_IsRaidActive());
        EXPECT_EQ(Tourmaline_TestGetStagesDone(), CountStages(data));
    }
}

WILD_BATTLE_TEST("Tourmaline totems: its weakness cracks the aura, once, and the next pulse fails")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET, .aura = { [STAT_SPDEF] = 1 }, .weakness = TYPE_WATER, .crackStages = 1, .crackStopsPulse = TRUE,
        .pulse = { .everyTurns = 1, .action = { .playerDamage = 10 } },
    };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); HP(900); MaxHP(900); Speed(100); Moves(MOVE_WATER_GUN, MOVE_CELEBRATE); }
        FOE(1000, 1000);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_WATER_GUN); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_CRACK, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_CRACK, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_WAVE, opponent);
    } THEN {
        EXPECT_EQ(TOTEM_LEFT.statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->hp, 810);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: it gets used to the same type")
{
    static const struct TotemBattle sTotem = { .species = SPECIES_WOBBUFFET, .adapt = 50 };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(1000, 1000);
    } WHEN {
        HIT; HIT;
    } SCENE {
        HP_BAR(opponent, damage: 100);
        HP_BAR(opponent, damage: 50);
    }
}

TEST("Tourmaline totems: the bag stays closed until it is beaten")
{
    static const struct TotemBattle sCatch = { .species = SPECIES_WOBBUFFET, .catchMode = BOSS_CATCH_RANDOM };

    Tourmaline_TestStartTotemData(&sCatch);
    EXPECT(!Tourmaline_BossAllowsBag());
    EXPECT(!Tourmaline_BossCatching());
    Tourmaline_TestEndBoss();
}

WILD_BATTLE_TEST("Tourmaline totems: the aura raises its stats at the start")
{
    static const struct TotemBattle sTotem = { .species = SPECIES_WOBBUFFET, .aura = { [STAT_DEF] = 2, [STAT_SPEED] = -1 } };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(500, 500);
    } WHEN {
        HIT;
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_AWAKEN, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SEISMIC_TOSS, player);
    } THEN {
        EXPECT_EQ(TOTEM_LEFT.statStages[STAT_DEF], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(TOTEM_LEFT.statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(TOTEM_LEFT.hp, 400);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: holdAtHp stops a hit at the mark, once")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .stages = { { .belowHp = 50, .holdAtHp = TRUE, .action = { .stats = { [STAT_DEF] = 1 } } } },
    };
    s16 dmg[2];
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(520, 1000);
    } WHEN {
        HIT; HIT;
    } SCENE {
        HP_BAR(opponent, captureDamage: &dmg[0]);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_STAGE, opponent);
        HP_BAR(opponent, captureDamage: &dmg[1]);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_STAGE, opponent);
    } THEN {
        EXPECT_EQ(dmg[0], 20);
        EXPECT_EQ(dmg[1], 100);
        EXPECT_EQ(TOTEM_LEFT.hp, 400);
        EXPECT_EQ(TOTEM_LEFT.statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: last stand, heal, then it can be beaten")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .stages = { { .lastStand = TRUE, .action = { .healPercent = 20 } } },
    };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(50, 400);
    } WHEN {
        HIT;
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_STAGE, opponent);
        HP_BAR(opponent, hp: 81);
        HP_BAR(opponent, hp: 0);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_VICTORY, opponent);
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_WON);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: the shield takes hits and shatters")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .opening = { .shield = 50, .shieldHits = 2 },
    };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(1000, 1000);
    } WHEN {
        HIT; HIT; HIT;
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_SHIELD, opponent);
        HP_BAR(opponent, damage: 50);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_SHATTER, opponent);
        HP_BAR(opponent, damage: 50);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_SHATTER, opponent);
        HP_BAR(opponent, damage: 100);
    } THEN {
        EXPECT_EQ(TOTEM_LEFT.hp, 800);
        EXPECT_EQ(Tourmaline_TestGetShield(), 0);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: the damage cap holds for every hit, also for equal ones")
{
    static const struct TotemBattle sTotem = { .species = SPECIES_WOBBUFFET, .damageCap = 6 };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(1000, 1000);
    } WHEN {
        HIT; HIT; HIT;
    } SCENE {
    } THEN {
        EXPECT_EQ(TOTEM_LEFT.hp, 820);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: the shield counts every strike of a multi-hit move")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .opening = { .shield = 90, .shieldHits = 2 },
    };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(100); Moves(MOVE_DOUBLE_KICK); }
        FOE(1000, 1000);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_SHATTER, opponent);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: the aura pulses every other turn and never makes a Pokemon faint")
{
    u32 hp, left;
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .pulse = { .everyTurns = 2, .action = { .playerDamage = 10, .playerStatus = BOSS_STATUS_PARALYSIS, .playerStats = { [STAT_DEF] = -1 } } },
    };
    PARAMETRIZE { hp = 500; left = 450; }
    PARAMETRIZE { hp = 5;   left = 1; }
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HP(hp); MaxHP(500); Speed(100); Moves(MOVE_SPLASH, MOVE_SWORDS_DANCE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); Moves(MOVE_SWORDS_DANCE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SWORDS_DANCE); }
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SWORDS_DANCE); }
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SWORDS_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_PULSE, player);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_PULSE, player);
    } THEN {
        EXPECT_EQ(player->hp, left);
        EXPECT(player->status1 & STATUS1_PARALYSIS);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: atTurn starts weather, terrain, room, ability and a new form")
{
    static const struct TotemBattle sTotem =
    {
        .species = SPECIES_WOBBUFFET,
        .stages = { { .atTurn = 2, .action = {
            .weather = BOSS_WEATHER_RAIN, .terrain = BOSS_TERRAIN_MISTY, .room = BOSS_ROOM_TRICK,
            .ability = ABILITY_LEVITATE, .species = SPECIES_SNORLAX, .heldItem = ITEM_LEFTOVERS } } },
    };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(500, 500);
    } WHEN {
        WAIT; WAIT;
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_STAGE, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TM_TOTEM_STAGE, opponent);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
        EXPECT(gFieldTimers.terrain == B_TERRAIN_MISTY);
        EXPECT(gFieldStatuses & STATUS_FIELD_TRICK_ROOM);
        EXPECT_EQ(TOTEM_LEFT.species, SPECIES_SNORLAX);
        EXPECT_EQ(TOTEM_LEFT.ability, ABILITY_LEVITATE);
        EXPECT_EQ(TOTEM_LEFT.item, ITEM_LEFTOVERS);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: immunities stop status and lowered stats")
{
    bool32 immune;
    static const struct TotemBattle sTotem = { .species = SPECIES_WOBBUFFET, .immune = BOSS_IMMUNE_STATUS | BOSS_IMMUNE_STAT_DROPS };
    PARAMETRIZE { immune = FALSE; }
    PARAMETRIZE { immune = TRUE; }
    GIVEN {
        Tourmaline_TestStartTotemData(immune ? &sTotem : &sPlain);
        HERO; FOE(500, 500);
    } WHEN {
        TURN { MOVE(player, MOVE_LEER); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TOXIC, hit: TRUE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    } THEN {
        EXPECT_EQ(TOTEM_LEFT.statStages[STAT_DEF], DEFAULT_STAT_STAGE - (immune ? 0 : 1));
        EXPECT_EQ((TOTEM_LEFT.status1 & STATUS1_TOXIC_POISON) != 0, !immune);
    }
}

WILD_BATTLE_TEST("Tourmaline totems: the turn limit ends the battle without a win")
{
    static const struct TotemBattle sTotem = { .species = SPECIES_WOBBUFFET, .turnLimit = 2 };
    GIVEN {
        Tourmaline_TestStartTotemData(&sTotem);
        HERO; FOE(500, 500);
    } WHEN {
        WAIT; WAIT;
    } SCENE {
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_TELEPORTED);
    }
}

WILD_BATTLE_TEST("Tourmaline totems survive the player's switch-in abilities")
{
    u32 ability = 0;
    static const u16 sAbilities[] = {
        ABILITY_INTIMIDATE, ABILITY_DRIZZLE, ABILITY_ELECTRIC_SURGE, ABILITY_TRACE, ABILITY_IMPOSTER, ABILITY_PRESSURE,
        ABILITY_DOWNLOAD, ABILITY_FRISK, ABILITY_NEUTRALIZING_GAS, ABILITY_ECLIPSE_CALL, ABILITY_ILLUSION, ABILITY_DELTA_STREAM,
    };
    for (u32 k = 0; k < ARRAY_COUNT(sAbilities); k++)
        PARAMETRIZE { ability = sAbilities[k]; }
    GIVEN {
        Tourmaline_TestStartTotem(TOTEM_GENGAR);
        PLAYER(SPECIES_MEW) { Level(30); Ability(ability); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_GENGAR) { Level(15); Item(ITEM_GENGARITE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
    }
}

TEST("Tourmaline totems: a win from the old raid slot moves over once")
{
    memset(gSaveBlock1Ptr->tourmalineTotemBits, 0, sizeof(gSaveBlock1Ptr->tourmalineTotemBits));
    gSaveBlock1Ptr->tourmalineRaidBits[0] = 1 << 5;
    Tourmaline_MoveOldTotemWin();
    EXPECT_EQ(gSaveBlock1Ptr->tourmalineRaidBits[0], 0);
    EXPECT_EQ(gSaveBlock1Ptr->tourmalineTotemBits[0], 1);
    EXPECT(Tourmaline_IsTotemBeaten(TOTEM_GENGAR));
    // a new raid number 5 is not touched any more
    gSaveBlock1Ptr->tourmalineRaidBits[0] = 1 << 5;
    Tourmaline_MoveOldTotemWin();
    EXPECT_EQ(gSaveBlock1Ptr->tourmalineRaidBits[0], 1 << 5);
}

TEST("Tourmaline totems: a win is saved, gives nothing and cannot be repeated")
{
    u32 money = GetMoney(&gSaveBlock1Ptr->money);

    memset(gSaveBlock1Ptr->tourmalineTotemBits, 0, sizeof(gSaveBlock1Ptr->tourmalineTotemBits));
    gSaveBlock1Ptr->tourmalineRaidBits[0] = 0;
    ClearBag();
    Tourmaline_TestFinishTotem(TOTEM_GENGAR, FALSE);
    EXPECT(!Tourmaline_FinishTotem());
    EXPECT(!Tourmaline_IsTotemBeaten(TOTEM_GENGAR));
    Tourmaline_TestFinishTotem(TOTEM_GENGAR, TRUE);
    EXPECT(Tourmaline_FinishTotem());
    EXPECT(Tourmaline_IsTotemBeaten(TOTEM_GENGAR));
    EXPECT(!CheckBagHasItem(ITEM_GENGARITE, 1));
    EXPECT(!CheckBagHasItem(ITEM_PP_MAX, 1));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), money);
    EXPECT(!Tourmaline_FinishTotem());
    Tourmaline_TestEndBoss();
}
