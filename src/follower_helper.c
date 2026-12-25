#include "global.h"
#include "data.h"
#include "event_scripts.h"
#include "follower_helper.h"
#include "overworld.h"
#include "rtc.h"
#include "constants/battle.h"
#include "constants/followers.h"
#include "constants/metatile_behaviors.h"
#include "constants/pokemon.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"
#include "constants/weather.h"

#define TYPE_NOT_TYPE1 NUMBER_OF_MON_TYPES

// difficult conditional messages follow
static const u8 sCondMsg00[] = _("{TM_DE}{STR_VAR_1} danced happily.${STR_VAR_1} tanzt fröhlich.");
static const u8 sCondMsg01[] = _("{TM_DE}{STR_VAR_1} danced beautifully.${STR_VAR_1} tanzt wunderschön.");
static const u8* const sCelebiTexts[] = {sCondMsg00, sCondMsg01, NULL};
static const u8 sCondMsg02[] = _("{TM_DE}{STR_VAR_1} emitted fire and shouted.${STR_VAR_1} speit Feuer und ruft laut.");
static const u8 sCondMsg03[] = _("{TM_DE}{STR_VAR_1} is vigorously producing\nfire!${STR_VAR_1} erzeugt kräftige Flammen!");
static const u8 sCondMsg04[] = _("{TM_DE}{STR_VAR_1} spat fire!${STR_VAR_1} spuckt Feuer!");
static const u8 sCondMsg05[] = _("{TM_DE}{STR_VAR_1} is vigorously breathing\nfire!${STR_VAR_1} speit kräftig Feuer!");
static const u8* const sFireTexts[] = {sCondMsg02, sCondMsg03, sCondMsg04, sCondMsg05, NULL};
static const u8 sCondMsg06[] = _("{TM_DE}{STR_VAR_1} is staring straight at\nthe POKéMON LEAGUE.${STR_VAR_1} blickt direkt auf die\nPOKéMON-LIGA.");
static const u8 sCondMsg07[] = _("{TM_DE}Your POKéMON is staring intently at\nthe mountain peak.$Dein POKéMON starrt gebannt auf den\nBerggipfel.");
static const u8 sCondMsg08[] = _("{TM_DE}Sniff sniff, something smells good!$Schnüff, schnüff, hier riecht etwas\ngut!");
static const u8 sCondMsg09[] = _("{TM_DE}Your POKéMON is surveying the\nshelves restlessly.$Dein POKéMON mustert unruhig die\nRegale.");
static const u8 sCondMsg10[] = _("{TM_DE}{STR_VAR_1} is staring intently at\nthe shelves.${STR_VAR_1} starrt gebannt auf die\nRegale.");
static const u8* const sShopTexts[] = {sCondMsg09, sCondMsg10, NULL};
static const u8 sCondMsg11[] = _("{TM_DE}{STR_VAR_1} focused with a sharp\ngaze!${STR_VAR_1} schaut mit scharfem Blick!");
static const u8 sCondMsg12[] = _("{TM_DE}{STR_VAR_1} seems very interested in\nthe bicycles.${STR_VAR_1} interessiert sich sehr für\ndie Fahrräder.");
static const u8 sCondMsg13[] = _("{TM_DE}{STR_VAR_1} seems to want to touch\nthe machines!${STR_VAR_1} möchte wohl die Maschinen\nanfassen!");
static const u8 sCondMsg14[] = _("{TM_DE}{STR_VAR_1} is swaying with the\nboat!${STR_VAR_1} schwankt mit dem Boot!");
static const u8 sCondMsg15[] = _("{TM_DE}{STR_VAR_1} is dancing along with\nthe rolling of the ship.${STR_VAR_1} tanzt im Takt des\nschaukelnden Schiffs.");
static const u8 sCondMsg16[] = _("{TM_DE}{STR_VAR_1} doesn't want to get off\nthe boat yet!${STR_VAR_1} möchte noch nicht von Bord\ngehen!");
static const u8* const sBoatTexts[] = {sCondMsg14, sCondMsg15, sCondMsg16, NULL};
static const u8 sCondMsg17[] = _("{TM_DE}{STR_VAR_1} is listening to the\nsound of the machines.${STR_VAR_1} lauscht den Geräuschen der\nMaschinen.");
static const u8* const sMachineTexts[] = {sCondMsg13, sCondMsg17, NULL};
static const u8 sCondMsg18[] = _("{TM_DE}Waah! Your POKéMON suddenly splashed\nwater!$Uaah! Dein POKéMON spritzt plötzlich\nmit Wasser!");
static const u8 sCondMsg19[] = _("{TM_DE}Your POKéMON is blowing sand in the\nair!$Dein POKéMON pustet Sand in die Luft!");
static const u8 sCondMsg20[] = _("{TM_DE}{STR_VAR_1} is playing around,\nplucking bits of grass.${STR_VAR_1} spielt und zupft Grashalme\nab.");
static const u8 sCondMsg21[] = _("{TM_DE}Your POKéMON is happily looking at\nyour footprints!$Dein POKéMON betrachtet fröhlich deine\nFußspuren!");
static const u8 sCondMsg22[] = _("{TM_DE}{STR_VAR_1} is feeling nervous and a\ntouch claustrophobic.${STR_VAR_1} ist nervös und fühlt sich\netwas beengt.");
static const u8 sCondMsg23[] = _("{TM_DE}{STR_VAR_1} is cautious about the\nconfined area!${STR_VAR_1} ist in diesem engen Raum\nvorsichtig!");
static const u8* const sElevatorTexts[] = {sCondMsg22, sCondMsg23, NULL};
static const u8 sCondMsg24[] = _("{TM_DE}A cold wind suddenly blew by!$Plötzlich weht ein kalter Wind!");
static const u8 sCondMsg25[] = _("{TM_DE}Your POKéMON almost slipped and fell\nover!$Dein POKéMON wäre fast ausgerutscht!");
static const u8 sCondMsg26[] = _("{TM_DE}Your POKéMON seems surprised to\ntouch ice.$Dein POKéMON ist überrascht, Eis zu\nberühren.");
static const u8* const sColdTexts[] = {sCondMsg24, sCondMsg25, sCondMsg26, NULL};
static const u8 sCondMsg27[] = _("{TM_DE}Your POKéMON has a flower petal on\nits face!$Dein POKéMON hat ein Blütenblatt im\nGesicht!");
static const u8 sCondMsg28[] = _("{TM_DE}{STR_VAR_1} is growling softly.${STR_VAR_1} knurrt leise.");
static const u8 sCondMsg29[] = _("{TM_DE}{STR_VAR_1} is trembling with fear.${STR_VAR_1} zittert vor Angst.");
static const u8 sCondMsg30[] = _("{TM_DE}{STR_VAR_1} seems somehow sad…${STR_VAR_1} wirkt irgendwie traurig…");
static const u8* const sFearTexts[] = {sCondMsg29, sCondMsg30, NULL};
static const u8 sCondMsg31[] = _("{TM_DE}{STR_VAR_1} is taking shelter in the\ngrass from the rain.${STR_VAR_1} sucht im Gras Schutz vor\ndem Regen.");
static const u8 sCondMsg32[] = _("{TM_DE}{STR_VAR_1} seems very cold.${STR_VAR_1} friert offenbar sehr.");
static const u8 sCondMsg33[] = _("{TM_DE}{STR_VAR_1} is staring at the sea.${STR_VAR_1} schaut aufs Meer.");
static const u8 sCondMsg34[] = _("{TM_DE}Your POKéMON is staring intently at\nthe sea!$Dein POKéMON starrt gebannt aufs Meer!");
static const u8 sCondMsg35[] = _("{TM_DE}{STR_VAR_1} is looking at the\nsurging sea.${STR_VAR_1} schaut auf das wogende\nMeer.");
static const u8* const sSeaTexts[] = {sCondMsg33, sCondMsg34, sCondMsg35, NULL};
static const u8 sCondMsg36[] = _("{TM_DE}{STR_VAR_1} is listening to the\nsound of the waterfall.${STR_VAR_1} lauscht dem Rauschen des\nWasserfalls.");
static const u8 sCondMsg37[] = _("{TM_DE}{STR_VAR_1} seems to be happy about\nthe rain!${STR_VAR_1} freut sich offenbar über\nden Regen!");
static const u8 sCondMsg38[] = _("{TM_DE}{STR_VAR_1} is staring at its\nreflection in the water.${STR_VAR_1} betrachtet sein Spiegelbild\nim Wasser.");
static const u8 sCondMsg39[] = _("{TM_DE}{STR_VAR_1} seems to relax as it\nhears the sound of rustling leaves…${STR_VAR_1} entspannt sich beim\nRascheln der Blätter…");
static const u8 sCondMsg40[] = _("{TM_DE}{STR_VAR_1} is gnawing at the ice.${STR_VAR_1} knabbert am Eis.");
static const u8 sCondMsg41[] = _("{TM_DE}{STR_VAR_1} is touching the ice.${STR_VAR_1} berührt das Eis.");
static const u8* const sIceTexts[] = {sCondMsg26, sCondMsg40, sCondMsg41, NULL};
static const u8 sCondMsg42[] = _("{TM_DE}{STR_VAR_1}'s burn looks painful!$Die Verbrennung von {STR_VAR_1} sieht\nschmerzhaft aus!");
static const u8 sCondMsg43[] = _("{TM_DE}{STR_VAR_1} is happy to see what's\noutdoors!${STR_VAR_1} freut sich, draußen zu sein!");
static const u8 sCondMsg44[] = _("{TM_DE}{STR_VAR_1} is looking up at the\nsky.${STR_VAR_1} schaut in den Himmel.");
static const u8* const sDayTexts[] = {sCondMsg43, sCondMsg44, NULL};
static const u8 sCondMsg45[] = _("{TM_DE}Your POKéMON is staring spellbound\nat the night sky!$Dein POKéMON schaut verzaubert in den\nNachthimmel!");
static const u8 sCondMsg46[] = _("{TM_DE}Your POKéMON is happily gazing at\nthe beautiful, starry sky!$Dein POKéMON betrachtet fröhlich den\nschönen Sternenhimmel!");
static const u8* const sNightTexts[] = {sCondMsg45, sCondMsg46, NULL};
static const u8 sCondMsg50[] = _("{TM_DE}{STR_VAR_1} is disturbed by the\nabnormal weather!${STR_VAR_1} ist vom seltsamen Wetter\nverstört!");

// See the struct definition in follower_helper.h for more info
const struct FollowerMsgInfoExtended gFollowerConditionalMessages[COND_MSG_COUNT] =
{
    [COND_MSG_CELEBI] =
    {
        .text = (u8*)sCelebiTexts,
        .textSpread = 1,
        .script = EventScript_FollowerDance,
        .emotion = FOLLOWER_EMOTION_NEUTRAL,
        .conditions =
        {
            MATCH_SPECIES(SPECIES_CELEBI),
        },
    },
    [COND_MSG_FIRE] =
    {
        .text = (u8*)sFireTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_NEUTRAL,
        .conditions =
        {
            MATCH_TYPES(TYPE_FIRE, TYPE_FIRE),
        },
    },
    [COND_MSG_EVER_GRANDE] =
    {
        .text = sCondMsg06,
        .script = EventScript_FollowerFaceUp,
        .emotion = FOLLOWER_EMOTION_HAPPY,
        .conditions =
        {
            MATCH_MAP(MAP_EVER_GRANDE_CITY),
        },
    },
    [COND_MSG_ROUTE_112] =
    {
        .text = sCondMsg07,
        .emotion = FOLLOWER_EMOTION_HAPPY,
        .conditions =
        {
            MATCH_MAP(MAP_ROUTE112),
        },
    },
    [COND_MSG_DAY_CARE] =
    {
        .text = sCondMsg08,
        .script = EventScript_FollowerNostalgia,
        .emotion = FOLLOWER_EMOTION_NEUTRAL,
        .conditions =
        {
            MATCH_MAP(MAP_ROUTE117_POKEMON_DAY_CARE)
        },
    },
    [COND_MSG_MART] =
    {
        .text = (u8*)sShopTexts,
        .textSpread = 1,
        .script = EventScript_FollowerLookAround,
        .emotion = FOLLOWER_EMOTION_NEUTRAL,
        .conditions =
        {
            MATCH_MUSIC(MUS_POKE_MART)
        },
    },
    [COND_MSG_VICTORY_ROAD] =
    {
        .text = sCondMsg11,
        .emotion = FOLLOWER_EMOTION_PENSIVE,
        .conditions =
        {
            MATCH_MUSIC(MUS_VICTORY_ROAD)
        },
    },
    [COND_MSG_BIKE_SHOP] =
    {
        .text = sCondMsg12,
        .emotion = FOLLOWER_EMOTION_PENSIVE,
        .conditions =
        {
            MATCH_MAP(MAP_MAUVILLE_CITY_BIKE_SHOP)
        },
    },
    [COND_MSG_MACHINES] =
    {
        .text = (u8*)sMachineTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .orFlag = 1, // match any of these maps
        .conditions =
        {
            MATCH_MAP(MAP_NEW_MAUVILLE_INSIDE),
            MATCH_MAP(MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F),
            MATCH_MAP(MAP_SLATEPORT_CITY_STERNS_SHIPYARD_2F),
        },
    },
    [COND_MSG_SAILING] =
    {
        .text = (u8*)sBoatTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .script = EventScript_FollowerLookAround,
        .conditions =
        {
            MATCH_MUSIC(MUS_SAILING),
        },
    },
    [COND_MSG_PUDDLE] =
    {
        .text = sCondMsg18,
        .script = EventScript_FollowerHopping,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_ON_MB(MB_SHALLOW_WATER, MB_PUDDLE),
        },
    },
    [COND_MSG_SAND] =
    {
        .text = sCondMsg19,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_ON_MB(MB_SAND, MB_DEEP_SAND),
        },
    },
    [COND_MSG_GRASS] =
    {
        .text = sCondMsg20,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_ON_MB(MB_TALL_GRASS, MB_LONG_GRASS),
        },
    },
    [COND_MSG_FOOTPRINTS] =
    {
        .text = sCondMsg21,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_ON_MB(MB_SAND, MB_FOOTPRINTS),
        },
    },
    [COND_MSG_ELEVATOR] =
    {
        .text = (u8*)sElevatorTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_SURPRISE,
        .conditions =
        {
            MATCH_MAP(MAP_LILYCOVE_CITY_DEPARTMENT_STORE_ELEVATOR),
        },
    },
    [COND_MSG_ICE_ROOM] =
    {
        .text = (u8*)sColdTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_SURPRISE,
        .conditions =
        {
            MATCH_MAP(MAP_SHOAL_CAVE_LOW_TIDE_ICE_ROOM),
        },
    },
    [COND_MSG_ROUTE_117] =
    {
        .text = sCondMsg27,
        .emotion = FOLLOWER_EMOTION_SURPRISE,
        .conditions =
        {
            MATCH_MAP(MAP_ROUTE117),
        },
    },
    [COND_MSG_DRAGON_GROWL] =
    {
        .text = sCondMsg28,
        .emotion = FOLLOWER_EMOTION_UPSET,
        .conditions =
        {
            MATCH_TYPES(TYPE_DRAGON, TYPE_DRAGON),
            MATCH_MAPSEC(MAPSEC_SKY_PILLAR),
        },
    },
    [COND_MSG_FEAR] =
    {
        .text = (u8*)sFearTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_UPSET,
        .conditions =
        {
            MATCH_NOT_TYPES(TYPE_GHOST, TYPE_GHOST),
            MATCH_MAPSEC(MAPSEC_MT_PYRE),
            MATCH_MUSIC(MUS_MT_PYRE),
        },
    },
    [COND_MSG_FIRE_RAIN] =
    {
        .text = sCondMsg31,
        .emotion = FOLLOWER_EMOTION_UPSET,
        .conditions =
        {
            MATCH_TYPES(TYPE_FIRE, TYPE_FIRE),
            MATCH_WEATHER(WEATHER_RAIN, WEATHER_RAIN_THUNDERSTORM),
        },
    },
    [COND_MSG_FROZEN] =
    {
        .text = sCondMsg32,
        .emotion = FOLLOWER_EMOTION_UPSET,
        .conditions =
        {
           MATCH_STATUS(STATUS1_FREEZE),
        },
    },
    [COND_MSG_SEASIDE] =
    {
        .text = (u8*)sSeaTexts,
        .textSpread = 1,
        .script = EventScript_FollowerFaceResult,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_NEAR_MB(MB_OCEAN_WATER, 5),
        },
    },
    [COND_MSG_WATERFALL] =
    {
        .text = sCondMsg36,
        .script = EventScript_FollowerFaceResult,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_NEAR_MB(MB_WATERFALL, 5),
        },
    },
    [COND_MSG_RAIN] =
    {
        .text = sCondMsg37,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
        MATCH_NOT_TYPES(TYPE_FIRE, TYPE_FIRE),
        MATCH_WEATHER(WEATHER_RAIN, WEATHER_RAIN_THUNDERSTORM)
    }
    },
    [COND_MSG_REFLECTION] =
    {
        .text = sCondMsg38,
        .script = EventScript_FollowerFaceResult,
        .emotion = FOLLOWER_EMOTION_PENSIVE,
        .conditions =
        {
            MATCH_NEAR_MB(MB_POND_WATER, 1),
        },
    },
    [COND_MSG_LEAVES] =
    {
        .text = sCondMsg39,
        .emotion = FOLLOWER_EMOTION_PENSIVE,
        .conditions =
        {
            MATCH_MAPSEC(MAPSEC_PETALBURG_WOODS),
        },
    },
    [COND_MSG_ICE] =
    {
        .text = (u8*)sIceTexts,
        .textSpread = 1,
        .script = EventScript_FollowerFaceResult,
        .emotion = FOLLOWER_EMOTION_PENSIVE,
        .conditions =
        {
            MATCH_NEAR_MB(MB_ICE, 1),
        },
    },
    [COND_MSG_BURN] =
    {
        .text = sCondMsg42,
        .emotion = FOLLOWER_EMOTION_SAD,
        .conditions =
        {
            MATCH_STATUS(STATUS1_BURN),
        },
    },
    [COND_MSG_DAY] =
    {
        .text = (u8*)sDayTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_TIME_OF_DAY(TIME_DAY),
        },
    },
    [COND_MSG_NIGHT] =
    {
        .text = (u8*)sNightTexts,
        .textSpread = 1,
        .emotion = FOLLOWER_EMOTION_MUSIC,
        .conditions =
        {
            MATCH_TIME_OF_DAY(TIME_NIGHT),
        },
    },
    [COND_MSG_ABNORMAL_WEATHER] =
    {
        .text = sCondMsg50,
        .emotion = FOLLOWER_EMOTION_SURPRISE,
        .conditions =
        {
            MATCH_MUSIC(MUS_ABNORMAL_WEATHER),
            MATCH_NOT_SPECIES(SPECIES_KYOGRE),
            MATCH_NOT_SPECIES(SPECIES_GROUDON),
            MATCH_NOT_SPECIES(SPECIES_RAYQUAZA),
        }
    },
};

// Pool of "unconditional" follower messages
const struct FollowerMessagePool gFollowerBasicMessages[FOLLOWER_EMOTION_LENGTH] =
{
    [FOLLOWER_EMOTION_HAPPY]    = {gFollowerHappyMessages,    EventScript_FollowerGeneric, FOLLOWER_HAPPY_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_NEUTRAL]  = {gFollowerNeutralMessages,  EventScript_FollowerGeneric, FOLLOWER_NEUTRAL_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_SAD]      = {gFollowerSadMessages,      EventScript_FollowerGeneric, FOLLOWER_SAD_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_UPSET]    = {gFollowerUpsetMessages,    EventScript_FollowerGeneric, FOLLOWER_UPSET_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_ANGRY]    = {gFollowerAngryMessages,    EventScript_FollowerGeneric, FOLLOWER_ANGRY_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_PENSIVE]  = {gFollowerPensiveMessages,  EventScript_FollowerGeneric, FOLLOWER_PENSIVE_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_LOVE]     = {gFollowerLoveMessages,     EventScript_FollowerGeneric, FOLLOWER_LOVE_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_SURPRISE] = {gFollowerSurpriseMessages, EventScript_FollowerGeneric, FOLLOWER_SURPRISE_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_CURIOUS]  = {gFollowerCuriousMessages,  EventScript_FollowerGeneric, FOLLOWER_CURIOUS_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_MUSIC]    = {gFollowerMusicMessages,    EventScript_FollowerGeneric, FOLLOWER_MUSIC_MESSAGE_COUNT},
    [FOLLOWER_EMOTION_POISONED] = {gFollowerPoisonedMessages, EventScript_FollowerGeneric, FOLLOWER_POISONED_MESSAGE_COUNT},
};
