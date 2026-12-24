// Stufe 4: Mega-Absol, der Bote des Unheils. Zeigt fast alles, was ein Raid kann.
[RAID_MEGA_ABSOL] =
{
    NAME("Mega Absol", "Mega-Absol"),
    .stars = 4,
    .raidType = RAID_TYPE_MEGA,
    .species = SPECIES_ABSOL,
    .nature = NATURE_ADAMANT,
    .heldItem = ITEM_ABSOLITE,
    .abilityNum = 2,
    .evs = { 0, 252, 0, 252, 0, 0 },
    .hpPercent = 160,
    .moves = { MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SWORDS_DANCE, MOVE_QUICK_ATTACK },
    INTRO("A shadow falls over the temple...\n{B_OPPONENT_MON1_NAME} brings disaster!", "Ein Schatten fällt auf den Tempel...\n{B_OPPONENT_MON1_NAME} bringt das Unheil!"),
    VICTORY_TEXT("The disaster has been averted!", "Das Unheil ist abgewendet!"),

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("A dark fog rises around\n{B_OPPONENT_MON1_NAME}!", "Dunkler Nebel steigt um\n{B_OPPONENT_MON1_NAME} auf!"),
        .weather = BOSS_WEATHER_ECLIPSE,
        .shield = 40,
        .shieldHits = 2,
    },

    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        MESSAGE("{B_OPPONENT_MON1_NAME}'s horn glows...\nIt foresees a disaster!", "Das Horn von {B_OPPONENT_MON1_NAME} glüht...\nEs sieht ein Unheil kommen!"),
        .action =
        {
            MESSAGE("The disaster strikes!\nBlades of darkness everywhere!", "Das Unheil bricht herein!\nÜberall Klingen aus Finsternis!"),
            .playerDamage = 65,
            .playerDeadly = TRUE,
        },
    },

    .numStages = 3,
    .stages =
    {
        {
            .belowHp = 60,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} senses danger\nand grows faster!", "{B_OPPONENT_MON1_NAME} spürt die Gefahr\nund wird schneller!"),
                .stats = { [STAT_SPEED] = 1 },
                .playerStats = { [STAT_ATK] = -1, [STAT_SPATK] = -1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} howls!\nIts Mega Stone answers!", "{B_OPPONENT_MON1_NAME} heult auf!\nSein Mega-Stein antwortet!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1 },
                .moves = { MOVE_NONE, MOVE_PLAY_ROUGH, MOVE_NONE, MOVE_SUCKER_PUNCH },
            },
        },
        {
            .belowHp = 40,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is enraged!\nThis is its last stand!", "{B_OPPONENT_MON1_NAME} rast vor Wut!\nDas ist sein letztes Aufbäumen!"),
                .ability = ABILITY_TOUGH_CLAWS,
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 3,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_ABSOLITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_MONEY(10000) },
    .catchMode = BOSS_CATCH_GUARANTEED,
},
