#ifndef GUARD_TOURMALINE_DIFFICULTY_H
#define GUARD_TOURMALINE_DIFFICULTY_H

// Tourmaline: the difficulty modes, picked in Birch's speech (SaveBlock2.tourmalineDifficulty).
// They map to the expansion's DIFFICULTY_NORMAL, DIFFICULTY_HARD and DIFFICULTY_EXTREME, so a
// trainer can have its own party per mode ("Difficulty: Hard" / "Difficulty: Extreme").
#define TM_DIFFICULTY_NORMAL  0
#define TM_DIFFICULTY_HARD    1
#define TM_DIFFICULTY_EXTREME 2

struct Pokemon;

void Tourmaline_ScaleTrainerParty(struct Pokemon *party);
void Tourmaline_SetTrainerMonLevel(struct Pokemon *mon, u32 level);
bool32 Tourmaline_TrainerBattleAllowsBag(void);
bool32 Tourmaline_IsMoveBanned(u32 battler, u32 move);
bool32 Tourmaline_IsAbilityBanned(u32 battler, u32 ability);
const u8 *Tourmaline_GetBannedMoveMessage(void);
u32 Tourmaline_GetPlayerMaxLevel(void);
u32 Tourmaline_GetWildLevel(void);
bool32 Tourmaline_BattleAllowsTeraAndDynamax(void);

#endif // GUARD_TOURMALINE_DIFFICULTY_H
