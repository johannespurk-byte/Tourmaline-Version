// Stufe 3: Gigadynamax-Relaxo. Langsam, aber nach jedem Bissen kommt es wieder zu Kräften.
[RAID_GMAX_SNORLAX] =
{
    NAME("Gigantamax Snorlax", "Gigadynamax-Relaxo"),
    .stars = 3,
    .raidType = RAID_TYPE_DYNAMAX,
    .gigantamax = TRUE,
    .species = SPECIES_SNORLAX,
    .nature = NATURE_ADAMANT,
    .hpPercent = 140,
    .moves = { MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_HIGH_HORSEPOWER, MOVE_HEAVY_SLAM },

    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} picks a berry\nfrom its belly and eats it!", "{B_OPPONENT_MON1_NAME} pflückt sich eine Beere\nvom Bauch und frisst sie!"),
            .healPercent = 8,
            .cureStatus = TRUE,
        },
    },

    .numStages = 2,
    .stages =
    {
        {
            .belowHp = 60,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} yawns...\nThe ground is trembling!", "{B_OPPONENT_MON1_NAME} gähnt...\nDer Boden bebt!"),
                .terrain = BOSS_TERRAIN_GRASSY,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 25,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is hungry!\nNow it gets serious!", "{B_OPPONENT_MON1_NAME} hat Hunger!\nJetzt macht es Ernst!"),
                .stats = { [STAT_ATK] = 2 },
                .clearPlayerBoosts = TRUE,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 4), GIFT_ITEM(ITEM_LEFTOVERS, 1), GIFT_MONEY(5000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
