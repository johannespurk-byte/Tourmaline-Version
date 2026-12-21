#!/usr/bin/env python3
# Tourmaline: "SCALE TO CAP" in the party menu raises a Pokémon to the current level cap, with
# the usual level-up screens, new moves and evolution. Run once from the repository root.
import re
import sys

def edit(path, old, new, count=1):
    with open(path, encoding='utf-8') as f:
        text = f.read()
    if new in text and old not in text:
        return
    if text.count(old) != count:
        sys.exit(f'{path}: expected {count}x {old[:60]!r}, found {text.count(old)}')
    text = text.replace(old, new)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)

# ---------------------------------------------------------------- the cap
p = 'src/caps.c'
with open(p, encoding='utf-8') as f:
    text = f.read()
if 'Tourmaline_GetScaleLevelCap' not in text:
    m = re.search(r'u32 GetCurrentLevelCap\(void\)\n\{\n    static const u32 sLevelCapFlagMap\[\]\[2\] =\n    \{\n(.*?)    \};\n\n    u32 i;\n', text, re.S)
    if not m:
        sys.exit('caps.c: level cap table not found')
    rows = m.group(1).replace('        {', '    {')
    table = ('// The level caps by badge: the first flag not yet set gives the cap.\n'
             'static const u32 sLevelCapFlagMap[][2] =\n{\n' + rows + '};\n\n')
    text = text.replace(m.group(0), table + 'u32 GetCurrentLevelCap(void)\n{\n    u32 i;\n')
    text += '''
// Tourmaline: the level "SCALE TO CAP" in the party menu raises a Pokémon to. Without a level
// cap in the config (B_LEVEL_CAP_TYPE), it is taken from the badges in sLevelCapFlagMap.
u32 Tourmaline_GetScaleLevelCap(void)
{
    u32 i;

    if (B_LEVEL_CAP_TYPE != LEVEL_CAP_NONE)
        return GetCurrentLevelCap();
    for (i = 0; i < ARRAY_COUNT(sLevelCapFlagMap); i++)
    {
        if (!FlagGet(sLevelCapFlagMap[i][0]))
            return sLevelCapFlagMap[i][1];
    }
    return MAX_LEVEL;
}
'''
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)
edit('include/caps.h', 'u32 GetCurrentLevelCap(void);', 'u32 GetCurrentLevelCap(void);\nu32 Tourmaline_GetScaleLevelCap(void);')

# ---------------------------------------------------------------- party menu
p = 'src/party_menu.c'
edit(p, '    MENU_CHANGE_ABILITY,\n    MENU_FIELD_MOVES\n', '    MENU_CHANGE_ABILITY,\n    MENU_SCALE_TO_CAP,\n    MENU_FIELD_MOVES\n')
edit(p, '    u8 actions[8];', '    u8 actions[9];')
edit(p, 'static void CursorCb_ChangeAbility(u8);\n', 'static void CursorCb_ChangeAbility(u8);\nstatic void CursorCb_ScaleToCap(u8);\n')
edit('src/data/party_menu.h',
     '    [MENU_CHANGE_ABILITY]  = {COMPOUND_STRING("Change Ability"),  CursorCb_ChangeAbility},\n',
     '    [MENU_CHANGE_ABILITY]  = {COMPOUND_STRING("Change Ability"),  CursorCb_ChangeAbility},\n'
     '    [MENU_SCALE_TO_CAP]    = {COMPOUND_STRING("SCALE TO CAP"),    CursorCb_ScaleToCap},\n')
edit(p,
     '        if (ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM)))\n'
     '            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MAIL);\n'
     '        else\n'
     '            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);\n'
     '    }\n'
     '    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);\n',
     '        if (ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM)))\n'
     '            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MAIL);\n'
     '        else\n'
     '            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);\n'
     '        // Tourmaline\n'
     '        if (!GetMonData(&mons[slotId], MON_DATA_IS_EGG))\n'
     '            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SCALE_TO_CAP);\n'
     '    }\n'
     '    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);\n')

# after scaling, the party menu stays open
edit(p,
     '    else\n    {\n        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(gSpecialVar_ItemId, 1))\n'
     '            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;\n',
     '    else\n    {\n        if (sScalingToCap)\n        {\n            sScalingToCap = FALSE;\n'
     '            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;\n        }\n'
     '        else if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(gSpecialVar_ItemId, 1))\n'
     '            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;\n')
edit(p,
     '        GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, DO_EVO);\n        FreePartyPointers();\n'
     '        if (GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_RareCandy',
     '        GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, DO_EVO);\n        FreePartyPointers();\n'
     '        sScalingToCap = FALSE;\n'
     '        if (GetItemFieldFunc(gSpecialVar_ItemId) == ItemUseOutOfBattle_RareCandy')

CB = '''
// Tourmaline: SCALE TO CAP raises the Pokémon to the level cap (src/caps.c). It then goes
// through the same steps as a Rare Candy: the stats, the new moves and its evolution.
static EWRAM_DATA bool8 sScalingToCap = FALSE;

static const u8 sText_ScaledToCap_EN[] = _("{STR_VAR_1} was raised to\\nLv. {STR_VAR_2}!");
static const u8 sText_ScaledToCap_DE[] = _("{STR_VAR_1} wurde auf\\nLv. {STR_VAR_2} gebracht!");
static const u8 sText_AlreadyAtCap_EN[] = _("{STR_VAR_1} has already reached\\nthe level cap (Lv. {STR_VAR_2})!{PAUSE_UNTIL_PRESS}");
static const u8 sText_AlreadyAtCap_DE[] = _("{STR_VAR_1} hat das Level-Cap\\n(Lv. {STR_VAR_2}) schon erreicht!{PAUSE_UNTIL_PRESS}");

static void CursorCb_ScaleToCap(u8 taskId)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gPartyMenu.slotId];
    struct PartyMenuInternal *ptr = sPartyMenuInternal;
    u32 cap = Tourmaline_GetScaleLevelCap();
    u32 exp;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&ptr->windowId[0]);
    PartyMenuRemoveWindow(&ptr->windowId[1]);
    GetMonNickname(mon, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, cap, STR_CONV_MODE_LEFT_ALIGN, 3);

    sInitialLevel = GetMonData(mon, MON_DATA_LEVEL);
    if (sInitialLevel >= cap)
    {
        sInitialLevel = 0;
        sFinalLevel = 0;
        StringExpandPlaceholders(gStringVar4, TM_TEXT(sText_AlreadyAtCap_EN, sText_AlreadyAtCap_DE));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        return;
    }

    BufferMonStatsToTaskData(mon, ptr->data);
    exp = gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate][cap];
    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
    BufferMonStatsToTaskData(mon, &ptr->data[NUM_STATS]);
    sFinalLevel = GetMonData(mon, MON_DATA_LEVEL);
    sScalingToCap = TRUE;
    gSpecialVar_ItemId = ITEM_NONE;
    gPartyMenuUseExitCallback = FALSE;
    UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
    PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
    // the display above uses the string buffers too
    GetMonNickname(mon, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, sFinalLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(sText_ScaledToCap_EN, sText_ScaledToCap_DE));
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_DisplayLevelUpStatsPg1;
}
'''
with open(p, encoding='utf-8') as f:
    text = f.read()
if 'static void CursorCb_ScaleToCap(u8 taskId)' not in text:
    anchor = 'void TryItemHoldFormChange(struct Pokemon *mon, s8 slotId, enum BattleTrainer trainer)\n'
    if text.count(anchor) != 1:
        sys.exit('party_menu.c: anchor for CursorCb_ScaleToCap not found')
    text = text.replace(anchor, CB.lstrip('\n') + '\n' + anchor, 1)
    # sScalingToCap is used before its definition
    text = text.replace('static void CursorCb_ScaleToCap(u8);\n',
                        'static void CursorCb_ScaleToCap(u8);\nstatic EWRAM_DATA bool8 sScalingToCap;\n', 1)
    text = text.replace('static EWRAM_DATA bool8 sScalingToCap = FALSE;\n\nstatic const u8 sText_ScaledToCap_EN',
                        'static const u8 sText_ScaledToCap_EN', 1)
    for inc in ['caps.h', 'tourmaline_lang.h']:
        if f'#include "{inc}"' not in text:
            text = text.replace('#include "global.h"\n', f'#include "global.h"\n#include "{inc}"\n', 1)
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)
print('scale to cap patched')
