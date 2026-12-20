#!/usr/bin/env python3
"""Tourmaline professor speech, second pass (src/main_menu.c, data/text/birch_speech.inc).

Run once from the repository root: python3 dev_scripts/tourmaline/patch_birch_life.py
- the scene lives: the TOURMALINE breathes and, at night, flickers; the stars twinkle
- new texts for the professor in English and German that follow the story of the intro
"""
import os
import sys

PATH = 'src/main_menu.c'
s = open(PATH, encoding='utf-8').read()
if 'Task_Tourmaline_SceneLife' in s:
    sys.exit('main_menu.c is already patched')


def rep(old, new, count=1):
    global s
    n = s.count(old)
    if n != count:
        sys.exit(f'expected {count} match(es), found {n}: {old[:70]!r}')
    s = s.replace(old, new)


rep('#include "random.h"\n', '#include "random.h"\n#include "trig.h"\n')

rep('''// BG1: the platform (scrolls), BG2: the scene
static void Tourmaline_LoadBirchScene(''', '''// The scene lives: the crystal breathes (and flickers now and then, more often at night),
// the stars twinkle. Runs on top of the dusk/night mood, for the colours of the crystal and the stars.
#define SCENE_CRYSTAL_PINK  9
#define SCENE_CRYSTAL_GREEN 10
#define SCENE_STAR_DIM      11
#define SCENE_STAR          15
#define SCENE_SKY           2

static u16 Tourmaline_SceneBaseColor(u32 index)
{
    return LerpColor16(sTourmalineSceneDusk_Pal[index], sTourmalineSceneNight_Pal[index], sSceneMood, MOOD_NIGHT);
}

static void Tourmaline_SetSceneColor(u32 index, u16 color)
{
    gPlttBufferUnfaded[BG_PLTT_ID(SCENE_PAL) + index] = color;
    if (!gPaletteFade.active)
        gPlttBufferFaded[BG_PLTT_ID(SCENE_PAL) + index] = color;
}

#define tLifeTimer   data[0]
#define tFlicker     data[1]

static void Task_Tourmaline_SceneLife(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 t = (u16)(++tLifeTimer);
    u16 sky = Tourmaline_SceneBaseColor(SCENE_SKY);
    s32 glow;
    bool32 dark;

    if (gMain.callback2 != CB2_MainMenu)
    {
        DestroyTask(taskId);
        return;
    }

    glow = 6 + Sin((t * 2) & 0xFF, 6); // 0..12 of 32 towards white
    if (tFlicker > 0)
        tFlicker--;
    else if (Random() % (sSceneMood >= MOOD_NIGHT / 2 ? 100 : 300) == 0)
        tFlicker = 12;
    dark = (tFlicker & 2) != 0;

    Tourmaline_SetSceneColor(SCENE_CRYSTAL_PINK, dark ? LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_PINK), sky, 2, 3)
                                                      : LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_PINK), RGB_WHITE, glow, 32));
    Tourmaline_SetSceneColor(SCENE_CRYSTAL_GREEN, dark ? LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_GREEN), sky, 2, 3)
                                                        : LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_GREEN), RGB_WHITE, glow, 32));
    // the two star colours twinkle out of step
    Tourmaline_SetSceneColor(SCENE_STAR, LerpColor16(sky, Tourmaline_SceneBaseColor(SCENE_STAR), 22 + Sin((t * 3) & 0xFF, 10), 32));
    Tourmaline_SetSceneColor(SCENE_STAR_DIM, LerpColor16(sky, Tourmaline_SceneBaseColor(SCENE_STAR_DIM), 22 + Sin((t * 5 + 128) & 0xFF, 10), 32));
}

#undef tLifeTimer
#undef tFlicker

// BG1: the platform (scrolls), BG2: the scene
static void Tourmaline_LoadBirchScene(''')

rep('''static void Tourmaline_ShowBirchScene(void)
{
    ShowBg(0);
    ShowBg(1);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
}''', '''static void Tourmaline_ShowBirchScene(void)
{
    ShowBg(0);
    ShowBg(1);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    if (FindTaskIdByFunc(Task_Tourmaline_SceneLife) == TASK_NONE)
        CreateTask(Task_Tourmaline_SceneLife, 3);
}''')

open(PATH, 'w', encoding='utf-8').write(s)
print('main_menu.c patched')

# ------------------------------------------------------------------ texts
TEXT = 'data/text/birch_speech.inc'
t = open(TEXT, encoding='utf-8').read()
new_text = open(os.path.join(os.path.dirname(__file__), 'birch_speech.inc'), encoding='utf-8').read()
open(TEXT, 'w', encoding='utf-8').write(new_text)
print(TEXT, 'replaced')
