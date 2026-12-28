// Gigadynamax-Relaxo. Langsam, aber nach jedem Bissen kommt es wieder zu Kräften.
[RAID_GMAX_SNORLAX] =
{
    // ==== 1. WO ER STEHT
    NAME("Gigantamax Snorlax", "Gigadynamax-Relaxo"),
    .places = { { MAP_PALMERA, 31, 43 } }, // liegt auf der Wiese im Süden von PALMERA
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 2,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_SNORLAX,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_ADAMANT,
    .moves = { MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_HIGH_HORSEPOWER, MOVE_HEAVY_SLAM },
    .ivs = { 15, 15, 15, 15, 15, 15 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 140,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DYNAMAX,
    .music = MUS_TM_VS_RAID_DYNAMAX,
    .auraColor = RGB(31, 5, 12),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_DYNAMAX,
    .gigantamax = TRUE,
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} picks a berry\nfrom its belly and eats it!", "{B_OPPONENT_MON1_NAME} pflückt sich eine Beere\nvom Bauch und frisst sie!"),
            .healPercent = 8,
            .cureStatus = TRUE,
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
                MESSAGE("{B_OPPONENT_MON1_NAME} yawns...\nThe ground is trembling!", "{B_OPPONENT_MON1_NAME} gähnt...\nDer Boden bebt!"),
                .terrain = BOSS_TERRAIN_GRASSY,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 25,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is hungry!\nNow it gets serious!", "{B_OPPONENT_MON1_NAME} hat Hunger!\nJetzt macht es Ernst!"),
                .stats = { [STAT_ATK] = 2 },
                .clearPlayerBoosts = TRUE,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 2,
    .playerGimmicks = BOSS_GIMMICK_DYNAMAX,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 4), GIFT_ITEM(ITEM_LEFTOVERS, 1), GIFT_MONEY(5000) },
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
