#ifndef GUARD_TOURMALINE_ISLAND_H
#define GUARD_TOURMALINE_ISLAND_H

bool32 Tourmaline_ShowsWildPokemon(void);
void Tourmaline_RemoveStabMoves(struct Pokemon *mon);
u16 Tourmaline_GetRivalTeam(u16 trainerNum);
enum Species Tourmaline_GetRivalSpecies(u32 trainerPic, enum Species species);
void Tourmaline_SetCampfire(void);
void Tourmaline_UpdateCampfire(void);
void Tourmaline_LeaveOldIsland(void);
bool32 Tourmaline_IsAlwaysNight(void);
bool32 Tourmaline_IsNightFireOut(void);
// src/tourmaline/trial.c
bool32 Tourmaline_IsTrialRunning(void);
void Tourmaline_CheckTrial(void);

#endif // GUARD_TOURMALINE_ISLAND_H
