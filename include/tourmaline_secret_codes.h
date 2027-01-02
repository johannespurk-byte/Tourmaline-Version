#ifndef GUARD_TOURMALINE_SECRET_CODES_H
#define GUARD_TOURMALINE_SECRET_CODES_H

// Tourmaline: secret codes, entered from the start menu (CODES).
// The codes themselves are listed in src/data/tourmaline_secret_codes.h.

enum SecretCodeRewardType
{
    CODE_REWARD_NONE,
    CODE_REWARD_ITEM,   // id = item, amount = how many
    CODE_REWARD_MONEY,  // amount = how much
    CODE_REWARD_MON,    // id = species, amount = level, shiny
    CODE_REWARD_FLAG,   // id = flag that is set (for events in the game)
};

struct SecretCodeReward
{
    u8 type;
    bool8 shiny;
    u16 id;
    u32 amount;
};

#define MAX_SECRET_CODE_REWARDS 10

struct SecretCode
{
    const u8 *code;                 // what the player types; upper and lower case count the same
    struct SecretCodeReward rewards[MAX_SECRET_CODE_REWARDS];
    const u8 *message;              // optional, shown after the rewards (English)
    const u8 *messageDE;            // optional, the same in German; without it, message is shown
    bool8 reusable;                 // TRUE: can be redeemed again and again
};

// Short forms for the list of codes
#define GIFT_ITEM(_item, _count)          { .type = CODE_REWARD_ITEM, .id = (_item), .amount = (_count) }
#define GIFT_MONEY(_amount)               { .type = CODE_REWARD_MONEY, .amount = (_amount) }
#define GIFT_MON(_species, _level)        { .type = CODE_REWARD_MON, .id = (_species), .amount = (_level) }
#define GIFT_SHINY_MON(_species, _level)  { .type = CODE_REWARD_MON, .id = (_species), .amount = (_level), .shiny = TRUE }
#define GIFT_FLAG(_flag)                  { .type = CODE_REWARD_FLAG, .id = (_flag) }

void CB2_Tourmaline_StartSecretCodeEntryFromField(void);
const u8 *Tourmaline_GetSecretCodeMessage(void);
void Tourmaline_ClearSecretCodeMessage(void);
bool32 Tourmaline_IsSecretCodeUnsaved(void);
void Tourmaline_SaveAfterSecretCode(void);

// also used by the raids
bool32 Tourmaline_HasRoomForRewards(const struct SecretCodeReward *rewards);
bool32 Tourmaline_GiveRewards(const struct SecretCodeReward *rewards, u8 *msg);

#endif // GUARD_TOURMALINE_SECRET_CODES_H
