// Tourmaline: die Raid-Bosse.
//
// So kommt ein neuer Raid dazu:
//   1. In include/constants/tourmaline_raids.h eine neue Nummer anlegen (RAID_...) und
//      RAID_COUNT um eins erhöhen.
//   2. Unten einen Eintrag [RAID_...] = { ... } anhängen.
//   3. In einem Karten-Skript eine Person den Raid anbieten lassen (Vorlage:
//      LittlerootTown_EventScript_RaidGuide in data/maps/LittlerootTown/scripts.inc).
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
//   .allowBag         TRUE = der Spieler darf Items benutzen (Pokébälle gehen trotzdem nie)
//   .rewards          Bis zu 4 Belohnungen für den ersten Sieg, wie bei den Geheimcodes:
//                     GIFT_ITEM(item, anzahl), GIFT_MONEY(betrag), GIFT_MON(pokémon, level),
//                     GIFT_SHINY_MON(pokémon, level), GIFT_FLAG(flag)
//   .repeatable       TRUE = der Raid kann nach dem ersten Sieg erneut gekämpft werden
//                     (Belohnungen gibt es nur beim ersten Sieg)
//
// Die Phasen (.numPhases = wie viele Phasenwechsel, höchstens 4):
//   Der Boss hat numPhases + 1 Lebensbalken. Statt zu besiegen zu sein, wechselt er die Phase.
//   .hpThreshold   Bei wie viel % KP die Phase beginnt. 0 = erst wenn er besiegt wäre.
//                  (Die Phasen der Reihe nach mit sinkenden Werten angeben.)
//   .healPercent   Wie viel % seiner KP er zurückbekommt (100 = alle)
//   .megaEvolve    TRUE = er mega-entwickelt sich (braucht seinen Mega-Stein als .heldItem)
//   .cureStatus    TRUE = Schlaf, Gift, Verbrennung usw. verschwinden
//   .boosts        Statuswerte, die steigen: { [STAT_ATK] = 1, [STAT_SPEED] = 2 }
//                  (STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, STAT_SPDEF, STAT_ACC, STAT_EVASION)
//   .moves         Neue Attacken: { MOVE_A, MOVE_B, MOVE_NONE, MOVE_NONE }
//                  MOVE_NONE behält die Attacke auf diesem Platz.
//   .message / .messageDE   Eigener Text beim Phasenwechsel. Ohne: ein Standardtext.
//                  {B_OPPONENT_MON1_NAME} steht für den Namen des Bosses.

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

    // Ein harter Raid für später: Mega-Absol mit drei Phasenwechseln.
    // (Noch keiner Person im Spiel zugeteilt; als Vorlage gedacht.)
    [RAID_MEGA_ABSOL] =
    {
        .name = COMPOUND_STRING("Mega Absol Raid"),
        .nameDE = COMPOUND_STRING("Mega-Absol-Raid"),
        .species = SPECIES_ABSOL,
        .level = 40,
        .nature = NATURE_ADAMANT,
        .heldItem = ITEM_ABSOLITE,
        .abilityNum = 2,
        .ivs = { 31, 31, 31, 31, 31, 31 },
        .evs = { 252, 252, 0, 252, 0, 0 },
        .moves = { MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SWORDS_DANCE, MOVE_QUICK_ATTACK },
        .numPhases = 3,
        .phases =
        {
            {
                .hpThreshold = 60,
                .healPercent = 0,
                .boosts = { [STAT_SPEED] = 1 },
                .message = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} senses danger\nand grows faster!"),
                .messageDE = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} spürt die Gefahr\nund wird schneller!"),
            },
            {
                .hpThreshold = 0,
                .healPercent = 100,
                .megaEvolve = TRUE,
                .cureStatus = TRUE,
                .boosts = { [STAT_ATK] = 1, [STAT_DEF] = 1, [STAT_SPDEF] = 1 },
                .moves = { MOVE_NONE, MOVE_PLAY_ROUGH, MOVE_NONE, MOVE_SUCKER_PUNCH },
            },
            {
                .hpThreshold = 0,
                .healPercent = 50,
                .boosts = { [STAT_ATK] = 2 },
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
