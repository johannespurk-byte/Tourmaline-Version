#include "global.h"
#include "battle_setup.h"
#include "daycare.h"
#include "event_data.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "tourmaline_island.h"
#include "tourmaline_lang.h"
#include "trig.h"
#include "constants/flags.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/rgb.h"

// Tourmaline: the first totem trial in the BLOSSOM WOODS. Everything else about it is in
// dev_scripts/tourmaline/island/trial.py

// ---------------------------------------------------------------- the basket

static const struct
{
    u16 flag;
    const u8 *name;
    const u8 *nameDE;
} sParts[] =
{
    {FLAG_TRIAL_DEW,     COMPOUND_STRING("MORNING DEW"), COMPOUND_STRING("MORGENTAU")},
    {FLAG_TRIAL_GLOWCAP, COMPOUND_STRING("GLOWCAP"),     COMPOUND_STRING("LEUCHTPILZ")},
    {FLAG_TRIAL_HONEY,   COMPOUND_STRING("WILD HONEY"),  COMPOUND_STRING("WALDHONIG")},
    {FLAG_TRIAL_RESIN,   COMPOUND_STRING("AMBER RESIN"), COMPOUND_STRING("GOLDHARZ")},
    {FLAG_TRIAL_MINT,    COMPOUND_STRING("DREAM MINT"),  COMPOUND_STRING("TRAUMMINZE")},
    {FLAG_TRIAL_PETAL,   COMPOUND_STRING("SUN PETAL"),   COMPOUND_STRING("SONNENBLÜTE")},
};

// special: gStringVar4 = what is in the basket and what is still missing
void Tourmaline_BufferTrialBasket(void)
{
    u32 i;
    u8 *str = gStringVar4;

    for (i = 0; i < ARRAY_COUNT(sParts); i++)
    {
        str = StringCopy(str, TM_TEXT(sParts[i].name, sParts[i].nameDE));
        str = StringCopy(str, FlagGet(sParts[i].flag) ? TM_TEXT(COMPOUND_STRING(": in the BASKET"), COMPOUND_STRING(": im KORB"))
                                                      : TM_TEXT(COMPOUND_STRING(": missing"), COMPOUND_STRING(": fehlt noch")));
        if (i % 2 == 0)
            str = StringCopy(str, COMPOUND_STRING("\n"));
        else if (i != ARRAY_COUNT(sParts) - 1)
            str = StringCopy(str, COMPOUND_STRING("\p"));
    }
}

// ---------------------------------------------------------------- the rules: nobody leaves with the ingredients

static const u16 sTrialTrainers[] = {TRAINER_ISLE_FLORA, TRAINER_ISLE_TILL, TRAINER_ISLE_RUNA};

bool32 Tourmaline_IsTrialRunning(void)
{
    u32 state = VarGet(VAR_CORALIA_TRIAL);

    return state == 2 || state == 3;
}

// special: the ingredients are only for the trial; afterwards the BASKET is empty again
void Tourmaline_EndTrial(void)
{
    u32 flag;

    for (flag = FLAG_TRIAL_DEW; flag <= FLAG_TRIAL_NETTLE; flag++)
        FlagClear(flag);
    FlagClear(FLAG_TRIAL_ROOT);
}

// special: the player gives up. Everything is as it was before SILVAN explained the task
void Tourmaline_ResetTrial(void)
{
    u32 i;

    Tourmaline_EndTrial();
    for (i = 0; i < ARRAY_COUNT(sTrialTrainers); i++)
        ClearTrainerFlag(sTrialTrainers[i]);
    FlagSet(FLAG_TRIAL_RESTARTED);
    VarSet(VAR_CORALIA_TRIAL, 1);
    SetLastHealLocationWarp(HEAL_LOCATION_MOSSGROVE);
}

// Whenever a map is entered: whoever got out of the woods in any other way than past SILVAN has given up, too
void Tourmaline_CheckTrial(void)
{
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | (u8)gSaveBlock1Ptr->location.mapNum;

    if (map == MAP_MOSSGROVE_TRIAL_WOODS)
        return;
    if (Tourmaline_IsTrialRunning())
        Tourmaline_ResetTrial();
    else if (VarGet(VAR_CORALIA_TRIAL) >= 4 && FlagGet(FLAG_TRIAL_DEW)) // passed when the ingredients could still be kept
        Tourmaline_EndTrial();
}

// special: the EGG that totem LILLIGANT leaves behind, a shiny PETILIL. VAR_RESULT = where it went (MON_GIVEN_TO_PARTY, ...)
void Tourmaline_GiveTotemEgg(void)
{
    struct Pokemon mon;
    bool32 isShiny = TRUE;
    u32 cycles = 10; // half as long as usual

    CreateEgg(&mon, SPECIES_PETILIL, TRUE);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &cycles);
    gSpecialVar_Result = GiveCapturedMonToPlayer(&mon);
}

// ---------------------------------------------------------------- the petals

#define TAG_PETAL 0x5A17

enum { PETALS_GATHER, PETALS_BURST };

#define PETAL_FRAMES 48     // the way of one petal

static const u32 sPetalGfx[] = INCGFX_U32("graphics/field_effects/pics/tm_petal.png", ".4bpp");
static const u16 sPetalPal[] = INCGFX_U16("graphics/field_effects/pics/tm_petal.png", ".gbapal");
static const struct SpriteSheet sPetalSheet = {sPetalGfx, sizeof(sPetalGfx), TAG_PETAL};
static const struct SpritePalette sPetalPalette = {sPetalPal, TAG_PETAL};

static const struct OamData sPetalOam =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static const union AnimCmd sPetalAnim[] =
{
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sPetalAnims[] = {sPetalAnim};

#define sAngle data[0]
#define sTime  data[1]
#define sMode  data[2]
#define sFar   data[3]

static void SpriteCB_Petal(struct Sprite *sprite)
{
    u32 t = ++sprite->sTime;
    s32 radius;

    if (t >= PETAL_FRAMES)
    {
        DestroySprite(sprite);
        return;
    }
    if (sprite->sMode == PETALS_GATHER)
        radius = sprite->sFar * (s32)(PETAL_FRAMES - t) / PETAL_FRAMES;
    else
        radius = sprite->sFar * (s32)t / PETAL_FRAMES;
    sprite->sAngle = (sprite->sAngle + 4) & 0xFF;
    sprite->x2 = Cos(sprite->sAngle, radius);
    sprite->y2 = Sin(sprite->sAngle, radius * 3 / 4);
    if (sprite->sMode == PETALS_BURST) // they sink to the ground
        sprite->y2 += t * t / 64;
}

static const struct SpriteTemplate sPetalTemplate =
{
    .tileTag = TAG_PETAL,
    .paletteTag = TAG_PETAL,
    .oam = &sPetalOam,
    .anims = sPetalAnims,
    .callback = SpriteCB_Petal,
};

#define tTimer data[0]
#define tMode  data[1]
#define tY     data[2]

static void Task_Petals(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 end = tMode == PETALS_GATHER ? 130 : 30;

    if (tTimer < end && tTimer % (tMode == PETALS_GATHER && tTimer < 60 ? 4 : 2) == 0)
    {
        u32 id = CreateSprite(&sPetalTemplate, 120, tY, 0);

        if (id != MAX_SPRITES)
        {
            gSprites[id].sAngle = Random() & 0xFF;
            gSprites[id].sMode = tMode;
            gSprites[id].sFar = 70 + Random() % 60;
            gSprites[id].sTime = 0;
            StartSpriteAnim(&gSprites[id], 0);
        }
    }
    if (++tTimer < end + PETAL_FRAMES + 2)
        return;
    FreeSpriteTilesByTag(TAG_PETAL);
    FreeSpritePaletteByTag(TAG_PETAL);
    if (tMode == PETALS_GATHER)
        ScriptContext_Enable();
    DestroyTask(taskId);
}

// special: VAR_0x8004 = 0: petals fly to one place in a spiral (use with waitstate), 1: they burst out of it (does not wait).
// VAR_0x8005 = the height of the place on the screen; it is always in the middle
void Tourmaline_TrialPetals(void)
{
    u32 taskId;

    if (FuncIsActiveTask(Task_Petals)) // the last ones have not fallen yet
        DestroyTask(FindTaskIdByFunc(Task_Petals));
    if (GetSpriteTileStartByTag(TAG_PETAL) == 0xFFFF)
        LoadSpriteSheet(&sPetalSheet);
    LoadSpritePalette(&sPetalPalette);
    taskId = CreateTask(Task_Petals, 80);
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tMode = gSpecialVar_0x8004;
    gTasks[taskId].tY = gSpecialVar_0x8005;
}
