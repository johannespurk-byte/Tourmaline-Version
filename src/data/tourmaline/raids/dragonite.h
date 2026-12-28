// Ein Tera-Raid mit drei Tera-Typen, zuletzt Stellar.
[RAID_TERA_DRAGONITE] =
{
    // ==== 1. WO ER STEHT
    NAME("Tera Dragonite", "Tera-Dragoran"),
    .places = { { MAP_CORALIA_ISLE_SOUTH_BEACH, 8, 5 } }, // einsame Landspitze ganz im Westen
    .look = BOSS_LOOK_TERA,
    .minBadges = 5,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_DRAGONITE,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 2,
    .nature = NATURE_ADAMANT,
    .abilityNum = 2,
    .moves = { MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 270,
    .damageCap = 50,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_TERA,
    .music = MUS_TM_VS_RAID_TERA,
    .auraColor = RGB(5, 25, 31),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_NORMAL,
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} rises high up\nand gathers the storm!", "{B_OPPONENT_MON1_NAME} steigt hoch auf\nund sammelt den Sturm!"),
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} comes crashing down\nlike a meteor!", "{B_OPPONENT_MON1_NAME} stürzt wie ein\nMeteor herab!"),
            .playerDamage = 70,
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
            .belowHp = 70,
            .holdAtHp = TRUE,
            .action =
            {
                .teraType = TYPE_FLYING,
                .weather = BOSS_WEATHER_THUNDERSTORM,
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_BRAVE_BIRD },
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .belowHp = 35,
            .holdAtHp = TRUE,
            .action =
            {
                .clearDrops = TRUE,
                .cureStatus = TRUE,
                .clearPlayerBoosts = TRUE,
                .stats = { [STAT_ATK] = 1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} shines in\nall colours at once!", "{B_OPPONENT_MON1_NAME} erstrahlt in\nallen Farben zugleich!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .teraType = TYPE_STELLAR,
                .healPercent = 40,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
                .shield = 50,
                .shieldHits = 3,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 4,
    .playerGimmicks = BOSS_GIMMICK_TERA,
    .maxFaints = 5,
    .catchMode = BOSS_CATCH_NONE,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_DRAGON_SCALE, 1), GIFT_MONEY(20000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_L, .count = 2, .chance = 100 },
        { .item = ITEM_MAX_REVIVE, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 2, .chance = 60 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 20 },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 10 },
        { .item = ITEM_BIG_NUGGET, .count = 1, .chance = 50, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 2500,
    .rolls = 1,
    .bonusTurns = 14,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
