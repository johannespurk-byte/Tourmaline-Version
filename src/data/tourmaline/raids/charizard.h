// Stufe 4: Dynamax-Glurak. Legt das Stadion in Flammen.
[RAID_DYNAMAX_CHARIZARD] =
{
    NAME("Dynamax Charizard", "Dynamax-Glurak"),
    .stars = 4,
    .raidType = RAID_TYPE_DYNAMAX,
    .species = SPECIES_CHARIZARD,
    .nature = NATURE_TIMID,
    .hpPercent = 160,
    .auraColor = RGB(31, 11, 3),
    .moves = { MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_SOLAR_BEAM },

    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        MESSAGE("Flames gather in the throat\nof {B_OPPONENT_MON1_NAME}!", "Im Rachen von {B_OPPONENT_MON1_NAME}\nsammeln sich Flammen!"),
        .action =
        {
            MESSAGE("A firestorm rages\nthrough the stadium!", "Ein Feuersturm rast\ndurch das Stadion!"),
            .playerDamage = 55,
            .playerDeadly = TRUE,
            .playerStatus = BOSS_STATUS_BURN,
            .playerStatusChance = 50,
        },
    },

    .numStages = 2,
    .stages =
    {
        {
            .belowHp = 65,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} roars!\nThe stadium starts to burn!", "{B_OPPONENT_MON1_NAME} brüllt!\nDas Stadion fängt Feuer!"),
                .weather = BOSS_WEATHER_SUN,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 30,
            .action =
            {
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 20,
                .terrain = BOSS_TERRAIN_MAGMA,
                .stats = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
                .shield = 40,
                .shieldHits = 2,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_CHARCOAL, 1), GIFT_MONEY(15000) },
},
