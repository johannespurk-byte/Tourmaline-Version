#ifndef GUARD_TOURMALINE_MEGA_ABILITIES_H
#define GUARD_TOURMALINE_MEGA_ABILITIES_H

// Tourmaline: the abilities Phantom Mirage, X-Ray Eyes and Charged Web (src/tourmaline_mega_abilities.c)
void Tourmaline_MegaAbilitiesReset(void);
void Tourmaline_MirageOnSwitchIn(u32 battler);
bool32 Tourmaline_MirageEvades(u32 battlerAtk, u32 battlerDef, u32 move);
bool32 Tourmaline_ChargedWebOnSwitchIn(u32 battler);
bool32 Tourmaline_IsWebLocked(u32 side);
const u8 *Tourmaline_GetChargedWebMessage(void);

// Enlighten (the new Grass starters): a status move makes the next damaging move stronger
void Tourmaline_EnlightenAfterMove(u32 battler, u32 move);
bool32 Tourmaline_IsEnlightened(u32 battler);
void Tourmaline_EnlightenClear(u32 battler);

// Sound Cascade (the instrument dragons): every Sound move in a row is 20% stronger, up to 60%
void Tourmaline_CascadeAfterMove(u32 battler, u32 moveType);
u32 Tourmaline_CascadeCount(u32 battler);

#endif // GUARD_TOURMALINE_MEGA_ABILITIES_H
