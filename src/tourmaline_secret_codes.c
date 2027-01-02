#include "global.h"
#include "event_data.h"
#include "item.h"
#include "fieldmap.h"
#include "main.h"
#include "money.h"
#include "naming_screen.h"
#include "new_game.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "string_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_secret_codes.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "tourmaline_start_menu.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/species.h"

// Tourmaline: secret codes. The player types a code on the keyboard of the naming screen;
// a known code hands out its rewards at once, marks itself as redeemed and saves the game.
// Back in the start menu, the message tells what came of it, one page (\\p) after the other.
// The party is the one of the running game: never load it from the save blocks here.

#include "data/tourmaline_secret_codes.h"

STATIC_ASSERT(ARRAY_COUNT(sSecretCodes) <= TOURMALINE_MAX_SECRET_CODES, TooManySecretCodes_RaiseTourmaline_MaxSecretCodes);

static bool32 IsCodeRedeemed(u32 id)
{
    if (id >= TOURMALINE_FIRST_SECRET_CODES)
    {
        id -= TOURMALINE_FIRST_SECRET_CODES;
        return (gSaveBlock1Ptr->tourmalineCodeBits2[id / 8] >> (id % 8)) & 1;
    }
    return (gSaveBlock1Ptr->tourmalineCodeBits[id / 8] >> (id % 8)) & 1;
}

static void SetCodeRedeemed(u32 id)
{
    if (id >= TOURMALINE_FIRST_SECRET_CODES)
    {
        id -= TOURMALINE_FIRST_SECRET_CODES;
        gSaveBlock1Ptr->tourmalineCodeBits2[id / 8] |= 1 << (id % 8);
        return;
    }
    gSaveBlock1Ptr->tourmalineCodeBits[id / 8] |= 1 << (id % 8);
}

static EWRAM_DATA u8 sCodeInput[CODE_NAME_LENGTH + 1] = {0};
static EWRAM_DATA u8 sCodeMessage[700] = {0};
static EWRAM_DATA bool8 sHasCodeMessage = FALSE;
static EWRAM_DATA bool8 sSaveAfterCode = FALSE;

static const u8 sText_CodeInvalid_EN[]  = _("Sorry, this code is not valid.");
static const u8 sText_CodeInvalid_DE[]  = _("Dieser Code ist leider ungültig.");
static const u8 sText_CodeUsed_EN[]     = _("You have already redeemed\nthis code.");
static const u8 sText_CodeUsed_DE[]     = _("Diesen Code hast du schon\neingelöst.");
static const u8 sText_CodeNoRoom_EN[]   = _("There is no room for the rewards.\nMake room in the BAG or the PC!");
static const u8 sText_CodeNoRoom_DE[]   = _("Für die Belohnungen ist kein Platz.\nMach im BEUTEL oder PC Platz!");
static const u8 sText_CodeAccepted_EN[] = _("Code accepted!");
static const u8 sText_CodeAccepted_DE[] = _("Code angenommen!");
static const u8 sText_NoMon_EN[]        = _("There is a Pokémon in this code.\nChoose your first partner, then\ntype it in again!");
static const u8 sText_NoMon_DE[]        = _("In diesem Code steckt ein Pokémon.\nWähle erst deinen Partner und gib\nihn dann noch einmal ein!");
static const u8 sText_YouGet_EN[]       = _("You received:");
static const u8 sText_YouGet_DE[]       = _("Du erhältst:");
static const u8 sText_ToParty_EN[]      = _("New in your team:");
static const u8 sText_ToParty_DE[]      = _("Neu in deinem Team:");
static const u8 sText_ToPC_EN[]         = _("Sent to the PC:");
static const u8 sText_ToPC_DE[]         = _("In den PC geschickt:");
static const u8 sText_Times[]           = _("× ");
static const u8 sText_Money[]           = _("¥");
static const u8 sText_Level[]           = _(" (Lv. ");
static const u8 sText_LevelEnd[]        = _(")");
static const u8 sText_Line[]            = _("\n");
static const u8 sText_Paragraph[]       = _("\p");
static const u8 sText_SaveFailed_EN[]   = _("\pThe game could not be saved!");
static const u8 sText_SaveFailed_DE[]   = _("\pDas Spiel konnte nicht\ngespeichert werden!");
static const u8 sText_SaveSelf_EN[]     = _("\pSave your game now, so that\nnothing gets lost!");
static const u8 sText_SaveSelf_DE[]     = _("\pSpeichere jetzt dein Spiel,\ndamit nichts verloren geht!");

#define REWARDS_PER_PAGE 3 // below the heading; the box of the start menu has four lines

static u8 ToUpper(u8 c)
{
    if (c >= CHAR_a && c <= CHAR_z)
        return c - CHAR_a + CHAR_A;
    return c;
}

// upper and lower case count the same, and spaces do not count
static bool32 CodeMatches(const u8 *input, const u8 *code)
{
    for (;; input++, code++)
    {
        while (*input == CHAR_SPACE)
            input++;
        if (*input == EOS || *code == EOS)
            return *input == *code;
        if (ToUpper(*input) != ToUpper(*code))
            return FALSE;
    }
}

static s32 FindCode(const u8 *input)
{
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(sSecretCodes); i++)
    {
        if (CodeMatches(input, sSecretCodes[i].code))
            return i;
    }
    return -1;
}

static u32 CountFreeMonPlaces(void)
{
    u32 i, j, count = PARTY_SIZE - CalculatePlayerPartyCount();

    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (!GetBoxMonData(&gPokemonStoragePtr->boxes[i][j], MON_DATA_SANITY_HAS_SPECIES))
                count++;
        }
    }
    return count;
}

// how many empty places of the pocket the item takes, besides the one where it lies already
static u32 GetNewPlacesForItem(enum Pocket pocket, enum Item item, u32 amount)
{
    u32 i;

    for (i = 0; i < gBagPockets[pocket].capacity; i++)
    {
        if (GetBagItemId(pocket, i) == item)
            amount -= min(amount, MAX_BAG_ITEM_CAPACITY - GetBagItemQuantity(pocket, i));
    }
    return (amount + MAX_BAG_ITEM_CAPACITY - 1) / MAX_BAG_ITEM_CAPACITY;
}

// Is there room for all of them together?
bool32 Tourmaline_HasRoomForRewards(const struct SecretCodeReward *rewards)
{
    u32 i, pocket, mons = 0;
    u32 places[POCKETS_COUNT] = {0};

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];

        if (reward->type == CODE_REWARD_MON)
            mons++;
        if (reward->type != CODE_REWARD_ITEM)
            continue;
        if (!CheckBagHasSpace(reward->id, reward->amount))
            return FALSE;
        pocket = GetItemPocket(reward->id);
        places[pocket] += GetNewPlacesForItem(pocket, reward->id, reward->amount);
    }
    for (pocket = 0; pocket < POCKETS_COUNT; pocket++)
    {
        if (places[pocket] == 0)
            continue;
        for (i = 0; i < gBagPockets[pocket].capacity && places[pocket] != 0; i++)
        {
            if (GetBagItemId(pocket, i) == ITEM_NONE)
                places[pocket]--;
        }
        if (places[pocket] != 0)
            return FALSE;
    }
    return mons == 0 || CountFreeMonPlaces() >= mons;
}

static u32 GiveMon(const struct SecretCodeReward *reward)
{
    struct PokemonTemplate template = {0};

    template.species = reward->id;
    template.level = reward->amount;
    template.nature = NATURE_RANDOM;
    template.gender = MON_GENDER_RANDOM;
    template.origin = GIFTMON_ORIGIN;
    for (u32 i = 0; i < NUM_STATS; i++)
        template.ivs[i] = USE_RANDOM_IVS;
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        template.moves[i] = MOVE_DEFAULT;
    if (reward->shiny)
    {
        template.isShiny = TRUE;
        template.doNotUseDefaultShinyness = TRUE;
    }
    return ScriptGiveMonParameterized(B_SIDE_PLAYER, PARTY_SIZE, &template);
}

static void AppendNumber(u8 *dest, u32 number)
{
    u8 num[12];

    ConvertIntToDecimalStringN(num, number, STR_CONV_MODE_LEFT_ALIGN, 10);
    StringAppend(dest, num);
}

// Begins the next line of the list, on a new page if the heading is another one or the page is full
static void AppendListLine(u8 *msg, const u8 *heading, const u8 **lastHeading, u32 *lines)
{
    if (heading != *lastHeading || *lines == REWARDS_PER_PAGE)
    {
        StringAppend(msg, sText_Paragraph);
        StringAppend(msg, heading);
        *lastHeading = heading;
        *lines = 0;
    }
    StringAppend(msg, sText_Line);
    (*lines)++;
}

// Hands out every reward of the list and appends what was given to msg.
// Ask Tourmaline_HasRoomForRewards first. FALSE if a Pokémon found no room.
bool32 Tourmaline_GiveRewards(const struct SecretCodeReward *rewards, u8 *msg)
{
    const u8 *lastHeading = NULL;
    u32 i, lines = 0;

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];
        u32 result;

        if (reward->type != CODE_REWARD_MON)
            continue;
        result = GiveMon(reward);
        if (result == MON_CANT_GIVE)
            return FALSE;
        AppendListLine(msg, result == MON_GIVEN_TO_PARTY ? TM_TEXT(sText_ToParty_EN, sText_ToParty_DE) : TM_TEXT(sText_ToPC_EN, sText_ToPC_DE), &lastHeading, &lines);
        StringAppend(msg, GetSpeciesName(reward->id));
        StringAppend(msg, sText_Level);
        AppendNumber(msg, reward->amount);
        StringAppend(msg, sText_LevelEnd);
    }

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];

        switch (reward->type)
        {
        case CODE_REWARD_ITEM:
            AddBagItem(reward->id, reward->amount);
            AppendListLine(msg, TM_TEXT(sText_YouGet_EN, sText_YouGet_DE), &lastHeading, &lines);
            AppendNumber(msg, reward->amount);
            StringAppend(msg, sText_Times);
            StringAppend(msg, GetItemName(reward->id));
            break;
        case CODE_REWARD_MONEY:
            AddMoney(&gSaveBlock1Ptr->money, reward->amount);
            AppendListLine(msg, TM_TEXT(sText_YouGet_EN, sText_YouGet_DE), &lastHeading, &lines);
            AppendNumber(msg, reward->amount);
            StringAppend(msg, sText_Money);
            break;
        case CODE_REWARD_FLAG:
            FlagSet(reward->id);
            break;
        }
    }
    return TRUE;
}

static bool32 GiveRewards(const struct SecretCode *code)
{
    u8 *msg = sCodeMessage;

    if (!Tourmaline_GiveRewards(code->rewards, msg))
        return FALSE;

    if (code->messageDE != NULL && Tourmaline_IsGerman())
    {
        StringAppend(msg, sText_Paragraph);
        StringAppend(msg, code->messageDE);
    }
    else if (code->message != NULL)
    {
        StringAppend(msg, sText_Paragraph);
        StringAppend(msg, code->message);
    }
    return TRUE;
}

static bool32 HasMonReward(const struct SecretCode *code)
{
    u32 i;

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        if (code->rewards[i].type == CODE_REWARD_MON)
            return TRUE;
    }
    return FALSE;
}

// The start menu asks for this before it shows the message: saving takes a while, and it tells so meanwhile.
bool32 Tourmaline_IsSecretCodeUnsaved(void)
{
    return sSaveAfterCode;
}

void Tourmaline_SaveAfterSecretCode(void)
{
    sSaveAfterCode = FALSE;
    SaveMapView();
    if (TrySavingData(SAVE_NORMAL) != SAVE_STATUS_OK)
        StringAppend(sCodeMessage, TM_TEXT(sText_SaveFailed_EN, sText_SaveFailed_DE));
}

// TRUE if the code was accepted
static bool32 RedeemCode(void)
{
    s32 id = FindCode(sCodeInput);
    const struct SecretCode *code;

    if (id < 0)
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeInvalid_EN, sText_CodeInvalid_DE));
        return FALSE;
    }
    code = &sSecretCodes[id];
    if (!code->reusable && IsCodeRedeemed(id))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeUsed_EN, sText_CodeUsed_DE));
        return FALSE;
    }
    // the story counts on the partner being the first Pokémon
    if (HasMonReward(code) && !FlagGet(FLAG_SYS_POKEMON_GET))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_NoMon_EN, sText_NoMon_DE));
        return FALSE;
    }

    StringCopy(sCodeMessage, TM_TEXT(sText_CodeAccepted_EN, sText_CodeAccepted_DE));
    if (!Tourmaline_HasRoomForRewards(code->rewards) || !GiveRewards(code))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeNoRoom_EN, sText_CodeNoRoom_DE));
        return FALSE;
    }
    if (!code->reusable)
        SetCodeRedeemed(id);
    // a new game that has not been saved yet: never write over another save file without a question
    if (gDifferentSaveFile)
        StringAppend(sCodeMessage, TM_TEXT(sText_SaveSelf_EN, sText_SaveSelf_DE));
    else
        sSaveAfterCode = TRUE;
    return TRUE;
}

static void CB2_Tourmaline_SecretCodeEntered(void)
{
    // the naming screen is gone; its VBlank callback must not run again
    SetVBlankCallback(NULL);
    sHasCodeMessage = FALSE;
    if (sCodeInput[0] != EOS)
    {
        bool32 accepted = RedeemCode();

        if (!sSaveAfterCode) // otherwise the start menu plays it after saving
            PlaySE(accepted ? SE_SUCCESS : SE_FAILURE);
        sHasCodeMessage = TRUE;
    }
    SetMainCallback2(CB2_Tourmaline_OpenStartMenu);
}

// from the start menu during the game
void CB2_Tourmaline_StartSecretCodeEntryFromField(void)
{
    sCodeInput[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_CODE, sCodeInput, 0, 0, 0, CB2_Tourmaline_SecretCodeEntered);
}

const u8 *Tourmaline_GetSecretCodeMessage(void)
{
    return sHasCodeMessage ? sCodeMessage : NULL;
}

void Tourmaline_ClearSecretCodeMessage(void)
{
    sHasCodeMessage = FALSE;
}

#if defined(TOURMALINE_AUTOPILOT) || TESTING
// tourmaline_autopilot.c and test/tourmaline_secret_codes.c: redeems a code during the game and returns the message
const u8 *Autopilot_RedeemCode(const u8 *code)
{
    StringCopy(sCodeInput, code);
    RedeemCode();
    return sCodeMessage;
}

const struct SecretCode *Autopilot_GetSecretCode(u32 id)
{
    return id < ARRAY_COUNT(sSecretCodes) ? &sSecretCodes[id] : NULL;
}
#endif
