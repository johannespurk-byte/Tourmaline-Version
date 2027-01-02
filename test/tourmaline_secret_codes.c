#include "global.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "money.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "test/test.h"
#include "tourmaline_secret_codes.h"
#include "constants/flags.h"
#include "constants/items.h"

const u8 *Autopilot_RedeemCode(const u8 *code);
const struct SecretCode *Autopilot_GetSecretCode(u32 id);

static const u8 sCode_Eternia[] = _("ETERNIA");
static const u8 sCode_Tourmaline[] = _("Tourmaline");
static const u8 sCode_Welcome[] = _("willkommen");
static const u8 sCode_Wrong[] = _("NOSUCHCODE");

// a game as it is after the starter: one Pokémon, an empty bag and an empty PC
static void StartGame(u32 level)
{
    u32 i;

    ClearBag();
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    memset(gSaveBlock1Ptr->tourmalineCodeBits, 0, sizeof(gSaveBlock1Ptr->tourmalineCodeBits));
    memset(gSaveBlock1Ptr->tourmalineCodeBits2, 0, sizeof(gSaveBlock1Ptr->tourmalineCodeBits2));
    SetMoney(&gSaveBlock1Ptr->money, 0);
    FlagClear(FLAG_TOURMALINE_ALL_RAIDS);
    FlagSet(FLAG_SYS_POKEMON_GET);
    for (i = 0; i < 1; i++)
        CreateRandomMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_WOBBUFFET, level);
    CalculatePlayerPartyCount();
}

static u32 CountMons(void)
{
    u32 i, j, count = CalculatePlayerPartyCount();

    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (GetBoxMonData(&gPokemonStoragePtr->boxes[i][j], MON_DATA_SANITY_HAS_SPECIES))
                count++;
        }
    }
    return count;
}

static void FillStorage(u32 leaveFree)
{
    u32 i, j;
    struct Pokemon mon;

    CreateRandomMon(&mon, SPECIES_MAGIKARP, 5);
    for (i = CalculatePlayerPartyCount(); i < PARTY_SIZE; i++)
        CopyMon(&gParties[B_TRAINER_PLAYER][i], &mon, sizeof(mon));
    CalculatePlayerPartyCount();
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (i * IN_BOX_COUNT + j >= leaveFree)
                gPokemonStoragePtr->boxes[i][j] = mon.box;
        }
    }
}

TEST("Tourmaline secret codes keep the party as it is now, not as it was saved")
{
    StartGame(5);
    SavePlayerParty(); // the last save: level 5
    CreateRandomMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 30);
    Autopilot_RedeemCode(sCode_Tourmaline);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 30);
    EXPECT(CheckBagHasItem(ITEM_RARE_CANDY, 5));
    EXPECT(CheckBagHasItem(ITEM_MASTER_BALL, 1));
}

TEST("Tourmaline secret codes count once and wrong ones give nothing")
{
    StartGame(5);
    SavePlayerParty();
    Autopilot_RedeemCode(sCode_Wrong);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    Autopilot_RedeemCode(sCode_Welcome);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 3000);
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, 10));
    Autopilot_RedeemCode(sCode_Welcome);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 3000);
    EXPECT(!CheckBagHasItem(ITEM_POKE_BALL, 11));
}

TEST("Tourmaline secret codes give all Pokémon or none")
{
    StartGame(5);
    FillStorage(3); // ETERNIA has six
    SavePlayerParty();
    Autopilot_RedeemCode(sCode_Eternia);
    EXPECT_EQ(CountMons(), PARTY_SIZE + TOTAL_BOXES_COUNT * IN_BOX_COUNT - 3);
    ResetPokemonStorageSystem();
    Autopilot_RedeemCode(sCode_Eternia); // the code is still good
    EXPECT_EQ(CountMons(), PARTY_SIZE + 6);
}

TEST("Tourmaline secret codes give all items or none")
{
    u32 i, free;
    const struct SecretCode *code = Autopilot_GetSecretCode(4); // eight different items
    enum Pocket pocket = GetItemPocket(code->rewards[0].id);

    StartGame(5);
    SavePlayerParty();
    // other Mega Stones until two places are left
    for (i = 1; i < ITEMS_COUNT; i++)
    {
        u32 j;
        bool32 reward = FALSE;

        for (free = 0, j = 0; j < gBagPockets[pocket].capacity; j++)
            free += GetBagItemId(pocket, j) == ITEM_NONE;
        if (free <= 2)
            break;
        for (j = 0; j < MAX_SECRET_CODE_REWARDS; j++)
            reward |= code->rewards[j].id == i;
        if (!reward && GetItemPocket(i) == pocket)
            AddBagItem(i, 1);
    }
    Autopilot_RedeemCode(code->code);
    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        if (code->rewards[i].type == CODE_REWARD_ITEM)
            EXPECT(!CheckBagHasItem(code->rewards[i].id, 1));
    }
}

TEST("Tourmaline secret codes: every code can be typed in and gives what it says")
{
    u32 i, j, id = 0, mons = 0;
    const struct SecretCode *code;

    for (j = 0; Autopilot_GetSecretCode(j) != NULL; j++)
        PARAMETRIZE { id = j; }
    code = Autopilot_GetSecretCode(id);
    StartGame(5);
    SavePlayerParty();

    EXPECT_LE(StringLength(code->code), CODE_NAME_LENGTH);
    for (j = 0; j < id; j++)
        EXPECT(StringCompare(code->code, Autopilot_GetSecretCode(j)->code) != 0);

    Autopilot_RedeemCode(code->code);
    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &code->rewards[i];

        switch (reward->type)
        {
        case CODE_REWARD_ITEM:
            EXPECT(CheckBagHasItem(reward->id, reward->amount));
            break;
        case CODE_REWARD_MONEY:
            EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), reward->amount);
            break;
        case CODE_REWARD_FLAG:
            EXPECT(FlagGet(reward->id));
            break;
        case CODE_REWARD_MON:
            mons++;
            if (mons < PARTY_SIZE)
            {
                struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][mons];
                EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), reward->id);
                EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), reward->amount);
                EXPECT_EQ(IsMonShiny(mon), reward->shiny);
                EXPECT(GetMonData(mon, MON_DATA_MOVE1) != MOVE_NONE);
                EXPECT(GetMonData(mon, MON_DATA_HP) != 0);
            }
            break;
        }
    }
    EXPECT_EQ(CountMons(), 1 + mons);
}
