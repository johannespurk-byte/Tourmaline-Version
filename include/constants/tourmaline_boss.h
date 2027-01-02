#ifndef GUARD_CONSTANTS_TOURMALINE_BOSS_H
#define GUARD_CONSTANTS_TOURMALINE_BOSS_H

// Tourmaline: the steps of the raid and totem battle scripts (bossstep in
// data/tourmaline/boss_battle_scripts.inc; carried out by src/tourmaline/boss_action.c)
#define BOSS_STEP_OPEN            0
#define BOSS_STEP_AURA            1
#define BOSS_STEP_HAS_OPENING     2
#define BOSS_STEP_BEGIN           3
#define BOSS_STEP_SPECIES         4
#define BOSS_STEP_DYNAMAX         5
#define BOSS_STEP_TERA            6
#define BOSS_STEP_HEAL            7
#define BOSS_STEP_ITEM            8
#define BOSS_STEP_MEGA            9
#define BOSS_STEP_MEGA_DONE       10
#define BOSS_STEP_ABILITY         11
#define BOSS_STEP_STATS           12
#define BOSS_STEP_MOVES           13
#define BOSS_STEP_SHIELD          14
#define BOSS_STEP_SHIELD_ANIM     15
#define BOSS_STEP_WEATHER         16
#define BOSS_STEP_TERRAIN         17
#define BOSS_STEP_ROOM            18
#define BOSS_STEP_PLAYER_GUARDED  19
#define BOSS_STEP_PLAYER_HIT      20
#define BOSS_STEP_PLAYER_ANIM     21
#define BOSS_STEP_PLAYER_DAMAGE   22
#define BOSS_STEP_PLAYER_HEAL     23
#define BOSS_STEP_PLAYER_CURE     24
#define BOSS_STEP_PLAYER_STATUS   25
#define BOSS_STEP_PLAYER_STATS    26
#define BOSS_STEP_VICTORY         27
#define BOSS_STEP_VICTORY_ANIM    28
#define BOSS_STEP_LEAVE           29
#define BOSS_STEP_END             30
// raids
#define BOSS_STEP_CHARGE          31
#define BOSS_STEP_CHARGE_HINT     32
#define BOSS_STEP_INTERRUPT       33
#define BOSS_STEP_STUN            34
// totems
#define BOSS_STEP_CALL            36
#define BOSS_STEP_CALL_ANIM       37
#define BOSS_STEP_SEND_OUT        38
#define BOSS_STEP_ARRIVED         39
#define BOSS_STEP_ARRIVE_ANIM     40
#define BOSS_STEP_PARTNER_AURA    41
#define BOSS_STEP_CRACK           42

// what Tourmaline_GetPlaceState returns
#define PLACE_STATE_OPEN    0
#define PLACE_STATE_LOCKED  1 // not enough badges yet
#define PLACE_STATE_GONE    2 // beaten and not back yet
#define PLACE_STATE_EMPTY   3 // a raid nest without a Pokémon: it takes a Wishing Piece

// what Tourmaline_BufferPlaceText puts into gStringVar4 (VAR_0x8005)
#define PLACE_TEXT_OFFER    0
#define PLACE_TEXT_GO       1
#define PLACE_TEXT_DECLINE  2
#define PLACE_TEXT_LOCKED   3
#define PLACE_TEXT_GONE     4
#define PLACE_TEXT_LOST     5
#define PLACE_TEXT_AGAIN    6 // only raids, if a Pokémon can still fight
#define PLACE_TEXT_NEST_FIRST  7 // the raid nests
#define PLACE_TEXT_NEST_FIRST2 8
#define PLACE_TEXT_NEST_THROW  9
#define PLACE_TEXT_NEST_EMPTY  10

#endif // GUARD_CONSTANTS_TOURMALINE_BOSS_H
