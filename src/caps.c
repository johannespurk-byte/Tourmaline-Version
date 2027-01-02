#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "data.h"
#include "difficulty.h"
#include "pokemon.h"
#include "constants/opponents.h"


// Tourmaline: the level cap is the strongest Pokémon of the next boss trainer, on the difficulty that is being played.
// The levels come from the teams themselves (dev_scripts/tourmaline/trainers/own.py), so a changed team changes its cap.
// A boss is done as soon as the variable (or, below VARS_START, the flag) has reached the value. In order of the story:
struct LevelCap
{
    u16 doneId;
    u16 doneValue;
    u16 trainer;
};

static const struct LevelCap sLevelCaps[] =
{
    {VAR_CORALIA_LAB,    3, TRAINER_ISLE_CORVIN_1},   // both rivals in the LAB
    {VAR_CORALIA_LAB,    4, TRAINER_ISLE_CORVIN_2},   // CORVIN in MOSSGROVE
    {VAR_CORALIA_TRIAL,  1, TRAINER_ISLE_SILVAN},     // SILVAN, before the totem trial
    {FLAG_BADGE01_GET,   1, TRAINER_ISLE_SERICA},     // the GYM of MOSSGROVE
    {VAR_CORALIA_TOWER,  3, TRAINER_ISLE_LINNEA},     // LINNEA at the lighthouse
    {VAR_CORALIA_TOWER,  9, TRAINER_ISLE_HELIO},      // SOLARA and HELIO on its roof
    {VAR_FROST_STORY,    2, TRAINER_ISLE_EIRA},       // EIRA in the hut on the FROSTHORN
    {VAR_FROST_STORY,    7, TRAINER_ISLE_EINAR},      // the GYM of FIRNHEIM
    {VAR_FROST_STORY,    8, TRAINER_ISLE_LINNEA_2},   // LINNEA in front of it
    {VAR_CORALIA_NIGHT,  2, TRAINER_ISLE_NYX},        // NYX on the beach
    {VAR_CORALIA_TOWER, 15, TRAINER_ISLE_CORVIN_3},   // CORVIN at the pier
};

// after the last boss there is so far; grows with the difficulty like the teams do
#define LEVEL_CAP_AFTER_LAST_BOSS 28

static bool32 IsLevelCapPassed(const struct LevelCap *cap)
{
    if (cap->doneId >= VARS_START)
        return VarGet(cap->doneId) >= cap->doneValue;
    return FlagGet(cap->doneId);
}

static u32 GetStoryLevelCap(void)
{
    u32 i, level = 0;
    const struct Trainer *trainer;

    // from the end: who has passed a later boss has passed the earlier ones, too (saved games from older versions)
    for (i = ARRAY_COUNT(sLevelCaps); i > 0 && !IsLevelCapPassed(&sLevelCaps[i - 1]); i--)
        ;
    if (i == ARRAY_COUNT(sLevelCaps))
        return LEVEL_CAP_AFTER_LAST_BOSS + (GetCurrentDifficultyLevel() == DIFFICULTY_HARD ? 1 : GetCurrentDifficultyLevel() > DIFFICULTY_HARD ? 2 : 0);

    trainer = GetTrainerStructFromId(sLevelCaps[i].trainer);
    for (i = 0; i < trainer->partySize; i++)
        level = max(level, trainer->party[i].lvl);
    return level;
}

u32 GetCurrentLevelCap(void)
{
    if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
        return GetStoryLevelCap();
    else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
        return VarGet(B_LEVEL_CAP_VARIABLE);

    return MAX_LEVEL;
}

u32 GetSoftLevelCapExpValue(u32 level, u32 expValue)
{
    static const u32 sExpScalingDown[5] = { 4, 8, 16, 32, 64 };
    static const u32 sExpScalingUp[5]   = { 16, 8, 4, 2, 1 };

    u32 levelDifference;
    u32 currentLevelCap = GetCurrentLevelCap();

    if (B_EXP_CAP_TYPE == EXP_CAP_NONE)
        return expValue;

    if (level < currentLevelCap)
    {
        if (B_LEVEL_CAP_EXP_UP)
        {
            levelDifference = currentLevelCap - level;
            if (levelDifference > ARRAY_COUNT(sExpScalingUp) - 1)
                return expValue + (expValue / sExpScalingUp[ARRAY_COUNT(sExpScalingUp) - 1]);
            else
                return expValue + (expValue / sExpScalingUp[levelDifference]);
        }
        else
        {
            return expValue;
        }
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_HARD)
    {
        return 0;
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_SOFT)
    {
        levelDifference = level - currentLevelCap;
        if (levelDifference > ARRAY_COUNT(sExpScalingDown) - 1)
            return expValue / sExpScalingDown[ARRAY_COUNT(sExpScalingDown) - 1];
        else
            return expValue / sExpScalingDown[levelDifference];
    }
    else
    {
       return expValue;
    }
}

u32 GetCurrentEVCap(void)
{
    static const u16 sEvCapFlagMap[][2] = {
        // Define EV caps for each milestone
        {FLAG_BADGE01_GET, MAX_TOTAL_EVS *  1 / 17},
        {FLAG_BADGE02_GET, MAX_TOTAL_EVS *  3 / 17},
        {FLAG_BADGE03_GET, MAX_TOTAL_EVS *  5 / 17},
        {FLAG_BADGE04_GET, MAX_TOTAL_EVS *  7 / 17},
        {FLAG_BADGE05_GET, MAX_TOTAL_EVS *  9 / 17},
        {FLAG_BADGE06_GET, MAX_TOTAL_EVS * 11 / 17},
        {FLAG_BADGE07_GET, MAX_TOTAL_EVS * 13 / 17},
        {FLAG_BADGE08_GET, MAX_TOTAL_EVS * 15 / 17},
        {FLAG_IS_CHAMPION, MAX_TOTAL_EVS},
    };

    if (B_EV_CAP_TYPE == EV_CAP_FLAG_LIST)
    {
        for (u32 evCap = 0; evCap < ARRAY_COUNT(sEvCapFlagMap); evCap++)
        {
            if (!FlagGet(sEvCapFlagMap[evCap][0]))
                return sEvCapFlagMap[evCap][1];
        }
    }
    else if (B_EV_CAP_TYPE == EV_CAP_VARIABLE)
    {
        return VarGet(B_EV_CAP_VARIABLE);
    }
    else if (B_EV_CAP_TYPE == EV_CAP_NO_GAIN)
    {
        return 0;
    }

    return MAX_TOTAL_EVS;
}

// Tourmaline: the level "SCALE TO CAP" in the party menu raises a Pokémon to, also without a level cap in the config
u32 Tourmaline_GetScaleLevelCap(void)
{
    if (B_LEVEL_CAP_TYPE != LEVEL_CAP_NONE)
        return GetCurrentLevelCap();
    return GetStoryLevelCap();
}
