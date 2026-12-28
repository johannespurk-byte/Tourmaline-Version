// Albtraum-Traunfugil: kein echtes Totem. Es sitzt im Brunnen von MOOSHAIN und hat zu viele Albträume geschluckt (dev_scripts/tourmaline/island/dream.py).
// Kommt zwischen der PFLANZEN-PRÜFUNG und der ARENA: mindestens Level 15, zwei Helfer. Unlicht reißt die Aura auf.
[TOTEM_NIGHTMARE] =
{
    // ==== 1. WO ES STEHT: im Brunnen, gerufen vom Skript der Geschichte (keine .places)
    NAME("Nightmare Misdreavus", "Albtraum-Traunfugil"),
    .look = BOSS_LOOK_POKEMON,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_MISDREAVUS,
    .tryAgain = TRUE, // wer verliert, bleibt hier und darf es gleich noch einmal versuchen
    .levelMode = BOSS_LEVEL_AT_LEAST,
    .level = 15,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_ORAN_BERRY,
    .moves = { MOVE_HEX, MOVE_PSYBEAM, MOVE_CONFUSE_RAY, MOVE_ASTONISH },
    .ivs = { 20, 20, 20, 20, 20, 20 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 160,
    .aura = { [STAT_SPATK] = 1 },
    .damageCap = 60,
    .weakness = TYPE_DARK,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_NIGHT,
    .music = MUS_TM_VS_TOTEM,
    .auraColor = RGB(16, 6, 26),
    INTRO("Black mist pours out of the well...\n{B_OPPONENT_MON1_NAME} is crying in its sleep!", "Schwarzer Nebel quillt aus dem Brunnen...\n{B_OPPONENT_MON1_NAME} weint im Schlaf!"),
    VICTORY_TEXT("The black mist blows away.\n{B_OPPONENT_MON1_NAME} opens its eyes.", "Der schwarze Nebel verweht.\n{B_OPPONENT_MON1_NAME} öffnet die Augen."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("The nightmares of the village\ncloud your senses!", "Die Albträume des Dorfs\nvernebeln dir die Sinne!"),
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("A nightmare creeps out of the mist!\nYour Pokémon shudders!", "Ein Albtraum kriecht aus dem Nebel!\nDein Pokémon erschaudert!"),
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
                MESSAGE("{B_OPPONENT_MON1_NAME} hides\ndeep in the mist!", "{B_OPPONENT_MON1_NAME} versteckt sich\ntief im Nebel!"),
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
                MESSAGE("The pearls of {B_OPPONENT_MON1_NAME}\nglow pitch-black!", "Die Perlen von {B_OPPONENT_MON1_NAME}\nglühen tiefschwarz!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 30,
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
            .species = SPECIES_GASTLY,
            .levelOffset = -4,
            .nature = NATURE_TIMID,
            .moves = { MOVE_LICK, MOVE_CONFUSE_RAY, MOVE_NONE, MOVE_NONE },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} sobs!\nA bad dream takes shape!", "{B_OPPONENT_MON1_NAME} schluchzt!\nEin böser Traum nimmt Gestalt an!"),
        },
        {
            .species = SPECIES_DUSKULL,
            .levelOffset = -3,
            .nature = NATURE_BOLD,
            .moves = { MOVE_ASTONISH, MOVE_DISABLE, MOVE_NIGHT_SHADE, MOVE_NONE },
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
