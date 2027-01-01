// Der erste Raid der Insel. Trasla spürt, was du fühlst, und wechselt den Tera-Typ von Fee zu Psycho.
// Hier ist der Beutel erlaubt, und nach dem Sieg lässt es sich sicher fangen.
[RAID_TERA_RALTS] =
{
    // ==== 1. WO ER STEHT
    NAME("Tera Ralts", "Tera-Trasla"),
    .places = { { MAP_CORALIA_ISLE, 9, 31 } }, // Wiese im Südwesten von CORALIA
    .look = BOSS_LOOK_TERA,
    .neededFlag = FLAG_SYS_POKEMON_GET, // erst mit dem Starter aus dem LABOR
    .respawnDays = 1,
    OFFER_TEXT("TERA RALTS is dancing in the light.\nIt feels that you are curious!\pDo you want to take it on?",
               "TERA-TRASLA tanzt im Licht.\nEs spürt, wie neugierig du bist!\pWillst du es mit ihm aufnehmen?"),

    // ==== 2. DAS POKÉMON
    .species = SPECIES_RALTS,
    .levelMode = BOSS_LEVEL_PARTY,
    .levelOffset = -1,
    .nature = NATURE_MODEST,
    .heldItem = ITEM_ORAN_BERRY,
    .moves = { MOVE_DISARMING_VOICE, MOVE_CONFUSION, MOVE_GROWL },
    .ivs = { 5, 5, 5, 5, 5, 5 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 160,
    .superEffectiveHits = 2,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = RAID_ARENA_TERA,
    .music = MUS_TM_VS_RAID_TERA,
    .auraColor = RGB(31, 13, 25),
    INTRO("{B_OPPONENT_MON1_NAME} looks at you.\nIts horn begins to glow!",
          "{B_OPPONENT_MON1_NAME} schaut dich an.\nSein Horn beginnt zu leuchten!"),

    // ==== 5. DER KAMPF
    .raidType = RAID_TYPE_TERA,
    .teraType = TYPE_FAIRY,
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
                MESSAGE("{B_OPPONENT_MON1_NAME} feels your courage\nand hides behind its light!", "{B_OPPONENT_MON1_NAME} spürt deinen Mut\nund versteckt sich hinter Licht!"),
                .shield = 40,
                .shieldHits = 2,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} takes heart!\nIts crystal changes its colour!", "{B_OPPONENT_MON1_NAME} fasst sich ein Herz!\nSein Kristall wechselt die Farbe!"),
                .teraType = TYPE_PSYCHIC,
                .healPercent = 15,
                .stats = { [STAT_SPATK] = 1 },
            },
        },
    },

    // ==== 6. REGELN
    .stars = 1,
    .playerGimmicks = BOSS_GIMMICK_TERA,
    .simpleAi = TRUE,
    .allowBag = TRUE,
    .catchMode = BOSS_CATCH_GUARANTEED,

    // ==== 7. BEUTE
    .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 2), GIFT_ITEM(ITEM_SUPER_POTION, 3), GIFT_ITEM(ITEM_FAIRY_FEATHER, 1), GIFT_MONEY(1000) },
    .drops =
    {
        { .item = ITEM_EXP_CANDY_S, .count = 2, .chance = 100 },
        { .item = ITEM_SUPER_POTION, .count = 1, .chance = 60 },
        { .item = ITEM_REVIVE, .count = 1, .chance = 25 },
        { .item = ITEM_RARE_CANDY, .count = 1, .chance = 10 },
        { .item = ITEM_TWISTED_SPOON, .count = 1, .chance = 8 },
        { .item = ITEM_NUGGET, .count = 1, .chance = 60, .minTier = RAID_TIER_HARD },
        { .item = ITEM_DAWN_STONE, .count = 1, .chance = 30, .minTier = RAID_TIER_HARD },
        { .item = ITEM_BOTTLE_CAP, .count = 1, .chance = 40, .minTier = RAID_TIER_EXTREME },
    },
    .money = 500,
    .rolls = 1,
    .bonusTurns = 6,
    .bonusTurnRolls = 1,
    .bonusNoFaintRolls = 1,
},
