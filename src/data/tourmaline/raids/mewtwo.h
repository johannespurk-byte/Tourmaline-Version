// Der schwerste Raid. Mewtu, dann Mega-Mewtu Y in einer verdrehten Welt.
[RAID_MEGA_MEWTWO] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Mewtwo", "Mega-Mewtu"),
    .places = { { MAP_CORALIA_ISLE_TRAIL, 37, 5 } }, // am See über dem Wasserfall, nur mit SURFER und KASKADE
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 8,
    .showLocked = TRUE,
    .respawnDays = 3,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_MEWTWO,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 4,
    .nature = NATURE_TIMID,
    .heldItem = ITEM_MEWTWONITE_Y,
    .moves = { MOVE_PSYSTRIKE, MOVE_AURA_SPHERE, MOVE_ICE_BEAM, MOVE_CALM_MIND },
    .ivs = { 31, 31, 31, 31, 31, 31 },
    .evs = { 0, 0, 0, 252, 252, 0 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 230,
    .damageCap = 40,
    .immune = BOSS_IMMUNE_STATUS,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(24, 6, 29),
    INTRO("Your thoughts are no longer yours...\n{B_OPPONENT_MON1_NAME} is waiting!", "Deine Gedanken gehören nicht mehr dir...\n{B_OPPONENT_MON1_NAME} erwartet dich!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} looks at you...\nand nods.", "{B_OPPONENT_MON1_NAME} sieht dich an...\nund nickt."),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} bends the\nspace around it!", "{B_OPPONENT_MON1_NAME} verbiegt den\nRaum um sich herum!"),
        .terrain = BOSS_TERRAIN_PSYCHIC,
        .shield = 50,
        .shieldHits = 3,
    },
    .pulse =
    {
        .everyTurns = 6,
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} reads your mind!", "{B_OPPONENT_MON1_NAME} liest deine Gedanken!"),
            .clearPlayerBoosts = TRUE,
            .clearDrops = TRUE,
        },
    },
    .charge =
    {
        .everyTurns = 4,
        .firstTurn = 3,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} forms a sphere\nof pure thought!", "{B_OPPONENT_MON1_NAME} formt eine Kugel\naus reinen Gedanken!"),
        .action =
        {
            MESSAGE("The sphere implodes!\nThe world goes silent!", "Die Kugel stürzt in sich zusammen!\nDie Welt verstummt!"),
            .playerDamage = 90,
            .playerDeadly = TRUE,
        },
    },
    .stun =
    {
        .moves = 1,
        .onShatter = TRUE,
        .onInterrupt = TRUE,
        .extraDamage = 50,
        .stats = { [STAT_DEF] = -1, [STAT_SPDEF] = -1 },
    },
    .stages =
    {
        {
            .belowHp = 60,
            .holdAtHp = TRUE,
            .action =
            {
                .stats = { [STAT_SPATK] = 1 },
                .playerStats = { [STAT_SPDEF] = -1 },
            },
        },
        {
            .belowHp = 25,
            .holdAtHp = TRUE,
            .action =
            {
                .room = BOSS_ROOM_MAGIC,
                .shield = 60,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("“I was born to be the strongest!”\n{B_OPPONENT_MON1_NAME} breaks its limits!", "“Ich wurde als der Stärkste geboren!”\n{B_OPPONENT_MON1_NAME} sprengt seine Grenzen!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .clearDrops = TRUE,
            },
        },
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                .stats = { [STAT_SPEED] = 1, [STAT_SPDEF] = 1 },
                .clearPlayerBoosts = TRUE,
                .shield = 60,
                .shieldHits = 5,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 5,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .maxFaints = 4,
    .catchMode = BOSS_CATCH_GUARANTEED,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_MEWTWONITE_Y, 1), GIFT_ITEM(ITEM_MEWTWONITE_X, 1), GIFT_ITEM(ITEM_RARE_CANDY, 20), GIFT_MONEY(50000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_XL, .count = 2, .chance = 100 },
        { .item = ITEM_MAX_REVIVE, .count = 2, .chance = 60 },
        { .item = ITEM_RARE_CANDY, .count = 5, .chance = 60 },
        { .item = ITEM_BOTTLE_CAP, .count = 2, .chance = 50 },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 15 },
        { .item = ITEM_GOLD_BOTTLE_CAP, .count = 1, .chance = 10 },
        { .item = ITEM_BIG_NUGGET, .count = 1, .chance = 80, .minTier = RAID_TIER_HARD },
        { .item = ITEM_MASTER_BALL, .count = 1, .chance = 5, .minTier = RAID_TIER_EXTREME },
    },
    .money = 3500,
    .rolls = 1,
    .bonusTurns = 20,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
