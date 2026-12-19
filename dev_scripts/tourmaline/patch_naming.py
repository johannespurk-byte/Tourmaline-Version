"""Tourmaline naming screen (src/naming_screen.c and graphics/naming_screen/*.pal).

Run from the repository root: python3 dev_scripts/tourmaline/patch_naming.py
- the player icon is the player's own character from the character builder, walking towards you
- the title asks the player's name in the professor's words
- confirming an empty name keeps the name the professor suggested instead of an empty one
- the screen's colours follow the Tourmaline theme: violet instead of blue, pink instead of yellow,
  mint instead of green (the original palettes are kept in dev_scripts/tourmaline/naming_screen_orig)
"""
import colorsys
import os
import shutil

PATH = 'src/naming_screen.c'
s = open(PATH, encoding='utf-8').read()


def rep(old, new):
    global s
    if s.count(old) != 1:
        raise SystemExit('expected once: %r (found %d)' % (old[:70], s.count(old)))
    s = s.replace(old, new)


if 'PlayerCustom_GetGraphicsId' not in s:
    rep('#include "naming_screen.h"\n', '#include "naming_screen.h"\n#include "player_custom.h"\n')
    rep('''    rivalGfxId = GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, (enum Gender)sNamingScreen->monSpecies);''',
        '''    // Tourmaline: show the character the player just built
    if (PlayerCustom_IsEnabled())
        rivalGfxId = PlayerCustom_GetGraphicsId(PLAYER_AVATAR_STATE_NORMAL);
    else
        rivalGfxId = GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, (enum Gender)sNamingScreen->monSpecies);''')
    rep('''static void SaveInputText(void)
{
    StringCopyN(''', '''static void SaveInputText(void)
{
    // Tourmaline: an empty player name keeps the professor's suggestion
    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER && sNamingScreen->textBuffer[0] == EOS)
        return;
    StringCopyN(''')
    rep('''    .initialPage = KBPAGE_LETTERS_UPPER,
    .title = COMPOUND_STRING("YOUR NAME?"),''', '''    .initialPage = KBPAGE_LETTERS_UPPER,
    .title = COMPOUND_STRING("And your name is…?"),''')
    open(PATH, 'w', encoding='utf-8').write(s)
    print('patched', PATH)

if 'Tourmaline: violet banner' not in s:
    rep('''    LoadPalette(GetTextWindowPalette(2), BG_PLTT_ID(11), PLTT_SIZE_4BPP);
}''', '''    LoadPalette(GetTextWindowPalette(2), BG_PLTT_ID(11), PLTT_SIZE_4BPP);
    // Tourmaline: violet banner instead of the blue one
    {
        static const u16 sBannerColor = RGB(19, 13, 22);
        LoadPalette(&sBannerColor, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
    }
}''')
    open(PATH, 'w', encoding='utf-8').write(s)
    print('banner patched')

# ------------------------------------------------------------------ colours
ORIG = 'dev_scripts/tourmaline/naming_screen_orig/'
PALS = ['menu', 'page_swap_upper', 'page_swap_lower', 'page_swap_others', 'buttons', 'cursor']
os.makedirs(ORIG, exist_ok=True)


def read_pal(path):
    lines = open(path).read().split()
    vals = list(map(int, lines[3:]))
    return [tuple(vals[i:i + 3]) for i in range(0, len(vals), 3)]


def recolor(c):
    r, g, b = (v / 255 for v in c)
    h, sat, v = colorsys.rgb_to_hsv(r, g, b)
    if sat < 0.12:
        h, sat = 0.78, max(sat, 0.07)       # greys get a hint of violet
    elif 0.45 <= h < 0.72:
        h, sat, v = 0.78, min(1, sat * 1.05), v * 0.92   # blue -> violet
    elif 0.05 <= h < 0.2:
        h, sat = 0.93, min(1, sat * 0.95)   # yellow/orange -> tourmaline pink
    elif 0.2 <= h < 0.45:
        h = 0.43                            # green -> mint
    r, g, b = colorsys.hsv_to_rgb(h, sat, v)
    return tuple(int(round(x * 255)) >> 3 << 3 for x in (r, g, b))


for name in PALS + ['keyboard']:
    src = 'graphics/naming_screen/%s.pal' % name
    if not os.path.exists(ORIG + name + '.pal'):
        shutil.copy(src, ORIG + name + '.pal')
    cols = read_pal(ORIG + name + '.pal')
    if name == 'keyboard':
        # only the three page colours (upper, lower, others); the letters keep their colours
        out = [recolor(c) if i in (13, 14, 15) else c for i, c in enumerate(cols)]
    else:
        out = [cols[0] if i == 0 and name != 'menu' else recolor(c) for i, c in enumerate(cols)]
    with open(src, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n%d\n' % len(out))
        for c in out:
            f.write('%d %d %d\n' % c)
print('palettes recoloured')
