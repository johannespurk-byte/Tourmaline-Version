// Der Trainings-Raid. Hier ist der Beutel erlaubt.
[RAID_TRAINING_AUDINO] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Audino", "Mega-Ohrdoch"),
    .places = { { MAP_PALMERA, 39, 33 } }, // Wiese hinter den Hütten von PALMERA
    .look = BOSS_LOOK_MEGA,
    .neededFlag = FLAG_SYS_POKEMON_GET, // erst mit dem Starter aus dem LABOR
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_AUDINO,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = -2,
    .nature = NATURE_HARDY,
    .heldItem = ITEM_AUDINITE,
    .moves = { MOVE_POUND, MOVE_GROWL },
    .ivs = { 5, 5, 5, 5, 5, 5 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 120,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(22, 9, 31),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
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
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} refuses to fall!\nA bright aura surrounds it!",
                        "{B_OPPONENT_MON1_NAME} gibt nicht auf!\nEine helle Aura umgibt es!"),
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .stats = { [STAT_SPATK] = 1 },
                .moves = { MOVE_NONE, MOVE_DISARMING_VOICE },
                .shield = 40,
                .shieldHits = 2,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 1,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .simpleAi = TRUE,
    .allowBag = TRUE,
    .catchMode = BOSS_CATCH_NONE,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 2), GIFT_ITEM(ITEM_SUPER_POTION, 3), GIFT_MONEY(1000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 2, .chance = 100 },
        { .item = ITEM_SUPER_POTION, .count = 1, .chance = 60 },
        { .item = ITEM_REVIVE, .count = 1, .chance = 25 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 10 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 60, .minTier = RAID_TIER_HARD },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 500,
    .rolls = 1,
    .bonusTurns = 6,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
