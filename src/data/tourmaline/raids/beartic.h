// Tera-Siberio auf dem HANG des FROSTHORNS: außen Eis, innen ein Kristall aus Wasser.
[RAID_TERA_BEARTIC] =
{
    // ==== 1. WO ER STEHT
    NAME("Tera Beartic", "Tera-Siberio"),
    .places = { { MAP_FROSTHORN, 39, 9 } }, // oben am HANG, kurz vor dem Schnee
    .look = BOSS_LOOK_TERA,
    .minBadges = 1,
    .showLocked = TRUE,
    .respawnDays = 1,
    OFFER_TEXT("A BEARTIC made of crystal is fishing\nin a hole in the ground.\pDo you want to take it on?",
               "Ein SIBERIO aus Kristall angelt\nin einem Loch im Boden.\pWillst du es mit ihm aufnehmen?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_BEARTIC,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 0,
    .nature = NATURE_ADAMANT,
    .heldItem = ITEM_SITRUS_BERRY,
    .moves = { MOVE_ICE_PUNCH, MOVE_AQUA_JET, MOVE_SLASH, MOVE_CHARM },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 140,
    .damageCap = 0,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_TERA,
    .music = MUS_TM_VS_RAID_TERA,
    .auraColor = RGB(8, 18, 31),
    INTRO("The air glitters blue!\n{B_OPPONENT_MON1_NAME} stands up on its hind legs!",
          "Die Luft glitzert blau!\n{B_OPPONENT_MON1_NAME} stellt sich auf die Hinterbeine!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_WATER,
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} shakes the ice out of its fur.\nIt starts to rain!", "{B_OPPONENT_MON1_NAME} schüttelt das Eis aus dem Fell.\nEs beginnt zu regnen!"),
        .weather = BOSS_WEATHER_RAIN,
        .weatherTurns = 5,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME} draws in its breath.\nIts beard of ice is growing!", "{B_OPPONENT_MON1_NAME} holt tief Luft.\nSein Eisbart wächst!"),
        .action =
        {
            MESSAGE("{B_OPPONENT_MON1_NAME} brings down\nboth paws at once!", "{B_OPPONENT_MON1_NAME} schlägt mit beiden\nPranken gleichzeitig zu!"),
            .playerDamage = 40,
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
                MESSAGE("A coat of crystal closes\naround {B_OPPONENT_MON1_NAME}!", "Ein Mantel aus Kristall\nschließt sich um {B_OPPONENT_MON1_NAME}!"),
                .shield = 40,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 25,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("Snow mixes with the rain!\n{B_OPPONENT_MON1_NAME} is in its element!", "Schnee mischt sich in den Regen!\n{B_OPPONENT_MON1_NAME} ist in seinem Element!"),
                .weather = BOSS_WEATHER_SNOW,
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
            },
        },
    },

    // ==== 6. REGELN
    .stars = 2,
    .playerGimmicks = BOSS_GIMMICK_TERA,
    .maxFaints = 0,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 3), GIFT_ITEM(ITEM_NEVER_MELT_ICE, 1), GIFT_ITEM(ITEM_MYSTIC_WATER, 1), GIFT_MONEY(4000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 4, .chance = 100 },
        { .item = ITEM_HYPER_POTION, .count = 2, .chance = 50 },
        { .item = ITEM_BIG_PEARL, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 25 },
        { .item = ITEM_WATER_STONE, .count = 1, .chance = 15 },
        { .item = ITEM_ICE_STONE, .count = 1, .chance = 15 },
        { .item = ITEM_EVIOLITE, .count = 1, .chance = 25, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 1200,
    .rolls = 1,
    .bonusTurns = 9,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
