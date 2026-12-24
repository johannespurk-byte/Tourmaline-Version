#include "boss_internal.h"
#include "battle_setup.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "pokemon.h"
#include "script.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: the totem battles outside of the battle: the start and saving the win. There are no
// rewards, and a win is final. Where they stand: boss_place.c

#include "../data/tourmaline/totems.h"

STATIC_ASSERT(TOTEM_COUNT < TOURMALINE_MAX_TOTEMS, TooManyTotems_RaiseTourmalineMaxTotems);

TEXT2(sText_Won, "The totem recognises your strength!\nYou have passed its trial!", "Das Totem erkennt deine Stärke an!\nDu hast seine Prüfung bestanden!");

const struct TotemBattle *GetTotemData(u32 id)
{
    return &sTotems[id];
}

// ---------------------------------------------------------------- save data

#define TOTEM_BIT_MIGRATED (TOURMALINE_MAX_TOTEMS - 1)
#define OLD_RAID_TOTEM_GENGAR 5

static bool32 GetTotemBit(u32 id)
{
    return (gSaveBlock1Ptr->tourmalineTotemBits[id / 8] >> (id % 8)) & 1;
}

static void SetTotemBit(u32 id)
{
    gSaveBlock1Ptr->tourmalineTotemBits[id / 8] |= 1 << (id % 8);
}

// The first totem used to be raid number 5. An older save has its win there: it moves over once,
// so that the number is free for a new raid.
void Tourmaline_MoveOldTotemWin(void)
{
    u8 *raids = gSaveBlock1Ptr->tourmalineRaidBits;

    if (GetTotemBit(TOTEM_BIT_MIGRATED))
        return;
    SetTotemBit(TOTEM_BIT_MIGRATED);
    if (raids[OLD_RAID_TOTEM_GENGAR / 8] & (1 << (OLD_RAID_TOTEM_GENGAR % 8)))
    {
        raids[OLD_RAID_TOTEM_GENGAR / 8] &= ~(1 << (OLD_RAID_TOTEM_GENGAR % 8));
        SetTotemBit(TOTEM_GENGAR);
    }
}

// TRUE if it was beaten (it is never fought again)
bool32 Tourmaline_IsTotemBeaten(u32 id)
{
    Tourmaline_MoveOldTotemWin();
    return GetTotemBit(id);
}

// ---------------------------------------------------------------- the battle

static void CreateTotem(u32 id)
{
    SetBossState(NULL, &sTotems[id], id);
    CreateBossMon();
}

// special, VAR_0x8004 = totem id; use with waitstate
void Tourmaline_StartTotemBattle(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT || CountPartyAliveNonEggMons() == 0)
    {
        ScriptContext_Enable();
        return;
    }
    CreateTotem(id);
    // .callAtStart: the first partner is already at its side when the battle begins
    if (sTotems[id].callAtStart && CountPartners() != 0)
    {
        gTmBoss.partner = PickPartner();
        gTmBoss.slot = 1;
        gTmBoss.calls = 1;
        gTmBoss.nextPartner = 1;
        gTmBoss.called = TRUE;
        gTmBoss.partnerOut = TRUE;
        CreatePartner(&sTotems[id].partners[gTmBoss.partner], 1);
    }
    BattleSetup_StartScriptedDoubleWildBattle();
}

// specialvar: TRUE if the totem just fought was beaten. gStringVar4 then holds the words for it.
bool8 Tourmaline_FinishTotem(void)
{
    const struct TotemBattle *totem = gTmBoss.totem;
    bool32 won = gTmBoss.finished && gTmBoss.won && totem != NULL;

    gTmBoss.finished = FALSE;
    gTmBoss.won = FALSE;
    if (!won)
        return FALSE;
    Tourmaline_MoveOldTotemWin();
    SetTotemBit(gTmBoss.id);
    StringCopy(gStringVar4, PickText(totem->wonText, totem->wonTextDE, T2(sText_Won)));
    return TRUE;
}

// ---------------------------------------------------------------- tests

#if TESTING
void Tourmaline_TestStartTotem(u32 id)
{
    SetBossState(NULL, &sTotems[id], id);
}

void Tourmaline_TestStartTotemData(const struct TotemBattle *totem)
{
    SetBossState(NULL, totem, TOTEM_GENGAR);
}

void Tourmaline_TestCreateTotem(u32 id)
{
    CreateTotem(id);
}

const struct TotemBattle *Tourmaline_TestGetTotem(u32 id)
{
    return &sTotems[id];
}

void Tourmaline_TestFinishTotem(u32 id, bool32 won)
{
    SetBossState(NULL, &sTotems[id], id);
    gTmBoss.active = FALSE;
    gTmBoss.finished = TRUE;
    gTmBoss.won = won;
}
#endif
