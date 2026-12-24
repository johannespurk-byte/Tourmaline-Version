#include "boss_internal.h"
#include "battle_setup.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "list_menu.h"
#include "malloc.h"
#include "pokemon.h"
#include "script.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_anim.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: everything about totem battles outside of the battle: the list of the trials, the
// texts, the start and saving the win. There are no rewards, and a win is final.
// The people: data/tourmaline/totem_people.inc

#include "../data/tourmaline/totems.h"

STATIC_ASSERT(TOTEM_COUNT < TOURMALINE_MAX_TOTEMS, TooManyTotems_RaiseTourmalineMaxTotems);

TEXT2(sText_Welcome,  "The totems test all who come here.\nTrials you have passed: ", "Die Totems prüfen jeden, der kommt.\nBestandene Prüfungen: ");
TEXT2(sText_Of,       " of ", " von ");
TEXT2(sText_Exit,     "Not now", "Lieber nicht");
TEXT2(sText_Offer1,   "A mighty totem Pokémon lives here:\n", "Hier lebt ein mächtiges Totem-Pokémon:\n");
TEXT2(sText_Offer2,   "!\pNo items may be used in its trial.\nDo you want to face it?", "!\pIn seiner Prüfung sind keine Items\nerlaubt. Willst du dich ihr stellen?");
TEXT2(sText_Decline,  "Come back when you are ready.", "Komm wieder, wenn du bereit bist.");
TEXT2(sText_Go,       "The totem awaits you.\nShow it what you've got!", "Das Totem erwartet dich.\nZeig ihm, was du kannst!");
TEXT2(sText_Cleared,  "You have passed the trial of\n", "Du hast diese Prüfung bestanden:\n");
TEXT2(sText_Cleared2, ".\pA totem tests everyone only once.", ".\pEin Totem prüft jeden nur einmal.");
TEXT2(sText_Won,      "The totem recognises your strength!\nYou have passed its trial!", "Das Totem erkennt deine Stärke an!\nDu hast seine Prüfung bestanden!");
TEXT2(sText_Lost,     "The totem was too strong this time.\nIt will wait for you.", "Diesmal war das Totem zu stark.\nEs wird auf dich warten.");

static const u8 sText_WonMark[] = _(" {EMOJI_BALL}");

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

// specialvar, VAR_0x8004 = totem id: TRUE if it was beaten (it is never fought again)
bool8 Tourmaline_IsTotemCleared(void)
{
    u32 id = gSpecialVar_0x8004;

    if (id >= TOTEM_COUNT)
        return TRUE;
    Tourmaline_MoveOldTotemWin();
    return GetTotemBit(id);
}

// ---------------------------------------------------------------- the list and the texts

static const u8 *GetTotemName(u32 id)
{
    return PickText(sTotems[id].name, sTotems[id].nameDE, sTotems[id].name);
}

static void PushEntry(const u8 *text, u32 id, bool32 won)
{
    struct ListMenuItem item;
    u8 *name = Alloc(100);

    if (name == NULL)
        return;
    StringCopy(name, text);
    if (won)
        StringAppend(name, sText_WonMark);
    item.name = name;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// special, before dynmultistack: all trials
void Tourmaline_PushTotemList(void)
{
    u32 id;

    Tourmaline_MoveOldTotemWin();
    for (id = 0; id < TOTEM_COUNT; id++)
        PushEntry(GetTotemName(id), id, GetTotemBit(id));
    PushEntry(T2(sText_Exit), TOTEM_LIST_CANCEL, FALSE);
}

// special, VAR_0x8004 = totem id, VAR_0x8005 = TOTEM_TEXT_*: puts the text into gStringVar4
void Tourmaline_BufferTotemText(void)
{
    u32 id = gSpecialVar_0x8004 < TOTEM_COUNT ? gSpecialVar_0x8004 : 0;
    const struct TotemBattle *totem = &sTotems[id];
    const u8 *own;
    u8 *end = gStringVar4;
    u32 i, won = 0;

    switch (gSpecialVar_0x8005)
    {
    case TOTEM_TEXT_WELCOME:
        Tourmaline_MoveOldTotemWin();
        for (i = 0; i < TOTEM_COUNT; i++)
            won += GetTotemBit(i);
        end = StringCopy(end, T2(sText_Welcome));
        end = ConvertIntToDecimalStringN(end, won, STR_CONV_MODE_LEFT_ALIGN, 3);
        end = StringCopy(end, T2(sText_Of));
        ConvertIntToDecimalStringN(end, TOTEM_COUNT, STR_CONV_MODE_LEFT_ALIGN, 3);
        return;
    case TOTEM_TEXT_OFFER:
        own = PickText(totem->offerText, totem->offerTextDE, NULL);
        if (own == NULL)
        {
            end = StringCopy(end, T2(sText_Offer1));
            end = StringCopy(end, GetTotemName(id));
            own = T2(sText_Offer2);
        }
        break;
    case TOTEM_TEXT_DECLINE:
        own = PickText(totem->declineText, totem->declineTextDE, T2(sText_Decline));
        break;
    case TOTEM_TEXT_GO:
        own = PickText(totem->goText, totem->goTextDE, T2(sText_Go));
        break;
    case TOTEM_TEXT_LOST:
        own = T2(sText_Lost);
        break;
    case TOTEM_TEXT_CLEARED:
    default:
        own = PickText(totem->clearedText, totem->clearedTextDE, NULL);
        if (own == NULL)
        {
            end = StringCopy(end, T2(sText_Cleared));
            end = StringCopy(end, GetTotemName(id));
            own = T2(sText_Cleared2);
        }
        break;
    }
    StringCopy(end, own);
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
    if (sTotems[id].callAtStart && sTotems[id].numPartners > 0)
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
