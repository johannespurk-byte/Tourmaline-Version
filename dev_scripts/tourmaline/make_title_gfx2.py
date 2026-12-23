"""Tourmaline title screen, second version: dark night sky, the Tourmaline crystal in the middle,
Eternatus on the left and Calyrex on the right.

Run from the repository root:  python3 dev_scripts/tourmaline/make_title_gfx2.py [preview_dir]

Writes:
  graphics/title_screen/eternatus.png / eternatus.bin   BG0 (palettes 14 and 15)
  graphics/title_screen/eternatus_and_clouds.pal         BG palette 14 (shared with clouds.png)
  graphics/title_screen/calyrex_crystal.pal              BG palette 15
  graphics/title_screen/press_start.png                  "PRESS START" + copyright
  graphics/title_screen/press_start_de.png               "DRÜCKE START" + copyright
"""
import os
import random
import struct
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
from gfxlib import write_jasc, gba, bayer  # noqa: E402

G = 'graphics/title_screen/'
W, H = 240, 160

# ---------------------------------------------------------------- colors
# virtual color names -> RGB
C = {
    'sky0': (4, 2, 12), 'sky1': (10, 5, 26), 'sky2': (20, 9, 42), 'sky3': (36, 14, 62),
    'star': (200, 212, 255),
    'pd': (150, 24, 88), 'pl': (248, 120, 184), 'gr': (32, 168, 112), 'wh': (255, 236, 246),
    # Eternatus (palette 14)
    'e_red': (136, 16, 48), 'e_body': (8, 3, 16), 'e_rim': (84, 36, 132), 'e_glow': (248, 48, 96),
    'mist_hi': (110, 70, 150), 'mist': (60, 30, 90),
    # Calyrex (palette 15)
    'c_out': (8, 10, 24), 'c_dg': (14, 70, 60), 'c_g': (30, 122, 104),
    'c_li': (196, 198, 222), 'c_mid': (104, 96, 156), 'c_glow': (110, 230, 255),
}
SHARED = ['sky0', 'sky1', 'sky2', 'sky3', 'star', 'pd', 'pl', 'gr', 'wh']
# Index 2 and 12 of palette 14 are the clouds, 15 is the animated red glow, 14 the crystal light.
PAL14 = [None, 'e_red', 'mist_hi', 'sky0', 'sky1', 'sky2', 'sky3', 'star',
         'e_body', 'e_rim', 'pd', 'pl', 'mist', 'gr', 'wh', 'e_glow']
# 9 is the crystal light (animated), 15 the animated Calyrex glow
PAL15 = [None, 'sky0', 'sky1', 'sky2', 'sky3', 'star', 'pd', 'pl', 'gr', 'wh',
         'c_out', 'c_dg', 'c_g', 'c_li', 'c_mid', 'c_glow']


def rgb_list(pal):
    return [gba(C[n]) if n else (0, 0, 0) for n in pal]


# ---------------------------------------------------------------- pixel art helpers
def scale2x(grid):
    """EPX / Scale2x of a 2D list of values (None = empty)."""
    h, w = len(grid), len(grid[0])

    def g(x, y):
        return grid[min(max(y, 0), h - 1)][min(max(x, 0), w - 1)]
    out = [[None] * (w * 2) for _ in range(h * 2)]
    for y in range(h):
        for x in range(w):
            P = g(x, y)
            A, B, Cc, D = g(x, y - 1), g(x + 1, y), g(x - 1, y), g(x, y + 1)
            e0 = e1 = e2 = e3 = P
            if Cc == A and Cc != D and A != B:
                e0 = A
            if A == B and A != Cc and B != D:
                e1 = B
            if D == Cc and D != B and Cc != A:
                e2 = Cc
            if B == D and B != A and D != Cc:
                e3 = D
            out[y * 2][x * 2], out[y * 2][x * 2 + 1] = e0, e1
            out[y * 2 + 1][x * 2], out[y * 2 + 1][x * 2 + 1] = e2, e3
    return out


def sprite_grid(path, remap, flip=False):
    im = Image.open(path)
    p = im.load()
    grid = []
    for y in range(im.height):
        row = []
        for x in range(im.width):
            sx = im.width - 1 - x if flip else x
            v = p[sx, y]
            row.append(remap.get(v, None) if v else None)
        grid.append(row)
    return grid


def add_rim(grid, body, rim, sides=((-1, 0), (0, -1), (1, 0))):
    h, w = len(grid), len(grid[0])
    marks = []
    for y in range(h):
        for x in range(w):
            if grid[y][x] == body:
                for dx, dy in sides:
                    nx, ny = x + dx, y + dy
                    if not (0 <= nx < w and 0 <= ny < h) or grid[ny][nx] is None:
                        marks.append((x, y))
                        break
    for x, y in marks:
        grid[y][x] = rim


def paste(canvas, grid, ox, oy):
    for y, row in enumerate(grid):
        for x, v in enumerate(row):
            sx, sy = x + ox, y + oy
            if v is not None and 0 <= sx < W and 0 <= sy < H:
                canvas[sy][sx] = v


# ---------------------------------------------------------------- scene
def sky(x, y):
    v = y / (H - 1) * 3.0
    lvl = int(v)
    if v - lvl > bayer(x, y) and lvl < 3:
        lvl += 1
    return 'sky%d' % lvl


CX = 120          # crystal center
TOP = 84          # crystal tip


def crystal_pixel(x, y):
    """Return the crystal color at (x, y) or None. A hexagonal tourmaline prism, pink with a
    green base (watermelon tourmaline), with two small shards at its foot."""
    def prism(cx, top, half, shoulder, face):
        dx = x - cx
        if y < top or abs(dx) > half:
            return None
        if y < top + shoulder and abs(dx) > (y - top) * half / shoulder:
            return None
        green_from = top + int((H - top) * 0.62)
        green = y >= green_from + ((x * 7 + y * 3) % 3)
        if abs(dx) <= 1 and y > top + 3 and (y // 9) % 3 != 2:
            return 'wh'                                       # light streak
        if dx == -half or (y < top + shoulder and dx < 0 and abs(dx) >= (y - top) * half / shoulder - 1):
            return 'wh' if not green else 'gr'               # lit left edge
        if dx < -face:                                        # left face, in shadow
            if green:
                return 'gr' if bayer(x, y) < 0.6 else 'sky3'
            return 'pd'
        if dx > face:                                         # right face
            if green:
                return 'gr' if bayer(x, y) < 0.5 else 'sky3'
            return 'pd' if bayer(x, y) < 0.5 else 'pl'
        if y < top + shoulder and dx < 0:
            return 'wh' if (x + y) % 2 == 0 else 'pl'
        return 'gr' if green else 'pl'

    for args in ((CX, TOP, 15, 13, 5), (CX - 23, 110, 8, 9, 2), (CX + 23, 118, 7, 8, 2)):
        c = prism(*args)
        if c:
            return c
    return None


def halo(x, y, base):
    """Lighten the sky around the crystal."""
    d = ((x - CX) ** 2 / 1.4 + (y - 118) ** 2 / 2.2) ** 0.5
    if d > 62:
        return base
    lvl = int(base[3])
    boost = 2 if d < 34 else 1
    if d > 48 and bayer(x, y) > 0.5:
        boost -= 1
    return 'sky%d' % min(3, lvl + boost)


ETERNATUS_REMAP = {1: 'e_body', 3: 'e_body', 7: 'e_body', 2: 'e_body', 9: 'e_rim',
                   5: 'e_red', 6: 'e_red', 4: 'e_glow', 10: 'e_glow', 8: 'e_glow',
                   11: 'wh', 12: 'wh', 13: 'wh', 14: 'e_glow', 15: 'e_body'}
CALYREX_REMAP = {7: 'c_out', 13: 'c_out', 1: 'c_out', 3: 'c_dg', 4: 'c_g', 6: 'c_g',
                 8: 'c_li', 9: 'c_li', 11: 'c_li', 2: 'c_li', 5: 'c_mid', 12: 'c_mid',
                 10: 'c_mid', 14: 'c_mid', 15: 'c_out'}


def build_scene():
    canvas = [[halo(x, y, sky(x, y)) for x in range(W)] for y in range(H)]
    rnd = random.Random(7)
    stars = 0
    while stars < 34:
        x, y = rnd.randrange(2, W - 2), rnd.randrange(2, 104)
        if abs(x - CX) < 40:
            continue
        canvas[y][x] = 'star'
        if stars % 6 == 0:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                canvas[y + dy][x + dx] = 'star' if stars % 12 == 0 else canvas[y + dy][x + dx]
        stars += 1
    et = scale2x(sprite_grid('graphics/pokemon/eternatus/front.png', ETERNATUS_REMAP, flip=True))
    add_rim(et, 'e_body', 'e_rim')
    paste(canvas, et, -26, 30)
    cal = scale2x(sprite_grid('graphics/pokemon/calyrex/front.png', CALYREX_REMAP))
    add_rim(cal, 'c_out', 'c_glow', sides=((-1, 0), (0, -1)))
    paste(canvas, cal, 132, 36)
    crys = set()
    for y in range(H):
        for x in range(W):
            c = crystal_pixel(x, y)
            if c:
                canvas[y][x] = c
                crys.add((x, y))
    for (x, y) in crys:
        for dx, dy in ((1, 0), (-1, 0), (0, -1)):
            q = (x + dx, y + dy)
            if q not in crys and 0 <= q[0] < W and 0 <= q[1] < H and canvas[q[1]][q[0]].startswith('sky'):
                canvas[q[1]][q[0]] = 'sky0'
    # sparkles around the crystal
    for (x, y, big) in ((96, 88, 1), (146, 96, 0), (104, 70, 0), (138, 76, 1), (84, 100, 0), (156, 108, 0)):
        canvas[y][x] = 'wh'
        if big:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                canvas[y + dy][x + dx] = 'pl'
    return canvas


# ---------------------------------------------------------------- tiles
def build_bg(canvas):
    idx14 = {n: i for i, n in enumerate(PAL14) if n}
    idx15 = {n: i for i, n in enumerate(PAL15) if n}
    tiles = [tuple([0] * 64)]
    lookup = {tiles[0]: (0, 0, 0)}
    entries = [0] * (32 * 32)
    pal_of = [[0] * 30 for _ in range(20)]
    for ty in range(20):
        for tx in range(30):
            names = [canvas[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8)]
            use15 = any(n.startswith('c_') for n in names)
            if use15 and any(n.startswith('e_') for n in names):
                raise SystemExit('tile %d,%d needs both palettes' % (tx, ty))
            table = idx15 if use15 else idx14
            t = tuple(table[n] for n in names)
            if t in lookup:
                i, hf, vf = lookup[t]
            else:
                i, hf, vf = len(tiles), 0, 0
                tiles.append(t)
                lookup[t] = (i, 0, 0)
                lookup.setdefault(tuple(t[y * 8 + 7 - x] for y in range(8) for x in range(8)), (i, 1, 0))
                lookup.setdefault(tuple(t[(7 - y) * 8 + x] for y in range(8) for x in range(8)), (i, 0, 1))
                lookup.setdefault(tuple(t[(7 - y) * 8 + 7 - x] for y in range(8) for x in range(8)), (i, 1, 1))
            pal = 15 if use15 else 14
            pal_of[ty][tx] = pal
            entries[ty * 32 + tx] = i | (hf << 10) | (vf << 11) | (pal << 12)
    if len(tiles) > 511:
        raise SystemExit('too many tiles: %d' % len(tiles))
    sheet = Image.new('P', (128, ((len(tiles) + 15) // 16) * 8))
    pal = []
    for c in rgb_list(PAL14):
        pal += list(c)
    sheet.putpalette(pal + [0] * (768 - len(pal)))
    sp = sheet.load()
    for i, t in enumerate(tiles):
        for j, c in enumerate(t):
            sp[(i % 16) * 8 + j % 8, (i // 16) * 8 + j // 8] = c
    return sheet, struct.pack('<1024H', *entries), len(tiles)


# ---------------------------------------------------------------- "PRESS START"
FONT = {
    'A': ['.###.', '#...#', '#####', '#...#', '#...#'],
    'C': ['.####', '#....', '#....', '#....', '.####'],
    'D': ['####.', '#...#', '#...#', '#...#', '####.'],
    'E': ['#####', '#....', '####.', '#....', '#####'],
    'K': ['#...#', '#..#.', '###..', '#..#.', '#...#'],
    'P': ['####.', '#...#', '####.', '#....', '#....'],
    'R': ['####.', '#...#', '####.', '#..#.', '#...#'],
    'S': ['.####', '#....', '.###.', '....#', '####.'],
    'T': ['#####', '..#..', '..#..', '..#..', '..#..'],
    'U': ['#...#', '#...#', '#...#', '#...#', '.###.'],
    ' ': ['...', '...', '...', '...', '...'],
}
ROW_COLOR = [5, 5, 4, 3, 3]


def text_strip(text):
    """160x8 strip in the press_start.png palette (1 outline, 5..3 white to grey)."""
    cells = {}
    x = 0
    for ch in text:
        umlaut = ch == 'Ü'
        g = FONT['U' if umlaut else ch]
        for r, line in enumerate(g):
            for c, v in enumerate(line):
                if v == '#':
                    cells[(x + c, 2 + r)] = ROW_COLOR[r]
        if umlaut:
            cells[(x + 1, 1)] = 5
            cells[(x + 3, 1)] = 5
            for r in range(2, 3):
                for c in (0, 4):
                    cells.pop((x + c, 2), None)
        x += len(g[0]) + 2
    width = x - 2
    off = 80 - width // 2
    img = [[0] * 160 for _ in range(8)]
    for (cx, cy), v in cells.items():
        img[cy][cx + off] = v
    for (cx, cy) in cells:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                nx, ny = cx + off + dx, cy + dy
                if 0 <= nx < 160 and 0 <= ny < 8 and img[ny][nx] == 0:
                    img[ny][nx] = 1
    return img


def put_strip(img, strip, first_tile):
    p = img.load()
    for k in range(20):
        t = first_tile + k
        tx, ty = (t % 20) * 8, (t // 20) * 8
        for y in range(8):
            for x in range(8):
                p[tx + x, ty + y] = strip[y][k * 8 + x]


def build_press_start(src, text):
    img = src.copy()
    put_strip(img, text_strip(text), 1)
    return img


# ---------------------------------------------------------------- preview
def preview(canvas, out):
    img = Image.new('RGBA', (W, H))
    p = img.load()
    for y in range(H):
        for x in range(W):
            p[x, y] = C[canvas[y][x]] + (255,)
    logo = Image.open(G + 'pokemon_logo.png').convert('RGBA')
    lp = logo.load()
    key = lp[0, 0]
    for y in range(logo.height):
        for x in range(logo.width):
            if lp[x, y] == key:
                lp[x, y] = (0, 0, 0, 0)
    img.alpha_composite(logo.crop((0, 0, 211, 64)), (29, 0))
    ban = Image.open(G + 'tourmaline_version.png')
    b = ban.convert('RGBA')
    bp = b.load()
    for y in range(b.height):
        for x in range(b.width):
            if ban.getpixel((x, y)) == 0:
                bp[x, y] = (0, 0, 0, 0)
    img.alpha_composite(b, (32, 50))
    for name, oy in (('press_start_de.png', 104), ):
        ps = Image.open(G + name)
        strip = Image.new('P', (160, 16))
        strip.putpalette(ps.getpalette())
        sp, pp = strip.load(), ps.load()
        for k in range(20):
            for row, first in ((0, 1), (1, 21)):
                t = first + k
                for y in range(8):
                    for x in range(8):
                        sp[k * 8 + x, row * 8 + y] = pp[(t % 20) * 8 + x, (t // 20) * 8 + y]
        s = strip.convert('RGBA')
        q = s.load()
        for y in range(16):
            for x in range(160):
                if strip.getpixel((x, y)) == 0:
                    q[x, y] = (0, 0, 0, 0)
        img.alpha_composite(s.crop((0, 0, 160, 8)), (48, oy))
        img.alpha_composite(s.crop((0, 8, 160, 16)), (48, 144))
    img.resize((W * 3, H * 3), Image.NEAREST).save(out)


if __name__ == '__main__':
    canvas = build_scene()
    sheet, tmap, n = build_bg(canvas)
    print('title tiles:', n)
    sheet.save(G + 'eternatus.png')
    open(G + 'eternatus.bin', 'wb').write(tmap)
    write_jasc(G + 'eternatus_and_clouds.pal', rgb_list(PAL14))
    write_jasc(G + 'calyrex_crystal.pal', rgb_list(PAL15))
    if not os.path.exists('dev_scripts/tourmaline/press_start_orig.png'):
        Image.open(G + 'press_start.png').save('dev_scripts/tourmaline/press_start_orig.png')
    src = Image.open('dev_scripts/tourmaline/press_start_orig.png')
    build_press_start(src, 'PRESS START').save(G + 'press_start.png')
    build_press_start(src, 'DRÜCKE START').save(G + 'press_start_de.png')
    if len(sys.argv) > 1:
        preview(canvas, sys.argv[1] + '/t2_preview.png')
