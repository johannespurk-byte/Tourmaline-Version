#!/usr/bin/env python3
# Tourmaline: raids with many more settings, and room in the save for (nearly) any number of
# secret codes and raids. Run once from the repository root, after patch_raids.py.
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

# ---------------------------------------------------------------- save data
edit('include/global.h', 'struct SaveBlock1\n{',
     '// Tourmaline: how many secret codes and raids the save has room for (one bit each)\n'
     '#define TOURMALINE_MAX_SECRET_CODES 1024\n'
     '#define TOURMALINE_MAX_RAIDS        512\n\n'
     'struct SaveBlock1\n{')
edit('include/global.h',
     '    struct DaycareMon route5DayCareMon;\n#endif\n    // sizeof: 0x3???\n};',
     '    struct DaycareMon route5DayCareMon;\n#endif\n'
     '    // Tourmaline: one bit for each secret code redeemed and each raid won\n'
     '    u8 tourmalineCodeBits[TOURMALINE_MAX_SECRET_CODES / 8];\n'
     '    u8 tourmalineRaidBits[TOURMALINE_MAX_RAIDS / 8];\n'
     '    // sizeof: 0x3???\n};')

# the flags the codes and raids used before are free again
path = 'include/constants/flags.h'
with open(path, encoding='utf-8') as f:
    text = f.read()
def unused(m):
    value = int(m.group(1), 16)
    return f'#define FLAG_UNUSED_0x{value:03X}    0x{value:02X} // Unused Flag'
text = re.sub(r'#define FLAG_SECRET_CODE_\d\d +0x([0-9A-F]{2}) //[^\n]*', unused, text)
text = re.sub(r'#define FLAG_RAID_CLEARED_\d\d +0x([0-9A-F]{2}) //[^\n]*', unused, text)
text = re.sub(r'#define SECRET_CODES_MAX +\d+\n', '', text)
text = re.sub(r'#define RAID_CLEARED_FLAGS_MAX +\d+\n', '', text)
with open(path, 'w', encoding='utf-8') as f:
    f.write(text)

# ---------------------------------------------------------------- secret codes
edit('include/tourmaline_secret_codes.h', '#define MAX_SECRET_CODE_REWARDS 4', '#define MAX_SECRET_CODE_REWARDS 8')
p = 'src/tourmaline_secret_codes.c'
edit(p, 'STATIC_ASSERT(ARRAY_COUNT(sSecretCodes) <= SECRET_CODES_MAX, TooManySecretCodes);',
     'STATIC_ASSERT(ARRAY_COUNT(sSecretCodes) <= TOURMALINE_MAX_SECRET_CODES, TooManySecretCodes_RaiseTourmaline_MaxSecretCodes);\n\n'
     'static bool32 IsCodeRedeemed(u32 id)\n{\n'
     '    return (gSaveBlock1Ptr->tourmalineCodeBits[id / 8] >> (id % 8)) & 1;\n}\n\n'
     'static void SetCodeRedeemed(u32 id)\n{\n'
     '    gSaveBlock1Ptr->tourmalineCodeBits[id / 8] |= 1 << (id % 8);\n}')
edit(p, 'static EWRAM_DATA u8 sCodeMessage[400] = {0};', 'static EWRAM_DATA u8 sCodeMessage[700] = {0};')
edit(p, 'if (!code->reusable && FlagGet(FLAG_SECRET_CODE_00 + id))', 'if (!code->reusable && IsCodeRedeemed(id))')
edit(p, '        FlagSet(FLAG_SECRET_CODE_00 + id);', '        SetCodeRedeemed(id);')

# ---------------------------------------------------------------- raid hooks
edit('src/pokemon.c', 'return MUS_TM_VS_RAID;', 'return Tourmaline_GetRaidMusic();')

edit('src/battle_util.c',
     '    }\n    if (gBattleMons[battler].volatiles.speedSwapped && GetConfig(B_MEGA_EVO_SPEED_SWAP) >= GEN_CHAMPIONS)\n'
     '        CopyMonLevelAndBaseStatsToBattleMon(battler, mon, FALSE);',
     '    }\n    // Tourmaline: a raid boss keeps its raised HP through form changes\n'
     '    Tourmaline_RaidKeepHp(battler, mon, hp, oldMaxHp);\n'
     '    if (gBattleMons[battler].volatiles.speedSwapped && GetConfig(B_MEGA_EVO_SPEED_SWAP) >= GEN_CHAMPIONS)\n'
     '        CopyMonLevelAndBaseStatsToBattleMon(battler, mon, FALSE);')

edit('src/battle_main.c',
     '    case FIRST_TURN_EVENTS_TOTEM_BOOST:\n',
     '    case FIRST_TURN_EVENTS_TOTEM_BOOST:\n'
     '        // Tourmaline: the opening of a raid\n'
     '        if (Tourmaline_RaidOpeningPending())\n'
     '        {\n'
     '            BattleScriptPushCursorAndCallback(BattleScript_TourmalineRaidOpening);\n'
     '            return;\n'
     '        }\n')

edit('include/battle_scripts.h',
     'extern const u8 BattleScript_TourmalineRaidPhase[];',
     'extern const u8 BattleScript_TourmalineRaidPhase[];\nextern const u8 BattleScript_TourmalineRaidOpening[];')

NATIVES = ['Ability', 'Shield', 'Weather', 'Terrain', 'PlayerStatus', 'PlayerStats']
natives = ''
for name in NATIVES:
    natives += (f'void BS_TourmalineRaid{name}(void)\n{{\n'
                '    NATIVE_ARGS(const u8 *skipInstr);\n'
                f'    if (Tourmaline_Raid{name}())\n'
                '        gBattlescriptCurrInstr = cmd->nextInstr;\n'
                '    else\n'
                '        gBattlescriptCurrInstr = cmd->skipInstr;\n}\n\n')
edit('src/battle_script_commands.c', 'void BS_TourmalineRaidEnd(void)\n', natives + 'void BS_TourmalineRaidEnd(void)\n')

SCRIPT = '''BattleScript_TourmalineRaidOpening::
	call BattleScript_TourmalineRaidPhase
	end3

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
	.4byte BattleScript_TourmalineRaidAbility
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
BattleScript_TourmalineRaidAbility:
	callnative BS_TourmalineRaidAbility
	.4byte BattleScript_TourmalineRaidBoosts
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineRaidBoosts:
	callnative BS_TourmalineRaidBoosts
	.4byte BattleScript_TourmalineRaidMoves
	playanimation BS_SCRIPTING, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidMoves:
	callnative BS_TourmalineRaidMoves
	.4byte BattleScript_TourmalineRaidShield
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidShield:
	callnative BS_TourmalineRaidShield
	.4byte BattleScript_TourmalineRaidWeather
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidWeather:
	callnative BS_TourmalineRaidWeather
	.4byte BattleScript_TourmalineRaidTerrain
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	call BattleScript_ActivateWeatherAbilities
BattleScript_TourmalineRaidTerrain:
	callnative BS_TourmalineRaidTerrain
	.4byte BattleScript_TourmalineRaidPlayerStatus
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_BATTLER_0, B_ANIM_RESTORE_BG
	call BattleScript_ActivateTerrainEffects
BattleScript_TourmalineRaidPlayerStatus:
	callnative BS_TourmalineRaidPlayerStatus
	.4byte BattleScript_TourmalineRaidPlayerStats
	statusanimation BS_TARGET
	updatestatusicon BS_TARGET
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidPlayerStats:
	callnative BS_TourmalineRaidPlayerStats
	.4byte BattleScript_TourmalineRaidEnd
	playanimation BS_TARGET, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidEnd:
	callnative BS_TourmalineRaidEnd
	return
'''
p = 'data/battle_scripts_1.s'
with open(p, encoding='utf-8') as f:
    text = f.read()
start = text.find('BattleScript_TourmalineRaidOpening::')
if start < 0:
    start = text.find('BattleScript_TourmalineRaidPhase::')
end_marker = 'BattleScript_TourmalineRaidEnd:\n\tcallnative BS_TourmalineRaidEnd\n\treturn\n'
end = text.find(end_marker, start) + len(end_marker)
if start < 0 or end < len(end_marker):
    sys.exit('raid battle script not found')
text = text[:start] + SCRIPT + text[end:]
with open(p, 'w', encoding='utf-8') as f:
    f.write(text)

# ---------------------------------------------------------------- one shared script for raid guides
COMMON = '''@ Tourmaline: a person that offers a raid. Set VAR_0x8004 to the raid (RAID_...) first:
@     MyMap_EventScript_Raid::
@         setvar VAR_0x8004, RAID_...
@         goto Common_EventScript_RaidGuide
Common_EventScript_RaidGuide::
	lock
	faceplayer
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, Tourmaline_IsRaidCleared
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_RaidGuideCleared
	setvar VAR_0x8005, RAID_TEXT_OFFER
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_RaidGuideDecline
	setvar VAR_0x8005, RAID_TEXT_GO
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_StartRaidBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishRaid
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RaidGuideEnd
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_RaidGuideEnd:
	release
	end

Common_EventScript_RaidGuideDecline:
	setvar VAR_0x8005, RAID_TEXT_DECLINE
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end

Common_EventScript_RaidGuideCleared:
	setvar VAR_0x8005, RAID_TEXT_CLEARED
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
'''
with open('data/scripts/tourmaline_raid.inc', 'w', encoding='utf-8') as f:
    f.write(COMMON)

p = 'data/event_scripts.s'
with open(p, encoding='utf-8') as f:
    text = f.read()
if 'data/scripts/tourmaline_raid.inc' not in text:
    anchor = '\t.include "data/scripts/std_msgbox.inc"\n'
    if anchor not in text:
        sys.exit('event_scripts.s: anchor not found')
    text = text.replace(anchor, anchor + '\t.include "data/scripts/tourmaline_raid.inc"\n', 1)
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)

p = 'data/maps/LittlerootTown/scripts.inc'
with open(p, encoding='utf-8') as f:
    text = f.read()
start = text.find('LittlerootTown_EventScript_RaidGuide::')
end_marker = 'LittlerootTown_EventScript_RaidGuideCleared:\n'
end = text.find(end_marker)
if start >= 0 and end >= 0:
    end = text.find('\tend\n', end) + len('\tend\n')
    text = (text[:start]
            + 'LittlerootTown_EventScript_RaidGuide::\n'
            + '\tsetvar VAR_0x8004, RAID_TRAINING_AUDINO\n'
            + '\tgoto Common_EventScript_RaidGuide\n'
            + text[end:])
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)

print('raids patched')
