#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Levitate gives the Flying type as a third type")
{
    GIVEN {
        PLAYER(SPECIES_BRONZONG) { Ability(ABILITY_LEVITATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT(gBattleMons[B_POSITION_PLAYER_LEFT].types[2] == TYPE_FLYING);
    }
}

SINGLE_BATTLE_TEST("Dragon Soul makes Dragon moves STAB", s16 damage)
{
    u32 ability;
    PARAMETRIZE { ability = ABILITY_INTIMIDATE; }
    PARAMETRIZE { ability = ABILITY_DRAGON_SOUL; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_CLAW); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}
