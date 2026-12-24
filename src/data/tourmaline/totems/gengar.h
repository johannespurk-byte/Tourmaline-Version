// Totem-Gengar in der Finsternis. Ruft Alpollo, Traunfugil und Zobiris (mit Strolch). Licht (Fee)
// reißt seine Aura auf.
[TOTEM_GENGAR] =
{
    NAME("Totem Gengar", "Totem-Gengar"),
    .species = SPECIES_GENGAR,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_TIMID,
    .heldItem = ITEM_GENGARITE,
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 4, 0, 0, 252, 252, 0 },
    .moves = { MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_HYPNOSIS, MOVE_DREAM_EATER },
    .hpPercent = 200,

    .aura = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
    .auraColor = RGB(21, 7, 29),
    .damageCap = 60,
    .partnerGuard = 20,
    .adapt = 30,
    .weakness = TYPE_FAIRY,

    .arena = TOTEM_ARENA_NIGHT,
    INTRO("A grin glows in the darkness...\nThe totem {B_OPPONENT_MON1_NAME} appears!", "Ein Grinsen leuchtet im Dunkeln...\nDas Totem-{B_OPPONENT_MON1_NAME} erscheint!"),
    VICTORY_TEXT("The grin of {B_OPPONENT_MON1_NAME}\nfades in the dark...", "Das Grinsen von {B_OPPONENT_MON1_NAME}\nverblasst im Dunkeln..."),

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} swallows the light!\nThe sky turns black!", "{B_OPPONENT_MON1_NAME} verschluckt das Licht!\nDer Himmel wird schwarz!"),
        .weather = BOSS_WEATHER_ECLIPSE,
    },

    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("The shadows in the shrine\nreach out for you!", "Die Schatten im Schrein\ngreifen nach dir!"),
            .playerDamage = 8,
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
                MESSAGE("{B_OPPONENT_MON1_NAME} melts into\nthe shadows of the shrine!", "{B_OPPONENT_MON1_NAME} verschmilzt mit\nden Schatten des Schreins!"),
                .shield = 40,
                .shieldHits = 2,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} laughs in the dark...\nIts shadow grows!", "{B_OPPONENT_MON1_NAME} lacht im Dunkeln...\nSein Schatten wächst!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .stats = { [STAT_SPATK] = 1 },
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_HEX },
            },
        },
    },

    .hasRage = TRUE,
    .rage = { .stats = { [STAT_SPATK] = 1 } },

    .maxCalls = 3,
    .numPartners = 3,
    .partners =
    {
        {
            .species = SPECIES_HAUNTER,
            .nature = NATURE_MODEST,
            .moves = { MOVE_HYPNOSIS, MOVE_SHADOW_BALL, MOVE_CONFUSE_RAY, MOVE_SLUDGE_BOMB },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} whispers\ninto the shadows!", "{B_OPPONENT_MON1_NAME} flüstert\nin die Schatten!"),
        },
        {
            .species = SPECIES_MISDREAVUS,
            .nature = NATURE_CALM,
            .heldItem = ITEM_SITRUS_BERRY,
            .moves = { MOVE_WILL_O_WISP, MOVE_HEX, MOVE_PAIN_SPLIT, MOVE_CONFUSE_RAY },
            .aura = { [STAT_SPDEF] = 1 },
        },
        {
            .species = SPECIES_SABLEYE,
            .nature = NATURE_CAREFUL,
            .ability = ABILITY_PRANKSTER,
            .moves = { MOVE_WILL_O_WISP, MOVE_KNOCK_OFF, MOVE_FAKE_OUT, MOVE_SHADOW_CLAW },
            .hpPercent = 130,
            CALL_TEXT("{B_OPPONENT_MON1_NAME} lets out\na terrible laugh!", "{B_OPPONENT_MON1_NAME} stößt ein\nschauriges Lachen aus!"),
            ARRIVE_TEXT("{B_BUFF1} crawls out\nof the shadows!", "{B_BUFF1} kriecht aus\nden Schatten hervor!"),
        },
    },
},
