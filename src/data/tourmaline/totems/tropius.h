// Totem-Tropius im Dschungel. Seine Helfer schenken ihm KP: erst sie besiegen! Eis reißt die Aura auf.
[TOTEM_TROPIUS] =
{
    NAME("Totem Tropius", "Totem-Tropius"),
    .species = SPECIES_TROPIUS,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_CALM,
    .heldItem = ITEM_TROPIUSITE,
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 252, 0, 0, 0, 0, 252 },
    .moves = { MOVE_GIGA_DRAIN, MOVE_AIR_SLASH, MOVE_LEECH_SEED, MOVE_PROTECT },
    .hpPercent = 180,

    .aura = { [STAT_DEF] = 1, [STAT_SPDEF] = 1 },
    .auraColor = RGB(8, 28, 6),
    .damageCap = 60,
    .partnerHeal = 8,
    .adapt = 30,
    .weakness = TYPE_ICE,

    .arena = TOTEM_ARENA_JUNGLE,
    .music = MUS_TM_VS_TOTEM_WILD,
    INTRO("The jungle holds its breath...\nThe totem {B_OPPONENT_MON1_NAME} lands!", "Der Dschungel hält den Atem an...\nDas Totem-{B_OPPONENT_MON1_NAME} landet!"),
    VICTORY_TEXT("The leaves of {B_OPPONENT_MON1_NAME}\nrustle peacefully again.", "Die Blätter von {B_OPPONENT_MON1_NAME}\nrauschen wieder friedlich."),

    .hasOpening = TRUE,
    .opening =
    {
        MESSAGE("The fruit of {B_OPPONENT_MON1_NAME}\nsmells sweet. Plants sprout!", "Die Früchte von {B_OPPONENT_MON1_NAME}\nduften. Überall sprießt es!"),
        .terrain = BOSS_TERRAIN_GRASSY,
    },

    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("Vines wind their way\nthrough the arena!", "Ranken winden sich\ndurch die Arena!"),
            .healPercent = 5,
            .playerStats = { [STAT_SPEED] = -1 },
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
                MESSAGE("Leaves close like a bud\naround {B_OPPONENT_MON1_NAME}!", "Blätter schließen sich wie eine\nKnospe um {B_OPPONENT_MON1_NAME}!"),
                .cureStatus = TRUE,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The sun breaks through the leaves!\n{B_OPPONENT_MON1_NAME} is in full bloom!", "Die Sonne bricht durchs Blätterdach!\n{B_OPPONENT_MON1_NAME} blüht auf!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .clearDrops = TRUE,
                .stats = { [STAT_SPATK] = 1 },
                .moves = { MOVE_SOLAR_BEAM, MOVE_NONE, MOVE_DRAGON_PULSE, MOVE_NONE },
            },
        },
    },

    .maxCalls = 3,
    .turnsBetweenCalls = 2,
    .numPartners = 3,
    .partners =
    {
        {
            .species = SPECIES_BRELOOM,
            .nature = NATURE_ADAMANT,
            .moves = { MOVE_MACH_PUNCH, MOVE_SEED_BOMB, MOVE_STUN_SPORE, MOVE_ROCK_TOMB },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} beats its leaves!\nThe undergrowth is moving!", "{B_OPPONENT_MON1_NAME} schlägt mit den Blättern!\nIm Unterholz raschelt es!"),
        },
        {
            .species = SPECIES_VIGOROTH,
            .nature = NATURE_JOLLY,
            .moves = { MOVE_SLASH, MOVE_ENCORE, MOVE_SUCKER_PUNCH, MOVE_BULK_UP },
        },
        {
            .species = SPECIES_CASTFORM,
            .nature = NATURE_MODEST,
            .heldItem = ITEM_HEAT_ROCK,
            .moves = { MOVE_SUNNY_DAY, MOVE_WEATHER_BALL, MOVE_HELPING_HAND, MOVE_SHOCK_WAVE },
            .hpPercent = 130,
        },
    },
},
