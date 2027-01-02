// Mega-Rexblisar auf dem SCHNEEFELD: ein Hügel, der aufsteht. FEUER bricht seinen Schnee.
[RAID_MEGA_ABOMASNOW] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Abomasnow", "Mega-Rexblisar"),
    .places = { { MAP_FROSTHORN_SNOWFIELD, 51, 19 } }, // im Osten des SCHNEEFELDS
    .look = BOSS_LOOK_MEGA,
    .minBadges = 1,
    .showLocked = TRUE,
    .respawnDays = 1,
    OFFER_TEXT("A hill of snow is breathing.\nTwo eyes are looking at you.\pDo you want to wake it up?",
               "Ein Hügel aus Schnee atmet.\nZwei Augen sehen dich an.\pWillst du ihn wecken?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_ABOMASNOW,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 0,
    .nature = NATURE_QUIET,
    .heldItem = ITEM_ABOMASITE,
    .moves = { MOVE_ICE_PUNCH, MOVE_RAZOR_LEAF, MOVE_ICE_SHARD, MOVE_STOMP },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 140,
    .damageCap = 60,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(20, 30, 26),
    INTRO("The hill stands up!\n{B_OPPONENT_MON1_NAME} shakes off the snow!",
          "Der Hügel steht auf!\n{B_OPPONENT_MON1_NAME} schüttelt den Schnee ab!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} calls the winter!", "{B_OPPONENT_MON1_NAME} ruft den Winter!"),
        .weather = BOSS_WEATHER_SNOW,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME} rolls a ball of snow.\nIt is as big as a house!", "{B_OPPONENT_MON1_NAME} rollt eine Schneekugel.\nSie ist so groß wie ein Haus!"),
        .action =
        {
            MESSAGE("The avalanche comes down!", "Die Lawine geht nieder!"),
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
            .belowHp = 60,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("Fir trees grow out of the snow\naround {B_OPPONENT_MON1_NAME}!", "Rund um {B_OPPONENT_MON1_NAME}\nwachsen Tannen aus dem Schnee!"),
                .shield = 45,
                .shieldHits = 3,
                .healPercent = 10,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The stone in its fur lights up!\n{B_OPPONENT_MON1_NAME} becomes the mountain itself!", "Der Stein in seinem Fell leuchtet!\n{B_OPPONENT_MON1_NAME} wird selbst zum Berg!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .shield = 30,
                .shieldHits = 2,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 3,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .maxFaints = 0,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_ABOMASITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 3), GIFT_MONEY(6000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_M, .count = 2, .chance = 100 },
        { .item = ITEM_HYPER_POTION, .count = 2, .chance = 50 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 30 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 35 },
        { .item = ITEM_ICE_STONE, .count = 1, .chance = 20 },
        { .item = ITEM_ICY_ROCK, .count = 1, .chance = 30, .minTier = RAID_TIER_HARD },
        { .item = ITEM_LIFE_ORB, .count = 1, .chance = 20, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1600,
    .rolls = 1,
    .bonusTurns = 10,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
