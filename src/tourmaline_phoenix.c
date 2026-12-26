#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_phoenix.h"
#include "tourmaline_trainer.h"
#include "constants/abilities.h"

// Tourmaline: the ability Phoenix Ash, see include/tourmaline_phoenix.h.

static EWRAM_DATA u8 sPhoenixUsed[NUM_BATTLE_SIDES] = {0}; // one bit per party slot
static EWRAM_DATA u8 sPhoenixPending = 0;                  // battler + 1, 0 = none

static const u8 sText_Phoenix_EN[] = _("{B_SCR_NAME_WITH_PREFIX} rose again\nfrom its ashes!");
static const u8 sText_Phoenix_DE[] = _("{B_SCR_NAME_WITH_PREFIX} erhebt sich\naus seiner Asche!");

void Tourmaline_PhoenixReset(void)
{
    sPhoenixUsed[B_SIDE_PLAYER] = 0;
    sPhoenixUsed[B_SIDE_OPPONENT] = 0;
    sPhoenixPending = 0;
}

// Called wherever a Pokemon loses HP (the same hit comes twice: for the HP bar, then for the
// real HP). The second time the damage is already below its HP.
s32 Tourmaline_PhoenixAdjustDamage(u32 battler, s32 damage)
{
    u32 side, bit;

    damage = Tourmaline_LastStandAdjustDamage(battler, damage); // "Last Stand:" in the party files
    if (damage <= 0 || damage < (s32)gBattleMons[battler].hp || gBattleMons[battler].hp == 0)
        return damage;
    if (GetBattlerAbility(battler) != ABILITY_PHOENIX_ASH)
        return damage;
    side = GetBattlerSide(battler);
    bit = 1u << gBattlerPartyIndexes[battler];
    if (sPhoenixUsed[side] & bit)
        return damage;
    sPhoenixUsed[side] |= bit;
    sPhoenixPending = battler + 1;
    return gBattleMons[battler].hp - 1;
}

bool32 Tourmaline_PhoenixPending(void)
{
    return sPhoenixPending != 0 && IsBattlerAlive(sPhoenixPending - 1);
}

// Starts the rise: returns the battler and sets up the healing.
u32 Tourmaline_PhoenixBegin(void)
{
    u32 battler = sPhoenixPending - 1;

    sPhoenixPending = 0;
    gBattleStruct->passiveHpUpdate[battler] = -(s32)(gBattleMons[battler].maxHP - gBattleMons[battler].hp);
    gLastUsedAbility = ABILITY_PHOENIX_ASH;
    return battler;
}

const u8 *Tourmaline_GetPhoenixBattleMessage(void)
{
    return TM_TEXT(sText_Phoenix_EN, sText_Phoenix_DE);
}
