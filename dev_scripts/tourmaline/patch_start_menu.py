#!/usr/bin/env python3
"""Tourmaline: the full-screen start menu (src/tourmaline_start_menu.c).

START in the overworld opens it, except in the Safari Zone, the Battle Pike and Pyramid, link
and Union Room, where the classic menu stays. The screens it opens come back to it. It also
has SECRET CODES, so codes can be typed in during the game.
Run from the repository root after make_start_menu_gfx.py. Writes nothing if a patch fails.
"""
import shutil
import sys

files = {}
S = '/mnt/c/Users/johan/AppData/Local/Temp/claude/s/903333721591/scratchpad/tm/'


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def patch(path, old, new, count=1):
    s = load(path)
    if s.count(old) != count:
        sys.exit('%s: expected %d match(es) for %r, found %d' % (path, count, old[:80], s.count(old)))
    files[path] = s.replace(old, new)


if 'Tourmaline_OpenStartMenu' in open('src/start_menu.c', encoding='utf-8').read():
    sys.exit('already patched')

# ---------------------------------------------------------------- open it with START
patch('src/start_menu.c',
      '''void ShowStartMenu(void)
{
    if (!IsOverworldLinkActive())''',
      '''// Tourmaline: the full-screen start menu, where the normal menu would be shown
static bool32 CanUseFullStartMenu(void)
{
    return !IsOverworldLinkActive()
        && !InUnionRoom()
        && !GetSafariZoneFlag()
        && !InBattlePike()
        && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE
        && !InMultiPartnerRoom();
}

void ShowStartMenu(void)
{
    if (CanUseFullStartMenu())
    {
        Tourmaline_OpenStartMenu();
        return;
    }
    Tourmaline_ForgetStartMenu();
    if (!IsOverworldLinkActive())''')
patch('src/start_menu.c', '#include "dexnav.h"\n', '#include "dexnav.h"\n#include "tourmaline_start_menu.h"\n')

# ---------------------------------------------------------------- come back to it
patch('src/overworld.c',
      '''void CB2_ReturnToFieldWithOpenMenu(void)
{
    FieldClearVBlankHBlankCallbacks();
''',
      '''void CB2_ReturnToFieldWithOpenMenu(void)
{
    FieldClearVBlankHBlankCallbacks();
    if (Tourmaline_ReturnToStartMenu())
        return;
''')
s = load('src/overworld.c')
i = s.index('#include', s.index('#include "global.h"') + 1)
patch('src/overworld.c', '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_start_menu.h"\n')

# ---------------------------------------------------------------- codes during the game
SC = 'src/tourmaline_secret_codes.c'
patch(SC,
      '''    // the party and the objects of the map live outside the save blocks until the game is
    // continued; bring them in, so the save below keeps them
    CopyPartyAndObjectsFromSave();''',
      '''    // the party and the objects of the map live outside the save blocks until the game is
    // continued; bring them in, so the save below keeps them (in the game they are live)
    if (!sFromField)
        CopyPartyAndObjectsFromSave();''')
patch(SC,
      '''        RedeemCode();
        sHasCodeMessage = TRUE;
    }
    SetMainCallback2(CB2_ReinitMainMenu);
}''',
      '''        RedeemCode();
        sHasCodeMessage = TRUE;
    }
    if (sFromField)
        SetMainCallback2(CB2_Tourmaline_OpenStartMenu);
    else
        SetMainCallback2(CB2_ReinitMainMenu);
}''')
patch(SC,
      '''void CB2_Tourmaline_StartSecretCodeEntry(void)
{
    sCodeInput[0] = EOS;''',
      '''void CB2_Tourmaline_StartSecretCodeEntry(void)
{
    sFromField = FALSE;
    sCodeInput[0] = EOS;''')
patch(SC,
      '''const u8 *Tourmaline_GetSecretCodeMessage(void)''',
      '''// from the start menu during the game
void CB2_Tourmaline_StartSecretCodeEntryFromField(void)
{
    sFromField = TRUE;
    sCodeInput[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_CODE, sCodeInput, 0, 0, 0, CB2_Tourmaline_SecretCodeEntered);
}

const u8 *Tourmaline_GetSecretCodeMessage(void)''')
s = load(SC)
anchor = 'static void RedeemCode(void)'
patch(SC, anchor, 'static EWRAM_DATA bool8 sFromField = FALSE; // typed in from the start menu during the game\n\n' + anchor)
patch(SC, '#include "constants/flags.h"\n', '#include "constants/flags.h"\n#include "tourmaline_start_menu.h"\n')
patch('include/tourmaline_secret_codes.h',
      'void CB2_Tourmaline_StartSecretCodeEntry(void);\n',
      'void CB2_Tourmaline_StartSecretCodeEntry(void);\nvoid CB2_Tourmaline_StartSecretCodeEntryFromField(void);\n')

# ---------------------------------------------------------------- new files
files['include/tourmaline_start_menu.h'] = '''#ifndef GUARD_TOURMALINE_START_MENU_H
#define GUARD_TOURMALINE_START_MENU_H

// Tourmaline: the full-screen start menu
void Tourmaline_OpenStartMenu(void);
void CB2_Tourmaline_OpenStartMenu(void);
bool32 Tourmaline_ReturnToStartMenu(void);
void Tourmaline_ForgetStartMenu(void);

#endif // GUARD_TOURMALINE_START_MENU_H
'''
files['src/tourmaline_start_menu.c'] = open(S + 'tourmaline_start_menu.c', encoding='utf-8').read()

for path, s in files.items():
    open(path, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files')
