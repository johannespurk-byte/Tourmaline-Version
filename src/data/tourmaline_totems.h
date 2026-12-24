// Tourmaline: die Totem-Kämpfe. In dieser Datei steht ALLES über ein Totem. Mit den Raids
// (src/data/tourmaline_raids.h) haben die Totems nichts zu tun: Sie haben ein eigenes Kampfsystem,
// eigene Arenen, eigene Animationen, eigene Sounds und einen eigenen Speicherplatz.
//
// Ein Totem-Kampf ist ein wilder Doppelkampf. Der Spieler kämpft (normalerweise) allein mit einem
// Pokémon. Das Totem erwacht mit seiner Aura, steht zu Beginn allein da und ruft im Lauf des
// Kampfes Partner zu Hilfe, die den freien Platz neben ihm einnehmen. An Wendepunkten verändert es
// sich, und seine Aura kann alle paar Runden pulsieren. Ist das Totem besiegt, fliehen die Partner
// und der Spieler hat gewonnen.
//
// ======================================================================= Ein neues Totem anlegen
//   1. In include/constants/tourmaline_totems.h eine neue Nummer anlegen (TOTEM_...) und
//      TOTEM_COUNT um eins erhöhen (bis zu 255 Totems). Nummern nie neu vergeben oder umsortieren:
//      Unter ihnen ist gespeichert, wer besiegt wurde.
//   2. Unten einen Eintrag [TOTEM_...] = { ... } anhängen.
//   3. Eine Person auf einer Karte bekommt dieses Skript:
//          MeineKarte_EventScript_TotemX::
//              setvar VAR_0x8004, TOTEM_...
//              goto Common_EventScript_TotemGuide
//      (Vorlage: LittlerootTown_EventScript_TotemGuide in data/maps/LittlerootTown/scripts.inc)
//      Soll das Totem ohne Gespräch angreifen (z. B. beim Betreten einer Höhle), im eigenen Skript:
//              setvar VAR_0x8004, TOTEM_...
//              special Tourmaline_StartTotemBattle
//              waitstate
//              specialvar VAR_RESULT, Tourmaline_FinishTotem     (TRUE = gewonnen; speichert den
//                                       Sieg, gibt die Belohnung, der Text steht in gStringVar4)
//
// Freiwillig ist alles ausser .name und .species. Zu jedem englischen Text gibt es den deutschen
// mit der Endung DE; ohne eigenen Text erscheint ein passender Standardtext.
//
// ======================================================================= Das Totem-Pokémon
//   .name / .nameDE     Name (englisch / deutsch), z. B. im Angebot der Person
//   .species            SPECIES_...
//   .levelMode          TOTEM_LEVEL_PARTY (Standard): so stark wie das stärkste Pokémon im Team
//                       TOTEM_LEVEL_FIXED: immer .level
//                       TOTEM_LEVEL_AT_LEAST: wie das Team, aber mindestens .level
//   .level              siehe .levelMode
//   .levelOffset        kommt noch dazu, z. B. 3 = drei Level stärker, -2 = zwei schwächer
//   .nature .heldItem   Wesen und getragenes Item (der Mega-Stein, wenn es sich mega-entwickeln soll)
//   .abilityNum         Fähigkeit 0, 1 oder 2 (2 = versteckte)
//   .ability            ODER eine feste Fähigkeit, auch eine fremde (ABILITY_...)
//   .shiny              TRUE = schillernd
//   .ivs / .evs         { KP, Angriff, Verteidigung, Initiative, Sp.-Angriff, Sp.-Verteidigung }
//   .moves              Vier Attacken. Ohne: die Attacken, die es auf seinem Level kann
//   .hpPercent          KP in Prozent (200 = doppelt so viele). Ohne: normal
//
// ======================================================================= Aura und Schutz
//   .aura               Statuswerte, die zu Beginn steigen (oder sinken), in Stufen:
//                       { [STAT_SPATK] = 1, [STAT_SPEED] = 2 } (STAT_ATK, _DEF, _SPEED, _SPATK,
//                       _SPDEF, _ACC, _EVASION)
//   .auraText           Text dazu
//   .auraColor          Farbe der Aura: RGB(rot, grün, blau), jeweils 0 bis 31. Sie färbt alle
//                       Totem-Animationen, das Textfenster und die Menüs. Ohne: Gold
//   .damageCap          Kein Treffer nimmt ihm mehr als so viel % seiner KP. Ohne: keine Grenze
//   .partnerGuard       So viel % weniger Schaden, solange ein Partner neben ihm steht
//   .immune             TOTEM_IMMUNE_STATUS (kein Schlaf, Gift ...), TOTEM_IMMUNE_STAT_DROPS
//                       (niemand kann seine Werte senken); beides mit | dazwischen
//
// ======================================================================= Arena, Musik, Animationen
//   .arena              TOTEM_ARENA_NIGHT   Schrein aus schwarzem Stein unter violettem Mond
//                       TOTEM_ARENA_JUNGLE  überwucherter Altar mit Totempfählen
//                       TOTEM_ARENA_FIRE    Altar im Flammenmeer
//                       TOTEM_ARENA_SEA     versunkener Tempel
//                       TOTEM_ARENA_MAP     der normale Hintergrund der Karte
//   .music              Eigene Kampfmusik (MUS_...). Ohne: das Totem-Thema MUS_TM_VS_TOTEM
//   .intro              Erster Text im Kampf. {B_OPPONENT_MON1_NAME} = das Totem; mit \p am Ende
//                       wartet der Text auf A
//   .victoryText        Text, wenn es besiegt ist
//   .anims              Für jeden Moment eine andere Animation (B_ANIM_... aus
//                       include/constants/battle_anim.h, TOTEM_ANIM_NONE = keine):
//                       { .awaken, .call, .arrive, .rage, .stage, .pulse, .playerHit, .shield,
//                         .shatter, .victory }
//
// ======================================================================= Aktionen
// Eine Aktion beschreibt, was das Totem in einem Moment macht. Dieselben Felder gibt es für den
// Auftakt (.opening), die Wendepunkte (.stages), den Aura-Puls (.pulse) und den Zorn (.rage).
// Was man weglässt, passiert nicht. Reihenfolge wie hier:
//   .message / .messageDE   Text am Anfang
//   .anim               Eigene Animation nur für diese Aktion
//   .music              Die Kampfmusik wechselt
//   .callPartner        Ruft am Ende der Runde diesen Partner (1 = der erste der Liste,
//                       TOTEM_NEXT_PARTNER = der nächste), auch wenn die Ruf-Regeln es noch
//                       nicht erlauben; der Platz muss frei sein, sonst später
//   .cureStatus         TRUE = Schlaf, Gift, Verbrennung ... sind weg
//   .species            Es verwandelt sich in dieses Pokémon
//   .healPercent        Es bekommt so viel % seiner KP zurück (100 = alle)
//   .heldItem           Es trägt jetzt dieses Item
//   .megaEvolve         TRUE = Mega-Entwicklung (es muss den Mega-Stein tragen)
//   .ability            Neue Fähigkeit
//   .clearDrops         TRUE = seine gesenkten Werte sind wieder normal
//   .stats              Seine Statuswerte in Stufen, wie bei .aura
//   .moves              Neue Attacken; MOVE_NONE lässt die Attacke an dieser Stelle, wie sie ist
//   .shield             Siegel: so viel % weniger Schaden (1 bis 90). TOTEM_SHIELD_OFF nimmt es weg
//   .shieldHits         Nach so vielen Treffern zerspringt das Siegel. Ohne: es hält
//   .weather            TOTEM_WEATHER_RAIN, _SUN, _SANDSTORM, _HAIL, _SNOW, _FOG, _THUNDERSTORM,
//                       _AURORA, _ECLIPSE; bleibt, bis etwas anderes es ändert
//   .terrain            TOTEM_TERRAIN_GRASSY, _MISTY, _ELECTRIC, _PSYCHIC, _TOXIC, _MAGMA; ebenso
//   .room               TOTEM_ROOM_TRICK (Bizarroraum), _WONDER, _MAGIC; bis zum Ende des Kampfes
// Und beim Spieler (bei jedem seiner Pokémon auf dem Feld):
//   .playerDamage       So viel % seiner KP verliert es. Es wird davon nie besiegt (1 KP bleibt)
//   .playerStatus       TOTEM_STATUS_POISON, _TOXIC, _BURN, _PARALYSIS, _SLEEP, _FREEZE, _FROSTBITE
//   .playerStatusChance Chance dafür in %. Ohne: immer
//   .clearPlayerBoosts  TRUE = seine erhöhten Werte sind wieder normal
//   .playerStats        Seine Statuswerte in Stufen, z. B. { [STAT_DEF] = -1 }
//
// ======================================================================= Der Ablauf
//   .hasOpening = TRUE, .opening = { Aktion }     gleich nach dem Erwachen
//
//   .pulse = { .everyTurns, .firstTurn, .onlyBelowHp, .onlyWithPartner, .action = { Aktion } }
//       .everyTurns     alle so viele Runden pulsiert die Aura (am Ende der Runde)
//       .firstTurn      ab dieser Runde. Ohne: nach .everyTurns Runden
//       .onlyBelowHp    nur, solange seine KP bei höchstens so viel % sind
//       .onlyWithPartner TRUE = nur, solange ein Partner neben ihm steht
//
//   .numStages = wie viele Wendepunkte (höchstens 8), .stages = { { ... }, { ... } }
//   Jeder Wendepunkt passiert einmal, sobald EINER seiner Auslöser zutrifft:
//       .belowHp        seine KP fallen auf so viel % oder darunter (Marke auf dem KP-Balken)
//       .lastStand      TRUE = es wäre besiegt: Es bleibt bei 1 KP stehen, und es geht weiter
//       .atTurn         am Ende dieser Runde
//       .partnersDown   wenn so viele Partner besiegt sind
//       .holdAtHp       TRUE (mit .belowHp) = kein Treffer drückt es vorher unter diese Marke
//       .action = { Aktion }
//   Solange noch ein Wendepunkt mit .belowHp oder .lastStand aussteht, kann es nicht besiegt werden.
//
//   .hasRage = TRUE, .rage = { Aktion }           jedes Mal, wenn ein Partner besiegt wurde
//
// ======================================================================= Die Hilferufe
// (am Ende einer Runde, wenn der Platz neben dem Totem frei ist)
//   .callOrder          TOTEM_CALL_IN_ORDER (Liste von oben nach unten, Standard),
//                       TOTEM_CALL_RANDOM (jedes Mal ein zufälliger Partner),
//                       TOTEM_CALL_CYCLE (die Liste immer wieder von vorne)
//   .maxCalls           Wie oft es rufen darf. Ohne: einmal je Partner in der Liste
//   .firstCallTurn      Ab dem Ende welcher Runde es rufen darf (ohne: ab Runde 1)
//   .turnsBetweenCalls  Wie viele Runden es nach einem Ruf wartet (ohne: 1)
//   .callChance         Chance in % je Runde (ohne: es ruft immer, wenn es darf)
//   .callBelowHp        Ruft erst, wenn seine KP bei höchstens so viel % sind (ohne: immer)
//   .callAtStart        TRUE = der erste Partner steht schon zu Kampfbeginn neben ihm
//   .partnersStay       TRUE = die Partner kämpfen weiter, wenn das Totem besiegt ist
//
// Die Partner (.numPartners = wie viele, höchstens 8; .partners = { { ... }, { ... } }):
//   .species .nature .heldItem .abilityNum .ability .shiny .ivs .evs .moves .hpPercent   wie oben
//   .level              Festes Level. Ohne: Level des Totems plus .levelOffset
//   .levelOffset        z. B. -5. Ohne: 2 Level unter dem Totem
//   .aura               Eigene Totem-Aura beim Ankommen
//   .status             Kommt mit Status an (TOTEM_STATUS_..., z. B. für Adrenalin)
//   .callText .arriveText   Texte beim Ruf und beim Ankommen
//                       {B_BUFF1} = der Partner, {B_OPPONENT_MON1_NAME} = das Totem
//
// ======================================================================= Regeln für den Spieler
//   .playerDouble       TRUE = er kämpft mit zwei Pokémon statt mit einem
//   .noBag              TRUE = keine Items
//   .allowRun           TRUE = er darf fliehen
//   .playerGimmicks     Was er benutzen darf: TOTEM_GIMMICK_MEGA, _Z, _ULTRA_BURST, _DYNAMAX, _TERA
//                       (mit | dazwischen), TOTEM_GIMMICK_ALL oder TOTEM_GIMMICK_NONE.
//                       Ohne: Mega, Z und Ultraburst
//   .turnLimit          Am Ende dieser Runde zieht sich das Totem zurück (nicht besiegt)
//   .turnLimitText      Text dazu
//   .simpleAi           TRUE = es wählt seine Attacken wie ein normales wildes Pokémon (ohne: klug)
//
// ======================================================================= Nach dem Kampf
//   .rewards            Belohnung für den ersten Sieg: GIFT_ITEM(ITEM_..., Anzahl),
//                       GIFT_MONEY(Betrag), GIFT_MON(SPECIES_..., Level), GIFT_SHINY_MON(...),
//                       GIFT_FLAG(FLAG_...) (höchstens 8)
//   .repeatRewards      Belohnung für jeden weiteren Sieg (nur mit .repeatable)
//   .challenge          Zusätzliche Belohnung beim ersten Sieg, wenn alles davon stimmt:
//                       { .withinTurns = in höchstens so vielen Runden, .noFaints = TRUE (kein
//                         eigenes Pokémon wurde besiegt), .rewards = { ... } }
//   .repeatable         TRUE = man kann es immer wieder herausfordern
//   .catchMode          TOTEM_CATCH_NONE (Standard), TOTEM_CATCH_GUARANTEED (ein Ball, der sicher
//                       fängt), TOTEM_CATCH_RANDOM (ein Ball mit normaler Fangrate)
//
// Texte der Person, die den Kampf anbietet:
//   .offerText (endet mit einer Ja/Nein-Frage) .goText .declineText .wonText (die Belohnungen
//   kommen dahinter) .clearedText (wenn man nicht noch einmal darf)

static const struct TotemBattle sTotems[TOTEM_COUNT] =
{
    // Totem-Gengar in der Finsternis. Ruft der Reihe nach Alpollo, Traunfugil und Zobiris (mit
    // Strolch). Bei halben KP schließt sich sein Siegel, und bevor es fällt, entwickelt es sich mega.
    [TOTEM_GENGAR] =
    {
        .name = COMPOUND_STRING("Totem Gengar"),
        .nameDE = COMPOUND_STRING("Totem-Gengar"),
        .species = SPECIES_GENGAR,
        .levelMode = TOTEM_LEVEL_PARTY,
        .level = 30,
        .nature = NATURE_TIMID,
        .heldItem = ITEM_GENGARITE,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .evs = { 4, 0, 0, 252, 252, 0 },
        .moves = { MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_HYPNOSIS, MOVE_DREAM_EATER },
        .hpPercent = 200,

        .aura = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
        .auraColor = RGB(21, 7, 29),
        .damageCap = 60,
        .partnerGuard = 20,

        .arena = TOTEM_ARENA_NIGHT,
        .intro = COMPOUND_STRING("A grin glows in the darkness...\nThe totem {B_OPPONENT_MON1_NAME} appears!\p"),
        .introDE = COMPOUND_STRING("Ein Grinsen leuchtet im Dunkeln...\nDas Totem-{B_OPPONENT_MON1_NAME} erscheint!\p"),
        .victoryText = COMPOUND_STRING("The grin of {B_OPPONENT_MON1_NAME}\nfades in the dark..."),
        .victoryTextDE = COMPOUND_STRING("Das Grinsen von {B_OPPONENT_MON1_NAME}\nverblasst im Dunkeln..."),

        .hasOpening = TRUE,
        .opening =
        {
            .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} swallows the light!\nThe sky turns black!"),
            .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschluckt das Licht!\nDer Himmel wird schwarz!"),
            .weather = TOTEM_WEATHER_ECLIPSE,
        },

        // alle vier Runden zehren die Schatten am Pokémon des Spielers
        .pulse =
        {
            .everyTurns = 4,
            .action =
            {
                .message = COMPOUND_STRING("The shadows in the shrine\nreach out for you!"),
                .messageDE = COMPOUND_STRING("Die Schatten im Schrein\ngreifen nach dir!"),
                .playerDamage = 8,
            },
        },

        .numStages = 2,
        .stages =
        {
            {
                .belowHp = 50,
                .holdAtHp = TRUE,
                .action =
                {
                    .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} melts into\nthe shadows of the shrine!"),
                    .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschmilzt mit\nden Schatten des Schreins!"),
                    .shield = 40,
                    .shieldHits = 2,
                    .callPartner = TOTEM_NEXT_PARTNER,
                },
            },
            {
                .lastStand = TRUE,
                .action =
                {
                    .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} laughs in the dark...\nIts shadow grows!"),
                    .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lacht in der Dunkelheit...\nSein Schatten wächst!"),
                    .healPercent = 60,
                    .megaEvolve = TRUE,
                    .cureStatus = TRUE,
                    .clearDrops = TRUE,
                    .stats = { [STAT_SPATK] = 1 },
                    .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_HEX },
                },
            },
        },

        .hasRage = TRUE,
        .rage = { .stats = { [STAT_SPATK] = 1 } },

        .callOrder = TOTEM_CALL_IN_ORDER,
        .maxCalls = 3,
        .firstCallTurn = 1,
        .turnsBetweenCalls = 1,
        .numPartners = 3,
        .partners =
        {
            {
                .species = SPECIES_HAUNTER,
                .nature = NATURE_MODEST,
                .moves = { MOVE_HYPNOSIS, MOVE_SHADOW_BALL, MOVE_CONFUSE_RAY, MOVE_SLUDGE_BOMB },
                .callText = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} whispers\ninto the shadows!"),
                .callTextDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} flüstert\nin die Schatten!"),
            },
            {
                .species = SPECIES_MISDREAVUS,
                .nature = NATURE_CALM,
                .heldItem = ITEM_SITRUS_BERRY,
                .moves = { MOVE_WILL_O_WISP, MOVE_HEX, MOVE_PAIN_SPLIT, MOVE_CONFUSE_RAY },
                .aura = { [STAT_SPDEF] = 1 },
            },
            {
                .species = SPECIES_SABLEYE,
                .nature = NATURE_CAREFUL,
                .ability = ABILITY_PRANKSTER,
                .moves = { MOVE_WILL_O_WISP, MOVE_KNOCK_OFF, MOVE_FAKE_OUT, MOVE_SHADOW_CLAW },
                .hpPercent = 130,
                .callText = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lets out\na terrible laugh!"),
                .callTextDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} stößt ein\nschauriges Lachen aus!"),
                .arriveText = COMPOUND_STRING("{B_BUFF1} crawls out\nof the shadows!"),
                .arriveTextDE = COMPOUND_STRING("{B_BUFF1} kriecht aus\nden Schatten hervor!"),
            },
        },

        .rewards =
        {
            GIFT_ITEM(ITEM_GENGARITE, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
        },
        .challenge =
        {
            .noFaints = TRUE,
            .rewards = { GIFT_ITEM(ITEM_PP_MAX, 1) },
        },
    },
};
