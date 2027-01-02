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
#define TOTEM_LILLIGANT 6
#define TOTEM_NIGHTMARE 7 // no real totem: the MISDREAVUS in the well of MOSSGROVE (see dream.py)
#define TOTEM_ANCHOR    8 // no real totem: the DHELMISE in the tide pool (see voyage.py)
#define TOTEM_TIDE      9 // no real totem: the JELLICENT of PALMERA BEACH (see tide.py)
#define TOTEM_GLALIE    10 // the second trial: the ICE HALL of the FROSTHORN (see frost.py)
#define TOTEM_COUNT     11

#endif // GUARD_CONSTANTS_TOURMALINE_TOTEMS_H
