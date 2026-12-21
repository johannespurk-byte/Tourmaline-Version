#include "global.h"
#include "pokemon.h"
#include "move.h"
#include "constants/characters.h"
#include "tourmaline_lang.h"
#include "tourmaline_names.h"

// Tourmaline: pick German or English names.

const u8 *Tourmaline_GermanMoveName(u32 move)
{
    if (move < MOVES_COUNT_ALL && Tourmaline_IsGerman())
        return gTourmalineMoveNamesDe[move];
    return NULL;
}

const u8 *Tourmaline_GermanMoveDescription(u32 move)
{
    if (move < MOVES_COUNT_ALL && Tourmaline_IsGerman())
        return gTourmalineMoveDescsDe[move];
    return NULL;
}

const u8 *GetAbilityDescription(u32 ability)
{
    if (ability >= ABILITIES_COUNT)
        ability = ABILITY_NONE;
    if (Tourmaline_IsGerman() && gTourmalineAbilityDescsDe[ability] != NULL)
        return gTourmalineAbilityDescsDe[ability];
    return gAbilitiesInfo[ability].description;
}

const u8 *Tourmaline_SkipFontCode(const u8 *str)
{
    if (str != NULL && str[0] == EXT_CTRL_CODE_BEGIN && str[1] == EXT_CTRL_CODE_FONT)
        return str + 3;
    return str;
}

const u8 *GetAbilityName(u32 ability)
{
    if (ability >= ABILITIES_COUNT)
        ability = ABILITY_NONE;
    if (Tourmaline_IsGerman() && gTourmalineAbilityNamesDe[ability] != NULL)
        return gTourmalineAbilityNamesDe[ability];
    return gAbilitiesInfo[ability].name;
}
