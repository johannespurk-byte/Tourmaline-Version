// Totem-Dressella: die erste Totem-Prüfung im BLÜTENWALD (dev_scripts/tourmaline/island/trial.py).
// Früh im Spiel: mindestens Level 14, drei Helfer nacheinander, der letzte ist ein TANGELA. FLUG reißt die Aura auf, denn Vögel gibt es auf der Insel überall.
[TOTEM_LILLIGANT] =
{
    // ==== 1. WO ES STEHT: am Altar, gerufen vom Skript der Prüfung (keine .places)
    NAME("Totem Lilligant", "Totem-Dressella"),
    .look = BOSS_LOOK_POKEMON,

    // ==== 2. DAS POKÉMON
    .species = SPECIES_LILLIGANT,
    .tryAgain = TRUE, // wer verliert, bleibt hier und darf es gleich noch einmal versuchen
    .levelMode = BOSS_LEVEL_AT_LEAST,
    .level = 14,
    .nature = NATURE_CALM,
    .heldItem = ITEM_BIG_ROOT,
    .moves = { MOVE_MEGA_DRAIN, MOVE_RAPID_SPIN, MOVE_DISARMING_VOICE, MOVE_GROWTH },
    .ivs = { 20, 20, 20, 20, 20, 20 },

    // ==== 3. STÄRKE UND SCHUTZ
    .hpPercent = 150,
    .aura = { [STAT_SPDEF] = 1 },
    .damageCap = 60,
    .partnerHeal = 5,
    .weakness = TYPE_FLYING,
    .crackStages = 1,
    .crackStopsPulse = TRUE,

    // ==== 4. ARENA, MUSIK UND TEXTE
    .arena = TOTEM_ARENA_JUNGLE,
    .music = MUS_TM_VS_TOTEM_WILD,
    .auraColor = RGB(31, 16, 24),
    INTRO("A sea of blossoms begins to whirl...\nThe totem {B_OPPONENT_MON1_NAME} dances!", "Ein Meer aus Blüten wirbelt auf...\nDas Totem-{B_OPPONENT_MON1_NAME} tanzt!"),
    VICTORY_TEXT("The blossoms sink to the ground.\n{B_OPPONENT_MON1_NAME} is content.", "Die Blüten sinken zu Boden.\n{B_OPPONENT_MON1_NAME} ist zufrieden."),

    // ==== 5. DER KAMPF
    .opening =
    {
        MESSAGE("Flowers sprout\naround {B_OPPONENT_MON1_NAME}!", "Rund um {B_OPPONENT_MON1_NAME}\nsprießen Blumen!"),
        .terrain = BOSS_TERRAIN_GRASSY,
    },
    .pulse =
    {
        .everyTurns = 4,
        .action =
        {
            MESSAGE("A sweet scent makes\nyour Pokémon drowsy!", "Ein süßer Duft macht\ndein Pokémon träge!"),
            .playerStats = { [STAT_SPEED] = -1 },
        },
    },
    .stages =
    {
        {
            .belowHp = 50,
            .holdAtHp = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} wraps itself\nin a cloak of petals!", "{B_OPPONENT_MON1_NAME} hüllt sich\nin einen Mantel aus Blüten!"),
                .cureStatus = TRUE,
                .shield = 25,
                .shieldHits = 2,
            },
        },
        {
            .lastStand = TRUE,
            .action =
            {
                MESSAGE("{B_OPPONENT_MON1_NAME} is in full bloom\nfor its last dance!", "{B_OPPONENT_MON1_NAME} blüht auf\nzum letzten Tanz!"),
                .music = MUS_TM_VS_TOTEM_FINAL,
                .healPercent = 30,
                .clearDrops = TRUE,
                .stats = { [STAT_SPATK] = 1 },
            },
        },
    },

    // ==== 6. DIE HELFER
    .maxCalls = 3,
    .turnsBetweenCalls = 2,
    .partners =
    {
        {
            .species = SPECIES_PETILIL,
            .levelOffset = -4,
            .nature = NATURE_CALM,
            .moves = { MOVE_ABSORB, MOVE_HELPING_HAND, MOVE_GROWTH, MOVE_NONE },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} sways to and fro!\nSomebody joins the dance!", "{B_OPPONENT_MON1_NAME} wiegt sich hin und her!\nDa tanzt noch jemand mit!"),
        },
        {
            .species = SPECIES_CUTIEFLY,
            .levelOffset = -4,
            .nature = NATURE_TIMID,
            .moves = { MOVE_FAIRY_WIND, MOVE_STUN_SPORE, MOVE_ABSORB, MOVE_NONE },
        },
        {   // der letzte: ein zaeher Beschuetzer
            .species = SPECIES_TANGELA,
            .levelOffset = -2,
            .nature = NATURE_BOLD,
            .heldItem = ITEM_ORAN_BERRY,
            .moves = { MOVE_VINE_WHIP, MOVE_BIND, MOVE_STUN_SPORE, MOVE_NONE },
            CALL_TEXT("{B_OPPONENT_MON1_NAME} calls for its last friend!\nVines creep out of the ground!", "{B_OPPONENT_MON1_NAME} ruft seinen letzten Freund!\nRanken kriechen aus dem Boden!"),
        },
    },

    // ==== 7. REGELN
    .playerGimmicks = BOSS_GIMMICK_MEGA | BOSS_GIMMICK_Z | BOSS_GIMMICK_ULTRA_BURST,
    .catchMode = BOSS_CATCH_NONE,
},
