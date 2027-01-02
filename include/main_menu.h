#ifndef GUARD_MAIN_MENU_H
#define GUARD_MAIN_MENU_H

void CB2_InitMainMenu(void);
void CB2_ReinitMainMenu(void);
void CB2_Tourmaline_NewGame(void); // the professor's scene
bool32 Tourmaline_InMainScreen(void); // for the autopilot
void CreateYesNoMenuParameterized(u8 x, u8 y, u16 baseTileNum, u16 baseBlock, u8 yesNoPalNum, u8 winPalNum);
void NewGameBirchSpeech_SetDefaultPlayerName(u8);

#endif // GUARD_MAIN_MENU_H
