#include "global.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fldeff.h"
#include "gpu_regs.h"
#include "io_reg.h"
#include "main.h"
#include "malloc.h"
#include "map_preview_screen.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "script.h"
#include "string_util.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"

static EWRAM_DATA bool8 sHasVisitedMapBefore = FALSE;
static EWRAM_DATA bool8 sAllocedBg0TilemapBuffer = FALSE;

static void Task_MapPreviewScreen_FadeIn(u8 taskId);

static const struct MapPreviewScreen sMapPreviewScreenData[MPS_COUNT] = {
    [MPS_NONE] = {
        .mapsec = MAPSEC_NONE,
        .type = MPS_TYPE_ANY,
    },
};

static const struct WindowTemplate sMapNameWindow = {
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 13,
    .height = 2,
    .paletteNum = 14,
    .baseBlock = 0x1C2
};

static const struct WindowTemplate sMapNameWindowLarge = {
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 22,
    .height = 2,
    .paletteNum = 14,
    .baseBlock = 0x259
};

static const struct BgTemplate sMapPreviewBgTemplate[1] = {
    {
        .mapBaseIndex = 31
    }
};

bool32 ShouldRunMapPreview(void)
{
    if (MPS_ENABLE_MAP_PREVIEWS && FlagGet(FLAG_HIDE_MAP_NAME_POPUP) != TRUE && GetLastUsedWarpMapSectionId() != gMapHeader.regionMapSectionId)
        return TRUE;

    return FALSE;
}

static u8 GetMapPreviewScreenIdx(mapsec_u8_t mapsec)
{
    s32 i;

    for (i = 0; i < MPS_COUNT; i++)
    {
        if (sMapPreviewScreenData[i].mapsec == mapsec)
        {
            return i;
        }
    }
    return MPS_COUNT;
}

bool32 CurrentMapHasPreviewScreen(enum MapPreviewScreenType type)
{
    u8 idx;

    idx = GetMapPreviewScreenIdx(gMapHeader.regionMapSectionId);
    if (idx != MPS_COUNT)
    {
        if (type == MPS_TYPE_ANY)
            return TRUE;
        else
            return sMapPreviewScreenData[idx].type == type ? TRUE : FALSE;
    }
    else
    {
        return FALSE;
    }
}

void MapPreview_InitBgs(void)
{
    InitBgsFromTemplates(0, sMapPreviewBgTemplate, NELEMS(sMapPreviewBgTemplate));
    ShowBg(0);
}

void MapPreview_LoadGfx(mapsec_u8_t mapsec)
{
    u8 idx;

    idx = GetMapPreviewScreenIdx(mapsec);
    if (idx != MPS_COUNT)
    {
        ResetTempTileDataBuffers();
        if (sMapPreviewScreenData[idx].usesAllPalettes)
            LoadPalette(sMapPreviewScreenData[idx].palptr, BG_PLTT_ID(0), 16 * PLTT_SIZE_4BPP);
        else
            LoadPalette(sMapPreviewScreenData[idx].palptr, BG_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);

        DecompressAndCopyTileDataToVram(0, sMapPreviewScreenData[idx].tilesptr, 0, 0, 0);
        if (GetBgTilemapBuffer(0) == NULL)
        {
            SetBgTilemapBuffer(0, Alloc(BG_SCREEN_SIZE));
            sAllocedBg0TilemapBuffer = TRUE;
        }
        else
        {
            sAllocedBg0TilemapBuffer = FALSE;
        }
        CopyToBgTilemapBuffer(0, sMapPreviewScreenData[idx].tilemapptr, 0, 0x000);
        CopyBgTilemapBufferToVram(0);
    }
}

void MapPreview_Unload(s32 windowId)
{
    RemoveWindow(windowId);
    if (sAllocedBg0TilemapBuffer)
    {
        Free(GetBgTilemapBuffer(0));
    }
}

bool32 MapPreview_IsGfxLoadFinished(void)
{
    return FreeTempTileDataBuffersIfPossible();
}

u16 MapPreview_CreateMapNameWindow(mapsec_u8_t mapsec)
{
    u16 windowId;
    u32 xctr;
    s32 stringWidth;
    u32 fontId;
    #ifdef BUGFIX
    // Fixes access violations indicated below.
    u8 color[3];
    #else
    u8 color[0];
    #endif

    GetMapName(gStringVar4, mapsec, 0);
    // Use a longer window size if the map name is too long to fit.
    fontId = GetFontIdToFit(gStringVar4, FONT_NORMAL, 0, 104);
    stringWidth = GetStringWidth(fontId, gStringVar4, 0);
    if (stringWidth > 104)
    {
        windowId = AddWindow(&sMapNameWindowLarge);
        xctr = 177 - stringWidth;
    }
    else
    {
        xctr = 104 - stringWidth;
        windowId = AddWindow(&sMapNameWindow);
    }
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    PutWindowTilemap(windowId);
    color[0] = TEXT_COLOR_WHITE; // Access violation
    color[1] = TEXT_COLOR_RED; // Access violation
    color[2] = TEXT_COLOR_LIGHT_GRAY; // Access violation
    AddTextPrinterParameterized4(windowId, fontId, xctr / 2, 2, 0, 0, color/* Access violation */, -1, gStringVar4);
    return windowId;
}

#define tState      data[0]
#define tCounter    data[1]
#define tDuration   data[2]
#define tMapSecId   data[3]
#define tWindowId   data[4]

void RunMapPreviewScreenNonFade(u8 mapSecId)
{
    u8 taskId = CreateTask(Task_MapPreviewScreen_NonFade, 0);
    gTasks[taskId].tMapSecId = mapSecId;
}

void Task_MapPreviewScreen_NonFade(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        SetWordTaskArg(taskId, 5, (uintptr_t)gMain.vblankCallback);
        SetVBlankCallback(NULL);
        MapPreview_InitBgs();
        MapPreview_LoadGfx(tMapSecId);
        BlendPalettes(PALETTES_ALL, 0x10, RGB_WHITE);
        tState++;
        break;
    case 1:
        if (!MapPreview_IsGfxLoadFinished())
        {
            u8 idx = GetMapPreviewScreenIdx(tMapSecId);

            if (!sMapPreviewScreenData[idx].nameDisabled)
            {
                tWindowId = MapPreview_CreateMapNameWindow(tMapSecId);
                CopyWindowToVram(tWindowId, COPYWIN_FULL);
            }
            tState++;
        }
        break;
    case 2:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            if (CurrentMapHasPreviewScreen(MPS_TYPE_CAVE))
                BeginNormalPaletteFade(PALETTES_ALL, -1, 16, 0, RGB_WHITE);
            else
                BeginNormalPaletteFade(PALETTES_ALL, -1, 16, 0, RGB_BLACK);

            SetVBlankCallback((IntrCallback)GetWordTaskArg(taskId, 5));
            tState++;
        }
        break;
    case 3:
        if (!UpdatePaletteFade())
        {
            tDuration = MapPreview_GetDuration(tMapSecId);
            tState++;
        }
        break;
    case 4:
        tCounter++;
        if (tCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            if (CurrentMapHasPreviewScreen(MPS_TYPE_CAVE))
                BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_WHITE);
            else
                BeginNormalPaletteFade(PALETTES_ALL, MPS_BASIC_FADE_SPEED, 0, 16, RGB_BLACK);
            tState++;
        }
        break;
    case 5:
        if (!UpdatePaletteFade())
        {
            int i;
            for (i = 0; i < 16; i++)
            {
                data[i] = 0;
            }
            MapPreview_Unload(tWindowId);
            if (CurrentMapHasPreviewScreen(MPS_TYPE_CAVE))
                gTasks[taskId].func = Task_EnterCaveTransition2;
            else
                SetMainCallback2(gMain.savedCallback);
        }
        break;
    }
}

#undef tDuration
#undef tMapSecId
#undef tWindowId

#define tBGPriority     data[2]
#define tDISPCNT        data[3]
#define tBLDCNT         data[4]
#define tBLDALPHA       data[5]
#define tWININ          data[6]
#define tWINOUT         data[7]
#define tBlendTgt1      data[8]
#define tBlendTgt2      data[9]
#define tDuration       data[10]
#define tWindowId       data[11]

void RunMapPreviewScreenFadeIn(mapsec_u8_t mapsec)
{
    u8 taskId;
    u8 idx = GetMapPreviewScreenIdx(mapsec);

    taskId = CreateTask(Task_MapPreviewScreen_FadeIn, 0);
    gTasks[taskId].tBGPriority = GetBgAttribute(0, BG_ATTR_PRIORITY);
    gTasks[taskId].tBLDCNT = GetGpuReg(REG_OFFSET_BLDCNT);
    gTasks[taskId].tBLDALPHA = GetGpuReg(REG_OFFSET_BLDALPHA);
    gTasks[taskId].tDISPCNT = GetGpuReg(REG_OFFSET_DISPCNT);
    gTasks[taskId].tWININ = GetGpuReg(REG_OFFSET_WININ);
    gTasks[taskId].tWINOUT = GetGpuReg(REG_OFFSET_WINOUT);
    gTasks[taskId].tDuration = MapPreview_GetDuration(mapsec);
    gTasks[taskId].tBlendTgt1 = 16;
    gTasks[taskId].tBlendTgt2 = 0;
    SetBgAttribute(0, BG_ATTR_PRIORITY, 0);
    SetGpuRegBits(REG_OFFSET_WININ, WININ_WIN0_CLR | WININ_WIN1_CLR);
    SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WIN01_CLR);
    if (!sMapPreviewScreenData[idx].nameDisabled)
        gTasks[taskId].tWindowId = MapPreview_CreateMapNameWindow(mapsec);

    LockPlayerFieldControls();
}

bool32 FadeInMapPreviewScreenIsRunning(void)
{
    return FuncIsActiveTask(Task_MapPreviewScreen_FadeIn);
}

static void Task_MapPreviewScreen_FadeIn(u8 taskId)
{
    s16 * data;

    data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        if (!MapPreview_IsGfxLoadFinished() && !IsDma3ManagerBusyWithBgCopy())
        {
            CopyWindowToVram(tWindowId, COPYWIN_FULL);
            tState++;
        }
        break;
    case 1:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            FadeInFromBlack();
            tState++;
        }
        break;
    case 2:
        if (IsWeatherNotFadingIn())
        {
            Overworld_PlaySpecialMapMusic();
            tState++;
        }
        break;
    case 3:
        tCounter++;
        if (tCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD);
            SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16, 0));
            tCounter = 0;
            tState++;
        }
        break;
    case 4:
        switch (tCounter)
        {
        case 0:
            tBlendTgt2++;
            if (tBlendTgt2 > 16)
            {
                tBlendTgt2 = 16;
            }
            break;
        case 1:
            tBlendTgt1--;
            if (tBlendTgt1 < 0)
            {
                tBlendTgt1 = 0;
            }
            break;
        }
        tCounter = (tCounter + 1) % 3;
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(tBlendTgt1, tBlendTgt2));
        if (tBlendTgt1 == 0 && tBlendTgt2 == 16)
        {
            FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
            CopyBgTilemapBufferToVram(0);
            tState++;
        }
        break;
    case 5:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            MapPreview_Unload(tWindowId);
            SetBgAttribute(0, BG_ATTR_PRIORITY, tBGPriority);
            SetGpuReg(REG_OFFSET_DISPCNT, tDISPCNT);
            SetGpuReg(REG_OFFSET_BLDCNT, tBLDCNT);
            SetGpuReg(REG_OFFSET_BLDALPHA, tBLDALPHA);
            SetGpuReg(REG_OFFSET_WININ, tWININ);
            SetGpuReg(REG_OFFSET_WINOUT, tWINOUT);
            UnlockPlayerFieldControls();
            DestroyTask(taskId);
        }
        break;
    }
}

#undef tBGPriority
#undef tDISPCNT
#undef tBLDCNT
#undef tBLDALPHA
#undef tWININ
#undef tWINOUT
#undef tBlendTgt1
#undef tBlendTgt2
#undef tDuration
#undef tWindowId

u16 MapPreview_GetDuration(mapsec_u8_t mapsec)
{
    u8 idx;
    u16 flagId;

    idx = GetMapPreviewScreenIdx(mapsec);

    if (idx == MPS_COUNT)
        return 0;

    flagId = sMapPreviewScreenData[idx].flagId;

    if (flagId == MPS_FLAG_NULL)
    {
        return MPS_DURATION_NO_FLAG;
    }
    else
    {
        if (!FlagGet(flagId))
        {
            FlagSet(flagId);
            return MPS_DURATION_LONG;
        }
        else
        {
            return MPS_DURATION_SHORT;
        }
    }
}

void MapPreview_SetFlag(u16 flagId)
{
    if (!FlagGet(flagId))
    {
        sHasVisitedMapBefore = TRUE;
    }
    else
    {
        sHasVisitedMapBefore = FALSE;
    }
    FlagSet(flagId);
}

static void VblankCB_MapPreviewScript(void)
{
    TransferPlttBuffer();
}

static void CB2_MapPreviewScript(void)
{
    RunTasks();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

#define tTaskStep       data[0]
#define tFrameCounter   data[1]
#define tWindowId       data[2]
#define tDuration       data[3]

static void Task_MapPreviewScreen_Script(u8 taskId)
{
    s16 *data;

    data = gTasks[taskId].data;
    switch (tTaskStep)
    {
    case 0:
        if (!UpdatePaletteFade())
        {
            SetVBlankCallback(NULL);
            MapPreview_LoadGfx(gMapHeader.regionMapSectionId);
            BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
            gMain.savedCallback = CB2_ReturnToFieldContinueScript;
            SetMainCallback2(CB2_MapPreviewScript);
            tTaskStep++;
        }
        break;
    case 1:
        if (!MapPreview_IsGfxLoadFinished() && !IsDma3ManagerBusyWithBgCopy())
        {
            u8 idx = GetMapPreviewScreenIdx(gMapHeader.regionMapSectionId);

            if (!sMapPreviewScreenData[idx].nameDisabled)
            {
                tWindowId = MapPreview_CreateMapNameWindow(gMapHeader.regionMapSectionId);
                CopyWindowToVram(tWindowId, COPYWIN_FULL);
            }
            tTaskStep++;
        }
        break;
    case 2:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            SetVBlankCallback(VblankCB_MapPreviewScript);
            FadeInFromBlack();
            tTaskStep++;
        }
        break;
    case 3:
        tFrameCounter++;
        if (tFrameCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, MPS_BASIC_FADE_SPEED, 0, 16, RGB_BLACK);
            tFrameCounter = 0;
            tTaskStep++;
        }
        break;
    case 4:
        if (!UpdatePaletteFade())
        {
            MapPreview_Unload(tWindowId);
            DestroyTask(taskId);
            SetMainCallback2(gMain.savedCallback);
        }
        break;
    }
}

void MapPreviewScript(struct ScriptContext *ctx)
{
    u32 duration = ScriptReadHalfword(ctx);
    u32 taskId;

    if (!CurrentMapHasPreviewScreen(MPS_TYPE_ANY))
        return;

    ScriptContext_Stop();
    FadeScreen(FADE_TO_BLACK, 0);
    taskId = CreateTask(Task_MapPreviewScreen_Script, 0);
    gTasks[taskId].tDuration = duration;
}
