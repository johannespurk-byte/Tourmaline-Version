
    // Der Totem-Pokémon-Teil von TOTEM_GENGAR (src/data/tourmaline_totems.h): Gengar, das
    // die Finsternis herbeiruft und bei seinem Phasenwechsel mega-entwickelt.
    [RAID_TOTEM_GENGAR] =
    {
        .name = COMPOUND_STRING("Totem Gengar"),
        .nameDE = COMPOUND_STRING("Totem-Gengar"),
        .species = SPECIES_GENGAR,
        .raidType = RAID_TYPE_NORMAL,
        .level = 30,
        .nature = NATURE_TIMID,
        .heldItem = ITEM_GENGARITE,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .evs = { 4, 0, 0, 252, 252, 0 },
        .moves = { MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_HYPNOSIS, MOVE_DREAM_EATER },
        .hpPercent = 200,
        .allowBag = TRUE,
        .hasOpening = TRUE,
        .opening =
        {
            .weather = RAID_WEATHER_ECLIPSE,
            .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} swallows the light!\nThe sky turns black!"),
            .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschluckt das Licht!\nDer Himmel wird schwarz!"),
        },
        .numPhases = 1,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .boosts = { [STAT_SPATK] = 1 },
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_HEX },
                .shield = 25,
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} laughs in the dark...\nIts shadow grows!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lacht in der Dunkelheit...\nSein Schatten wächst!"),
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_GENGARITE, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
        },
        .catchMode = RAID_CATCH_NONE,
    },
