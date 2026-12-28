// Groudon kehrt mitten im Kampf zu seiner Urform zurück.
[RAID_PRIMAL_GROUDON] =
{
    // ==== 1. WO ER STEHT
    NAME("Primal Groudon", "Proto-Groudon"),
    .places = { { MAP_CORALIA_ISLE_COAST, 27, 46 } }, // Südküste, wo Land und Meer sich treffen
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 6,
    .showLocked = TRUE,
    .respawnDays = 2,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_GROUDON,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 3,
    .nature = NATURE_ADAMANT,
    .moves = { MOVE_PRECIPICE_BLADES, MOVE_FIRE_PUNCH, MOVE_STONE_EDGE, MOVE_BULK_UP },
    .ivs = { 31, 31, 31, 31, 31, 31 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 200,
    .damageCap = 45,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_PRIMAL,
    .music = MUS_TM_VS_RAID_PRIMAL,
    .auraColor = RGB(31, 8, 3),
    INTRO("The earth splits open!\n{B_OPPONENT_MON1_NAME} has awoken!", "Die Erde reißt auf!\n{B_OPPONENT_MON1_NAME} ist erwacht!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_NORMAL,
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        .breakPercent = 10,
        MESSAGE("Magma rises under the feet\nof {B_OPPONENT_MON1_NAME}!", "Unter {B_OPPONENT_MON1_NAME}\nsteigt Magma auf!"),
        .action =
        {
            MESSAGE("The ground bursts open!\nA fountain of magma!", "Der Boden birst!\nEine Fontäne aus Magma!"),
            .playerDamage = 80,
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
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} hardens its armour\nin the magma!", "{B_OPPONENT_MON1_NAME} härtet seinen Panzer\nim Magma!"),
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The ground shakes!\n{B_OPPONENT_MON1_NAME} reverts to its origin!", "Die Erde bebt! {B_OPPONENT_MON1_NAME}\nkehrt zum Ursprung zurück!"),
                .species = SPECIES_GROUDON_PRIMAL,
                .healPercent = 100,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = BOSS_WEATHER_SUN,
                .terrain = BOSS_TERRAIN_MAGMA,
            },
        },
        {
            .belowHp = 40,
            .holdAtHp = TRUE,
            .action =
            {
                .stats = { [STAT_ATK] = 1, [STAT_DEF] = 1 },
                .moves = { MOVE_NONE, MOVE_HEAT_CRASH },
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 5,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .maxFaints = 4,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RED_ORB, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_L, .count = 3, .chance = 100 },
        { .item = ITEM_MAX_REVIVE, .count = 1, .chance = 60 },
        { .item = ITEM_RARE_CANDY, .count = 3, .chance = 60 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 35 },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 20 },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 5 },
        { .item = ITEM_BIG_NUGGET, .count = 1, .chance = 60, .minTier = RAID_TIER_HARD },
        { .item = ITEM_GOLD_BOTTLE_CAP, .count = 1, .chance = 35, .minTier = RAID_TIER_EXTREME },
    },
    .money = 3000,
    .rolls = 1,
    .bonusTurns = 17,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
