import sys
def patch(p, old, new):
    s = open(p, encoding='utf-8').read()
    if s.count(old) != 1:
        sys.exit('%s: %r found %d times' % (p, old[:60], s.count(old)))
    open(p, 'w', encoding='utf-8').write(s.replace(old, new))
patch('src/pokemon.c', '#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_names.h"\n#include "tourmaline_lang.h"\n')
patch('src/pokemon.c', '''    if (gSpeciesInfo[species].speciesName[0] == 0)
        return gSpeciesInfo[SPECIES_NONE].speciesName;
    return gSpeciesInfo[species].speciesName;''', '''    if (gSpeciesInfo[species].speciesName[0] == 0)
        return gSpeciesInfo[SPECIES_NONE].speciesName;
    if (Tourmaline_IsGerman() && gTourmalineSpeciesNamesDe[species] != NULL)
        return gTourmalineSpeciesNamesDe[species];
    return gSpeciesInfo[species].speciesName;''')
patch('src/item.c', '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_names.h"\n')
patch('src/item.c', '''    return name == NULL ? gQuestionMarksItemName : name;
}''', '''    if (Tourmaline_IsGerman() && itemId < ITEMS_COUNT && gTourmalineItemNamesDe[itemId] != NULL)
        return gTourmalineItemNamesDe[itemId];

    return name == NULL ? gQuestionMarksItemName : name;
}''')
patch('src/item.c', '''    if (quantity == 1)
    {''', '''    if (quantity == 1 || Tourmaline_IsGerman()) // German: the name as it is, without an English plural
    {''')
print('fixed')
