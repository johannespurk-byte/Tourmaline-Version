#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "load_save.h"
#include "overworld.h"
#include "pokemon.h"
#include "rtc.h"
#include "script.h"
#include "starter_choose.h"
#include "tourmaline_island.h"
#include "constants/heal_locations.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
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
        return TRUE;
    }
    return FALSE;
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

// The isle has grown and its village has moved: a game that was saved on the old one goes on in front of the own house
void Tourmaline_LeaveOldIsland(void)
{
    if (CurrentMap() == MAP_CORALIA_ISLE && VarGet(VAR_CORALIA_ROUTES) == 0)
    {
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_CORALIA_ISLE);
        SetContinueGameWarpStatus();
    }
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
