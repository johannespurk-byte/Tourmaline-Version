// Stufe 2: die Bienenkönigin. Heilt sich an ihrem Schwarm; ihr Stich vergiftet.
[RAID_HIVE_VESPIQUEN] =
{
    NAME("Queen Vespiquen", "Königin Honweisel"),
    .stars = 2,
    .raidType = RAID_TYPE_NORMAL,
    .species = SPECIES_VESPIQUEN,
    .nature = NATURE_BOLD,
    .heldItem = ITEM_SITRUS_BERRY,
    .auraColor = RGB(31, 22, 4),
    .moves = { MOVE_ATTACK_ORDER, MOVE_AIR_SLASH, MOVE_POWER_GEM, MOVE_DEFEND_ORDER },
    INTRO("A mighty humming fills the den!\n{B_OPPONENT_MON1_NAME} gathers its swarm!",
          "Ein gewaltiges Summen erfüllt den Bau!\n{B_OPPONENT_MON1_NAME} ruft ihren Schwarm!"),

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

    .numStages = 2,
    .stages =
    {
        {
            .belowHp = 60,
            .action =
            {
                MESSAGE("The swarm forms a wall\naround its queen!", "Der Schwarm bildet eine Mauer\num seine Königin!"),
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 25,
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

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 3), GIFT_ITEM(ITEM_HONEY, 5), GIFT_MONEY(3000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
