#include "global.h"
#include "battle.h"
#include "battle_message.h"
#include "battle_setup.h"
#include "data.h"
#include "string_util.h"
#include "tourmaline_lang.h"
#include "constants/characters.h"
#include "test/test.h"

// Tourmaline: "trainer class + name" in battle texts. The classes hold both languages; copied as a whole they
// swallowed the name in German and the text ran on through whatever came after it in memory.

#define TEST_TRAINER_NELE 16 // in test/battle/trainer_control.party, a BIRD KEEPER

static void CheckTrainerNames(u32 language)
{
    static const u8 sText[] = _("{B_TRAINER1_NAME_WITH_CLASS}!");
    static const u8 sExpected[][32] = {[TOURMALINE_LANG_DE] = _("VOGELFÄNGER Nele!"), [TOURMALINE_LANG_EN] = _("BIRD KEEPER Nele!")};
    u8 text[100];
    u32 oldLanguage = gSaveBlock2Ptr->optionsLanguage, oldFlags = gBattleTypeFlags, oldTrainer = TRAINER_BATTLE_PARAM.opponentA;
    u32 longest = 0;

    gSaveBlock2Ptr->optionsLanguage = language;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    TRAINER_BATTLE_PARAM.opponentA = TEST_TRAINER_NELE;
    BattleStringExpandPlaceholders(sText, text, sizeof(text));
    for (u32 i = 0; text[i] != EOS; i++) // the battle texts use spaces that do not break
    {
        if (text[i] == CHAR_NBSP)
            text[i] = CHAR_SPACE;
    }
    for (u32 i = 0; i < TRAINER_CLASS_COUNT; i++)
    {
        const u8 *name = Tourmaline_Localize(gTrainerClasses[i].name);
        if (name != NULL && StringLength(name) > longest)
            longest = StringLength(name);
    }
    gSaveBlock2Ptr->optionsLanguage = oldLanguage;
    gBattleTypeFlags = oldFlags;
    TRAINER_BATTLE_PARAM.opponentA = oldTrainer;
    EXPECT_EQ(StringCompare(sExpected[language], text), 0);
    EXPECT_LT(longest + 1 + TRAINER_NAME_LENGTH, 40); // the buffer in BattleStringExpandPlaceholders
}

TEST("Tourmaline: trainer class and name in battle texts, English")
{
    CheckTrainerNames(TOURMALINE_LANG_EN);
}

TEST("Tourmaline: trainer class and name in battle texts, German")
{
    CheckTrainerNames(TOURMALINE_LANG_DE);
}
