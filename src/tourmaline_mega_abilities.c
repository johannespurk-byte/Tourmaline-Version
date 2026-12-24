#include "global.h"
#include "battle.h"
#include "battle_ai_record.h"
#include "battle_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_mega_abilities.h"
#include "constants/abilities.h"

// Tourmaline: the abilities of the third batch of Megas, see include/tourmaline_mega_abilities.h.

static EWRAM_DATA u8 sMirageReady = 0;                     // one bit per battler
static EWRAM_DATA bool8 sWebLocked[NUM_BATTLE_SIDES] = {0}; // the Charged Web on this side
static EWRAM_DATA u8 sEnlightened = 0;                     // Enlighten: one bit per battler
static EWRAM_DATA u8 sCascade[MAX_BATTLERS_COUNT] = {0};   // Sound Cascade: Sound moves in a row

static const u8 sText_ChargedWeb_EN[] = _("A charged web spread out\naround the opposing team!");
static const u8 sText_ChargedWeb_DE[] = _("Ein Starkstromnetz umgibt\ndas gegnerische Team!");

void Tourmaline_MegaAbilitiesReset(void)
{
    sMirageReady = 0;
    sEnlightened = 0;
    memset(sCascade, 0, sizeof(sCascade));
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

// Enlighten: after a status move the next damaging move gets x1.5; any other move ends it
void Tourmaline_EnlightenAfterMove(u32 battler, u32 move)
{
    if (GetBattlerAbility(battler) == ABILITY_ENLIGHTEN && IsBattleMoveStatus(move))
        sEnlightened |= 1u << battler;
    else
        sEnlightened &= ~(1u << battler);
}

bool32 Tourmaline_IsEnlightened(u32 battler)
{
    return (sEnlightened & (1u << battler)) != 0;
}

void Tourmaline_EnlightenClear(u32 battler)
{
    sEnlightened &= ~(1u << battler);
    sCascade[battler] = 0;
}

// Sound Cascade: counts the Sound moves used in a row (up to 3); any other move ends the chain
void Tourmaline_CascadeAfterMove(u32 battler, u32 moveType)
{
    if (moveType != TYPE_SOUND || GetBattlerAbility(battler) != ABILITY_SOUND_CASCADE)
        sCascade[battler] = 0;
    else if (sCascade[battler] < 3)
        sCascade[battler]++;
}

u32 Tourmaline_CascadeCount(u32 battler)
{
    return sCascade[battler];
}
