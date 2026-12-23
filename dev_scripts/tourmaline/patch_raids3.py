#!/usr/bin/env python3
"""Tourmaline: raid types (Normal, Mega, Tera, Dynamax) and more phase settings.

- Each raid has a type. The boss never uses Mega Evolution, Z-Moves, Dynamax or Terastallization
  on its own; it gets them only from the raid. The player may use only what the type allows
  (Mega raid: Mega/Z, Tera raid: Tera, Dynamax raid: Dynamax), minus .blockPlayerGimmicks.
  In a Dynamax or Tera raid the player can Dynamax or Terastallize even without the Dynamax Band
  or a charged Tera Orb.
- Tera raid: the boss starts Terastallized (.teraType), and every phase can change its Tera type.
- Dynamax raid: the boss starts Dynamaxed (or Gigantamaxed with .gigantamax) and stays so.
- Every phase can change the species of the boss (e.g. Groudon -> Primal Groudon) and its held item.
- In a raid, the text box and menus are tinted in the colour of the raid type, and the intro
  names the raid type.
Run from the repository root. Writes nothing if any patch does not apply.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = load(path)
    n = text.count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = text.replace(old, new)


if 'RAID_TYPE_DYNAMAX' in load('include/tourmaline_raid.h'):
    sys.exit('already patched')

# ---------------------------------------------------------------- header
h = 'include/tourmaline_raid.h'
sub(h, '''// what happens when the boss is beaten in its last phase''', '''// what kind of raid it is: decides which gimmicks the boss and the player get
enum RaidType
{
    RAID_TYPE_NORMAL,       // no Tera, no Dynamax; the boss may Mega Evolve in a phase
    RAID_TYPE_MEGA,         // the boss Mega Evolves in a phase; the player may use Mega and Z
    RAID_TYPE_TERA,         // the boss is Terastallized; the player may Terastallize
    RAID_TYPE_DYNAMAX,      // the boss is Dynamaxed for the whole battle; the player may Dynamax
    RAID_TYPE_COUNT,
};

// for .blockPlayerGimmicks: what the player may NOT use, even if the raid type would allow it
#define RAID_GIMMICK_MEGA         (1 << 0)
#define RAID_GIMMICK_Z            (1 << 1)
#define RAID_GIMMICK_ULTRA_BURST  (1 << 2)
#define RAID_GIMMICK_DYNAMAX      (1 << 3)
#define RAID_GIMMICK_TERA         (1 << 4)
#define RAID_GIMMICK_ALL          0x1F

// what happens when the boss is beaten in its last phase''')
sub(h, '''    const u8 *message;          // shown when the phase starts (English); NULL = default text
    const u8 *messageDE;        // the same in German
};''', '''    const u8 *message;          // shown when the phase starts (English); NULL = default text
    const u8 *messageDE;        // the same in German
    u16 species;                // the boss turns into this species; SPECIES_NONE = no change
    u8 teraType;                // Tera raid: its new Tera type (TYPE_FIRE, ...); TYPE_NONE = no change
    u16 heldItem;               // the boss now holds this item; ITEM_NONE = no change
};''')
sub(h, '''    u8 catchMode;               // RAID_CATCH_*: may it be caught when it is beaten in its last phase?
};''', '''    u8 catchMode;               // RAID_CATCH_*: may it be caught when it is beaten in its last phase?
    u8 raidType;                // RAID_TYPE_*
    u8 teraType;                // Tera raid: its Tera type at the start; TYPE_NONE = its own type
    bool8 gigantamax;           // Dynamax raid: TRUE = it Gigantamaxes (if it has such a form)
    u8 blockPlayerGimmicks;     // RAID_GIMMICK_* the player may not use in this raid
};''')
sub(h, '''void BS_TourmalineRaidEnd(void);''', '''void BS_TourmalineRaidEnd(void);

// raid types
bool32 Tourmaline_RaidBlocksGimmick(u32 battler, u32 gimmick);
bool32 Tourmaline_RaidGrantsGimmick(u32 battler, u32 gimmick);
void Tourmaline_RaidTintPalettes(u32 firstPalette, u32 numPalettes);
bool32 Tourmaline_RaidSpecies(void);
bool32 Tourmaline_RaidDynamax(void);
bool32 Tourmaline_RaidTera(void);
bool32 Tourmaline_RaidHeldItem(void);
void BS_TourmalineRaidSpecies(void);
void BS_TourmalineRaidDynamax(void);
void BS_TourmalineRaidTera(void);
void BS_TourmalineRaidHeldItem(void);''')

# ---------------------------------------------------------------- raid logic
r = 'src/tourmaline_raid.c'
sub(r, '#include "pokemon.h"\n', '#include "palette.h"\n#include "pokemon.h"\n#include "util.h"\n#include "constants/rgb.h"\n')
sub(r, '''static const u8 sText_Intro_EN[]     = _("The raid boss {B_OPPONENT_MON1_NAME}\\nchallenges you!\\p");
static const u8 sText_Intro_DE[]     = _("Der Raid-Boss {B_OPPONENT_MON1_NAME}\\nstellt sich dir entgegen!\\p");''',
    '''static const u8 sText_Intro_EN[]     = _("The raid boss {B_OPPONENT_MON1_NAME}\\nchallenges you!\\p");
static const u8 sText_Intro_DE[]     = _("Der Raid-Boss {B_OPPONENT_MON1_NAME}\\nstellt sich dir entgegen!\\p");
static const u8 *const sText_IntroType[RAID_TYPE_COUNT][2] =
{
    [RAID_TYPE_MEGA]    = { COMPOUND_STRING("A Mega Raid begins!\\p"),    COMPOUND_STRING("Ein Mega-Raid beginnt!\\p") },
    [RAID_TYPE_TERA]    = { COMPOUND_STRING("A Tera Raid begins!\\p"),    COMPOUND_STRING("Ein Tera-Raid beginnt!\\p") },
    [RAID_TYPE_DYNAMAX] = { COMPOUND_STRING("A Dynamax Raid begins!\\p"), COMPOUND_STRING("Ein Dynamax-Raid beginnt!\\p") },
};
static const u8 sText_Species_EN[]   = _("{B_BUFF1} transforms\\ninto {B_BUFF2}!");
static const u8 sText_Species_DE[]   = _("{B_BUFF1} verwandelt sich\\nin {B_BUFF2}!");
static const u8 sText_Dynamax_EN[]   = _("Dynamax energy surges\\naround {B_OPPONENT_MON1_NAME}!");
static const u8 sText_Dynamax_DE[]   = _("Dynamax-Energie strömt\\num {B_OPPONENT_MON1_NAME}!");
static const u8 sText_TeraStart_EN[] = _("{B_OPPONENT_MON1_NAME} shines with\\nthe {B_BUFF1} Tera type!");
static const u8 sText_TeraStart_DE[] = _("{B_OPPONENT_MON1_NAME} erstrahlt im\\nTera-Typ {B_BUFF1}!");
static const u8 sText_TeraType_EN[]  = _("{B_OPPONENT_MON1_NAME} changed its\\nTera type to {B_BUFF1}!");
static const u8 sText_TeraType_DE[]  = _("{B_OPPONENT_MON1_NAME} wechselt seinen\\nTera-Typ zu {B_BUFF1}!");
static const u8 sText_HeldItem_EN[]  = _("{B_OPPONENT_MON1_NAME} now holds\\n{B_LAST_ITEM}!");
static const u8 sText_HeldItem_DE[]  = _("{B_OPPONENT_MON1_NAME} trägt jetzt\\n{B_LAST_ITEM}!");''')
sub(r, '''    u8 savedTarget;     // gBattlerTarget before the phase script
};''', '''    u8 savedTarget;     // gBattlerTarget before the phase script
    u8 savedAttacker;   // gBattlerAttacker before the phase script
};

static EWRAM_DATA u8 sRaidIntro[200] = {0};''')
sub(r, '''    sRaid.openingPending = sRaids[id].hasOpening;
    BattleSetup_StartScriptedWildBattle();''', '''    // a Tera or Dynamax boss changes right at the start
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
    BattleSetup_StartScriptedWildBattle();''')
sub(r, '''const u8 *Tourmaline_GetRaidIntroMessage(void)
{
    return TM_TEXT(sText_Intro_EN, sText_Intro_DE);
}''', '''const u8 *Tourmaline_GetRaidIntroMessage(void)
{
    u32 type = GetRaid()->raidType;

    if (type >= RAID_TYPE_COUNT || sText_IntroType[type][0] == NULL)
        return TM_TEXT(sText_Intro_EN, sText_Intro_DE);
    StringCopy(sRaidIntro, PickText(sText_IntroType[type]));
    StringAppend(sRaidIntro, TM_TEXT(sText_Intro_EN, sText_Intro_DE));
    return sRaidIntro;
}''')
sub(r, '''    if (!GetCurrentPhase()->megaEvolve || IsBattlerMegaEvolved(boss))
        return FALSE;''', '''    if (!GetCurrentPhase()->megaEvolve || IsBattlerMegaEvolved(boss))
        return FALSE;
    // no Mega Evolution in a Tera or Dynamax raid
    if (GetRaid()->raidType == RAID_TYPE_TERA || GetRaid()->raidType == RAID_TYPE_DYNAMAX)
        return FALSE;''')
sub(r, '''    sRaid.savedTarget = gBattlerTarget;
    gBattleScripting.battler = boss;''', '''    sRaid.savedTarget = gBattlerTarget;
    sRaid.savedAttacker = gBattlerAttacker;
    gBattleScripting.battler = boss;''')
sub(r, '''void Tourmaline_RaidEnd(void)
{
    gBattleScripting.battler = sRaid.savedBattler;
    gBattlerTarget = sRaid.savedTarget;
    sRaidMessage = NULL;
}''', '''void Tourmaline_RaidEnd(void)
{
    gBattleScripting.battler = sRaid.savedBattler;
    gBattlerTarget = sRaid.savedTarget;
    gBattlerAttacker = sRaid.savedAttacker;
    sRaidMessage = NULL;
}

// ---------------------------------------------------------------- raid types

static u32 GetGimmickBit(u32 gimmick)
{
    switch (gimmick)
    {
    case GIMMICK_MEGA:        return RAID_GIMMICK_MEGA;
    case GIMMICK_Z_MOVE:      return RAID_GIMMICK_Z;
    case GIMMICK_ULTRA_BURST: return RAID_GIMMICK_ULTRA_BURST;
    case GIMMICK_DYNAMAX:     return RAID_GIMMICK_DYNAMAX;
    case GIMMICK_TERA:        return RAID_GIMMICK_TERA;
    }
    return 0;
}

// what the player may use in this raid
static u32 GetPlayerGimmicks(void)
{
    u32 allowed;

    switch (GetRaid()->raidType)
    {
    case RAID_TYPE_TERA:
        allowed = RAID_GIMMICK_TERA;
        break;
    case RAID_TYPE_DYNAMAX:
        allowed = RAID_GIMMICK_DYNAMAX;
        break;
    default:
        allowed = RAID_GIMMICK_MEGA | RAID_GIMMICK_Z | RAID_GIMMICK_ULTRA_BURST;
        break;
    }
    return allowed & ~GetRaid()->blockPlayerGimmicks;
}

// TRUE: the battler may not use this gimmick now. The boss never uses one on its own:
// its Mega Evolution, Tera type and Dynamax come only from the raid.
bool32 Tourmaline_RaidBlocksGimmick(u32 battler, u32 gimmick)
{
    if (!sRaid.active)
        return FALSE;
    if (!IsOnPlayerSide(battler))
        return TRUE;
    return !(GetPlayerGimmicks() & GetGimmickBit(gimmick));
}

// TRUE: the raid lends the player this power, even without the Dynamax Band or a charged Tera Orb
bool32 Tourmaline_RaidGrantsGimmick(u32 battler, u32 gimmick)
{
    if (!sRaid.active || !IsOnPlayerSide(battler) || !(GetPlayerGimmicks() & GetGimmickBit(gimmick)))
        return FALSE;
    return (gimmick == GIMMICK_DYNAMAX && GetRaid()->raidType == RAID_TYPE_DYNAMAX)
        || (gimmick == GIMMICK_TERA && GetRaid()->raidType == RAID_TYPE_TERA);
}

// battle_bg.c: the text box and the menus take on the colour of the raid type
void Tourmaline_RaidTintPalettes(u32 firstPalette, u32 numPalettes)
{
    static const u16 colors[RAID_TYPE_COUNT] =
    {
        [RAID_TYPE_NORMAL]  = RGB(31, 18, 4),
        [RAID_TYPE_MEGA]    = RGB(24, 8, 31),
        [RAID_TYPE_TERA]    = RGB(6, 26, 31),
        [RAID_TYPE_DYNAMAX] = RGB(31, 4, 12),
    };
    u32 type;

    if (!sRaid.active)
        return;
    type = GetRaid()->raidType;
    if (type >= RAID_TYPE_COUNT)
        type = RAID_TYPE_NORMAL;
    BlendPalette(BG_PLTT_ID(firstPalette), numPalettes * 16, 5, colors[type]);
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(firstPalette)], &gPlttBufferUnfaded[BG_PLTT_ID(firstPalette)],
              PLTT_SIZEOF(numPalettes * 16));
}

static struct Pokemon *GetRaidBossMon(void)
{
    return &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[GetRaidBoss()]];
}

// the boss turns into another species (e.g. Groudon -> Primal Groudon); its HP stay as they are
bool32 Tourmaline_RaidSpecies(void)
{
    u16 species = GetCurrentPhase()->species;
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();

    if (species == SPECIES_NONE || species >= NUM_SPECIES || species == gBattleMons[boss].species)
        return FALSE;

    PREPARE_SPECIES_BUFFER(gBattleTextBuff1, gBattleMons[boss].species);
    PREPARE_SPECIES_BUFFER(gBattleTextBuff2, species);
    if (GetBattlerPartyState(boss)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(boss)->changedSpecies = gBattleMons[boss].species;
    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_NICKNAME, GetSpeciesName(species));
    gBattleMons[boss].species = species;
    RecalcBattlerStats(boss, mon, FALSE);
    sRaidMessage = TM_TEXT(sText_Species_EN, sText_Species_DE);
    return TRUE;
}

// Dynamax raid: the boss Dynamaxes at the start and stays Dynamaxed
bool32 Tourmaline_RaidDynamax(void)
{
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();

    if (sRaid.curPhase != PHASE_OPENING || GetRaid()->raidType != RAID_TYPE_DYNAMAX
     || GetActiveGimmick(boss) != GIMMICK_NONE)
        return FALSE;

    if (GetRaid()->gigantamax)
    {
        bool8 factor = TRUE;
        SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &factor);
    }
    SetActiveGimmick(boss, GIMMICK_DYNAMAX);
    SetGimmickAsActivated(boss, GIMMICK_DYNAMAX);
    gBattleStruct->dynamax.dynamaxTurns[boss] = 0; // 0: the end of turn never takes it away
    gBattleStruct->choicedMove[boss] = MOVE_NONE;
    if (GetRaid()->gigantamax)
        TryBattleFormChange(boss, FORM_CHANGE_BATTLE_GIGANTAMAX, GetBattlerAbility(boss));
    sRaidMessage = TM_TEXT(sText_Dynamax_EN, sText_Dynamax_DE);
    return TRUE;
}

// Tera raid: the boss Terastallizes at the start; later phases can change its Tera type
bool32 Tourmaline_RaidTera(void)
{
    const struct RaidPhase *phase = GetCurrentPhase();
    u32 boss = GetRaidBoss();
    struct Pokemon *mon = GetRaidBossMon();
    u32 type;

    if (GetRaid()->raidType != RAID_TYPE_TERA)
        return FALSE;

    if (GetActiveGimmick(boss) != GIMMICK_TERA)
    {
        type = phase->teraType;
        if (type == TYPE_NONE)
            type = GetRaid()->teraType;
        if (type == TYPE_NONE)
            type = GetMonData(mon, MON_DATA_TERA_TYPE);
        SetMonData(mon, MON_DATA_TERA_TYPE, &type);
        SetActiveGimmick(boss, GIMMICK_TERA);
        SetGimmickAsActivated(boss, GIMMICK_TERA);
        sRaidMessage = TM_TEXT(sText_TeraStart_EN, sText_TeraStart_DE);
    }
    else
    {
        type = phase->teraType;
        if (type == TYPE_NONE || type == GetMonData(mon, MON_DATA_TERA_TYPE))
            return FALSE;
        SetMonData(mon, MON_DATA_TERA_TYPE, &type);
        sRaidMessage = TM_TEXT(sText_TeraType_EN, sText_TeraType_DE);
    }
    PREPARE_TYPE_BUFFER(gBattleTextBuff1, type);
    gBattlerAttacker = boss; // applyterastallization works on the attacker
    return TRUE;
}

bool32 Tourmaline_RaidHeldItem(void)
{
    u16 item = GetCurrentPhase()->heldItem;
    u32 boss = GetRaidBoss();

    if (item == ITEM_NONE || item == gBattleMons[boss].item)
        return FALSE;
    gBattleMons[boss].item = item;
    SetMonData(GetRaidBossMon(), MON_DATA_HELD_ITEM, &item);
    gLastUsedItem = item;
    sRaidMessage = TM_TEXT(sText_HeldItem_EN, sText_HeldItem_DE);
    return TRUE;
}''')

# ---------------------------------------------------------------- script natives
c = 'src/battle_script_commands.c'
sub(c, '''// Tourmaline: the steps of BattleScript_TourmalineRaidPhase
''', '''// Tourmaline: the steps of BattleScript_TourmalineRaidPhase
#define TM_RAID_STEP(name, func)                                                \\
void name(void)                                                                 \\
{                                                                               \\
    NATIVE_ARGS(const u8 *skipInstr);                                           \\
    gBattleScripting.battler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);  \\
    if (func())                                                                 \\
        gBattlescriptCurrInstr = cmd->nextInstr;                                \\
    else                                                                        \\
        gBattlescriptCurrInstr = cmd->skipInstr;                                \\
}
TM_RAID_STEP(BS_TourmalineRaidSpecies, Tourmaline_RaidSpecies)
TM_RAID_STEP(BS_TourmalineRaidDynamax, Tourmaline_RaidDynamax)
TM_RAID_STEP(BS_TourmalineRaidTera, Tourmaline_RaidTera)
TM_RAID_STEP(BS_TourmalineRaidHeldItem, Tourmaline_RaidHeldItem)
#undef TM_RAID_STEP

''')

# ---------------------------------------------------------------- phase script
s = 'data/battle_scripts_1.s'
sub(s, '''	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	callnative BS_TourmalineRaidHeal
	.4byte BattleScript_TourmalineRaidMega
	playanimation BS_SCRIPTING, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
BattleScript_TourmalineRaidMega:''', '''	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	callnative BS_TourmalineRaidSpecies
	.4byte BattleScript_TourmalineRaidDynamax
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
	handleformchange BS_SCRIPTING, 0, FALSE
	playanimation BS_SCRIPTING, B_ANIM_FORM_CHANGE
	waitanimation
	handleformchange BS_SCRIPTING, 1
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineRaidDynamax:
	callnative BS_TourmalineRaidDynamax
	.4byte BattleScript_TourmalineRaidTera
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_MED
	returntoball BS_SCRIPTING, TRUE
	switchinanim BS_SCRIPTING, TRUE, TRUE
	updatedynamax
	playanimation BS_SCRIPTING, B_ANIM_DYNAMAX_GROWTH
	waitanimation
BattleScript_TourmalineRaidTera:
	callnative BS_TourmalineRaidTera
	.4byte BattleScript_TourmalineRaidHealStep
	playanimation BS_SCRIPTING, B_ANIM_TERA_CHARGE
	waitanimation
	applyterastallization
	playanimation BS_SCRIPTING, B_ANIM_TERA_ACTIVATE
	waitanimation
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidHealStep:
	callnative BS_TourmalineRaidHeal
	.4byte BattleScript_TourmalineRaidHeldItem
	playanimation BS_SCRIPTING, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
BattleScript_TourmalineRaidHeldItem:
	callnative BS_TourmalineRaidHeldItem
	.4byte BattleScript_TourmalineRaidMega
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineRaidMega:''')

# ---------------------------------------------------------------- gimmick checks
u = 'src/battle_util.c'
sub(u, '''    // Tourmaline: a raid boss Mega Evolves only when its phase says so
    if (Tourmaline_IsRaidActive() && !IsOnPlayerSide(battler))
        return FALSE;''', '''    // Tourmaline: a raid boss Mega Evolves only when its phase says so; the raid type decides for the player
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_MEGA))
        return FALSE;''')
sub(u, '''bool32 CanUltraBurst(enum BattlerId battler)
{
    enum HoldEffect holdEffect = GetBattlerHoldEffectIgnoreNegation(battler);
    enum BattlerPosition position = GetBattlerPosition(battler);
''', '''bool32 CanUltraBurst(enum BattlerId battler)
{
    enum HoldEffect holdEffect = GetBattlerHoldEffectIgnoreNegation(battler);
    enum BattlerPosition position = GetBattlerPosition(battler);

    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_ULTRA_BURST)) // Tourmaline
        return FALSE;
''')
z = 'src/battle_z_move.c'
sub(z, '#include "constants/moves.h"\n', '#include "constants/moves.h"\n#include "tourmaline_raid.h"\n')
sub(z, '''bool32 CanUseZMove(enum BattlerId battler)
{
    enum HoldEffect holdEffect = GetBattlerHoldEffectIgnoreNegation(battler);
    enum BattlerPosition position = GetBattlerPosition(battler);
''', '''bool32 CanUseZMove(enum BattlerId battler)
{
    enum HoldEffect holdEffect = GetBattlerHoldEffectIgnoreNegation(battler);
    enum BattlerPosition position = GetBattlerPosition(battler);

    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_Z_MOVE)) // Tourmaline
        return FALSE;
''')
d = 'src/battle_dynamax.c'
inc = next(l for l in load(d).splitlines(True) if l.startswith('#include'))
sub(d, inc, inc + '#include "tourmaline_raid.h"\n')
sub(d, '''    // Check if Player has a Dynamax Band.
    if (!TESTING && (GetBattlerPosition(battler) == B_POSITION_PLAYER_LEFT''', '''    // Tourmaline: the raid type decides who may Dynamax
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_DYNAMAX))
        return FALSE;

    // Check if Player has a Dynamax Band (a Dynamax raid lends the player the power).
    if (!TESTING && !Tourmaline_RaidGrantsGimmick(battler, GIMMICK_DYNAMAX)
        && (GetBattlerPosition(battler) == B_POSITION_PLAYER_LEFT''')
t = 'src/battle_terastal.c'
inc = next(l for l in load(t).splitlines(True) if l.startswith('#include'))
sub(t, inc, inc + '#include "tourmaline_raid.h"\n')
sub(t, '''    // Prevents Zigzagoon from terastalizing in vanilla.''', '''    // Tourmaline: the raid type decides who may Terastallize
    if (Tourmaline_RaidBlocksGimmick(battler, GIMMICK_TERA))
        return FALSE;

    // Prevents Zigzagoon from terastalizing in vanilla.''')
sub(t, '''    else if (!HasPlayerUnlockedGimmick(GIMMICK_TERA))''', '''    else if (Tourmaline_RaidGrantsGimmick(battler, GIMMICK_TERA))
    {
        // Tourmaline: a Tera raid lends the player the power, no Tera Orb charge needed
    }
    else if (!HasPlayerUnlockedGimmick(GIMMICK_TERA))''')

# ---------------------------------------------------------------- raid look
bg = 'src/battle_bg.c'
sub(bg, '''    LoadPalette(gBattleTextboxPalette + 16, BG_PLTT_ID(1), PLTT_SIZE_4BPP); // Tourmaline: the dark menu frames
''', '''    LoadPalette(gBattleTextboxPalette + 16, BG_PLTT_ID(1), PLTT_SIZE_4BPP); // Tourmaline: the dark menu frames
    Tourmaline_RaidTintPalettes(1, 1); // Tourmaline: raid colours
''')
sub(bg, '''    LoadPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadBattleMenuWindowGfx();
''', '''    LoadPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadBattleMenuWindowGfx();
    Tourmaline_RaidTintPalettes(0, 1); // Tourmaline: raid colours
''')
sub(bg, '''        LoadPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
        break;''', '''        LoadPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
        Tourmaline_RaidTintPalettes(0, 2); // Tourmaline: raid colours
        break;''')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')
