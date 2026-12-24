// Stufe 6: Groudon kehrt mitten im Kampf zu seiner Urform zurück.
[RAID_PRIMAL_GROUDON] =
{
    NAME("Primal Groudon", "Proto-Groudon"),
    .stars = 6,
    .raidType = RAID_TYPE_NORMAL,
    .species = SPECIES_GROUDON,
    .nature = NATURE_ADAMANT,
    .hpPercent = 200,
    .arena = RAID_ARENA_PRIMAL,
    .music = MUS_TM_VS_RAID_PRIMAL,
    .auraColor = RGB(31, 8, 3),
    .moves = { MOVE_PRECIPICE_BLADES, MOVE_FIRE_PUNCH, MOVE_STONE_EDGE, MOVE_BULK_UP },
    INTRO("The earth splits open!\n{B_OPPONENT_MON1_NAME} has awoken!", "Die Erde reißt auf!\n{B_OPPONENT_MON1_NAME} ist erwacht!"),

    .charge =
    {
        .everyTurns = 5,
        .firstTurn = 4,
        MESSAGE("Magma rises under the feet\nof {B_OPPONENT_MON1_NAME}!", "Unter {B_OPPONENT_MON1_NAME}\nsteigt Magma auf!"),
        .action =
        {
            MESSAGE("The ground bursts open!\nA fountain of magma!", "Der Boden birst!\nEine Fontäne aus Magma!"),
            .playerDamage = 80,
            .playerDeadly = TRUE,
        },
    },

    .numStages = 3,
    .stages =
    {
        {
            .belowHp = 50,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} hardens its armour\nin the magma!", "{B_OPPONENT_MON1_NAME} härtet seinen Panzer\nim Magma!"),
                .shield = 50,
                .shieldHits = 4,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("The ground shakes!\n{B_OPPONENT_MON1_NAME} reverts to its origin!", "Die Erde bebt! {B_OPPONENT_MON1_NAME}\nkehrt zum Ursprung zurück!"),
                .species = SPECIES_GROUDON_PRIMAL,
                .healPercent = 100,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = BOSS_WEATHER_SUN,
                .terrain = BOSS_TERRAIN_MAGMA,
            },
        },
        {
            .belowHp = 40,
            .action =
            {
                .stats = { [STAT_ATK] = 1, [STAT_DEF] = 1 },
                .moves = { MOVE_NONE, MOVE_HEAT_CRASH },
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_RED_ORB, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
