// Gezeiten-Apoquallyp: kein echtes Totem. Ein böser Traum treibt es um drei Uhr nachts an den PALMERA-STRAND (dev_scripts/tourmaline/island/tide.py).
// Der stärkste Kampf bis zur 2. ARENA: mindestens Level 21, zwei Helfer. Elektro weckt es auf.
[TOTEM_TIDE] =
{
    // ==== 1. WO ES STEHT: am Strand, gerufen vom Skript der Geschichte (keine .places)
    NAME("Tide Jellicent", "Gezeiten-Apoquallyp"),
    .look = BOSS_LOOK_POKEMON,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_JELLICENT,
    .gender = BOSS_GENDER_MALE,             // das blaue, wie in der Szene
    .tryAgain = TRUE,
    .levelMode = BOSS_LEVEL_AT_LEAST,
    .level = 21,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_SITRUS_BERRY,
    .moves = { MOVE_WATER_PULSE, MOVE_HEX, MOVE_ICY_WIND, MOVE_MEGA_DRAIN },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 170,
    .aura = { [STAT_SPDEF] = 1 },
    .damageCap = 55,
    .weakness = TYPE_ELECTRIC,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_NIGHT,
    .music = MUS_TM_VS_TOTEM,
    .auraColor = RGB(4, 10, 26),
    INTRO("The wave towers over the beach!\n{B_OPPONENT_MON1_NAME} is dreaming!", "Die Welle türmt sich über dem Strand!\n{B_OPPONENT_MON1_NAME} träumt!"),
    VICTORY_TEXT("The wave runs out in the sand.\n{B_OPPONENT_MON1_NAME} wakes up.", "Die Welle läuft im Sand aus.\n{B_OPPONENT_MON1_NAME} wacht auf."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("Cold water laps\naround your feet!", "Kaltes Wasser schwappt\num deine Füße!"),
    },
    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("The next wave breaks\nover your Pokémon!", "Die nächste Welle bricht\nüber deinem Pokémon!"),
            .playerDamage = 8,
        },
    },
    .stages =
    {
        {
            .belowHp = 60,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} wraps itself\nin a wall of water!", "{B_OPPONENT_MON1_NAME} hüllt sich\nin eine Wand aus Wasser!"),
                .cureStatus = TRUE,
                .shield = 30,
                .shieldHits = 2,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("The black pearl throbs!\nThe dream grows darker!", "Die schwarze Perle pocht!\nDer Traum wird dunkler!"),
                .stats = { [STAT_SPATK] = 1 },
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("Something behind the pearl\nopens its eyes!", "Hinter der Perle\nöffnet etwas die Augen!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 25,
                .clearDrops = TRUE,
                .stats = { [STAT_SPEED] = 1 },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 2,
    .turnsBetweenCalls = 3,
    .partners =
    {
        {
            .species = SPECIES_FRILLISH,
            .levelOffset = -4,
            .nature = NATURE_BOLD,
            .moves = { MOVE_WATER_PULSE, MOVE_HEX, MOVE_CONFUSE_RAY, MOVE_NONE },
            CALL_TEXT("Small lights rise\nfrom the black water!", "Kleine Lichter steigen\naus dem schwarzen Wasser!"),
        },
        {
            .species = SPECIES_CHINCHOU,
            .levelOffset = -4,
            .nature = NATURE_CALM,
            .moves = { MOVE_BUBBLE_BEAM, MOVE_SHOCK_WAVE, MOVE_CONFUSE_RAY, MOVE_NONE },
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
