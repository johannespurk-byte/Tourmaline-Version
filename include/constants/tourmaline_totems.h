#ifndef GUARD_CONSTANTS_TOURMALINE_TOTEMS_H
#define GUARD_CONSTANTS_TOURMALINE_TOTEMS_H

// Tourmaline: the numbers of the totems. A win is saved under this number: never change or reuse
// one, only add new ones at the end and raise TOTEM_COUNT (up to 255).
// The totem itself: src/data/tourmaline/totems/
#define TOTEM_GENGAR    0
#define TOTEM_TROPIUS   1
#define TOTEM_CAMERUPT  2
#define TOTEM_KINGDRA   3
#define TOTEM_AMPHAROS  4
#define TOTEM_FROSLASS  5
#define TOTEM_COUNT     6

// in the list of the totem guide (VAR_RESULT) besides the numbers above
#define TOTEM_LIST_CANCEL   0x7E

// what Tourmaline_BufferTotemText puts into gStringVar4 (VAR_0x8005)
#define TOTEM_TEXT_OFFER    0
#define TOTEM_TEXT_DECLINE  1
#define TOTEM_TEXT_GO       2
#define TOTEM_TEXT_CLEARED  3
#define TOTEM_TEXT_WELCOME  4
#define TOTEM_TEXT_LOST     5

#endif // GUARD_CONSTANTS_TOURMALINE_TOTEMS_H
