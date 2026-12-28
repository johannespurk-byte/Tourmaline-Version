#ifndef GUARD_TOURMALINE_TRAINER_H
#define GUARD_TOURMALINE_TRAINER_H

// Tourmaline: the additional settings of the party files (src/tourmaline/trainer_extras.c)

struct Pokemon;
struct Trainer;
struct TrainerMon;
struct TrainerMonExtra;
struct TrainerExtra;

void Tourmaline_SetUpTrainerMon(struct Pokemon *party, u32 slot, const struct TrainerMon *trainerMon);
void Tourmaline_FinishTrainerParty(struct Pokemon *party, const struct Trainer *trainer);
void Tourmaline_TrainerExtrasReset(void);
void Tourmaline_ApplyTrainerMonTypes(u32 battler);
void Tourmaline_KeepTrainerMonHp(u32 battler, struct Pokemon *mon, u32 hp);
bool32 Tourmaline_TryTrainerMonBoosts(u32 battler);
bool32 Tourmaline_TryTrainerStart(void);
bool32 Tourmaline_TryTrainerMonEntry(u32 battler);
bool32 Tourmaline_TrainerMonEventPending(void);
bool32 Tourmaline_TrainerTurnEventPending(void);
bool32 Tourmaline_TrainerMonIsImmune(u32 battler, u32 immunity);
bool32 Tourmaline_TrainerMonNeverEvolves(struct Pokemon *mon);
u16 Tourmaline_GetOwnVictoryMusic(u16 trainerId);
s32 Tourmaline_LastStandAdjustDamage(u32 battler, s32 damage);
u32 Tourmaline_AdjustTrainerExp(u32 fainted, u32 exp);
void Tourmaline_HealBeforeTrainer(void);
void Tourmaline_HealAfterTrainer(void);
u32 Tourmaline_GetTrainerEnvironment(void);

#if TESTING
// for the next battle: extra for the opponent's Pokémon in that slot, trainer for the opponent itself
void Tourmaline_TestSetTrainerMonExtra(u32 slot, const struct TrainerMonExtra *extra);
void Tourmaline_TestSetTrainerExtra(const struct TrainerExtra *extra);
#endif

#endif // GUARD_TOURMALINE_TRAINER_H
