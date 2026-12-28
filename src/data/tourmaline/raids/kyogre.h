// Kyogre, das Gegenstück. Der Pulsschlag des Meeres trifft alle drei Runden.
[RAID_PRIMAL_KYOGRE] =
{
    // ==== 1. WO ER STEHT
    NAME("Primal Kyogre", "Proto-Kyogre"),
    .places = { { MAP_PALMERA_BEACH, 15, 14 } }, // Nordufer des Strands
    .look = BOSS_LOOK_POKEMON,
    .minBadges = 6,
    .showLocked = TRUE,
    .respawnDays = 2,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_KYOGRE,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 3,
    .nature = NATURE_MODEST,
    .moves = { MOVE_ORIGIN_PULSE, MOVE_ICE_BEAM, MOVE_THUNDER, MOVE_CALM_MIND },
    .ivs = { 31, 31, 31, 31, 31, 31 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 200,
    .damageCap = 45,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_PRIMAL,
    .music = MUS_TM_VS_RAID_PRIMAL,
    .auraColor = RGB(4, 12, 31),
    INTRO("The sea rises like a wall!\n{B_OPPONENT_MON1_NAME} has awoken!", "Das Meer steht auf wie eine Wand!\n{B_OPPONENT_MON1_NAME} ist erwacht!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_NORMAL,
    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("A great wave crashes down!", "Eine gewaltige Welle bricht herein!"),
            .playerDamage = 10,
        },
    },
    .charge =
    {
        .everyTurns = 6,
        .firstTurn = 5,
        .breakPercent = 10,
        MESSAGE("The sea draws back...\n{B_OPPONENT_MON1_NAME} calls the flood!", "Das Meer zieht sich zurück...\n{B_OPPONENT_MON1_NAME} ruft die Flut!"),
        .action =
        {
            MESSAGE("The flood comes!\nWater as far as the eye can see!", "Die Flut kommt!\nWasser, so weit das Auge reicht!"),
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
                MESSAGE("A whirl of water closes\naround {B_OPPONENT_MON1_NAME}!", "Ein Wasserwirbel schließt sich\num {B_OPPONENT_MON1_NAME}!"),
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The depths are glowing!\n{B_OPPONENT_MON1_NAME} reverts to its origin!", "Die Tiefe leuchtet! {B_OPPONENT_MON1_NAME}\nkehrt zum Ursprung zurück!"),
                .species = SPECIES_KYOGRE_PRIMAL,
                .healPercent = 100,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = BOSS_WEATHER_RAIN,
            },
        },
        {
            .belowHp = 40,
            .holdAtHp = TRUE,
            .action =
            {
                .stats = { [STAT_SPATK] = 1, [STAT_SPDEF] = 1 },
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
    .rewards = { GIFT_ITEM(ITEM_BLUE_ORB, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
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
