// Totem-Ampharos im Gewitter. Seine Helfer laden es auf, und es lähmt. Boden reißt die Aura auf.
[TOTEM_AMPHAROS] =
{
    NAME("Totem Ampharos", "Totem-Ampharos"),
    .species = SPECIES_AMPHAROS,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_AMPHAROSITE,
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 252, 0, 0, 0, 252, 0 },
    .moves = { MOVE_DISCHARGE, MOVE_POWER_GEM, MOVE_SIGNAL_BEAM, MOVE_COTTON_GUARD },
    .hpPercent = 190,

    .aura = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
    .auraColor = RGB(31, 27, 5),
    .damageCap = 55,
    .partnerGuard = 20,
    .adapt = 30,
    .weakness = TYPE_GROUND,

    .arena = TOTEM_ARENA_STORM,
    .music = MUS_TM_VS_TOTEM_STORM,
    INTRO("Lightning strikes the peak!\nThe totem {B_OPPONENT_MON1_NAME} lights up!", "Ein Blitz schlägt in den Gipfel!\nDas Totem-{B_OPPONENT_MON1_NAME} leuchtet auf!"),
    VICTORY_TEXT("The light of {B_OPPONENT_MON1_NAME}\nshines gently again.", "Das Licht von {B_OPPONENT_MON1_NAME}\nscheint wieder sanft."),

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("The tail of {B_OPPONENT_MON1_NAME}\ncalls the thunderclouds!", "Der Schweif von {B_OPPONENT_MON1_NAME}\nruft die Gewitterwolken!"),
        .weather = BOSS_WEATHER_THUNDERSTORM,
    },

    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("Lightning strikes the peak!", "Ein Blitz fährt in den Gipfel!"),
            .playerDamage = 8,
            .playerStatus = BOSS_STATUS_PARALYSIS,
            .playerStatusChance = 30,
        },
    },

    .numStages = 2,
    .stages =
    {
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is crackling!\nThe ground is charged!", "{B_OPPONENT_MON1_NAME} knistert!\nDer Boden lädt sich auf!"),
                .terrain = BOSS_TERRAIN_ELECTRIC,
                .shield = 40,
                .shieldHits = 3,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("Its light can be seen for miles!\n{B_OPPONENT_MON1_NAME} is transformed!", "Sein Licht ist meilenweit zu sehen!\n{B_OPPONENT_MON1_NAME} verwandelt sich!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .moves = { MOVE_THUNDER, MOVE_NONE, MOVE_DRAGON_PULSE, MOVE_NONE },
            },
        },
    },

    .hasRage = TRUE,
    .rage =
    {
        MESSAGE("The energy of its ally flows\ninto {B_OPPONENT_MON1_NAME}!", "Die Energie seines Helfers fließt\nin {B_OPPONENT_MON1_NAME}!"),
        .healPercent = 10,
        .stats = { [STAT_SPATK] = 1 },
    },

    .maxCalls = 3,
    .numPartners = 3,
    .partners =
    {
        {
            .species = SPECIES_PLUSLE,
            .nature = NATURE_TIMID,
            .moves = { MOVE_HELPING_HAND, MOVE_THUNDERBOLT, MOVE_NUZZLE, MOVE_ENCORE },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} blinks its light!\nSomeone answers!", "{B_OPPONENT_MON1_NAME} lässt sein Licht blinken!\nJemand antwortet!"),
        },
        {
            .species = SPECIES_MINUN,
            .nature = NATURE_CALM,
            .moves = { MOVE_HELPING_HAND, MOVE_THUNDERBOLT, MOVE_FAKE_TEARS, MOVE_CHARM },
        },
        {
            .species = SPECIES_MANECTRIC,
            .nature = NATURE_TIMID,
            .moves = { MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_SNARL, MOVE_QUICK_ATTACK },
            .aura = { [STAT_SPEED] = 1 },
        },
    },
},
