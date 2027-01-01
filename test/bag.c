#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "item_menu.h"
#include "pokemon.h"
#include "tourmaline_lang.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("TMs and HMs are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_TM_HM];

    ASSUME(GetItemPocket(ITEM_HM07) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM25) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM14) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM42) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM01) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM02) == POCKET_TM_HM);

    /*
     * Note: I would add a test to make sure that TMs are sorted correctly by move name,
     * but downstream users are likely to rearrange TMs so this would just be a nuisance.
     */

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_HM07;
        additem ITEM_TM25;
        additem ITEM_TM14;
        additem ITEM_TM42;
        additem ITEM_HM05;
        additem ITEM_TM05;
        additem ITEM_TM01;
        additem ITEM_HM02;
    );

    SortItemsInBag(&gBagPockets[POCKET_TM_HM], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_TM01);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_TM05);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TM14);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_TM25);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_TM42);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_HM02);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_HM05);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_HM07);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Berries are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];

    ASSUME(GetItemPocket(ITEM_POMEG_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MAGOST_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_KELPSY_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MICLE_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHARTI_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_GANLON_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_ORAN_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHERI_BERRY) == POCKET_BERRIES);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_POMEG_BERRY;
        additem ITEM_MAGOST_BERRY;
        additem ITEM_KELPSY_BERRY;
        additem ITEM_MICLE_BERRY;
        additem ITEM_CHARTI_BERRY;
        additem ITEM_GANLON_BERRY;
        additem ITEM_ORAN_BERRY;
        additem ITEM_CHERI_BERRY;
    );

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);

    gSaveBlock2Ptr->optionsLanguage = TOURMALINE_LANG_EN; // the order of the English names
    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_ALPHABETICALLY);
    gSaveBlock2Ptr->optionsLanguage = TOURMALINE_LANG_DE;

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Items are correctly sorted and compacted in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_TREASURES];
    memset(pocket->itemSlots, 0, sizeof(gSaveBlock1Ptr->bagMore.treasures));

    ASSUME(GetItemPocket(ITEM_NUGGET) == POCKET_TREASURES);
    ASSUME(GetItemPocket(ITEM_BIG_NUGGET) == POCKET_TREASURES);
    ASSUME(GetItemPocket(ITEM_TINY_MUSHROOM) == POCKET_TREASURES);
    ASSUME(GetItemPocket(ITEM_BIG_MUSHROOM) == POCKET_TREASURES);
    ASSUME(GetItemPocket(ITEM_PEARL) == POCKET_TREASURES);
    ASSUME(GetItemPocket(ITEM_BIG_PEARL) == POCKET_TREASURES);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_NUGGET;
        additem ITEM_BIG_NUGGET;
        additem ITEM_TINY_MUSHROOM;
        additem ITEM_BIG_MUSHROOM;
        additem ITEM_PEARL;
        additem ITEM_BIG_PEARL;
    );

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[3].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[4].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    gSaveBlock2Ptr->optionsLanguage = TOURMALINE_LANG_EN; // the order of the English names
    SortItemsInBag(&gBagPockets[POCKET_TREASURES], SORT_ALPHABETICALLY);
    gSaveBlock2Ptr->optionsLanguage = TOURMALINE_LANG_DE;

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    // Try removing the big items, check that everything is compacted correctly

    RUN_OVERWORLD_SCRIPT(
        removeitem ITEM_BIG_NUGGET;
        removeitem ITEM_BIG_MUSHROOM;
        removeitem ITEM_BIG_PEARL;
    );

    CompactItemsInBagPocket(POCKET_TREASURES);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);
}

TEST("Tourmaline: a bag from the time of five pockets is sorted into the twelve new ones")
{
    struct ItemSlot *old = (struct ItemSlot *)&gSaveBlock1Ptr->bag;
    u32 key = gSaveBlock2Ptr->encryptionKey;

    ClearBag();
    memset(&gSaveBlock1Ptr->bagMore, 0xFF, sizeof(gSaveBlock1Ptr->bagMore)); // an empty secret base is not zero
    old[0] = (struct ItemSlot) {ITEM_POTION, 5 ^ key};
    old[1] = (struct ItemSlot) {ITEM_FIRE_STONE, 2 ^ key};
    old[30] = (struct ItemSlot) {ITEM_FRIENDSHIP_BAND, 1 ^ key};
    old[60] = (struct ItemSlot) {ITEM_GREAT_BALL, 99 ^ key};
    old[76] = (struct ItemSlot) {ITEM_HM_CUT, 1 ^ key};
    old[185] = (struct ItemSlot) {ITEM_ORAN_BERRY, 7 ^ key};
    FlagClear(FLAG_TOURMALINE_BIG_BAG);

    Tourmaline_ConvertOldBag();
    EXPECT_EQ(GetBagItemId(POCKET_MEDICINE, 0), ITEM_POTION);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_POTION), 5);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_FIRE_STONE), 2);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_FRIENDSHIP_BAND), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_GREAT_BALL), 99);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_HM_CUT), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_ORAN_BERRY), 7);
    EXPECT_EQ(GetBagItemId(POCKET_HELD, 0), ITEM_NONE);
    EXPECT_EQ(GetBagItemId(POCKET_KEY_ITEMS, 1), ITEM_NONE);
    AddBagItem(ITEM_POTION, 1);
    Tourmaline_ConvertOldBag(); // only once
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_POTION), 6);
}

TEST("Tourmaline: there is a place for every item")
{
    enum Item item;

    ClearBag();
    for (item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (GetItemPocket(item) == POCKET_TM_HM && GetItemTMHMMoveId(item) == MOVE_NONE)
            continue; // a TM without a move does not exist in the game
        if (GetItemPocket(item) < POCKETS_COUNT && GetItemPocket(item) != POCKET_MEGA && GetItemPrice(item) != 0)
            EXPECT_EQ(AddBagItem(item, 1) ? ITEM_NONE : item, ITEM_NONE);
    }
    ClearBag();
}
