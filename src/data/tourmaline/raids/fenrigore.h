// Mega-Fenrigore zwischen Feuer und Eis. Das Wetter kippt mit jeder Phase.
[RAID_MEGA_FENRIGORE] =
{
    // ==== 1. WO ER STEHT
    NAME("Mega Fenrigore", "Mega-Fenrigore"),
    .places = { { MAP_CORALIA_ISLE_TRAIL, 14, 31 } }, // Waldrand am Inselweg
    .time = BOSS_TIME_NIGHT,      // nur abends und nachts
    .look = BOSS_LOOK_MEGA,
    .minBadges = 5,
    .showLocked = TRUE,
    .respawnDays = 1,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_FENRIGORE,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = 2,
    .nature = NATURE_JOLLY,
    .heldItem = ITEM_FENRIGORITE,
    .moves = { MOVE_FLARE_BLITZ, MOVE_ICICLE_CRASH, MOVE_CRUNCH, MOVE_CLOSE_COMBAT },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 180,
    .damageCap = 50,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_MEGA,
    .music = MUS_TM_VS_RAID_MEGA,
    .auraColor = RGB(10, 24, 31),
    INTRO("Frost and fire meet in one howl!\n{B_OPPONENT_MON1_NAME} is on the hunt!", "Frost und Feuer in einem Heulen!\n{B_OPPONENT_MON1_NAME} ist auf der Jagd!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_MEGA,
    .opening = { .weather = BOSS_WEATHER_SNOW, .shield = 40, .shieldHits = 2 },
    .charge =
    {
        .everyTurns = 4,
        .firstTurn = 3,
        .breakPercent = 12,
        MESSAGE("{B_OPPONENT_MON1_NAME} breathes in fire\nand frost at the same time!", "{B_OPPONENT_MON1_NAME} atmet Feuer und\nFrost zugleich ein!"),
        .action =
        {
            MESSAGE("Fire and ice collide!\nEverything explodes!", "Feuer und Eis prallen aufeinander!\nAlles explodiert!"),
            .playerDamage = 70,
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
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("The fire in {B_OPPONENT_MON1_NAME}\nmelts all the snow!", "Das Feuer in {B_OPPONENT_MON1_NAME}\nschmilzt allen Schnee!"),
                .weather = BOSS_WEATHER_SUN,
                .stats = { [STAT_ATK] = 1 },
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} howls at the sky!\nLights dance above it!", "{B_OPPONENT_MON1_NAME} heult den Himmel an!\nLichter tanzen über ihm!"),
                .music = MUS_TM_VS_RAID_FINAL,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
            },
        },
        {
            .belowHp = 45,
            .holdAtHp = TRUE,
            .action =
            {
                .stats = { [STAT_SPEED] = 1 },
                .clearPlayerBoosts = TRUE,
                .playerStatus = BOSS_STATUS_FROSTBITE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    // ==== 6. REGELN
    .stars = 4,
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .maxFaints = 5,
    .catchMode = BOSS_CATCH_RANDOM,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_FENRIGORITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 6), GIFT_MONEY(20000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_L, .count = 2, .chance = 100 },
        { .item = ITEM_MAX_REVIVE, .count = 1, .chance = 40 },
        { .item = ITEM_RARE_CANDY, .count = 2, .chance = 60 },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 20 },
        { .item = ITEM_ABILITY_CAPSULE, .count = 1, .chance = 10 },
        { .item = ITEM_BIG_NUGGET, .count = 1, .chance = 50, .minTier = RAID_TIER_HARD },
        { .item = ITEM_ABILITY_PATCH, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 2500,
    .rolls = 1,
    .bonusTurns = 14,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
