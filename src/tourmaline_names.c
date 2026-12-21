#include "global.h"
#include "pokemon.h"
#include "move.h"
#include "tourmaline_lang.h"
#include "tourmaline_names.h"

// Tourmaline: pick German or English names.

const u8 *Tourmaline_GermanMoveName(u32 move)
{
    if (move < MOVES_COUNT_ALL && Tourmaline_IsGerman())
        return gTourmalineMoveNamesDe[move];
    return NULL;
}

const u8 *GetAbilityName(u32 ability)
{
    if (ability >= ABILITIES_COUNT)
        ability = ABILITY_NONE;
    if (Tourmaline_IsGerman() && gTourmalineAbilityNamesDe[ability] != NULL)
        return gTourmalineAbilityNamesDe[ability];
    return gAbilitiesInfo[ability].name;
}
