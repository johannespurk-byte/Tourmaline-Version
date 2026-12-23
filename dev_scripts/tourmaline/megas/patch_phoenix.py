#!/usr/bin/env python3
"""Tourmaline: the ability Phoenix Ash (Mega Ho-Oh) and an exact form revert for Megas.

Phoenix Ash: once per battle, damage that would make the Pokemon faint leaves it at 1 HP;
right after the move it rises again with full HP.
Megas go back to exactly the form they had before (one Mega Vivillon for all 20 patterns).
Run from the repository root after patch_new_megas2.py. Writes nothing if a step fails.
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

if 'Tourmaline_PhoenixAdjustDamage' in load('src/battle_script_commands.c'):
    sys.exit('already patched')

files['include/tourmaline_phoenix.h'] = '''#ifndef GUARD_TOURMALINE_PHOENIX_H
#define GUARD_TOURMALINE_PHOENIX_H

// Tourmaline: the ability Phoenix Ash (Mega Ho-Oh). Once per battle and Pokemon, damage that
// would make it faint leaves it at 1 HP; right after the move it rises again with full HP.

void Tourmaline_PhoenixReset(void);
s32 Tourmaline_PhoenixAdjustDamage(u32 battler, s32 damage);
bool32 Tourmaline_PhoenixPending(void);
u32 Tourmaline_PhoenixBegin(void);
const u8 *Tourmaline_GetPhoenixBattleMessage(void);

#endif // GUARD_TOURMALINE_PHOENIX_H
'''

files['src/tourmaline_phoenix.c'] = '''#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_phoenix.h"
#include "constants/abilities.h"

// Tourmaline: the ability Phoenix Ash, see include/tourmaline_phoenix.h.

static EWRAM_DATA u8 sPhoenixUsed[NUM_BATTLE_SIDES] = {0}; // one bit per party slot
static EWRAM_DATA u8 sPhoenixPending = 0;                  // battler + 1, 0 = none

static const u8 sText_Phoenix_EN[] = _("{B_SCR_NAME_WITH_PREFIX} rose again\\nfrom its ashes!");
static const u8 sText_Phoenix_DE[] = _("{B_SCR_NAME_WITH_PREFIX} erhebt sich\\naus seiner Asche!");

void Tourmaline_PhoenixReset(void)
{
    sPhoenixUsed[B_SIDE_PLAYER] = 0;
    sPhoenixUsed[B_SIDE_OPPONENT] = 0;
    sPhoenixPending = 0;
}

// Called wherever a Pokemon loses HP (the same hit comes twice: for the HP bar, then for the
// real HP). The second time the damage is already below its HP.
s32 Tourmaline_PhoenixAdjustDamage(u32 battler, s32 damage)
{
    u32 side, bit;

    if (damage <= 0 || damage < (s32)gBattleMons[battler].hp || gBattleMons[battler].hp == 0)
        return damage;
    if (GetBattlerAbility(battler) != ABILITY_PHOENIX_ASH)
        return damage;
    side = GetBattlerSide(battler);
    bit = 1u << gBattlerPartyIndexes[battler];
    if (sPhoenixUsed[side] & bit)
        return damage;
    sPhoenixUsed[side] |= bit;
    sPhoenixPending = battler + 1;
    return gBattleMons[battler].hp - 1;
}

bool32 Tourmaline_PhoenixPending(void)
{
    return sPhoenixPending != 0 && IsBattlerAlive(sPhoenixPending - 1);
}

// Starts the rise: returns the battler and sets up the healing.
u32 Tourmaline_PhoenixBegin(void)
{
    u32 battler = sPhoenixPending - 1;

    sPhoenixPending = 0;
    gBattleStruct->passiveHpUpdate[battler] = -(s32)(gBattleMons[battler].maxHP - gBattleMons[battler].hp);
    gLastUsedAbility = ABILITY_PHOENIX_ASH;
    return battler;
}

const u8 *Tourmaline_GetPhoenixBattleMessage(void)
{
    return TM_TEXT(sText_Phoenix_EN, sText_Phoenix_DE);
}
'''

# ---------------------------------------------------------------- damage hook and native
BSC = 'src/battle_script_commands.c'
sub(BSC, '#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_phoenix.h"\n')
sub(BSC, '''    if (gBattleStruct->passiveHpUpdate[battler] > 0) // Tourmaline: raid boss phases
        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
''', '''    if (gBattleStruct->passiveHpUpdate[battler] > 0) // Tourmaline: raid boss phases
        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
    if (gBattleStruct->passiveHpUpdate[battler] > 0) // Tourmaline: Phoenix Ash
        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_PhoenixAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
''')
sub(BSC, '''        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
        if (gBattleMons[battler].hp > gBattleStruct->passiveHpUpdate[battler])''', '''        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
        gBattleStruct->passiveHpUpdate[battler] = Tourmaline_PhoenixAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);
        if (gBattleMons[battler].hp > gBattleStruct->passiveHpUpdate[battler])''')
sub(BSC, 'void BS_TourmalineRaidBegin(void)\n', '''void BS_TourmalinePhoenixBegin(void)
{
    NATIVE_ARGS();
    gBattleScripting.battler = Tourmaline_PhoenixBegin();
    gBattlescriptCurrInstr = cmd->nextInstr;
}

void BS_TourmalineRaidBegin(void)
''')

# ---------------------------------------------------------------- after the move: rise again
MR = 'src/battle_move_resolution.c'
sub(MR, '#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_phoenix.h"\n')
sub(MR, '''    // Tourmaline: the raid boss enters its next phase (this step runs again afterwards)
    if (Tourmaline_RaidPhasePending())''', '''    // Tourmaline: Phoenix Ash, the Pokemon rises again with full HP (this step runs again afterwards)
    if (Tourmaline_PhoenixPending())
    {
        BattleScriptCall(BattleScript_TourmalinePhoenixAsh);
        return MOVEEND_RESULT_RUN_SCRIPT;
    }

    // Tourmaline: the raid boss enters its next phase (this step runs again afterwards)
    if (Tourmaline_RaidPhasePending())''')
# move damage: the same hook where a move hits
sub(MR, """        gBattleStruct->moveDamage[battlerDef] = Tourmaline_RaidAdjustDamage(battlerDef, gBattleStruct->moveDamage[battlerDef]);
""", """        gBattleStruct->moveDamage[battlerDef] = Tourmaline_RaidAdjustDamage(battlerDef, gBattleStruct->moveDamage[battlerDef]);
        gBattleStruct->moveDamage[battlerDef] = Tourmaline_PhoenixAdjustDamage(battlerDef, gBattleStruct->moveDamage[battlerDef]); // Tourmaline: Phoenix Ash
""")
sub(MR, """            gBattleStruct->moveDamage[cv->battlerDef] = Tourmaline_RaidAdjustDamage(cv->battlerDef, gBattleStruct->moveDamage[cv->battlerDef]);
""", """            gBattleStruct->moveDamage[cv->battlerDef] = Tourmaline_RaidAdjustDamage(cv->battlerDef, gBattleStruct->moveDamage[cv->battlerDef]);
            gBattleStruct->moveDamage[cv->battlerDef] = Tourmaline_PhoenixAdjustDamage(cv->battlerDef, gBattleStruct->moveDamage[cv->battlerDef]);
""")
sub('include/battle_scripts.h', 'extern const u8 BattleScript_TourmalineRaidPhase[];\n',
    'extern const u8 BattleScript_TourmalineRaidPhase[];\nextern const u8 BattleScript_TourmalinePhoenixAsh[];\n')
sub('data/battle_scripts_1.s', 'BattleScript_TourmalineRaidPhase::\n', '''BattleScript_TourmalinePhoenixAsh::
	flushtextbox
	callnative BS_TourmalinePhoenixBegin
	call BattleScript_AbilityPopUpScripting
	playanimation BS_SCRIPTING, B_ANIM_TM_RAID_PHASE
	waitanimation
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
	printstring STRINGID_TOURMALINE_PHOENIX
	waitmessage B_WAIT_TIME_LONG
	return

BattleScript_TourmalineRaidPhase::
''')

# ---------------------------------------------------------------- the message
sub('include/constants/battle_string_ids.h', '    STRINGID_TOURMALINE_TOTEM,\n', '    STRINGID_TOURMALINE_TOTEM,\n    STRINGID_TOURMALINE_PHOENIX,\n')
BM = 'src/battle_message.c'
sub(BM, '    [STRINGID_TOURMALINE_TOTEM]                     = COMPOUND_STRING(""),\n',
    '    [STRINGID_TOURMALINE_TOTEM]                     = COMPOUND_STRING(""),\n'
    '    [STRINGID_TOURMALINE_PHOENIX]                   = COMPOUND_STRING(""),\n')
sub(BM, '''    case STRINGID_TOURMALINE_TOTEM:
        stringPtr = Tourmaline_GetTotemBattleMessage();
        break;
''', '''    case STRINGID_TOURMALINE_TOTEM:
        stringPtr = Tourmaline_GetTotemBattleMessage();
        break;
    case STRINGID_TOURMALINE_PHOENIX:
        stringPtr = Tourmaline_GetPhoenixBattleMessage();
        break;
''')
sub(BM, '#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_phoenix.h"\n')

# ---------------------------------------------------------------- reset at battle start
BMN = 'src/battle_main.c'
sub(BMN, '            Tourmaline_TotemOnBattleStart(); // Tourmaline: the player fights alone in a totem battle\n',
    '            Tourmaline_TotemOnBattleStart(); // Tourmaline: the player fights alone in a totem battle\n'
    '            Tourmaline_PhoenixReset();       // Tourmaline: Phoenix Ash works once per battle\n')
sub(BMN, '#include "tourmaline_totem.h"\n', '#include "tourmaline_totem.h"\n#include "tourmaline_phoenix.h"\n')

# ---------------------------------------------------------------- Megas go back to exactly their old form
BU = 'src/battle_util.c'
sub(BU, '''    // Appeared in battle and didn't faint
    if (gBattleStruct->partyState[B_SIDE_PLAYER][partyIndex].sentOut && GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HP) != 0)''',
    '''    // Tourmaline: a Mega goes back to exactly the form it had before (Mega Vivillon is one
    // form for all 20 patterns)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][partyIndex];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        enum Species original = gBattleStruct->partyState[B_SIDE_PLAYER][partyIndex].changedSpecies;

        if (original != SPECIES_NONE && original != species && gSpeciesInfo[species].isMegaEvolution
         && !gSpeciesInfo[original].isMegaEvolution)
        {
            SetMonData(mon, MON_DATA_SPECIES, &original);
            CalculateMonStats(mon);
            gBattleStruct->partyState[B_SIDE_PLAYER][partyIndex].changedSpecies = SPECIES_NONE;
            return TRUE;
        }
    }

    // Appeared in battle and didn't faint
    if (gBattleStruct->partyState[B_SIDE_PLAYER][partyIndex].sentOut && GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HP) != 0)''')

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
