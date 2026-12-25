#include "global.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "main_menu.h"
#include "money.h"
#include "naming_screen.h"
#include "palette.h"
#include "pokemon.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "tourmaline_lang.h"
#include "tourmaline_secret_codes.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "tourmaline_start_menu.h"
#include "constants/items.h"
#include "constants/species.h"

// Tourmaline: secret codes. The player types a code on the keyboard of the naming screen;
// a known code hands out its rewards at once, marks itself as redeemed and saves the game.
// Back in the main menu, the message tells what came of it.

#include "data/tourmaline_secret_codes.h"

void CB2_ReinitMainMenu(void); // main_menu.c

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

static const u8 sText_CodeInvalid_EN[]  = _("Sorry, this code is not valid.");
static const u8 sText_CodeInvalid_DE[]  = _("Dieser Code ist leider ungültig.");
static const u8 sText_CodeUsed_EN[]     = _("You have already redeemed\nthis code.");
static const u8 sText_CodeUsed_DE[]     = _("Diesen Code hast du schon\neingelöst.");
static const u8 sText_CodeNoRoom_EN[]   = _("There is no room for the rewards.\nMake room in the BAG or the PC!");
static const u8 sText_CodeNoRoom_DE[]   = _("Für die Belohnungen ist kein Platz.\nMach im BEUTEL oder PC Platz!");
static const u8 sText_CodeAccepted_EN[] = _("Code accepted!");
static const u8 sText_CodeAccepted_DE[] = _("Code angenommen!");
static const u8 sText_YouGet_EN[]       = _("\pYou received ");
static const u8 sText_YouGet_DE[]       = _("\pDu erhältst ");
static const u8 sText_Times[]           = _("× ");
static const u8 sText_Money[]           = _("¥");
static const u8 sText_Exclaim[]         = _("!");
static const u8 sText_Level[]           = _(" (Lv. ");
static const u8 sText_ToParty_EN[]      = _(")\nhas joined your team!");
static const u8 sText_ToParty_DE[]      = _(")\nist jetzt in deinem Team!");
static const u8 sText_ToPC_EN[]         = _(")\nwas sent to the PC!");
static const u8 sText_ToPC_DE[]         = _(")\nwurde in den PC geschickt!");
static const u8 sText_Paragraph[]       = _("\p");
static const u8 sText_SaveFailed_EN[]   = _("\pThe game could not be saved!");
static const u8 sText_SaveFailed_DE[]   = _("\pDas Spiel konnte nicht\ngespeichert werden!");

static u8 ToUpper(u8 c)
{
    if (c >= CHAR_a && c <= CHAR_z)
        return c - CHAR_a + CHAR_A;
    return c;
}

static bool32 CodeMatches(const u8 *input, const u8 *code)
{
    while (*input != EOS && *code != EOS)
    {
        if (ToUpper(*input) != ToUpper(*code))
            return FALSE;
        input++;
        code++;
    }
    return *input == EOS && *code == EOS;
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

bool32 Tourmaline_HasRoomForRewards(const struct SecretCodeReward *rewards)
{
    u32 i;

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];
        if (reward->type == CODE_REWARD_ITEM && !CheckBagHasSpace(reward->id, reward->amount))
            return FALSE;
    }
    return TRUE;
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

// Hands out every reward of the list and appends what was given to msg.
// FALSE if a Pokémon found no room; then nothing else was given.
bool32 Tourmaline_GiveRewards(const struct SecretCodeReward *rewards, u8 *msg)
{
    u32 i;

    // the Pokémon first: if there is no room for them, the code stays unused
    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];
        u32 result;

        if (reward->type != CODE_REWARD_MON)
            continue;
        result = GiveMon(reward);
        if (result == MON_CANT_GIVE)
            return FALSE;

        StringAppend(msg, sText_Paragraph);
        StringAppend(msg, GetSpeciesName(reward->id));
        StringAppend(msg, sText_Level);
        AppendNumber(msg, reward->amount);
        if (result == MON_GIVEN_TO_PARTY)
            StringAppend(msg, TM_TEXT(sText_ToParty_EN, sText_ToParty_DE));
        else
            StringAppend(msg, TM_TEXT(sText_ToPC_EN, sText_ToPC_DE));
    }

    for (i = 0; i < MAX_SECRET_CODE_REWARDS; i++)
    {
        const struct SecretCodeReward *reward = &rewards[i];

        switch (reward->type)
        {
        case CODE_REWARD_ITEM:
            AddBagItem(reward->id, reward->amount);
            StringAppend(msg, TM_TEXT(sText_YouGet_EN, sText_YouGet_DE));
            AppendNumber(msg, reward->amount);
            StringAppend(msg, sText_Times);
            StringAppend(msg, GetItemName(reward->id));
            StringAppend(msg, sText_Exclaim);
            break;
        case CODE_REWARD_MONEY:
            AddMoney(&gSaveBlock1Ptr->money, reward->amount);
            StringAppend(msg, TM_TEXT(sText_YouGet_EN, sText_YouGet_DE));
            AppendNumber(msg, reward->amount);
            StringAppend(msg, sText_Money);
            StringAppend(msg, sText_Exclaim);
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

static EWRAM_DATA bool8 sFromField = FALSE; // typed in from the start menu during the game

static void RedeemCode(void)
{
    s32 id = FindCode(sCodeInput);
    const struct SecretCode *code;

    if (id < 0)
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeInvalid_EN, sText_CodeInvalid_DE));
        return;
    }
    code = &sSecretCodes[id];
    if (!code->reusable && IsCodeRedeemed(id))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeUsed_EN, sText_CodeUsed_DE));
        return;
    }

    // the party and the objects of the map live outside the save blocks until the game is
    // continued; bring them in, so the save below keeps them (in the game they are live)
    if (!sFromField)
        CopyPartyAndObjectsFromSave();
    if (!Tourmaline_HasRoomForRewards(code->rewards))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeNoRoom_EN, sText_CodeNoRoom_DE));
        return;
    }

    StringCopy(sCodeMessage, TM_TEXT(sText_CodeAccepted_EN, sText_CodeAccepted_DE));
    if (!GiveRewards(code))
    {
        StringCopy(sCodeMessage, TM_TEXT(sText_CodeNoRoom_EN, sText_CodeNoRoom_DE));
        return;
    }
    if (!code->reusable)
        SetCodeRedeemed(id);
    if (TrySavingData(SAVE_NORMAL) != SAVE_STATUS_OK)
        StringAppend(sCodeMessage, TM_TEXT(sText_SaveFailed_EN, sText_SaveFailed_DE));
}

static void CB2_Tourmaline_SecretCodeEntered(void)
{
    // the naming screen is gone; its VBlank callback must not run again
    SetVBlankCallback(NULL);
    sHasCodeMessage = FALSE;
    if (sCodeInput[0] != EOS)
    {
        RedeemCode();
        sHasCodeMessage = TRUE;
    }
    if (sFromField)
        SetMainCallback2(CB2_Tourmaline_OpenStartMenu);
    else
        SetMainCallback2(CB2_ReinitMainMenu);
}

void CB2_Tourmaline_StartSecretCodeEntry(void)
{
    sFromField = FALSE;
    sCodeInput[0] = EOS;
    DoNamingScreen(NAMING_SCREEN_CODE, sCodeInput, 0, 0, 0, CB2_Tourmaline_SecretCodeEntered);
}

// from the start menu during the game
void CB2_Tourmaline_StartSecretCodeEntryFromField(void)
{
    sFromField = TRUE;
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

#ifdef TOURMALINE_AUTOPILOT
// tourmaline_autopilot.c: redeems a code during the game and returns the message
const u8 *Autopilot_RedeemCode(const u8 *code)
{
    StringCopy(sCodeInput, code);
    sFromField = TRUE;
    RedeemCode();
    return sCodeMessage;
}
#endif
