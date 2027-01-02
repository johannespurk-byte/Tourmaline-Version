#include "global.h"
#include "item.h"
#include "heal_location.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "load_save.h"
#include "move.h"
#include "overworld.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"
#include "starter_choose.h"
#include "tourmaline_island.h"
#include "constants/heal_locations.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/trainers.h"
#include "constants/vars.h"

// CORALIA ISLE: see dev_scripts/tourmaline/island/

static u32 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | (u8)gSaveBlock1Ptr->location.mapNum;
}

// On the routes and beaches of the isle, wild POKéMON walk around and there are no random encounters.
bool32 Tourmaline_ShowsWildPokemon(void)
{
    switch (CurrentMap())
    {
    case MAP_CORALIA_ISLE:
    case MAP_CORALIA_ISLE_WEST_BEACH:
    case MAP_CORALIA_ISLE_SOUTH_BEACH:
    case MAP_CORALIA_ISLE_COAST:
    case MAP_CORALIA_ISLE_TRAIL:
    case MAP_MOSSGROVE:
    case MAP_MOSSGROVE_TRIAL_WOODS:
    case MAP_PALMERA_BEACH:
    case MAP_PALMERA:
    case MAP_FROSTHORN:
    case MAP_FROSTHORN_SNOWFIELD:
    case MAP_FROSTHORN_SUMMIT:
    case MAP_FIRNHEIM:
        return TRUE;
    }
    return FALSE;
}

// The last night on the isle and the night on PALMERA BEACH: the clock is not touched for it (see UpdateTimeOfDay)
bool32 Tourmaline_IsAlwaysNight(void)
{
    return CurrentMap() == MAP_CORALIA_ISLE_NIGHT_BEACH || (CurrentMap() == MAP_PALMERA_BEACH && VarGet(VAR_PALMERA_STORY) == 3);
}

// TEAM ETERNITY has put out the camp fire: its light is gone as well
bool32 Tourmaline_IsNightFireOut(void)
{
    return Tourmaline_IsAlwaysNight() && FlagGet(FLAG_TEMP_FIRE_OUT);
}

static const u8 sCampfireObjects[] =
{
    LOCALID_CORALIA_CAMPFIRE,
    LOCALID_CORALIA_STORYTELLER,
    LOCALID_CORALIA_LISTENER,
};

static bool32 IsCampfireTime(void)
{
    enum TimeOfDay time = GetTimeOfDay();

    return time == TIME_EVENING || time == TIME_NIGHT;
}

// for the script that runs when the beach is loaded
void Tourmaline_SetCampfire(void)
{
    if (IsCampfireTime())
        FlagClear(FLAG_CORALIA_FIRE_OUT);
    else
        FlagSet(FLAG_CORALIA_FIRE_OUT);
}

// The clock moves on while the player is on the beach: light or put out the fire
void Tourmaline_UpdateCampfire(void)
{
    u32 i;

    if (CurrentMap() != MAP_CORALIA_ISLE_SOUTH_BEACH || ArePlayerFieldControlsLocked()
     || IsCampfireTime() == !FlagGet(FLAG_CORALIA_FIRE_OUT))
        return;

    Tourmaline_SetCampfire();
    for (i = 0; i < ARRAY_COUNT(sCampfireObjects); i++)
    {
        if (FlagGet(FLAG_CORALIA_FIRE_OUT))
            RemoveObjectEventByLocalIdAndMap(sCampfireObjects[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        else
            TrySpawnObjectEvent(sCampfireObjects[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    }
}

// The maps of ETERNIA were group 75 as long as those of HOENN came first; now they are group 0, in the same order
static void ConvertOldWarp(struct WarpData *warp)
{
    if (warp->mapGroup == 75)
    {
        warp->mapGroup = MAP_GROUP(MAP_CORALIA_ISLE);
    }
    else if (warp->mapGroup != (s8)MAP_GROUP(MAP_UNDEFINED)) // a place that is gone: in front of the own house
    {
        const struct HealLocation *home = GetHealLocation(HEAL_LOCATION_CORALIA_ISLE);

        warp->mapGroup = home->mapGroup;
        warp->mapNum = home->mapNum;
        warp->warpId = WARP_ID_NONE;
        warp->x = home->x;
        warp->y = home->y;
    }
}

static void ConvertOldGame(void)
{
    if (FlagGet(FLAG_TOURMALINE_ETERNIA_ONLY))
        return;
    FlagSet(FLAG_TOURMALINE_ETERNIA_ONLY);

    // where the player stands is not always where they came in
    gSaveBlock1Ptr->location.warpId = WARP_ID_NONE;
    gSaveBlock1Ptr->location.x = gSaveBlock1Ptr->pos.x;
    gSaveBlock1Ptr->location.y = gSaveBlock1Ptr->pos.y;
    ConvertOldWarp(&gSaveBlock1Ptr->location);
    ConvertOldWarp(&gSaveBlock1Ptr->continueGameWarp);
    ConvertOldWarp(&gSaveBlock1Ptr->dynamicWarp);
    ConvertOldWarp(&gSaveBlock1Ptr->lastHealLocation);
    ConvertOldWarp(&gSaveBlock1Ptr->escapeWarp);
    gSaveBlock1Ptr->mapLayoutId = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum)->mapLayoutId;
    if (!UseContinueGameWarp()) // load the map anew, with its people
    {
        gSaveBlock1Ptr->continueGameWarp = gSaveBlock1Ptr->location;
        SetContinueGameWarpStatus();
    }
}

// The isle has grown and its village has moved: a game that was saved on the old one goes on in front of the own house
void Tourmaline_LeaveOldIsland(void)
{
    ConvertOldGame();
    Tourmaline_ConvertOldBag();
    if (CurrentMap() == MAP_CORALIA_ISLE && VarGet(VAR_CORALIA_ROUTES) == 0)
    {
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_CORALIA_ISLE);
        SetContinueGameWarpStatus();
    }
}

// The very first battle, in the laboratory: the Pokémon of the rival knows no attacks of its own type
void Tourmaline_RemoveStabMoves(struct Pokemon *mon)
{
    bool32 canHit = FALSE;
    u32 i, n = 0, species = GetMonData(mon, MON_DATA_SPECIES);
    u16 moves[MAX_MON_MOVES] = {MOVE_NONE};

    if (species == SPECIES_NONE)
        return;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        enum Type type = GetMoveType(move);

        if (move != MOVE_NONE && (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS || (type != GetSpeciesType(species, 0) && type != GetSpeciesType(species, 1))))
        {
            moves[n++] = move;
            if (GetMoveCategory(move) != DAMAGE_CATEGORY_STATUS)
                canHit = TRUE;
        }
    }
    if (!canHit)
        moves[n < MAX_MON_MOVES ? n : MAX_MON_MOVES - 1] = MOVE_TACKLE;
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, moves[i], i);
}

// The rivals have a team of their own for every starter of the player. In trainers_tourmaline.party, the block without
// an ending is the one for FERNAWN, _FIRE the one for KINDLUP and _WATER the one for GILLKIN. Defeated is always the first one.
u16 Tourmaline_GetRivalTeam(u16 trainerNum)
{
    static const u16 sTeams[][3] =
    {
        {TRAINER_ISLE_LINNEA_LAB, TRAINER_ISLE_LINNEA_LAB_FIRE, TRAINER_ISLE_LINNEA_LAB_WATER},
        {TRAINER_ISLE_CORVIN_1, TRAINER_ISLE_CORVIN_1_FIRE, TRAINER_ISLE_CORVIN_1_WATER},
        {TRAINER_ISLE_LINNEA, TRAINER_ISLE_LINNEA_FIRE, TRAINER_ISLE_LINNEA_WATER},
        {TRAINER_ISLE_CORVIN_2, TRAINER_ISLE_CORVIN_2_FIRE, TRAINER_ISLE_CORVIN_2_WATER},
        {TRAINER_ISLE_CORVIN_3, TRAINER_ISLE_CORVIN_3_FIRE, TRAINER_ISLE_CORVIN_3_WATER},
        {TRAINER_ISLE_LINNEA_2, TRAINER_ISLE_LINNEA_2_FIRE, TRAINER_ISLE_LINNEA_2_WATER},
    };
    u32 i, starter = VarGet(VAR_STARTER_MON);

    for (i = 0; i < ARRAY_COUNT(sTeams); i++)
    {
        if (trainerNum == sTeams[i][0] && starter < 3)
            return sTeams[i][starter];
    }
    return trainerNum;
}

// The rivals from the isle: CORVIN takes the starter that beats the one of the player, LINNEA the last one.
// In their parties, any of the three starters stands for their own.
enum Species Tourmaline_GetRivalSpecies(u32 trainerPic, enum Species species)
{
    u32 i, own = VarGet(VAR_STARTER_MON);

    if (trainerPic == TRAINER_PIC_CORVIN)
        own += 1;
    else if (trainerPic == TRAINER_PIC_LINNEA)
        own += 2;
    else
        return species;
    for (i = 0; i < 3; i++)
    {
        if (species == GetStarterPokemon(i))
            return GetStarterPokemon(own % 3);
    }
    return species;
}
