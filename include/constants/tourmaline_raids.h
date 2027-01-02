#ifndef GUARD_CONSTANTS_TOURMALINE_RAIDS_H
#define GUARD_CONSTANTS_TOURMALINE_RAIDS_H

// Tourmaline: the numbers of the raids. A win is saved under this number: never change or reuse
// one, only add new ones at the end and raise RAID_COUNT (up to TOURMALINE_MAX_RAIDS).
// The boss itself: src/data/tourmaline/raids/
#define RAID_TRAINING_AUDINO    0
#define RAID_MEGA_ABSOL         1
#define RAID_PRIMAL_GROUDON     2
#define RAID_TERA_DRAGONITE     3
#define RAID_DYNAMAX_CHARIZARD  4
#define RAID_HIVE_VESPIQUEN     5
#define RAID_TERA_LAPRAS        6
#define RAID_GMAX_SNORLAX       7
#define RAID_MEGA_FENRIGORE     8
#define RAID_PRIMAL_KYOGRE      9
#define RAID_MEGA_CRESCENDRAKE  10
#define RAID_MEGA_MEWTWO        11
#define RAID_TERA_RALTS         12
#define RAID_DYNAMAX_STARYU     13
#define RAID_TEMPLE_LAIRON      14
// the raid nests: another Pokémon every day (src/tourmaline/raid_nests.c, src/data/tourmaline/raids/nests.h)
#define RAID_FIRST_NEST         15
#define RAID_NEST_TRAIL         15
#define RAID_NEST_COAST         16
#define RAID_NEST_SOUTH_BEACH   17
#define RAID_NEST_WEST_BEACH    18
#define RAID_NEST_MOSSGROVE     19
#define RAID_NEST_PALMERA       20
#define RAID_NEST_PALMERA_BAY   21
#define RAID_NEST_PALMERA_DUNES 22
#define RAID_COUNT              23

#endif // GUARD_CONSTANTS_TOURMALINE_RAIDS_H
