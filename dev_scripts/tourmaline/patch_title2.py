# Tourmaline title screen, second version (run from repo root, after make_title_gfx2.py):
# - no more slow logo shine phases and white flashes: the screen fades in from black at once
# - "DRÜCKE START" when the game language is German
# - BG palette 15 for Calyrex and the crystal, with glowing colors that pulse


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


G = 'src/graphics.c'
T = 'src/title_screen.c'

sub(G, '''const u32 gTitleScreenPressStartGfx[]      = INCGFX_U32("graphics/title_screen/press_start.png", ".4bpp.smol", "-mwidth 4 -mheight 1 -num_tiles 48 -Wnum_tiles");''',
'''const u32 gTitleScreenPressStartGfx[]      = INCGFX_U32("graphics/title_screen/press_start.png", ".4bpp.smol", "-mwidth 4 -mheight 1 -num_tiles 48 -Wnum_tiles");
const u32 gTitleScreenPressStartDeGfx[]    = INCGFX_U32("graphics/title_screen/press_start_de.png", ".4bpp.smol", "-mwidth 4 -mheight 1 -num_tiles 48 -Wnum_tiles");''')
sub('include/graphics.h', 'extern const u32 gTitleScreenPressStartGfx[];',
    'extern const u32 gTitleScreenPressStartGfx[];\nextern const u32 gTitleScreenPressStartDeGfx[];')

sub(T, '#include "constants/songs.h"', '#include "constants/songs.h"\n#include "tourmaline_lang.h"')
sub(T, '''static const u32 sTitleScreenEternatusTilemap[] = INCGFX_U32("graphics/title_screen/eternatus.bin", ".smolTM");''',
'''static const u32 sTitleScreenEternatusTilemap[] = INCGFX_U32("graphics/title_screen/eternatus.bin", ".smolTM");
static const u16 sTitleScreenCalyrexCrystalPal[] = INCBIN_U16("graphics/title_screen/calyrex_crystal.gbapal");''')
sub(T, '''static const struct SpritePalette sSpritePalette_PressStart[] =''',
'''static const struct CompressedSpriteSheet sSpriteSheet_PressStartDe[] =
{
    {
        .data = gTitleScreenPressStartDeGfx,
        .size = 0x520,
        .tag = TAG_PRESS_START_COPYRIGHT
    },
    {},
};

static const struct SpritePalette sSpritePalette_PressStart[] =''')

sub(T, '''        LoadCompressedSpriteSheet(&sSpriteSheet_PressStart[0]);
        LoadCompressedSpriteSheet(&sPokemonLogoShineSpriteSheet[0]);''',
'''        if (Tourmaline_IsGerman())
            LoadCompressedSpriteSheet(&sSpriteSheet_PressStartDe[0]);
        else
            LoadCompressedSpriteSheet(&sSpriteSheet_PressStart[0]);
        LoadCompressedSpriteSheet(&sPokemonLogoShineSpriteSheet[0]);
        LoadPalette(sTitleScreenCalyrexCrystalPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);''')

# start in the final layout: no shine phases, no logo slide
sub(T, '''        gTasks[taskId].tCounter = 256;
        gTasks[taskId].tSkipToNext = FALSE;
        gTasks[taskId].tPointless = -16;
        gTasks[taskId].tBg2Y = -32;''',
'''        // Tourmaline: show the finished title screen right away
        gTasks[taskId].tCounter = 0;
        gTasks[taskId].tSkipToNext = TRUE;
        gTasks[taskId].tPointless = 0;
        gTasks[taskId].tBg2Y = 0;''')
sub(T, '''        BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_WHITEALPHA);
        SetVBlankCallback(VBlankCB);''',
'''        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);''')
sub(T, '''    case 5:
        if (!UpdatePaletteFade())
        {
            StartPokemonLogoShine(SHINE_MODE_SINGLE_NO_BG_COLOR);
            ScanlineEffect_InitWave(0, DISPLAY_HEIGHT, 4, 4, 0, SCANLINE_EFFECT_REG_BG1HOFS, TRUE);
            SetMainCallback2(MainCB2);
        }
        break;''',
'''    case 5:
        // Tourmaline: no logo shine and no wait, the scene fades in from black
        ScanlineEffect_InitWave(0, DISPLAY_HEIGHT, 4, 4, 0, SCANLINE_EFFECT_REG_BG1HOFS, TRUE);
        SetMainCallback2(MainCB2);
        break;''')

# pulsing glows
sub(T, '''static void UpdateLegendaryMarkingColor(u8 frameNum)
{
    if ((frameNum % 4) == 0) // Change color every 4th frame
    {''',
'''static void UpdateLegendaryMarkingColor(u8 frameNum)
{
    if (gPaletteFade.active)
        return;
    if ((frameNum % 4) == 2)
    {
        // Tourmaline: Calyrex's psychic aura and the crystal light pulse too
        s32 cyan = Cos(frameNum + 64, Q_8_8(0.5)) + Q_8_8(0.5);
        s32 glow = Cos(frameNum * 2, Q_8_8(0.5)) + Q_8_8(0.5);
        u16 aura = RGB(4 + Q_8_8_TO_INT(cyan * 10), 16 + Q_8_8_TO_INT(cyan * 13), 24 + Q_8_8_TO_INT(cyan * 7));
        u16 light = RGB(31, 15 + Q_8_8_TO_INT(glow * 14), 23 + Q_8_8_TO_INT(glow * 7));
        LoadPalette(&aura, BG_PLTT_ID(15) + 15, sizeof(aura));
        LoadPalette(&light, BG_PLTT_ID(15) + 9, sizeof(light));
        LoadPalette(&light, BG_PLTT_ID(14) + 14, sizeof(light));
    }
    if ((frameNum % 4) == 0) // Change color every 4th frame
    {''')
print('title screen patched')
