#!/usr/bin/env python3
"""Tourmaline: totem battles. Run from the repository root (copies the new files from dev_scripts/tourmaline/totem)."""
import json, os, re, shutil

SRC = 'dev_scripts/tourmaline/totem/'


def patch(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    assert s.count(old) >= 1, (path, old[:60])
    s = s.replace(old, new, count)
    open(path, 'w', encoding='utf-8').write(s)


def done(path, marker):
    return marker in open(path, encoding='utf-8').read()


# ------------------------------------------------------------ new files
for name, dest in (('tourmaline_totem.h', 'include/tourmaline_totem.h'), ('tourmaline_totem.c', 'src/tourmaline_totem.c'),
                   ('tourmaline_totems_data.h', 'src/data/tourmaline_totems.h'),
                   ('tourmaline_totems_const.h', 'include/constants/tourmaline_totems.h'),
                   ('tourmaline_totem.inc', 'data/scripts/tourmaline_totem.inc')):
    shutil.copy(SRC + name, dest)

# ------------------------------------------------------------ the totem is a raid boss
p = 'include/constants/tourmaline_raids.h'
if not done(p, 'RAID_TOTEM_GENGAR'):
    patch(p, '#define RAID_COUNT            5', '#define RAID_TOTEM_GENGAR     5 // the totem of TOTEM_GENGAR\n#define RAID_COUNT            6')
p = 'src/data/tourmaline_raids.h'
if not done(p, '[RAID_TOTEM_GENGAR]'):
    s = open(p, encoding='utf-8').read()
    i = s.rindex('};')
    s = s[:i] + open(SRC + 'raid_totem_gengar.h', encoding='utf-8').read() + s[i:]
    open(p, 'w', encoding='utf-8').write(s)

p = 'src/tourmaline_raid.c'
if not done(p, 'void Tourmaline_RaidPrepare(u32 id)'):
    patch(p, '''// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)''', '''// tourmaline_totem.c: the totem battle starts the raid of its totem
void Tourmaline_RaidPrepare(u32 id)
{
    if (id >= RAID_COUNT)
        return;
    CreateRaidBoss(&sRaids[id]);
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
    sRaid.id = id;
    sRaid.active = TRUE;
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
}

// special, VAR_0x8004 = raid id; use with waitstate
void Tourmaline_StartRaidBattle(void)''')
    patch('include/tourmaline_raid.h', 'void Tourmaline_StartRaidBattle(void);', 'void Tourmaline_StartRaidBattle(void);\nvoid Tourmaline_RaidPrepare(u32 id);')

# ------------------------------------------------------------ the player fights alone
p = 'src/battle_controllers.c'
if not done(p, 'tourmaline_totem.h'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''bool32 TwoPlayerIntroMons(enum BattlerId battler) // Double battle with both player Pokémon active.
{
    return''', '''bool32 TwoPlayerIntroMons(enum BattlerId battler) // Double battle with both player Pokémon active.
{
    if (Tourmaline_TotemPlayerSolo()) // Tourmaline: in a totem battle the player fights alone
        return FALSE;
    return''')
    patch(p, '''        if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
            gBattlerPartyIndexes[1] = PARTY_SLOT_0, gBattlerPartyIndexes[3] = PARTY_SLOT_0;''', '''        if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
            gBattlerPartyIndexes[1] = PARTY_SLOT_0, gBattlerPartyIndexes[3] = PARTY_SLOT_0;
        // Tourmaline: in a totem battle the player's second place stays empty
        if (Tourmaline_TotemPlayerSolo())
            gBattlerPartyIndexes[2] = gBattlerPartyIndexes[0];''')

p = 'src/battle_main.c'
if not done(p, 'tourmaline_totem.h'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''                if (!IsBattlerAlive(battler) || gBattleMons[battler].species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
                    gAbsentBattlerFlags |= 1u << battler;
            }
        }''', '''                if (!IsBattlerAlive(battler) || gBattleMons[battler].species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
                    gAbsentBattlerFlags |= 1u << battler;
            }
            Tourmaline_TotemOnBattleStart(); // Tourmaline: the player fights alone in a totem battle
        }''')

p = 'src/party_menu.c'
if not done(p, 'tourmaline_totem.h'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''    else if (!IsDoubleBattle())
    {
        j = 1;''', '''    else if (!IsDoubleBattle() || Tourmaline_TotemPlayerSolo()) // Tourmaline: a totem battle has one player Pokémon
    {
        j = 1;''')

# ------------------------------------------------------------ calls at the end of a turn
p = 'include/constants/battle_end_turn.h'
if not done(p, 'ENDTURN_TOURMALINE_TOTEM'):
    patch(p, '    ENDTURN_DYNAMAX,\n', '    ENDTURN_DYNAMAX,\n    ENDTURN_TOURMALINE_TOTEM, // Tourmaline: the totem calls a partner\n')
p = 'src/battle_end_turn.c'
if not done(p, 'HandleEndTurnTourmalineTotem'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, 'static bool32 (*const sEndTurnEffectHandlers[])(struct BattleCalcValues *cv, enum BattlerId battler) =',
          '''// Tourmaline: the totem may call a partner (and gets angry when one fainted)
static bool32 HandleEndTurnTourmalineTotem(struct BattleCalcValues *cv, enum BattlerId battler)
{
    if (Tourmaline_TotemTryCall())
        return TRUE; // runs again after the script
    gBattleStruct->eventState.endTurn++;
    return FALSE;
}

static bool32 (*const sEndTurnEffectHandlers[])(struct BattleCalcValues *cv, enum BattlerId battler) =''')
    patch(p, '    [ENDTURN_DYNAMAX] = HandleEndTurnDynamax,\n', '    [ENDTURN_DYNAMAX] = HandleEndTurnDynamax,\n    [ENDTURN_TOURMALINE_TOTEM] = HandleEndTurnTourmalineTotem,\n')

# ------------------------------------------------------------ music, texts, the end of the battle
p = 'src/pokemon.c'
if not done(p, 'Tourmaline_GetTotemMusic'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''u16 GetBattleBGM(void)
{
    if (Tourmaline_IsRaidActive())''', '''u16 GetBattleBGM(void)
{
    if (Tourmaline_IsTotemActive())
        return Tourmaline_GetTotemMusic();
    if (Tourmaline_IsRaidActive())''')

p = 'include/constants/battle_string_ids.h'
if not done(p, 'STRINGID_TOURMALINE_TOTEM'):
    patch(p, '    STRINGID_TOURMALINE_BANNED_MOVE,\n', '    STRINGID_TOURMALINE_BANNED_MOVE,\n    STRINGID_TOURMALINE_TOTEM,\n')
p = 'src/battle_message.c'
if not done(p, 'STRINGID_TOURMALINE_TOTEM'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '    [STRINGID_TOURMALINE_BANNED_MOVE]               = COMPOUND_STRING(""),\n',
          '    [STRINGID_TOURMALINE_BANNED_MOVE]               = COMPOUND_STRING(""),\n    [STRINGID_TOURMALINE_TOTEM]                     = COMPOUND_STRING(""),\n')
    patch(p, '''    case STRINGID_TOURMALINE_BANNED_MOVE:''', '''    case STRINGID_TOURMALINE_TOTEM:
        stringPtr = Tourmaline_GetTotemBattleMessage();
        break;
    case STRINGID_TOURMALINE_BANNED_MOVE:''')
    patch(p, '''    case STRINGID_INTROMSG: // first battle msg
        if (Tourmaline_IsRaidActive())''', '''    case STRINGID_INTROMSG: // first battle msg
        if (Tourmaline_IsTotemActive())
        {
            stringPtr = Tourmaline_GetTotemIntroMessage();
        }
        else if (Tourmaline_IsRaidActive())''')

p = 'src/battle_script_commands.c'
if not done(p, 'tourmaline_totem.h'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''static bool32 NoAliveMonsForOpponent(void)
{
    if (DoesPartyHaveBattleReadyMons(B_TRAINER_OPPONENT_A))''', '''static bool32 NoAliveMonsForOpponent(void)
{
    if (Tourmaline_TotemOpponentLost()) // Tourmaline: the partners flee once the totem is beaten
        return TRUE;
    if (DoesPartyHaveBattleReadyMons(B_TRAINER_OPPONENT_A))''')
    patch(p, '// Tourmaline: the steps of BattleScript_TourmalineRaidPhase\n', '''// Tourmaline: the steps of BattleScript_TourmalineTotemCall and _TotemAnger
void BS_TourmalineTotemCallBegin(void)
{
    NATIVE_ARGS();
    Tourmaline_TotemCallBegin();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineTotemCallPartner(void)
{
    NATIVE_ARGS();
    Tourmaline_TotemCallPartner();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineTotemArrived(void)
{
    NATIVE_ARGS();
    Tourmaline_TotemArrived();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineTotemPartnerAura(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_TotemPartnerAura())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

void BS_TourmalineTotemCallEnd(void)
{
    NATIVE_ARGS();
    Tourmaline_TotemCallEnd();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineTotemAnger(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    if (Tourmaline_TotemAnger())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

// Tourmaline: the steps of BattleScript_TourmalineRaidPhase
''')

p = 'src/pokeball.c'
if not done(p, 'Tourmaline_TotemHidesBall'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''        gSprites[ballSpriteId].callback = GetOpponentMonSendOutCallback();
        DoPokeballSendOutSoundEffect(battler);
        break;''', '''        gSprites[ballSpriteId].callback = GetOpponentMonSendOutCallback();
        DoPokeballSendOutSoundEffect(battler);
        // Tourmaline: a totem partner appears in a flash of light, without a Poké Ball
        if (Tourmaline_TotemHidesBall(battler))
            gSprites[ballSpriteId].invisible = TRUE;
        break;''')

p = 'src/battle_setup.c'
if not done(p, 'Tourmaline_OnTotemBattleEnd'):
    patch(p, '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_totem.h"\n')
    patch(p, '''static void CB2_EndScriptedWildBattle(void)
{
    Tourmaline_OnRaidBattleEnd();''', '''static void CB2_EndScriptedWildBattle(void)
{
    Tourmaline_OnTotemBattleEnd();
    Tourmaline_OnRaidBattleEnd();''')

# ------------------------------------------------------------ battle scripts and the call animation
p = 'data/battle_scripts_1.s'
if not done(p, 'BattleScript_TourmalineTotemCall::'):
    s = open(p, encoding='utf-8').read()
    s += open(SRC + 'totem_scripts.s', encoding='utf-8').read()
    open(p, 'w', encoding='utf-8').write(s)
    patch('include/battle_scripts.h', 'extern const u8 BattleScript_TourmalineRaidPhase[];',
          'extern const u8 BattleScript_TourmalineRaidPhase[];\nextern const u8 BattleScript_TourmalineTotemCall[];\nextern const u8 BattleScript_TourmalineTotemAnger[];')

p = 'include/constants/battle_anim.h'
if not done(p, 'B_ANIM_TM_TOTEM_CALL'):
    patch(p, '#define NUM_B_ANIMS_GENERAL             71', '#define B_ANIM_TM_TOTEM_CALL            71 // Tourmaline: the totem calls for help\n#define NUM_B_ANIMS_GENERAL             72')
    patch('src/battle_anim.c', '    [B_ANIM_TM_ECLIPSE]             = gBattleAnimGeneral_TmEclipse,\n',
          '    [B_ANIM_TM_ECLIPSE]             = gBattleAnimGeneral_TmEclipse,\n    [B_ANIM_TM_TOTEM_CALL]          = gBattleAnimGeneral_TourmalineTotemCall,\n')
    patch('include/battle_anim_scripts.h', 'extern const u8 gBattleAnimGeneral_TourmalineRaidPhase[];',
          'extern const u8 gBattleAnimGeneral_TourmalineRaidPhase[];\nextern const u8 gBattleAnimGeneral_TourmalineTotemCall[];')
    s = open('data/battle_anim_scripts.s', encoding='utf-8').read()
    s += open(SRC + 'totem_anim.s', encoding='utf-8').read()
    open('data/battle_anim_scripts.s', 'w', encoding='utf-8').write(s)

# ------------------------------------------------------------ overworld: the event script and a guide in Littleroot Town
p = 'data/event_scripts.s'
if not done(p, 'tourmaline_totem.inc'):
    patch(p, '\t.include "data/scripts/tourmaline_raid.inc"\n', '\t.include "data/scripts/tourmaline_raid.inc"\n\t.include "data/scripts/tourmaline_totem.inc"\n')
    patch(p, '#include "constants/tourmaline_raids.h"\n', '#include "constants/tourmaline_raids.h"\n#include "constants/tourmaline_totems.h"\n')
p = 'data/maps/LittlerootTown/scripts.inc'
if not done(p, 'LittlerootTown_EventScript_TotemGuide'):
    patch(p, '''LittlerootTown_EventScript_RaidGuide::
	setvar VAR_0x8004, RAID_TRAINING_AUDINO
	goto Common_EventScript_RaidGuide
''', '''LittlerootTown_EventScript_RaidGuide::
	setvar VAR_0x8004, RAID_TRAINING_AUDINO
	goto Common_EventScript_RaidGuide

@ Tourmaline: the totem guide offers the trial of Totem Gengar
LittlerootTown_EventScript_TotemGuide::
	setvar VAR_0x8004, TOTEM_GENGAR
	goto Common_EventScript_TotemGuide
''')
p = 'data/maps/LittlerootTown/map.json'
m = json.load(open(p, encoding='utf-8'))
if not any(o.get('script') == 'LittlerootTown_EventScript_TotemGuide' for o in m['object_events']):
    m['object_events'].append({
        'graphics_id': 'OBJ_EVENT_GFX_EXPERT_M', 'x': 18, 'y': 14, 'elevation': 3,
        'movement_type': 'MOVEMENT_TYPE_FACE_DOWN', 'movement_range_x': 0, 'movement_range_y': 0,
        'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0',
        'script': 'LittlerootTown_EventScript_TotemGuide', 'flag': '0'})
    open(p, 'w', encoding='utf-8').write(json.dumps(m, indent=2, ensure_ascii=False) + '\n')
p = 'data/specials.inc'
if not done(p, 'Tourmaline_StartTotemBattle'):
    patch(p, '\tdef_special Tourmaline_StartRaidBattle, waitstate=1\n', '\tdef_special Tourmaline_StartRaidBattle, waitstate=1\n\tdef_special Tourmaline_StartTotemBattle, waitstate=1\n\tdef_special Tourmaline_IsTotemCleared\n\tdef_special Tourmaline_BufferTotemText\n')
print('totem ok')
