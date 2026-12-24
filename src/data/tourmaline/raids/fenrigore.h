// Stufe 5: Mega-Fenrigore zwischen Feuer und Eis. Das Wetter kippt mit jeder Phase.
[RAID_MEGA_FENRIGORE] =
{
    NAME("Mega Fenrigore", "Mega-Fenrigore"),
    .stars = 5,
    .raidType = RAID_TYPE_MEGA,
    .species = SPECIES_FENRIGORE,
    .nature = NATURE_JOLLY,
    .heldItem = ITEM_FENRIGORITE,
    .hpPercent = 180,
    .auraColor = RGB(10, 24, 31),
    .moves = { MOVE_FLARE_BLITZ, MOVE_ICICLE_CRASH, MOVE_CRUNCH, MOVE_CLOSE_COMBAT },
    INTRO("Frost and fire meet in one howl!\n{B_OPPONENT_MON1_NAME} is on the hunt!", "Frost und Feuer in einem Heulen!\n{B_OPPONENT_MON1_NAME} ist auf der Jagd!"),

    .hasOpening = TRUE,
    .opening = { .weather = BOSS_WEATHER_SNOW, .shield = 40, .shieldHits = 2 },

    .charge =
    {
        .everyTurns = 4,
        .firstTurn = 3,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} breathes in fire\nand frost at the same time!", "{B_OPPONENT_MON1_NAME} atmet Feuer und\nFrost zugleich ein!"),
        .action =
        {
            MESSAGE("Fire and ice collide!\nEverything explodes!", "Feuer und Eis prallen aufeinander!\nAlles explodiert!"),
            .playerDamage = 70,
            .playerDeadly = TRUE,
            .playerStatus = BOSS_STATUS_BURN,
            .playerStatusChance = 50,
        },
    },

    .numStages = 3,
    .stages =
    {
        {
            .belowHp = 50,
            .action =
            {
                MESSAGE("The fire in {B_OPPONENT_MON1_NAME}\nmelts all the snow!", "Das Feuer in {B_OPPONENT_MON1_NAME}\nschmilzt allen Schnee!"),
                .weather = BOSS_WEATHER_SUN,
                .stats = { [STAT_ATK] = 1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} howls at the sky!\nLights dance above it!", "{B_OPPONENT_MON1_NAME} heult den Himmel an!\nLichter tanzen über ihm!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
            },
        },
        {
            .belowHp = 45,
            .action =
            {
                .stats = { [STAT_SPEED] = 1 },
                .clearPlayerBoosts = TRUE,
                .playerStatus = BOSS_STATUS_FROSTBITE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_FENRIGORITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 6), GIFT_MONEY(20000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
