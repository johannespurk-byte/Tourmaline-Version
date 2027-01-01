// Totem-Seedraking im versunkenen Tempel. Schnell im Regen. Feen-Attacken reißen die Aura auf.
[TOTEM_KINGDRA] =
{
    // ==== 1. WO ES STEHT
    NAME("Totem Kingdra", "Totem-Seedraking"),
    // Zurzeit auf keiner Karte: Auf der Insel gibt es nur das Haupt-Totem. Für eine spätere Prüfung hier den Ort eintragen:
    // .places = { { MAP_..., x, y } },
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 3,
    .showLocked = TRUE,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_KINGDRA,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_KINGDRANITE,
    .ability = ABILITY_SWIFT_SWIM,
    .moves = { MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_FOCUS_ENERGY },
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 4, 0, 0, 252, 252, 0 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 180,
    .aura = { [STAT_SPATK] = 1, [STAT_SPDEF] = 1 },
    .damageCap = 60,
    .partnerGuard = 20,
    .adapt = 30,
    .weakness = TYPE_FAIRY,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_SEA,
    .music = MUS_TM_VS_TOTEM_DEEP,
    .auraColor = RGB(4, 16, 31),
    INTRO("Something stirs in the depths...\nThe totem {B_OPPONENT_MON1_NAME} emerges!", "In der Tiefe regt sich etwas...\nDas Totem-{B_OPPONENT_MON1_NAME} taucht auf!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} sinks back\ninto the silent deep.", "{B_OPPONENT_MON1_NAME} sinkt zurück\nin die stille Tiefe."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} yawns, and a\nwhirlpool stirs the sea!", "{B_OPPONENT_MON1_NAME} gähnt, und ein\nStrudel wühlt das Meer auf!"),
        .weather = BOSS_WEATHER_RAIN,
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("The whirlpool drags at you!", "Der Strudel zerrt an dir!"),
            .playerDamage = 8,
            .playerStats = { [STAT_ACC] = -1 },
        },
    },
    .stages =
    {
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("A dome of water closes\nover {B_OPPONENT_MON1_NAME}!", "Eine Kuppel aus Wasser schließt\nsich über {B_OPPONENT_MON1_NAME}!"),
                .shield = 40,
                .shieldHits = 3,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The dragon of the deep awakens!\nThe sea is boiling!", "Der Drache der Tiefe erwacht!\nDas Meer brodelt!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .moves = { MOVE_HYDRO_PUMP, MOVE_NONE, MOVE_NONE, MOVE_DRACO_METEOR },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 3,
    .turnsBetweenCalls = 1,
    .rage = { .stats = { [STAT_SPEED] = 1 } },
    .partners =
    {
        {
            .species = SPECIES_SEADRA,
            .levelOffset = -2,
            .nature = NATURE_MODEST,
            .moves = { MOVE_WATER_PULSE, MOVE_SMOKESCREEN, MOVE_TWISTER, MOVE_ICE_BEAM },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} sends a wave\ninto the deep!", "{B_OPPONENT_MON1_NAME} schickt eine Welle\nin die Tiefe!"),
        },
        {
            .species = SPECIES_LANTURN,
            .levelOffset = -2,
            .nature = NATURE_CALM,
            .moves = { MOVE_THUNDER_WAVE, MOVE_DISCHARGE, MOVE_BUBBLE_BEAM, MOVE_CONFUSE_RAY },
            .aura = { [STAT_SPDEF] = 1 },
        },
        {
            .species = SPECIES_PELIPPER,
            .levelOffset = -2,
            .nature = NATURE_BOLD,
            .ability = ABILITY_DRIZZLE,
            .moves = { MOVE_AIR_SLASH, MOVE_TAILWIND, MOVE_ROOST, MOVE_WATER_PULSE },
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
