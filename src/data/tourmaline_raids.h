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
//   .weather       Wetter, das bleibt: RAID_WEATHER_RAIN, _SUN, _SANDSTORM, _HAIL, _SNOW, _FOG
//   .terrain       Feld, das bleibt: RAID_TERRAIN_GRASSY, _MISTY, _ELECTRIC, _PSYCHIC
//   .playerStatus  Das Pokémon des Spielers bekommt einen Status: RAID_STATUS_POISON, _TOXIC,
//                  _BURN, _PARALYSIS, _SLEEP, _FREEZE, _FROSTBITE
//                  (nicht, wenn es schon einen hat oder dagegen immun ist, z. B. Gift-Typ)
//   .playerStats   Statuswerte des Spieler-Pokémon ändern: { [STAT_ATK] = -1, [STAT_SPEED] = -2 }
//   .clearPlayerBoosts  TRUE = die gesteigerten Werte des Spieler-Pokémon gehen auf normal zurück
//   .message / .messageDE   Eigener Text beim Phasenwechsel. Ohne: ein Standardtext.
//                  {B_OPPONENT_MON1_NAME} steht für den Boss, {B_PLAYER_MON1_NAME} für das
//                  Pokémon des Spielers.
//
// Der Auftakt (.hasOpening = TRUE, .opening = { ... }):
//   Wie eine Phase, nur gleich zu Kampfbeginn, z. B. für Wetter, Barriere oder einen Status
//   beim Spieler. .hpThreshold und .healPercent zählen hier nicht.

static const struct RaidBoss sRaids[RAID_COUNT] =
{
    // Ein leichter Raid für den Anfang: Audino, das bei seinem Phasenwechsel mega-entwickelt.
    [RAID_TRAINING_AUDINO] =
    {
        .name = COMPOUND_STRING("Mega Audino Training Raid"),
        .nameDE = COMPOUND_STRING("Mega-Audino-Trainingsraid"),
        .species = SPECIES_AUDINO,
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
            .weather = RAID_WEATHER_FOG,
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
};
