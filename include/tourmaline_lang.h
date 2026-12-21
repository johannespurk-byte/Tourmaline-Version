#ifndef GUARD_TOURMALINE_LANG_H
#define GUARD_TOURMALINE_LANG_H

// Tourmaline: the story texts (intro, Birch scene, character builder, naming screen)
// come in German and English. The player picks the language at the start of a new game;
// it is kept in the save file. An empty save starts in German.
#define TOURMALINE_LANG_DE 0
#define TOURMALINE_LANG_EN 1

static inline bool32 Tourmaline_IsGerman(void)
{
    return gSaveBlock2Ptr->optionsLanguage == TOURMALINE_LANG_DE;
}

// Pick one of two file-scope strings by the chosen language.
#define TM_TEXT(en, de) (Tourmaline_IsGerman() ? (const u8 *)(de) : (const u8 *)(en))

// The German or English battle message for a STRINGID_ (src/tourmaline_battle_de.c).
const u8 *Tourmaline_BattleString(u32 id);

#endif // GUARD_TOURMALINE_LANG_H
