#!/usr/bin/env python3
# Tourmaline: hooks the raid boss system (src/tourmaline_raid.c) into the engine.
# Run from the repository root. Writes nothing if any patch does not apply.
import json
import re
import sys

files = {}


def load(path):
    if path not in files:
        with open(path, encoding='utf-8') as f:
            files[path] = f.read()
    return files[path]


def sub(path, old, new, count=1):
    text = load(path)
    n = text.count(old)
    if n != count:
        sys.exit(f'{path}: expected {count} match(es), found {n}:\n{old}')
    files[path] = text.replace(old, new)


def add_include(path, after, include):
    sub(path, after, after + '\n' + include)


# --- flags: 0x40-0x4F become the "raid cleared" flags
text = load('include/constants/flags.h')
for i in range(16):
    old = f'#define FLAG_UNUSED_0x04{i:X}    0x4{i:X} // Unused Flag'
    new = f'#define FLAG_RAID_CLEARED_{i:02d}   0x4{i:X} // Tourmaline: raid won'
    sub('include/constants/flags.h', old, new)
sub('include/constants/flags.h', '#define FLAG_RAID_CLEARED_15   0x4F // Tourmaline: raid won',
    '#define FLAG_RAID_CLEARED_15   0x4F // Tourmaline: raid won\n#define RAID_CLEARED_FLAGS_MAX 16')

# --- battle strings
sub('include/constants/battle_string_ids.h', '    STRINGID_COUNT\n',
    '    STRINGID_TOURMALINE_RAID,\n    STRINGID_COUNT\n')
sub('src/battle_message.c', '    [STRINGID_MEGAEVOEVOLVED]',
    '    [STRINGID_TOURMALINE_RAID]                      = COMPOUND_STRING(""),\n    [STRINGID_MEGAEVOEVOLVED]')
sub('src/battle_message.c', '    default: // load a string from the table',
    '    case STRINGID_TOURMALINE_RAID:\n        stringPtr = Tourmaline_GetRaidBattleMessage();\n        break;\n    default: // load a string from the table')
sub('src/battle_message.c', '    case STRINGID_INTROMSG: // first battle msg\n        if (IsTrainerBattle())',
    '    case STRINGID_INTROMSG: // first battle msg\n        if (Tourmaline_IsRaidActive())\n        {\n            stringPtr = Tourmaline_GetRaidIntroMessage();\n        }\n        else if (IsTrainerBattle())')
add_include('src/battle_message.c', '#include "battle_message.h"', '#include "tourmaline_raid.h"')

# --- keep the boss alive while phases are left
sub('src/battle_script_commands.c',
    '    BtlController_EmitHealthBarUpdate(battler, B_COMM_TO_CONTROLLER, min(gBattleStruct->passiveHpUpdate[battler], 10000));',
    '    if (gBattleStruct->passiveHpUpdate[battler] > 0) // Tourmaline: raid boss phases\n'
    '        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);\n'
    '    BtlController_EmitHealthBarUpdate(battler, B_COMM_TO_CONTROLLER, min(gBattleStruct->passiveHpUpdate[battler], 10000));')
sub('src/battle_script_commands.c',
    '    else\n    {\n        if (gBattleMons[battler].hp > gBattleStruct->passiveHpUpdate[battler])',
    '    else\n    {\n        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);\n'
    '        if (gBattleMons[battler].hp > gBattleStruct->passiveHpUpdate[battler])')
add_include('src/battle_script_commands.c', '#include "battle_scripts.h"', '#include "tourmaline_raid.h"')
load('src/battle_script_commands.c')
files['src/battle_script_commands.c'] += '''
// Tourmaline: the steps of BattleScript_TourmalineRaidPhase
void BS_TourmalineRaidBegin(void)
{
    NATIVE_ARGS();
    Tourmaline_RaidBegin();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineRaidHeal(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_RaidHeal())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

void BS_TourmalineRaidTryMega(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_RaidTryMega())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

void BS_TourmalineRaidMegaDone(void)
{
    NATIVE_ARGS();
    Tourmaline_RaidMegaDone();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineRaidBoosts(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_RaidBoosts())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

void BS_TourmalineRaidMoves(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_RaidMoves())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

void BS_TourmalineRaidEnd(void)
{
    NATIVE_ARGS();
    Tourmaline_RaidEnd();
    gBattlescriptCurrInstr = cmd->nextInstr;
}
'''

sub('src/battle_move_resolution.c',
    '        s32 dmgUpdate = min(gBattleStruct->moveDamage[battlerDef], 10000);',
    '        // Tourmaline: raid boss phases\n'
    '        gBattleStruct->moveDamage[battlerDef] = Tourmaline_RaidAdjustDamage(battlerDef, gBattleStruct->moveDamage[battlerDef]);\n'
    '        s32 dmgUpdate = min(gBattleStruct->moveDamage[battlerDef], 10000);')
sub('src/battle_move_resolution.c',
    '            // Deal damage to the battler\n            hpBefore = gBattleMons[cv->battlerDef].hp;',
    '            // Deal damage to the battler\n'
    '            gBattleStruct->moveDamage[cv->battlerDef] = Tourmaline_RaidAdjustDamage(cv->battlerDef, gBattleStruct->moveDamage[cv->battlerDef]);\n'
    '            hpBefore = gBattleMons[cv->battlerDef].hp;')
sub('src/battle_move_resolution.c',
    'static enum MoveEndResult MoveEndFormChange(struct BattleCalcValues *cv)\n{\n    enum MoveEndResult result = MOVEEND_RESULT_CONTINUE;\n',
    'static enum MoveEndResult MoveEndFormChange(struct BattleCalcValues *cv)\n{\n    enum MoveEndResult result = MOVEEND_RESULT_CONTINUE;\n\n'
    '    // Tourmaline: the raid boss enters its next phase (this step runs again afterwards)\n'
    '    if (Tourmaline_RaidPhasePending())\n'
    '    {\n'
    '        BattleScriptCall(BattleScript_TourmalineRaidPhase);\n'
    '        return MOVEEND_RESULT_RUN_SCRIPT;\n'
    '    }\n')
text = load('src/battle_move_resolution.c')
first_include = re.search(r'#include "[^"]+"\n', text).group(0)
sub('src/battle_move_resolution.c', first_include, first_include + '#include "tourmaline_raid.h"\n')

# --- no running, smart boss, bag rules, no Poké Balls, raid music, end of battle
sub('src/battle_main.c',
    '    if (FlagGet(WE_FLAG_NO_RUNNING))\n    {',
    '    if (FlagGet(WE_FLAG_NO_RUNNING) || Tourmaline_IsRaidActive())\n    {')
sub('src/battle_main.c',
    'bool32 IsWildMonSmart(void)\n{\n',
    'bool32 IsWildMonSmart(void)\n{\n    if (Tourmaline_IsRaidActive())\n        return TRUE;\n')
add_include('src/battle_main.c', '#include "battle_setup.h"', '#include "tourmaline_raid.h"')

sub('src/battle_util.c',
    '    if (IsTrainerBattle())\n        return FALSE;\n\n    switch (VarGet(B_VAR_NO_BAG_USE))',
    '    if (IsTrainerBattle())\n        return FALSE;\n    if (Tourmaline_IsRaidActive() && !Tourmaline_RaidAllowsBag())\n        return FALSE;\n\n    switch (VarGet(B_VAR_NO_BAG_USE))')
sub('src/battle_util.c',
    '    // Check if Player has a Mega Ring.\n',
    '    // Tourmaline: a raid boss Mega Evolves only when its phase says so\n'
    '    if (Tourmaline_IsRaidActive() && !IsOnPlayerSide(battler))\n'
    '        return FALSE;\n\n'
    '    // Check if Player has a Mega Ring.\n')
add_include('src/battle_util.c', '#include "battle_setup.h"', '#include "tourmaline_raid.h"')

sub('src/item_use.c',
    '    else if (FlagGet(WE_FLAG_NO_CATCHING) || !IsAllowedToUseBag())',
    '    else if (FlagGet(WE_FLAG_NO_CATCHING) || !IsAllowedToUseBag() || Tourmaline_IsRaidActive())')
add_include('src/item_use.c', '#include "global.h"', '#include "tourmaline_raid.h"')

sub('src/pokemon.c',
    'u16 GetBattleBGM(void)\n{\n',
    'u16 GetBattleBGM(void)\n{\n    if (Tourmaline_IsRaidActive())\n        return MUS_TM_VS_RAID;\n')
add_include('src/pokemon.c', '#include "pokemon.h"', '#include "tourmaline_raid.h"')

sub('src/battle_setup.c',
    'static void CB2_EndScriptedWildBattle(void)\n{\n',
    'static void CB2_EndScriptedWildBattle(void)\n{\n    Tourmaline_OnRaidBattleEnd();\n')
add_include('src/battle_setup.c', '#include "battle_setup.h"', '#include "tourmaline_raid.h"')

# --- the phase change script
sub('include/battle_scripts.h',
    'extern const u8 BattleScript_AttackerFormChangeMoveEffect[];',
    'extern const u8 BattleScript_AttackerFormChangeMoveEffect[];\nextern const u8 BattleScript_TourmalineRaidPhase[];')
load('data/battle_scripts_1.s')
files['data/battle_scripts_1.s'] += '''
@ Tourmaline: a raid boss enters its next phase (src/tourmaline_raid.c)
BattleScript_TourmalineRaidPhase::
	flushtextbox
	callnative BS_TourmalineRaidBegin
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_SCRIPTING, B_ANIM_TOTEM_FLARE
	waitanimation
	callnative BS_TourmalineRaidHeal
	.4byte BattleScript_TourmalineRaidMega
	playanimation BS_SCRIPTING, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
BattleScript_TourmalineRaidMega:
	callnative BS_TourmalineRaidTryMega
	.4byte BattleScript_TourmalineRaidBoosts
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	handleformchange BS_SCRIPTING, 0
	playanimation BS_SCRIPTING, B_ANIM_MEGA_EVOLUTION
	waitanimation
	handleformchange BS_SCRIPTING, 1
	callnative BS_TourmalineRaidMegaDone
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineRaidBoosts:
	callnative BS_TourmalineRaidBoosts
	.4byte BattleScript_TourmalineRaidMoves
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidMoves:
	callnative BS_TourmalineRaidMoves
	.4byte BattleScript_TourmalineRaidEnd
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidEnd:
	callnative BS_TourmalineRaidEnd
	return
'''

# --- overworld: specials, constants, the raid guide in Littleroot Town
load('data/specials.inc')
sub('data/specials.inc', '\tdef_special HealPlayerParty\n',
    '\tdef_special HealPlayerParty\n'
    '\tdef_special Tourmaline_StartRaidBattle, waitstate=1\n'
    '\tdef_special Tourmaline_FinishRaid\n'
    '\tdef_special Tourmaline_IsRaidCleared\n'
    '\tdef_special Tourmaline_BufferRaidText\n')
sub('data/event_scripts.s', '#include "constants/battle_tower.h"\n',
    '#include "constants/battle_tower.h"\n#include "constants/tourmaline_raids.h"\n')

load('data/maps/LittlerootTown/scripts.inc')
files['data/maps/LittlerootTown/scripts.inc'] += '''
@ Tourmaline: the raid guide offers the Mega Audino training raid
LittlerootTown_EventScript_RaidGuide::
	lock
	faceplayer
	setvar VAR_0x8004, RAID_TRAINING_AUDINO
	specialvar VAR_RESULT, Tourmaline_IsRaidCleared
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_EventScript_RaidGuideCleared
	setvar VAR_0x8005, RAID_TEXT_OFFER
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_EventScript_RaidGuideDecline
	setvar VAR_0x8005, RAID_TEXT_GO
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, RAID_TRAINING_AUDINO
	special Tourmaline_StartRaidBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishRaid
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_EventScript_RaidGuideEnd
	msgbox gStringVar4, MSGBOX_DEFAULT
LittlerootTown_EventScript_RaidGuideEnd:
	release
	end

LittlerootTown_EventScript_RaidGuideDecline:
	setvar VAR_0x8005, RAID_TEXT_DECLINE
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end

LittlerootTown_EventScript_RaidGuideCleared:
	setvar VAR_0x8005, RAID_TEXT_CLEARED
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
'''

map_path = 'data/maps/LittlerootTown/map.json'
map_data = json.loads(load(map_path))
if any(o.get('script') == 'LittlerootTown_EventScript_RaidGuide' for o in map_data['object_events']):
    sys.exit('the raid guide is already on the map')
map_data['object_events'].append({
    'graphics_id': 'OBJ_EVENT_GFX_EXPERT_F',
    'x': 16,
    'y': 14,
    'elevation': 3,
    'movement_type': 'MOVEMENT_TYPE_FACE_DOWN',
    'movement_range_x': 0,
    'movement_range_y': 0,
    'trainer_type': 'TRAINER_TYPE_NONE',
    'trainer_sight_or_berry_tree_id': '0',
    'script': 'LittlerootTown_EventScript_RaidGuide',
    'flag': '0',
})
files[map_path] = json.dumps(map_data, indent=2, ensure_ascii=False) + '\n'

for path, text in files.items():
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
print('patched', len(files), 'files')
