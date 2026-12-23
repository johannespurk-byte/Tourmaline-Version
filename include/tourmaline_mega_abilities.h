#ifndef GUARD_TOURMALINE_MEGA_ABILITIES_H
#define GUARD_TOURMALINE_MEGA_ABILITIES_H

// Tourmaline: the abilities Phantom Mirage, X-Ray Eyes and Charged Web (src/tourmaline_mega_abilities.c)
void Tourmaline_MegaAbilitiesReset(void);
void Tourmaline_MirageOnSwitchIn(u32 battler);
bool32 Tourmaline_MirageEvades(u32 battlerAtk, u32 battlerDef, u32 move);
bool32 Tourmaline_ChargedWebOnSwitchIn(u32 battler);
bool32 Tourmaline_IsWebLocked(u32 side);
const u8 *Tourmaline_GetChargedWebMessage(void);

#endif // GUARD_TOURMALINE_MEGA_ABILITIES_H
