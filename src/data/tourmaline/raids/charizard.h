// Dynamax-Glurak. Legt das Stadion in Flammen.
[RAID_DYNAMAX_CHARIZARD] =
{
    // ==== 1. WO ER STEHT
    NAME("Dynamax Charizard", "Dynamax-Glurak"),
    .places = { { MAP_PALMERA_BEACH, 29, 31 } }, // am Lagerfeuer
    .look = BOSS_LOOK_DYNAMAX,
    .minBadges = 4,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_CHARIZARD,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 1,
    .nature = NATURE_TIMID,
    .moves = { MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_SOLAR_BEAM },
    .ivs = { 20, 20, 20, 20, 20, 20 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 160,
    .damageCap = 60,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_DYNAMAX,
    .music = MUS_TM_VS_RAID_DYNAMAX,
    .auraColor = RGB(31, 11, 3),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_DYNAMAX,
    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 3,
        .breakPercent = 10,
        MESSAGE("Flames gather in the throat\nof {B_OPPONENT_MON1_NAME}!", "Im Rachen von {B_OPPONENT_MON1_NAME}\nsammeln sich Flammen!"),
        .action =
        {
            MESSAGE("A firestorm rages\nthrough the stadium!", "Ein Feuersturm rast\ndurch das Stadion!"),
            .playerDamage = 55,
            .playerDeadly = TRUE,
            .playerStatus = BOSS_STATUS_BURN,
            .playerStatusChance = 50,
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
                MESSAGE("{B_OPPONENT_MON1_NAME} roars!\nThe stadium starts to burn!", "{B_OPPONENT_MON1_NAME} brüllt!\nDas Stadion fängt Feuer!"),
                .weather = BOSS_WEATHER_SUN,
                .shield = 50,
                .shieldHits = 3,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 20,
                .terrain = BOSS_TERRAIN_MAGMA,
                .stats = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
                .shield = 40,
                .shieldHits = 2,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 3,
    .playerGimmicks = BOSS_GIMMICK_DYNAMAX,
    .maxFaints = 5,
    .catchMode = BOSS_CATCH_NONE,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_CHARCOAL, 1), GIFT_MONEY(15000) },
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
