#!/usr/bin/env python3
"""Tourmaline: three new abilities for the third batch of Megas.

 - Phantom Mirage (Spukbild, Mega Zoroark): the first damaging move that targets it after it
   comes in (or Mega Evolves) misses. Its Ghost moves are 20% stronger.
 - X-Ray Eyes (Roentgenblick, Mega Luxray): reveals the foes' held items when it comes in;
   its moves ignore the foes' abilities (like Mold Breaker).
 - Charged Web (Starkstromnetz, Mega Galvantula): when it comes in or Mega Evolves, a Sticky
   Web is laid around the foes that nothing can remove (Defog, Rapid Spin, Mortal Spin,
   Tidy Up) and that Court Change does not move.
Run from the repository root after patch_phoenix.py. Writes nothing if a step fails.
"""
import sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:300]}')
    files[p] = files[p].replace(old, new)

if 'ABILITY_CHARGED_WEB' in load('include/constants/abilities.h'):
    sys.exit('already patched')

# ---------------------------------------------------------------- the ability data
sub('include/constants/abilities.h', '    ABILITY_PHOENIX_ASH,\n',
    '    ABILITY_PHOENIX_ASH,\n    ABILITY_PHANTOM_MIRAGE,\n    ABILITY_X_RAY_EYES,\n    ABILITY_CHARGED_WEB,\n')
sub('src/data/abilities.h', '''        .name = _("Phoenix Ash"),
        .description = COMPOUND_STRING("Once per battle, rises again with full HP instead of fainting."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },
''', '''        .name = _("Phoenix Ash"),
        .description = COMPOUND_STRING("Once per battle, rises again with full HP instead of fainting."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_PHANTOM_MIRAGE] =
    {
        .name = _("Phantom Mirage"),
        .description = COMPOUND_STRING("The first hit after entering misses. Stronger Ghost moves."),
        .aiRating = 8,
        .breakable = TRUE,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_X_RAY_EYES] =
    {
        .name = _("X-Ray Eyes"),
        .description = COMPOUND_STRING("Sees the foes' items. Its moves ignore their abilities."),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_CHARGED_WEB] =
    {
        .name = _("Charged Web"),
        .description = COMPOUND_STRING("Lays a Sticky Web around the foes that can't be removed."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },
''')
NDE = 'src/tourmaline_names_de.c'
sub(NDE, '    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING("Phönixasche"),\n',
    '    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING("Phönixasche"),\n'
    '    [ABILITY_PHANTOM_MIRAGE] = COMPOUND_STRING("Spukbild"),\n'
    '    [ABILITY_X_RAY_EYES] = COMPOUND_STRING("Röntgenblick"),\n'
    '    [ABILITY_CHARGED_WEB] = COMPOUND_STRING("Starkstromnetz"),\n')
sub('src/tourmaline_descs_de.c', '''    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Steht einmal pro Kampf mit vollen KP wieder auf, statt zu fallen."),
''', '''    [ABILITY_PHOENIX_ASH] = COMPOUND_STRING(
        "{FONT_NARROWER}Steht einmal pro Kampf mit vollen KP wieder auf, statt zu fallen."),
    [ABILITY_PHANTOM_MIRAGE] = COMPOUND_STRING(
        "{FONT_NARROWER}Der erste Treffer nach dem Einwechseln geht daneben. Stärkere Geist-Attacken."),
    [ABILITY_X_RAY_EYES] = COMPOUND_STRING(
        "{FONT_NARROWER}Sieht die Items der Gegner. Seine Attacken ignorieren ihre Fähigkeiten."),
    [ABILITY_CHARGED_WEB] = COMPOUND_STRING(
        "{FONT_NARROWER}Legt ein Klebenetz um die Gegner, das niemand entfernen kann."),
''')

# ---------------------------------------------------------------- the code
files['include/tourmaline_mega_abilities.h'] = '''#ifndef GUARD_TOURMALINE_MEGA_ABILITIES_H
#define GUARD_TOURMALINE_MEGA_ABILITIES_H

// Tourmaline: the abilities Phantom Mirage, X-Ray Eyes and Charged Web (src/tourmaline_mega_abilities.c)
void Tourmaline_MegaAbilitiesReset(void);
void Tourmaline_MirageOnSwitchIn(u32 battler);
bool32 Tourmaline_MirageEvades(u32 battlerAtk, u32 battlerDef, u32 move);
bool32 Tourmaline_ChargedWebOnSwitchIn(u32 battler);
bool32 Tourmaline_IsWebLocked(u32 side);
const u8 *Tourmaline_GetChargedWebMessage(void);

#endif // GUARD_TOURMALINE_MEGA_ABILITIES_H
'''
files['src/tourmaline_mega_abilities.c'] = '''#include "global.h"
#include "battle.h"
#include "battle_ai_record.h"
#include "battle_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_mega_abilities.h"
#include "constants/abilities.h"

// Tourmaline: the abilities of the third batch of Megas, see include/tourmaline_mega_abilities.h.

static EWRAM_DATA u8 sMirageReady = 0;                     // one bit per battler
static EWRAM_DATA bool8 sWebLocked[NUM_BATTLE_SIDES] = {0}; // the Charged Web on this side

static const u8 sText_ChargedWeb_EN[] = _("A charged web spread out\\naround the opposing team!");
static const u8 sText_ChargedWeb_DE[] = _("Ein Starkstromnetz umgibt\\ndas gegnerische Team!");

void Tourmaline_MegaAbilitiesReset(void)
{
    sMirageReady = 0;
    sWebLocked[B_SIDE_PLAYER] = FALSE;
    sWebLocked[B_SIDE_OPPONENT] = FALSE;
}

// Phantom Mirage: ready again each time it comes in or Mega Evolves
void Tourmaline_MirageOnSwitchIn(u32 battler)
{
    sMirageReady |= 1u << battler;
}

// TRUE when the move misses because of Phantom Mirage (only the first damaging move)
bool32 Tourmaline_MirageEvades(u32 battlerAtk, u32 battlerDef, u32 move)
{
    if (!(sMirageReady & (1u << battlerDef)) || battlerAtk == battlerDef || IsBattleMoveStatus(move))
        return FALSE;
    if (GetBattlerAbility(battlerDef) != ABILITY_PHANTOM_MIRAGE)
        return FALSE;
    sMirageReady &= ~(1u << battlerDef);
    RecordAbilityBattle(battlerDef, ABILITY_PHANTOM_MIRAGE);
    return TRUE;
}

// Charged Web: lays the web around the foes (if there is none) and locks it
bool32 Tourmaline_ChargedWebOnSwitchIn(u32 battler)
{
    u32 side = GetBattlerSide(battler) ^ BIT_SIDE;

    if (sWebLocked[side] && IsHazardOnSide(side, HAZARDS_STICKY_WEB))
        return FALSE;
    if (!IsHazardOnSide(side, HAZARDS_STICKY_WEB))
    {
        PushHazardTypeToQueue(side, HAZARDS_STICKY_WEB);
        gSideTimers[side].stickyWebBattlerId = battler;
        gSideTimers[side].stickyWebBattlerSide = GetBattlerSide(battler);
    }
    sWebLocked[side] = TRUE;
    return TRUE;
}

bool32 Tourmaline_IsWebLocked(u32 side)
{
    return sWebLocked[side] && IsHazardOnSide(side, HAZARDS_STICKY_WEB);
}

const u8 *Tourmaline_GetChargedWebMessage(void)
{
    return TM_TEXT(sText_ChargedWeb_EN, sText_ChargedWeb_DE);
}
'''

# ---------------------------------------------------------------- switch-in
BU = 'src/battle_util.c'
sub(BU, '#include "tourmaline_phoenix.h"\n', '#include "tourmaline_phoenix.h"\n#include "tourmaline_mega_abilities.h"\n', count=load(BU).count('#include "tourmaline_phoenix.h"\n'))
if '#include "tourmaline_mega_abilities.h"' not in files[BU]:
    sub(BU, '#include "battle_util.h"\n', '#include "battle_util.h"\n#include "tourmaline_mega_abilities.h"\n')
sub(BU, '''        case ABILITY_MOLD_BREAKER:
            if (shouldAbilityTrigger)
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SWITCHIN_MOLDBREAKER;
                BattleScriptCall(BattleScript_SwitchInAbilityMsg);
                effect++;
            }
            break;
''', '''        case ABILITY_MOLD_BREAKER:
            if (shouldAbilityTrigger)
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SWITCHIN_MOLDBREAKER;
                BattleScriptCall(BattleScript_SwitchInAbilityMsg);
                effect++;
            }
            break;
        case ABILITY_PHANTOM_MIRAGE: // Tourmaline: Mega Zoroark
            Tourmaline_MirageOnSwitchIn(battler);
            break;
        case ABILITY_CHARGED_WEB: // Tourmaline: Mega Galvantula
            if (shouldAbilityTrigger && Tourmaline_ChargedWebOnSwitchIn(battler))
            {
                gBattlerAbility = battler;
                BattleScriptCall(BattleScript_TourmalineChargedWeb);
                effect++;
            }
            break;
        case ABILITY_X_RAY_EYES: // Tourmaline: Mega Luxray, Frisk and then Mold Breaker
            if (shouldAbilityTrigger)
            {
                enum BattlerId foe;

                for (foe = B_BATTLER_0; foe < gBattlersCount; foe++)
                {
                    if (!IsBattlerAlly(battler, foe) && IsBattlerAlive(foe) && gBattleMons[foe].item != ITEM_NONE)
                        break;
                }
                gBattlerAbility = gEffectBattler = battler;
                if (foe != gBattlersCount)
                {
                    BattleScriptCall(BattleScript_FriskActivates);
                }
                else
                {
                    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SWITCHIN_MOLDBREAKER;
                    BattleScriptCall(BattleScript_SwitchInAbilityMsg);
                }
                effect++;
            }
            break;
''')
sub(BU, '''    if (ability == ABILITY_MOLD_BREAKER
     || ability == ABILITY_TERAVOLT''', '''    if (ability == ABILITY_MOLD_BREAKER
     || ability == ABILITY_X_RAY_EYES // Tourmaline: Mega Luxray
     || ability == ABILITY_TERAVOLT''')
# Phantom Mirage: stronger Ghost moves
sub(BU, '''    case ABILITY_TOUGH_CLAWS:
        if (IsMoveMakingContact(battlerAtk, battlerDef, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], ctx->move))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.3));
        break;
''', '''    case ABILITY_TOUGH_CLAWS:
        if (IsMoveMakingContact(battlerAtk, battlerDef, ctx->abilities[battlerAtk], ctx->holdEffects[battlerAtk], ctx->move))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.3));
        break;
    case ABILITY_PHANTOM_MIRAGE: // Tourmaline: Mega Zoroark
        if (moveType == TYPE_GHOST)
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.2));
        break;
''')

# ---------------------------------------------------------------- Phantom Mirage: the miss
MR = 'src/battle_move_resolution.c'
sub(MR, '#include "tourmaline_phoenix.h"\n', '#include "tourmaline_phoenix.h"\n#include "tourmaline_mega_abilities.h"\n')
sub(MR, '''        if (ShouldSkipFailureCheckOnBattler(cv->battlerDef))
            continue;

        if (DoesMoveMissTarget(cv))
        {''', '''        if (ShouldSkipFailureCheckOnBattler(cv->battlerDef))
            continue;

        if (Tourmaline_MirageEvades(cv->battlerAtk, cv->battlerDef, cv->move) || DoesMoveMissTarget(cv))
        {''')

# ---------------------------------------------------------------- Charged Web: it stays
BSC = 'src/battle_script_commands.c'
sub(BSC, '#include "tourmaline_phoenix.h"\n', '#include "tourmaline_phoenix.h"\n#include "tourmaline_mega_abilities.h"\n')
sub(BSC, '''    for (u32 hazardType = HAZARDS_NONE + 1; hazardType < HAZARDS_MAX_COUNT; hazardType++)
    {
        bool32 checkOrClear = clear ? IsHazardOnSideAndClear(side, hazardType) : IsHazardOnSide(side, hazardType);''', '''    for (u32 hazardType = HAZARDS_NONE + 1; hazardType < HAZARDS_MAX_COUNT; hazardType++)
    {
        if (hazardType == HAZARDS_STICKY_WEB && Tourmaline_IsWebLocked(side)) // Tourmaline: Charged Web
            continue;
        bool32 checkOrClear = clear ? IsHazardOnSideAndClear(side, hazardType) : IsHazardOnSide(side, hazardType);''')
sub(BSC, '''        for (u32 hazardType = HAZARDS_NONE + 1; hazardType < HAZARDS_MAX_COUNT; hazardType++)
        {
            if (IsHazardOnSideAndClear(atkSide, hazardType))''', '''        for (u32 hazardType = HAZARDS_NONE + 1; hazardType < HAZARDS_MAX_COUNT; hazardType++)
        {
            if (hazardType == HAZARDS_STICKY_WEB && Tourmaline_IsWebLocked(atkSide)) // Tourmaline: Charged Web
                continue;
            if (IsHazardOnSideAndClear(atkSide, hazardType))''')
sub(BSC, '''                BattleScriptCall(BattleScript_RemoveHazards);
                return;
            }
        }
    }
    else
    {
        gBattlescriptCurrInstr = cmd->nextInstr;
    }
}
''', '''                BattleScriptCall(BattleScript_RemoveHazards);
                return;
            }
        }
        gBattlescriptCurrInstr = cmd->nextInstr; // Tourmaline: only a Charged Web is left
    }
    else
    {
        gBattlescriptCurrInstr = cmd->nextInstr;
    }
}
''')
# Court Change: the locked web stays where it is
SE = 'src/battle_set_effect.c'
sub(SE, '''    // Hazards
    u32 tempQueue[HAZARDS_MAX_COUNT] = {HAZARDS_NONE};''', '''    // Hazards (Tourmaline: a Charged Web stays where it is)
    bool32 lockedWeb[NUM_BATTLE_SIDES] = {Tourmaline_IsWebLocked(B_SIDE_PLAYER), Tourmaline_IsWebLocked(B_SIDE_OPPONENT)};
    for (u32 i = 0; i < NUM_BATTLE_SIDES; i++)
    {
        if (lockedWeb[i])
            RemoveHazardFromField(i, HAZARDS_STICKY_WEB);
    }
    u32 tempQueue[HAZARDS_MAX_COUNT] = {HAZARDS_NONE};''')
sub(SE, '''    // Track which side originally set the Sticky Web
    SWAP(sideTimerPlayer->stickyWebBattlerSide, sideTimerOpp->stickyWebBattlerSide, temp);
''', '''    // Track which side originally set the Sticky Web
    SWAP(sideTimerPlayer->stickyWebBattlerSide, sideTimerOpp->stickyWebBattlerSide, temp);
    for (u32 i = 0; i < NUM_BATTLE_SIDES; i++)
    {
        if (lockedWeb[i] && !IsHazardOnSide(i, HAZARDS_STICKY_WEB))
        {
            PushHazardTypeToQueue(i, HAZARDS_STICKY_WEB);
            gSideTimers[i].stickyWebBattlerSide = i ^ BIT_SIDE;
        }
    }
''')
if '#include "tourmaline_mega_abilities.h"' not in load(SE):
    i = files[SE].index('#include "battle_util.h"\n')
    files[SE] = files[SE][:i] + '#include "tourmaline_mega_abilities.h"\n' + files[SE][i:]

# ---------------------------------------------------------------- the messages and the script
sub('include/battle_scripts.h', 'extern const u8 BattleScript_TourmalinePhoenixAsh[];\n',
    'extern const u8 BattleScript_TourmalinePhoenixAsh[];\nextern const u8 BattleScript_TourmalineChargedWeb[];\n')
sub('data/battle_scripts_1.s', 'BattleScript_TourmalinePhoenixAsh::\n', '''BattleScript_TourmalineChargedWeb::
	call BattleScript_AbilityPopUp
	printstring STRINGID_TOURMALINE_CHARGED_WEB
	waitmessage B_WAIT_TIME_LONG
	return

BattleScript_TourmalinePhoenixAsh::
''')
sub('include/constants/battle_string_ids.h', '    STRINGID_TOURMALINE_PHOENIX,\n',
    '    STRINGID_TOURMALINE_PHOENIX,\n    STRINGID_TOURMALINE_CHARGED_WEB,\n')
BM = 'src/battle_message.c'
sub(BM, '    [STRINGID_TOURMALINE_PHOENIX]                   = COMPOUND_STRING(""),\n',
    '    [STRINGID_TOURMALINE_PHOENIX]                   = COMPOUND_STRING(""),\n'
    '    [STRINGID_TOURMALINE_CHARGED_WEB]               = COMPOUND_STRING(""),\n')
sub(BM, '''    case STRINGID_TOURMALINE_PHOENIX:
        stringPtr = Tourmaline_GetPhoenixBattleMessage();
        break;
''', '''    case STRINGID_TOURMALINE_PHOENIX:
        stringPtr = Tourmaline_GetPhoenixBattleMessage();
        break;
    case STRINGID_TOURMALINE_CHARGED_WEB:
        stringPtr = Tourmaline_GetChargedWebMessage();
        break;
''')
sub(BM, '#include "tourmaline_phoenix.h"\n', '#include "tourmaline_phoenix.h"\n#include "tourmaline_mega_abilities.h"\n')

# ---------------------------------------------------------------- reset at battle start
BMN = 'src/battle_main.c'
sub(BMN, '            Tourmaline_PhoenixReset();       // Tourmaline: Phoenix Ash works once per battle\n',
    '            Tourmaline_PhoenixReset();       // Tourmaline: Phoenix Ash works once per battle\n'
    '            Tourmaline_MegaAbilitiesReset(); // Tourmaline: Phantom Mirage, Charged Web\n')
sub(BMN, '#include "tourmaline_phoenix.h"\n', '#include "tourmaline_phoenix.h"\n#include "tourmaline_mega_abilities.h"\n')

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
