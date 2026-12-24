// Stufe 6: Mega-Crescendrake. Sein Lied wird mit jeder Phase lauter.
[RAID_MEGA_CRESCENDRAKE] =
{
    NAME("Mega Crescendrake", "Mega-Crescendrake"),
    .stars = 6,
    .raidType = RAID_TYPE_MEGA,
    .species = SPECIES_CRESCENDRAKE,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_CRESCENDRAKITE,
    .hpPercent = 200,
    .auraColor = RGB(28, 9, 26),
    .moves = { MOVE_BOOMBURST, MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_CALM_MIND },
    INTRO("Pianissimo...\n{B_OPPONENT_MON1_NAME} starts its song!", "Pianissimo...\n{B_OPPONENT_MON1_NAME} beginnt sein Lied!"),
    VICTORY_TEXT("The last note fades away...", "Der letzte Ton verklingt..."),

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

    .numStages = 4,
    .stages =
    {
        {
            .belowHp = 65,
            .action =
            {
                MESSAGE("Mezzoforte!\n{B_OPPONENT_MON1_NAME} sings louder!", "Mezzoforte!\n{B_OPPONENT_MON1_NAME} singt lauter!"),
                .stats = { [STAT_SPATK] = 1 },
            },
        },
        {
            .belowHp = 30,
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
            .action =
            {
                .clearPlayerBoosts = TRUE,
                .shield = 50,
                .shieldHits = 4,
            },
        },
    },

    .rewards = { GIFT_ITEM(ITEM_CRESCENDRAKITE, 1), GIFT_ITEM(ITEM_RARE_CANDY, 10), GIFT_MONEY(30000) },
    .catchMode = BOSS_CATCH_RANDOM,
},
