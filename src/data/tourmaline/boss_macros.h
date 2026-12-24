// Tourmaline: Kurzformen für die Texte in den Dateien der Raids und Totems.
// Erst Englisch, dann Deutsch. Eine Zeile hat Platz für etwa 34 Zeichen, eine Meldung für 2 Zeilen.
#ifndef GUARD_TOURMALINE_BOSS_MACROS_H
#define GUARD_TOURMALINE_BOSS_MACROS_H

#define NAME(en, de)         .name = COMPOUND_STRING(en), .nameDE = COMPOUND_STRING(de)
#define INTRO(en, de)        .intro = COMPOUND_STRING(en "\p"), .introDE = COMPOUND_STRING(de "\p")
#define MESSAGE(en, de)      .message = COMPOUND_STRING(en), .messageDE = COMPOUND_STRING(de)
#define VICTORY_TEXT(en, de) .victoryText = COMPOUND_STRING(en), .victoryTextDE = COMPOUND_STRING(de)
#define CALL_TEXT(en, de)    .callText = COMPOUND_STRING(en), .callTextDE = COMPOUND_STRING(de)
#define ARRIVE_TEXT(en, de)  .arriveText = COMPOUND_STRING(en), .arriveTextDE = COMPOUND_STRING(de)

#endif // GUARD_TOURMALINE_BOSS_MACROS_H
