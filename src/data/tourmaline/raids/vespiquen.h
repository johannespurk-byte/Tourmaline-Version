// Die Bienenkönigin. Heilt sich an ihrem Schwarm; ihr Stich vergiftet.
[RAID_HIVE_VESPIQUEN] =
{
    // ==== 1. WO ER STEHT
    NAME("Queen Vespiquen", "Königin Honweisel"),
    .places = { { MAP_CORALIA_ISLE_TRAIL, 22, 10 } }, // Blumenlichtung im Norden des Inselwegs
    .look = BOSS_LOOK_DEN,
    .minBadges = 1,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_VESPIQUEN,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_BOLD,
    .heldItem = ITEM_SITRUS_BERRY,
    .moves = { MOVE_ATTACK_ORDER, MOVE_AIR_SLASH, MOVE_POWER_GEM, MOVE_DEFEND_ORDER },
    .ivs = { 10, 10, 10, 10, 10, 10 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 150,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DEN,
    .music = MUS_TM_VS_RAID,
    .auraColor = RGB(31, 22, 4),
    INTRO("A mighty humming fills the den!\n{B_OPPONENT_MON1_NAME} gathers its swarm!",
          "Ein gewaltiges Summen erfüllt den Bau!\n{B_OPPONENT_MON1_NAME} ruft ihren Schwarm!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_NORMAL,
    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("The swarm darts out of the combs!", "Der Schwarm schießt aus den Waben!"),
            .healPercent = 6,
            .playerDamage = 8,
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
                MESSAGE("The swarm forms a wall\naround its queen!", "Der Schwarm bildet eine Mauer\num seine Königin!"),
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 25,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is furious!\nPoison drips from its stinger!",
                        "{B_OPPONENT_MON1_NAME} ist außer sich!\nGift tropft von ihrem Stachel!"),
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
                .playerStatus = BOSS_STATUS_POISON,
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_TOXIC },
            },
        },
    },

    // ==== 6. REGELN
    .stars = 2,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 3), GIFT_ITEM(ITEM_HONEY, 5), GIFT_MONEY(3000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 3, .chance = 100 },
        { .item = ITEM_HYPER_POTION, .count = 1, .chance = 50 },
        { .item = ITEM_REVIVE, .count = 1, .chance = 35 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 20 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 60, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1000,
    .rolls = 1,
    .bonusTurns = 8,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
