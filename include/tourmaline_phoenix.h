#ifndef GUARD_TOURMALINE_PHOENIX_H
#define GUARD_TOURMALINE_PHOENIX_H

// Tourmaline: the ability Phoenix Ash (Mega Ho-Oh). Once per battle and Pokemon, damage that
// would make it faint leaves it at 1 HP; right after the move it rises again with full HP.

void Tourmaline_PhoenixReset(void);
s32 Tourmaline_PhoenixAdjustDamage(u32 battler, s32 damage);
bool32 Tourmaline_PhoenixPending(void);
u32 Tourmaline_PhoenixBegin(void);
const u8 *Tourmaline_GetPhoenixBattleMessage(void);

#endif // GUARD_TOURMALINE_PHOENIX_H
