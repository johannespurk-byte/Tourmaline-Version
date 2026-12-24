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
#define RAID_COUNT              12

// in the list of the raid guide (VAR_RESULT) besides the numbers above
#define RAID_LIST_CANCEL        0x7E

// what Tourmaline_BufferRaidText puts into gStringVar4 (VAR_0x8005)
#define RAID_TEXT_OFFER         0
#define RAID_TEXT_DECLINE       1
#define RAID_TEXT_GO            2
#define RAID_TEXT_CLEARED       3
#define RAID_TEXT_LOCKED        4
#define RAID_TEXT_WELCOME       5
#define RAID_TEXT_LOST          6

// what Tourmaline_GetRaidState returns
#define RAID_STATE_OPEN         0
#define RAID_STATE_CLEARED      1 // won, cannot be fought again
#define RAID_STATE_LOCKED       2 // needs more badges

#endif // GUARD_CONSTANTS_TOURMALINE_RAIDS_H
