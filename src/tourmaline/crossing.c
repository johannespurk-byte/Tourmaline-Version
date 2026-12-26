#include "global.h"
#include "bg.h"
#include "constants/songs.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"

// Tourmaline: the boat between CORALIA ISLE and PALMERA sails over the region map. The script that calls the special
// has faded to black. VAR_0x8004: 0 to the mainland, 1 back to the isle; VAR_0x8005 and VAR_0x8006: where the player lands

#define ZOOM_ONE    0x100
#define ZOOM_NEAR   0x300 // the map is three times as large
#define NEAR_X      40    // the pixel of the map in the middle of the screen then
#define NEAR_Y      46
#define ISLE_X      22    // where the boat casts off and lands, in pixels of the map
#define ISLE_Y      46
#define MAINLAND_X  43
#define MAINLAND_Y  53
#define TIME_LOOK   40
#define TIME_ZOOM   48
#define TIME_SAIL   190
#define TAG_WAKE    0x1400

enum { STATE_LOOK, STATE_ZOOM, STATE_SAIL, STATE_FADE, STATE_LEAVE };

#define tState   data[0]
#define tTimer   data[1]
#define tBoat    data[2]
#define tBack    data[3]

struct MapView
{
    u16 scale;
    s32 x;
    s32 y;
};

static EWRAM_DATA struct MapView sView = {0};

static const u32 sWakeGfx[] = {0x00000000, 0x00111000, 0x01222100, 0x01222100, 0x01222100, 0x00111000, 0x00000000, 0x00000000};
static const u16 sWakePal[] = {RGB_BLACK, RGB(12, 18, 28), RGB_WHITE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const struct SpriteSheet sWakeSheet = {sWakeGfx, sizeof(sWakeGfx), TAG_WAKE};
static const struct SpritePalette sWakePalette = {sWakePal, TAG_WAKE};
static const struct OamData sWakeOam = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 0};
static const struct SpriteTemplate sWakeTemplate =
{
    .tileTag = TAG_WAKE,
    .paletteTag = TAG_WAKE,
    .oam = &sWakeOam,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// shows the pixel (x, y) of the map in the middle of the screen
static void SetView(s32 x, s32 y, u32 zoom)
{
    sView.scale = 0x10000 / zoom;
    sView.x = (x << 8) - 120 * sView.scale;
    sView.y = (y << 8) - 80 * sView.scale;
    if (sView.x < 0)
        sView.x = 0;
    if (sView.y < 0)
        sView.y = 0;
}

static void VBlankCB_Crossing(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    SetGpuReg(REG_OFFSET_BG2PA, sView.scale);
    SetGpuReg(REG_OFFSET_BG2PB, 0);
    SetGpuReg(REG_OFFSET_BG2PC, 0);
    SetGpuReg(REG_OFFSET_BG2PD, sView.scale);
    SetGpuReg(REG_OFFSET_BG2X_L, sView.x);
    SetGpuReg(REG_OFFSET_BG2X_H, sView.x >> 16);
    SetGpuReg(REG_OFFSET_BG2Y_L, sView.y);
    SetGpuReg(REG_OFFSET_BG2Y_H, sView.y >> 16);
}

static void CB2_Crossing(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static s32 Between(s32 from, s32 to, s32 time, s32 total)
{
    return from + (to - from) * time / total;
}

static void LandAt(bool32 back)
{
    if (back)
        SetWarpDestination(MAP_GROUP(MAP_CORALIA_ISLE_SOUTH_BEACH), MAP_NUM(MAP_CORALIA_ISLE_SOUTH_BEACH), WARP_ID_NONE, gSpecialVar_0x8005, gSpecialVar_0x8006);
    else
        SetWarpDestination(MAP_GROUP(MAP_PALMERA_BEACH), MAP_NUM(MAP_PALMERA_BEACH), WARP_ID_NONE, gSpecialVar_0x8005, gSpecialVar_0x8006);
    WarpIntoMap();
    gFieldCallback = FieldCB_DefaultWarpExit;
    SetMainCallback2(CB2_LoadMap);
}

static void Task_Crossing(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case STATE_LOOK:
        if (gPaletteFade.active || ++task->tTimer < TIME_LOOK)
            return;
        break;
    case STATE_ZOOM:
        task->tTimer++;
        SetView(Between(120, NEAR_X, task->tTimer, TIME_ZOOM), Between(80, NEAR_Y, task->tTimer, TIME_ZOOM), Between(ZOOM_ONE, ZOOM_NEAR, task->tTimer, TIME_ZOOM));
        if (task->tTimer < TIME_ZOOM)
            return;
        PlaySE(SE_SHIP);
        break;
    case STATE_SAIL:
    {
        struct Sprite *boat = &gSprites[task->tBoat];
        s32 time = task->tBack ? TIME_SAIL - task->tTimer : task->tTimer;
        s32 x = 120 - NEAR_X * 3 + Between(ISLE_X * 3, MAINLAND_X * 3, time, TIME_SAIL);
        s32 y = 80 - NEAR_Y * 3 + Between(ISLE_Y * 3, MAINLAND_Y * 3, time, TIME_SAIL);

        boat->invisible = FALSE;
        boat->x = x;
        boat->y = y - 6;
        boat->y2 = gSineTable[(task->tTimer * 4) & 0xFF] >> 7;
        if (task->tTimer % 16 == 8)
            CreateSprite(&sWakeTemplate, x, y + 6, 20);
        if (++task->tTimer <= TIME_SAIL)
            return;
        BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
        break;
    }
    case STATE_FADE:
        if (gPaletteFade.active)
            return;
        break;
    case STATE_LEAVE:
        SetVBlankCallback(NULL);
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
        LandAt(task->tBack);
        DestroyTask(taskId);
        return;
    }
    task->tState++;
    task->tTimer = 0;
}

static void CB2_InitCrossing(void)
{
    const struct RegionMapInfo *map = &gRegionMapInfos[REGION_MAP_ETERNIA];
    u32 taskId, boat;

    SetVBlankCallback(NULL);
    CleanupOverworldWindowsAndTilemaps();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ScanlineEffect_Stop();
    DecompressDataWithHeaderVram(map->regionMapGfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(map->regionMapTilemap, (void *)BG_SCREEN_ADDR(28));
    LoadPalette(map->regionMapPalette, BG_PLTT_ID(7), 3 * PLTT_SIZE_4BPP);
    LoadSpriteSheet(&sWakeSheet);
    LoadSpritePalette(&sWakePalette);
    boat = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_MR_BRINEYS_BOAT, SpriteCallbackDummy, 0, 0, 0);
    taskId = CreateTask(Task_Crossing, 0);
    gTasks[taskId].tBoat = boat;
    gTasks[taskId].tBack = gSpecialVar_0x8004;
    gSprites[boat].oam.priority = 0;
    gSprites[boat].invisible = TRUE;
    StartSpriteAnim(&gSprites[boat], gSpecialVar_0x8004 ? ANIM_STD_GO_WEST : ANIM_STD_GO_EAST);
    SetView(120, 80, ZOOM_ONE);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(28) | BGCNT_256COLOR | BGCNT_AFF512x512);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Crossing);
    SetMainCallback2(CB2_Crossing);
}

// special, followed by waitstate; the script ends with the warp
void Tourmaline_StartCrossing(void)
{
    PlayNewMapMusic(MUS_SAILING);
    SetVBlankCallback(NULL);
    SetMainCallback2(CB2_InitCrossing);
}
