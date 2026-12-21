# Tourmaline: raid bosses that can be caught after their last phase, and new
# animations for the phase change (power burst, barrier, barrier break, aura hit).

def edit(path, fn):
    s = open(path, encoding='utf-8').read()
    n = fn(s)
    assert n != s, path
    open(path, 'w', encoding='utf-8').write(n)
    print('patched', path)

def once(s, old, new):
    assert s.count(old) == 1, (old[:70], s.count(old))
    return s.replace(old, new)

# ---------------------------------------------------------------- raid header
def raid_h(s):
    s = once(s, 'enum RaidWeather\n', '''// what happens when the boss is beaten in its last phase
enum RaidCatch
{
    RAID_CATCH_NONE,        // it faints, as before
    RAID_CATCH_GUARANTEED,  // the player may throw one ball, which always catches it
    RAID_CATCH_RANDOM,      // the player may throw one ball, with the normal catch rate
};

enum RaidWeather
''')
    s = once(s, '''    bool8 repeatable;           // TRUE: can be fought again after the first win (no rewards then)
};''', '''    bool8 repeatable;           // TRUE: can be fought again after the first win (no rewards then)
    u8 catchMode;               // RAID_CATCH_*: may it be caught when it is beaten in its last phase?
};''')
    s = once(s, 'void Tourmaline_OnRaidBattleEnd(void);\n', '''void Tourmaline_OnRaidBattleEnd(void);
// battle: catching the boss after its last phase
bool32 Tourmaline_RaidVictoryCatch(void);
bool32 Tourmaline_RaidVictoryCatchGuaranteed(void);
void Tourmaline_RaidPrepareCatch(u32 battler);
bool32 Tourmaline_RaidCatching(void);
''')
    return s
edit('include/tourmaline_raid.h', raid_h)

# ---------------------------------------------------------------- raid code
def raid_c(s):
    s = once(s, '    u8 shield;          // % less damage the boss takes\n',
             '    u8 shield;          // % less damage the boss takes\n    bool8 catching;     // the boss is beaten and the player may throw a ball\n')
    s = once(s, '''    sRaid.finished = TRUE;
    sRaid.won = (gBattleOutcome == B_OUTCOME_WON);''', '''    sRaid.finished = TRUE;
    sRaid.won = (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT);
    sRaid.catching = FALSE;''')
    s = once(s, '''void Tourmaline_RaidKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp)
{
    if (!sRaid.active || battler != GetRaidBoss())
        return;''', '''void Tourmaline_RaidKeepHp(u32 battler, struct Pokemon *mon, u32 hp, u32 maxHp)
{
    if (!sRaid.active || sRaid.catching || battler != GetRaidBoss())
        return;''')
    s = once(s, 'bool32 Tourmaline_RaidPhasePending(void)\n', '''// The boss can be caught once it is beaten in its last phase (if the raid allows it).
bool32 Tourmaline_RaidVictoryCatch(void)
{
    return sRaid.active && GetRaid()->catchMode != RAID_CATCH_NONE && sRaid.phase >= GetRaid()->numPhases;
}

bool32 Tourmaline_RaidVictoryCatchGuaranteed(void)
{
    return Tourmaline_RaidVictoryCatch() && GetRaid()->catchMode == RAID_CATCH_GUARANTEED;
}

// The boss has been beaten: from now on its stats are its normal ones again (the caught
// Pokémon does not keep the raised HP), and a ball may be thrown at it.
void Tourmaline_RaidPrepareCatch(u32 battler)
{
    if (sRaid.active && battler == GetRaidBoss())
        sRaid.catching = TRUE;
}

bool32 Tourmaline_RaidCatching(void)
{
    return sRaid.active && sRaid.catching;
}

bool32 Tourmaline_RaidPhasePending(void)
''')
    # the shield animation shows whether the barrier rises or breaks
    a = s.index('bool32 Tourmaline_RaidShield(void)')
    b = s.index('\n}\n', a)
    body = s[a:b]
    nb = body.replace('''    if (shield == RAID_SHIELD_OFF)
    {''', '''    if (shield == RAID_SHIELD_OFF)
    {
        gBattleScripting.animArg1 = 1;''', 1)
    nb = nb.replace('''    sRaid.shield = shield;''', '''    sRaid.shield = shield;
    gBattleScripting.animArg1 = 0;''', 1)
    assert nb.count('animArg1') == 2, nb
    s = s[:a] + nb + s[b:]
    return s
edit('src/tourmaline_raid.c', raid_c)

# ---------------------------------------------------------------- victory catch
def util(s):
    s = once(s, '''    return HasAnyBattleFlags(BATTLE_TYPE_RAID)
        || FlagGet(B_FLAG_VICTORY_CATCH_RANDOM)
        || FlagGet(B_FLAG_VICTORY_CATCH_GUARANTEED);''', '''    return HasAnyBattleFlags(BATTLE_TYPE_RAID)
        || Tourmaline_RaidVictoryCatch()
        || FlagGet(B_FLAG_VICTORY_CATCH_RANDOM)
        || FlagGet(B_FLAG_VICTORY_CATCH_GUARANTEED);''')
    s = once(s, '''    return HasAnyBattleFlags(BATTLE_TYPE_RAID)
        || FlagGet(B_FLAG_VICTORY_CATCH_GUARANTEED);''', '''    return HasAnyBattleFlags(BATTLE_TYPE_RAID)
        || Tourmaline_RaidVictoryCatchGuaranteed()
        || FlagGet(B_FLAG_VICTORY_CATCH_GUARANTEED);''')
    return s
edit('src/battle_util.c', util)

def cmds(s):
    s = once(s, '''             && !IsOnPlayerSide(gBattlerFainted))
            {
                u8 hp = 1;''', '''             && !IsOnPlayerSide(gBattlerFainted))
            {
                u8 hp = 1;
                Tourmaline_RaidPrepareCatch(gBattlerFainted);''')
    if '#include "tourmaline_raid.h"' not in s:
        s = once(s, '#include "battle_script_commands.h"\n', '#include "battle_script_commands.h"\n#include "tourmaline_raid.h"\n')
    return s
edit('src/battle_script_commands.c', cmds)

def item_use(s):
    return once(s, '''    else if (FlagGet(WE_FLAG_NO_CATCHING) || !IsAllowedToUseBag() || Tourmaline_IsRaidActive())''',
                '''    else if (Tourmaline_RaidCatching())
        return BALL_THROW_ABLE;
    else if (FlagGet(WE_FLAG_NO_CATCHING) || !IsAllowedToUseBag() || Tourmaline_IsRaidActive())''')
edit('src/item_use.c', item_use)

# ---------------------------------------------------------------- animations
def anim_h(s):
    return once(s, '''#define B_ANIM_PROTECTED_ITSELF         64
#define NUM_B_ANIMS_GENERAL             65''', '''#define B_ANIM_PROTECTED_ITSELF         64
#define B_ANIM_TM_RAID_PHASE            65 // Tourmaline: a raid boss enters a new phase
#define B_ANIM_TM_RAID_SHIELD           66 // Tourmaline: its barrier rises (arg 0) or breaks (arg 1)
#define B_ANIM_TM_RAID_AURA             67 // Tourmaline: its aura hits the player's Pokémon
#define NUM_B_ANIMS_GENERAL             68''')
edit('include/constants/battle_anim.h', anim_h)

def anim_table(s):
    return once(s, '''    [B_ANIM_PROTECTED_ITSELF]       = gBattleAnimGeneral_ProtectedItself,
};''', '''    [B_ANIM_PROTECTED_ITSELF]       = gBattleAnimGeneral_ProtectedItself,
    [B_ANIM_TM_RAID_PHASE]          = gBattleAnimGeneral_TourmalineRaidPhase,
    [B_ANIM_TM_RAID_SHIELD]         = gBattleAnimGeneral_TourmalineRaidShield,
    [B_ANIM_TM_RAID_AURA]           = gBattleAnimGeneral_TourmalineRaidAura,
};''')
edit('src/battle_anim.c', anim_table)

def anim_ext(s):
    return once(s, 'extern const u8 gBattleAnimGeneral_ProtectedItself[];\n', '''extern const u8 gBattleAnimGeneral_ProtectedItself[];
extern const u8 gBattleAnimGeneral_TourmalineRaidPhase[];
extern const u8 gBattleAnimGeneral_TourmalineRaidShield[];
extern const u8 gBattleAnimGeneral_TourmalineRaidAura[];
''')
edit('include/battle_anim_scripts.h', anim_ext)

ANIMS = '''
@ Tourmaline: the raid boss gathers its power for a new phase: the screen goes dark,
@ the ground shakes, a pink aura and sparks build up, a flash, then pillars of light.
gBattleAnimGeneral_TourmalineRaidPhase::
	monbg ANIM_ATTACKER
	setalpha 12, 8
	fadetobg BG_DARK
	waitbgfadein
	createvisualtask SoundTask_PlayDynamaxCry, 0
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 50
	createvisualtask AnimTask_ElectricChargingParticles, 2, ANIM_ATTACKER, 60, 2, 12
	blend_color_cycle selector=F_PAL_ATTACKER, delay=0, num_blends=6, initial_blend_y=0, target_blend_y=12, color=RGB(31, 6, 20)
	call RainbowEndureEffect
	call RainbowEndureEffect
	call RainbowEndureEffect
	call RainbowEndureEffect
	delay 10
	loopsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER, 14, 4
	delay 30
	playsewithpan SE_ORB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 0, 16, RGB_WHITEALPHA
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 16, 0, RGB_WHITEALPHA
	createvisualtask AnimTask_ShakeMon, 2, ANIM_ATTACKER, 4, 0, 14, 1
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	call LightGeyser
	call LightGeyser
	call LightGeyser
	waitforvisualfinish
	call UnsetBackground
	clearmonbg ANIM_ATTACKER
	blendoff
	end

@ arg 0 = 0: a barrier rises around the boss; 1: the barrier breaks into shards
gBattleAnimGeneral_TourmalineRaidShield::
	jumpargeq 0, 1, TourmalineRaidShield_Break
	monbg ANIM_ATTACKER
	splitbgprio ANIM_ATTACKER
	setalpha 12, 8
	waitplaysewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER, 16
	createsprite gProtectSpriteTemplate, ANIM_ATTACKER, 2, 24, 0, 90
	blend_color_cycle selector=F_PAL_ATTACKER, delay=0, num_blends=3, initial_blend_y=0, target_blend_y=10, color=RGB(12, 28, 31)
	waitforvisualfinish
	clearmonbg ANIM_ATTACKER
	blendoff
	end
TourmalineRaidShield_Break:
	monbg ANIM_ATTACKER
	setalpha 12, 8
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 0, 12, RGB_WHITEALPHA
	createvisualtask AnimTask_ShakeMon, 2, ANIM_ATTACKER, 5, 0, 12, 1
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 0, -5, 8
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 1, 5, 9
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 2, 5, -8
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 2, -5, -8
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 1, -10, 0
	createsprite gTeraCrystalSpreadSpriteTemplate, ANIM_ATTACKER, 0, 0, 10, 0
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 12, 0, RGB_WHITEALPHA
	waitforvisualfinish
	clearmonbg ANIM_ATTACKER
	blendoff
	end

@ the aura of the boss strikes the player's Pokémon (played on it)
gBattleAnimGeneral_TourmalineRaidAura::
	monbg ANIM_ATTACKER
	setalpha 12, 8
	playsewithpan SE_M_PSYBEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_ShakeMon, 2, ANIM_ATTACKER, 3, 0, 14, 1
	blend_color_cycle selector=F_PAL_ATTACKER, delay=0, num_blends=3, initial_blend_y=0, target_blend_y=12, color=RGB(31, 6, 20)
	waitforvisualfinish
	clearmonbg ANIM_ATTACKER
	blendoff
	end
'''

def anim_s(s):
    return once(s, 'gBattleAnimGeneral_ProtectedItself::\n', ANIMS.lstrip('\n') + '\ngBattleAnimGeneral_ProtectedItself::\n')
edit('data/battle_anim_scripts.s', anim_s)

# ---------------------------------------------------------------- phase script
def script(s):
    s = once(s, '''	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_SCRIPTING, B_ANIM_TOTEM_FLARE
	waitanimation
	callnative BS_TourmalineRaidHeal''', '''	playanimation BS_SCRIPTING, B_ANIM_TM_RAID_PHASE
	waitanimation
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	callnative BS_TourmalineRaidHeal''')
    s = once(s, '''	.4byte BattleScript_TourmalineRaidBoosts
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	switchinabilities BS_SCRIPTING''', '''	.4byte BattleScript_TourmalineRaidBoosts
	call BattleScript_AbilityPopUpScripting
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	destroyabilitypopup
	switchinabilities BS_SCRIPTING''')
    s = once(s, '''	.4byte BattleScript_TourmalineRaidWeather
	printstring STRINGID_TOURMALINE_RAID''', '''	.4byte BattleScript_TourmalineRaidWeather
	playanimation BS_SCRIPTING, B_ANIM_TM_RAID_SHIELD, sB_ANIM_ARG1
	waitanimation
	printstring STRINGID_TOURMALINE_RAID''')
    s = once(s, '''	.4byte BattleScript_TourmalineRaidPlayerStats
	statusanimation BS_TARGET''', '''	.4byte BattleScript_TourmalineRaidPlayerStats
	playanimation BS_TARGET, B_ANIM_TM_RAID_AURA
	waitanimation
	statusanimation BS_TARGET''')
    s = once(s, '''	.4byte BattleScript_TourmalineRaidEnd
	playanimation BS_TARGET, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1''', '''	.4byte BattleScript_TourmalineRaidEnd
	playanimation BS_TARGET, B_ANIM_TM_RAID_AURA
	waitanimation
	playanimation BS_TARGET, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1''')
    return s
edit('data/battle_scripts_1.s', script)

# ---------------------------------------------------------------- example
def raids(s):
    return once(s, '''        .species = SPECIES_ABSOL,''', '''        .species = SPECIES_ABSOL,
        .catchMode = RAID_CATCH_GUARANTEED, // nach der letzten Phase fangbar''')
edit('src/data/tourmaline_raids.h', raids)
