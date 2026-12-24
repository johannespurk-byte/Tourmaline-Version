#ifndef GUARD_CONSTANTS_TOURMALINE_TOTEMS_H
#define GUARD_CONSTANTS_TOURMALINE_TOTEMS_H

// Tourmaline: the ids of the totem battles in src/data/tourmaline_totems.h.
// A new totem gets the next number here, and TOTEM_COUNT grows by one (up to 255).
#define TOTEM_GENGAR    0
#define TOTEM_COUNT     1

// what Tourmaline_BufferTotemText puts into gStringVar4 (VAR_0x8005)
#define TOTEM_TEXT_OFFER    0
#define TOTEM_TEXT_DECLINE  1
#define TOTEM_TEXT_GO       2
#define TOTEM_TEXT_CLEARED  3

// the steps of the totem battle scripts (totemstep in data/battle_scripts_1.s)
#define TOTEM_STEP_OPEN           0
#define TOTEM_STEP_AURA           1
#define TOTEM_STEP_BEGIN          2
#define TOTEM_STEP_SPECIES        3
#define TOTEM_STEP_HEAL           4
#define TOTEM_STEP_ITEM           5
#define TOTEM_STEP_MEGA           6
#define TOTEM_STEP_MEGA_DONE      7
#define TOTEM_STEP_ABILITY        8
#define TOTEM_STEP_STATS          9
#define TOTEM_STEP_MOVES          10
#define TOTEM_STEP_SHIELD         11
#define TOTEM_STEP_SHIELD_ANIM    12
#define TOTEM_STEP_WEATHER        13
#define TOTEM_STEP_TERRAIN        14
#define TOTEM_STEP_ROOM           15
#define TOTEM_STEP_PLAYER_HIT     16
#define TOTEM_STEP_PLAYER_DAMAGE  17
#define TOTEM_STEP_PLAYER_STATUS  18
#define TOTEM_STEP_PLAYER_STATS   19
#define TOTEM_STEP_END            20
#define TOTEM_STEP_CALL           21
#define TOTEM_STEP_CALL_ANIM      22
#define TOTEM_STEP_SEND_OUT       23
#define TOTEM_STEP_ARRIVED        24
#define TOTEM_STEP_PARTNER_AURA   25
#define TOTEM_STEP_ARRIVE_ANIM    26
#define TOTEM_STEP_VICTORY        27
#define TOTEM_STEP_VICTORY_ANIM   28
#define TOTEM_STEP_TIME_UP        29
#define TOTEM_STEP_PLAYER_ANIM    30
#define TOTEM_STEP_HAS_OPENING    31

#endif // GUARD_CONSTANTS_TOURMALINE_TOTEMS_H
