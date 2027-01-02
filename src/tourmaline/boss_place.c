#include "boss_internal.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "pokemon.h"
#include "task.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/rtc.h"

// Tourmaline: the places of the raids and totems on the maps. Nothing has to be placed in Porymap:
// the objects come from .places in the file of each boss. They are added to the objects of the map
// when it is loaded and appear and disappear by themselves (badges, time, chance, days after a win).
// The script when one is touched: data/tourmaline/boss_places.inc

// the objects of the places on one map have the local ids 70, 71, ... (a map has 64 at most)
#define FIRST_PLACE_ID  70
#define LAST_PLACE_ID   99

#define NUM_BOSSES (RAID_COUNT + TOTEM_COUNT) // first all raids, then all totems

TEXT2(sText_RaidOffer,  "\nis bursting with raid energy!\pDo you want to take it on?", "\nstrahlt gewaltige Raid-Energie aus!\pWillst du es mit ihm aufnehmen?");
TEXT2(sText_TotemOffer, "\nwatches over this place!\pNo items may be used in its trial.\nDo you want to face it?", "\nwacht über diesen Ort!\pIn seiner Prüfung sind keine Items\nerlaubt. Willst du dich ihr stellen?");
TEXT2(sText_Locked,     "The energy is still too strong!\nBadges you need: ", "Die Energie ist noch zu stark!\nNötige Orden: ");
TEXT2(sText_Gone,       "There is nothing left here.", "Hier ist nichts mehr.");
TEXT2(sText_RaidLost,   "The boss was too strong this time.\nTry again!", "Diesmal war der Boss zu stark.\nVersuch es noch einmal!");
TEXT2(sText_TotemLost,  "The totem was too strong this time.\nIt will wait for you.", "Diesmal war das Totem zu stark.\nEs wird auf dich warten.");

TEXT2(sText_NestFirst,  "A raid nest! Strong Pokémon gather\nwhere the energy comes up.\pSomething glitters next to it...", "Ein Raid-Nest! Wo die Energie aus der\nErde kommt, sammeln sich starke\lPokémon.\pDaneben glitzert etwas...");
TEXT2(sText_NestFirst2, "Every day another Pokémon waits in a\nnest. After a win it is empty.\pThrow a WISHING PIECE into an empty\nnest, and a new one comes at once!", "Jeden Tag wartet ein anderes Pokémon\nim Nest. Nach einem Sieg ist es leer.\pWirf einen WUNSCHBROCKEN in ein leeres\nNest, und sofort kommt ein neues!");
TEXT2(sText_NestThrow,  "The nest is empty.\nThrow in a WISHING PIECE?", "Das Nest ist leer.\nEinen WUNSCHBROCKEN hineinwerfen?");
TEXT2(sText_NestEmpty,  "The nest is empty. Tomorrow another\nPokémon will be here.\pA WISHING PIECE would call one\nright away...", "Das Nest ist leer. Morgen wartet hier\nein anderes Pokémon.\pEin WUNSCHBROCKEN würde sofort eines\nanlocken...");
TEXT2(sText_Again,      "Challenge it again right away?", "Gleich noch einmal antreten?");

// the boss whose place was touched
static EWRAM_DATA struct
{
    u8 boss;                            // number as in NUM_BOSSES
    u8 localId, mapNum, mapGroup;       // its object; localId 0 = started by another script
} sHere = {0};
static EWRAM_DATA struct ObjectEventTemplate sTemplate = {0};

static bool32 IsRaidNumber(u32 boss)
{
    return boss < RAID_COUNT;
}

static const struct BossCommon *GetBoss(u32 boss)
{
    if (IsRaidNumber(boss))
        return (const struct BossCommon *)GetRaidData(boss);
    return (const struct BossCommon *)GetTotemData(boss - RAID_COUNT);
}

// ---------------------------------------------------------------- waiting scripts

static void Task_ContinueScript(u8 taskId)
{
    DestroyTask(taskId);
    ScriptContext_Enable();
}

// For a special with waitstate that has nothing to do: the script begins to wait only after the
// special, so calling ScriptContext_Enable right away would let it wait forever.
void ContinueScriptLater(void)
{
    CreateTask(Task_ContinueScript, 0);
}

// ---------------------------------------------------------------- is it there?

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_BADGES; i++)
        count += FlagGet(gBadgeFlags[i]) != FALSE;
    return count;
}

// the secret code RAIDALARM: all raids are there, whatever the badges, the time and the chance
static bool32 IsAlarm(u32 boss)
{
    return IsRaidNumber(boss) && FlagGet(FLAG_TOURMALINE_ALL_RAIDS);
}

static bool32 IsBeaten(u32 boss)
{
    if (!IsRaidNumber(boss))
        return Tourmaline_IsTotemBeaten(boss - RAID_COUNT);
    if (GetRaidData(boss)->respawnDays == RAID_NEVER_AGAIN)
        return Tourmaline_IsRaidWon(boss);
    return Tourmaline_GetRaidDaysLeft(boss) != 0;
}

static bool32 IsLocked(u32 boss)
{
    const struct BossCommon *data = GetBoss(boss);

    return !IsAlarm(boss) && CountBadges() < data->minBadges;
}

// the same number for the whole day, another one for every boss and every day
static u32 GetRandomOfDay(u32 boss)
{
    u32 n;

    RtcCalcLocalTime();
    n = (gLocalTime.days + 1) * 2654435761u + (boss + 1) * 0x9E3779B1u;
    n = (n ^ (n >> 15)) * 0x85EBCA6Bu;
    return (n ^ (n >> 13)) >> 4;
}

static bool32 IsRightTime(u32 time)
{
    enum TimeOfDay now = GetTimeOfDay();
    bool32 night = (now == TIME_EVENING || now == TIME_NIGHT);

    return time == BOSS_TIME_ANY || (time == BOSS_TIME_NIGHT) == night;
}

static bool32 IsUsed(const struct BossPlace *place)
{
    return place->x != 0 || place->y != 0;
}

static bool32 IsThere(u32 boss, u32 placeId)
{
    const struct BossCommon *data = GetBoss(boss);
    u32 i, places = 0;

    if (IsRaidNumber(boss) && IsRaidNest(boss)) // an empty nest stays
        return FlagGet(data->neededFlag);
    if (IsBeaten(boss) || (IsLocked(boss) && !data->showLocked))
        return FALSE;
    if (IsAlarm(boss))
        return TRUE;
    if (data->neededFlag != 0 && !FlagGet(data->neededFlag))
        return FALSE;
    if (!IsRightTime(data->time))
        return FALSE;
    if (data->dayChance != 0 && GetRandomOfDay(boss) % 100 >= data->dayChance)
        return FALSE;
    if (!data->onePlacePerDay)
        return TRUE;
    for (i = 0; i < MAX_BOSS_PLACES && IsUsed(&data->places[i]); i++)
        places++;
    return places == 0 || (GetRandomOfDay(boss) / 100) % places == placeId;
}

// ---------------------------------------------------------------- the objects

// The place with this number on a map, counted over all bosses. FALSE = there is none.
static bool32 FindPlace(u32 number, u32 mapNum, u32 mapGroup, u32 *boss, u32 *placeId)
{
    u32 map = (mapGroup << 8) | mapNum;

    for (*boss = 0; *boss < NUM_BOSSES; (*boss)++)
    {
        const struct BossPlace *places = GetBoss(*boss)->places;

        for (*placeId = 0; *placeId < MAX_BOSS_PLACES; (*placeId)++)
        {
            if (IsUsed(&places[*placeId]) && places[*placeId].map == map && number-- == 0)
                return TRUE;
        }
    }
    return FALSE;
}

static bool32 IsPlaceId(u32 localId)
{
    return localId >= FIRST_PLACE_ID && localId <= LAST_PLACE_ID;
}

static bool32 FillTemplate(struct ObjectEventTemplate *template, u32 localId, u32 mapNum, u32 mapGroup)
{
    static const u16 sLooks[BOSS_LOOK_COUNT] =
    {
        [BOSS_LOOK_DEN]     = OBJ_EVENT_GFX_RAID_DEN,
        [BOSS_LOOK_MEGA]    = OBJ_EVENT_GFX_RAID_MEGA,
        [BOSS_LOOK_TERA]    = OBJ_EVENT_GFX_RAID_TERA,
        [BOSS_LOOK_DYNAMAX] = OBJ_EVENT_GFX_RAID_DYNAMAX,
    };
    const struct BossCommon *data;
    u32 boss, placeId;

    if (!IsPlaceId(localId) || !FindPlace(localId - FIRST_PLACE_ID, mapNum, mapGroup, &boss, &placeId))
        return FALSE;
    data = GetBoss(boss);
    memset(template, 0, sizeof(*template));
    template->localId = localId;
    template->kind = OBJ_KIND_NORMAL;
    if (IsRaidNumber(boss) && IsRaidNest(boss))
        template->graphicsId = GetNestGraphics(boss);
    else if (data->look == BOSS_LOOK_POKEMON || data->look >= BOSS_LOOK_COUNT)
        template->graphicsId = data->species | OBJ_EVENT_MON | (data->shiny ? OBJ_EVENT_MON_SHINY : 0);
    else
        template->graphicsId = sLooks[data->look];
    template->x = data->places[placeId].x;
    template->y = data->places[placeId].y;
    template->movementType = data->movement != 0 ? data->movement : MOVEMENT_TYPE_WALK_IN_PLACE_DOWN;
    template->script = Common_EventScript_BossPlace;
    return TRUE;
}

// adds the places to the objects of the current map (they are saved there, but always made anew)
void Tourmaline_AddPlaces(void)
{
    u32 slot = gMapHeader.events->objectEventCount;
    u32 localId = FIRST_PLACE_ID;

    for (; slot < OBJECT_EVENT_TEMPLATES_COUNT; slot++, localId++)
    {
        if (!FillTemplate(&gSaveBlock1Ptr->objectEventTemplates[slot], localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup))
            break;
    }
}

u32 Tourmaline_CountPlacesHere(void)
{
    u32 slot = gMapHeader.events->objectEventCount;
    u32 count = 0;

    while (slot < OBJECT_EVENT_TEMPLATES_COUNT && gSaveBlock1Ptr->objectEventTemplates[slot].localId == FIRST_PLACE_ID + count)
    {
        slot++;
        count++;
    }
    return count;
}

bool32 Tourmaline_IsPlaceHidden(const struct ObjectEventTemplate *template)
{
    u32 boss, placeId;

    if (!IsPlaceId(template->localId))
        return FALSE;
    if (!FindPlace(template->localId - FIRST_PLACE_ID, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &boss, &placeId))
        return TRUE;
    return !IsThere(boss, placeId);
}

// for objects of a neighbouring map that are still on the screen
const struct ObjectEventTemplate *Tourmaline_GetPlaceTemplate(u32 localId, u32 mapNum, u32 mapGroup)
{
    return FillTemplate(&sTemplate, localId, mapNum, mapGroup) ? &sTemplate : NULL;
}

// ---------------------------------------------------------------- the script

static void SetHereSpecies(void)
{
    if (IsRaidNumber(sHere.boss) && IsRaidNest(sHere.boss))
        PrepareNest(sHere.boss);
    gSpecialVar_0x8007 = IsRaidNumber(sHere.boss) ? GetRaidForBattle(sHere.boss)->species : GetBoss(sHere.boss)->species;
}

// specialvar
bool8 Tourmaline_IsHereNest(void)
{
    return IsRaidNumber(sHere.boss) && IsRaidNest(sHere.boss);
}

// special: finds out whose place was touched. VAR_0x8007 = its species, for the cry
void Tourmaline_TouchPlace(void)
{
    const struct ObjectEvent *object = &gObjectEvents[gSelectedObjectEvent];
    u32 boss, placeId;

    if (!FindPlace(object->localId - FIRST_PLACE_ID, object->mapNum, object->mapGroup, &boss, &placeId))
        boss = 0;
    sHere.boss = boss;
    sHere.localId = object->localId;
    sHere.mapNum = object->mapNum;
    sHere.mapGroup = object->mapGroup;
    SetHereSpecies();
}

// special, for other scripts: VAR_0x8004 = raid id
void Tourmaline_ChooseRaid(void)
{
    sHere.boss = gSpecialVar_0x8004 < RAID_COUNT ? gSpecialVar_0x8004 : 0;
    sHere.localId = 0;
    SetHereSpecies();
}

// special, for other scripts: VAR_0x8004 = totem id
void Tourmaline_ChooseTotem(void)
{
    sHere.boss = RAID_COUNT + (gSpecialVar_0x8004 < TOTEM_COUNT ? gSpecialVar_0x8004 : 0);
    sHere.localId = 0;
    gSpecialVar_0x8007 = GetBoss(sHere.boss)->species;
}

// specialvar: PLACE_STATE_*
u16 Tourmaline_GetPlaceState(void)
{
    if (IsRaidNumber(sHere.boss) && IsRaidNest(sHere.boss))
        return IsNestEmpty(sHere.boss) ? PLACE_STATE_EMPTY : PLACE_STATE_OPEN;
    if (IsBeaten(sHere.boss))
        return PLACE_STATE_GONE;
    return IsLocked(sHere.boss) ? PLACE_STATE_LOCKED : PLACE_STATE_OPEN;
}

// specialvar, VAR_0x8005 = PLACE_TEXT_*: puts the text into gStringVar4. FALSE = there is none
bool8 Tourmaline_BufferPlaceText(void)
{
    const struct BossCommon *data = GetBoss(sHere.boss);
    bool32 raid = IsRaidNumber(sHere.boss);
    const u8 *text = NULL;
    u8 *end = gStringVar4;

    switch (gSpecialVar_0x8005)
    {
    case PLACE_TEXT_OFFER:
        text = PickText(data->offerText, data->offerTextDE, NULL);
        if (text == NULL)
        {
            end = StringCopy(end, PickText(data->name, data->nameDE, data->name));
            text = raid ? T2(sText_RaidOffer) : T2(sText_TotemOffer);
        }
        break;
    case PLACE_TEXT_GO:
        text = PickText(data->goText, data->goTextDE, NULL);
        break;
    case PLACE_TEXT_DECLINE:
        text = PickText(data->declineText, data->declineTextDE, NULL);
        break;
    case PLACE_TEXT_LOCKED:
        text = PickText(data->lockedText, data->lockedTextDE, NULL);
        if (text == NULL)
        {
            end = StringCopy(end, T2(sText_Locked));
            ConvertIntToDecimalStringN(end, data->minBadges, STR_CONV_MODE_LEFT_ALIGN, 1);
            return TRUE;
        }
        break;
    case PLACE_TEXT_GONE:
        text = T2(sText_Gone);
        break;
    case PLACE_TEXT_LOST:
        text = PickText(data->lostText, data->lostTextDE, raid ? T2(sText_RaidLost) : T2(sText_TotemLost));
        break;
    case PLACE_TEXT_AGAIN:
        text = raid && CountPartyAliveNonEggMons() != 0 ? T2(sText_Again) : NULL;
        break;
    }
    if (gSpecialVar_0x8005 >= PLACE_TEXT_NEST_FIRST && gSpecialVar_0x8005 <= PLACE_TEXT_NEST_EMPTY)
    {
        const u8 *const texts[] = { T2(sText_NestFirst), T2(sText_NestFirst2), T2(sText_NestThrow), T2(sText_NestEmpty) };

        text = texts[gSpecialVar_0x8005 - PLACE_TEXT_NEST_FIRST];
    }
    if (text == NULL)
        return FALSE;
    StringCopy(end, text);
    return TRUE;
}

u32 GetHereRaid(void)
{
    return IsRaidNumber(sHere.boss) ? sHere.boss : RAID_COUNT;
}

// special; use with waitstate
void Tourmaline_StartPlaceBattle(void)
{
    if (IsRaidNumber(sHere.boss))
    {
        gSpecialVar_0x8004 = sHere.boss;
        Tourmaline_StartRaidBattle();
    }
    else
    {
        gSpecialVar_0x8004 = sHere.boss - RAID_COUNT;
        Tourmaline_StartTotemBattle();
    }
}

// specialvar: TRUE if it was beaten; gStringVar4 then holds the words for it
bool8 Tourmaline_FinishPlaceBattle(void)
{
    return IsRaidNumber(sHere.boss) ? Tourmaline_FinishRaid() : Tourmaline_FinishTotem();
}

// a nest stays where it is and only looks different
static void RefreshNest(void)
{
    u8 objectId;
    u32 i, graphics = GetNestGraphics(sHere.boss);

    for (i = gMapHeader.events->objectEventCount; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
    {
        if (gSaveBlock1Ptr->objectEventTemplates[i].localId == sHere.localId)
            gSaveBlock1Ptr->objectEventTemplates[i].graphicsId = graphics;
    }
    if (!TryGetObjectEventIdByLocalIdAndMap(sHere.localId, sHere.mapNum, sHere.mapGroup, &objectId))
    {
        ObjectEventSetGraphicsId(&gObjectEvents[objectId], graphics);
        StartSpriteAnim(&gSprites[gObjectEvents[objectId].spriteId], 0); // also while the script has it frozen
    }
}

// special, after a Wishing Piece has been thrown into the nest
void Tourmaline_FillNest(void)
{
    if (!IsRaidNumber(sHere.boss) || !IsRaidNest(sHere.boss))
        return;
    FillNest(sHere.boss);
    SetHereSpecies();
    if (sHere.localId != 0)
        RefreshNest();
}

// special: takes the object away if the boss is gone now
void Tourmaline_RefreshPlace(void)
{
    if (sHere.localId != 0 && IsRaidNumber(sHere.boss) && IsRaidNest(sHere.boss))
    {
        RefreshNest();
        return;
    }
    if (sHere.localId != 0 && IsBeaten(sHere.boss))
        RemoveObjectEventByLocalIdAndMap(sHere.localId, sHere.mapNum, sHere.mapGroup);
}

// all places one after the other; FALSE = there are no more
bool32 Tourmaline_GetPlaceNumber(u32 number, struct BossPlace *place)
{
    u32 boss, i;

    for (boss = 0; boss < NUM_BOSSES; boss++)
    {
        for (i = 0; i < MAX_BOSS_PLACES; i++)
        {
            *place = GetBoss(boss)->places[i];
            if (IsUsed(place) && number-- == 0)
                return TRUE;
        }
    }
    return FALSE;
}

#if TESTING
bool32 Tourmaline_TestIsThere(u32 boss, u32 placeId)
{
    return IsThere(boss, placeId);
}
#endif
