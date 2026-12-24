// Totem-Seedraking im versunkenen Tempel. Schnell im Regen. Feen-Attacken reißen die Aura auf.
[TOTEM_KINGDRA] =
{
    NAME("Totem Kingdra", "Totem-Seedraking"),
    .species = SPECIES_KINGDRA,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_KINGDRANITE,
    .ability = ABILITY_SWIFT_SWIM,
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 4, 0, 0, 252, 252, 0 },
    .moves = { MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_FOCUS_ENERGY },
    .hpPercent = 180,

    .aura = { [STAT_SPATK] = 1, [STAT_SPDEF] = 1 },
    .auraColor = RGB(4, 16, 31),
    .damageCap = 60,
    .partnerGuard = 20,
    .adapt = 30,
    .weakness = TYPE_FAIRY,

    .arena = TOTEM_ARENA_SEA,
    .music = MUS_TM_VS_TOTEM_DEEP,
    INTRO("Something stirs in the depths...\nThe totem {B_OPPONENT_MON1_NAME} emerges!", "In der Tiefe regt sich etwas...\nDas Totem-{B_OPPONENT_MON1_NAME} taucht auf!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} sinks back\ninto the silent deep.", "{B_OPPONENT_MON1_NAME} sinkt zurück\nin die stille Tiefe."),

    .hasOpening = TRUE,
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

    .numStages = 2,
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

    .hasRage = TRUE,
    .rage = { .stats = { [STAT_SPEED] = 1 } },

    .maxCalls = 3,
    .numPartners = 3,
    .partners =
    {
        {
            .species = SPECIES_SEADRA,
            .nature = NATURE_MODEST,
            .moves = { MOVE_WATER_PULSE, MOVE_SMOKESCREEN, MOVE_TWISTER, MOVE_ICE_BEAM },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} sends a wave\ninto the deep!", "{B_OPPONENT_MON1_NAME} schickt eine Welle\nin die Tiefe!"),
        },
        {
            .species = SPECIES_LANTURN,
            .nature = NATURE_CALM,
            .moves = { MOVE_THUNDER_WAVE, MOVE_DISCHARGE, MOVE_BUBBLE_BEAM, MOVE_CONFUSE_RAY },
            .aura = { [STAT_SPDEF] = 1 },
        },
        {
            .species = SPECIES_PELIPPER,
            .nature = NATURE_BOLD,
            .ability = ABILITY_DRIZZLE,
            .moves = { MOVE_AIR_SLASH, MOVE_TAILWIND, MOVE_ROOST, MOVE_WATER_PULSE },
        },
    },
},
