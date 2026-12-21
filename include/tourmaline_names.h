#ifndef GUARD_TOURMALINE_NAMES_H
#define GUARD_TOURMALINE_NAMES_H

// Tourmaline: German names for Pokémon, moves, items and abilities (src/tourmaline_names_de.c).
// An entry is NULL where the German name is the same as the English one.
extern const u8 *const gTourmalineSpeciesNamesDe[];
extern const u8 *const gTourmalineMoveNamesDe[];
extern const u8 *const gTourmalineItemNamesDe[];
extern const u8 *const gTourmalineAbilityNamesDe[];

// The German name if the game runs in German and there is one, else NULL.
const u8 *Tourmaline_GermanMoveName(u32 move);
// The name of an ability in the chosen language.
const u8 *GetAbilityName(u32 ability);

#endif // GUARD_TOURMALINE_NAMES_H
