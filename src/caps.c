#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "pokemon.h"
#include "constants/opponents.h"


// Tourmaline: the level caps. The first milestone not yet reached gives the cap: its
// strongest Pokémon's level. A milestone is a badge or a beaten trainer (TRAINER_FLAG).
#define TRAINER_FLAG(trainer) TRAINER_FLAG_ID(trainer)
static const u32 sLevelCapFlagMap[][2] =
{
    {FLAG_BADGE01_GET,                        17}, // Serica (Mossgrove) or Roxanne
    {FLAG_BADGE02_GET,                        19}, // Brawly
    {FLAG_BADGE03_GET,                        24}, // Wattson
    {TRAINER_FLAG(TRAINER_MAXIE_MT_CHIMNEY),  25}, // the villain team on Mt. Chimney
    {FLAG_BADGE04_GET,                        29}, // Flannery
    {FLAG_BADGE05_GET,                        31}, // Norman
    {FLAG_BADGE06_GET,                        33}, // Winona
    {TRAINER_FLAG(TRAINER_MAXIE_MAGMA_HIDEOUT), 39}, // the villain team's hideout
    {FLAG_BADGE07_GET,                        42}, // Tate and Liza
    {TRAINER_FLAG(TRAINER_MAXIE_MOSSDEEP),    44}, // the space center
    {FLAG_BADGE08_GET,                        46}, // Juan
    {TRAINER_FLAG(TRAINER_SIDNEY),            49}, // Elite Four
    {TRAINER_FLAG(TRAINER_PHOEBE),            51},
    {TRAINER_FLAG(TRAINER_GLACIA),            53},
    {TRAINER_FLAG(TRAINER_DRAKE),             55},
    {FLAG_IS_CHAMPION,                        58}, // the Champion
};

u32 GetCurrentLevelCap(void)
{
    u32 i;

    if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
    {
        for (i = 0; i < ARRAY_COUNT(sLevelCapFlagMap); i++)
        {
            if (!FlagGet(sLevelCapFlagMap[i][0]))
                return sLevelCapFlagMap[i][1];
        }
    }
    else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
    {
        return VarGet(B_LEVEL_CAP_VARIABLE);
    }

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

// Tourmaline: the level "SCALE TO CAP" in the party menu raises a Pokémon to. Without a level
// cap in the config (B_LEVEL_CAP_TYPE), it is taken from the badges in sLevelCapFlagMap.
u32 Tourmaline_GetScaleLevelCap(void)
{
    u32 i;

    if (B_LEVEL_CAP_TYPE != LEVEL_CAP_NONE)
        return GetCurrentLevelCap();
    for (i = 0; i < ARRAY_COUNT(sLevelCapFlagMap); i++)
    {
        if (!FlagGet(sLevelCapFlagMap[i][0]))
            return sLevelCapFlagMap[i][1];
    }
    return MAX_LEVEL;
}
