// Totem-Firnontor: die zweite Totem-Prüfung in der EISHALLE des FROSTHORNS (dev_scripts/tourmaline/island/frost.py).
// Mindestens Level 24, drei Helfer nacheinander. KAMPF reißt die Aura auf. Am Ende wird es zu MEGA-FIRNONTOR.
[TOTEM_GLALIE] =
{
    // ==== 1. WO ES STEHT: am Altar der EISHALLE, gerufen vom Skript der Prüfung (keine .places)
    NAME("Totem Glalie", "Totem-Firnontor"),
    .look = BOSS_LOOK_POKEMON,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_GLALIE,
    .tryAgain = TRUE, // wer verliert, bleibt hier und darf es gleich noch einmal versuchen
    .levelMode = BOSS_LEVEL_AT_LEAST,
    .level = 24,
    .nature = NATURE_HASTY,
    .heldItem = ITEM_GLALITITE,
    .moves = { MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_ROCK_SLIDE, MOVE_PROTECT },
    .ivs = { 25, 25, 25, 25, 25, 25 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 170,
    .aura = { [STAT_DEF] = 1, [STAT_SPDEF] = 1 },
    .damageCap = 50,
    .partnerGuard = 15,
    .weakness = TYPE_FIGHTING,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_ICE,
    .music = MUS_TM_VS_TOTEM_DEEP,
    .auraColor = RGB(14, 26, 31),
    INTRO("The ice of a thousand winters cracks...\nThe totem {B_OPPONENT_MON1_NAME} opens its mouth!", "Das Eis von tausend Wintern kracht...\nDas Totem-{B_OPPONENT_MON1_NAME} reißt das Maul auf!"),
    VICTORY_TEXT("{B_OPPONENT_MON1_NAME} closes its mouth.\nThe wind calms down.", "{B_OPPONENT_MON1_NAME} schließt das Maul.\nDer Wind legt sich."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("{B_OPPONENT_MON1_NAME} breathes out...\nand winter fills the hall!", "{B_OPPONENT_MON1_NAME} atmet aus...\nund der Winter füllt die Halle!"),
        .weather = BOSS_WEATHER_SNOW,
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("Icicles rain down\nfrom the ceiling!", "Eiszapfen regnen\nvon der Decke!"),
            .playerDamage = 8,
            .playerStats = { [STAT_SPEED] = -1 },
        },
    },
    .stages =
    {
        {
            .belowHp = 65,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} freezes the air\ninto a wall of ice!", "{B_OPPONENT_MON1_NAME} lässt die Luft\nzu einer Wand aus Eis gefrieren!"),
                .shield = 30,
                .shieldHits = 2,
                .callPartner = BOSS_NEXT_PARTNER,
            },
        },
        {
            .belowHp = 30,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} roars,\nand the mountain answers!", "{B_OPPONENT_MON1_NAME} brüllt,\nund der Berg antwortet!"),
                .cureStatus = TRUE,
                .clearPlayerBoosts = TRUE,
                .shield = 25,
                .shieldHits = 2,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("Its jaw breaks under so much power!\n{B_OPPONENT_MON1_NAME} will never close it again!", "So viel Kraft sprengt den Kiefer!\n{B_OPPONENT_MON1_NAME} kennt kein Halten mehr!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 40,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .moves = { MOVE_ICE_BEAM },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 3,
    .turnsBetweenCalls = 2,
    .partners =
    {
        {
            .species = SPECIES_SNORUNT,
            .levelOffset = -4,
            .nature = NATURE_TIMID,
            .moves = { MOVE_ICY_WIND, MOVE_DOUBLE_TEAM, MOVE_BITE, MOVE_NONE },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} growls. Small feet\npatter over the ice!", "{B_OPPONENT_MON1_NAME} knurrt. Kleine Füße\ntrippeln über das Eis!"),
        },
        {
            .species = SPECIES_BERGMITE,
            .levelOffset = -3,
            .nature = NATURE_IMPISH,
            .moves = { MOVE_RAPID_SPIN, MOVE_ICE_SHARD, MOVE_PROTECT, MOVE_NONE },
            CALL_TEXT("A block of ice breaks off\nthe wall and opens its eyes!", "Ein Eisblock bricht aus der\nWand und öffnet die Augen!"),
        },
        {   // der letzte: der Spuk aus dem Schneesturm
            .species = SPECIES_FROSLASS,
            .levelOffset = -2,
            .nature = NATURE_TIMID,
            .heldItem = ITEM_SITRUS_BERRY,
            .moves = { MOVE_HEX, MOVE_ICY_WIND, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} calls into the storm.\nA white veil floats in!", "{B_OPPONENT_MON1_NAME} ruft in den Sturm.\nEin weißer Schleier schwebt herein!"),
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
