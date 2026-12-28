// Mega-Absol, der Bote des Unheils. Zeigt fast alles, was ein Raid kann.
[RAID_MEGA_ABSOL] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Absol", "Mega-Absol"),
    .places = { { MAP_CORALIA_ISLE_COAST, 34, 12 }, { MAP_MOSSGROVE, 8, 13 }, { MAP_PALMERA, 40, 14 } }, // Küste, MOOSHAIN oder PALMERA
    .onePlacePerDay = TRUE,       // jeden Tag an einem anderen dieser Orte
    .look = BOSS_LOOK_MEGA,
    .minBadges = 4,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_ABSOL,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 1,
    .nature = NATURE_ADAMANT,
    .heldItem = ITEM_ABSOLITE,
    .abilityNum = 2,
    .moves = { MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SWORDS_DANCE, MOVE_QUICK_ATTACK },
    .ivs = { 20, 20, 20, 20, 20, 20 },
    .evs = { 0, 252, 0, 252, 0, 0 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 160,
    .damageCap = 60,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(22, 9, 31),
    INTRO("A shadow falls over the temple...\n{B_OPPONENT_MON1_NAME} brings disaster!", "Ein Schatten fällt auf den Tempel...\n{B_OPPONENT_MON1_NAME} bringt das Unheil!"),
    VICTORY_TEXT("The disaster has been averted!", "Das Unheil ist abgewendet!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .opening =
    {
        MESSAGE("A dark fog rises around\n{B_OPPONENT_MON1_NAME}!", "Dunkler Nebel steigt um\n{B_OPPONENT_MON1_NAME} auf!"),
        .weather = BOSS_WEATHER_ECLIPSE,
        .shield = 40,
        .shieldHits = 2,
    },
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        .breakPercent = 10,
        MESSAGE("{B_OPPONENT_MON1_NAME}'s horn glows...\nIt foresees a disaster!", "Das Horn von {B_OPPONENT_MON1_NAME} glüht...\nEs sieht ein Unheil kommen!"),
        .action =
        {
            MESSAGE("The disaster strikes!\nBlades of darkness everywhere!", "Das Unheil bricht herein!\nÜberall Klingen aus Finsternis!"),
            .playerDamage = 65,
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
            .belowHp = 60,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} senses danger\nand grows faster!", "{B_OPPONENT_MON1_NAME} spürt die Gefahr\nund wird schneller!"),
                .stats = { [STAT_SPEED] = 1 },
                .playerStats = { [STAT_ATK] = -1, [STAT_SPATK] = -1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} howls!\nIts Mega Stone answers!", "{B_OPPONENT_MON1_NAME} heult auf!\nSein Mega-Stein antwortet!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .stats = { [STAT_ATK] = 1 },
                .moves = { MOVE_NONE, MOVE_PLAY_ROUGH, MOVE_NONE, MOVE_SUCKER_PUNCH },
            },
        },
        {
            .belowHp = 40,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is enraged!\nThis is its last stand!", "{B_OPPONENT_MON1_NAME} rast vor Wut!\nDas ist sein letztes Aufbäumen!"),
                .ability = ABILITY_TOUGH_CLAWS,
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 3,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 3,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .maxFaints = 5,
    .catchMode = BOSS_CATCH_GUARANTEED,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_ABSOLITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_MONEY(10000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_M, .count = 3, .chance = 100 },
        { .item = ITEM_MAX_POTION, .count = 1, .chance = 50 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 50 },
        { .item = ITEM_PP_UP, .count = 1, .chance = 20 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 10 },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 40, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 25, .minTier = RAID_TIER_EXTREME },
    },
    .money = 2000,
    .rolls = 1,
    .bonusTurns = 12,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
