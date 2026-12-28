// Ein Tera-Raid. Lapras wechselt von Eis zu Wasser und zuletzt zu Fee.
[RAID_TERA_LAPRAS] =
{
    // ==== 1. WO ER STEHT
    NAME("Tera Lapras", "Tera-Lapras"),
    .places = { { MAP_PALMERA_BEACH, 34, 38 } }, // stille Bucht im Südosten des Strands
    .look = BOSS_LOOK_TERA,
    .minBadges = 2,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_LAPRAS,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_LEFTOVERS,
    .moves = { MOVE_ICE_BEAM, MOVE_SURF, MOVE_CONFUSE_RAY, MOVE_THUNDERBOLT },
    .ivs = { 15, 15, 15, 15, 15, 15 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 180,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_TERA,
    .music = MUS_TM_VS_RAID_TERA,
    .auraColor = RGB(5, 25, 31),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_ICE,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} sings, and the\nair begins to freeze!", "{B_OPPONENT_MON1_NAME} singt, und die\nLuft beginnt zu gefrieren!"),
        .weather = BOSS_WEATHER_SNOW,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME} takes a deep breath\nfor its song of ice!", "{B_OPPONENT_MON1_NAME} holt tief Luft\nfür seinen Gesang aus Eis!"),
        .action =
        {
            MESSAGE("The song of {B_OPPONENT_MON1_NAME}\nfreezes the whole cave!", "Der Gesang von {B_OPPONENT_MON1_NAME}\nlässt die ganze Höhle gefrieren!"),
            .playerDamage = 45,
            .playerStats = { [STAT_SPEED] = -1 },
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
            .belowHp = 65,
            .holdAtHp = TRUE,
            .action =
            {
                .teraType = TYPE_WATER,
                .weather = BOSS_WEATHER_RAIN,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                .teraType = TYPE_FAIRY,
                .healPercent = 15,
                .cureStatus = TRUE,
                .terrain = BOSS_TERRAIN_MISTY,
                .stats = { [STAT_SPATK] = 1 },
                .moves = { MOVE_MOONBLAST },
            },
        },
    },

    // ==== 6. REGELN
    .stars = 2,
    .playerGimmicks = BOSS_GIMMICK_TERA,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 4), GIFT_ITEM(ITEM_MYSTIC_WATER, 1), GIFT_ITEM(ITEM_NEVER_MELT_ICE, 1), GIFT_MONEY(5000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_M, .count = 2, .chance = 100 },
        { .item = ITEM_REVIVE, .count = 2, .chance = 50 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 25 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 35 },
        { .item = ITEM_PP_UP, .count = 1, .chance = 15 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 40, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 50, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1500,
    .rolls = 1,
    .bonusTurns = 10,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
