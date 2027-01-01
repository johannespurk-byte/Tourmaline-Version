// Der bemooste Tempelwächter. Hinter seinem Panzer ist fast nichts zu machen: erst den Panzer brechen!
[RAID_TEMPLE_LAIRON] =
{
    // ==== 1. WO ER STEHT
    NAME("Eternia Lairon", "Eternia-Stollrak"),
    .places = { { MAP_MOSSGROVE, 22, 33 } }, // Lichtung im Süden von MOOSHAIN
    .look = BOSS_LOOK_DEN,
    .minBadges = 1,
    .showLocked = TRUE,
    .respawnDays = 1,
    OFFER_TEXT("A LAIRON covered in moss guards\nthe clearing like a temple.\pDo you want to take it on?",
               "Ein bemoostes STOLLRAK bewacht\ndie Lichtung wie einen Tempel.\pWillst du es mit ihm aufnehmen?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_LAIRON_ETERNIA,
    .levelMode = BOSS_LEVEL_PARTY,
    .nature = NATURE_IMPISH,
    .heldItem = ITEM_SITRUS_BERRY,
    .abilityNum = 2,
    .moves = { MOVE_ROCK_TOMB, MOVE_RAZOR_LEAF, MOVE_HEADBUTT, MOVE_IRON_DEFENSE },
    .ivs = { 10, 10, 10, 10, 10, 10 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 130,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DEN,
    .music = MUS_TM_VS_RAID,
    .auraColor = RGB(9, 27, 10),
    INTRO("The old signs light up!\n{B_OPPONENT_MON1_NAME} blocks the way!",
          "Die alten Zeichen leuchten auf!\n{B_OPPONENT_MON1_NAME} versperrt den Weg!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_NORMAL,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} digs its claws in\nbehind its armour of stone!", "{B_OPPONENT_MON1_NAME} stemmt sich\nhinter seinen Panzer aus Stein!"),
        .shield = 60,
        .shieldHits = 3,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME} lowers its head.\nThe ground is rumbling!", "{B_OPPONENT_MON1_NAME} senkt den Kopf.\nDer Boden grollt!"),
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} breaks through\nlike an avalanche!", "{B_OPPONENT_MON1_NAME} bricht durch\nwie eine Lawine!"),
            .playerDamage = 40,
            .playerStats = { [STAT_DEF] = -1 },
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
                MESSAGE("Moss grows over the whole clearing!", "Moos überzieht die ganze Lichtung!"),
                .terrain = BOSS_TERRAIN_GRASSY,
                .terrainTurns = 5,
                .healPercent = 10,
            },
        },
        {
            .belowHp = 25,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} throws its armour off!\nNow it is fast!", "{B_OPPONENT_MON1_NAME} wirft den Panzer ab!\nJetzt ist es schnell!"),
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 2, [STAT_DEF] = -1 },
            },
        },
    },

    // ==== 6. REGELN
    .stars = 2,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 3), GIFT_ITEM(ITEM_HARD_STONE, 1), GIFT_ITEM(ITEM_MIRACLE_SEED, 1), GIFT_MONEY(3000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 3, .chance = 100 },
        { .item = ITEM_HYPER_POTION, .count = 1, .chance = 50 },
        { .item = ITEM_BIG_MUSHROOM, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 20 },
        { .item = ITEM_LEAF_STONE, .count = 1, .chance = 15 },
        { .item = ITEM_EVIOLITE, .count = 1, .chance = 25, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ROCKY_HELMET, .count = 1, .chance = 25, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1000,
    .rolls = 1,
    .bonusTurns = 9,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
