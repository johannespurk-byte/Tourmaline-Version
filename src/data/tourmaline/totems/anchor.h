// HEDDAS Anker: kein echtes Totem. MORUDA im Gezeitenbecken am LEUCHTTURMWEG hält den Anker fest (dev_scripts/tourmaline/island/voyage.py).
// Kommt zwischen STELLA und dem letzten Abend: mindestens Level 18, ein Helfer. Feuer, Eis und Unlicht helfen, Geist und Flug auch.
[TOTEM_ANCHOR] =
{
    // ==== 1. WO ES STEHT: im Gezeitenbecken, gerufen vom Skript der Geschichte (keine .places)
    NAME("Anchor Dhelmise", "Anker-Moruda"),
    .look = BOSS_LOOK_POKEMON,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_DHELMISE,
    .tryAgain = TRUE,
    .levelMode = BOSS_LEVEL_AT_LEAST,
    .level = 18,
    .nature = NATURE_ADAMANT,
    .heldItem = ITEM_SITRUS_BERRY,
    .moves = { MOVE_ANCHOR_SHOT, MOVE_MEGA_DRAIN, MOVE_SHADOW_CLAW, MOVE_WRAP },
    .ivs = { 20, 20, 20, 20, 20, 20 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 150,
    .aura = { [STAT_DEF] = 1 },
    .damageCap = 60,
    .weakness = TYPE_FIRE,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_SEA,
    .music = MUS_TM_VS_TOTEM,
    .auraColor = RGB(6, 20, 18),
    INTRO("The pool begins to boil...\n{B_OPPONENT_MON1_NAME} will not let go!", "Das Becken beginnt zu brodeln...\n{B_OPPONENT_MON1_NAME} lässt nicht los!"),
    VICTORY_TEXT("The seaweed comes loose.\n{B_OPPONENT_MON1_NAME} remembers.", "Der Tang löst sich.\n{B_OPPONENT_MON1_NAME} erinnert sich."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("Rusty chains rattle\nall around you!", "Rostige Ketten rasseln\nrings um dich herum!"),
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("The anchor sweeps across the pool!\nYour Pokémon is hit!", "Der Anker fegt durchs Becken!\nDein Pokémon wird getroffen!"),
            .playerDamage = 8,
        },
    },
    .stages =
    {
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} winds itself\ntightly around the anchor!", "{B_OPPONENT_MON1_NAME} wickelt sich\nfest um den Anker!"),
                .cureStatus = TRUE,
                .shield = 25,
                .shieldHits = 2,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("An old song rings out from the deep!\n{B_OPPONENT_MON1_NAME} holds on!", "Aus der Tiefe klingt ein altes Lied!\n{B_OPPONENT_MON1_NAME} hält fest!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 25,
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1 },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 1,
    .turnsBetweenCalls = 3,
    .partners =
    {
        {
            .species = SPECIES_FRILLISH,
            .levelOffset = -4,
            .nature = NATURE_CALM,
            .moves = { MOVE_WATER_PULSE, MOVE_ABSORB, MOVE_CONFUSE_RAY, MOVE_NONE },
            CALL_TEXT("The chain rattles!\nSomething answers from the deep!", "Die Kette rasselt!\nAus der Tiefe antwortet etwas!"),
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
