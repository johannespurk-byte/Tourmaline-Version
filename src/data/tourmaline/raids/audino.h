// Stufe 1: der Trainings-Raid. Hier ist der Beutel erlaubt.
[RAID_TRAINING_AUDINO] =
{
    NAME("Mega Audino", "Mega-Ohrdoch"),
    .stars = 1,
    .raidType = RAID_TYPE_MEGA,
    .species = SPECIES_AUDINO,
    .nature = NATURE_HARDY,
    .heldItem = ITEM_AUDINITE,
    .moves = { MOVE_POUND, MOVE_GROWL },
    .allowBag = TRUE,
    .simpleAi = TRUE,

    .numStages = 1,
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

    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 2), GIFT_ITEM(ITEM_SUPER_POTION, 3), GIFT_MONEY(1000) },
},
