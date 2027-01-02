// Dynamax-Mamutel auf dem GIPFEL. Nach dem 2. ORDEN der schwerste Raid der Insel.
[RAID_DYNAMAX_MAMOSWINE] =
{
    // ==== 1. WO ER STEHT
    NAME("Dynamax Mamoswine", "Dynamax-Mamutel"),
    .places = { { MAP_FROSTHORN_SUMMIT, 43, 17 } }, // im Osten des GIPFELS
    .look = BOSS_LOOK_DYNAMAX,
    .minBadges = 2,
    .showLocked = TRUE,
    .respawnDays = 1,
    OFFER_TEXT("Tusks as long as ships stick out\nof the clouds over the summit.\pDo you want to take it on?",
               "Stoßzähne, lang wie Schiffe, ragen\naus den Wolken über dem Gipfel.\pWillst du es mit ihm aufnehmen?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_MAMOSWINE,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 1,
    .nature = NATURE_ADAMANT,
    .heldItem = ITEM_LEFTOVERS,
    .moves = { MOVE_ICE_FANG, MOVE_BULLDOZE, MOVE_ANCIENT_POWER, MOVE_ICE_SHARD },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 150,
    .damageCap = 60,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DYNAMAX,
    .music = MUS_TM_VS_RAID_DYNAMAX,
    .auraColor = RGB(26, 17, 10),
    INTRO("The clouds tear apart!\n{B_OPPONENT_MON1_NAME} looks down on you!",
          "Die Wolken reißen auf!\n{B_OPPONENT_MON1_NAME} sieht auf dich herab!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_DYNAMAX,
    .opening =
    {
        MESSAGE("Every step of {B_OPPONENT_MON1_NAME}\nmakes the FROSTHORN shake!", "Jeder Schritt von {B_OPPONENT_MON1_NAME}\nlässt das FROSTHORN beben!"),
        .shield = 40,
        .shieldHits = 3,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME} lifts a foot.\nIt grows dark above you!", "{B_OPPONENT_MON1_NAME} hebt einen Fuß.\nÜber dir wird es dunkel!"),
        .action =
        {
            MESSAGE("The foot comes down!\nThe ground jumps!", "Der Fuß kommt herunter!\nDer Boden macht einen Satz!"),
            .playerDamage = 50,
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
            .belowHp = 65,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} trumpets!\nA snowstorm answers!", "{B_OPPONENT_MON1_NAME} trompetet!\nEin Schneesturm antwortet!"),
                .weather = BOSS_WEATHER_SNOW,
                .shield = 45,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("The oldest ice of the isle\ncracks under {B_OPPONENT_MON1_NAME}!", "Unter {B_OPPONENT_MON1_NAME} kracht\ndas älteste Eis der Insel!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 15,
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
                .shield = 35,
                .shieldHits = 2,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 4,
    .playerGimmicks = BOSS_GIMMICK_DYNAMAX,
    .maxFaints = 5,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_SOFT_SAND, 1), GIFT_MONEY(9000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_M, .count = 4, .chance = 100 },
        { .item = ITEM_MAX_POTION, .count = 1, .chance = 50 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 2, .chance = 50 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 15 },
        { .item = ITEM_ASSAULT_VEST, .count = 1, .chance = 25, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 25, .minTier = RAID_TIER_EXTREME },
    },
    .money = 2000,
    .rolls = 1,
    .bonusTurns = 12,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
