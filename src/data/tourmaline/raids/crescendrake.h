// Mega-Crescendrake. Sein Lied wird mit jeder Phase lauter.
[RAID_MEGA_CRESCENDRAKE] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Crescendrake", "Mega-Crescendrake"),
    .places = { { MAP_MOSSGROVE, 22, 33 } }, // Lichtung im Süden von MOOSHAIN
    .look = BOSS_LOOK_MEGA,
    .minBadges = 6,
    .showLocked = TRUE,
    .respawnDays = 2,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_CRESCENDRAKE,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 3,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_CRESCENDRAKITE,
    .moves = { MOVE_BOOMBURST, MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_CALM_MIND },
    .ivs = { 31, 31, 31, 31, 31, 31 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 200,
    .damageCap = 45,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(28, 9, 26),
    INTRO("Pianissimo...\n{B_OPPONENT_MON1_NAME} starts its song!", "Pianissimo...\n{B_OPPONENT_MON1_NAME} beginnt sein Lied!"),
    VICTORY_TEXT("The last note fades away...", "Der letzte Ton verklingt..."),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .charge =
    {
        .everyTurns = 4,
        .breakPercent = 12,
        MESSAGE("Crescendo! The song of\n{B_OPPONENT_MON1_NAME} swells!", "Crescendo! Das Lied von\n{B_OPPONENT_MON1_NAME} schwillt an!"),
        .action =
        {
            MESSAGE("Fortissimo!\nThe temple walls are shaking!", "Fortissimo!\nDie Tempelwände erzittern!"),
            .playerDamage = 75,
            .playerDeadly = TRUE,
            .playerStats = { [STAT_SPDEF] = -1 },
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
                MESSAGE("Mezzoforte!\n{B_OPPONENT_MON1_NAME} sings louder!", "Mezzoforte!\n{B_OPPONENT_MON1_NAME} singt lauter!"),
                .stats = { [STAT_SPATK] = 1 },
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("Forte!\nThe echo turns into a wall!", "Forte!\nDas Echo wird zur Mauer!"),
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("A pause... and then\nthe grand finale!", "Eine Pause... und dann\ndas große Finale!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
            },
        },
        {
            .belowHp = 40,
            .holdAtHp = TRUE,
            .action =
            {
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
    .rewards = { GIFT_ITEM(ITEM_CRESCENDRAKITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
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
