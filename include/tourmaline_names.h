#ifndef GUARD_TOURMALINE_NAMES_H
#define GUARD_TOURMALINE_NAMES_H

// Tourmaline: German names for Pokémon, moves, items and abilities (src/tourmaline_names_de.c).
// An entry is NULL where the German name is the same as the English one.
extern const u8 *const gTourmalineSpeciesNamesDe[];
extern const u8 *const gTourmalineMoveNamesDe[];
extern const u8 *const gTourmalineItemNamesDe[];
extern const u8 *const gTourmalineAbilityNamesDe[];

// German descriptions (src/tourmaline_descs_de.c), NULL where there is none.
extern const u8 *const gTourmalineSpeciesDescsDe[];
extern const u8 *const gTourmalineMoveDescsDe[];
extern const u8 *const gTourmalineItemDescsDe[];
extern const u8 *const gTourmalineAbilityDescsDe[];

const u8 *Tourmaline_GermanMoveDescription(u32 move);
// The description of an ability in the chosen language.
const u8 *GetAbilityDescription(u32 ability);
// A German text may start with a font code; this skips it, for screens with their own font.
const u8 *Tourmaline_SkipFontCode(const u8 *str);

// The German name if the game runs in German and there is one, else NULL.
const u8 *Tourmaline_GermanMoveName(u32 move);
void Tourmaline_JoinBrokenWords(u8 *str); // takes the hyphens of broken lines out
// The name of an ability in the chosen language.
const u8 *GetAbilityName(u32 ability);

#endif // GUARD_TOURMALINE_NAMES_H
