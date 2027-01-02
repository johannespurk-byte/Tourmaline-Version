const u32 gTilesetTiles_SecretBase[] = INCGFX_U32("data/tilesets/primary/secret_base/tiles.png", ".4bpp");

const u16 gTilesetPalettes_SecretBase[][16] =
{
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SecretBaseRedCave[] = INCGFX_U32("data/tilesets/secondary/secret_base/red_cave/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u16 gTilesetPalettes_SecretBaseRedCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/15.pal", ".gbapal"),
};


#if !IS_FRLG

const u32 gTilesetTiles_InsideBuilding[] = INCGFX_U32("data/tilesets/primary/building/tiles.png", ".4bpp.smol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_InsideBuilding[][16] =
{
    INCGFX_U16("data/tilesets/primary/building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Shop[] = INCGFX_U32("data/tilesets/secondary/shop/tiles.png", ".4bpp.fastSmol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_Shop[][16] =
{
    INCGFX_U16("data/tilesets/secondary/shop/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonCenter[] = INCGFX_U32("data/tilesets/secondary/pokemon_center/tiles.png", ".4bpp.fastSmol", "-num_tiles 478 -Wnum_tiles");

const u16 gTilesetPalettes_PokemonCenter[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CableClub[] = INCGFX_U32("data/tilesets/secondary/cable_club/tiles.png", ".4bpp");
const u16 gTilesetPalettes_CableClub[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmHomeKids[] = INCGFX_U32("data/tilesets/secondary/tm_home_kids/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmHomeKids[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_kids/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmHomeHall[] = INCGFX_U32("data/tilesets/secondary/tm_home_hall/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmHomeHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmHomeLiving[] = INCGFX_U32("data/tilesets/secondary/tm_home_living/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmHomeLiving[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_living/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmHomeParents[] = INCGFX_U32("data/tilesets/secondary/tm_home_parents/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmHomeParents[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_home_parents/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmIsland[] = INCGFX_U32("data/tilesets/secondary/tm_island/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmIsland[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmCoast[] = INCGFX_U32("data/tilesets/secondary/tm_coast/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmCoast[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_coast/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmGrove[] = INCGFX_U32("data/tilesets/secondary/tm_grove/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmGrove[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmIslandLab[] = INCGFX_U32("data/tilesets/secondary/tm_island_lab/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmIslandLab[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_island_lab/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmGroveCenter[] = INCGFX_U32("data/tilesets/secondary/tm_grove_center/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmGroveCenter[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_center/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmGroveMart[] = INCGFX_U32("data/tilesets/secondary/tm_grove_mart/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmGroveMart[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_mart/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmGroveGym[] = INCGFX_U32("data/tilesets/secondary/tm_grove_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmGroveGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_grove_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightCellar[] = INCGFX_U32("data/tilesets/secondary/tm_light_cellar/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightCellar[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_cellar/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightHall[] = INCGFX_U32("data/tilesets/secondary/tm_light_hall/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightHome[] = INCGFX_U32("data/tilesets/secondary/tm_light_home/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightHome[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_home/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightLenses[] = INCGFX_U32("data/tilesets/secondary/tm_light_lenses/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightLenses[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lenses/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightLamp[] = INCGFX_U32("data/tilesets/secondary/tm_light_lamp/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightLamp[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightLampDay[] = INCGFX_U32("data/tilesets/secondary/tm_light_lamp_day/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightLampDay[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_lamp_day/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightEngine[] = INCGFX_U32("data/tilesets/secondary/tm_light_engine/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightEngine[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_engine/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightOil[] = INCGFX_U32("data/tilesets/secondary/tm_light_oil/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightOil[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_oil/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmLightSignal[] = INCGFX_U32("data/tilesets/secondary/tm_light_signal/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmLightSignal[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_light_signal/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmPalmeraBeach[] = INCGFX_U32("data/tilesets/secondary/tm_palmera_beach/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmPalmeraBeach[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera_beach/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmPalmera[] = INCGFX_U32("data/tilesets/secondary/tm_palmera/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmPalmera[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palmera/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmPalmHut1[] = INCGFX_U32("data/tilesets/secondary/tm_palm_hut1/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmPalmHut1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut1/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmPalmHut2[] = INCGFX_U32("data/tilesets/secondary/tm_palm_hut2/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmPalmHut2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut2/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmPalmHut3[] = INCGFX_U32("data/tilesets/secondary/tm_palm_hut3/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmPalmHut3[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_palm_hut3/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GenericBuilding[] = INCGFX_U32("data/tilesets/secondary/generic_building/tiles.png", ".4bpp.fastSmol", "-num_tiles 509 -Wnum_tiles");

const u16 gTilesetPalettes_GenericBuilding[][16] =
{
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_UnionRoom[][16] =
{
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UnionRoom[] = INCGFX_U32("data/tilesets/secondary/union_room/tiles.png", ".4bpp.fastSmol");

#else

// Shared by SilphCo
// Shared by SilphCo
#endif // IS_FRLG

const u32 gTilesetTiles_TmFrost[] = INCGFX_U32("data/tilesets/primary/tm_frost/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrost[][16] =
{
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/tm_frost/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrosthorn[] = INCGFX_U32("data/tilesets/secondary/tm_frosthorn/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrosthorn[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frosthorn/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFirnheim[] = INCGFX_U32("data/tilesets/secondary/tm_firnheim/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFirnheim[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_firnheim/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrostHall[] = INCGFX_U32("data/tilesets/secondary/tm_frost_hall/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrostHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrostGym[] = INCGFX_U32("data/tilesets/secondary/tm_frost_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrostGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrostChalet1[] = INCGFX_U32("data/tilesets/secondary/tm_frost_chalet1/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrostChalet1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet1/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrostChalet2[] = INCGFX_U32("data/tilesets/secondary/tm_frost_chalet2/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrostChalet2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_chalet2/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TmFrostBath[] = INCGFX_U32("data/tilesets/secondary/tm_frost_bath/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TmFrostBath[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tm_frost_bath/palettes/15.pal", ".gbapal"),
};
