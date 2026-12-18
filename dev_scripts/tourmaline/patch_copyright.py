"""One-off patch: remove the copyright screens (run from repo root)."""


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


sub('include/config/general.h',
    '#define EXPANSION_INTRO              TRUE    // If TRUE, a custom RHH intro will play after the vanilla copyright screen.',
    '#define EXPANSION_INTRO              FALSE   // If TRUE, a custom RHH intro will play after the vanilla copyright screen.')

I = 'src/intro.c'
# The copyright screen is now a short black screen: the boot work behind it
# (GameCube link check, loading the save) still has to run.
sub(I, '    COPYRIGHT_START_FADE = 140,', '    COPYRIGHT_START_FADE = 20, // Tourmaline: was 140, the screen is now blank')
sub(I, '''        *(u16 *)PLTT = RGB_WHITE;
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        CpuFill32(0, (void *)VRAM, VRAM_SIZE);
        CpuFill32(0, (void *)OAM, OAM_SIZE);
        CpuFill16(0, (void *)(PLTT + 2), PLTT_SIZE - 2);
        ResetPaletteFade();
        LoadCopyrightGraphics(0, 0x3800, BG_PLTT_ID(0));
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);''',
'''        *(u16 *)PLTT = RGB_BLACK;
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        CpuFill32(0, (void *)VRAM, VRAM_SIZE);
        CpuFill32(0, (void *)OAM, OAM_SIZE);
        CpuFill16(0, (void *)(PLTT + 2), PLTT_SIZE - 2);
        ResetPaletteFade();
        // Tourmaline: no copyright text, the screen stays black
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);''')
sub(I, '''#else
        CreateTask(Task_Scene1_Load, 0);
        SetMainCallback2(MainCB2_Intro);
#endif''', '''#else
        // Tourmaline: new intro instead of the Flygon / bike / legendaries scenes
        CreateTask(Task_TourmalineIntro, 0);
        SetMainCallback2(MainCB2_Intro);
#endif''')
print('copyright patched')
