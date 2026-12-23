// Tourmaline: die Totem-Kämpfe.
//
// Ein Totem-Kampf ist ein wilder Doppelkampf. Der Spieler kämpft (normalerweise) allein mit einem
// Pokémon, das Totem steht zu Beginn allein da und ruft im Lauf des Kampfes Partner zu Hilfe, die
// den freien Platz neben ihm einnehmen. Ist das Totem besiegt, fliehen die Partner und der Spieler
// hat gewonnen.
//
// So kommt ein neues Totem dazu:
//   1. In include/constants/tourmaline_raids.h eine neue Raid-Nummer anlegen (RAID_...) und in
//      src/data/tourmaline_raids.h den Eintrag dafür schreiben: Das ist das Totem-Pokémon selbst.
//      Dort steht ALLES über das Totem: Art, Level, Wesen, Item, Fähigkeit, Schillernd, IVs, EVs,
//      Attacken, KP-Faktor, Belohnungen, Fang-Regel, der Auftakt (Wetter, Feld, Raum, Barriere,
//      Status beim Spieler ...) und die Phasen (mehrere Lebensbalken, Mega-Entwicklung, neue
//      Attacken, Verwandlung ...). Die Erklärung aller Felder steht oben in jener Datei.
//   2. In include/constants/tourmaline_totems.h eine neue Nummer anlegen (TOTEM_...) und
//      TOTEM_COUNT um eins erhöhen.
//   3. Unten einen Eintrag [TOTEM_...] = { ... } anhängen.
//   4. Eine Person auf einer Karte bekommt dieses Skript:
//          MeineKarte_EventScript_TotemX::
//              setvar VAR_0x8004, TOTEM_...
//              goto Common_EventScript_TotemGuide
//      (Vorlage: LittlerootTown_EventScript_TotemGuide in data/maps/LittlerootTown/scripts.inc)
//      Soll das Totem ohne Gespräch angreifen (z. B. beim Betreten einer Höhle), im eigenen Skript:
//              setvar VAR_0x8004, TOTEM_...
//              special Tourmaline_StartTotemBattle
//              waitstate
//
// Das Totem (alles ausser .raid ist freiwillig):
//   .name / .nameDE     Name (englisch / deutsch), z. B. im Angebot der Person
//   .raid               RAID_...: das Totem-Pokémon selbst (siehe oben)
//   .aura               Totem-Aura: Statuswerte, die zu Beginn steigen (oder sinken),
//                       { [STAT_SPATK] = 1, [STAT_SPEED] = 2 } (STAT_ATK, _DEF, _SPEED, _SPATK,
//                       _SPDEF, _ACC, _EVASION). Zeigt die Aura-Animation.
//   .music              Eigene Kampfmusik (MUS_...). Ohne: das Totem-Thema MUS_TM_VS_TOTEM
//   .intro / .introDE   Erster Text im Kampf. Ohne: "Das Totem-Pokémon ... versperrt dir den Weg!"
//                       {B_OPPONENT_MON1_NAME} = das Totem. Mit \p am Ende wartet der Text auf A.
//   .playerDouble       TRUE = der Spieler kämpft mit zwei Pokémon statt mit einem
//   .partnersStay       TRUE = die Partner kämpfen weiter, wenn das Totem besiegt ist
//
// Die Hilferufe (am Ende einer Runde, wenn der Platz neben dem Totem frei ist):
//   .callOrder          TOTEM_CALL_IN_ORDER (Liste von oben nach unten, Standard),
//                       TOTEM_CALL_RANDOM (jedes Mal ein zufälliger Partner),
//                       TOTEM_CALL_CYCLE (die Liste immer wieder von vorne)
//   .maxCalls           Wie oft es rufen darf. Ohne: einmal je Partner in der Liste
//   .firstCallTurn      Ab dem Ende welcher Runde es rufen darf (ohne: ab Runde 1)
//   .turnsBetweenCalls  Wie viele Runden es nach einem Ruf wartet (ohne: 1)
//   .callChance         Chance in % je Runde (ohne: es ruft immer, wenn es darf)
//   .callBelowHp        Ruft erst, wenn seine KP bei höchstens so viel % sind (ohne: immer)
//   .callAtStart        TRUE = der erste Partner steht schon zu Kampfbeginn neben ihm
//   .partnerFaintBoost  Statuswerte, die beim Totem steigen, wenn ein Partner besiegt wird:
//                       { [STAT_ATK] = 1 } ("Der Fall seines Helfers macht ... rasend!")
//
// Die Partner (.numPartners = wie viele, höchstens 8; .partners = { { ... }, { ... } }):
//   .species .level     Pokémon und Level (Level ohne Angabe: Level des Totems minus 2)
//   .nature .heldItem   Wesen und getragenes Item
//   .abilityNum         Fähigkeit 0, 1 oder 2 (2 = versteckte)
//   .ability            ODER eine feste Fähigkeit, z. B. ABILITY_PRANKSTER (auch eine fremde)
//   .shiny              TRUE = schillernd
//   .ivs / .evs         { KP, Angriff, Verteidigung, Initiative, Sp.-Angriff, Sp.-Verteidigung }
//   .moves              Vier Attacken. Ohne: die Attacken, die es auf seinem Level kann
//   .hpPercent          KP in Prozent (150 = anderthalbmal so viele). Ohne: normal
//   .aura               Eigene Totem-Aura beim Ankommen, wie oben
//   .status             Kommt mit Status an: RAID_STATUS_BURN, _POISON, _TOXIC, _PARALYSIS,
//                       _SLEEP, _FREEZE, _FROSTBITE (z. B. für Adrenalin oder Giftwahn)
//   .callText / .callTextDE       Text beim Ruf. Ohne: "... ruft um Hilfe!"
//   .arriveText / .arriveTextDE   Text beim Ankommen. Ohne: "... eilt dem Totem zu Hilfe!"
//                       {B_BUFF1} = der Partner, {B_OPPONENT_MON1_NAME} = das Totem
//
// Gewonnen-Speicherung, Belohnungen und Wiederholbarkeit kommen vom Raid (.raid). Deshalb Nummern
// nie neu vergeben oder umsortieren, nur neue hinten anhängen.

static const struct TotemBattle sTotems[TOTEM_COUNT] =
{
    // Beispiel: Totem-Gengar in der Finsternis. Ruft der Reihe nach Alpollo, Traunfugil und
    // Zobiris (mit Strolch) zu Hilfe und wird bei jedem besiegten Helfer stärker.
    [TOTEM_GENGAR] =
    {
        .name = COMPOUND_STRING("Totem Gengar"),
        .nameDE = COMPOUND_STRING("Totem-Gengar"),
        .raid = RAID_TOTEM_GENGAR,
        .aura = { [STAT_SPATK] = 1, [STAT_SPEED] = 1 },
        .intro = COMPOUND_STRING("A grin glows in the darkness...\nThe totem {B_OPPONENT_MON1_NAME} appears!\p"),
        .introDE = COMPOUND_STRING("Ein Grinsen leuchtet im Dunkeln...\nDas Totem-{B_OPPONENT_MON1_NAME} erscheint!\p"),
        .callOrder = TOTEM_CALL_IN_ORDER,
        .maxCalls = 3,
        .firstCallTurn = 1,
        .turnsBetweenCalls = 1,
        .partnerFaintBoost = { [STAT_SPATK] = 1 },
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
    },
};
