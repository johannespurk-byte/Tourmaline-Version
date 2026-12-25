#include "global.h"
#include "data.h"
#include "event_data.h"
#include "script.h"
#include "tourmaline_difficulty.h"
#include "constants/battle.h"

// Tourmaline: the mode the player picked in Birch's speech is kept in SaveBlock2
enum DifficultyLevel GetCurrentDifficultyLevel(void)
{
#if TESTING
    if (B_VAR_DIFFICULTY)
        return VarGet(B_VAR_DIFFICULTY);
#endif
    switch (gSaveBlock2Ptr->tourmalineDifficulty)
    {
    case TM_DIFFICULTY_HARD:
        return DIFFICULTY_HARD;
    case TM_DIFFICULTY_EXTREME:
        return DIFFICULTY_EXTREME;
    default:
        return DIFFICULTY_NORMAL;
    }
}

void SetCurrentDifficultyLevel(enum DifficultyLevel desiredDifficulty)
{
#if TESTING
    if (B_VAR_DIFFICULTY)
    {
        if (desiredDifficulty > DIFFICULTY_MAX)
            desiredDifficulty = DIFFICULTY_MAX;
        VarSet(B_VAR_DIFFICULTY, desiredDifficulty);
        return;
    }
#endif
    if (desiredDifficulty >= DIFFICULTY_EXTREME)
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_EXTREME;
    else if (desiredDifficulty == DIFFICULTY_HARD)
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_HARD;
    else
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_NORMAL;
}

enum DifficultyLevel GetBattlePartnerDifficultyLevel(u16 partnerId)
{
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();

    if (partnerId > TRAINER_PARTNER(PARTNER_NONE))
        partnerId -= TRAINER_PARTNER(PARTNER_NONE);

    if (difficulty == DIFFICULTY_NORMAL)
        return DIFFICULTY_NORMAL;

    if (difficulty == DIFFICULTY_EXTREME && gBattlePartners[difficulty][partnerId].party == NULL)
        difficulty = DIFFICULTY_HARD;

    if (gBattlePartners[difficulty][partnerId].party == NULL)
        return DIFFICULTY_NORMAL;

    return difficulty;
}

enum DifficultyLevel GetTrainerDifficultyLevel(u16 trainerId)
{
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();

    if (difficulty == DIFFICULTY_NORMAL)
        return DIFFICULTY_NORMAL;

    // Tourmaline: EXTREME uses the HARD party when the trainer has no EXTREME one
    if (difficulty == DIFFICULTY_EXTREME && GetTrainerData(difficulty, trainerId)->party == NULL)
        difficulty = DIFFICULTY_HARD;

    if (GetTrainerData(difficulty, trainerId)->party == NULL)
        return DIFFICULTY_NORMAL;

    return difficulty;
}

void Script_IncreaseDifficulty(void)
{
    enum DifficultyLevel currentDifficulty;

    if (!B_VAR_DIFFICULTY)
        return;

    currentDifficulty = GetCurrentDifficultyLevel();

    if (currentDifficulty++ > DIFFICULTY_MAX)
        return;

    Script_RequestEffects(SCREFF_V1);
    Script_RequestWriteVar(B_VAR_DIFFICULTY);

    SetCurrentDifficultyLevel(currentDifficulty);
}

void Script_DecreaseDifficulty(void)
{
    enum DifficultyLevel currentDifficulty;

    if (!B_VAR_DIFFICULTY)
        return;

    currentDifficulty = GetCurrentDifficultyLevel();

    if (!currentDifficulty)
        return;

    Script_RequestEffects(SCREFF_V1);
    Script_RequestWriteVar(B_VAR_DIFFICULTY);

    SetCurrentDifficultyLevel(--currentDifficulty);
}

void Script_GetDifficulty(void)
{
    Script_RequestEffects(SCREFF_V1);
    gSpecialVar_Result = GetCurrentDifficultyLevel();
}

void Script_SetDifficulty(struct ScriptContext *ctx)
{
    enum DifficultyLevel desiredDifficulty = ScriptReadByte(ctx);

    Script_RequestEffects(SCREFF_V1);
    Script_RequestWriteVar(B_VAR_DIFFICULTY);

    SetCurrentDifficultyLevel(desiredDifficulty);
}
