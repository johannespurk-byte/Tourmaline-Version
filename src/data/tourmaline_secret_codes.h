// Tourmaline: die Geheimcodes des Hauptmenüs (GEHEIMCODES).
//
// So kommt ein neuer Code dazu: einen Eintrag unten anhängen.
//
//   .code      Was der Spieler eintippt, höchstens 11 Zeichen. Groß- und Kleinschreibung zählen gleich.
//   .rewards   Bis zu 8 Belohnungen:
//                GIFT_ITEM(ITEM_RARE_CANDY, 5)          5 Items in den Beutel
//                GIFT_MONEY(10000)                      Geld
//                GIFT_MON(SPECIES_EEVEE, 10)            ein Pokémon (ins Team, sonst in den PC)
//                GIFT_SHINY_MON(SPECIES_EEVEE, 10)      dasselbe, aber schillernd
//                GIFT_FLAG(FLAG_...)                    setzt eine Flag, z. B. um ein Event im Spiel freizuschalten
//   .message   Optional: ein Text, der nach den Belohnungen erscheint (englisch).
//   .messageDE Optional: derselbe Text auf Deutsch.
//   .reusable  Optional: TRUE, wenn der Code beliebig oft eingelöst werden darf.
//
// Wichtig: Ob ein Code schon eingelöst wurde, steht im Spielstand unter seiner Nummer in dieser
// Liste. Neue Codes deshalb immer HINTEN anhängen und keine alten löschen oder umsortieren,
// sonst gelten bei alten Spielständen die falschen Codes als eingelöst. Einen Code abschalten:
// .code auf etwas Unmögliches setzen, statt ihn zu löschen.
// Platz ist für 1280 Codes (mehr: TOURMALINE_MAX_SECRET_CODES in include/global.h erhöhen).

static const struct SecretCode sSecretCodes[] =
{
    // 0
    {
        .code = COMPOUND_STRING("TOURMALINE"),
        .rewards = { GIFT_ITEM(ITEM_RARE_CANDY, 5), GIFT_ITEM(ITEM_MASTER_BALL, 1) },
    },
    // 1
    {
        .code = COMPOUND_STRING("WILLKOMMEN"),
        .rewards = { GIFT_ITEM(ITEM_POKE_BALL, 10), GIFT_ITEM(ITEM_POTION, 5), GIFT_MONEY(3000) },
    },
    // 2
    {
        .code = COMPOUND_STRING("DARTIRI"),
        .rewards = { GIFT_SHINY_MON(SPECIES_FLETCHLING, 5) },
        .message = COMPOUND_STRING("It looks at you as if\nit knew you."),
        .messageDE = COMPOUND_STRING("Es sieht dich an, als würde\nes dich kennen."),
    },
    // 3
    {
        .code = COMPOUND_STRING("INFINITYUP"),
        .rewards =
        {
            GIFT_ITEM(ITEM_INFINITY_HP_UP, 1),
            GIFT_ITEM(ITEM_INFINITY_PROTEIN, 1),
            GIFT_ITEM(ITEM_INFINITY_IRON, 1),
            GIFT_ITEM(ITEM_INFINITY_CARBOS, 1),
            GIFT_ITEM(ITEM_INFINITY_CALCIUM, 1),
            GIFT_ITEM(ITEM_INFINITY_ZINC, 1),
        },
        .message = COMPOUND_STRING("These vitamins never run out.\nUse them from the BAG!"),
        .messageDE = COMPOUND_STRING("Diese Vitamine gehen nie aus.\nBenutze sie im BEUTEL!"),
    },
    // 4
    {
        .code = COMPOUND_STRING("MEGASTEIN1"),
        .rewards =
        {
            GIFT_ITEM(ITEM_VENUSAURITE_Z, 1),
            GIFT_ITEM(ITEM_BLASTOISINITE_Z, 1),
            GIFT_ITEM(ITEM_CHARIZARDITE_Z, 1),
            GIFT_ITEM(ITEM_BUTTERFREENITE, 1),
            GIFT_ITEM(ITEM_PIKACHUNITE, 1),
            GIFT_ITEM(ITEM_MEOWTHITE, 1),
            GIFT_ITEM(ITEM_MACHAMPITE, 1),
            GIFT_ITEM(ITEM_MEGA_RING, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 5
    {
        .code = COMPOUND_STRING("MEGASTEIN2"),
        .rewards =
        {
            GIFT_ITEM(ITEM_GENGARITE_Z, 1),
            GIFT_ITEM(ITEM_KINGLERITE, 1),
            GIFT_ITEM(ITEM_LAPRASITE, 1),
            GIFT_ITEM(ITEM_EEVITE, 1),
            GIFT_ITEM(ITEM_SNORLAXITE, 1),
            GIFT_ITEM(ITEM_GARBODORITE, 1),
            GIFT_ITEM(ITEM_MELMETALITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 6
    {
        .code = COMPOUND_STRING("MEGASTEIN3"),
        .rewards =
        {
            GIFT_ITEM(ITEM_RILLABOOMITE, 1),
            GIFT_ITEM(ITEM_CINDERACITE, 1),
            GIFT_ITEM(ITEM_INTELEONITE, 1),
            GIFT_ITEM(ITEM_CORVIKNIGHTITE, 1),
            GIFT_ITEM(ITEM_ORBEETLITE, 1),
            GIFT_ITEM(ITEM_DREDNAWITE, 1),
            GIFT_ITEM(ITEM_COALOSSALITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 7
    {
        .code = COMPOUND_STRING("MEGASTEIN4"),
        .rewards =
        {
            GIFT_ITEM(ITEM_FLAPPLITE, 1),
            GIFT_ITEM(ITEM_APPLETUNITE, 1),
            GIFT_ITEM(ITEM_SANDACONDITE, 1),
            GIFT_ITEM(ITEM_TOXTRICITITE_X, 1),
            GIFT_ITEM(ITEM_TOXTRICITITE_Y, 1),
            GIFT_ITEM(ITEM_CENTISKORCHITE, 1),
            GIFT_ITEM(ITEM_HATTERENITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 8
    {
        .code = COMPOUND_STRING("MEGASTEIN5"),
        .rewards =
        {
            GIFT_ITEM(ITEM_GRIMMSNARLITE, 1),
            GIFT_ITEM(ITEM_ALCREMITE, 1),
            GIFT_ITEM(ITEM_COPPERAJITE, 1),
            GIFT_ITEM(ITEM_DURALUDITE, 1),
            GIFT_ITEM(ITEM_URSHIFITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 9
    {
        .code = COMPOUND_STRING("MEGASTEIN6"),
        .rewards =
        {
            GIFT_ITEM(ITEM_CALYREXITE_S, 1),
            GIFT_ITEM(ITEM_CALYREXITE_I, 1),
            GIFT_ITEM(ITEM_EXPLOUDITE, 1),
            GIFT_ITEM(ITEM_YVELTALITE, 1),
            GIFT_ITEM(ITEM_XERNEASITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 10
    {
        .code = COMPOUND_STRING("MEGASTEIN7"),
        .rewards =
        {
            GIFT_ITEM(ITEM_FLYGONITE, 1),
            GIFT_ITEM(ITEM_VIVILLONITE, 1),
            GIFT_ITEM(ITEM_GOGOATITE, 1),
            GIFT_ITEM(ITEM_VOLCANIONITE, 1),
            GIFT_ITEM(ITEM_ETERNATUSITE, 1),
            GIFT_ITEM(ITEM_LUNATONITE, 1),
            GIFT_ITEM(ITEM_SOLROCKITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 11
    {
        .code = COMPOUND_STRING("MEGASTEIN8"),
        .rewards =
        {
            GIFT_ITEM(ITEM_HO_OHNITE, 1),
            GIFT_ITEM(ITEM_LUGIANITE, 1),
            GIFT_ITEM(ITEM_GROUDONITE, 1),
            GIFT_ITEM(ITEM_KYOGRITE, 1),
            GIFT_ITEM(ITEM_REGIGIGASITE, 1),
            GIFT_ITEM(ITEM_JADE_ORB, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 12
    {
        .code = COMPOUND_STRING("MEGASTEIN9"),
        .rewards =
        {
            GIFT_ITEM(ITEM_ZOROARKITE, 1),
            GIFT_ITEM(ITEM_HISUI_ZOROARKITE, 1),
            GIFT_ITEM(ITEM_LUXRAYITE, 1),
            GIFT_ITEM(ITEM_GALVANTULITE, 1),
            GIFT_ITEM(ITEM_TROPIUSITE, 1),
            GIFT_ITEM(ITEM_FURRETITE, 1),
            GIFT_ITEM(ITEM_FLAMIGONITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 13
    {
        .code = COMPOUND_STRING("MEGASTEIN10"),
        .rewards =
        {
            GIFT_ITEM(ITEM_ORACERVIDITE, 1),
            GIFT_ITEM(ITEM_FENRIGORITE, 1),
            GIFT_ITEM(ITEM_TOXOLOTLITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 14
    {
        .code = COMPOUND_STRING("ETERNIA"),
        .rewards =
        {
            GIFT_MON(SPECIES_FERNAWN, 5),
            GIFT_MON(SPECIES_KINDLUP, 5),
            GIFT_MON(SPECIES_GILLKIN, 5),
            GIFT_MON(SPECIES_TOXIKIT, 5),
            GIFT_MON(SPECIES_HOOPLET, 5),
            GIFT_MON(SPECIES_CHIMELET, 5),
        },
        .message = COMPOUND_STRING("The new Pokémon of Eternia\nwant to travel with you."),
        .messageDE = COMPOUND_STRING("Die neuen Pokémon von Eternia\nwollen mit dir reisen."),
    },
    // 15
    {
        .code = COMPOUND_STRING("MEGASTEIN11"),
        .rewards =
        {
            GIFT_ITEM(ITEM_HAXORITE, 1),
            GIFT_ITEM(ITEM_DRAGAPULTITE, 1),
            GIFT_ITEM(ITEM_HYDREIGONITE, 1),
            GIFT_ITEM(ITEM_KINGDRANITE, 1),
            GIFT_ITEM(ITEM_CRESCENDRAKITE, 1),
        },
        .message = COMPOUND_STRING("New Mega Stones! Hold one and\nMega Evolve in battle."),
        .messageDE = COMPOUND_STRING("Neue Mega-Steine! Trag einen und\nnutze die Mega-Entwicklung."),
    },
    // 16
    {
        .code = COMPOUND_STRING("RAIDALARM"),
        .rewards =
        {
            GIFT_FLAG(FLAG_TOURMALINE_ALL_RAIDS),
        },
        .message = COMPOUND_STRING("Raid energy surges across Hoenn!\nEvery raid can be found now!"),
        .messageDE = COMPOUND_STRING("Raid-Energie strömt durch Hoenn!\nAlle Raids sind jetzt zu finden!"),
    },
    // 17
    {
        .code = COMPOUND_STRING("PESTUIN"),
        .rewards =
        {
            GIFT_MON(SPECIES_PLAGUIN, 20),
            GIFT_ITEM(ITEM_PLAGUINITE, 1),
        },
        .message = COMPOUND_STRING("The plague doctor will see\nyou now."),
        .messageDE = COMPOUND_STRING("Der Pest-Doktor hat jetzt\nZeit für dich."),
    },
    // 18
    {
        .code = COMPOUND_STRING("EVOLI"),
        .rewards =
        {
            GIFT_MON(SPECIES_EEVEE, 10),
            GIFT_ITEM(ITEM_DUSK_STONE, 1),
            GIFT_ITEM(ITEM_DRAGON_SCALE, 1),
            GIFT_ITEM(ITEM_METAL_COAT, 1),
            GIFT_ITEM(ITEM_HARD_STONE, 1),
            GIFT_ITEM(ITEM_BLACK_SLUDGE, 1),
            GIFT_ITEM(ITEM_SHARP_BEAK, 1),
        },
        .message = COMPOUND_STRING("Eevee can become ten more\nPokémon now!"),
        .messageDE = COMPOUND_STRING("Evoli kann jetzt zu zehn weiteren\nPokémon werden!"),
    },
    // 19
    {
        .code = COMPOUND_STRING("UNENDLICH"),
        .rewards =
        {
            GIFT_ITEM(ITEM_INFINITE_CANDY, 1),
            GIFT_ITEM(ITEM_INFINITE_REPEL, 1),
            GIFT_ITEM(ITEM_POKE_VIAL, 1),
        },
        .message = COMPOUND_STRING("Three items that never\nrun out!"),
        .messageDE = COMPOUND_STRING("Drei Items, die niemals\nzu Ende gehen!"),
    },
    // 20
    {
        .code = COMPOUND_STRING("TRAUMSCHAF"),
        .rewards = { GIFT_MON(SPECIES_MAREEP_ETERNIA, 5) },
        .message = COMPOUND_STRING("Mareep of Eternia hopes that\nyou sleep well!"),
        .messageDE = COMPOUND_STRING("Eternia-Voltilamm wünscht dir\nsüße Träume!"),
    },
    // 21
    {
        .code = COMPOUND_STRING("GLUTROSE"),
        .rewards =
        {
            GIFT_MON(SPECIES_BUDEW_ETERNIA, 5),
            GIFT_ITEM(ITEM_FIRE_STONE, 1),
        },
        .message = COMPOUND_STRING("Budew of Eternia keeps\nyou warm!"),
        .messageDE = COMPOUND_STRING("Eternia-Knospi hält dich\nschön warm!"),
    },
    // 22
    {
        .code = COMPOUND_STRING("TURMALIN"),
        .rewards =
        {
            GIFT_MON(SPECIES_ROLYCOLY_ETERNIA, 5),
            GIFT_ITEM(ITEM_COALOSSALITE, 1),
        },
        .message = COMPOUND_STRING("Rolycoly of Eternia rolls\nyour way!"),
        .messageDE = COMPOUND_STRING("Eternia-Klonkett kommt zu\ndir gerollt!"),
    },
    // 23
    {
        .code = COMPOUND_STRING("SEELENLICHT"),
        .rewards =
        {
            GIFT_MON(SPECIES_CATERPIE_ETERNIA, 5),
            GIFT_ITEM(ITEM_BUTTERFREENITE, 1),
        },
        .message = COMPOUND_STRING("Caterpie of Eternia lights\nyour way!"),
        .messageDE = COMPOUND_STRING("Eternia-Raupy leuchtet dir\nden Weg!"),
    },
    // 24
    {
        .code = COMPOUND_STRING("PHARAO"),
        .rewards =
        {
            GIFT_MON(SPECIES_SNIVY_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Snivy of Eternia expects\na bow!"),
        .messageDE = COMPOUND_STRING("Eternia-Serpifeu erwartet eine\nVerbeugung!"),
    },
    // 25
    {
        .code = COMPOUND_STRING("TROMMEL"),
        .rewards =
        {
            GIFT_MON(SPECIES_CHIMCHAR_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Chimchar of Eternia gives\nyou the beat!"),
        .messageDE = COMPOUND_STRING("Eternia-Panflam gibt dir\nden Takt vor!"),
    },
    // 26
    {
        .code = COMPOUND_STRING("ROBBALL"),
        .rewards =
        {
            GIFT_MON(SPECIES_SPHEAL_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Spheal of Eternia invites you\nto a hot spring!"),
        .messageDE = COMPOUND_STRING("Eternia-Seemops lädt dich in\ndie heiße Quelle ein!"),
    },
    // 27
    {
        .code = COMPOUND_STRING("SANDHAI"),
        .rewards =
        {
            GIFT_MON(SPECIES_CARVANHA_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Carvanha of Eternia swims\nthrough the sand to you!"),
        .messageDE = COMPOUND_STRING("Eternia-Kanivanha schwimmt durch\nden Sand zu dir!"),
    },
    // 28
    {
        .code = COMPOUND_STRING("GEWITTER"),
        .rewards =
        {
            GIFT_MON(SPECIES_SWABLU_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Swablu of Eternia brings\nsome rain!"),
        .messageDE = COMPOUND_STRING("Eternia-Wablu bringt etwas\nRegen mit!"),
    },
    // 29
    {
        .code = COMPOUND_STRING("WALDTEMPEL"),
        .rewards =
        {
            GIFT_MON(SPECIES_ARON_ETERNIA, 5),
            GIFT_ITEM(ITEM_LEAF_STONE, 1),
            GIFT_ITEM(ITEM_AGGRONITE, 1),
        },
        .message = COMPOUND_STRING("Aron of Eternia guards\nyou now!"),
        .messageDE = COMPOUND_STRING("Eternia-Stollunior bewacht jetzt\ndich!"),
    },
    // 30
    {
        .code = COMPOUND_STRING("ZUCKERWATTE"),
        .rewards =
        {
            GIFT_MON(SPECIES_GASTLY_ETERNIA, 5),
            GIFT_ITEM(ITEM_SHINY_STONE, 1),
            GIFT_ITEM(ITEM_GENGARITE, 1),
        },
        .message = COMPOUND_STRING("Gastly of Eternia is sweet,\nbut it bites!"),
        .messageDE = COMPOUND_STRING("Eternia-Nebulak ist süß,\naber es beißt!"),
    },
    // 31
    {
        .code = COMPOUND_STRING("GLOCKENTURM"),
        .rewards =
        {
            GIFT_MON(SPECIES_BELDUM_ETERNIA, 5),
            GIFT_ITEM(ITEM_METAGROSSITE, 1),
        },
        .message = COMPOUND_STRING("Beldum of Eternia rings\nfor you!"),
        .messageDE = COMPOUND_STRING("Eternia-Tanhel läutet\nfür dich!"),
    },
    // 32
    {
        .code = COMPOUND_STRING("HIMMELSWAL"),
        .rewards =
        {
            GIFT_MON(SPECIES_WAILMER_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Wailmer of Eternia comes down\nfrom the clouds!"),
        .messageDE = COMPOUND_STRING("Eternia-Wailmer schwebt aus den\nWolken herab!"),
    },
    // 33
    {
        .code = COMPOUND_STRING("MANTIKOR"),
        .rewards =
        {
            GIFT_MON(SPECIES_SKORUPI_ETERNIA, 5),
        },
        .message = COMPOUND_STRING("Skorupi of Eternia roars\nas loudly as it can!"),
        .messageDE = COMPOUND_STRING("Eternia-Pionskora brüllt, so laut\nes nur kann!"),
    },
    // 34: DAD whispers it at the very beginning
    {
        .code = COMPOUND_STRING("BEGINNING"),
        .rewards =
        {
            GIFT_ITEM(ITEM_POKE_BALL, 10),
            GIFT_ITEM(ITEM_POTION, 5),
            GIFT_ITEM(ITEM_RARE_CANDY, 3),
        },
        .message = COMPOUND_STRING("Every journey has a beginning.\nHave fun, says DAD!"),
        .messageDE = COMPOUND_STRING("Jede Reise hat einen Anfang.\nViel Spaß, sagt PAPA!"),
    },
};
