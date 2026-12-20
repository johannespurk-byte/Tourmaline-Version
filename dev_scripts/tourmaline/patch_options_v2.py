#!/usr/bin/env python3
"""Tourmaline: a better options menu, and the rules that come with it.

- TEXT SPEED gets a fourth choice, INSTANT (SOFORT). The row shows the current speed between two
  arrows, since four words do not fit side by side.
- BATTLE STYLE is gone: battles always use SET (no switch offered after a knock-out).
- A new row FOLLOWERS (BEGLEITER) shows or hides the Pokémon that follows the player
  (follower Pokémon are switched on for the game).
- The bag cannot be used in trainer battles.
- The options menu is dark, like the text boxes.
- Flags 0x20-0x3F become FLAG_SECRET_CODE_00..31 (redeemed secret codes).
- The code keyboard has a German title.

Run from the repository root. Fails without writing anything if a piece is not found.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def rep(path, old, new, count=1):
    text = load(path)
    n = text.count(old)
    if n != count:
        sys.exit(f'{path}: expected {count} match(es), found {n}: {old[:80]!r}')
    files[path] = text.replace(old, new)


if 'optionsFollowersOff' in load('include/global.h'):
    sys.exit('already patched')

# ------------------------------------------------------------------ save block: a bit for the followers
rep('include/global.h',
    '             u16 optionsLanguage:1; // Tourmaline: TOURMALINE_LANG_DE or TOURMALINE_LANG_EN\n'
    '             //u16 padding1:3;\n',
    '             u16 optionsLanguage:1; // Tourmaline: TOURMALINE_LANG_DE or TOURMALINE_LANG_EN\n'
    '             u16 optionsFollowersOff:1; // Tourmaline: TRUE hides the follower Pokémon\n'
    '             //u16 padding1:2;\n')
rep('include/global.h',
    'u16 optionsTextSpeed:3; // OPTIONS_TEXT_SPEED_[SLOW/MID/FAST]',
    'u16 optionsTextSpeed:3; // OPTIONS_TEXT_SPEED_[SLOW/MID/FAST/INSTANT]')

rep('src/new_game.c',
    '    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;\n',
    '    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET; // Tourmaline: always SET\n'
    '    gSaveBlock2Ptr->optionsFollowersOff = FALSE;\n')

# ------------------------------------------------------------------ battles
rep('src/battle_main.c',
    '    gBattleScripting.battleStyle = gSaveBlock2Ptr->optionsBattleStyle;\n',
    '    gBattleScripting.battleStyle = OPTIONS_BATTLE_STYLE_SET; // Tourmaline: there is no SHIFT\n')

rep('src/battle_util.c',
    'bool32 IsAllowedToUseBag(void)\n{\n',
    'bool32 IsAllowedToUseBag(void)\n{\n'
    '    // Tourmaline: no items in trainer battles\n'
    '    if (IsTrainerBattle())\n'
    '        return FALSE;\n\n')

# ------------------------------------------------------------------ followers
rep('include/config/overworld.h',
    '#define OW_FOLLOWERS_ENABLED           FALSE',
    '#define OW_FOLLOWERS_ENABLED           TRUE ')
rep('src/event_object_movement.c',
    '     || FlagGet(B_FLAG_FOLLOWERS_DISABLED)\n',
    '     || FlagGet(B_FLAG_FOLLOWERS_DISABLED)\n'
    '     || gSaveBlock2Ptr->optionsFollowersOff // Tourmaline: switched off in the options\n')

# ------------------------------------------------------------------ flags of the secret codes
flags = load('include/constants/flags.h')
for i in range(32):
    rep('include/constants/flags.h',
        f'#define FLAG_UNUSED_0x{0x20 + i:03X}    0x{0x20 + i:X} // Unused Flag\n',
        f'#define FLAG_SECRET_CODE_{i:02d}   0x{0x20 + i:X} // Tourmaline: secret code {i} redeemed (src/data/tourmaline_secret_codes.h)\n'
        + ('#define SECRET_CODES_MAX       32\n' if i == 31 else ''))

# ------------------------------------------------------------------ the code keyboard speaks German too
rep('src/naming_screen.c',
    '    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER && Tourmaline_IsGerman())\n'
    '        return sText_PlayerNameTitle_DE;\n',
    '    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER && Tourmaline_IsGerman())\n'
    '        return sText_PlayerNameTitle_DE;\n'
    '    if (sNamingScreen->templateNum == NAMING_SCREEN_CODE && Tourmaline_IsGerman())\n'
    '        return sText_CodeTitle_DE;\n')
rep('src/naming_screen.c',
    'static const u8 sText_PlayerNameTitle_DE[] = _("Und wie heißt du?");\n',
    'static const u8 sText_PlayerNameTitle_DE[] = _("Und wie heißt du?");\n'
    'static const u8 sText_CodeTitle_DE[] = _("Code eingeben:");\n')

# ------------------------------------------------------------------ the options menu
OM = 'src/option_menu.c'
rep(OM, '#define tBattleStyle data[3]\n', '#define tFollowersOff data[3]\n')
rep(OM, '    MENUITEM_BATTLESCENE,\n    MENUITEM_BATTLESTYLE,\n    MENUITEM_SOUND,\n    MENUITEM_BUTTONMODE,\n    MENUITEM_FRAMETYPE,\n',
        '    MENUITEM_BATTLESCENE,\n    MENUITEM_SOUND,\n    MENUITEM_BUTTONMODE,\n    MENUITEM_FRAMETYPE,\n    MENUITEM_FOLLOWERS,\n')
rep(OM, '#define YPOS_BATTLESTYLE  (MENUITEM_BATTLESTYLE * ROW_HEIGHT)\n', '')
rep(OM, '#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * ROW_HEIGHT)\n',
        '#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * ROW_HEIGHT)\n#define YPOS_FOLLOWERS    (MENUITEM_FOLLOWERS * ROW_HEIGHT)\n')
rep(OM, 'static u8 BattleStyle_ProcessInput(u8 selection);\nstatic void BattleStyle_DrawChoices(u8 selection);\n',
        'static void Followers_DrawChoices(u8 selection);\n')

rep(OM, 'static const u8 sText_BattleStyleShift_EN[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SHIFT");\n'
        'static const u8 sText_BattleStyleShift_DE[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}WECHSEL");\n'
        '#define gText_BattleStyleShift TM_TEXT(sText_BattleStyleShift_EN, sText_BattleStyleShift_DE)\n'
        'static const u8 sText_BattleStyleSet_EN[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SET");\n'
        'static const u8 sText_BattleStyleSet_DE[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}FOLGE");\n'
        '#define gText_BattleStyleSet TM_TEXT(sText_BattleStyleSet_EN, sText_BattleStyleSet_DE)\n',
        'static const u8 sText_TextSpeedInstant_EN[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}INSTANT");\n'
        'static const u8 sText_TextSpeedInstant_DE[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SOFORT");\n'
        '#define gText_TextSpeedInstant TM_TEXT(sText_TextSpeedInstant_EN, sText_TextSpeedInstant_DE)\n'
        'static const u8 sText_ArrowLeft[]  = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}{LEFT_ARROW}");\n'
        'static const u8 sText_ArrowRight[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}{RIGHT_ARROW}");\n')

rep(OM, '    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("BATTLE STYLE"),\n', '')
rep(OM, '    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("KAMPFSTIL"),\n', '')
rep(OM, '    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("FRAME"),\n',
        '    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("FRAME"),\n    [MENUITEM_FOLLOWERS]   = COMPOUND_STRING("FOLLOWERS"),\n')
rep(OM, '    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("RAHMEN"),\n',
        '    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("RAHMEN"),\n    [MENUITEM_FOLLOWERS]   = COMPOUND_STRING("BEGLEITER"),\n')

# dark: violet background, light text
rep(OM, 'static const u16 sOptionMenuBg_Pal[] = {RGB(17, 18, 31)};\n',
        'static const u16 sOptionMenuBg_Pal[] = {RGB(5, 3, 10)}; // Tourmaline: dark\n')

rep(OM, '        gTasks[taskId].tBattleStyle = gSaveBlock2Ptr->optionsBattleStyle;\n',
        '        gTasks[taskId].tFollowersOff = gSaveBlock2Ptr->optionsFollowersOff;\n')
rep(OM, '''        case MENUITEM_BATTLESTYLE:
            previousOption = gTasks[taskId].tBattleStyle;
            gTasks[taskId].tBattleStyle = BattleStyle_ProcessInput(gTasks[taskId].tBattleStyle);

            if (previousOption != gTasks[taskId].tBattleStyle)
                BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
            break;
''', '')
rep(OM, '''        case MENUITEM_LANGUAGE:
            previousOption = gTasks[taskId].tLanguage;''', '''        case MENUITEM_FOLLOWERS:
            previousOption = gTasks[taskId].tFollowersOff;
            gTasks[taskId].tFollowersOff = BattleScene_ProcessInput(gTasks[taskId].tFollowersOff);

            if (previousOption != gTasks[taskId].tFollowersOff)
                Followers_DrawChoices(gTasks[taskId].tFollowersOff);
            break;
        case MENUITEM_LANGUAGE:
            previousOption = gTasks[taskId].tLanguage;''')
rep(OM, '    gSaveBlock2Ptr->optionsBattleStyle = gTasks[taskId].tBattleStyle;\n',
        '    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;\n'
        '    gSaveBlock2Ptr->optionsFollowersOff = gTasks[taskId].tFollowersOff;\n')

# text speed: four choices, shown one at a time between arrows
rep(OM, '''static u8 TextSpeed_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection <= 1)
            selection++;
        else
            selection = 0;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = 2;

        sArrowPressed = TRUE;
    }
    return selection;
}
''', '''static u8 TextSpeed_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_TEXT_SPEED_INSTANT)
            selection++;
        else
            selection = OPTIONS_TEXT_SPEED_SLOW;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != OPTIONS_TEXT_SPEED_SLOW)
            selection--;
        else
            selection = OPTIONS_TEXT_SPEED_INSTANT;

        sArrowPressed = TRUE;
    }
    return selection;
}
''')
start = load(OM).index('static void TextSpeed_DrawChoices(u8 selection)\n{')
end = load(OM).index('\n}\n', start) + 3
files[OM] = load(OM)[:start] + '''static void TextSpeed_DrawChoices(u8 selection)
{
    const u8 *text;
    s32 width;

    switch (selection)
    {
    case OPTIONS_TEXT_SPEED_SLOW:
        text = gText_TextSpeedSlow;
        break;
    case OPTIONS_TEXT_SPEED_MID:
        text = gText_TextSpeedMid;
        break;
    case OPTIONS_TEXT_SPEED_FAST:
        text = gText_TextSpeedFast;
        break;
    default:
        text = gText_TextSpeedInstant;
        break;
    }

    // Tourmaline: one speed at a time, between two arrows
    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), CHOICES_LEFT, YPOS_TEXTSPEED, CHOICES_RIGHT + 8 - CHOICES_LEFT, ROW_HEIGHT);
    width = GetStringWidth(FONT_NORMAL, text, 0);
    DrawOptionMenuChoice(sText_ArrowLeft, CHOICES_LEFT, YPOS_TEXTSPEED, 0);
    DrawOptionMenuChoice(text, (CHOICES_LEFT + CHOICES_RIGHT - width) / 2, YPOS_TEXTSPEED, 1);
    DrawOptionMenuChoice(sText_ArrowRight, GetStringRightAlignXOffset(FONT_NORMAL, sText_ArrowRight, CHOICES_RIGHT), YPOS_TEXTSPEED, 0);
}
''' + load(OM)[end:]

start = load(OM).index('static u8 BattleStyle_ProcessInput(u8 selection)\n{')
mid = load(OM).index('static void BattleStyle_DrawChoices(u8 selection)\n{')
end = load(OM).index('\n}\n', mid) + 3
files[OM] = load(OM)[:start] + '''static void Followers_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_BattleSceneOn, CHOICES_LEFT, YPOS_FOLLOWERS, styles[0]);
    DrawOptionMenuChoice(gText_BattleSceneOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleSceneOff, CHOICES_RIGHT), YPOS_FOLLOWERS, styles[1]);
}
''' + load(OM)[end:]

rep(OM, '    BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);\n', '')
rep(OM, '    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);\n    Language_DrawChoices',
        '    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);\n    Followers_DrawChoices(gTasks[taskId].tFollowersOff);\n    Language_DrawChoices')

# the text palette of the menu: dark fill, light labels and choices, a pink chosen value
open('graphics/interface/option_menu_text.pal', 'w', newline='\r\n').write('\n'.join([
    'JASC-PAL', '0100', '16',
    '0 0 0',          # 0
    '28 22 44',       # 1 fill
    '255 196 112',    # 2 labels
    '96 52 16',       # 3 their shadow
    '255 150 206',    # 4 chosen value
    '104 28 72',      # 5 its shadow
    '170 164 196',    # 6 other values
    '40 34 60',       # 7 their shadow
] + ['0 0 0'] * 8) + '\n')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
    print('patched', path)
