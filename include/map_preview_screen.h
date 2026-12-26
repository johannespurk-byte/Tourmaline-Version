#ifndef GUARD_MAP_PREVIEW_SCREEN_H
#define GUARD_MAP_PREVIEW_SCREEN_H

enum MapPreviewScreenId
{
    MPS_NONE = 0u, // Tourmaline: no place in ETERNIA has a picture yet; new ones go behind this line
    MPS_COUNT
};

enum MapPreviewScreenType
{
    MPS_TYPE_CAVE,
    MPS_TYPE_FADE_IN,
    MPS_TYPE_BASIC,
    MPS_TYPE_ANY
};

#define MPS_FLAG_NULL   0

struct MapPreviewScreen
{
    mapsec_u8_t mapsec;
    enum MapPreviewScreenType type:2;
    u8 usesAllPalettes:1;
    u8 nameDisabled:1;
    u8 padding:4;
    u16 flagId;
    const void *tilesptr;
    const void *tilemapptr;
    const void *palptr;
};

bool32 ShouldRunMapPreview(void);
u16 MapPreview_CreateMapNameWindow(mapsec_u8_t mapsec);
u16 MapPreview_GetDuration(mapsec_u8_t mapsec);
bool32 CurrentMapHasPreviewScreen(enum MapPreviewScreenType type);
bool32 FadeInMapPreviewScreenIsRunning(void);
void MapPreview_InitBgs(void);
void MapPreview_LoadGfx(mapsec_u8_t mapsec);
bool32 MapPreview_IsGfxLoadFinished(void);
void MapPreview_Unload(s32 windowId);
void RunMapPreviewScreenNonFade(u8 mapSecId);
void RunMapPreviewScreenFadeIn(mapsec_u8_t mapsec);
void Task_MapPreviewScreen_NonFade(u8 taskId);
void MapPreview_SetFlag(u16 flagId);

#endif //GUARD_MAP_PREVIEW_SCREEN_H
