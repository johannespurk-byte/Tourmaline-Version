const struct Decoration gDecorations[] =
{
    [DECOR_NONE] =
    {
        .id = DECOR_NONE,
        .name = COMPOUND_STRING("{TM_DE}SMALL DESK$KLEINER TISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DESK,
        .price = 0,
        .description = COMPOUND_STRING("{TM_DE}A small desk built\nfor one.$Ein kleiner Tisch\nfür eine Person."),
        .tiles = DecorGfx_SMALL_DESK,
        .icon = {gItemIcon_QuestionMark, gItemIconPalette_QuestionMark},
    },

    [DECOR_SMALL_DESK] =
    {
        .id = DECOR_SMALL_DESK,
        .name = COMPOUND_STRING("{TM_DE}SMALL DESK$KLEINER TISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DESK,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A small desk built\nfor one.$Ein kleiner Tisch\nfür eine Person."),
        .tiles = DecorGfx_SMALL_DESK,
        .icon = {NULL, NULL},
    },

    [DECOR_POKEMON_DESK] =
    {
        .id = DECOR_POKEMON_DESK,
        .name = COMPOUND_STRING("{TM_DE}POKéMON DESK$POKéMON-TISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DESK,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A small desk built in\nthe shape of a POKé\nBALL.$Ein kleiner Tisch in\nder Form eines\nPOKéBALLS."),
        .tiles = DecorGfx_POKEMON_DESK,
        .icon = {NULL, NULL},
    },

    [DECOR_HEAVY_DESK] =
    {
        .id = DECOR_HEAVY_DESK,
        .name = COMPOUND_STRING("{TM_DE}HEAVY DESK$EISENTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x2,
        .category = DECORCAT_DESK,
        .price = 6000,
        .description = COMPOUND_STRING("{TM_DE}A large desk made\nof steel. Put some\ndecorations on it.$Ein großer Tisch aus\nStahl. Stell etwas\nDeko darauf."),
        .tiles = DecorGfx_HEAVY_DESK,
        .icon = {gDecorIcon_HeavyDesk, gDecorIconPalette_HeavyDesk},
    },

    [DECOR_RAGGED_DESK] =
    {
        .id = DECOR_RAGGED_DESK,
        .name = COMPOUND_STRING("{TM_DE}RAGGED DESK$HOLZTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x2,
        .category = DECORCAT_DESK,
        .price = 6000,
        .description = COMPOUND_STRING("{TM_DE}A large desk made\nof wood. Put some\ndecorations on it.$Ein großer Tisch aus\nHolz. Stell etwas\nDeko darauf."),
        .tiles = DecorGfx_RAGGED_DESK,
        .icon = {gDecorIcon_RaggedDesk, gDecorIconPalette_RaggedDesk},
    },

    [DECOR_COMFORT_DESK] =
    {
        .id = DECOR_COMFORT_DESK,
        .name = COMPOUND_STRING("{TM_DE}COMFORT DESK$BLÄTTERTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x2,
        .category = DECORCAT_DESK,
        .price = 6000,
        .description = COMPOUND_STRING("{TM_DE}A large desk made\nof leaves. Put some\ndecorations on it.$Ein großer Tisch aus\nBlättern. Stell etwas\nDeko darauf."),
        .tiles = DecorGfx_COMFORT_DESK,
        .icon = {gDecorIcon_ComfortDesk, gDecorIconPalette_ComfortDesk},
    },

    [DECOR_PRETTY_DESK] =
    {
        .id = DECOR_PRETTY_DESK,
        .name = COMPOUND_STRING("{TM_DE}PRETTY DESK$GLASTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_DESK,
        .price = 9000,
        .description = COMPOUND_STRING("{TM_DE}A huge desk made\nof glass. Holds lots\nof decorations.$Ein riesiger Tisch\naus Glas. Bietet viel\nPlatz für Deko."),
        .tiles = DecorGfx_PRETTY_DESK,
        .icon = {gDecorIcon_PrettyDesk, gDecorIconPalette_PrettyDesk},
    },

    [DECOR_BRICK_DESK] =
    {
        .id = DECOR_BRICK_DESK,
        .name = COMPOUND_STRING("{TM_DE}BRICK DESK$ZIEGELTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_DESK,
        .price = 9000,
        .description = COMPOUND_STRING("{TM_DE}A huge desk made\nof brick. Holds lots\nof decorations.$Ein riesiger Tisch\naus Ziegeln. Bietet\nviel Platz für Deko."),
        .tiles = DecorGfx_BRICK_DESK,
        .icon = {gDecorIcon_BrickDesk, gDecorIconPalette_BrickDesk},
    },

    [DECOR_CAMP_DESK] =
    {
        .id = DECOR_CAMP_DESK,
        .name = COMPOUND_STRING("{TM_DE}CAMP DESK$CAMPINGTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_DESK,
        .price = 9000,
        .description = COMPOUND_STRING("{TM_DE}A huge desk made\nof logs. Put lots of\ndecorations on it.$Ein riesiger Tisch\naus Stämmen. Viel\nPlatz für Deko."),
        .tiles = DecorGfx_CAMP_DESK,
        .icon = {gDecorIcon_CampDesk, gDecorIconPalette_CampDesk},
    },

    [DECOR_HARD_DESK] =
    {
        .id = DECOR_HARD_DESK,
        .name = COMPOUND_STRING("{TM_DE}HARD DESK$FELSTISCH"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_DESK,
        .price = 9000,
        .description = COMPOUND_STRING("{TM_DE}A huge desk made\nof rocks. Holds\nmany decorations.$Ein riesiger Tisch\naus Fels. Bietet viel\nPlatz für Deko."),
        .tiles = DecorGfx_HARD_DESK,
        .icon = {gDecorIcon_HardDesk, gDecorIconPalette_HardDesk},
    },

    [DECOR_SMALL_CHAIR] =
    {
        .id = DECOR_SMALL_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}SMALL CHAIR$KLEINER STUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nfor one.$Ein kleiner Stuhl\nfür eine Person."),
        .tiles = DecorGfx_SMALL_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_POKEMON_CHAIR] =
    {
        .id = DECOR_POKEMON_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}POKéMON CHAIR$POKéMON-STUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair built\nin the shape of a\nPOKé BALL.$Ein kleiner Stuhl in\nder Form eines\nPOKéBALLS."),
        .tiles = DecorGfx_POKEMON_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_HEAVY_CHAIR] =
    {
        .id = DECOR_HEAVY_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}HEAVY CHAIR$EISENSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof steel.$Ein kleiner Stuhl\naus Stahl."),
        .tiles = DecorGfx_HEAVY_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_PRETTY_CHAIR] =
    {
        .id = DECOR_PRETTY_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}PRETTY CHAIR$GLASSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof glass.$Ein kleiner Stuhl\naus Glas."),
        .tiles = DecorGfx_PRETTY_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_COMFORT_CHAIR] =
    {
        .id = DECOR_COMFORT_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}COMFORT CHAIR$BLÄTTERSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof leaves.$Ein kleiner Stuhl\naus Blättern."),
        .tiles = DecorGfx_COMFORT_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_RAGGED_CHAIR] =
    {
        .id = DECOR_RAGGED_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}RAGGED CHAIR$HOLZSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof wood.$Ein kleiner Stuhl\naus Holz."),
        .tiles = DecorGfx_RAGGED_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_BRICK_CHAIR] =
    {
        .id = DECOR_BRICK_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}BRICK CHAIR$ZIEGELSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof brick.$Ein kleiner Stuhl\naus Ziegeln."),
        .tiles = DecorGfx_BRICK_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_CAMP_CHAIR] =
    {
        .id = DECOR_CAMP_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}CAMP CHAIR$CAMPINGSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof logs.$Ein kleiner Stuhl\naus Stämmen."),
        .tiles = DecorGfx_CAMP_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_HARD_CHAIR] =
    {
        .id = DECOR_HARD_CHAIR,
        .name = COMPOUND_STRING("{TM_DE}HARD CHAIR$FELSSTUHL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CHAIR,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A small chair made\nof rock.$Ein kleiner Stuhl\naus Fels."),
        .tiles = DecorGfx_HARD_CHAIR,
        .icon = {NULL, NULL},
    },

    [DECOR_RED_PLANT] =
    {
        .id = DECOR_RED_PLANT,
        .name = COMPOUND_STRING("{TM_DE}RED PLANT$ROTE PFLANZE"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_PLANT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A vivid red potted\nplant.$Eine leuchtend rote\nTopfpflanze."),
        .tiles = DecorGfx_RED_PLANT,
        .icon = {gDecorIcon_RedPlant, gDecorIconPalette_RedPlant},
    },

    [DECOR_TROPICAL_PLANT] =
    {
        .id = DECOR_TROPICAL_PLANT,
        .name = COMPOUND_STRING("{TM_DE}TROPICAL PLANT$TROPENPFLANZE"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_PLANT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A flowering tropical\nplant in a pot.$Eine blühende\nTropenpflanze im\nTopf."),
        .tiles = DecorGfx_TROPICAL_PLANT,
        .icon = {gDecorIcon_TropicalPlant, gDecorIconPalette_TropicalPlant},
    },

    [DECOR_PRETTY_FLOWERS] =
    {
        .id = DECOR_PRETTY_FLOWERS,
        .name = COMPOUND_STRING("{TM_DE}PRETTY FLOWERS$HÜBSCHE BLUMEN"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_PLANT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A pot of cute\nflowers.$Ein Topf mit\nniedlichen Blumen."),
        .tiles = DecorGfx_PRETTY_FLOWERS,
        .icon = {gDecorIcon_PrettyFlowers, gDecorIconPalette_PrettyFlowers},
    },

    [DECOR_COLORFUL_PLANT] =
    {
        .id = DECOR_COLORFUL_PLANT,
        .name = COMPOUND_STRING("{TM_DE}COLORFUL PLANT$BUNTE PFLANZE"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_2x2,
        .category = DECORCAT_PLANT,
        .price = 5000,
        .description = COMPOUND_STRING("{TM_DE}A large pot with\nmany colorful\nflowers.$Ein großer Topf mit\nvielen bunten\nBlumen."),
        .tiles = DecorGfx_COLORFUL_PLANT,
        .icon = {gDecorIcon_ColorfulPlant, gDecorIconPalette_ColorfulPlant},
    },

    [DECOR_BIG_PLANT] =
    {
        .id = DECOR_BIG_PLANT,
        .name = COMPOUND_STRING("{TM_DE}BIG PLANT$GROSSE PFLANZE"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_2x2,
        .category = DECORCAT_PLANT,
        .price = 5000,
        .description = COMPOUND_STRING("{TM_DE}A large, umbrella-\nshaped plant in a\nbig pot.$Eine große Pflanze\nwie ein Schirm in\neinem großen Topf."),
        .tiles = DecorGfx_BIG_PLANT,
        .icon = {gDecorIcon_BigPlant, gDecorIconPalette_BigPlant},
    },

    [DECOR_GORGEOUS_PLANT] =
    {
        .id = DECOR_GORGEOUS_PLANT,
        .name = COMPOUND_STRING("{TM_DE}GORGEOUS PLANT$PRACHTPFLANZE"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_2x2,
        .category = DECORCAT_PLANT,
        .price = 5000,
        .description = COMPOUND_STRING("{TM_DE}A large, impressive\nplant in a big pot.$Eine prächtige,\ngroße Pflanze in\neinem großen Topf."),
        .tiles = DecorGfx_GORGEOUS_PLANT,
        .icon = {gDecorIcon_GorgeousPlant, gDecorIconPalette_GorgeousPlant},
    },

    [DECOR_RED_BRICK] =
    {
        .id = DECOR_RED_BRICK,
        .name = COMPOUND_STRING("{TM_DE}RED BRICK$ROTER ZIEGEL"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A red-colored brick.\nDecorations can be\nplaced on top.$Ein roter Ziegel.\nDarauf kann man\nDeko stellen."),
        .tiles = DecorGfx_RED_BRICK,
        .icon = {gDecorIcon_RedBrick, gDecorIconPalette_RedBrick},
    },

    [DECOR_YELLOW_BRICK] =
    {
        .id = DECOR_YELLOW_BRICK,
        .name = COMPOUND_STRING("{TM_DE}YELLOW BRICK$GELBER ZIEGEL"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A yellow-colored\nbrick. Put some\ndecorations on top.$Ein gelber Ziegel.\nDarauf kann man\nDeko stellen."),
        .tiles = DecorGfx_YELLOW_BRICK,
        .icon = {gDecorIcon_YellowBrick, gDecorIconPalette_YellowBrick},
    },

    [DECOR_BLUE_BRICK] =
    {
        .id = DECOR_BLUE_BRICK,
        .name = COMPOUND_STRING("{TM_DE}BLUE BRICK$BLAUER ZIEGEL"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A blue-colored\nbrick. Put some\ndecorations on top.$Ein blauer Ziegel.\nDarauf kann man\nDeko stellen."),
        .tiles = DecorGfx_BLUE_BRICK,
        .icon = {gDecorIcon_BlueBrick, gDecorIconPalette_BlueBrick},
    },

    [DECOR_RED_BALLOON] =
    {
        .id = DECOR_RED_BALLOON,
        .name = COMPOUND_STRING("{TM_DE}RED BALLOON$ROTER BALLON"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A red balloon filled\nwith water. Bursts\nif stepped on.$Roter Wasserballon.\nPlatzt, wenn man\ndarauftritt."),
        .tiles = DecorGfx_RED_BALLOON,
        .icon = {NULL, NULL},
    },

    [DECOR_BLUE_BALLOON] =
    {
        .id = DECOR_BLUE_BALLOON,
        .name = COMPOUND_STRING("{TM_DE}BLUE BALLOON$BLAUER BALLON"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A blue balloon filled\nwith water. Bursts\nif stepped on.$Blauer Wasserballon.\nPlatzt, wenn man\ndarauftritt."),
        .tiles = DecorGfx_BLUE_BALLOON,
        .icon = {NULL, NULL},
    },

    [DECOR_YELLOW_BALLOON] =
    {
        .id = DECOR_YELLOW_BALLOON,
        .name = COMPOUND_STRING("{TM_DE}YELLOW BALLOON$GELBER BALLON"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A yellow balloon\nfilled with water.\nPops if stepped on.$Gelber Wasserballon.\nPlatzt, wenn man\ndarauftritt."),
        .tiles = DecorGfx_YELLOW_BALLOON,
        .icon = {NULL, NULL},
    },

    [DECOR_RED_TENT] =
    {
        .id = DECOR_RED_TENT,
        .name = COMPOUND_STRING("{TM_DE}RED TENT$ROTES ZELT"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_ORNAMENT,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large red tent.\nYou can hide inside\nit.$Ein großes, rotes\nZelt. Man kann sich\ndarin verstecken."),
        .tiles = DecorGfx_RED_TENT,
        .icon = {gDecorIcon_RedTent, gDecorIconPalette_RedTent},
    },

    [DECOR_BLUE_TENT] =
    {
        .id = DECOR_BLUE_TENT,
        .name = COMPOUND_STRING("{TM_DE}BLUE TENT$BLAUES ZELT"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_ORNAMENT,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large blue tent.\nYou can hide inside\nit.$Ein großes, blaues\nZelt. Man kann sich\ndarin verstecken."),
        .tiles = DecorGfx_BLUE_TENT,
        .icon = {gDecorIcon_BlueTent, gDecorIconPalette_BlueTent},
    },

    [DECOR_SOLID_BOARD] =
    {
        .id = DECOR_SOLID_BOARD,
        .name = COMPOUND_STRING("{TM_DE}SOLID BOARD$FESTES BRETT"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}Place over a hole to\ncross to the other\nside.$Über ein Loch legen,\num auf die andere\nSeite zu kommen."),
        .tiles = DecorGfx_SOLID_BOARD,
        .icon = {gDecorIcon_SolidBoard, gDecorIconPalette_SolidBoard},
    },

    [DECOR_SLIDE] =
    {
        .id = DECOR_SLIDE,
        .name = COMPOUND_STRING("{TM_DE}SLIDE$RUTSCHE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_2x4,
        .category = DECORCAT_ORNAMENT,
        .price = 8000,
        .description = COMPOUND_STRING("{TM_DE}Use to slide down\nfrom the platform.$Damit rutscht man\nvon der Plattform."),
        .tiles = DecorGfx_SLIDE,
        .icon = {gDecorIcon_Slide, gDecorIconPalette_Slide},
    },

    [DECOR_FENCE_LENGTH] =
    {
        .id = DECOR_FENCE_LENGTH,
        .name = COMPOUND_STRING("{TM_DE}FENCE LENGTH$ZAUN LÄNGS"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A small fence that\nblocks passage.$Ein kleiner Zaun,\nder den Weg\nversperrt."),
        .tiles = DecorGfx_FENCE_LENGTH,
        .icon = {NULL, NULL},
    },

    [DECOR_FENCE_WIDTH] =
    {
        .id = DECOR_FENCE_WIDTH,
        .name = COMPOUND_STRING("{TM_DE}FENCE WIDTH$ZAUN QUER"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A small fence that\nblocks passage.$Ein kleiner Zaun,\nder den Weg\nversperrt."),
        .tiles = DecorGfx_FENCE_WIDTH,
        .icon = {NULL, NULL},
    },

    [DECOR_TIRE] =
    {
        .id = DECOR_TIRE,
        .name = COMPOUND_STRING("{TM_DE}TIRE$REIFEN"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_2x2,
        .category = DECORCAT_ORNAMENT,
        .price = 800,
        .description = COMPOUND_STRING("{TM_DE}An old large tire.\nDecorations can be\nplaced on top.$Ein alter, großer\nReifen. Darauf kann\nman Deko stellen."),
        .tiles = DecorGfx_TIRE,
        .icon = {gDecorIcon_Tire, gDecorIconPalette_Tire},
    },

    [DECOR_STAND] =
    {
        .id = DECOR_STAND,
        .name = COMPOUND_STRING("{TM_DE}STAND$PODEST"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_4x2,
        .category = DECORCAT_ORNAMENT,
        .price = 7000,
        .description = COMPOUND_STRING("{TM_DE}A large pedestal\nwith steps.$Ein großer Sockel\nmit Stufen."),
        .tiles = DecorGfx_STAND,
        .icon = {gDecorIcon_Stand, gDecorIconPalette_Stand},
    },

    [DECOR_MUD_BALL] =
    {
        .id = DECOR_MUD_BALL,
        .name = COMPOUND_STRING("{TM_DE}MUD BALL$SCHLAMMBALL"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 200,
        .description = COMPOUND_STRING("{TM_DE}A large ball of mud.\nCrumbles if stepped\non.$Ein großer Ball aus\nSchlamm. Zerfällt,\nwenn man drauftritt."),
        .tiles = DecorGfx_MUD_BALL,
        .icon = {NULL, NULL},
    },

    [DECOR_BREAKABLE_DOOR] =
    {
        .id = DECOR_BREAKABLE_DOOR,
        .name = COMPOUND_STRING("{TM_DE}BREAKABLE DOOR$BRÖSELTÜR"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A weird door that\npeople can walk\nright through.$Eine seltsame Tür,\ndurch die man\nhindurchgehen kann."),
        .tiles = DecorGfx_BREAKABLE_DOOR,
        .icon = {gDecorIcon_BreakableDoor, gDecorIconPalette_BreakableDoor},
    },

    [DECOR_SAND_ORNAMENT] =
    {
        .id = DECOR_SAND_ORNAMENT,
        .name = COMPOUND_STRING("{TM_DE}SAND ORNAMENT$SANDFIGUR"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}An ornament made\nof sand. Crumbles if\ntouched.$Eine Figur aus Sand.\nZerfällt bei\nBerührung."),
        .tiles = DecorGfx_SAND_ORNAMENT,
        .icon = {gDecorIcon_SandOrnament, gDecorIconPalette_SandOrnament},
    },

    [DECOR_SILVER_SHIELD] =
    {
        .id = DECOR_SILVER_SHIELD,
        .name = COMPOUND_STRING("{TM_DE}SILVER SHIELD$SILBERSCHILD"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 0,
        .description = COMPOUND_STRING("{TM_DE}Awarded for 50\nstraight wins at\nthe BATTLE TOWER.$Für 50 Siege in\nFolge im\nDUELLTURM."),
        .tiles = DecorGfx_SILVER_SHIELD,
        .icon = {NULL, NULL},
    },

    [DECOR_GOLD_SHIELD] =
    {
        .id = DECOR_GOLD_SHIELD,
        .name = COMPOUND_STRING("{TM_DE}GOLD SHIELD$GOLDSCHILD"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 0,
        .description = COMPOUND_STRING("{TM_DE}Awarded for 100\nstraight wins at\nthe BATTLE TOWER.$Für 100 Siege in\nFolge im\nDUELLTURM."),
        .tiles = DecorGfx_GOLD_SHIELD,
        .icon = {NULL, NULL},
    },

    [DECOR_GLASS_ORNAMENT] =
    {
        .id = DECOR_GLASS_ORNAMENT,
        .name = COMPOUND_STRING("{TM_DE}GLASS ORNAMENT$GLASFIGUR"),
        .permission = DECORPERM_BEHIND_FLOOR,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_ORNAMENT,
        .price = 0,
        .description = COMPOUND_STRING("{TM_DE}A glass replica of\na famous sculpture\nat the ART MUSEUM.$Glaskopie einer\nberühmten Skulptur\nim KUNSTMUSEUM."),
        .tiles = DecorGfx_GLASS_ORNAMENT,
        .icon = {gDecorIcon_GlassOrnament, gDecorIconPalette_GlassOrnament},
    },

    [DECOR_TV] =
    {
        .id = DECOR_TV,
        .name = COMPOUND_STRING("TV"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A small, gray-\ncolored toy TV.$Ein kleiner, grauer\nSpielzeugfernseher."),
        .tiles = DecorGfx_TV,
        .icon = {NULL, NULL},
    },

    [DECOR_ROUND_TV] =
    {
        .id = DECOR_ROUND_TV,
        .name = COMPOUND_STRING("{TM_DE}ROUND TV$RUNDES TV"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A toy TV modeled\nin the image of a\nSEEDOT.$Spielzeugfernseher\nim Aussehen eines\nSAMURZEL."),
        .tiles = DecorGfx_ROUND_TV,
        .icon = {NULL, NULL},
    },

    [DECOR_CUTE_TV] =
    {
        .id = DECOR_CUTE_TV,
        .name = COMPOUND_STRING("{TM_DE}CUTE TV$NIEDLICHES TV"),
        .permission = DECORPERM_SOLID_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_ORNAMENT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A toy TV modeled\nin the image of a\nSKITTY.$Spielzeugfernseher\nim Aussehen eines\nENECO."),
        .tiles = DecorGfx_CUTE_TV,
        .icon = {NULL, NULL},
    },

    [DECOR_GLITTER_MAT] =
    {
        .id = DECOR_GLITTER_MAT,
        .name = COMPOUND_STRING("{TM_DE}GLITTER MAT$GLITZERMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}An odd mat that\nglitters if stepped\non.$Glitzert, wenn man\ndarauftritt."),
        .tiles = DecorGfx_GLITTER_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_JUMP_MAT] =
    {
        .id = DECOR_JUMP_MAT,
        .name = COMPOUND_STRING("{TM_DE}JUMP MAT$SPRUNGMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A trick mat that\njumps when it is\nstepped on.$Springt, wenn man\ndarauftritt."),
        .tiles = DecorGfx_JUMP_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_SPIN_MAT] =
    {
        .id = DECOR_SPIN_MAT,
        .name = COMPOUND_STRING("{TM_DE}SPIN MAT$DREHMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A trick mat that\nspins around when\nstepped on.$Dreht sich, wenn man\ndarauftritt."),
        .tiles = DecorGfx_SPIN_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_C_LOW_NOTE_MAT] =
    {
        .id = DECOR_C_LOW_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}C Low NOTE MAT$MATTE TIEFES C"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\na low C note when\nstepped on.$Spielt ein tiefes C,\nwenn man\ndarauftritt."),
        .tiles = DecorGfx_C_LOW_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_D_NOTE_MAT] =
    {
        .id = DECOR_D_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}D NOTE MAT$MATTE NOTE D"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\na D note when\nstepped on.$Spielt ein D, wenn\nman darauftritt."),
        .tiles = DecorGfx_D_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_E_NOTE_MAT] =
    {
        .id = DECOR_E_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}E NOTE MAT$MATTE NOTE E"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\nan E note when\nstepped on.$Spielt ein E, wenn\nman darauftritt."),
        .tiles = DecorGfx_E_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_F_NOTE_MAT] =
    {
        .id = DECOR_F_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}F NOTE MAT$MATTE NOTE F"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\nan F note when\nstepped on.$Spielt ein F, wenn\nman darauftritt."),
        .tiles = DecorGfx_F_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_G_NOTE_MAT] =
    {
        .id = DECOR_G_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}G NOTE MAT$MATTE NOTE G"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\na G note when\nstepped on.$Spielt ein G, wenn\nman darauftritt."),
        .tiles = DecorGfx_G_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_A_NOTE_MAT] =
    {
        .id = DECOR_A_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}A NOTE MAT$MATTE NOTE A"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\nan A note when\nstepped on.$Spielt ein A, wenn\nman darauftritt."),
        .tiles = DecorGfx_A_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_B_NOTE_MAT] =
    {
        .id = DECOR_B_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}B NOTE MAT$MATTE NOTE H"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\na B note when\nstepped on.$Spielt ein H, wenn\nman darauftritt."),
        .tiles = DecorGfx_B_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_C_HIGH_NOTE_MAT] =
    {
        .id = DECOR_C_HIGH_NOTE_MAT,
        .name = COMPOUND_STRING("{TM_DE}C High NOTE MAT$MATTE HOHES C"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_MAT,
        .price = 500,
        .description = COMPOUND_STRING("{TM_DE}A mat that plays\na high C note when\nstepped on.$Spielt ein hohes C,\nwenn man\ndarauftritt."),
        .tiles = DecorGfx_C_HIGH_NOTE_MAT,
        .icon = {NULL, NULL},
    },

    [DECOR_SURF_MAT] =
    {
        .id = DECOR_SURF_MAT,
        .name = COMPOUND_STRING("{TM_DE}SURF MAT$SURFERMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\na SURF image.\nPut items on top.$Matte mit einem\nSURFER-Bild. Leg\netwas darauf."),
        .tiles = DecorGfx_SURF_MAT,
        .icon = {gDecorIcon_SurfMat, gDecorIconPalette_SurfMat},
    },

    [DECOR_THUNDER_MAT] =
    {
        .id = DECOR_THUNDER_MAT,
        .name = COMPOUND_STRING("{TM_DE}THUNDER MAT$DONNERMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\na THUNDER image.\nPut items on top.$Matte mit einem\nDONNER-Bild. Leg\netwas darauf."),
        .tiles = DecorGfx_THUNDER_MAT,
        .icon = {gDecorIcon_ThunderMat, gDecorIconPalette_ThunderMat},
    },

    [DECOR_FIRE_BLAST_MAT] =
    {
        .id = DECOR_FIRE_BLAST_MAT,
        .name = COMPOUND_STRING("{TM_DE}FIRE BLAST MAT$FEUERSTURMMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\na FIRE BLAST image.\nPut items on top.$Matte mit einem\nFEUERSTURM-Bild.\nLeg etwas darauf."),
        .tiles = DecorGfx_FIRE_BLAST_MAT,
        .icon = {gDecorIcon_FireBlastMat, gDecorIconPalette_FireBlastMat},
    },

    [DECOR_POWDER_SNOW_MAT] =
    {
        .id = DECOR_POWDER_SNOW_MAT,
        .name = COMPOUND_STRING("{TM_DE}POWDER SNOW MAT$SCHNEEMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat with a POWDER\nSNOW image design.\nPut items on top.$Matte mit einem\nPULVERSCHNEE-Bild.\nLeg etwas darauf."),
        .tiles = DecorGfx_POWDER_SNOW_MAT,
        .icon = {gDecorIcon_PowderSnowMat, gDecorIconPalette_PowderSnowMat},
    },

    [DECOR_ATTRACT_MAT] =
    {
        .id = DECOR_ATTRACT_MAT,
        .name = COMPOUND_STRING("{TM_DE}ATTRACT MAT$HERZMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\nan ATTRACT image.\nPut items on top.$Matte mit einem\nANZIEHUNG-Bild. Leg\netwas darauf."),
        .tiles = DecorGfx_ATTRACT_MAT,
        .icon = {gDecorIcon_AttractMat, gDecorIconPalette_AttractMat},
    },

    [DECOR_FISSURE_MAT] =
    {
        .id = DECOR_FISSURE_MAT,
        .name = COMPOUND_STRING("{TM_DE}FISSURE MAT$ERDSPALTMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\na FISSURE image.\nPut items on top.$Matte mit einem\nGEOFISSUR-Bild. Leg\netwas darauf."),
        .tiles = DecorGfx_FISSURE_MAT,
        .icon = {gDecorIcon_FissureMat, gDecorIconPalette_FissureMat},
    },

    [DECOR_SPIKES_MAT] =
    {
        .id = DECOR_SPIKES_MAT,
        .name = COMPOUND_STRING("{TM_DE}SPIKES MAT$STACHLERMATTE"),
        .permission = DECORPERM_PASS_FLOOR,
        .shape = DECORSHAPE_3x3,
        .category = DECORCAT_MAT,
        .price = 4000,
        .description = COMPOUND_STRING("{TM_DE}A mat designed with\na SPIKES image.\nPut items on top.$Matte mit einem\nSTACHLER-Bild. Leg\netwas darauf."),
        .tiles = DecorGfx_SPIKES_MAT,
        .icon = {gDecorIcon_SpikesMat, gDecorIconPalette_SpikesMat},
    },

    [DECOR_BALL_POSTER] =
    {
        .id = DECOR_BALL_POSTER,
        .name = COMPOUND_STRING("{TM_DE}BALL POSTER$BALLPOSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_POSTER,
        .price = 1000,
        .description = COMPOUND_STRING("{TM_DE}A small poster\nprinted with POKé\nBALLS.$Ein kleines Poster\nmit POKéBÄLLEN."),
        .tiles = DecorGfx_BALL_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_GREEN_POSTER] =
    {
        .id = DECOR_GREEN_POSTER,
        .name = COMPOUND_STRING("{TM_DE}GREEN POSTER$GRÜNES POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_POSTER,
        .price = 1000,
        .description = COMPOUND_STRING("{TM_DE}A small poster with\na TREECKO print.$Ein kleines Poster\nmit GECKARBOR."),
        .tiles = DecorGfx_GREEN_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_RED_POSTER] =
    {
        .id = DECOR_RED_POSTER,
        .name = COMPOUND_STRING("{TM_DE}RED POSTER$ROTES POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_POSTER,
        .price = 1000,
        .description = COMPOUND_STRING("{TM_DE}A small poster with\na TORCHIC print.$Ein kleines Poster\nmit FLEMMLI."),
        .tiles = DecorGfx_RED_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_BLUE_POSTER] =
    {
        .id = DECOR_BLUE_POSTER,
        .name = COMPOUND_STRING("{TM_DE}BLUE POSTER$BLAUES POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_POSTER,
        .price = 1000,
        .description = COMPOUND_STRING("{TM_DE}A small poster with\na MUDKIP print.$Ein kleines Poster\nmit HYDROPI."),
        .tiles = DecorGfx_BLUE_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_CUTE_POSTER] =
    {
        .id = DECOR_CUTE_POSTER,
        .name = COMPOUND_STRING("{TM_DE}CUTE POSTER$SÜSSES POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_POSTER,
        .price = 1000,
        .description = COMPOUND_STRING("{TM_DE}A small poster with\nan AZURILL print.$Ein kleines Poster\nmit AZURILL."),
        .tiles = DecorGfx_CUTE_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_PIKA_POSTER] =
    {
        .id = DECOR_PIKA_POSTER,
        .name = COMPOUND_STRING("{TM_DE}PIKA POSTER$PIKA-POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_2x1,
        .category = DECORCAT_POSTER,
        .price = 1500,
        .description = COMPOUND_STRING("{TM_DE}A large poster with\na PIKACHU and\nPICHU print.$Ein großes Poster\nmit PIKACHU und\nPICHU."),
        .tiles = DecorGfx_PIKA_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_LONG_POSTER] =
    {
        .id = DECOR_LONG_POSTER,
        .name = COMPOUND_STRING("{TM_DE}LONG POSTER$LANGES POSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_2x1,
        .category = DECORCAT_POSTER,
        .price = 1500,
        .description = COMPOUND_STRING("{TM_DE}A large poster with\na SEVIPER print.$Ein großes Poster\nmit VIPITIS."),
        .tiles = DecorGfx_LONG_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_SEA_POSTER] =
    {
        .id = DECOR_SEA_POSTER,
        .name = COMPOUND_STRING("{TM_DE}SEA POSTER$MEERESPOSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_2x1,
        .category = DECORCAT_POSTER,
        .price = 1500,
        .description = COMPOUND_STRING("{TM_DE}A large poster with\na RELICANTH print.$Ein großes Poster\nmit RELICANTH."),
        .tiles = DecorGfx_SEA_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_SKY_POSTER] =
    {
        .id = DECOR_SKY_POSTER,
        .name = COMPOUND_STRING("{TM_DE}SKY POSTER$HIMMELSPOSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_2x1,
        .category = DECORCAT_POSTER,
        .price = 1500,
        .description = COMPOUND_STRING("{TM_DE}A large poster with\na WINGULL print.$Ein großes Poster\nmit WINGULL."),
        .tiles = DecorGfx_SKY_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_KISS_POSTER] =
    {
        .id = DECOR_KISS_POSTER,
        .name = COMPOUND_STRING("{TM_DE}KISS POSTER$KUSSPOSTER"),
        .permission = DECORPERM_NA_WALL,
        .shape = DECORSHAPE_2x1,
        .category = DECORCAT_POSTER,
        .price = 1500,
        .description = COMPOUND_STRING("{TM_DE}A large poster with\na SMOOCHUM print.$Ein großes Poster\nmit KUSSILLA."),
        .tiles = DecorGfx_KISS_POSTER,
        .icon = {NULL, NULL},
    },

    [DECOR_PICHU_DOLL] =
    {
        .id = DECOR_PICHU_DOLL,
        .name = COMPOUND_STRING("{TM_DE}PICHU DOLL$PICHU-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A PICHU doll.\nPlace it on a mat\nor a desk.$Eine PICHU-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_PICHU_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_PIKACHU_DOLL] =
    {
        .id = DECOR_PIKACHU_DOLL,
        .name = COMPOUND_STRING("{TM_DE}PIKACHU DOLL$PIKACHU-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A PIKACHU doll.\nPlace it on a mat\nor a desk.$Eine PIKACHU-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_PIKACHU_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_MARILL_DOLL] =
    {
        .id = DECOR_MARILL_DOLL,
        .name = COMPOUND_STRING("{TM_DE}MARILL DOLL$MARILL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A MARILL doll.\nPlace it on a mat\nor a desk.$Eine MARILL-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_MARILL_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_TOGEPI_DOLL] =
    {
        .id = DECOR_TOGEPI_DOLL,
        .name = COMPOUND_STRING("{TM_DE}TOGEPI DOLL$TOGEPI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A TOGEPI doll.\nPlace it on a mat\nor a desk.$Eine TOGEPI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_TOGEPI_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_CYNDAQUIL_DOLL] =
    {
        .id = DECOR_CYNDAQUIL_DOLL,
        .name = COMPOUND_STRING("{TM_DE}CYNDAQUIL DOLL$FEURIGEL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A CYNDAQUIL doll.\nPlace it on a mat\nor a desk.$Eine FEURIGEL-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_CYNDAQUIL_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_CHIKORITA_DOLL] =
    {
        .id = DECOR_CHIKORITA_DOLL,
        .name = COMPOUND_STRING("{TM_DE}CHIKORITA DOLL$ENDIVIE-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A CHIKORITA doll.\nPlace it on a mat\nor a desk.$Eine ENDIVIE-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_CHIKORITA_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_TOTODILE_DOLL] =
    {
        .id = DECOR_TOTODILE_DOLL,
        .name = COMPOUND_STRING("{TM_DE}TOTODILE DOLL$KARNIMANI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A TOTODILE doll.\nPlace it on a mat\nor a desk.$Eine KARNIMANI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_TOTODILE_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_JIGGLYPUFF_DOLL] =
    {
        .id = DECOR_JIGGLYPUFF_DOLL,
        .name = COMPOUND_STRING("{TM_DE}JIGGLYPUFF DOLL$PUMMELUFF-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A JIGGLYPUFF doll.\nPlace it on a mat\nor a desk.$Eine PUMMELUFF-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_JIGGLYPUFF_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_MEOWTH_DOLL] =
    {
        .id = DECOR_MEOWTH_DOLL,
        .name = COMPOUND_STRING("{TM_DE}MEOWTH DOLL$MAUZI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A MEOWTH doll.\nPlace it on a mat\nor a desk.$Eine MAUZI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_MEOWTH_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_CLEFAIRY_DOLL] =
    {
        .id = DECOR_CLEFAIRY_DOLL,
        .name = COMPOUND_STRING("{TM_DE}CLEFAIRY DOLL$PIEPI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A CLEFAIRY doll.\nPlace it on a mat\nor a desk.$Eine PIEPI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_CLEFAIRY_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_DITTO_DOLL] =
    {
        .id = DECOR_DITTO_DOLL,
        .name = COMPOUND_STRING("{TM_DE}DITTO DOLL$DITTO-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A DITTO doll.\nPlace it on a mat\nor a desk.$Eine DITTO-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_DITTO_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_SMOOCHUM_DOLL] =
    {
        .id = DECOR_SMOOCHUM_DOLL,
        .name = COMPOUND_STRING("{TM_DE}SMOOCHUM DOLL$KUSSILLA-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A SMOOCHUM doll.\nPlace it on a mat\nor a desk.$Eine KUSSILLA-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SMOOCHUM_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_TREECKO_DOLL] =
    {
        .id = DECOR_TREECKO_DOLL,
        .name = COMPOUND_STRING("{TM_DE}TREECKO DOLL$GECKARBOR-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A TREECKO doll.\nPlace it on a mat\nor a desk.$Eine GECKARBOR-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_TREECKO_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_TORCHIC_DOLL] =
    {
        .id = DECOR_TORCHIC_DOLL,
        .name = COMPOUND_STRING("{TM_DE}TORCHIC DOLL$FLEMMLI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A TORCHIC doll.\nPlace it on a mat\nor a desk.$Eine FLEMMLI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_TORCHIC_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_MUDKIP_DOLL] =
    {
        .id = DECOR_MUDKIP_DOLL,
        .name = COMPOUND_STRING("{TM_DE}MUDKIP DOLL$HYDROPI-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A MUDKIP doll.\nPlace it on a mat\nor a desk.$Eine HYDROPI-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_MUDKIP_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_DUSKULL_DOLL] =
    {
        .id = DECOR_DUSKULL_DOLL,
        .name = COMPOUND_STRING("{TM_DE}DUSKULL DOLL$ZWIRRLICHT-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A DUSKULL doll.\nPlace it on a mat\nor a desk.$Eine ZWIRRLICHT-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_DUSKULL_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_WYNAUT_DOLL] =
    {
        .id = DECOR_WYNAUT_DOLL,
        .name = COMPOUND_STRING("{TM_DE}WYNAUT DOLL$ISSO-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A WYNAUT doll.\nPlace it on a mat\nor a desk.$Eine ISSO-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_WYNAUT_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_BALTOY_DOLL] =
    {
        .id = DECOR_BALTOY_DOLL,
        .name = COMPOUND_STRING("{TM_DE}BALTOY DOLL$PUPPANCE-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A BALTOY doll.\nPlace it on a mat\nor a desk.$Eine PUPPANCE-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_BALTOY_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_KECLEON_DOLL] =
    {
        .id = DECOR_KECLEON_DOLL,
        .name = COMPOUND_STRING("{TM_DE}KECLEON DOLL$KECLEON-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A KECLEON doll.\nPlace it on a mat\nor a desk.$Eine KECLEON-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_KECLEON_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_AZURILL_DOLL] =
    {
        .id = DECOR_AZURILL_DOLL,
        .name = COMPOUND_STRING("{TM_DE}AZURILL DOLL$AZURILL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}An AZURILL doll.\nPlace it on a mat\nor a desk.$Eine AZURILL-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_AZURILL_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_SKITTY_DOLL] =
    {
        .id = DECOR_SKITTY_DOLL,
        .name = COMPOUND_STRING("{TM_DE}SKITTY DOLL$ENECO-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A SKITTY doll.\nPlace it on a mat\nor a desk.$Eine ENECO-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SKITTY_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_SWABLU_DOLL] =
    {
        .id = DECOR_SWABLU_DOLL,
        .name = COMPOUND_STRING("{TM_DE}SWABLU DOLL$WABLU-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A SWABLU doll.\nPlace it on a mat\nor a desk.$Eine WABLU-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SWABLU_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_GULPIN_DOLL] =
    {
        .id = DECOR_GULPIN_DOLL,
        .name = COMPOUND_STRING("{TM_DE}GULPIN DOLL$SCHLUPPUCK-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A GULPIN doll.\nPlace it on a mat\nor a desk.$Eine SCHLUPPUCK-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_GULPIN_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_LOTAD_DOLL] =
    {
        .id = DECOR_LOTAD_DOLL,
        .name = COMPOUND_STRING("{TM_DE}LOTAD DOLL$LOTURZEL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A LOTAD doll.\nPlace it on a mat\nor a desk.$Eine LOTURZEL-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_LOTAD_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_SEEDOT_DOLL] =
    {
        .id = DECOR_SEEDOT_DOLL,
        .name = COMPOUND_STRING("{TM_DE}SEEDOT DOLL$SAMURZEL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_DOLL,
        .price = 3000,
        .description = COMPOUND_STRING("{TM_DE}A SEEDOT doll.\nPlace it on a mat\nor a desk.$Eine SAMURZEL-Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SEEDOT_DOLL,
        .icon = {NULL, NULL},
    },

    [DECOR_PIKA_CUSHION] =
    {
        .id = DECOR_PIKA_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}PIKA CUSHION$PIKA-KISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A PIKACHU cushion.\nPlace it on a mat\nor a desk.$Ein PIKACHU-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_PIKA_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_ROUND_CUSHION] =
    {
        .id = DECOR_ROUND_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}ROUND CUSHION$RUNDES KISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A MARILL cushion.\nPlace it on a mat\nor a desk.$Ein MARILL-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_ROUND_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_KISS_CUSHION] =
    {
        .id = DECOR_KISS_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}KISS CUSHION$KUSSKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A SMOOCHUM\ncushion. Place it on\na mat or a desk.$Ein KUSSILLA-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_KISS_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_ZIGZAG_CUSHION] =
    {
        .id = DECOR_ZIGZAG_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}ZIGZAG CUSHION$ZICKZACKKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A ZIGZAGOON\ncushion. Place it on\na mat or a desk.$Ein ZIGZACHS-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_ZIGZAG_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_SPIN_CUSHION] =
    {
        .id = DECOR_SPIN_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}SPIN CUSHION$DREHKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A SPINDA cushion.\nPlace it on a mat\nor a desk.$Ein PANDIR-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SPIN_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_DIAMOND_CUSHION] =
    {
        .id = DECOR_DIAMOND_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}DIAMOND CUSHION$DIAMANTKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A SABLEYE cushion.\nPlace it on a mat\nor a desk.$Ein ZOBIRIS-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_DIAMOND_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_BALL_CUSHION] =
    {
        .id = DECOR_BALL_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}BALL CUSHION$BALLKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A BALL cushion.\nPlace it on a mat\nor a desk.$Ein BALL-Kissen.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_BALL_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_GRASS_CUSHION] =
    {
        .id = DECOR_GRASS_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}GRASS CUSHION$PFLANZENKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A grass-mark\ncushion. Place it on\na mat or a desk.$Ein Kissen mit\nPflanzenmuster. Für\nMatten oder Tische."),
        .tiles = DecorGfx_GRASS_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_FIRE_CUSHION] =
    {
        .id = DECOR_FIRE_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}FIRE CUSHION$FEUERKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A fire-mark\ncushion. Place it on\na mat or a desk.$Ein Kissen mit\nFeuermuster. Für\nMatten oder Tische."),
        .tiles = DecorGfx_FIRE_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_WATER_CUSHION] =
    {
        .id = DECOR_WATER_CUSHION,
        .name = COMPOUND_STRING("{TM_DE}WATER CUSHION$WASSERKISSEN"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x1,
        .category = DECORCAT_CUSHION,
        .price = 2000,
        .description = COMPOUND_STRING("{TM_DE}A water-mark\ncushion. Place it on\na mat or a desk.$Ein Kissen mit\nWassermuster. Für\nMatten oder Tische."),
        .tiles = DecorGfx_WATER_CUSHION,
        .icon = {NULL, NULL},
    },

    [DECOR_SNORLAX_DOLL] =
    {
        .id = DECOR_SNORLAX_DOLL,
        .name = COMPOUND_STRING("{TM_DE}SNORLAX DOLL$RELAXO-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_SNORLAX_DOLL,
        .icon = {gDecorIcon_SnorlaxDoll, gDecorIconPalette_SnorlaxDoll},
    },

    [DECOR_RHYDON_DOLL] =
    {
        .id = DECOR_RHYDON_DOLL,
        .name = COMPOUND_STRING("{TM_DE}RHYDON DOLL$RIZEROS-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_RHYDON_DOLL,
        .icon = {gDecorIcon_RhydonDoll, gDecorIconPalette_RhydonDoll},
    },

    [DECOR_LAPRAS_DOLL] =
    {
        .id = DECOR_LAPRAS_DOLL,
        .name = COMPOUND_STRING("{TM_DE}LAPRAS DOLL$LAPRAS-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_LAPRAS_DOLL,
        .icon = {gDecorIcon_LaprasDoll, gDecorIconPalette_LaprasDoll},
    },

    [DECOR_VENUSAUR_DOLL] =
    {
        .id = DECOR_VENUSAUR_DOLL,
        .name = COMPOUND_STRING("{TM_DE}VENUSAUR DOLL$BISAFLOR-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_VENUSAUR_DOLL,
        .icon = {gDecorIcon_VenusaurDoll, gDecorIconPalette_VenusaurDoll},
    },

    [DECOR_CHARIZARD_DOLL] =
    {
        .id = DECOR_CHARIZARD_DOLL,
        .name = COMPOUND_STRING("{TM_DE}CHARIZARD DOLL$GLURAK-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_CHARIZARD_DOLL,
        .icon = {gDecorIcon_CharizardDoll, gDecorIconPalette_CharizardDoll},
    },

    [DECOR_BLASTOISE_DOLL] =
    {
        .id = DECOR_BLASTOISE_DOLL,
        .name = COMPOUND_STRING("{TM_DE}BLASTOISE DOLL$TURTOK-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_BLASTOISE_DOLL,
        .icon = {gDecorIcon_BlastoiseDoll, gDecorIconPalette_BlastoiseDoll},
    },

    [DECOR_WAILMER_DOLL] =
    {
        .id = DECOR_WAILMER_DOLL,
        .name = COMPOUND_STRING("{TM_DE}WAILMER DOLL$WAILMER-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_WAILMER_DOLL,
        .icon = {gDecorIcon_WailmerDoll, gDecorIconPalette_WailmerDoll},
    },

    [DECOR_REGIROCK_DOLL] =
    {
        .id = DECOR_REGIROCK_DOLL,
        .name = COMPOUND_STRING("{TM_DE}REGIROCK DOLL$REGIROCK-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_REGIROCK_DOLL,
        .icon = {gDecorIcon_RegirockDoll, gDecorIconPalette_RegirockDoll},
    },

    [DECOR_REGICE_DOLL] =
    {
        .id = DECOR_REGICE_DOLL,
        .name = COMPOUND_STRING("{TM_DE}REGICE DOLL$REGICE-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_REGICE_DOLL,
        .icon = {gDecorIcon_RegiceDoll, gDecorIconPalette_RegiceDoll},
    },

    [DECOR_REGISTEEL_DOLL] =
    {
        .id = DECOR_REGISTEEL_DOLL,
        .name = COMPOUND_STRING("{TM_DE}REGISTEEL DOLL$REGISTEEL-PUPPE"),
        .permission = DECORPERM_SPRITE,
        .shape = DECORSHAPE_1x2,
        .category = DECORCAT_DOLL,
        .price = 10000,
        .description = COMPOUND_STRING("{TM_DE}A large doll.\nPlace it on a mat\nor a desk.$Eine große Puppe.\nFür Matten oder\nTische."),
        .tiles = DecorGfx_REGISTEEL_DOLL,
        .icon = {gDecorIcon_RegisteelDoll, gDecorIconPalette_RegisteelDoll},
    }
};
