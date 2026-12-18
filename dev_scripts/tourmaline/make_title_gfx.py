"""Generate the Tourmaline title screen graphics.

Run from the repository root:  python3 dev_scripts/tourmaline/make_title_gfx.py [preview_dir]

Writes:
  graphics/title_screen/eternatus.png / eternatus.bin   BG0: sky + Eternatus silhouette
  graphics/title_screen/eternatus_and_clouds.pal         BG palette 14 (shared with clouds.png)
  graphics/title_screen/tourmaline_version.png           version banner sprite (192x32, 8bpp)
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(__file__))
from gfxlib import scale3x, make_tilemap, write_jasc, gba, indexed, bayer  # noqa: E402

G = 'graphics/title_screen/'

# ---------------------------------------------------------------- palette 14
# Indices 2 and 12 are used by clouds.png, 15 is animated by the title screen code
# (the glowing markings), 0 is transparent.
SKY = [(14, 6, 38), (26, 8, 58), (42, 10, 78), (62, 12, 94),
       (88, 16, 104), (118, 20, 104), (150, 28, 98), (184, 40, 92)]
PAL14 = [
    (0, 0, 0),          # 0  transparent
    (136, 16, 48),      # 1  dim red (static parts of the head)
    (255, 200, 232),    # 2  cloud highlight
    *SKY,               # 3..10 sky, top to bottom
    (18, 6, 30),        # 11 silhouette
    (224, 88, 160),     # 12 cloud
    (64, 30, 110),      # 13 silhouette rim light
    (255, 224, 240),    # 14 core
    (248, 48, 96),      # 15 glowing markings (animated)
]
PAL14 = [gba(c) for c in PAL14]


def sky_index(x, y, h=160):
    v = y / (h - 1) * (len(SKY) - 1)
    lvl = int(v)
    if v - lvl > bayer(x, y) and lvl < len(SKY) - 1:
        lvl += 1
    return 3 + lvl


def eternatus_layer():
    src = Image.open('graphics/pokemon/eternatus/front.png')
    # map the battle sprite's colors to the title palette
    remap = {0: 0,
             1: 11, 3: 11, 7: 11,        # dark body / outline
             2: 11, 9: 13,               # purple armor
             5: 1, 6: 1,                 # dark reds stay dim
             4: 15, 10: 15, 8: 15,       # bright reds glow
             11: 14, 12: 14, 13: 14, 14: 15}
    small = Image.new('P', src.size)
    small.putpalette(src.getpalette())
    sp, dp = src.load(), small.load()
    for y in range(src.height):
        for x in range(src.width):
            dp[x, y] = remap.get(sp[x, y], 11)
    big = scale3x(small)
    # rim light: silhouette pixels next to the sky get the lighter purple
    bp = big.load()
    W, H = big.size
    rim = []
    for y in range(H):
        for x in range(W):
            if bp[x, y] == 11:
                for dx, dy in ((-1, 0), (1, 0), (0, -1)):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < W and 0 <= ny < H and bp[nx, ny] == 0:
                        rim.append((x, y))
                        break
    for x, y in rim:
        bp[x, y] = 13
    return big


def build_bg():
    img = indexed((240, 160), PAL14)
    p = img.load()
    for y in range(160):
        for x in range(240):
            p[x, y] = sky_index(x, y)
    et = eternatus_layer()
    ep = et.load()
    ox, oy = 24, -6
    for y in range(et.height):
        for x in range(et.width):
            c = ep[x, y]
            sx, sy = x + ox, y + oy
            if c and 0 <= sx < 240 and 0 <= sy < 160:
                p[sx, sy] = c
    return img


# ---------------------------------------------------------------- banner
BANNER_PAL = [gba(c) for c in [
    (255, 0, 255),      # 0 transparent
    (26, 8, 34),        # 1 outline
    (255, 236, 246),    # 2 highlight
    (255, 170, 214),    # 3 light pink
    (240, 96, 168),     # 4 pink
    (196, 40, 120),     # 5 deep pink
    (120, 24, 96),      # 6 magenta shadow
    (64, 200, 136),     # 7 green
    (24, 136, 96),      # 8 dark green
    (12, 80, 64),       # 9 deep green
    (176, 248, 208),    # 10 mint highlight
    (70, 20, 60),       # 11 drop shadow
]]


def find_font():
    for f in ['/usr/share/fonts/google-noto-vf/NotoSans[wght].ttf',
              '/usr/share/fonts/adwaita-sans-fonts/AdwaitaSans-Regular.ttf']:
        if os.path.exists(f):
            return f
    raise SystemExit('no font found')


def build_banner():
    W, H, S = 192, 32, 4
    font = ImageFont.truetype(find_font(), 30 * S)
    try:
        font.set_variation_by_axes([900])
    except Exception:
        pass
    text = 'TOURMALINE'
    # render big, then shrink to fit 184 x 20 pixels
    tmp = Image.new('L', (W * S * 2, H * S * 2), 0)
    d = ImageDraw.Draw(tmp)
    d.text((10, 10), text, font=font, fill=255)
    tmp = tmp.crop(tmp.getbbox())
    tw, th = 176, 19
    glyphs = tmp.resize((tw, th), Image.LANCZOS).point(lambda v: 255 if v > 110 else 0)
    img = indexed((W, H), BANNER_PAL)
    p = img.load()
    gx, gy = (W - tw) // 2, 5
    gp = glyphs.load()
    inside = set()
    for y in range(th):
        for x in range(tw):
            if gp[x, y]:
                inside.add((x + gx, y + gy))
    # drop shadow, then outline
    for (x, y) in inside:
        for dx, dy in ((1, 2), (2, 2), (0, 2), (2, 1)):
            q = (x + dx, y + dy)
            if q not in inside and 0 <= q[0] < W and 0 <= q[1] < H:
                p[q] = 11
    for (x, y) in inside:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                q = (x + dx, y + dy)
                if q not in inside and 0 <= q[0] < W and 0 <= q[1] < H:
                    p[q] = 1
    # watermelon tourmaline: pink on top, green at the bottom, white rim on top
    for (x, y) in inside:
        t = (y - gy) / (th - 1)
        if (x, y - 1) not in inside:
            c = 2
        elif t < 0.18:
            c = 3
        elif t < 0.40:
            c = 4
        elif t < 0.56:
            c = 5 if bayer(x, y) > (t - 0.40) / 0.16 else 6
        elif t < 0.62:
            c = 10
        elif t < 0.80:
            c = 7
        else:
            c = 8 if bayer(x, y) > (t - 0.80) / 0.2 else 9
        p[x, y] = c
    return img


def preview(bg, banner, out):
    rgb = bg.convert('RGBA')
    # clouds, 6/16 alpha like the game
    from render import render_bg  # optional helper in the scratch dir
    cl = render_bg(G + 'clouds.png', G + 'clouds.bin', pal_override=PAL14)
    cl.putalpha(cl.getchannel('A').point(lambda a: a * 6 // 16))
    rgb.alpha_composite(cl.crop((0, 0, 240, 160)))
    logo = Image.open(G + 'pokemon_logo.png').convert('RGBA')
    lp = logo.load()
    key = lp[0, 0]
    for y in range(logo.height):
        for x in range(logo.width):
            if lp[x, y] == key:
                lp[x, y] = (0, 0, 0, 0)
    rgb.alpha_composite(logo.crop((0, 0, 211, 64)), (29, 0))
    b = banner.convert('RGBA')
    bpx = b.load()
    for y in range(b.height):
        for x in range(b.width):
            if banner.getpixel((x, y)) == 0:
                bpx[x, y] = (0, 0, 0, 0)
    rgb.alpha_composite(b, (BANNER_X - 96, BANNER_Y - 16))
    ps = Image.open(G + 'press_start.png').convert('RGBA')
    pp = ps.load()
    k = pp[0, 0]
    for y in range(ps.height):
        for x in range(ps.width):
            if pp[x, y] == k:
                pp[x, y] = (0, 0, 0, 0)
    rgb.alpha_composite(ps.crop((0, 0, 160, 8)), (128 - 64 + 4, 108 - 4))
    rgb.alpha_composite(ps.crop((0, 8, 160, 16)), (128 - 64 + 4, 148 - 4))
    rgb.resize((480, 320), Image.NEAREST).save(out)


BANNER_X, BANNER_Y = 120, 70

if __name__ == '__main__':
    bg = build_bg()
    sheet, tmap, n = make_tilemap(bg, 14, max_tiles=511)
    print('eternatus tiles:', n)
    sheet.save(G + 'eternatus.png')
    open(G + 'eternatus.bin', 'wb').write(tmap)
    write_jasc(G + 'eternatus_and_clouds.pal', PAL14)
    banner = build_banner()
    banner.save(G + 'tourmaline_version.png')
    if len(sys.argv) > 1:
        bg.convert('RGB').resize((480, 320), Image.NEAREST).save(sys.argv[1] + '/t_bg.png')
        banner.convert('RGB').resize((768, 128), Image.NEAREST).save(sys.argv[1] + '/t_banner.png')
        sys.path.insert(0, sys.argv[1] + '/..')
        preview(bg, banner, sys.argv[1] + '/t_preview.png')
