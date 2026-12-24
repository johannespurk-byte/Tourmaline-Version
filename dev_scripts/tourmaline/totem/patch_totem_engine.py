"""Tourmaline: hooks of the totem battle system that is independent of the raids (already applied)."""
import re


def edit(p, *reps):
    s = open(p).read()
    for a, b in reps:
        assert s.count(a) == 1, (p, a, s.count(a))
        s = s.replace(a, b)
    open(p, 'w').write(s)


def sub(p, pat, rep, n=1, flags=re.S):
    s = open(p).read()
    s, k = re.subn(pat, rep, s, flags=flags)
    assert k == n, (p, pat, k)
    open(p, 'w').write(s)


def include(p):
    s = open(p).read()
    if '"tourmaline_totem.h"' not in s:
        s = s.replace('#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_totem.h"\n', 1)
        open(p, 'w').write(s)


for f in ('battle_util', 'battle_z_move', 'battle_terastal', 'battle_dynamax', 'item_use', 'battle_bg', 'battle_interface', 'tourmaline_difficulty', 'battle_move_resolution'):
    include('src/%s.c' % f)
s = open('src/battle_stat_change.c').read()
i = s.index('\n', s.rindex('\n#include "') + 1) + 1
open('src/battle_stat_change.c', 'w').write(s[:i] + '#include "tourmaline_totem.h"\n' + s[i:])

# save: the totems get their own bits (the unused upper part of the raid bits)
edit('include/global.h',
     ('#define TOURMALINE_MAX_RAIDS        1024\n', '#define TOURMALINE_MAX_RAIDS        768\n#define TOURMALINE_MAX_TOTEMS       256 // the last bit is used by Tourmaline_MoveOldTotemWin\n'),
     ('    u8 tourmalineRaidBits2[(TOURMALINE_MAX_RAIDS - TOURMALINE_FIRST_RAIDS) / 8];\n',
      '    u8 tourmalineRaidBits2[(TOURMALINE_MAX_RAIDS - TOURMALINE_FIRST_RAIDS) / 8];\n    u8 tourmalineTotemBits[TOURMALINE_MAX_TOTEMS / 8];\n'))

# the totem is no raid any more
edit('include/constants/tourmaline_raids.h', ('#define RAID_TOTEM_GENGAR     5 // the totem of TOTEM_GENGAR\n', ''))
sub('include/constants/tourmaline_raids.h', r'(#define RAID_COUNT\s+)6\b', r'\g<1>5')
sub('src/data/tourmaline_raids.h', r'\n*(    //[^\n]*\n)*    \[RAID_TOTEM_GENGAR\] =\n    \{.*?\n    \},\n', '\n')
s = open('src/tourmaline_raid.c').read()
a = s.index('// tourmaline_totem.c: the totem battle starts the raid of its totem'); b = s.index('// special, VAR_0x8004 = raid id; use with waitstate')
s = s[:a] + s[b:]
s = s.replace('static bool32 IsRaidWon(u32 id)\n{\n', 'static bool32 IsRaidWon(u32 id)\n{\n    Tourmaline_MoveOldTotemWin();\n', 1)
s = s.replace('#include "tourmaline_raid.h"\n', '#include "tourmaline_raid.h"\n#include "tourmaline_totem.h"\n', 1)
# the barrier must not take its share off twice when the hit was also cut down to 1 HP
k = '''    newHp = hp - damage;
    if (newHp * 100 <= gBattleMons[battler].maxHP * raid->phases'''
assert s.count(k) == 1
s = s.replace(k, '    if (sRaid.shieldApplied)\n        sRaid.shieldDamage = damage;\n' + k)
open('src/tourmaline_raid.c', 'w').write(s)
sub('include/tourmaline_raid.h', r'void Tourmaline_RaidPrepare\(u32 id\);\n', '')

edit('src/item_use.c', ('    else if (Tourmaline_RaidCatching())', '    else if (Tourmaline_RaidCatching() || Tourmaline_TotemCatching())'),
     ('!IsAllowedToUseBag() || Tourmaline_IsRaidActive())', '!IsAllowedToUseBag() || Tourmaline_IsRaidActive() || Tourmaline_IsTotemActive())'))
for f, g in (('battle_z_move', 'GIMMICK_Z_MOVE'), ('battle_terastal', 'GIMMICK_TERA'), ('battle_util', 'GIMMICK_MEGA'), ('battle_util', 'GIMMICK_ULTRA_BURST'), ('battle_dynamax', 'GIMMICK_DYNAMAX')):
    edit('src/%s.c' % f, ('if (Tourmaline_RaidBlocksGimmick(battler, %s))' % g, 'if (Tourmaline_RaidBlocksGimmick(battler, %s) || Tourmaline_TotemBlocksGimmick(battler, %s))' % (g, g)))
edit('src/battle_terastal.c', ('else if (Tourmaline_RaidGrantsGimmick(battler, GIMMICK_TERA))', 'else if (Tourmaline_RaidGrantsGimmick(battler, GIMMICK_TERA) || Tourmaline_TotemGrantsGimmick(battler, GIMMICK_TERA))'))
edit('src/battle_dynamax.c', ('!Tourmaline_RaidGrantsGimmick(battler, GIMMICK_DYNAMAX)', '!Tourmaline_RaidGrantsGimmick(battler, GIMMICK_DYNAMAX) && !Tourmaline_TotemGrantsGimmick(battler, GIMMICK_DYNAMAX)'))
edit('src/battle_util.c',
     ('    Tourmaline_RaidKeepHp(battler, mon, hp, oldMaxHp);\n', '    Tourmaline_RaidKeepHp(battler, mon, hp, oldMaxHp);\n    Tourmaline_TotemKeepHp(battler, mon, hp, oldMaxHp);\n'),
     ('    if (Tourmaline_IsRaidActive() && !Tourmaline_RaidAllowsBag())\n        return FALSE;\n',
      '    if (Tourmaline_IsRaidActive() && !Tourmaline_RaidAllowsBag())\n        return FALSE;\n    if (Tourmaline_IsTotemActive() && !Tourmaline_TotemAllowsBag())\n        return FALSE;\n'),
     ('        || Tourmaline_RaidVictoryCatch()\n', '        || Tourmaline_RaidVictoryCatch()\n        || Tourmaline_TotemVictoryCatch()\n'),
     ('        || Tourmaline_RaidVictoryCatchGuaranteed()\n', '        || Tourmaline_RaidVictoryCatchGuaranteed()\n        || Tourmaline_TotemVictoryCatchGuaranteed()\n'),
     ('    if (battleScript == NULL && TmAbility_BlocksStatus(abilityDef, effect))',
      '    // Tourmaline: the aura of a totem\n    if (battleScript == NULL && Tourmaline_TotemIsImmune(battlerDef, TOTEM_IMMUNE_STATUS))\n        battleScript = BattleScript_TourmalineTotemProtected;\n\n'
      '    if (battleScript == NULL && TmAbility_BlocksStatus(abilityDef, effect))'))
edit('src/battle_stat_change.c', ('    if (CanAbilityPreventStatLoss(cv->abilities[cv->battlerDef]))\n    {\n        if (!st->onlyChecking)\n        {\n            MarkStatsAsDone(st, NUM_BATTLE_STATS);\n            st->script = BattleScript_AbilityNoStatLoss;\n        }\n    }\n',
     '    if (Tourmaline_TotemIsImmune(cv->battlerDef, TOTEM_IMMUNE_STAT_DROPS)) // Tourmaline: the aura of a totem\n    {\n        if (!st->onlyChecking)\n        {\n            MarkStatsAsDone(st, NUM_BATTLE_STATS);\n            st->script = BattleScript_TourmalineTotemProtected;\n        }\n    }\n'
     '    else if (CanAbilityPreventStatLoss(cv->abilities[cv->battlerDef]))\n    {\n        if (!st->onlyChecking)\n        {\n            MarkStatsAsDone(st, NUM_BATTLE_STATS);\n            st->script = BattleScript_AbilityNoStatLoss;\n        }\n    }\n'))

# damage
s = open('src/battle_script_commands.c').read()
k = 'gBattleStruct->passiveHpUpdate[battler] = Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]);'
assert s.count(k) == 2
s = s.replace(k, 'gBattleStruct->passiveHpUpdate[battler] = Tourmaline_TotemAdjustDamage(battler, Tourmaline_RaidAdjustDamage(battler, gBattleStruct->passiveHpUpdate[battler]), FALSE);')
a = s.index('// Tourmaline: the steps of BattleScript_TourmalineTotemCall and _TotemAnger'); b = s.index('// Tourmaline: the steps of BattleScript_TourmalineRaidPhase')
s = s[:a] + s[b:]
k = '''        case FAINTED_EFFECTS_BLOCK_VICTORY_CATCH:
'''
assert s.count(k) == 1
s = s.replace(k, k + '''            if (Tourmaline_TotemVictoryPending(gBattlerFainted)) // Tourmaline: runs again after the script
            {
                BattleScriptCall(BattleScript_TourmalineTotemVictory);
                return TRUE;
            }
''')
s = s.replace('                Tourmaline_RaidPrepareCatch(gBattlerFainted);\n', '                Tourmaline_RaidPrepareCatch(gBattlerFainted);\n                Tourmaline_TotemPrepareCatch(gBattlerFainted);\n')
open('src/battle_script_commands.c', 'w').write(s)
s = open('src/battle_move_resolution.c').read()
for d in ('battlerDef', 'cv->battlerDef'):
    k = '= Tourmaline_RaidAdjustDamage(%s, gBattleStruct->moveDamage[%s]);' % (d, d)
    assert s.count(k) == 1
    s = s.replace(k, '= Tourmaline_TotemAdjustDamage(%s, Tourmaline_RaidAdjustDamage(%s, gBattleStruct->moveDamage[%s]), TRUE);' % (d, d, d))
k = '    // Tourmaline: the raid boss enters its next phase (this step runs again afterwards)\n'
assert s.count(k) == 1
s = s.replace(k, '    // Tourmaline: a turning point of the totem, or its shield shatters (this step runs again afterwards)\n    if (Tourmaline_TotemStagePending())\n        return MOVEEND_RESULT_RUN_SCRIPT;\n\n' + k)
open('src/battle_move_resolution.c', 'w').write(s)

edit('src/battle_end_turn.c', ('    if (Tourmaline_TotemTryCall())', '    if (Tourmaline_TotemEndTurn())'),
     ('// Tourmaline: the totem may call a partner (and gets angry when one fainted)', "// Tourmaline: turning points of the totem, the pulse of its aura, its rage and its calls"))
edit('src/tourmaline_difficulty.c', ('    if (Tourmaline_IsRaidActive())\n        return TRUE;\n', '    if (Tourmaline_IsRaidActive() || Tourmaline_TotemAllowsTeraAndDynamax())\n        return TRUE;\n'))
edit('src/battle_interface.c', ('            Tourmaline_RaidMarkHpBar(battler, i, (u8 *)tile);\n', '            Tourmaline_RaidMarkHpBar(battler, i, (u8 *)tile);\n            Tourmaline_TotemMarkHpBar(battler, i, (u8 *)tile);\n'))
edit('src/battle_main.c',
     ('         && !Tourmaline_IsRaidActive()) // Tourmaline: the raid boss keeps the item the raid gives it',
      '         && !Tourmaline_IsRaidActive() && !Tourmaline_IsTotemActive()) // Tourmaline: raid bosses and totems keep their item'),
     ('        // Tourmaline: the opening of a raid\n', '        // Tourmaline: a totem awakens\n        if (Tourmaline_TotemOpeningPending())\n        {\n            BattleScriptPushCursorAndCallback(BattleScript_TourmalineTotemOpening);\n            return;\n        }\n        // Tourmaline: the opening of a raid\n'),
     ('    if (FlagGet(WE_FLAG_NO_RUNNING) || Tourmaline_IsRaidActive())', '    if (FlagGet(WE_FLAG_NO_RUNNING) || Tourmaline_IsRaidActive() || (Tourmaline_IsTotemActive() && !Tourmaline_TotemAllowsRun()))'),
     ('    if (Tourmaline_IsRaidActive())\n        return TRUE;\n#if WE_SMART', '    if (Tourmaline_IsRaidActive() || Tourmaline_TotemIsSmart())\n        return TRUE;\n#if WE_SMART'))
s = open('src/battle_bg.c').read()
s = s.replace('    if (Tourmaline_IsRaidActive())\n        return BATTLE_ENVIRONMENT_RAID;\n', '    if (Tourmaline_IsTotemActive())\n        return Tourmaline_GetTotemEnvironment();\n    if (Tourmaline_IsRaidActive())\n        return BATTLE_ENVIRONMENT_RAID;\n')
s, n = re.subn(r'( +)Tourmaline_RaidTintPalettes\((\d), (\d)\);[^\n]*\n', lambda m: m[0] + '%sTourmaline_TotemTintPalettes(%s, %s); // Tourmaline: the colour of the aura\n' % (m[1], m[2], m[3]), s)
assert n == 3
open('src/battle_bg.c', 'w').write(s)

# battle scripts
s = open('data/battle_scripts_1.s').read()
a = s.index('@ Tourmaline: the totem calls a partner (src/tourmaline_totem.c)')
b = s.index('\treturn\n', s.index('BattleScript_TourmalineTotemAngerEnd:')) + 8
s = s[:a] + open('/tmp/totem_scripts.s').read() + s[b:]
if 'constants/tourmaline_totems.h' not in s:
    i = s.index('#include "constants/')
    s = s[:i] + '#include "constants/tourmaline_totems.h"\n' + s[i:]
open('data/battle_scripts_1.s', 'w').write(s)
s = open('include/battle_scripts.h').read()
s = re.sub(r'extern const u8 BattleScript_TourmalineTotem\w+\[\];\n', '', s)
i = s.index('extern const u8 BattleScript_TourmalineRaidPhase[];')
s = s[:i] + ''.join('extern const u8 BattleScript_TourmalineTotem%s[];\n' % n for n in ('Opening', 'Action', 'Shatter', 'Call', 'Victory', 'TimeUp', 'Protected')) + s[i:]
open('include/battle_scripts.h', 'w').write(s)

# overworld
edit('data/specials.inc', ('\tdef_special Tourmaline_IsTotemCleared\n', '\tdef_special Tourmaline_FinishTotem\n\tdef_special Tourmaline_IsTotemCleared\n'))
edit('data/scripts/tourmaline_totem.inc', ('Tourmaline_FinishRaid', 'Tourmaline_FinishTotem'))

# arenas
ARENAS = [('NIGHT', 'TmTotemNight', 'Night Shrine', 'BURIAL', 'BuildingNP'), ('JUNGLE', 'TmTotemJungle', 'Jungle Altar', 'GRASS', ''), ('FIRE', 'TmTotemFire', 'Fire Altar', 'VOLCANO', ''), ('SEA', 'TmTotemSea', 'Sunken Temple', 'WATER', '')]
edit('include/constants/battle.h', ('    BATTLE_ENVIRONMENT_ETERNITY,\n', '    BATTLE_ENVIRONMENT_ETERNITY,\n' + ''.join('    BATTLE_ENVIRONMENT_TOTEM_%s,\n' % a[0] for a in ARENAS)))
s = open('src/data/battle_environment.h').read()
raid = re.search(r'    \[BATTLE_ENVIRONMENT_RAID\] =\n    \{.*?\n    \},\n', s, re.S)[0]
i = s.index('};\n\nstatic const struct {\n    u8 mapScene;')
s = s[:i] + ''.join(raid.replace('ENVIRONMENT_RAID', 'ENVIRONMENT_TOTEM_' + a).replace('Raid Den', t).replace('TmRaid', n) for a, n, t, _, _ in ARENAS) + s[i:]
open('src/data/battle_environment.h', 'w').write(s)
s = open('src/data/graphics/battle_environment.h').read()
l = ''.join(x + '\n' for x in s.split('\n') if 'TmRaid' in x)
s = s.replace(l, l + ''.join(l.replace('TmRaid', n).replace('/raid/', '/totem_%s/' % a.lower()) for a, n, *_ in ARENAS))
open('src/data/graphics/battle_environment.h', 'w').write(s)
s = open('include/graphics.h').read()
l = ''.join(x + '\n' for x in s.split('\n') if 'TmRaid' in x)
assert l in s
s = s.replace(l, l + ''.join(l.replace('TmRaid', n) for a, n, *_ in ARENAS))
open('include/graphics.h', 'w').write(s)
