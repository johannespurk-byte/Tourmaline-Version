#ifndef GUARD_TOURMALINE_BATTLE_MENU_H
#define GUARD_TOURMALINE_BATTLE_MENU_H

// Tourmaline: the buttons at the right side of the battle screen (src/tourmaline/battle_menu.c).
// Each of the four buttons has a palette of its own, so the chosen one lights up without
// being drawn anew.

enum TmActionSet
{
    TM_ACTIONS_BATTLE,
    TM_ACTIONS_SAFARI,
    TM_ACTIONS_SAFARI_FRLG,
};

// Order based numerically, with EFFECTIVENESS_CANNOT_VIEW at 0 to always prioritize any other effectiveness during comparison
enum
{
    EFFECTIVENESS_CANNOT_VIEW,
    EFFECTIVENESS_NO_EFFECT,
    EFFECTIVENESS_MOSTLY_INEFFECTIVE,
    EFFECTIVENESS_NOT_VERY_EFFECTIVE,
    EFFECTIVENESS_NORMAL,
    EFFECTIVENESS_SUPER_EFFECTIVE,
    EFFECTIVENESS_EXTREMELY_EFFECTIVE,
};

struct TmMoveCard
{
    const u8 *name;
    u8 type;
    u8 pp;
    u8 maxPp;
    u8 effect;          // EFFECTIVENESS_...
    bool8 status;       // it does no damage
    bool8 hidePp:1;
    bool8 unusable:1;   // grey, for example after Disable
};

void Tourmaline_DrawActionMenu(enum TmActionSet set);
void Tourmaline_SetActionCursor(u32 slot, bool32 chosen);
void Tourmaline_DrawMoveCard(u32 slot, const struct TmMoveCard *card); // NULL = an empty slot
void Tourmaline_DrawWideMoveCard(const struct TmMoveCard *card, const u8 *info);
void Tourmaline_ShowMoveCards(void);
void Tourmaline_SetMoveCursor(u32 slot, bool32 chosen);
u32 Tourmaline_MoveActionCursor(u32 slot, s32 step); // the button above (-1) or below (1)
u32 Tourmaline_MoveMoveCursor(u32 slot, s32 step, u32 count);
void Tourmaline_GlowBattleMenu(bool32 moves, u32 slot); // every frame

#endif // GUARD_TOURMALINE_BATTLE_MENU_H
