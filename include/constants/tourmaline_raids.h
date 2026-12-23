#ifndef GUARD_CONSTANTS_TOURMALINE_RAIDS_H
#define GUARD_CONSTANTS_TOURMALINE_RAIDS_H

// Tourmaline: the ids of the raids in src/data/tourmaline_raids.h.
// A new raid gets the next number here, and RAID_COUNT grows by one.
#define RAID_TRAINING_AUDINO  0
#define RAID_MEGA_ABSOL       1
#define RAID_PRIMAL_GROUDON   2
#define RAID_TERA_DRAGONITE   3
#define RAID_DYNAMAX_CHARIZARD 4
#define RAID_TOTEM_GENGAR     5 // the totem of TOTEM_GENGAR
#define RAID_COUNT            6

// what Tourmaline_BufferRaidText puts into gStringVar4 (VAR_0x8005)
#define RAID_TEXT_OFFER    0
#define RAID_TEXT_DECLINE  1
#define RAID_TEXT_GO       2
#define RAID_TEXT_CLEARED  3

#endif // GUARD_CONSTANTS_TOURMALINE_RAIDS_H
