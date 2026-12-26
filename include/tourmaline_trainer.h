#ifndef GUARD_TOURMALINE_TRAINER_H
#define GUARD_TOURMALINE_TRAINER_H

// Tourmaline: the additional settings of the party files (src/tourmaline/trainer_extras.c)

struct TrainerMon;

void Tourmaline_SetUpTrainerMon(struct Pokemon *party, u32 slot, const struct TrainerMon *trainerMon);
bool32 Tourmaline_TryTrainerMonBoosts(u32 battler);
u32 Tourmaline_GetTrainerEnvironment(void);

#endif // GUARD_TOURMALINE_TRAINER_H
