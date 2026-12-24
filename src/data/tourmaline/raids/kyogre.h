// Stufe 6: Kyogre, das Gegenstück. Der Pulsschlag des Meeres trifft alle drei Runden.
[RAID_PRIMAL_KYOGRE] =
{
    NAME("Primal Kyogre", "Proto-Kyogre"),
    .stars = 6,
    .raidType = RAID_TYPE_NORMAL,
    .species = SPECIES_KYOGRE,
    .nature = NATURE_MODEST,
    .hpPercent = 200,
    .arena = RAID_ARENA_PRIMAL,
    .music = MUS_TM_VS_RAID_PRIMAL,
    .auraColor = RGB(4, 12, 31),
    .moves = { MOVE_ORIGIN_PULSE, MOVE_ICE_BEAM, MOVE_THUNDER, MOVE_CALM_MIND },
    INTRO("The sea rises like a wall!\n{B_OPPONENT_MON1_NAME} has awoken!", "Das Meer steht auf wie eine Wand!\n{B_OPPONENT_MON1_NAME} ist erwacht!"),

    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("A great wave crashes down!", "Eine gewaltige Welle bricht herein!"),
            .playerDamage = 10,
        },
    },

    .charge =
    {
        .everyTurns = 6,
        .firstTurn = 5,
        MESSAGE("The sea draws back...\n{B_OPPONENT_MON1_NAME} calls the flood!", "Das Meer zieht sich zurück...\n{B_OPPONENT_MON1_NAME} ruft die Flut!"),
        .action =
        {
            MESSAGE("The flood comes!\nWater as far as the eye can see!", "Die Flut kommt!\nWasser, so weit das Auge reicht!"),
            .playerDamage = 80,
            .playerDeadly = TRUE,
        },
    },

    .numStages = 3,
    .stages =
    {
        {
            .belowHp = 50,
            .action =
            {
                MESSAGE("A whirl of water closes\naround {B_OPPONENT_MON1_NAME}!", "Ein Wasserwirbel schließt sich\num {B_OPPONENT_MON1_NAME}!"),
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The depths are glowing!\n{B_OPPONENT_MON1_NAME} reverts to its origin!", "Die Tiefe leuchtet! {B_OPPONENT_MON1_NAME}\nkehrt zum Ursprung zurück!"),
                .species = SPECIES_KYOGRE_PRIMAL,
                .healPercent = 100,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = BOSS_WEATHER_RAIN,
            },
        },
        {
            .belowHp = 40,
            .action =
            {
                .stats = { [STAT_SPATK] = 1, [STAT_SPDEF] = 1 },
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_BLUE_ORB, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
