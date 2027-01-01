// Ein Sterndu, groß wie ein Haus. Wächst seine Zacken nach und ruft die Flut.
[RAID_DYNAMAX_STARYU] =
{
    // ==== 1. WO ER STEHT
    NAME("Dynamax Staryu", "Dynamax-Sterndu"),
    .places = { { MAP_CORALIA_ISLE_WEST_BEACH, 9, 12 } }, // am Wasser im Norden des Weststrands
    .look = BOSS_LOOK_DYNAMAX,
    .neededFlag = FLAG_SYS_POKEMON_GET, // erst mit dem Starter aus dem LABOR
    .respawnDays = 1,
    OFFER_TEXT("The red core of a giant STARYU\nblinks up at the clouds.\pDo you want to take it on?",
               "Der rote Kern eines riesigen STERNDU\nblinkt zu den Wolken hinauf.\pWillst du es mit ihm aufnehmen?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_STARYU,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = -1,
    .nature = NATURE_TIMID,
    .heldItem = ITEM_ORAN_BERRY,
    .moves = { MOVE_WATER_GUN, MOVE_SWIFT, MOVE_CONFUSE_RAY },
    .ivs = { 5, 5, 5, 5, 5, 5 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 90,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DYNAMAX,
    .music = MUS_TM_VS_RAID_DYNAMAX,
    .auraColor = RGB(6, 18, 31),
    INTRO("The sea draws back!\n{B_OPPONENT_MON1_NAME} rises up!",
          "Das Meer zieht sich zurück!\n{B_OPPONENT_MON1_NAME} richtet sich auf!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_DYNAMAX,
    .pulse =
    {
        .everyTurns = 3,
        .action =
        {
            MESSAGE("A lost arm grows back\nright away!", "Ein verlorener Zacken wächst\nsofort wieder nach!"),
            .healPercent = 6,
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
                MESSAGE("{B_OPPONENT_MON1_NAME} calls the tide!\nIts core flashes in seven colours!", "{B_OPPONENT_MON1_NAME} ruft die Flut!\nSein Kern blitzt in sieben Farben!"),
                .weather = BOSS_WEATHER_RAIN,
                .weatherTurns = 5,
                .shield = 40,
                .shieldHits = 2,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 1,
    .playerGimmicks = BOSS_GIMMICK_DYNAMAX,
    .simpleAi = TRUE,
    .allowBag = TRUE,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 2), GIFT_ITEM(ITEM_STARDUST, 3), GIFT_ITEM(ITEM_WATER_STONE, 1), GIFT_MONEY(1500) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 2, .chance = 100 },
        { .item = ITEM_STARDUST, .count = 1, .chance = 70 },
        { .item = ITEM_PEARL, .count = 2, .chance = 50 },
        { .item = ITEM_STAR_PIECE, .count = 1, .chance = 15 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 10 },
        { .item = ITEM_MYSTIC_WATER, .count = 1, .chance = 8 },
        { .item = ITEM_COMET_SHARD, .count = 1, .chance = 35, .minTier = RAID_TIER_HARD },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 600,
    .rolls = 1,
    .bonusTurns = 7,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
