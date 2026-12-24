// Stufe 5: ein Tera-Raid mit drei Tera-Typen, zuletzt Stellar.
[RAID_TERA_DRAGONITE] =
{
    NAME("Tera Dragonite", "Tera-Dragoran"),
    .stars = 5,
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_NORMAL,
    .species = SPECIES_DRAGONITE,
    .nature = NATURE_ADAMANT,
    .abilityNum = 2,
    .moves = { MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH },

    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} rises high up\nand gathers the storm!", "{B_OPPONENT_MON1_NAME} steigt hoch auf\nund sammelt den Sturm!"),
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} comes crashing down\nlike a meteor!", "{B_OPPONENT_MON1_NAME} stürzt wie ein\nMeteor herab!"),
            .playerDamage = 70,
            .playerDeadly = TRUE,
        },
    },

    .numStages = 3,
    .stages =
    {
        {
            .belowHp = 70,
            .action =
            {
                .teraType = TYPE_FLYING,
                .weather = BOSS_WEATHER_THUNDERSTORM,
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_BRAVE_BIRD },
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .belowHp = 35,
            .action =
            {
                .clearDrops = TRUE,
                .cureStatus = TRUE,
                .clearPlayerBoosts = TRUE,
                .stats = { [STAT_ATK] = 1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} shines in\nall colours at once!", "{B_OPPONENT_MON1_NAME} erstrahlt in\nallen Farben zugleich!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .teraType = TYPE_STELLAR,
                .healPercent = 40,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
                .shield = 50,
                .shieldHits = 3,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_DRAGON_SCALE, 1), GIFT_MONEY(20000) },
},
