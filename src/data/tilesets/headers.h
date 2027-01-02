#include "fieldmap.h"

// Whether a palette has a night version, located at ((x + 9) % 16).pal
#define SWAP_PAL(x) ((x) < NUM_PALS_IN_PRIMARY ? 1 << (x) : 1 << ((x) - NUM_PALS_IN_PRIMARY))

const struct Tileset gTileset_SecretBase =
{
    .isCompressed = FALSE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SecretBase,
    .palettes = gTilesetPalettes_SecretBase,
    .metatiles = gMetatiles_SecretBasePrimary,
    .metatileAttributes = gMetatileAttributes_SecretBasePrimary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseRedCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseRedCave,
    .palettes = gTilesetPalettes_SecretBaseRedCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset *const gTilesetPointer_SecretBase = &gTileset_SecretBase;
const struct Tileset *const gTilesetPointer_SecretBaseRedCave = &gTileset_SecretBaseRedCave;

#if !IS_FRLG

const struct Tileset gTileset_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_General,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Building =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_InsideBuilding,
    .palettes = gTilesetPalettes_InsideBuilding,
    .metatiles = gMetatiles_InsideBuilding,
    .metatileAttributes = gMetatileAttributes_InsideBuilding,
    .callback = InitTilesetAnim_Building,
};

const struct Tileset gTileset_Shop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Shop,
    .palettes = gTilesetPalettes_Shop,
    .metatiles = gMetatiles_Shop,
    .metatileAttributes = gMetatileAttributes_Shop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter,
    .palettes = gTilesetPalettes_PokemonCenter,
    .metatiles = gMetatiles_PokemonCenter,
    .metatileAttributes = gMetatileAttributes_PokemonCenter,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub,
    .palettes = gTilesetPalettes_CableClub,
    .metatiles = gMetatiles_CableClub,
    .metatileAttributes = gMetatileAttributes_CableClub,
    .callback = NULL,
};

const struct Tileset gTileset_TmHomeKids =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmHomeKids,
    .palettes = gTilesetPalettes_TmHomeKids,
    .metatiles = gMetatiles_TmHomeKids,
    .metatileAttributes = gMetatileAttributes_TmHomeKids,
    .callback = NULL,
};

const struct Tileset gTileset_TmHomeHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmHomeHall,
    .palettes = gTilesetPalettes_TmHomeHall,
    .metatiles = gMetatiles_TmHomeHall,
    .metatileAttributes = gMetatileAttributes_TmHomeHall,
    .callback = NULL,
};

const struct Tileset gTileset_TmHomeLiving =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmHomeLiving,
    .palettes = gTilesetPalettes_TmHomeLiving,
    .metatiles = gMetatiles_TmHomeLiving,
    .metatileAttributes = gMetatileAttributes_TmHomeLiving,
    .callback = NULL,
};

const struct Tileset gTileset_TmHomeParents =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmHomeParents,
    .palettes = gTilesetPalettes_TmHomeParents,
    .metatiles = gMetatiles_TmHomeParents,
    .metatileAttributes = gMetatileAttributes_TmHomeParents,
    .callback = NULL,
};

const struct Tileset gTileset_TmIsland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmIsland,
    .palettes = gTilesetPalettes_TmIsland,
    .metatiles = gMetatiles_TmIsland,
    .metatileAttributes = gMetatileAttributes_TmIsland,
    .callback = NULL,
};

const struct Tileset gTileset_TmCoast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmCoast,
    .palettes = gTilesetPalettes_TmCoast,
    .metatiles = gMetatiles_TmCoast,
    .metatileAttributes = gMetatileAttributes_TmCoast,
    .callback = NULL,
};

const struct Tileset gTileset_TmGrove =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmGrove,
    .palettes = gTilesetPalettes_TmGrove,
    .metatiles = gMetatiles_TmGrove,
    .metatileAttributes = gMetatileAttributes_TmGrove,
    .callback = NULL,
};

const struct Tileset gTileset_TmIslandLab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmIslandLab,
    .palettes = gTilesetPalettes_TmIslandLab,
    .metatiles = gMetatiles_TmIslandLab,
    .metatileAttributes = gMetatileAttributes_TmIslandLab,
    .callback = NULL,
};

const struct Tileset gTileset_TmGroveCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmGroveCenter,
    .palettes = gTilesetPalettes_TmGroveCenter,
    .metatiles = gMetatiles_TmGroveCenter,
    .metatileAttributes = gMetatileAttributes_TmGroveCenter,
    .callback = NULL,
};

const struct Tileset gTileset_TmGroveMart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmGroveMart,
    .palettes = gTilesetPalettes_TmGroveMart,
    .metatiles = gMetatiles_TmGroveMart,
    .metatileAttributes = gMetatileAttributes_TmGroveMart,
    .callback = NULL,
};

const struct Tileset gTileset_TmGroveGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmGroveGym,
    .palettes = gTilesetPalettes_TmGroveGym,
    .metatiles = gMetatiles_TmGroveGym,
    .metatileAttributes = gMetatileAttributes_TmGroveGym,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightCellar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightCellar,
    .palettes = gTilesetPalettes_TmLightCellar,
    .metatiles = gMetatiles_TmLightCellar,
    .metatileAttributes = gMetatileAttributes_TmLightCellar,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightHall,
    .palettes = gTilesetPalettes_TmLightHall,
    .metatiles = gMetatiles_TmLightHall,
    .metatileAttributes = gMetatileAttributes_TmLightHall,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightHome =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightHome,
    .palettes = gTilesetPalettes_TmLightHome,
    .metatiles = gMetatiles_TmLightHome,
    .metatileAttributes = gMetatileAttributes_TmLightHome,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightLenses =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightLenses,
    .palettes = gTilesetPalettes_TmLightLenses,
    .metatiles = gMetatiles_TmLightLenses,
    .metatileAttributes = gMetatileAttributes_TmLightLenses,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightLamp =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightLamp,
    .palettes = gTilesetPalettes_TmLightLamp,
    .metatiles = gMetatiles_TmLightLamp,
    .metatileAttributes = gMetatileAttributes_TmLightLamp,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightLampDay =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightLampDay,
    .palettes = gTilesetPalettes_TmLightLampDay,
    .metatiles = gMetatiles_TmLightLampDay,
    .metatileAttributes = gMetatileAttributes_TmLightLampDay,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightEngine =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightEngine,
    .palettes = gTilesetPalettes_TmLightEngine,
    .metatiles = gMetatiles_TmLightEngine,
    .metatileAttributes = gMetatileAttributes_TmLightEngine,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightOil =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightOil,
    .palettes = gTilesetPalettes_TmLightOil,
    .metatiles = gMetatiles_TmLightOil,
    .metatileAttributes = gMetatileAttributes_TmLightOil,
    .callback = NULL,
};

const struct Tileset gTileset_TmLightSignal =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmLightSignal,
    .palettes = gTilesetPalettes_TmLightSignal,
    .metatiles = gMetatiles_TmLightSignal,
    .metatileAttributes = gMetatileAttributes_TmLightSignal,
    .callback = NULL,
};

const struct Tileset gTileset_TmPalmeraBeach =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmPalmeraBeach,
    .palettes = gTilesetPalettes_TmPalmeraBeach,
    .metatiles = gMetatiles_TmPalmeraBeach,
    .metatileAttributes = gMetatileAttributes_TmPalmeraBeach,
    .callback = NULL,
};

const struct Tileset gTileset_TmPalmera =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmPalmera,
    .palettes = gTilesetPalettes_TmPalmera,
    .metatiles = gMetatiles_TmPalmera,
    .metatileAttributes = gMetatileAttributes_TmPalmera,
    .callback = NULL,
};

const struct Tileset gTileset_TmPalmHut1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmPalmHut1,
    .palettes = gTilesetPalettes_TmPalmHut1,
    .metatiles = gMetatiles_TmPalmHut1,
    .metatileAttributes = gMetatileAttributes_TmPalmHut1,
    .callback = NULL,
};

const struct Tileset gTileset_TmPalmHut2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmPalmHut2,
    .palettes = gTilesetPalettes_TmPalmHut2,
    .metatiles = gMetatiles_TmPalmHut2,
    .metatileAttributes = gMetatileAttributes_TmPalmHut2,
    .callback = NULL,
};

const struct Tileset gTileset_TmPalmHut3 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmPalmHut3,
    .palettes = gTilesetPalettes_TmPalmHut3,
    .metatiles = gMetatiles_TmPalmHut3,
    .metatileAttributes = gMetatileAttributes_TmPalmHut3,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding,
    .palettes = gTilesetPalettes_GenericBuilding,
    .metatiles = gMetatiles_GenericBuilding,
    .metatileAttributes = gMetatileAttributes_GenericBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_UnionRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnionRoom,
    .palettes = gTilesetPalettes_UnionRoom,
    .metatiles = gMetatiles_UnionRoom,
    .metatileAttributes = gMetatileAttributes_UnionRoom,
    .callback = NULL,
};

#else

// FRLG tilesets
#endif // IS_FRLG

const struct Tileset gTileset_TmFrost =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_TmFrost,
    .palettes = gTilesetPalettes_TmFrost,
    .metatiles = gMetatiles_TmFrost,
    .metatileAttributes = gMetatileAttributes_TmFrost,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrosthorn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrosthorn,
    .palettes = gTilesetPalettes_TmFrosthorn,
    .metatiles = gMetatiles_TmFrosthorn,
    .metatileAttributes = gMetatileAttributes_TmFrosthorn,
    .callback = NULL,
};

const struct Tileset gTileset_TmFirnheim =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFirnheim,
    .palettes = gTilesetPalettes_TmFirnheim,
    .metatiles = gMetatiles_TmFirnheim,
    .metatileAttributes = gMetatileAttributes_TmFirnheim,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrostHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrostHall,
    .palettes = gTilesetPalettes_TmFrostHall,
    .metatiles = gMetatiles_TmFrostHall,
    .metatileAttributes = gMetatileAttributes_TmFrostHall,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrostGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrostGym,
    .palettes = gTilesetPalettes_TmFrostGym,
    .metatiles = gMetatiles_TmFrostGym,
    .metatileAttributes = gMetatileAttributes_TmFrostGym,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrostChalet1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrostChalet1,
    .palettes = gTilesetPalettes_TmFrostChalet1,
    .metatiles = gMetatiles_TmFrostChalet1,
    .metatileAttributes = gMetatileAttributes_TmFrostChalet1,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrostChalet2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrostChalet2,
    .palettes = gTilesetPalettes_TmFrostChalet2,
    .metatiles = gMetatiles_TmFrostChalet2,
    .metatileAttributes = gMetatileAttributes_TmFrostChalet2,
    .callback = NULL,
};

const struct Tileset gTileset_TmFrostBath =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TmFrostBath,
    .palettes = gTilesetPalettes_TmFrostBath,
    .metatiles = gMetatiles_TmFrostBath,
    .metatileAttributes = gMetatileAttributes_TmFrostBath,
    .callback = NULL,
};
