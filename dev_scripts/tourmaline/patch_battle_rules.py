#!/usr/bin/env python3
"""Tourmaline: new battle rules.

- Confusion: a confused Pokémon always acts, but after its move it takes a tenth of the damage it
  dealt ("It hurt itself in its confusion!") instead of the old 1-in-3 chance of hitting itself.
- Freeze: lasts exactly three turns (no random thaw); fire moves and the usual cures still thaw.
- Daze (DAZ), the status of the Sound type: a dazed Pokémon loses 1/16 of its HP every turn and its
  moves are 20 % less accurate. Sound- and Ground-type Pokémon and the ability Soundproof are immune.
  It is cured like every other status (Full Heal, Lum Berry, Heal Bell, ...). MOVE_EFFECT_DAZE
  inflicts it. Icons for the healthbox, the party menu and the summary screen.
- Moves get a new flag, stabbingMove (horn and jab moves), next to punching/biting/slicing/pulse.
Run from the repository root. Refuses to run twice.
"""
import re
import sys
from PIL import Image

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new, count=1):
    n = load(path).count(old)
    if n != count:
        sys.exit(f'{path}: expected {count} match(es), found {n}:\n{old[:300]}')
    files[path] = files[path].replace(old, new)


def after(path, old, add, count=1):
    sub(path, old, old + add, count)


if 'STATUS1_DAZE' in load('include/constants/battle.h'):
    sys.exit('already patched')

# ======================================================================= confusion
MR = 'src/battle_move_resolution.c'
sub(MR, '''             // confusion dmg
            if (RandomPercentage(RNG_CONFUSION, (GetConfig(B_CONFUSION_SELF_DMG_CHANCE) >= GEN_7 ? 33 : 50)))''',
    '''             // Tourmaline: no more self-hits; the confused Pokémon pays a tenth of the damage it
             // deals afterwards (MoveEndConfusionRecoil)
            if (FALSE)''')
sub(MR, '''static enum MoveEndResult MoveEndLifeOrbShellBell(struct BattleCalcValues *cv)
{''', '''// Tourmaline: a confused Pokémon takes a tenth of the damage it dealt with its move
static enum MoveEndResult MoveEndConfusionRecoil(struct BattleCalcValues *cv)
{
    enum MoveEndResult result = MOVEEND_RESULT_CONTINUE;
    enum BattlerId battler = cv->battlerAtk;

    if (gBattleMons[battler].volatiles.confusionTimer
     && !gBattleStruct->unableToUseMove
     && gBattleStruct->accumulatedDamage > 0
     && gBattleStruct->battlerState[battler].originalBattlerPartyId == PARTY_SIZE
     && IsBattlerAlive(battler)
     && !IsAbilityAndRecord(battler, cv->abilities[battler], ABILITY_MAGIC_GUARD))
    {
        s32 damage = gBattleStruct->accumulatedDamage / 10;
        if (damage < 1)
            damage = 1;
        SetPassiveDamageAmount(battler, damage);
        BattleScriptCall(BattleScript_ConfusionRecoil);
        result = MOVEEND_RESULT_RUN_SCRIPT;
    }

    gBattleScripting.moveendState++;
    return result;
}

static enum MoveEndResult MoveEndLifeOrbShellBell(struct BattleCalcValues *cv)
{''')
sub(MR, '    [MOVEEND_LIFE_ORB_SHELL_BELL] = MoveEndLifeOrbShellBell,\n',
    '    [MOVEEND_CONFUSION_RECOIL] = MoveEndConfusionRecoil,\n    [MOVEEND_LIFE_ORB_SHELL_BELL] = MoveEndLifeOrbShellBell,\n')
sub('include/constants/battle_move_resolution.h', '    MOVEEND_LIFE_ORB_SHELL_BELL,\n',
    '    MOVEEND_CONFUSION_RECOIL, // Tourmaline\n    MOVEEND_LIFE_ORB_SHELL_BELL,\n')

# ======================================================================= freeze: three turns
sub(MR, '''        if (!RandomPercentage(RNG_FROZEN, (GetConfig(B_FREEZE_TURNS) >= GEN_CHAMPIONS ? 25 : 20)) && GetBattlerPartyState(cv->battlerAtk)->freezeTurns < 2)
        {
            result = CANCELER_RESULT_FAILURE;
            if (GetConfig(B_FREEZE_TURNS) >= GEN_CHAMPIONS)
                GetBattlerPartyState(cv->battlerAtk)->freezeTurns++;''',
    '''        // Tourmaline: frozen for exactly three turns
        if (GetBattlerPartyState(cv->battlerAtk)->freezeTurns < 3)
        {
            result = CANCELER_RESULT_FAILURE;
            GetBattlerPartyState(cv->battlerAtk)->freezeTurns++;''')
sub('src/battle_util2.c', '''                if (Random() % (GetConfig(B_FREEZE_TURNS) >= GEN_CHAMPIONS ? 4 : 5) != 0 && GetBattlerPartyState(battler)->freezeTurns < 2)
                {
                    // Still frozen
                    if (GetConfig(B_FREEZE_TURNS) >= GEN_CHAMPIONS)
                        GetBattlerPartyState(battler)->freezeTurns++;''',
    '''                if (GetBattlerPartyState(battler)->freezeTurns < 3)  // Tourmaline: three turns
                {
                    // Still frozen
                    GetBattlerPartyState(battler)->freezeTurns++;''')
SC = 'src/battle_script_commands.c'
sub(SC, '''        GetBattlerPartyState(effectBattler)->freezeTurns = 2;
        gBattleMons[effectBattler].status1 |= STATUS1_FREEZE;''',
    '''        GetBattlerPartyState(effectBattler)->freezeTurns = 0;  // Tourmaline: three turns
        gBattleMons[effectBattler].status1 |= STATUS1_FREEZE;''')

# ======================================================================= daze: constants
B = 'include/constants/battle.h'
sub(B, '#define STATUS1_FROSTBITE        (1 << 12)\n',
    '#define STATUS1_FROSTBITE        (1 << 12)\n#define STATUS1_DAZE             (1 << 13) // Tourmaline: the Sound-type status\n')
sub(B, '#define STATUS1_ANY              (STATUS1_SLEEP | STATUS1_POISON | STATUS1_BURN | STATUS1_FREEZE | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON | STATUS1_FROSTBITE)',
    '#define STATUS1_ANY              (STATUS1_SLEEP | STATUS1_POISON | STATUS1_BURN | STATUS1_FREEZE | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON | STATUS1_FROSTBITE | STATUS1_DAZE)')
sub(B, '#define STATUS1_CAN_MOVE         (STATUS1_POISON | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON | STATUS1_FROSTBITE)',
    '#define STATUS1_CAN_MOVE         (STATUS1_POISON | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_TOXIC_POISON | STATUS1_FROSTBITE | STATUS1_DAZE)')
sub(B, '#define STATUS1_DAMAGING         (STATUS1_PSN_ANY | STATUS1_BURN | STATUS1_FROSTBITE)',
    '#define STATUS1_DAMAGING         (STATUS1_PSN_ANY | STATUS1_BURN | STATUS1_FROSTBITE | STATUS1_DAZE)')
sub('include/constants/battle_set_effect.h', '    NUM_MOVE_EFFECTS', '    MOVE_EFFECT_DAZE, // Tourmaline\n    NUM_MOVE_EFFECTS')
sub('include/constants/battle_end_turn.h', '    ENDTURN_FROSTBITE,\n', '    ENDTURN_FROSTBITE,\n    ENDTURN_DAZE, // Tourmaline\n')
sub('include/constants/party_menu.h', '#define AILMENT_FRB   8\n', '#define AILMENT_FRB   8\n#define AILMENT_DAZE  9 // Tourmaline\n')
IDS = 'include/constants/battle_string_ids.h'
sub(IDS, '    STRINGID_COUNT\n', '    STRINGID_PKMNGOTDAZED, // Tourmaline: daze\n    STRINGID_PKMNHURTBYDAZE,\n'
    '    STRINGID_PKMNDAZEHEALED,\n    STRINGID_PKMNSITEMHEALEDDAZE,\n    STRINGID_COUNT\n')
sub(IDS, '    B_MSG_CURED_FROSTBITE,\n', '    B_MSG_CURED_FROSTBITE,\n    B_MSG_CURED_DAZE, // Tourmaline\n')

# ======================================================================= daze: strings
BM = 'src/battle_message.c'
after(BM, '''    [STRINGID_PKMNFROSTBITEHEALEDBY]                = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_CURRENT_MOVE} cured its frostbite!"),\n''',
      '''    [STRINGID_PKMNGOTDAZED]                         = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is dazed by the noise!"),
    [STRINGID_PKMNHURTBYDAZE]                       = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by the ringing in its ears!"),
    [STRINGID_PKMNDAZEHEALED]                       = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is no longer dazed!"),
    [STRINGID_PKMNSITEMHEALEDDAZE]                  = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cleared its daze!"),
''')
after(BM, '    [B_MSG_CURED_FROSTBITE] = STRINGID_PKMNSITEMHEALEDFROSTBITE,\n',
      '    [B_MSG_CURED_DAZE] = STRINGID_PKMNSITEMHEALEDDAZE,\n')
open('dev_scripts/tourmaline/battle_de/06.txt', 'w', encoding='utf-8').write(
    '# Tourmaline: the Sound-type status Benommen (patch_battle_rules.py)\n'
    'STRINGID_PKMNGOTDAZED = {B_EFF_NAME_WITH_PREFIX} ist vom Lärm benommen!\n'
    'STRINGID_PKMNHURTBYDAZE = {B_ATK_NAME_WITH_PREFIX} leidet unter dem Dröhnen in den Ohren!\n'
    'STRINGID_PKMNDAZEHEALED = {B_SCR_NAME_WITH_PREFIX} ist nicht mehr benommen!\n'
    'STRINGID_PKMNSITEMHEALEDDAZE = {B_SCR_NAME_WITH_PREFIX} ist dank {B_LAST_ITEM} nicht mehr benommen!\n')

# ======================================================================= daze: battle scripts
BS = 'data/battle_scripts_1.s'
lo = load(BS)
m = re.search(r'BattleScript_LifeOrbActivates::\n(.*?)\n\n', lo, re.S)
hp_lines = [l for l in m.group(1).split('\n') if 'healthbarupdate' in l or 'datahpupdate' in l or 'tryfaintmon' in l]
assert len(hp_lines) == 3, hp_lines
after(BS, '''BattleScript_FrostbiteTurnDmg::
	printstring STRINGID_PKMNHURTBYFROSTBITE
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_DoStatusTurnDmg
''', '''
@ Tourmaline: daze (patch_battle_rules.py)
BattleScript_DazeTurnDmg::
	printstring STRINGID_PKMNHURTBYDAZE
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_DoStatusTurnDmg

BattleScript_BattlerDazeHealed::
	printstring STRINGID_PKMNDAZEHEALED
	waitmessage B_WAIT_TIME_LONG
	updatestatusicon BS_SCRIPTING
	return

BattleScript_MoveEffectDaze::
	statusanimation BS_EFFECT_BATTLER
	printstring STRINGID_PKMNGOTDAZED
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_UpdateEffectStatusIconRet

@ Tourmaline: a confused Pokémon pays a tenth of the damage it dealt
BattleScript_ConfusionRecoil::
	printstring STRINGID_ITHURTCONFUSION
	waitmessage B_WAIT_TIME_LONG
''' + '\n'.join(hp_lines) + '\n\treturn\n')
after('include/battle_scripts.h', 'extern const u8 BattleScript_FrostbiteTurnDmg[];\n',
      'extern const u8 BattleScript_DazeTurnDmg[];\nextern const u8 BattleScript_BattlerDazeHealed[];\n'
      'extern const u8 BattleScript_MoveEffectDaze[];\nextern const u8 BattleScript_ConfusionRecoil[];\n')

# ======================================================================= daze: logic
sub(SC, '''    case MOVE_EFFECT_FROSTBITE:
        gBattleMons[effectBattler].status1 |= STATUS1_FROSTBITE;
        gBattlescriptCurrInstr = BattleScript_MoveEffectFrostbite;
        break;
''', '''    case MOVE_EFFECT_FROSTBITE:
        gBattleMons[effectBattler].status1 |= STATUS1_FROSTBITE;
        gBattlescriptCurrInstr = BattleScript_MoveEffectFrostbite;
        break;
    case MOVE_EFFECT_DAZE:
        gBattleMons[effectBattler].status1 |= STATUS1_DAZE;
        gBattlescriptCurrInstr = BattleScript_MoveEffectDaze;
        break;
''')
SE = 'src/battle_set_effect.c'
after(SE, '    [MOVE_EFFECT_FROSTBITE] = HandleSetEffectNonVolatile,\n', '    [MOVE_EFFECT_DAZE] = HandleSetEffectNonVolatile,\n')
after(SE, '    if (nonVolatile & STATUS1_FROSTBITE) return BattleScript_BattlerFrostbiteHealed;\n',
      '    if (nonVolatile & STATUS1_DAZE)      return BattleScript_BattlerDazeHealed;\n')
after(SE, '        else if (status & STATUS1_FROSTBITE)    cureString = STRINGID_PKMNFROSTBITEHEALED;\n',
      '        else if (status & STATUS1_DAZE)         cureString = STRINGID_PKMNDAZEHEALED;\n')
after(SE, '    if (status & STATUS1_FROSTBITE)    return MOVE_EFFECT_FREEZE_OR_FROSTBITE;\n',
      '    if (status & STATUS1_DAZE)         return MOVE_EFFECT_DAZE;\n')
after(SE, '    if (status1 & STATUS1_FROSTBITE)    return STRINGID_PKMNGOTFROSTBITE;\n',
      '    if (status1 & STATUS1_DAZE)         return STRINGID_PKMNGOTDAZED;\n')

U = 'src/battle_util.c'
sub(U, '''        else if (abilityDef == ABILITY_MAGMA_ARMOR)
        {
            abilityAffected = TRUE;
            battleScript = BattleScript_DoesntAffectScripting;
        }
        break;
    default:
        break;
    }

    if (IsNonVolatileStatusBlocked(''', '''        else if (abilityDef == ABILITY_MAGMA_ARMOR)
        {
            abilityAffected = TRUE;
            battleScript = BattleScript_DoesntAffectScripting;
        }
        break;
    case MOVE_EFFECT_DAZE: // Tourmaline: Sound and Ground types and Soundproof are immune
        if (IS_BATTLER_OF_TYPE(battlerDef, TYPE_SOUND) || IS_BATTLER_OF_TYPE(battlerDef, TYPE_GROUND))
        {
            battleScript = BattleScript_DoesntAffectScripting;
        }
        else if (abilityDef == ABILITY_SOUNDPROOF)
        {
            abilityAffected = TRUE;
            battleScript = BattleScript_AbilityProtectedTarget;
        }
        break;
    default:
        break;
    }

    if (IsNonVolatileStatusBlocked(''')
sub(U, '''    u32 calc = gAccuracyStageRatios[buff].dividend * moveAcc;
    calc /= gAccuracyStageRatios[buff].divisor;
''', '''    u32 calc = gAccuracyStageRatios[buff].dividend * moveAcc;
    calc /= gAccuracyStageRatios[buff].divisor;

    // Tourmaline: a dazed Pokémon aims worse
    if (gBattleMons[battlerAtk].status1 & STATUS1_DAZE)
        calc = (calc * 80) / 100;
''')

# item and berry cure messages: wherever frostbite gets B_MSG_CURED_FROSTBITE, daze gets its own
pat = re.compile(r'(\n([ \t]*)(?:else )?if \(([^\n]*?)STATUS1_FROSTBITE\)\n([ \t]*)([^\n]*?)= B_MSG_CURED_FROSTBITE;)')
for path in ('src/pokemon.c', U, MR, SC):
    text = load(path)
    text, n = pat.subn(lambda m: m.group(1) + '\n%selse if (%sSTATUS1_DAZE)\n%s%s= B_MSG_CURED_DAZE;' %
                      (m.group(2), m.group(3), m.group(4), m.group(5)), text)
    assert n >= 1, path
    files[path] = text
HE = 'src/battle_hold_effects.c'
text = load(HE)
m = re.search(r'\n([ \t]*)if \(gBattleMons\[battler\]\.status1 & STATUS1_FROSTBITE\)\n\1\{\n(.*?)\n\1\}', text, re.S)
assert m and 'B_MSG_CURED_FROSTBITE' in m.group(2), 'hold effects'
ind = m.group(1)
block = m.group(0)
files[HE] = text.replace(block, block + '\n%sif (gBattleMons[battler].status1 & STATUS1_DAZE)\n%s{\n%s\n%s}' % (
    ind, ind, m.group(2).replace('STATUS1_FROSTBITE', 'STATUS1_DAZE').replace('B_MSG_CURED_FROSTBITE', 'B_MSG_CURED_DAZE'), ind), 1)

ET = 'src/battle_end_turn.c'
sub(ET, 'static bool32 HandleEndTurnNightmare(struct BattleCalcValues *cv, enum BattlerId battler)\n',
    '''// Tourmaline: the ringing of a dazed Pokémon's ears hurts it every turn
static bool32 HandleEndTurnDaze(struct BattleCalcValues *cv, enum BattlerId battler)
{
    bool32 effect = FALSE;

    gBattleStruct->eventState.endTurnBattler++;

    if (gBattleMons[battler].status1 & STATUS1_DAZE
     && IsBattlerPresent(battler)
     && !IsAbilityAndRecord(battler, cv->abilities[battler], ABILITY_MAGIC_GUARD))
    {
        SetPassiveDamageAmount(battler, GetNonDynamaxMaxHP(battler) / 16);
        BattleScriptCall(BattleScript_DazeTurnDmg);
        effect = TRUE;
    }

    return effect;
}

static bool32 HandleEndTurnNightmare(struct BattleCalcValues *cv, enum BattlerId battler)
''')
after(ET, '    [ENDTURN_FROSTBITE] = HandleEndTurnFrostbite,\n', '    [ENDTURN_DAZE] = HandleEndTurnDaze,\n')

sub('src/battle_gfx_sfx_util.c', '''        else if (status == STATUS1_FROSTBITE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_FRB);
''', '''        else if (status == STATUS1_FROSTBITE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_FRB);
        else if (status == STATUS1_DAZE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_CONFUSION);
''')
after('src/pokemon.c', '    STATUS1_FROSTBITE,\n};', '')  # check it exists
sub('src/pokemon.c', '    STATUS1_FROSTBITE,\n};', '    STATUS1_FROSTBITE,\n    STATUS1_DAZE, // Tourmaline\n};')

# ======================================================================= daze: icons
BI = 'src/battle_interface.c'
for n, (a, b) in enumerate((('116', '117'), ('118', '119'), ('120', '121'), ('122', '123'))):
    after(BI, '    HEALTHBOX_GFX_%s,\n' % b,
          '    HEALTHBOX_GFX_STATUS_DAZ_BATTLER%d, //status "DAZ" (Tourmaline)\n    HEALTHBOX_GFX_DAZ%d_2,\n    HEALTHBOX_GFX_DAZ%d_3,\n' % (n, n, n))
sub(BI, '    case HEALTHBOX_GFX_STATUS_FRB_BATTLER0:\n', '''    case HEALTHBOX_GFX_STATUS_DAZ_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_DAZ_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_DAZ_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_DAZ_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_DAZ_BATTLER3;
        break;
    case HEALTHBOX_GFX_STATUS_FRB_BATTLER0:
''')
sub(BI, '''    else if (status & STATUS1_PARALYSIS)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_PRZ_BATTLER0, battler));''',
    '''    else if (status & STATUS1_DAZE)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_DAZ_BATTLER0, battler));
        statusPalId = PAL_STATUS_DAZ;
    }
    else if (status & STATUS1_PARALYSIS)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_PRZ_BATTLER0, battler));''')
sub(BI, '    PAL_STATUS_BRN\n', '    PAL_STATUS_BRN,\n    PAL_STATUS_DAZ,\n')
after(BI, '    [PAL_STATUS_BRN] = RGB(28, 14, 10),\n', '    [PAL_STATUS_DAZ] = RGB(6, 24, 21),\n')

PM = 'src/party_menu.c'
sub(PM, '''    if (status & STATUS1_FROSTBITE)
        return AILMENT_FRB;
''', '''    if (status & STATUS1_FROSTBITE)
        return AILMENT_FRB;
    if (status & STATUS1_DAZE)
        return AILMENT_DAZE;
''')
PMD = 'src/data/party_menu.h'
sub(PMD, '''static const union AnimCmd sSpriteAnim_StatusFrostbite[] =
{
    ANIMCMD_FRAME(28, 0),
    ANIMCMD_END
};
''', '''static const union AnimCmd sSpriteAnim_StatusFrostbite[] =
{
    ANIMCMD_FRAME(28, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusDaze[] =
{
    ANIMCMD_FRAME(32, 0),
    ANIMCMD_END
};
''')
sub(PMD, '    sSpriteAnim_StatusFrostbite\n};', '    sSpriteAnim_StatusFrostbite,\n    sSpriteAnim_StatusDaze,\n};')
sub(PMD, '    gStatusGfx_Icons, 0x400, TAG_STATUS_ICONS', '    gStatusGfx_Icons, 0x480, TAG_STATUS_ICONS')
SS = 'src/pokemon_summary_screen.c'
sub(SS, '''static const union AnimCmd sSpriteAnim_StatusFrostbite[] = {
    ANIMCMD_FRAME(28, 0, FALSE, FALSE),
    ANIMCMD_END
};''', '''static const union AnimCmd sSpriteAnim_StatusFrostbite[] = {
    ANIMCMD_FRAME(28, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusDaze[] = {
    ANIMCMD_FRAME(32, 0, FALSE, FALSE),
    ANIMCMD_END
};''')
sub(SS, '    sSpriteAnim_StatusFrostbite,\n', '    sSpriteAnim_StatusFrostbite,\n    sSpriteAnim_StatusDaze,\n')
text = load(SS)
i = text.index('    .data = gStatusGfx_Icons,\n')
j = text.index('.size = 0x400,', i)
files[SS] = text[:j] + '.size = 0x480,' + text[j + len('.size = 0x400,'):]

# ======================================================================= stabbing moves (horn and jab)
MH = 'include/move.h'
sub(MH, '    bool32 slicingMove:1;\n', '    bool32 slicingMove:1;\n    bool32 stabbingMove:1; // Tourmaline: horn and jab moves\n')
sub(MH, '    bool32 padding1:15;', '    bool32 padding1:14;')
text = load(MH)
m = re.search(r'static inline bool32 IsSlicingMove\(([^)]*)\)\n\{\n(.*?)\n\}\n', text, re.S)
assert m, 'IsSlicingMove'
files[MH] = text.replace(m.group(0), m.group(0) + '\nstatic inline bool32 IsStabbingMove(%s)\n{\n%s\n}\n' % (
    m.group(1), m.group(2).replace('slicingMove', 'stabbingMove')), 1)

# ======================================================================= icon graphics
GLYPHS = {
    'D': ['222.', '2..2', '2..2', '2..2', '2..2', '222.'],
    'A': ['.22.', '2..2', '2..2', '2222', '2..2', '2..2'],
    'Z': ['2222', '...2', '..2.', '.2..', '2...', '2222'],
}


def draw_text(rows, x0, y0, fill):
    for k, ch in enumerate('DAZ'):
        for dy, line in enumerate(GLYPHS[ch]):
            for dx, c in enumerate(line):
                rows[y0 + dy][x0 + k * 5 + dx] = 2 if c == '2' else fill


for name in ('status', 'status2', 'status3', 'status4'):
    path = 'graphics/battle_interface/%s.png' % name
    im = Image.open(path)
    px = im.load()
    assert im.size == (24, 48), (path, im.size)
    rows = [[px[x, y] for x in range(24)] for y in range(48)]
    fill = rows[0][2]
    new = [r[:] for r in rows[0:8]]
    draw_text(new, 3, 1, fill)
    out = Image.new('P', (24, 56))
    out.putpalette(im.getpalette())
    out.putdata([v for r in rows + new for v in r])
    out.save(path)
path = 'graphics/interface/status_icons.png'
im = Image.open(path)
px = im.load()
assert im.size == (32, 64), im.size
rows = [[px[x, y] for x in range(32)] for y in range(64)]
new = [[{4: 5, 5: 4}.get(v, v) for v in r] for r in rows[0:8]]   # the poison icon, colours swapped
draw_text(new, 9, 1, 5)
out = Image.new('P', (32, 72))
out.putpalette(im.getpalette())
out.putdata([v for r in rows + new for v in r])
out.save(path)

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
