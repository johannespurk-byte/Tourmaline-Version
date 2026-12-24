// Tourmaline: Kurzformen für die Texte in den Dateien der Raids und Totems.
// Erst Englisch, dann Deutsch. Eine Zeile hat Platz für etwa 34 Zeichen, eine Meldung für 2 Zeilen.
#ifndef GUARD_TOURMALINE_BOSS_MACROS_H
#define GUARD_TOURMALINE_BOSS_MACROS_H

#define NAME(en, de)             .name = COMPOUND_STRING(en), .nameDE = COMPOUND_STRING(de) // der Name, z. B. im Text beim Berühren
#define OFFER_TEXT(en, de)       .offerText = COMPOUND_STRING(en), .offerTextDE = COMPOUND_STRING(de) // beim Berühren; endet mit einer Ja/Nein-Frage
#define LOCKED_TEXT(en, de)      .lockedText = COMPOUND_STRING(en), .lockedTextDE = COMPOUND_STRING(de) // beim Berühren mit zu wenig Orden
#define GO_TEXT(en, de)          .goText = COMPOUND_STRING(en), .goTextDE = COMPOUND_STRING(de) // nach „Ja“
#define DECLINE_TEXT(en, de)     .declineText = COMPOUND_STRING(en), .declineTextDE = COMPOUND_STRING(de) // nach „Nein“
#define WON_TEXT(en, de)         .wonText = COMPOUND_STRING(en), .wonTextDE = COMPOUND_STRING(de) // nach dem Sieg
#define LOST_TEXT(en, de)        .lostText = COMPOUND_STRING(en), .lostTextDE = COMPOUND_STRING(de) // nach einem Kampf ohne Sieg
#define TITLE(en, de)            .title = COMPOUND_STRING(en "\p"), .titleDE = COMPOUND_STRING(de "\p") // allererste Zeile im Kampf
#define INTRO(en, de)            .intro = COMPOUND_STRING(en "\p"), .introDE = COMPOUND_STRING(de "\p") // erste Meldung im Kampf
#define AURA_TEXT(en, de)        .auraText = COMPOUND_STRING(en), .auraTextDE = COMPOUND_STRING(de) // wenn die Aura erscheint
#define VICTORY_TEXT(en, de)     .victoryText = COMPOUND_STRING(en), .victoryTextDE = COMPOUND_STRING(de) // wenn der Boss besiegt ist
#define TURN_LIMIT_TEXT(en, de)  .turnLimitText = COMPOUND_STRING(en), .turnLimitTextDE = COMPOUND_STRING(de) // wenn die Zeit um ist
#define MESSAGE(en, de)          .message = COMPOUND_STRING(en), .messageDE = COMPOUND_STRING(de) // die Meldung einer Aktion
#define CALL_TEXT(en, de)        .callText = COMPOUND_STRING(en), .callTextDE = COMPOUND_STRING(de) // das Totem ruft diesen Helfer
#define ARRIVE_TEXT(en, de)      .arriveText = COMPOUND_STRING(en), .arriveTextDE = COMPOUND_STRING(de) // der Helfer kommt an

// jede andere Meldung des Kampfes: OWN_TEXTS(TEXT(BT_STUN, "...", "..."), TEXT(BT_SHATTER, "...", "..."))
// Die Namen BT_... und die normalen Texte dazu stehen in src/tourmaline/boss_texts.h
#define OWN_TEXTS(...)           .ownTexts = (const struct BossOwnText[]) { __VA_ARGS__, {0} }
#define TEXT(id, en, de)         { id, COMPOUND_STRING(en), COMPOUND_STRING(de) }

#endif // GUARD_TOURMALINE_BOSS_MACROS_H
