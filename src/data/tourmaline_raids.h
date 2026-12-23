// Tourmaline: die Raid-Bosse.
//
// So kommt ein neuer Raid dazu (bis zu 512, mehr mit TOURMALINE_MAX_RAIDS in include/global.h):
//   1. In include/constants/tourmaline_raids.h eine neue Nummer anlegen (RAID_...) und
//      RAID_COUNT um eins erhöhen.
//   2. Unten einen Eintrag [RAID_...] = { ... } anhängen.
//   3. Eine Person auf einer Karte bekommt dieses Skript (das ist alles):
//          MeineKarte_EventScript_RaidX::
//              setvar VAR_0x8004, RAID_...
//              goto Common_EventScript_RaidGuide
//      (Vorlage: LittlerootTown_EventScript_RaidGuide in data/maps/LittlerootTown/scripts.inc)
//
// Ob ein Raid gewonnen wurde, steht im Spielstand unter seiner Nummer. Deshalb Nummern nie
// neu vergeben oder umsortieren, nur neue hinten anhängen.
//
// Die Raid-Art (.raidType):
//   RAID_TYPE_NORMAL   (Standard) Kein Tera, kein Dynamax. Der Boss kann in einer Phase mega-entwickeln.
//   RAID_TYPE_MEGA     Mega-Raid: Der Boss mega-entwickelt sich in einer Phase (.megaEvolve).
//                      Der Spieler darf Mega-Entwicklung und Z-Attacken benutzen.
//   RAID_TYPE_TERA     Tera-Raid: Der Boss ist von Anfang an terakristallisiert (.teraType), und jede
//                      Phase kann seinen Tera-Typ ändern. Der Spieler darf terakristallisieren, auch
//                      ohne geladene Tera-Kugel. Keine Mega-Entwicklung, kein Dynamax.
//   RAID_TYPE_DYNAMAX  Dynamax-Raid: Der Boss ist den ganzen Kampf dynamaximiert (mit .gigantamax =
//                      TRUE gigadynamaximiert, wenn es die Form gibt). Der Spieler darf dynamaximieren,
//                      auch ohne Dynamax-Band. Keine Mega-Entwicklung, kein Tera.
//   Von sich aus benutzt der Boss nie Mega, Z, Dynamax oder Tera: Das kommt nur vom Raid.
//   .teraType          Tera-Raid: Tera-Typ zu Beginn (TYPE_FIRE, TYPE_STELLAR, ...). Ohne: sein eigener.
//   .gigantamax        Dynamax-Raid: TRUE = Gigadynamax statt Dynamax.
//   .blockPlayerGimmicks  Was der Spieler in diesem Raid NICHT darf, auch wenn die Raid-Art es erlaubt:
//                      RAID_GIMMICK_MEGA | RAID_GIMMICK_Z | RAID_GIMMICK_ULTRA_BURST
//                      | RAID_GIMMICK_DYNAMAX | RAID_GIMMICK_TERA, oder RAID_GIMMICK_ALL für alles.
//   Im Raid färben sich Textbox und Menüs in der Farbe der Raid-Art (Mega lila, Tera türkis,
//   Dynamax rot, Normal orange), und der Kampfbeginn nennt die Raid-Art.
//
// Der Boss:
//   .name / .nameDE   Name des Raids (englisch / deutsch), z. B. im Angebot der Raid-Führerin
//   .species .level   Pokémon und Level
//   .nature           Wesen (NATURE_ADAMANT, NATURE_TIMID, ...)
//   .heldItem         Getragenes Item. Soll der Boss mega-entwickeln, muss es sein Mega-Stein sein!
//   .abilityNum       Fähigkeit: 0, 1 oder 2 (2 = versteckte Fähigkeit)
//   .shiny            TRUE = schillernd
//   .ivs / .evs       { KP, Angriff, Verteidigung, Initiative, Sp.-Angriff, Sp.-Verteidigung }
//                     IVs bis 31, EVs bis 252 je Wert (keine Obergrenze für die Summe)
//   .moves            Vier Attacken. Ohne Angabe: die Attacken, die es auf seinem Level kann
//   .hpPercent        KP in Prozent: 300 = dreimal so viele KP wie normal. Ohne Angabe: normal
//   .music            Eigene Kampfmusik (MUS_...). Ohne Angabe: das Raid-Thema
//   .allowBag         TRUE = der Spieler darf Items benutzen (Pokébälle gehen trotzdem nie)
//   .rewards          Bis zu 8 Belohnungen für den ersten Sieg, wie bei den Geheimcodes:
//                     GIFT_ITEM(item, anzahl), GIFT_MONEY(betrag), GIFT_MON(pokémon, level),
//                     GIFT_SHINY_MON(pokémon, level), GIFT_FLAG(flag)
//   .repeatable       TRUE = der Raid kann nach dem ersten Sieg erneut gekämpft werden
//                     (Belohnungen gibt es nur beim ersten Sieg)
//
// Die Phasen (.numPhases = wie viele Phasenwechsel, höchstens 8):
//   Der Boss hat numPhases + 1 Lebensbalken. Statt zu besiegen zu sein, wechselt er die Phase.
//   Jede Phase kann alles Folgende; was fehlt, passiert nicht.
//   .hpThreshold   Bei wie viel % KP die Phase beginnt. 0 = erst wenn er besiegt wäre.
//                  (Die Phasen der Reihe nach mit sinkenden Werten angeben.)
//   .healPercent   Wie viel % seiner KP er zurückbekommt (100 = alle)
//   .megaEvolve    TRUE = er mega-entwickelt sich (braucht seinen Mega-Stein als .heldItem)
//   .cureStatus    TRUE = Schlaf, Gift, Verbrennung usw. verschwinden
//   .clearDrops    TRUE = seine gesenkten Statuswerte gehen auf normal zurück
//   .boosts        Statuswerte, die steigen: { [STAT_ATK] = 1, [STAT_SPEED] = 2 }
//                  (STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, STAT_SPDEF, STAT_ACC, STAT_EVASION)
//   .moves         Neue Attacken: { MOVE_A, MOVE_B, MOVE_NONE, MOVE_NONE }
//                  MOVE_NONE behält die Attacke auf diesem Platz.
//   .ability       Neue Fähigkeit, z. B. ABILITY_INTIMIDATE
//   .shield        Barriere: so viel % weniger Schaden nimmt er ab jetzt (höchstens 90).
//                  RAID_SHIELD_OFF nimmt die Barriere wieder weg.
//   .weather       Wetter, das bleibt: RAID_WEATHER_RAIN, _SUN, _SANDSTORM, _HAIL, _SNOW, _FOG,
//                  _THUNDERSTORM (Gewitter), _AURORA (Polarlicht), _ECLIPSE (Finsternis)
//   .terrain       Feld, das bleibt: RAID_TERRAIN_GRASSY, _MISTY, _ELECTRIC, _PSYCHIC, _TOXIC, _MAGMA
//   .room          Raum bis zum Ende: RAID_ROOM_TRICK (Bizarroraum), _WONDER (Wunderraum), _MAGIC (Magieraum)
//   .playerStatus  Das Pokémon des Spielers bekommt einen Status: RAID_STATUS_POISON, _TOXIC,
//                  _BURN, _PARALYSIS, _SLEEP, _FREEZE, _FROSTBITE
//                  (nicht, wenn es schon einen hat oder dagegen immun ist, z. B. Gift-Typ)
//   .playerStats   Statuswerte des Spieler-Pokémon ändern: { [STAT_ATK] = -1, [STAT_SPEED] = -2 }
//   .clearPlayerBoosts  TRUE = die gesteigerten Werte des Spieler-Pokémon gehen auf normal zurück
//   .species       Der Boss verwandelt sich in diese Art, z. B. SPECIES_GROUDON_PRIMAL (Proto-Groudon).
//                  Seine KP bleiben, Werte, Typen und Fähigkeit kommen von der neuen Art.
//                  Wird er gefangen, ist er wieder die Art vom Kampfbeginn.
//   .teraType      Tera-Raid: sein neuer Tera-Typ, z. B. TYPE_WATER
//   .heldItem      Er trägt ab jetzt dieses Item (z. B. einen Mega-Stein vor .megaEvolve)
//   .message / .messageDE   Eigener Text beim Phasenwechsel. Ohne: ein Standardtext.
//                  {B_OPPONENT_MON1_NAME} steht für den Boss, {B_PLAYER_MON1_NAME} für das
//                  Pokémon des Spielers.
//
// Der Auftakt (.hasOpening = TRUE, .opening = { ... }):
//   Wie eine Phase, nur gleich zu Kampfbeginn, z. B. für Wetter, Barriere oder einen Status
//   beim Spieler. .hpThreshold und .healPercent zählen hier nicht.
//   Bei Tera- und Dynamax-Raids gibt es den Auftakt immer (dann verwandelt sich der Boss).
//
// Die Reihenfolge in einer Phase: Text, neue Art, Dynamax/Tera, Heilung, Item, Mega-Entwicklung,
// Fähigkeit, Werte, Attacken, Barriere, Wetter, Feld, Status und Werte beim Spieler.

static const struct RaidBoss sRaids[RAID_COUNT] =
{
    // Ein leichter Raid für den Anfang: Audino, das bei seinem Phasenwechsel mega-entwickelt.
    [RAID_TRAINING_AUDINO] =
    {
        .name = COMPOUND_STRING("Mega Audino Training Raid"),
        .nameDE = COMPOUND_STRING("Mega-Audino-Trainingsraid"),
        .species = SPECIES_AUDINO,
        .raidType = RAID_TYPE_MEGA,
        .level = 2,
        .nature = NATURE_HARDY,
        .heldItem = ITEM_AUDINITE,
        .moves = { MOVE_POUND, MOVE_GROWL, MOVE_NONE, MOVE_NONE },
        .allowBag = TRUE,
        .numPhases = 1,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 50,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .boosts = { [STAT_SPATK] = 1 },
                .moves = { MOVE_NONE, MOVE_DISARMING_VOICE, MOVE_NONE, MOVE_NONE },
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} refuses to fall!\nA bright aura surrounds it!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} will nicht aufgeben!\nEine helle Aura umgibt es!"),
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RARE_CANDY, 2),
            GIFT_ITEM(ITEM_SUPER_POTION, 3),
            GIFT_MONEY(1000),
        },
        .repeatable = TRUE,
    },

    // Ein harter Raid für später: Mega-Absol mit Auftakt und vier Phasenwechseln.
    // (Noch keiner Person im Spiel zugeteilt; als Vorlage für alle Einstellungen gedacht.)
    [RAID_MEGA_ABSOL] =
    {
        .name = COMPOUND_STRING("Mega Absol Raid"),
        .nameDE = COMPOUND_STRING("Mega-Absol-Raid"),
        .species = SPECIES_ABSOL,
        .raidType = RAID_TYPE_MEGA,
        .catchMode = RAID_CATCH_GUARANTEED, // nach der letzten Phase fangbar
        .level = 40,
        .nature = NATURE_ADAMANT,
        .heldItem = ITEM_ABSOLITE,
        .abilityNum = 2,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .evs = { 252, 252, 0, 252, 0, 0 },
        .moves = { MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SWORDS_DANCE, MOVE_QUICK_ATTACK },
        .hpPercent = 200,
        .hasOpening = TRUE,
        .opening =
        {
            .weather = RAID_WEATHER_ECLIPSE,
            .shield = 30,
            .message = COMPOUND_STRING("A dark fog rises around\n{B_OPPONENT_MON1_NAME}!"),
            .messageDE = COMPOUND_STRING("Dunkler Nebel steigt um\n{B_OPPONENT_MON1_NAME} auf!"),
        },
        .numPhases = 4,
        .phases =
        {
            {
                .hpThreshold = 60,
                .boosts = { [STAT_SPEED] = 1 },
                .playerStats = { [STAT_ATK] = -1 },
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} senses danger\nand grows faster!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} spürt die Gefahr\nund wird schneller!"),
            },
            {
                .hpThreshold = 0,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .boosts = { [STAT_ATK] = 1, [STAT_DEF] = 1, [STAT_SPDEF] = 1 },
                .moves = { MOVE_NONE, MOVE_PLAY_ROUGH, MOVE_NONE, MOVE_SUCKER_PUNCH },
                .shield = RAID_SHIELD_OFF,
                .playerStatus = RAID_STATUS_POISON,
            },
            {
                .hpThreshold = 40,
                .weather = RAID_WEATHER_SANDSTORM,
                .clearPlayerBoosts = TRUE,
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lets out\na furious howl!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} stößt ein\nwütendes Heulen aus!"),
            },
            {
                .hpThreshold = 0,
                .healPercent = 50,
                .boosts = { [STAT_ATK] = 2 },
                .ability = ABILITY_TOUGH_CLAWS,
                .terrain = RAID_TERRAIN_PSYCHIC,
                .room = RAID_ROOM_WONDER,
                .shield = 20,
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is enraged!\nThis is its last stand!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} rast vor Wut!\nDas ist sein letztes Aufbäumen!"),
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_ABSOLITE, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
            GIFT_MONEY(10000),
        },
    },

    // Vorlage: ein Raid, in dem der Boss die Art wechselt. Groudon wird zu Proto-Groudon.
    [RAID_PRIMAL_GROUDON] =
    {
        .name = COMPOUND_STRING("Primal Groudon Raid"),
        .nameDE = COMPOUND_STRING("Proto-Groudon-Raid"),
        .species = SPECIES_GROUDON,
        .raidType = RAID_TYPE_NORMAL,
        .level = 70,
        .nature = NATURE_ADAMANT,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .moves = { MOVE_PRECIPICE_BLADES, MOVE_FIRE_PUNCH, MOVE_STONE_EDGE, MOVE_BULK_UP },
        .hpPercent = 250,
        .numPhases = 2,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 100,
                .species = SPECIES_GROUDON_PRIMAL,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .weather = RAID_WEATHER_SUN,
                .terrain = RAID_TERRAIN_MAGMA,
                .message = COMPOUND_STRING("The ground shakes!\n{B_OPPONENT_MON1_NAME} reverts to its primal form!"),
                .messageDE = COMPOUND_STRING("Die Erde bebt!\n{B_OPPONENT_MON1_NAME} kehrt zum Ursprung zurück!"),
            },
            {
                .hpThreshold = 30,
                .boosts = { [STAT_ATK] = 1, [STAT_DEF] = 1 },
                .moves = { MOVE_NONE, MOVE_HEAT_CRASH, MOVE_NONE, MOVE_NONE },
                .shield = 30,
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RED_ORB, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 10),
        },
        .catchMode = RAID_CATCH_RANDOM,
    },

    // Vorlage: Tera-Raid. Dragoran wechselt mit jeder Phase den Tera-Typ.
    [RAID_TERA_DRAGONITE] =
    {
        .name = COMPOUND_STRING("Tera Dragonite Raid"),
        .nameDE = COMPOUND_STRING("Tera-Dragoran-Raid"),
        .species = SPECIES_DRAGONITE,
        .raidType = RAID_TYPE_TERA,
        .teraType = TYPE_NORMAL,
        .level = 60,
        .nature = NATURE_ADAMANT,
        .abilityNum = 2,
        .moves = { MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH },
        .hpPercent = 300,
        .numPhases = 2,
        .phases =
        {
            {
                .hpThreshold = 50,
                .weather = RAID_WEATHER_THUNDERSTORM,
                .teraType = TYPE_FLYING,
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_BRAVE_BIRD },
                .shield = 40,
            },
            {
                .hpThreshold = 0,
                .healPercent = 40,
                .teraType = TYPE_STELLAR,
                .shield = RAID_SHIELD_OFF,
                .boosts = { [STAT_ATK] = 1, [STAT_SPEED] = 1 },
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
            GIFT_MONEY(20000),
        },
        .repeatable = TRUE,
    },

    // Vorlage: Dynamax-Raid. Glurak ist den ganzen Kampf über dynamaximiert, der Spieler darf auch.
    [RAID_DYNAMAX_CHARIZARD] =
    {
        .name = COMPOUND_STRING("Dynamax Charizard Raid"),
        .nameDE = COMPOUND_STRING("Dynamax-Glurak-Raid"),
        .species = SPECIES_CHARIZARD,
        .raidType = RAID_TYPE_DYNAMAX,
        .gigantamax = FALSE,
        .level = 55,
        .nature = NATURE_TIMID,
        .moves = { MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_SOLAR_BEAM },
        .hpPercent = 200,
        .blockPlayerGimmicks = 0,
        .numPhases = 1,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 60,
                .weather = RAID_WEATHER_SUN,
                .terrain = RAID_TERRAIN_MAGMA,
                .room = RAID_ROOM_MAGIC,
                .boosts = { [STAT_SPATK] = 1 },
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
            GIFT_MONEY(15000),
        },
        .repeatable = TRUE,
    },

    // Der Totem-Pokémon-Teil von TOTEM_GENGAR (src/data/tourmaline_totems.h): Gengar, das
    // die Finsternis herbeiruft und bei seinem Phasenwechsel mega-entwickelt.
    [RAID_TOTEM_GENGAR] =
    {
        .name = COMPOUND_STRING("Totem Gengar"),
        .nameDE = COMPOUND_STRING("Totem-Gengar"),
        .species = SPECIES_GENGAR,
        .raidType = RAID_TYPE_NORMAL,
        .level = 30,
        .nature = NATURE_TIMID,
        .heldItem = ITEM_GENGARITE,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .evs = { 4, 0, 0, 252, 252, 0 },
        .moves = { MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_HYPNOSIS, MOVE_DREAM_EATER },
        .hpPercent = 200,
        .allowBag = TRUE,
        .hasOpening = TRUE,
        .opening =
        {
            .weather = RAID_WEATHER_ECLIPSE,
            .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} swallows the light!\nThe sky turns black!"),
            .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschluckt das Licht!\nDer Himmel wird schwarz!"),
        },
        .numPhases = 1,
        .phases =
        {
            {
                .hpThreshold = 0,
                .healPercent = 60,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .clearDrops = TRUE,
                .boosts = { [STAT_SPATK] = 1 },
                .moves = { MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_HEX },
                .shield = 25,
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} laughs in the dark...\nIts shadow grows!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lacht in der Dunkelheit...\nSein Schatten wächst!"),
            },
        },
        .rewards =
        {
            GIFT_ITEM(ITEM_GENGARITE, 1),
            GIFT_ITEM(ITEM_RARE_CANDY, 5),
        },
        .catchMode = RAID_CATCH_NONE,
    },
};
