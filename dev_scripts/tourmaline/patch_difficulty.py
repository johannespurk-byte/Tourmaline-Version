#!/usr/bin/env python3
"""Tourmaline: the difficulty modes NORMAL, HARD and EXTREME.

The player picks the mode in Professor Birch's speech. It is kept in SaveBlock2.

All modes:
  - battle style is always SET (already forced by patch_options.py)
  - level cap on, EXP cap HARD; the caps are the badges and other milestones
    (beaten bosses of the villain team, the Elite Four)
  - Rare Candies stop at the cap
  - no BAG in a trainer battle when the trainer's party file says "Bag Use: No"
HARD:
  - trainer Pokémon match the level of the player's strongest Pokémon (and evolve by level)
  - no BAG in any trainer battle
  - weather moves and weather abilities are banned for the player
  - a trainer can have its own party for this mode ("Difficulty: Hard" in the party file)
EXTREME:
  - everything from HARD, but trainer Pokémon are one level above the player (at most 100)
  - stat-boosting status moves (Swords Dance, ...) are banned for the player too
  - a trainer can have its own party ("Difficulty: Extreme"); without one the HARD party is used

Run from the repository root. Writes nothing if any patch does not apply.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def patch(path, old, new, count=1):
    s = load(path)
    if s.count(old) != count:
        sys.exit('%s: expected %d match(es) for %r, found %d' % (path, count, old[:80], s.count(old)))
    files[path] = s.replace(old, new)


if 'tourmalineDifficulty' in open('include/global.h', encoding='utf-8').read():
    sys.exit('already patched')

# ---------------------------------------------------------------- save field and difficulty levels
patch('include/global.h',
      '             //u16 padding1:2;\n',
      '             u16 tourmalineDifficulty:2; // Tourmaline: TM_DIFFICULTY_NORMAL/HARD/EXTREME\n')

patch('include/constants/difficulty.h',
      '    DIFFICULTY_HARD,\n',
      '    DIFFICULTY_HARD,\n'
      '    DIFFICULTY_EXTREME, // Tourmaline\n')

patch('src/difficulty.c',
      '''enum DifficultyLevel GetCurrentDifficultyLevel(void)
{
    if (!B_VAR_DIFFICULTY)
        return DIFFICULTY_NORMAL;

    return VarGet(B_VAR_DIFFICULTY);
}

void SetCurrentDifficultyLevel(enum DifficultyLevel desiredDifficulty)
{
    if (!B_VAR_DIFFICULTY)
        return;

    if (desiredDifficulty > DIFFICULTY_MAX)
        desiredDifficulty = DIFFICULTY_MAX;

    VarSet(B_VAR_DIFFICULTY, desiredDifficulty);
}
''',
      '''// Tourmaline: the mode the player picked in Birch's speech is kept in SaveBlock2
enum DifficultyLevel GetCurrentDifficultyLevel(void)
{
#if TESTING
    if (B_VAR_DIFFICULTY)
        return VarGet(B_VAR_DIFFICULTY);
#endif
    switch (gSaveBlock2Ptr->tourmalineDifficulty)
    {
    case TM_DIFFICULTY_HARD:
        return DIFFICULTY_HARD;
    case TM_DIFFICULTY_EXTREME:
        return DIFFICULTY_EXTREME;
    default:
        return DIFFICULTY_NORMAL;
    }
}

void SetCurrentDifficultyLevel(enum DifficultyLevel desiredDifficulty)
{
#if TESTING
    if (B_VAR_DIFFICULTY)
    {
        if (desiredDifficulty > DIFFICULTY_MAX)
            desiredDifficulty = DIFFICULTY_MAX;
        VarSet(B_VAR_DIFFICULTY, desiredDifficulty);
        return;
    }
#endif
    if (desiredDifficulty >= DIFFICULTY_EXTREME)
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_EXTREME;
    else if (desiredDifficulty == DIFFICULTY_HARD)
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_HARD;
    else
        gSaveBlock2Ptr->tourmalineDifficulty = TM_DIFFICULTY_NORMAL;
}
''')
patch('src/difficulty.c',
      '''    if (gTrainers[difficulty][trainerId].party == NULL)
        return DIFFICULTY_NORMAL;

    return difficulty;
}''',
      '''    // Tourmaline: EXTREME uses the HARD party when the trainer has no EXTREME one
    if (difficulty == DIFFICULTY_EXTREME && gTrainers[difficulty][trainerId].party == NULL)
        difficulty = DIFFICULTY_HARD;

    if (gTrainers[difficulty][trainerId].party == NULL)
        return DIFFICULTY_NORMAL;

    return difficulty;
}''')
patch('src/difficulty.c',
      '''    if (gBattlePartners[difficulty][partnerId].party == NULL)
        return DIFFICULTY_NORMAL;''',
      '''    if (difficulty == DIFFICULTY_EXTREME && gBattlePartners[difficulty][partnerId].party == NULL)
        difficulty = DIFFICULTY_HARD;

    if (gBattlePartners[difficulty][partnerId].party == NULL)
        return DIFFICULTY_NORMAL;''')
patch('src/difficulty.c', '#include "script.h"\n', '#include "script.h"\n#include "tourmaline_difficulty.h"\n')

# the mode is picked before NewGameInitData runs: do not reset it there
patch('src/new_game.c',
      '    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);\n',
      '    // Tourmaline: the difficulty was picked in Birch\'s speech and stays\n')

# ---------------------------------------------------------------- "Bag Use" in the party file
patch('include/data.h',
      '    u16 padding:4;\n    enum TrainerPicID trainerPic;',
      '    u16 noBag:1; // Tourmaline: "Bag Use: No" in the party file\n'
      '    u16 padding:3;\n    enum TrainerPicID trainerPic;')

TP = 'tools/trainerproc/main.c'
patch(TP,
      '    struct String mugshot;\n    int mugshot_line;\n',
      '    struct String mugshot;\n    int mugshot_line;\n\n'
      '    bool bag_use;\n    int bag_use_line;\n')
patch(TP,
      '        else if (is_literal_token(&key, "Mugshot"))\n',
      '''        else if (is_literal_token(&key, "Bag Use"))
        {
            if (trainer->bag_use_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Bag Use'");
            trainer->bag_use_line = value.location.line;
            if (!token_bool(p, &value, &trainer->bag_use))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Mugshot"))
''')
patch(TP,
      '''        if (!is_empty_string(trainer->mugshot))
        {
            fprintf(f, "#line %d\\n", trainer->mugshot_line);''',
      '''        if (trainer->bag_use_line && !trainer->bag_use)
        {
            fprintf(f, "#line %d\\n", trainer->bag_use_line);
            fprintf(f, "        .noBag = TRUE,\\n");
        }

        if (!is_empty_string(trainer->mugshot))
        {
            fprintf(f, "#line %d\\n", trainer->mugshot_line);''')
patch(TP, "'Difficulty', 'Party Size'", "'Difficulty', 'Bag Use', 'Party Size'")

# token_bool: also accept True/False
patch(TP,
      '''    if (is_literal_token(t, "Yes"))
    {
        *b = true;
        return true;
    }
    else if (is_literal_token(t, "No"))
    {''',
      '''    if (is_literal_token(t, "Yes") || is_literal_token(t, "True"))
    {
        *b = true;
        return true;
    }
    else if (is_literal_token(t, "No") || is_literal_token(t, "False"))
    {''')

# ---------------------------------------------------------------- the bag in battle
patch('src/battle_util.c',
      '''    // Tourmaline: no items in trainer battles
    if (IsTrainerBattle())
        return FALSE;''',
      '''    // Tourmaline: no items in trainer battles in HARD and EXTREME, or when the trainer says so
    if (IsTrainerBattle() && !Tourmaline_TrainerBattleAllowsBag())
        return FALSE;''')
patch('src/battle_util.c', '#include "tourmaline_raid.h"\n',
      '#include "tourmaline_raid.h"\n#include "tourmaline_difficulty.h"\n')

# ---------------------------------------------------------------- banned moves for the player
patch('include/constants/battle_util.h',
      '#define MOVE_LIMITATIONS_ALL                    0xFFFF\n',
      '#define MOVE_LIMITATION_TOURMALINE              (1 << 17) // banned by the difficulty mode\n'
      '#define MOVE_LIMITATIONS_ALL                    (0xFFFF | MOVE_LIMITATION_TOURMALINE)\n')
patch('src/battle_util.c',
      '''        // Can't Use Twice flag
        else if (check & MOVE_LIMITATION_CANT_USE_TWICE''',
      '''        // Tourmaline: banned by the difficulty mode
        else if (check & MOVE_LIMITATION_TOURMALINE && Tourmaline_IsMoveBanned(battler, move))
            unusableMoves |= 1u << i;
        // Can't Use Twice flag
        else if (check & MOVE_LIMITATION_CANT_USE_TWICE''')
patch('src/battle_util.c',
      '''    if (dynamaxBypassCheck && zMoveBypassCheck && IsGravityPreventingMove(move))
    {
        if (SetCantSelectScript(battler, gCurrentMove, BattleScript_SelectingNotAllowedMoveGravityInPalace, BattleScript_SelectingNotAllowedMoveGravity))
            limitations++;
    }
''',
      '''    if (dynamaxBypassCheck && zMoveBypassCheck && IsGravityPreventingMove(move))
    {
        if (SetCantSelectScript(battler, gCurrentMove, BattleScript_SelectingNotAllowedMoveGravityInPalace, BattleScript_SelectingNotAllowedMoveGravity))
            limitations++;
    }

    if (dynamaxBypassCheck && zMoveBypassCheck && Tourmaline_IsMoveBanned(battler, move))
    {
        if (SetCantSelectScript(battler, gCurrentMove, BattleScript_SelectingTourmalineBannedMove, BattleScript_SelectingTourmalineBannedMove))
            limitations++;
    }
''')
patch('include/battle_scripts.h',
      'extern const u8 BattleScript_SelectingNotAllowedMoveGravity[];\n',
      'extern const u8 BattleScript_SelectingNotAllowedMoveGravity[];\n'
      'extern const u8 BattleScript_SelectingTourmalineBannedMove[];\n')
patch('data/battle_scripts_1.s',
      '''BattleScript_SelectingNotAllowedMoveGravity::
	printselectionstring STRINGID_GRAVITYPREVENTSUSAGE
	endselectionscript
''',
      '''BattleScript_SelectingNotAllowedMoveGravity::
	printselectionstring STRINGID_GRAVITYPREVENTSUSAGE
	endselectionscript

BattleScript_SelectingTourmalineBannedMove::
	printselectionstring STRINGID_TOURMALINE_BANNED_MOVE
	endselectionscript
''')
patch('include/constants/battle_string_ids.h',
      '    STRINGID_TOURMALINE_RAID,\n',
      '    STRINGID_TOURMALINE_RAID,\n    STRINGID_TOURMALINE_BANNED_MOVE,\n')
patch('src/battle_message.c',
      '    [STRINGID_TOURMALINE_RAID]                      = COMPOUND_STRING(""),\n',
      '    [STRINGID_TOURMALINE_RAID]                      = COMPOUND_STRING(""),\n'
      '    [STRINGID_TOURMALINE_BANNED_MOVE]               = COMPOUND_STRING(""),\n')
patch('src/battle_message.c',
      '''    case STRINGID_TOURMALINE_RAID:
        stringPtr = Tourmaline_GetRaidBattleMessage();
        break;''',
      '''    case STRINGID_TOURMALINE_RAID:
        stringPtr = Tourmaline_GetRaidBattleMessage();
        break;
    case STRINGID_TOURMALINE_BANNED_MOVE:
        stringPtr = Tourmaline_GetBannedMoveMessage();
        break;''')
patch('src/battle_message.c', '#include "tourmaline_raid.h"\n',
      '#include "tourmaline_raid.h"\n#include "tourmaline_difficulty.h"\n')

# ---------------------------------------------------------------- banned abilities for the player
patch('src/battle_util.c',
      '''    if (gBattleStruct->battlerState[battler].notOnField || gSpecialStatuses[battler].attackerInParty)
        return ABILITY_NONE;
''',
      '''    if (gBattleStruct->battlerState[battler].notOnField || gSpecialStatuses[battler].attackerInParty)
        return ABILITY_NONE;

    // Tourmaline: weather abilities are banned for the player in HARD and EXTREME
    if (Tourmaline_IsAbilityBanned(battler, gBattleMons[battler].ability))
        return ABILITY_NONE;
''')
patch('src/battle_util.c',
      '''    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        return 0;

    if (gBattlerAttacker >= gBattlersCount)
        gBattlerAttacker = battler;
''',
      '''    if (HasAnyBattleFlags(BATTLE_TYPE_SAFARI))
        return 0;

    if (Tourmaline_IsAbilityBanned(battler, ability))
        return 0;

    if (gBattlerAttacker >= gBattlersCount)
        gBattlerAttacker = battler;
''')

# ---------------------------------------------------------------- trainer levels
patch('src/battle_setup.c',
      '''    if (!GetTrainerStructFromId(trainerNum)->overrideTrainer)
    {
        CreateNPCTrainerPartyFromTrainer(party, GetTrainerStructFromId(trainerNum));
        return;
    }
''',
      '''    if (!GetTrainerStructFromId(trainerNum)->overrideTrainer)
    {
        CreateNPCTrainerPartyFromTrainer(party, GetTrainerStructFromId(trainerNum));
        Tourmaline_ScaleTrainerParty(party);
        return;
    }
''')
patch('src/battle_setup.c',
      '''    CreateNPCTrainerPartyFromTrainer(party, (const struct Trainer *)(&tempTrainer));
}''',
      '''    CreateNPCTrainerPartyFromTrainer(party, (const struct Trainer *)(&tempTrainer));
    Tourmaline_ScaleTrainerParty(party);
}''')
patch('src/battle_setup.c', '#include "bxpy.h"\n', '#include "bxpy.h"\n#include "tourmaline_difficulty.h"\n')

# ---------------------------------------------------------------- level caps
patch('include/config/caps.h',
      '#define B_EXP_CAP_TYPE                  EXP_CAP_NONE ',
      '#define B_EXP_CAP_TYPE                  EXP_CAP_HARD ')
patch('include/config/caps.h',
      '#define B_LEVEL_CAP_TYPE                LEVEL_CAP_NONE ',
      '#define B_LEVEL_CAP_TYPE                LEVEL_CAP_FLAG_LIST ')
patch('include/config/caps.h',
      '#define B_RARE_CANDY_CAP                FALSE',
      '#define B_RARE_CANDY_CAP                TRUE ')

patch('src/caps.c',
      '''// The level caps by badge: the first flag not yet set gives the cap.
static const u32 sLevelCapFlagMap[][2] =
{
    {FLAG_BADGE01_GET, 15},
    {FLAG_BADGE02_GET, 19},
    {FLAG_BADGE03_GET, 24},
    {FLAG_BADGE04_GET, 29},
    {FLAG_BADGE05_GET, 31},
    {FLAG_BADGE06_GET, 33},
    {FLAG_BADGE07_GET, 42},
    {FLAG_BADGE08_GET, 46},
    {FLAG_IS_CHAMPION, 58},
};''',
      '''// Tourmaline: the level caps. The first milestone not yet reached gives the cap: its
// strongest Pokémon's level. A milestone is a badge or a beaten trainer (TRAINER_FLAG).
#define TRAINER_FLAG(trainer) (TRAINER_FLAGS_START + (trainer))
static const u32 sLevelCapFlagMap[][2] =
{
    {FLAG_BADGE01_GET,                        15}, // Roxanne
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
};''')
patch('src/caps.c', '#include "pokemon.h"\n', '#include "pokemon.h"\n#include "constants/opponents.h"\n')

# ---------------------------------------------------------------- the mode in Birch's speech
MM = 'src/main_menu.c'
patch(MM, '#include "tourmaline_secret_codes.h"\n',
      '#include "tourmaline_secret_codes.h"\n#include "tourmaline_difficulty.h"\n')
patch(MM,
      '''static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (!RunTextPrintersAndIsPrinter0Active())
        {
            gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
            gTasks[taskId].tTimer = 64;
            gTasks[taskId].func = Task_NewGameBirchSpeech_AreYouReady;
        }''',
      '''// ---------------------------------------------------------------- Tourmaline: difficulty

static EWRAM_DATA u8 sDifficultyWindowId = 0;

static const struct WindowTemplate sDifficultyWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 3,
    .tilemapTop = 2,
    .width = 8,
    .height = 6,
    .paletteNum = 15,
    .baseBlock = 0x120, // the language and builder windows are gone by now
};

static const u8 sText_AskDifficulty_EN[] = _("One more thing, {PLAYER}{KUN}.\\pHow tough should your journey be?$");
static const u8 sText_AskDifficulty_DE[] = _("Noch etwas, {PLAYER}{KUN}.\\pWie schwer soll deine Reise sein?$");
static const u8 sText_DifficultyItems[] = _("NORMAL\\nHARD\\nEXTREME");

static const u8 sText_DescNormal_EN[] = _("NORMAL\\nThe classic journey.\\pLevel caps hold your team back\\nuntil the next milestone.\\pIs that your choice?$");
static const u8 sText_DescNormal_DE[] = _("NORMAL\\nDie klassische Reise.\\pLevel-Caps bremsen dein Team\\nbis zum nächsten Meilenstein.\\pBist du sicher?$");
static const u8 sText_DescHard_EN[]   = _("HARD\\nFoes match your level, and there\\lis no BAG in trainer battles.\\pWeather moves and weather\\nabilities are banned for you.\\pIs that your choice?$");
static const u8 sText_DescHard_DE[]   = _("HARD\\nGegner haben dein Level, und\\lgegen Trainer gibt es keinen BEUTEL.\\pWetter-Attacken und Wetter-\\nFähigkeiten sind für dich tabu.\\pBist du sicher?$");
static const u8 sText_DescExtreme_EN[] = _("EXTREME\\nAll HARD rules, and foes are\\lalways one level above you.\\pStat-boosting moves like\\nSWORDS DANCE are banned too.\\pIs that your choice?$");
static const u8 sText_DescExtreme_DE[] = _("EXTREME\\nAlle HARD-Regeln, und Gegner\\lsind immer ein Level höher.\\pAuch Attacken wie SCHWERTTANZ,\\ndie Werte steigern, sind tabu.\\pBist du sicher?$");

static void Task_Tourmaline_AskDifficulty(u8 taskId);
static void Task_Tourmaline_ShowDifficultyMenu(u8 taskId);
static void Task_Tourmaline_DifficultyMenu(u8 taskId);
static void Task_Tourmaline_DifficultyYesNo(u8 taskId);
static void Task_Tourmaline_ProcessDifficultyYesNo(u8 taskId);
static void Task_Tourmaline_DifficultyDone(u8 taskId);

static void Task_Tourmaline_AskDifficulty(u8 taskId)
{
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(sText_AskDifficulty_EN, sText_AskDifficulty_DE));
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_Tourmaline_ShowDifficultyMenu;
}

static void Task_Tourmaline_ShowDifficultyMenu(u8 taskId)
{
    if (RunTextPrintersAndIsPrinter0Active())
        return;

    sDifficultyWindowId = AddWindow(&sDifficultyWindowTemplate);
    DrawMainMenuWindowBorder(&sDifficultyWindowTemplate, 0xF3);
    FillWindowPixelBuffer(sDifficultyWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sDifficultyWindowId);
    AddTextPrinterParameterized(sDifficultyWindowId, FONT_NORMAL, sText_DifficultyItems, 8, 1, 0, NULL);
    InitMenuInUpperLeftCornerNormal(sDifficultyWindowId, 3, gSaveBlock2Ptr->tourmalineDifficulty);
    CopyWindowToVram(sDifficultyWindowId, COPYWIN_FULL);
    gTasks[taskId].func = Task_Tourmaline_DifficultyMenu;
}

static void Task_Tourmaline_DifficultyMenu(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrap();
    const u8 *desc;

    if (choice < 0 || choice > TM_DIFFICULTY_EXTREME)
        return;

    gSaveBlock2Ptr->tourmalineDifficulty = choice;
    NewGameBirchSpeech_ClearGenderWindow(sDifficultyWindowId, TRUE);
    RemoveWindow(sDifficultyWindowId);

    if (choice == TM_DIFFICULTY_EXTREME)
        desc = TM_TEXT(sText_DescExtreme_EN, sText_DescExtreme_DE);
    else if (choice == TM_DIFFICULTY_HARD)
        desc = TM_TEXT(sText_DescHard_EN, sText_DescHard_DE);
    else
        desc = TM_TEXT(sText_DescNormal_EN, sText_DescNormal_DE);
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, desc);
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_Tourmaline_DifficultyYesNo;
}

static void Task_Tourmaline_DifficultyYesNo(u8 taskId)
{
    if (RunTextPrintersAndIsPrinter0Active())
        return;

    {
        struct WindowTemplate template = CreateWindowTemplate(0, 3, 2, 5, 4, 15, 0xDF);
        CreateYesNoMenuWithText(&template, 0xF3, 2, 0, TM_TEXT(gText_YesNo, sText_YesNo_DE));
    }
    gTasks[taskId].func = Task_Tourmaline_ProcessDifficultyYesNo;
}

static void Task_Tourmaline_ProcessDifficultyYesNo(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_Tourmaline_DifficultyDone;
        break;
    case MENU_B_PRESSED:
    case 1:
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_Tourmaline_AskDifficulty;
        break;
    }
}

static void Task_Tourmaline_DifficultyDone(u8 taskId)
{
    gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
    NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
    gTasks[taskId].tTimer = 64;
    gTasks[taskId].func = Task_NewGameBirchSpeech_AreYouReady;
}

static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (!RunTextPrintersAndIsPrinter0Active())
            gTasks[taskId].func = Task_Tourmaline_AskDifficulty; // Tourmaline: the fade follows''')

# ---------------------------------------------------------------- new files
open('include/tourmaline_difficulty.h', 'w', encoding='utf-8').write('''#ifndef GUARD_TOURMALINE_DIFFICULTY_H
#define GUARD_TOURMALINE_DIFFICULTY_H

// Tourmaline: the difficulty modes, picked in Birch's speech (SaveBlock2.tourmalineDifficulty).
// They map to the expansion's DIFFICULTY_NORMAL, DIFFICULTY_HARD and DIFFICULTY_EXTREME, so a
// trainer can have its own party per mode ("Difficulty: Hard" / "Difficulty: Extreme").
#define TM_DIFFICULTY_NORMAL  0
#define TM_DIFFICULTY_HARD    1
#define TM_DIFFICULTY_EXTREME 2

struct Pokemon;

void Tourmaline_ScaleTrainerParty(struct Pokemon *party);
bool32 Tourmaline_TrainerBattleAllowsBag(void);
bool32 Tourmaline_IsMoveBanned(u32 battler, u32 move);
bool32 Tourmaline_IsAbilityBanned(u32 battler, u32 ability);
const u8 *Tourmaline_GetBannedMoveMessage(void);

#endif // GUARD_TOURMALINE_DIFFICULTY_H
''')

open('src/tourmaline_difficulty.c', 'w', encoding='utf-8').write('''#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "data.h"
#include "difficulty.h"
#include "move.h"
#include "pokemon.h"
#include "tourmaline_difficulty.h"
#include "tourmaline_lang.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/difficulty.h"
#include "constants/moves.h"
#include "constants/opponents.h"

// Tourmaline: the rules of the difficulty modes HARD and EXTREME (see patch_difficulty.py)

static bool32 IsHardOrHarder(void)
{
    return GetCurrentDifficultyLevel() >= DIFFICULTY_HARD;
}

static bool32 IsExtreme(void)
{
    return GetCurrentDifficultyLevel() >= DIFFICULTY_EXTREME;
}

// ---------------------------------------------------------------- trainer levels

static u32 GetPlayerMaxLevel(void)
{
    u32 i, level, maxLevel = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        level = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL);
        if (level > maxLevel)
            maxLevel = level;
    }
    return maxLevel;
}

// The species a Pokémon would be at this level: plain level evolutions only
static u32 EvolveForLevel(u32 species, u32 level)
{
    u32 depth, j, next;
    const struct Evolution *evos;

    for (depth = 0; depth < 3; depth++)
    {
        evos = GetSpeciesEvolutions(species);
        if (evos == NULL)
            break;
        next = SPECIES_NONE;
        for (j = 0; evos[j].method != EVOLUTIONS_END; j++)
        {
            if (evos[j].method == EVO_LEVEL && evos[j].params == NULL && evos[j].param <= level
             && IsSpeciesEnabled(evos[j].targetSpecies))
            {
                next = evos[j].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE)
            break;
        species = next;
    }
    return species;
}

// TRUE if the Pokémon knows the moves it would learn by level (no moves set in the party file)
static bool32 HasLevelUpMoves(struct Pokemon *mon)
{
    struct BoxPokemon copy = mon->box;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        SetBoxMonData(&copy, MON_DATA_MOVE1 + i, &(u16){MOVE_NONE});
    GiveBoxMonInitialMoveset(&copy);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetBoxMonData(&copy, MON_DATA_MOVE1 + i) != GetMonData(mon, MON_DATA_MOVE1 + i))
            return FALSE;
    }
    return TRUE;
}

// HARD: the trainer's Pokémon get the level of the player's strongest Pokémon.
// EXTREME: one level more (at most 100).
void Tourmaline_ScaleTrainerParty(struct Pokemon *party)
{
    u32 i, level, species, newSpecies;
    bool32 levelUpMoves;

    if (!IsHardOrHarder())
        return;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return;

    level = GetPlayerMaxLevel();
    if (level == 0)
        return;
    if (IsExtreme())
        level++;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            continue;
        if (GetMonData(&party[i], MON_DATA_LEVEL) == level)
            continue;

        levelUpMoves = HasLevelUpMoves(&party[i]);
        newSpecies = EvolveForLevel(species, level);
        if (newSpecies != species)
            SetMonData(&party[i], MON_DATA_SPECIES, &newSpecies);
        SetMonData(&party[i], MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[newSpecies].growthRate][level]);
        CalculateMonStats(&party[i]);
        if (levelUpMoves)
        {
            u32 j;
            for (j = 0; j < MAX_MON_MOVES; j++)
                SetMonData(&party[i], MON_DATA_MOVE1 + j, &(u16){MOVE_NONE});
            GiveMonInitialMoveset(&party[i]);
        }
    }
}

// ---------------------------------------------------------------- the bag

static bool32 TrainerForbidsBag(u32 trainerId)
{
    if (trainerId == TRAINER_NONE || trainerId >= TRAINERS_COUNT)
        return FALSE;
    return GetTrainerStructFromId(trainerId)->noBag;
}

bool32 Tourmaline_TrainerBattleAllowsBag(void)
{
    if (IsHardOrHarder())
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return TRUE;
    if (TrainerForbidsBag(TRAINER_BATTLE_PARAM.opponentA))
        return FALSE;
    if ((gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS) && TrainerForbidsBag(TRAINER_BATTLE_PARAM.opponentB))
        return FALSE;
    return TRUE;
}

// ---------------------------------------------------------------- banned moves and abilities

static bool32 IsPlayerBattler(u32 battler)
{
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
        return FALSE;
    return GetBattlerSide(battler) == B_SIDE_PLAYER;
}

static bool32 IsWeatherMove(u32 move)
{
    switch (GetMoveEffect(move))
    {
    case EFFECT_WEATHER:
    case EFFECT_WEATHER_AND_SWITCH:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 IsStatBoostingStatusMove(u32 battler, u32 move)
{
    u32 i, target;

    if (!IsBattleMoveStatus(move))
        return FALSE;

    switch (GetMoveEffect(move))
    {
    case EFFECT_BELLY_DRUM:
    case EFFECT_ACUPRESSURE:
    case EFFECT_STOCKPILE:
    case EFFECT_GROWTH:
    case EFFECT_GEOMANCY:
    case EFFECT_NO_RETREAT:
    case EFFECT_CLANGOROUS_SOUL:
    case EFFECT_FLOWER_SHIELD:
    case EFFECT_ROTOTILLER:
    case EFFECT_MINIMIZE:
    case EFFECT_DEFENSE_CURL:
    case EFFECT_CHARGE:
    case EFFECT_AUTOTOMIZE:
    case EFFECT_PSYCH_UP:
    case EFFECT_TIDY_UP:
    case EFFECT_FOCUS_ENERGY:
    case EFFECT_DRAGON_CHEER:
    case EFFECT_STUFF_CHEEKS:
        return TRUE;
    case EFFECT_CURSE:
        return !IS_BATTLER_OF_TYPE(battler, TYPE_GHOST);
    default:
        break;
    }

    // Swords Dance, Calm Mind, Shell Smash, Coaching, ...: a stat raise for the user's side
    target = GetMoveTarget(move);
    for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
        if (effect->moveEffect != STAT_CHANGE_EFFECT_PLUS)
            continue;
        if (effect->self)
            return TRUE;
        switch (target)
        {
        case TARGET_USER:
        case TARGET_ALLY:
        case TARGET_USER_AND_ALLY:
        case TARGET_USER_OR_ALLY:
        case TARGET_FIELD:
        case TARGET_ALL_BATTLERS:
            return TRUE;
        default:
            break;
        }
    }
    return FALSE;
}

bool32 Tourmaline_IsMoveBanned(u32 battler, u32 move)
{
    if (move == MOVE_NONE || !IsHardOrHarder() || !IsPlayerBattler(battler))
        return FALSE;
    if (IsWeatherMove(move))
        return TRUE;
    if (IsExtreme() && IsStatBoostingStatusMove(battler, move))
        return TRUE;
    return FALSE;
}

bool32 Tourmaline_IsAbilityBanned(u32 battler, u32 ability)
{
    if (battler >= MAX_BATTLERS_COUNT || !IsHardOrHarder() || !IsPlayerBattler(battler))
        return FALSE;
    switch (ability)
    {
    case ABILITY_DRIZZLE:
    case ABILITY_DROUGHT:
    case ABILITY_SAND_STREAM:
    case ABILITY_SNOW_WARNING:
    case ABILITY_PRIMORDIAL_SEA:
    case ABILITY_DESOLATE_LAND:
    case ABILITY_DELTA_STREAM:
    case ABILITY_ORICHALCUM_PULSE:
    case ABILITY_SAND_SPIT:
        return TRUE;
    default:
        return FALSE;
    }
}

static const u8 sText_BannedHard_EN[]    = _("{B_CURRENT_MOVE} is banned\\nin HARD mode!\\p");
static const u8 sText_BannedHard_DE[]    = _("{B_CURRENT_MOVE} ist im\\nHARD-Modus verboten!\\p");
static const u8 sText_BannedExtreme_EN[] = _("{B_CURRENT_MOVE} is banned\\nin EXTREME mode!\\p");
static const u8 sText_BannedExtreme_DE[] = _("{B_CURRENT_MOVE} ist im\\nEXTREME-Modus verboten!\\p");

const u8 *Tourmaline_GetBannedMoveMessage(void)
{
    if (IsExtreme())
        return TM_TEXT(sText_BannedExtreme_EN, sText_BannedExtreme_DE);
    return TM_TEXT(sText_BannedHard_EN, sText_BannedHard_DE);
}
''')

for path, s in files.items():
    open(path, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files')
