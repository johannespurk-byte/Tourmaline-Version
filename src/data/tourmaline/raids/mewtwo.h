// Stufe 7: der schwerste Raid. Mewtu, dann Mega-Mewtu Y in einer verdrehten Welt.
[RAID_MEGA_MEWTWO] =
{
    NAME("Mega Mewtwo", "Mega-Mewtu"),
    .stars = 7,
    .raidType = RAID_TYPE_MEGA,
    .species = SPECIES_MEWTWO,
    .nature = NATURE_TIMID,
    .heldItem = ITEM_MEWTWONITE_Y,
    .evs = { 0, 0, 0, 252, 252, 0 },
    .hpPercent = 230,
    .immune = BOSS_IMMUNE_STATUS,
    .auraColor = RGB(24, 6, 29),
    .moves = { MOVE_PSYSTRIKE, MOVE_AURA_SPHERE, MOVE_ICE_BEAM, MOVE_CALM_MIND },
    INTRO("Your thoughts are no longer yours...\n{B_OPPONENT_MON1_NAME} is waiting!", "Deine Gedanken gehören nicht mehr dir...\n{B_OPPONENT_MON1_NAME} erwartet dich!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} looks at you...\nand nods.", "{B_OPPONENT_MON1_NAME} sieht dich an...\nund nickt."),

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} bends the\nspace around it!", "{B_OPPONENT_MON1_NAME} verbiegt den\nRaum um sich herum!"),
        .terrain = BOSS_TERRAIN_PSYCHIC,
        .shield = 50,
        .shieldHits = 3,
    },

    .pulse =
    {
        .everyTurns = 6,
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} reads your mind!", "{B_OPPONENT_MON1_NAME} liest deine Gedanken!"),
            .clearPlayerBoosts = TRUE,
            .clearDrops = TRUE,
        },
    },

    .charge =
    {
        .everyTurns = 4,
        .firstTurn = 3,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} forms a sphere\nof pure thought!", "{B_OPPONENT_MON1_NAME} formt eine Kugel\naus reinen Gedanken!"),
        .action =
        {
            MESSAGE("The sphere implodes!\nThe world goes silent!", "Die Kugel stürzt in sich zusammen!\nDie Welt verstummt!"),
            .playerDamage = 90,
            .playerDeadly = TRUE,
        },
    },

    .numStages = 4,
    .stages =
    {
        {
            .belowHp = 60,
            .action =
            {
                .stats = { [STAT_SPATK] = 1 },
                .playerStats = { [STAT_SPDEF] = -1 },
            },
        },
        {
            .belowHp = 25,
            .action =
            {
                .room = BOSS_ROOM_MAGIC,
                .shield = 60,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("“I was born to be the strongest!”\n{B_OPPONENT_MON1_NAME} breaks its limits!", "“Ich wurde als der Stärkste geboren!”\n{B_OPPONENT_MON1_NAME} sprengt seine Grenzen!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .clearDrops = TRUE,
            },
        },
        {
            .belowHp = 50,
            .action =
            {
                .stats = { [STAT_SPEED] = 1, [STAT_SPDEF] = 1 },
                .clearPlayerBoosts = TRUE,
                .shield = 60,
                .shieldHits = 5,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_MEWTWONITE_Y, 1), GIFT_ITEM(ITEM_MEWTWONITE_X, 1), GIFT_ITEM(ITEM_RARE_CANDY, 20), GIFT_MONEY(50000) },
    .catchMode = BOSS_CATCH_GUARANTEED,
},
