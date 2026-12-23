#include "global.h"
#include "test/battle.h"

// Tourmaline: new terrains and weathers.

SINGLE_BATTLE_TEST("Toxic Terrain hurts grounded Pokemon that are not Poison or Steel by 1/12")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER) { Ability(ABILITY_TOXIC_SURGE); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(480); MaxHP(480); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TOXIC_SURGE);
        HP_BAR(opponent, damage: 40);
        NOT HP_BAR(player);
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_TOXIC);
    }
}

SINGLE_BATTLE_TEST("Toxic Terrain boosts Poison moves by 30%", s16 damage)
{
    u32 ability;
    PARAMETRIZE { ability = ABILITY_STICKY_HOLD; }
    PARAMETRIZE { ability = ABILITY_TOXIC_SURGE; }
    GIVEN {
        PLAYER(SPECIES_GRIMER) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SLUDGE_BOMB); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.3), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Magma Terrain halves Water moves against grounded targets", s16 damage)
{
    u32 ability;
    PARAMETRIZE { ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { ability = ABILITY_MAGMA_SURGE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_HEATRAN) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_SURF); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Magma Terrain heals Fire types by 1/16 each turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_HEATRAN) { Ability(ABILITY_MAGMA_SURGE); HP(100); MaxHP(320); }
    } WHEN {
        TURN {}
    } SCENE {
        HP_BAR(opponent, damage: -20);
    }
}

SINGLE_BATTLE_TEST("Thunderstorm hurts non-Electric, Ground or Steel types by 1/16")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU) { Ability(ABILITY_STORM_BRINGER); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(320); MaxHP(320); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_STORM_BRINGER);
        HP_BAR(opponent, damage: 20);
        NOT HP_BAR(player);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_TM_THUNDERSTORM);
    }
}

SINGLE_BATTLE_TEST("Aurora heals every Pokemon by 1/16 each turn")
{
    GIVEN {
        PLAYER(SPECIES_CLEFABLE) { Ability(ABILITY_AURORA_GLOW); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(10); MaxHP(320); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_AURORA_GLOW);
        HP_BAR(opponent, damage: -20);
    }
}

SINGLE_BATTLE_TEST("Eclipse turns Weather Ball into a Ghost move and boosts it")
{
    GIVEN {
        PLAYER(SPECIES_GENGAR) { Ability(ABILITY_ECLIPSE_CALL); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WEATHER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WEATHER_BALL, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_TM_ECLIPSE);
    }
}

SINGLE_BATTLE_TEST("Forecast turns Castform into its form for each new weather")
{
    u32 ability, species;
    enum Type type;
    PARAMETRIZE { ability = ABILITY_STORM_BRINGER; species = SPECIES_CASTFORM_STORMY;  type = TYPE_ELECTRIC; }
    PARAMETRIZE { ability = ABILITY_AURORA_GLOW;   species = SPECIES_CASTFORM_AURORA;  type = TYPE_FAIRY; }
    PARAMETRIZE { ability = ABILITY_ECLIPSE_CALL;  species = SPECIES_CASTFORM_ECLIPSE; type = TYPE_GHOST; }
    PARAMETRIZE { ability = ABILITY_SAND_STREAM;   species = SPECIES_CASTFORM_SANDY;   type = TYPE_ROCK; }
    GIVEN {
        PLAYER(SPECIES_CASTFORM) { Ability(ABILITY_FORECAST); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); }
    } WHEN {
        TURN {}
    } THEN {
        EXPECT(gBattleMons[B_POSITION_PLAYER_LEFT].species == species);
        EXPECT(gBattleMons[B_POSITION_PLAYER_LEFT].types[0] == type);
    }
}

SINGLE_BATTLE_TEST("Storm Call starts a thunderstorm")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STORM_CALL); }
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_TM_THUNDERSTORM);
    }
}

SINGLE_BATTLE_TEST("Acid Strike strikes first on Toxic Terrain")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER) { Ability(ABILITY_TOXIC_SURGE); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_STRIKE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ACID_STRIKE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("Magma Wave is 50% stronger on Magma Terrain", s16 damage)
{
    u32 ability;
    PARAMETRIZE { ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { ability = ABILITY_MAGMA_SURGE; }
    GIVEN {
        PLAYER(SPECIES_HEATRAN) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_MAGMA_WAVE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.95), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Magic Room makes status moves always hit")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_MAGIC_ROOM); }
        TURN { MOVE(player, MOVE_HYPNOSIS); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPNOSIS, player);
    }
}
