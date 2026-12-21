#include "global.h"
#include "item.h"
#include "party_menu.h"
#include "pokemon.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "tourmaline_lang.h"
#include "bg.h"
#include "item_menu.h"
#include "menu.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: the Infinity vitamins. They are never used up: one use raises the EVs of
// their stat as far as they can go (252, as long as the total of 510 leaves room).
// The stat is the item's secondaryId: 0 = HP, 1 = Attack, 2 = Defense, 3 = Speed,
// 4 = Sp. Atk, 5 = Sp. Def.

void ItemUseCB_TourmalineInfinityVitamin(u8 taskId, TaskFunc task);

static const u8 *const sStatNames[NUM_STATS][2] =
{
    { COMPOUND_STRING("HP"),         COMPOUND_STRING("KP") },
    { COMPOUND_STRING("Attack"),     COMPOUND_STRING("Angriff") },
    { COMPOUND_STRING("Defense"),    COMPOUND_STRING("Verteidigung") },
    { COMPOUND_STRING("Speed"),      COMPOUND_STRING("Initiative") },
    { COMPOUND_STRING("Sp. Atk"),    COMPOUND_STRING("Sp.-Angriff") },
    { COMPOUND_STRING("Sp. Def"),    COMPOUND_STRING("Sp.-Verteidigung") },
};

static const u8 sText_Maxed_EN[] = _("{STR_VAR_1}'s {STR_VAR_2} EVs\nwere raised to the max!{PAUSE_UNTIL_PRESS}");
static const u8 sText_Maxed_DE[] = _("Die {STR_VAR_2}-EVs von\n{STR_VAR_1} sind jetzt am Maximum!{PAUSE_UNTIL_PRESS}");
static const u8 sText_NoEffect_EN[] = _("It won't have any effect.{PAUSE_UNTIL_PRESS}");
static const u8 sText_NoEffect_DE[] = _("Das hätte keine Wirkung.{PAUSE_UNTIL_PRESS}");

void ItemUseCB_TourmalineInfinityVitamin(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gPartyMenu.slotId];
    u32 stat = GetItemSecondaryId(gSpecialVar_ItemId);
    u32 total = 0, ev, newEv, i;

    if (stat >= NUM_STATS)
        stat = 0;
    for (i = 0; i < NUM_STATS; i++)
        total += GetMonData(mon, MON_DATA_HP_EV + i);
    ev = GetMonData(mon, MON_DATA_HP_EV + stat);
    newEv = ev + (total < MAX_TOTAL_EVS ? MAX_TOTAL_EVS - total : 0);
    if (newEv > MAX_PER_STAT_EVS)
        newEv = MAX_PER_STAT_EVS;

    if (GetMonData(mon, MON_DATA_IS_EGG) || newEv <= ev
     || (stat == 0 && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_SHEDINJA))
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(TM_TEXT(sText_NoEffect_EN, sText_NoEffect_DE), TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
        return;
    }

    SetMonData(mon, MON_DATA_HP_EV + stat, &newEv);
    CalculateMonStats(mon);
    gPartyMenuUseExitCallback = TRUE;
    PlaySE(SE_USE_ITEM);
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, Tourmaline_IsGerman() ? sStatNames[stat][1] : sStatNames[stat][0]);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(sText_Maxed_EN, sText_Maxed_DE));
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = task;
}
