// Stufe 3: ein Tera-Raid. Lapras wechselt von Eis zu Wasser und zuletzt zu Fee.
[RAID_TERA_LAPRAS] =
{
    NAME("Tera Lapras", "Tera-Lapras"),
    .stars = 3,
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_ICE,
    .species = SPECIES_LAPRAS,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_LEFTOVERS,
    .moves = { MOVE_ICE_BEAM, MOVE_SURF, MOVE_CONFUSE_RAY, MOVE_THUNDERBOLT },

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} sings, and the\nair begins to freeze!", "{B_OPPONENT_MON1_NAME} singt, und die\nLuft beginnt zu gefrieren!"),
        .weather = BOSS_WEATHER_SNOW,
    },

    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        MESSAGE("{B_OPPONENT_MON1_NAME} takes a deep breath\nfor its song of ice!", "{B_OPPONENT_MON1_NAME} holt tief Luft\nfür seinen Gesang aus Eis!"),
        .action =
        {
            MESSAGE("The song of {B_OPPONENT_MON1_NAME}\nfreezes the whole cave!", "Der Gesang von {B_OPPONENT_MON1_NAME}\nlässt die ganze Höhle gefrieren!"),
            .playerDamage = 45,
            .playerStats = { [STAT_SPEED] = -1 },
        },
    },

    .numStages = 2,
    .stages =
    {
        {
            .belowHp = 65,
            .action =
            {
                .teraType = TYPE_WATER,
                .weather = BOSS_WEATHER_RAIN,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 30,
            .action =
            {
                .teraType = TYPE_FAIRY,
                .healPercent = 15,
                .cureStatus = TRUE,
                .terrain = BOSS_TERRAIN_MISTY,
                .stats = { [STAT_SPATK] = 1 },
                .moves = { MOVE_MOONBLAST },
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 4), GIFT_ITEM(ITEM_MYSTIC_WATER, 1), GIFT_ITEM(ITEM_NEVER_MELT_ICE, 1), GIFT_MONEY(5000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
