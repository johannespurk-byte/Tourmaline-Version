// Totem-Frosdedje in der gefrorenen Halle. Trifft hart, hält wenig aus und verschwindet im Schnee. Feuer reißt die Aura auf.
[TOTEM_FROSLASS] =
{
    // ==== 1. WO ES STEHT
    NAME("Totem Froslass", "Totem-Frosdedje"),
    // Zurzeit auf keiner Karte: Auf der Insel gibt es nur das Haupt-Totem. Für eine spätere Prüfung hier den Ort eintragen:
    // .places = { { MAP_..., x, y } },
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 5,
    .showLocked = TRUE,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_FROSLASS,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_TIMID,
    .heldItem = ITEM_FROSLASSITE,
    .moves = { MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY },
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 4, 0, 0, 252, 252, 0 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 220,
    .aura = { [STAT_SPEED] = 1, [STAT_EVASION] = 1 },
    .damageCap = 50,
    .partnerGuard = 20,
    .adapt = 40,
    .weakness = TYPE_FIRE,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_ICE,
    .music = MUS_TM_VS_TOTEM_DEEP,
    .auraColor = RGB(12, 27, 31),
    INTRO("Your breath freezes in the air...\nThe totem {B_OPPONENT_MON1_NAME} floats in!", "Dein Atem gefriert in der Luft...\nDas Totem-{B_OPPONENT_MON1_NAME} schwebt herbei!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} dissolves\ninto glittering snow.", "{B_OPPONENT_MON1_NAME} zerfällt zu\nglitzerndem Schnee."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} blows a kiss...\nand it starts to snow!", "{B_OPPONENT_MON1_NAME} haucht einen Kuss...\nund es beginnt zu schneien!"),
        .weather = BOSS_WEATHER_SNOW,
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("An icy breath sweeps\nthrough the hall!", "Ein eisiger Hauch fegt\ndurch die Halle!"),
            .playerDamage = 8,
            .playerStats = { [STAT_SPEED] = -1 },
        },
    },
    .stages =
    {
        {
            .belowHp = 65,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("Mirrors of ice surround\n{B_OPPONENT_MON1_NAME}!", "Spiegel aus Eis umgeben\n{B_OPPONENT_MON1_NAME}!"),
                .shield = 50,
                .shieldHits = 2,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("The northern lights obey\n{B_OPPONENT_MON1_NAME}!", "Das Polarlicht gehorcht\n{B_OPPONENT_MON1_NAME}!"),
                .weather = BOSS_WEATHER_AURORA,
                .clearPlayerBoosts = TRUE,
                .shield = 40,
                .shieldHits = 2,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("A cold beyond all winters!\n{B_OPPONENT_MON1_NAME} casts off its veil!", "Eine Kälte jenseits aller Winter!\n{B_OPPONENT_MON1_NAME} legt den Schleier ab!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 50,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .moves = { MOVE_BLIZZARD },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 3,
    .turnsBetweenCalls = 2,
    .partners =
    {
        {
            .species = SPECIES_GLALIE,
            .levelOffset = -2,
            .nature = NATURE_ADAMANT,
            .moves = { MOVE_ICE_SHARD, MOVE_CRUNCH, MOVE_HEADBUTT, MOVE_ICY_WIND },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} hums a song.\nThe ice is cracking!", "{B_OPPONENT_MON1_NAME} summt ein Lied.\nDas Eis knackt!"),
        },
        {
            .species = SPECIES_DUSCLOPS,
            .levelOffset = -2,
            .nature = NATURE_CALM,
            .heldItem = ITEM_EVIOLITE,
            .moves = { MOVE_NIGHT_SHADE, MOVE_PAIN_SPLIT, MOVE_ICE_BEAM, MOVE_WILL_O_WISP },
        },
        {
            .species = SPECIES_SEALEO,
            .levelOffset = -2,
            .nature = NATURE_MODEST,
            .moves = { MOVE_AURORA_BEAM, MOVE_ENCORE, MOVE_BUBBLE_BEAM, MOVE_YAWN },
            .hpPercent = 140,
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
