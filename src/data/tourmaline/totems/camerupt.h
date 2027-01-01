// Totem-Camerupt im Flammenmeer. Langsam, aber jede Runde wird es heißer. Wasser reißt die Aura auf.
[TOTEM_CAMERUPT] =
{
    // ==== 1. WO ES STEHT
    NAME("Totem Camerupt", "Totem-Camerupt"),
    // Zurzeit auf keiner Karte: Auf der Insel gibt es nur das Haupt-Totem. Für eine spätere Prüfung hier den Ort eintragen:
    // .places = { { MAP_..., x, y } },
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 4,
    .showLocked = TRUE,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_CAMERUPT,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_QUIET,
    .heldItem = ITEM_CAMERUPTITE,
    .ability = ABILITY_SOLID_ROCK,
    .moves = { MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_ROCK_SLIDE, MOVE_YAWN },
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 252, 0, 0, 0, 252, 0 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 190,
    .aura = { [STAT_DEF] = 1, [STAT_SPATK] = 1 },
    .damageCap = 50,
    .partnerGuard = 25,
    .adapt = 30,
    .weakness = TYPE_WATER,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_FIRE,
    .music = MUS_TM_VS_TOTEM_WILD,
    .auraColor = RGB(31, 11, 2),
    INTRO("The mountain rumbles...\nThe totem {B_OPPONENT_MON1_NAME} rises!", "Der Berg grollt...\nDas Totem-{B_OPPONENT_MON1_NAME} erhebt sich!"),
    VICTORY_TEXT("The volcanoes on the back of\n{B_OPPONENT_MON1_NAME} go out.", "Die Vulkane auf dem Rücken von\n{B_OPPONENT_MON1_NAME} erlöschen."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("The air shimmers with heat!", "Die Luft flimmert vor Hitze!"),
        .weather = BOSS_WEATHER_SUN,
    },
    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} spits glowing\nrocks into the air!", "{B_OPPONENT_MON1_NAME} speit glühende\nBrocken in die Luft!"),
            .playerDamage = 10,
            .playerStatus = BOSS_STATUS_BURN,
            .playerStatusChance = 30,
        },
    },
    .stages =
    {
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("Lava hardens on the skin\nof {B_OPPONENT_MON1_NAME}!", "Auf der Haut von {B_OPPONENT_MON1_NAME}\nerstarrt Lava!"),
                .shield = 50,
                .shieldHits = 3,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The volcano on the back of\n{B_OPPONENT_MON1_NAME} erupts!", "Der Vulkan auf dem Rücken von\n{B_OPPONENT_MON1_NAME} bricht aus!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .terrain = BOSS_TERRAIN_MAGMA,
                .moves = { MOVE_ERUPTION },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 3,
    .turnsBetweenCalls = 2,
    .rage = { .stats = { [STAT_SPATK] = 1 } },
    .partners =
    {
        {
            .species = SPECIES_TORKOAL,
            .levelOffset = -2,
            .nature = NATURE_BOLD,
            .moves = { MOVE_FLAMETHROWER, MOVE_BODY_SLAM, MOVE_WILL_O_WISP, MOVE_RAPID_SPIN },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} stamps its feet!\nSmoke rises from the cracks!", "{B_OPPONENT_MON1_NAME} stampft auf!\nAus den Spalten steigt Rauch!"),
        },
        {
            .species = SPECIES_MAGCARGO,
            .levelOffset = -2,
            .nature = NATURE_QUIET,
            .moves = { MOVE_LAVA_PLUME, MOVE_ANCIENT_POWER, MOVE_RECOVER, MOVE_LIGHT_SCREEN },
            .aura = { [STAT_DEF] = 1 },
        },
        {
            .species = SPECIES_NINETALES,
            .levelOffset = -2,
            .nature = NATURE_TIMID,
            .moves = { MOVE_FLAMETHROWER, MOVE_CONFUSE_RAY, MOVE_EXTRASENSORY, MOVE_WILL_O_WISP },
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
