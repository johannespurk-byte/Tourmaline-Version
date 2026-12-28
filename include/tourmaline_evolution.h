#ifndef GUARD_TOURMALINE_EVOLUTION_H
#define GUARD_TOURMALINE_EVOLUTION_H

void TmEvoFx_LoadColors(u16 species, bool32 isShiny);   // call after LoadEvoSparkleSpriteAndPal
void TmEvoFx_StartVortex(bool32 isTrade);               // the whirl of light behind the Pokémon
void TmEvoFx_StopVortex(void);
void TmEvoFx_SetGlow(u32 glow);                         // 0-256: how bright the whirl is to become
u8 TmEvoFx_Spin(u8 preEvoSpriteId, u8 postEvoSpriteId); // the Pokémon turns faster and faster and becomes the other one
void TmEvoFx_Ring(void);
void TmEvoFx_Burst(void);                               // light covers everything
void TmEvoFx_EndBurst(void);
void TmEvoFx_StarBurst(void);
void TmEvoFx_Glitter(void);                             // stars sink to the ground around the new Pokémon

#endif // GUARD_TOURMALINE_EVOLUTION_H
