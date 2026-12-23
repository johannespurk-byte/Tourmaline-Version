#!/usr/bin/env python3
"""Tourmaline mugshots, version 2: a completely new mugshot design and the logos of eight more teams.

The mugshot screen (B_TRANSITION_MUGSHOT):
  - a black letterbox above and below
  - the opponent's band on top (its colour, chevrons pointing in the direction it comes from)
  - a steel divider with the VS emblem in the middle
  - the player's band below (green for him, pink for her: the two colours of tourmaline)
  - a name plate on each side: the opponent's class and name, the player's name

Writes (run from the repository root)
  graphics/battle_transitions/elite_four_bg.png, elite_four_bg_map.bin      the banner
  graphics/battle_transitions/<colour>_bg.pal                               26 colours
  graphics/battle_transitions/brendan_bg.pal, may_bg.pal                    the player's colours
  graphics/battle_transitions/mugshot_plate_opponent.png, _player.png       name plates (128x32)
  graphics/battle_transitions/mugshot_vs.png                                the VS emblem (64x32)
  graphics/battle_transitions/team_<team>.png/.bin/.pal                     eight team logos

Banner palette (BG palette 15):
  0 transparent, 1..4 steel (darkest first), 5..9 the opponent's colour (darkest first),
  10..14 the player's colour (darkest first), 15 white
Sprite palette of the plates and the VS emblem (built at runtime):
  0 transparent, 1 outline, 2 plate, 3 plate light, 4 text shadow, 5 white,
  6..10 the opponent's colour, 11..15 the player's colour
"""
import math
import struct
import sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont

D = 'graphics/battle_transitions/'
W, H = 256, 160
STEEL = [(12, 10, 18), (34, 32, 46), (62, 60, 80), (104, 102, 126)]
WHITE = (255, 255, 255)

COLORS = {
    # the 16 colours that were there already (new shades)
    'purple':     ((70, 10, 110), (226, 140, 255)),
    'green':      ((10, 92, 30), (150, 240, 120)),
    'pink':       ((150, 30, 100), (255, 180, 226)),
    'blue':       ((14, 36, 130), (120, 170, 255)),
    'yellow':     ((150, 120, 10), (255, 248, 130)),
    'brown':      ((70, 38, 16), (214, 156, 96)),
    'gold':       ((128, 80, 0), (255, 226, 100)),
    'silver':     ((80, 84, 96), (232, 236, 244)),
    'red':        ((110, 6, 14), (255, 110, 90)),
    'orange':     ((150, 50, 0), (255, 196, 90)),
    'white':      ((150, 154, 176), (255, 255, 255)),
    'black':      ((8, 8, 12), (88, 88, 104)),
    'light_blue': ((40, 120, 190), (196, 244, 255)),
    'dark_green': ((0, 44, 22), (60, 150, 86)),
    'bronze':     ((96, 52, 20), (232, 170, 104)),
    'platinum':   ((108, 112, 146), (246, 246, 255)),
    # 10 new colours
    'crimson':    ((80, 0, 16), (236, 60, 80)),
    'navy':       ((4, 12, 60), (70, 110, 210)),
    'teal':       ((0, 70, 76), (90, 226, 210)),
    'lime':       ((60, 110, 0), (220, 255, 110)),
    'magenta':    ((100, 0, 80), (255, 110, 220)),
    'violet':     ((44, 10, 80), (176, 110, 250)),
    'indigo':     ((24, 14, 90), (140, 130, 250)),
    'cyan':       ((0, 90, 130), (140, 250, 255)),
    'rose':       ((120, 30, 50), (255, 170, 176)),
    'sand':       ((130, 100, 50), (255, 240, 196)),
}
# the player: green for him, pink for her (the two colours of tourmaline)
PLAYER = {'brendan': ((16, 100, 70), (150, 250, 190)), 'may': ((150, 30, 90), (255, 176, 214))}


def shades(dark, light, n=5):
    return [tuple(round(d + (l - d) * (i / (n - 1)) ** 0.9) for d, l in zip(dark, light)) for i in range(n)]


def banner_palette(opp, player):
    return [(0, 0, 0)] + STEEL + shades(*opp) + shades(*player) + [WHITE]


def write_jasc(path, colors):
    colors = list(colors) + [(0, 0, 0)] * (16 - len(colors))
    out = ['JASC-PAL', '0100', '16'] + ['%d %d %d' % c for c in colors]
    open(path, 'w', newline='\r\n').write('\n'.join(out) + '\n')


# ------------------------------------------------------------------ the banner
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]

OPP_TOP, OPP_BOT = 14, 76          # opponent band rows (the sprite covers 12..76)
PLY_TOP, PLY_BOT = 84, 146         # player band rows (the sprite covers 82..146)


def band(img, top, bottom, first, direction):
    """A band in five shades: lighter at the top, dithered, with chevrons pointing in `direction`
    (+1 = right, -1 = left) and a soft glow line near the top."""
    h = bottom - top
    mid = (top + bottom) / 2
    for y in range(top, bottom):
        t = (y - top) / (h - 1)
        base = 3.6 - 3.2 * t                         # 3.6 (light) .. 0.4 (dark)
        for x in range(W):
            # chevrons: '>' (or '<'), 64 px apart, a wide and a thin stripe
            u = (x - direction * abs(y - mid) * 0.9) % 64
            if u < 14:
                lift = 1.0
            elif 20 <= u < 24:
                lift = 0.8
            else:
                lift = 0
            v = base + lift
            lvl = int(v)
            frac = v - lvl
            if frac * 16 > BAYER[y % 4][x % 4]:
                lvl += 1
            img[y][x] = first + max(0, min(4, lvl))
    # a glossy line two rows below the top edge
    for x in range(W):
        img[top][x] = first + 4
        img[top + 1][x] = first + 4 if (x + top) % 2 else 15


def draw_banner():
    img = [[0] * W for _ in range(H)]
    # letterbox
    for y in list(range(0, OPP_TOP - 2)) + list(range(PLY_BOT + 2, H)):
        for x in range(W):
            img[y][x] = 1
    # frame lines of the opponent band
    for x in range(W):
        img[OPP_TOP - 2][x] = 15
        img[OPP_TOP - 1][x] = 1
    band(img, OPP_TOP, OPP_BOT, 5, +1)
    # the steel divider (76..83): outline, white line, steel with rivets, white line, outline
    for x in range(W):
        img[76][x] = 1
        img[77][x] = 15
        for y in (78, 79, 80, 81):
            img[y][x] = 3 if y < 80 else 2
        if x % 16 == 7:
            img[79][x] = 4
            img[80][x] = 1
        img[82][x] = 15
        img[83][x] = 1
    band(img, PLY_TOP, PLY_BOT, 10, -1)
    for x in range(W):
        img[PLY_BOT][x] = 1
        img[PLY_BOT + 1][x] = 15
    return img


def to_tiles(img, w_tiles, h_tiles, dedupe=True):
    tiles, index, tmap = [], {}, []
    for ty in range(h_tiles):
        for tx in range(w_tiles):
            t = tuple(img[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
            if dedupe and t in index:
                tmap.append(index[t])
                continue
            index.setdefault(t, len(tiles))
            tmap.append(len(tiles))
            tiles.append(t)
    return tiles, tmap


def tiles_png(tiles, pal, path, cols=16):
    rows = (len(tiles) + cols - 1) // cols
    sheet = Image.new('P', (cols * 8, rows * 8), 0)
    px = sheet.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(i % cols) * 8 + x, (i // cols) * 8 + y] = t[y * 8 + x]
    flat = [v for c in pal for v in c]
    sheet.putpalette(flat + [0] * (768 - len(flat)))
    sheet.save(path, bits=4)


def save_banner(img):
    # tile 0 must be empty: put an empty tile first
    tiles, tmap = to_tiles(img, W // 8, H // 8)
    empty = tuple([0] * 64)
    if tiles[0] != empty:
        tiles.insert(0, empty)
        tmap = [t + 1 for t in tmap]
    print('banner:', len(tiles), 'tiles')
    assert len(tiles) <= 512, 'too many banner tiles'
    tiles_png(tiles, banner_palette(COLORS['purple'], PLAYER['brendan']), D + 'elite_four_bg.png')
    open(D + 'elite_four_bg_map.bin', 'wb').write(struct.pack('<%dH' % len(tmap), *[(15 << 12) | t for t in tmap]))


# ------------------------------------------------------------------ the name plates and the VS emblem
SPR_FIXED = [(0, 0, 0), (12, 10, 18), (30, 28, 42), (58, 56, 76), (20, 18, 30), WHITE]


def sprite_palette(opp, player):
    return SPR_FIXED + shades(*opp) + shades(*player)


def plate(mirror):
    """128x32. Opponent: flush with the left screen edge, slanted end on the right with two
    stripes. Player: the mirror image. Class strip on top (rows 2..12), name area below."""
    w, h = 128, 32
    img = [[0] * w for _ in range(h)]
    c = 6 if not mirror else 11            # first index of the colour ramp
    for y in range(h):
        edge = 112 - (y // 2)              # slanted right edge
        for x in range(w):
            if x > edge:
                continue
            if y == 0 or y == h - 1 or x == edge or x == edge - 1 and y % 2:
                v = 1
            elif y == 1:
                v = 5 if x % 4 else c + 4
            elif y <= 12:                  # class strip in the colour of the side
                v = c + 2 if y < 7 else c + 1
                if (x + y) % 2 == 0 and y in (11, 12):
                    v = c + 1 if y == 11 else c
            elif y == 13:
                v = 1
            elif y == 14:
                v = 3
            else:
                v = 2
            img[y][x] = v
        # two slanted stripes behind the end
        for k, col in ((6, c + 3), (12, c + 1)):
            for dx in range(3):
                x = edge + k + dx
                if 2 <= y <= h - 3 and x < w:
                    img[y][x] = col
    # a little accent triangle at the start of the name area
    for y in range(16, 29):
        for x in range(2, 2 + (6 - abs(y - 22)) // 2 + 1):
            img[y][x] = c + 3
    if mirror:
        img = [row[::-1] for row in img]
    return img


def heavy_font(size):
    f = ImageFont.truetype('/usr/share/fonts/adwaita-sans-fonts/AdwaitaSans-Regular.ttf', size)
    try:
        f.set_variation_by_axes([900])
    except Exception:
        try:
            f.set_variation_by_name('Black')
        except Exception:
            pass
    return f


def vs_emblem():
    """64x32: a bold, slanted V (opponent colour) and S (player colour), white rim, dark outline."""
    w, h = 64, 32
    S = 8
    glyph = [[0] * w for _ in range(h)]
    f = heavy_font(29 * S)
    for ch, val, cx in (('V', 1, 21), ('S', 2, 43)):
        big = Image.new('L', (w * S, h * S), 0)
        d = ImageDraw.Draw(big)
        l, t, r, b = d.textbbox((0, 0), ch, font=f)
        d.text((cx * S - (l + r) / 2, 16 * S - (t + b) / 2), ch, font=f, fill=255)
        big = big.filter(ImageFilter.MaxFilter(17))     # bolder
        # slant to the right (italic)
        big = big.transform(big.size, Image.AFFINE, (1, 0.28, -0.28 * 16 * S, 0, 1, 0), Image.BILINEAR)
        small = big.resize((w, h), Image.BOX)
        px = small.load()
        for y in range(h):
            for x in range(w):
                if px[x, y] > 110 and not glyph[y][x]:
                    glyph[y][x] = val
    img = [[0] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            g = glyph[y][x]
            if g:
                # gradient inside the letter: light on top
                k = 4 - min(3, (y * 4) // h)
                img[y][x] = (6 if g == 1 else 11) + k
    # white rim (one pixel around the letters), then the dark outline
    for col, src in ((5, lambda v: v >= 6), (1, lambda v: v in (5,) or v >= 6)):
        add = []
        for y in range(h):
            for x in range(w):
                if img[y][x]:
                    continue
                if any(0 <= y + dy < h and 0 <= x + dx < w and src(img[y + dy][x + dx])
                       for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0))):
                    add.append((y, x))
        for y, x in add:
            img[y][x] = col
    return img


def save_sprite(img, path, pal):
    h, w = len(img), len(img[0])
    im = Image.new('P', (w, h), 0)
    px = im.load()
    for y in range(h):
        for x in range(w):
            px[x, y] = img[y][x]
    flat = [v for c in pal for v in c]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(path, bits=4)


# ------------------------------------------------------------------ team logos (240x160 each)
def font(size, bold_italic=False):
    names = (['/usr/share/fonts/urw-base35/NimbusSans-BoldItalic.otf'] if bold_italic else []) + [
        '/usr/share/fonts/urw-base35/NimbusSans-Bold.otf', '/usr/share/fonts/urw-base35/NimbusSans-Bold.t1',
        '/usr/share/fonts/abattis-cantarell-vf-fonts/Cantarell-VF.otf']
    for f in names:
        try:
            return ImageFont.truetype(f, size)
        except OSError:
            continue
    raise SystemExit('no font')


def letter(d, ch, cx, cy, size, fill, outline, width=3, italic=False):
    f = font(size, italic)
    l, t, r, b = d.textbbox((0, 0), ch, font=f)
    x, y = cx - (l + r) / 2, cy - (t + b) / 2
    for dx in range(-width, width + 1):
        for dy in range(-width, width + 1):
            if dx * dx + dy * dy <= width * width:
                d.text((x + dx, y + dy), ch, font=f, fill=outline)
    d.text((x, y), ch, font=f, fill=fill)


def ring(d, cx, cy, r, w, fill, outline=1):
    d.ellipse([cx - r - 1, cy - r - 1, cx + r + 1, cy + r + 1], fill=outline)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=fill)
    d.ellipse([cx - r + w, cy - r + w, cx + r - w, cy + r - w], fill=outline)
    d.ellipse([cx - r + w + 1, cy - r + w + 1, cx + r - w - 1, cy + r - w - 1], fill=0)


def logo_rocket():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    ring(d, 120, 80, 74, 9, 2)
    d.arc([46, 6, 194, 154], 200, 340, fill=4, width=2)
    letter(d, 'R', 120, 82, 128, 3, 1, 4)
    letter(d, 'R', 117, 79, 128, 4, 3, 0)
    letter(d, 'R', 120, 82, 128, 3, 3, 0)
    return img


def logo_galactic():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    # an orbit, a planet and the G
    d.ellipse([10, 52, 230, 108], outline=1, width=7)
    d.ellipse([13, 55, 227, 105], outline=3, width=3)
    d.ellipse([60, 20, 180, 140], fill=1)
    d.ellipse([64, 24, 176, 136], fill=2)
    d.ellipse([70, 28, 160, 112], fill=3)
    d.ellipse([84, 34, 130, 70], fill=4)
    d.arc([10, 52, 230, 108], 180, 360, fill=1, width=7)    # orbit passes behind
    d.arc([13, 55, 227, 105], 0, 180, fill=5, width=3)       # and in front
    letter(d, 'G', 120, 82, 84, 6, 1, 3)
    return img


def logo_plasma():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    shield = [(120, 6), (186, 26), (180, 96), (120, 154), (60, 96), (54, 26)]
    d.polygon(shield, fill=1)
    inner = [(120, 14), (178, 32), (172, 94), (120, 144), (68, 94), (62, 32)]
    d.polygon(inner, fill=2)
    d.polygon([(120, 14), (178, 32), (172, 94), (120, 144)], fill=3)     # right half lighter
    d.line([(120, 14), (120, 144)], fill=5, width=2)
    letter(d, 'P', 118, 74, 96, 6, 1, 4)
    # lightning stroke
    d.polygon([(150, 40), (132, 84), (148, 84), (128, 130), (166, 74), (150, 74), (168, 40)], fill=5, outline=1)
    return img


def logo_flare():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    cx, cy = 120, 82
    for k in range(10):                       # curved flame tongues around a ring
        a = 2 * math.pi * k / 10 - math.pi / 2
        pts = []
        for s in range(9):
            r = 36 + s * 5
            off = 0.32 * (1 - s / 8) + 0.06 * math.sin(s)
            pts.append((cx + r * math.cos(a + off * 0.6 + s * 0.04), cy + r * math.sin(a + off * 0.6 + s * 0.04)))
        back = []
        for s in range(8, -1, -1):
            r = 36 + s * 4
            back.append((cx + r * math.cos(a - 0.3 + s * 0.06), cy + r * math.sin(a - 0.3 + s * 0.06)))
        d.polygon(pts + back, fill=3 if k % 2 else 4, outline=1)
    ring(d, cx, cy, 40, 7, 5)
    d.ellipse([cx - 31, cy - 31, cx + 31, cy + 31], fill=2)
    letter(d, 'F', cx, cy + 1, 52, 6, 1, 3, italic=True)
    return img


def logo_skull():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    # crossed bars behind
    for (x0, y0, x1, y1) in ((40, 20, 200, 146), (200, 20, 40, 146)):
        d.line([(x0, y0), (x1, y1)], fill=1, width=22)
        d.line([(x0, y0), (x1, y1)], fill=3, width=14)
        for (x, y) in ((x0, y0), (x1, y1)):
            d.ellipse([x - 14, y - 14, x + 14, y + 14], fill=1)
            d.ellipse([x - 10, y - 10, x + 10, y + 10], fill=3)
    # the skull
    d.ellipse([70, 18, 170, 112], fill=1)
    d.ellipse([74, 22, 166, 108], fill=5)
    d.rectangle([90, 96, 150, 136], fill=1)
    d.rectangle([94, 96, 146, 132], fill=5)
    d.ellipse([84, 52, 114, 84], fill=1)        # eyes
    d.ellipse([126, 52, 156, 84], fill=1)
    d.polygon([(120, 86), (112, 100), (128, 100)], fill=1)       # nose
    for x in (104, 116, 128, 140):              # teeth
        d.line([(x, 112), (x, 132)], fill=1, width=2)
    d.arc([80, 26, 150, 80], 200, 280, fill=6, width=3)         # shine
    return img


def logo_yell():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    cx, cy = 120, 80
    pts = []
    for k in range(32):                          # a spiky shout bubble
        a = 2 * math.pi * k / 32
        r = 76 if k % 2 == 0 else 54
        pts.append((cx + r * math.cos(a) * 1.25, cy + r * math.sin(a)))
    d.polygon(pts, fill=1)
    inner = [(cx + (x - cx) * 0.9, cy + (y - cy) * 0.9) for x, y in pts]
    d.polygon(inner, fill=3)
    d.ellipse([cx - 52, cy - 46, cx + 52, cy + 46], fill=2)
    letter(d, 'Y', cx, cy + 2, 96, 1, 6, 3, italic=True)
    for k, (x, y) in enumerate(((40, 24), (204, 30), (30, 132), (208, 128))):   # little sparks
        d.polygon([(x, y - 8), (x + 3, y - 2), (x + 9, y), (x + 3, y + 2), (x, y + 8), (x - 3, y + 2), (x - 9, y),
                   (x - 3, y - 2)], fill=5, outline=1)
    return img


def logo_aether():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    cx, cy = 120, 80
    for k in range(6):                           # six petals
        a = 2 * math.pi * k / 6 - math.pi / 2
        px, py = cx + 42 * math.cos(a), cy + 42 * math.sin(a)
        d.ellipse([px - 30, py - 30, px + 30, py + 30], fill=1)
    for k in range(6):
        a = 2 * math.pi * k / 6 - math.pi / 2
        px, py = cx + 42 * math.cos(a), cy + 42 * math.sin(a)
        d.ellipse([px - 27, py - 27, px + 27, py + 27], fill=5 if k % 2 else 4)
    hexagon = [(cx + 34 * math.cos(2 * math.pi * k / 6), cy + 34 * math.sin(2 * math.pi * k / 6)) for k in range(6)]
    d.polygon(hexagon, fill=1)
    hexagon = [(cx + 30 * math.cos(2 * math.pi * k / 6), cy + 30 * math.sin(2 * math.pi * k / 6)) for k in range(6)]
    d.polygon(hexagon, fill=2)
    d.ellipse([cx - 14, cy - 14, cx + 14, cy + 14], fill=6, outline=1)
    d.ellipse([cx - 6, cy - 6, cx + 6, cy + 6], fill=3)
    return img


def logo_cosmos():
    img = Image.new('P', (240, 160), 0)
    d = ImageDraw.Draw(img)
    cx, cy = 120, 80
    ring(d, cx, cy, 72, 6, 4)
    d.ellipse([cx - 58, cy - 58, cx + 58, cy + 58], fill=1)
    d.ellipse([cx - 55, cy - 55, cx + 55, cy + 55], fill=2)
    pts = []
    for k in range(10):                          # a five-pointed star
        a = 2 * math.pi * k / 10 - math.pi / 2
        r = 50 if k % 2 == 0 else 21
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    d.polygon(pts, fill=5, outline=1)
    small = [(cx + (x - cx) * 0.55, cy + (y - cy) * 0.55 - 2) for x, y in pts]
    d.polygon(small, fill=6)
    d.ellipse([cx + 52, cy - 70, cx + 70, cy - 52], fill=4, outline=1)       # a little moon
    d.arc([cx - 100, cy - 30, cx + 100, cy + 30], 160, 380, fill=3, width=3)  # orbit
    return img


TEAMS = {
    'rocket':   (logo_rocket, [(0, 0, 0), (16, 8, 10), (90, 10, 20), (200, 20, 34), (255, 110, 110), (255, 200, 200), WHITE]),
    'galactic': (logo_galactic, [(0, 0, 0), (8, 22, 30), (24, 80, 96), (60, 160, 170), (150, 230, 230), (230, 255, 255), WHITE]),
    'plasma':   (logo_plasma, [(0, 0, 0), (8, 10, 30), (34, 46, 120), (70, 100, 190), (140, 170, 240), (230, 240, 255), WHITE]),
    'flare':    (logo_flare, [(0, 0, 0), (30, 6, 0), (150, 24, 0), (236, 90, 20), (255, 160, 40), (255, 220, 120), WHITE]),
    'skull':    (logo_skull, [(0, 0, 0), (12, 12, 16), (50, 50, 60), (110, 110, 124), (180, 180, 196), (236, 236, 244), WHITE]),
    'yell':     (logo_yell, [(0, 0, 0), (16, 10, 16), (60, 20, 50), (230, 60, 150), (255, 140, 200), (255, 220, 240), WHITE]),
    'aether':   (logo_aether, [(0, 0, 0), (40, 60, 80), (90, 200, 220), (250, 210, 90), (220, 236, 246), (255, 255, 255), (255, 250, 220)]),
    'cosmos':   (logo_cosmos, [(0, 0, 0), (8, 10, 30), (24, 30, 80), (120, 130, 200), (214, 170, 60), (255, 220, 110), WHITE]),
}


def save_logo(img, pal, name):
    w, h = img.size
    px = img.load()
    tiles, index, tmap = [tuple([0] * 64)], {tuple([0] * 64): 0}, []
    for ty in range(32):
        for tx in range(32):
            if tx < w // 8 and ty < h // 8:
                t = tuple(px[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8))
            else:
                t = tuple([0] * 64)
            if t not in index:
                index[t] = len(tiles)
                tiles.append(t)
            tmap.append(index[t])
    tiles_png(tiles, pal, D + 'team_' + name + '.png')
    open(D + 'team_' + name + '.bin', 'wb').write(struct.pack('<1024H', *[(15 << 12) | t for t in tmap]))
    write_jasc(D + 'team_' + name + '.pal', pal)
    print('team_' + name, len(tiles), 'tiles')
    assert len(tiles) <= 512


# ------------------------------------------------------------------ preview
def render_mugshot(banner, opp, player, opp_name='purple'):
    pal = banner_palette(COLORS[opp], PLAYER[player])
    spal = sprite_palette(COLORS[opp], PLAYER[player])
    out = Image.new('RGB', (240, 160))
    for y in range(160):
        for x in range(240):
            v = banner[y][x]
            out.putpixel((x, y), pal[v] if v else (90, 120, 90))
    def blit(img, x0, y0):
        for y, row in enumerate(img):
            for x, v in enumerate(row):
                if v and 0 <= x0 + x < 240 and 0 <= y0 + y < 160:
                    out.putpixel((x0 + x, y0 + y), spal[v])
    blit(plate(False), 0, 44)
    blit(plate(True), 112, 114)
    blit(vs_emblem(), 88, 64)
    return out


def preview(path):
    banner = draw_banner()
    names = list(COLORS)
    out = Image.new('RGB', (240 * 4, 160 * 2 + 160 * 2 + 40 * 7), (40, 40, 40))
    for k, (c, p) in enumerate((('purple', 'brendan'), ('crimson', 'may'), ('teal', 'brendan'), ('gold', 'may'))):
        out.paste(render_mugshot(banner, c, p), ((k % 4) * 240, 0))
    for k, (c, p) in enumerate((('navy', 'may'), ('black', 'brendan'), ('magenta', 'brendan'), ('sand', 'may'))):
        out.paste(render_mugshot(banner, c, p), ((k % 4) * 240, 160))
    for k, (name, (fn, pal)) in enumerate(TEAMS.items()):
        lg = fn()
        lg.putpalette([v for c in pal for v in c] + [0] * (768 - 3 * len(pal)))
        rgb = lg.convert('RGB')
        out.paste(rgb, ((k % 4) * 240, 320 + (k // 4) * 160))
    # colour swatches
    for k, name in enumerate(names):
        for i, c in enumerate(shades(*COLORS[name])):
            for y in range(30):
                for x in range(18):
                    out.putpixel(((k % 10) * 96 + i * 18 + x, 640 + (k // 10) * 40 + y), c)
    out.save(path)
    render_mugshot(banner, 'crimson', 'brendan').resize((720, 480), Image.NEAREST).save(path.replace('.png', '_zoom.png'))


if __name__ == '__main__':
    banner = draw_banner()
    save_banner(banner)
    for name, ends in COLORS.items():
        write_jasc(D + name + '_bg.pal', banner_palette(ends, PLAYER['brendan']))
    for name, ends in PLAYER.items():
        write_jasc(D + name + '_bg.pal', shades(*ends) + [WHITE])
    spal = sprite_palette(COLORS['purple'], PLAYER['brendan'])
    save_sprite(plate(False), D + 'mugshot_plate_opponent.png', spal)
    save_sprite(plate(True), D + 'mugshot_plate_player.png', spal)
    save_sprite(vs_emblem(), D + 'mugshot_vs.png', spal)
    write_jasc(D + 'mugshot_plate.pal', spal)
    for name, (fn, pal) in TEAMS.items():
        save_logo(fn(), pal, name)
    if len(sys.argv) > 1:
        preview(sys.argv[1])
