#include "global.h"
#include "pokemon.h"
#include "move.h"
#include "data.h"
#include "string_util.h"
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

// Trainers who have another name in the German dialogue (dev_scripts/tourmaline/dialogue_de).
const u8 *Tourmaline_TrainerName(const u8 *name)
{
    static const u8 *const sNames[][2] =
    {
        {COMPOUND_STRING("ARCHIE"), COMPOUND_STRING("ADRIAN")},
        {COMPOUND_STRING("BRAWLY"), COMPOUND_STRING("KAMILLO")},
        {COMPOUND_STRING("BRENDAN"), COMPOUND_STRING("BRIX")},
        {COMPOUND_STRING("DEZ & LUKE"), COMPOUND_STRING("DESI & LUKAS")},
        {COMPOUND_STRING("DRAKE"), COMPOUND_STRING("DRAGAN")},
        {COMPOUND_STRING("FLANNERY"), COMPOUND_STRING("FLAVIA")},
        {COMPOUND_STRING("GLACIA"), COMPOUND_STRING("FROSINA")},
        {COMPOUND_STRING("GRUNT"), COMPOUND_STRING("RÜPEL")},
        {COMPOUND_STRING("JOHN"), COMPOUND_STRING("JOHANN")}, // in calls
        {COMPOUND_STRING("JOHN & JAY"), COMPOUND_STRING("JOHANN & JULIA")},
        {COMPOUND_STRING("MAXIE"), COMPOUND_STRING("MARC")},
        {COMPOUND_STRING("MAY"), COMPOUND_STRING("MAIKE")},
        {COMPOUND_STRING("PHOEBE"), COMPOUND_STRING("ANTONIA")},
        {COMPOUND_STRING("ROXANNE"), COMPOUND_STRING("FELIZIA")},
        {COMPOUND_STRING("SIDNEY"), COMPOUND_STRING("ULRICH")},
        {COMPOUND_STRING("STEVEN"), COMPOUND_STRING("TROY")},
        {COMPOUND_STRING("TATE&LIZA"), COMPOUND_STRING("BEN & SVENJA")},
        {COMPOUND_STRING("WALLACE"), COMPOUND_STRING("WASSILI")},
        {COMPOUND_STRING("WALLY"), COMPOUND_STRING("HEIKO")},
        {COMPOUND_STRING("WATTSON"), COMPOUND_STRING("WALTER")},
        {COMPOUND_STRING("WINONA"), COMPOUND_STRING("WIBKE")},
    };

    if (!Tourmaline_IsGerman())
        return name;
    for (u32 i = 0; i < ARRAY_COUNT(sNames); i++)
    {
        if (!StringCompare(name, sNames[i][0]))
            return sNames[i][1];
    }
    return name;
}
