"""One-off patch of the title screen code for Tourmaline (run from repo root)."""
import re


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    s = s.replace(old, new)
    open(path, 'w', encoding='utf-8').write(s)


T = 'src/title_screen.c'
G = 'src/graphics.c'

# --- graphics.c: new files
sub(G, '"graphics/title_screen/rayquaza_and_clouds.gbapal"', '"graphics/title_screen/eternatus_and_clouds.gbapal"')
sub(G, 'INCGFX_U16("graphics/title_screen/emerald_version.png", ".gbapal")',
       'INCGFX_U16("graphics/title_screen/tourmaline_version.png", ".gbapal")')
sub(G, 'INCGFX_U32("graphics/title_screen/emerald_version.png", ".8bpp.smol", "-mwidth 8 -mheight 4")',
       'INCGFX_U32("graphics/title_screen/tourmaline_version.png", ".8bpp.smol", "-mwidth 8 -mheight 4")')

# --- title_screen.c
sub(T, '''#define VERSION_BANNER_RIGHT_TILEOFFSET 64
#define VERSION_BANNER_LEFT_X 98
#define VERSION_BANNER_RIGHT_X 162''',
'''// Tourmaline: the version banner is 192 pixels wide and made of three 64x32 sprites
#define VERSION_BANNER_RIGHT_TILEOFFSET 64
#define VERSION_BANNER_RIGHT2_TILEOFFSET 128
#define VERSION_BANNER_LEFT_X 64
#define VERSION_BANNER_RIGHT_X 128
#define VERSION_BANNER_RIGHT2_X 192''')

sub(T, '''static const u32 sTitleScreenRayquazaGfx[] = INCGFX_U32("graphics/title_screen/rayquaza.png", ".4bpp.smol");
static const u32 sTitleScreenRayquazaTilemap[] = INCGFX_U32("graphics/title_screen/rayquaza.bin", ".smolTM");''',
'''static const u32 sTitleScreenEternatusGfx[] = INCGFX_U32("graphics/title_screen/eternatus.png", ".4bpp.smol");
static const u32 sTitleScreenEternatusTilemap[] = INCGFX_U32("graphics/title_screen/eternatus.bin", ".smolTM");''')

sub(T, '''static const union AnimCmd *const sVersionBannerLeftAnimTable[] =''',
'''static const union AnimCmd sVersionBannerRight2AnimSequence[] =
{
    ANIMCMD_FRAME(VERSION_BANNER_RIGHT2_TILEOFFSET, 30),
    ANIMCMD_END,
};

static const union AnimCmd *const sVersionBannerRight2AnimTable[] =
{
    sVersionBannerRight2AnimSequence,
};

static const union AnimCmd *const sVersionBannerLeftAnimTable[] =''')

sub(T, '''static const struct CompressedSpriteSheet sSpriteSheet_EmeraldVersion[] =
{
    {
        .data = gTitleScreenEmeraldVersionGfx,
        .size = 0x1000,''',
'''static const struct SpriteTemplate sVersionBannerRight2SpriteTemplate =
{
    .tileTag = TAG_VERSION,
    .paletteTag = TAG_VERSION,
    .oam = &sVersionBannerRightOamData,
    .anims = sVersionBannerRight2AnimTable,
    .callback = SpriteCB_VersionBannerRight,
};

static const struct CompressedSpriteSheet sSpriteSheet_EmeraldVersion[] =
{
    {
        .data = gTitleScreenEmeraldVersionGfx,
        .size = 0x1800,''')

# Flash the background tourmaline pink instead of green
sub(T, 'gPlttBufferFaded[0] = RGB(24, 31, 12);', 'gPlttBufferFaded[0] = RGB(31, 16, 24);')

sub(T, '''        DecompressDataWithHeaderVram(sTitleScreenRayquazaGfx, (void *)(BG_CHAR_ADDR(2)));
        DecompressDataWithHeaderVram(sTitleScreenRayquazaTilemap, (void *)(BG_SCREEN_ADDR(26)));''',
'''        DecompressDataWithHeaderVram(sTitleScreenEternatusGfx, (void *)(BG_CHAR_ADDR(2)));
        DecompressDataWithHeaderVram(sTitleScreenEternatusTilemap, (void *)(BG_SCREEN_ADDR(26)));''')

sub(T, '''        // Create right side of version banner
        spriteId = CreateSprite(&sVersionBannerRightSpriteTemplate, VERSION_BANNER_RIGHT_X, VERSION_BANNER_Y, 0);
        gSprites[spriteId].sParentTaskId = taskId;''',
'''        // Create middle and right side of version banner
        spriteId = CreateSprite(&sVersionBannerRightSpriteTemplate, VERSION_BANNER_RIGHT_X, VERSION_BANNER_Y, 0);
        gSprites[spriteId].sParentTaskId = taskId;
        spriteId = CreateSprite(&sVersionBannerRight2SpriteTemplate, VERSION_BANNER_RIGHT2_X, VERSION_BANNER_Y, 0);
        gSprites[spriteId].sParentTaskId = taskId;''')

sub(T, '// Show Rayquaza silhouette and process main title screen input',
       '// Show Eternatus silhouette and process main title screen input')

sub(T, '''    if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON))
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);''',
'''    if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON))
    {
        // Tourmaline: Eternatus roars when the game is started
        FadeOutBGM(4);
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_WHITEALPHA);''')

# Glowing markings: pulse between bright and dark red instead of yellow-green
sub(T, '''        u32 r = 31 - Q_8_8_TO_INT(intensity * 31);
        u32 g = 31 - Q_8_8_TO_INT(intensity * 22);
        u32 b = 12;''',
'''        u32 r = 31 - Q_8_8_TO_INT(intensity * 14);
        u32 g = 14 - Q_8_8_TO_INT(intensity * 12);
        u32 b = 18 - Q_8_8_TO_INT(intensity * 10);''')
print('title patched')
