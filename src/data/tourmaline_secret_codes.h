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
// Platz ist für 1024 Codes (mehr: TOURMALINE_MAX_SECRET_CODES in include/global.h erhöhen).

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
};
