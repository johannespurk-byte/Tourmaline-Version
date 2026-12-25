#!/usr/bin/env python3
"""Tourmaline: builds the starting island - tilesets, layouts and the animated door.
   Run from the repository root: python3 dev_scripts/tourmaline/island/make_island.py [preview.png]"""
import json
import math
import os
import random
import re
import struct
import sys
from PIL import Image
import home_art
import island_art as art
from home_art import BLUE, GOLD, GREY, LILAC, LEAF, MINT, OAK, PINK, RED, WALNUT, WHITE
from tsbuild import Builder, read_pal

SEC = 'data/tilesets/secondary/'
MB_NONE, MB_TALL, MB_SAND, MB_NORTH_DOOR, MB_EXIT, MB_DOOR = 0, 2, 0x21, 0x60, 0x65, 0x69


def put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if not os.path.exists(path) or open(path, 'rb').read() != data:
        open(path, 'wb').write(data)


def words(v):
    return struct.pack('<%dH' % len(v), *v)


# ------------------------------------------------------------------ registration

def register(name, folder, layout, primary, w, h, blocks, border):
    """name: TmHomeKids, folder: tm_home_kids, layout: LAYOUT_TM_..."""
    T = 'src/data/tilesets/'
    path = SEC + folder
    t = open(T + 'graphics.h').read()
    if 'gTilesetTiles_%s[]' % name not in t:
        s = '\nconst u32 gTilesetTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.fastSmol");\n\n' % (name, path)
        s += 'const u16 gTilesetPalettes_%s[][16] =\n{\n' % name
        s += ''.join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (path, i) for i in range(16)) + '};\n'
        i = t.index('const u32 gTilesetTiles_BrendansMaysHouse[]')
        open(T + 'graphics.h', 'w').write(t[:i] + s.lstrip('\n') + '\n' + t[i:])
        t = open(T + 'metatiles.h').read()
        s = 'const u16 gMetatiles_%s[] = INCBIN_U16("%s/metatiles.bin");\n' % (name, path)
        s += 'const u16 gMetatileAttributes_%s[] = INCBIN_U16("%s/metatile_attributes.bin");\n\n' % (name, path)
        i = t.index('const u16 gMetatiles_BrendansMaysHouse[]')
        open(T + 'metatiles.h', 'w').write(t[:i] + s + t[i:])
        t = open(T + 'headers.h').read()
        s = ('const struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_%s,\n'
             '    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n'
             '    .callback = NULL,\n};\n\n') % ((name,) * 5)
        i = t.index('const struct Tileset gTileset_BrendansMaysHouse =')
        open(T + 'headers.h', 'w').write(t[:i] + s + t[i:])
        t = open('include/tilesets.h').read()
        i = t.index('extern const struct Tileset gTileset_BrendansMaysHouse;')
        open('include/tilesets.h', 'w').write(t[:i] + 'extern const struct Tileset gTileset_%s;\n' % name + t[i:])
    d = 'data/layouts/%s' % name
    put(d + '/map.bin', words(blocks))
    put(d + '/border.bin', words(border))
    raw = open('data/layouts/layouts.json').read()
    L = json.loads(raw)
    e = dict(id=layout, name=name + '_Layout', width=w, height=h, primary_tileset=primary, secondary_tileset='gTileset_' + name,
             border_filepath=d + '/border.bin', blockdata_filepath=d + '/map.bin', layout_version='emerald')
    old = [i for i, l in enumerate(L['layouts']) if l.get('id') == layout]
    if old:
        L['layouts'][old[0]] = e
    else:
        L['layouts'].append(e)
    new = json.dumps(L, indent=2) + '\n'
    if new != raw:
        open('data/layouts/layouts.json', 'w').write(new)


# ------------------------------------------------------------------ the house

def build_room(room, name, folder, layout):
    m = home_art.ROOMS[room]()
    b = Builder('data/tilesets/primary/building')
    black = b.cell(Image.new('RGBA', (16, 16), (0, 0, 0, 255)))
    blocks = []
    for y in range(m.h):
        for x in range(m.w):
            box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
            low, mid, high = (getattr(m, k).crop(box) for k in ('low', 'mid', 'high'))
            ch = m.grid[y][x]
            if ch == '.' and y + 1 < m.h and m.grid[y + 1][x] == '#' and high.getbbox() is None and y >= 2:
                mid, high = None, mid                    # the top of something that stands one cell below
            if high.getbbox() is None:
                high = None
            if mid is not None and mid.getbbox() is None:
                mid = None
            n = b.cell(low, mid, high, {'N': MB_NORTH_DOOR, 'S': MB_EXIT}.get(ch, 0))
            blocks.append(n | (0 if ch in '.NS' else 1) << 10 | 3 << 12)
    b.build(SEC + folder)
    register(name, folder, layout, 'gTileset_Building', m.w, m.h, blocks, [black | 1 << 10] * 4)
    return m


# ------------------------------------------------------------------ the island

W, H = 64, 58
CX, CY = 31.5, 28
SEA, SHALLOW, SAND, GRASS, STONE = range(5)
M_GRASS, M_TALL, M_SEA, M_SHALLOW, M_SAND, M_SIGN, M_ROCK, M_ROCK2 = 0x001, 0x00D, 0x170, 0x19E, 0x124, 0x01B, 0x18C, 0x194


class Primary:
    """pictures of the metatiles of the primary tileset"""
    def __init__(self, d):
        im = Image.open(d + '/tiles.png')
        self.px, self.w = im.load(), im.width // 8
        self.pals = [[tuple(v * 8 for v in c) for c in read_pal('%s/palettes/%02d.pal' % (d, i))] for i in range(16)]
        b = open(d + '/metatiles.bin', 'rb').read()
        self.meta = [struct.unpack_from('<8H', b, i * 16) for i in range(len(b) // 16)]
        b = open(d + '/metatile_attributes.bin', 'rb').read()
        self.attr = struct.unpack('<%dH' % (len(b) // 2), b)

    def picture(self, m):
        out = Image.new('RGBA', (16, 16))
        for i, e in enumerate(self.meta[m]):
            t, p = e & 1023, self.pals[e >> 12]
            for y in range(8):
                for x in range(8):
                    v = self.px[t % self.w * 8 + (7 - x if e & 1024 else x), t // self.w * 8 + (7 - y if e & 2048 else y)] & 15 if t < 512 else 0
                    if v:
                        out.putpixel((i % 2 * 8 + x, i % 4 // 2 * 8 + y), p[v] + (255,))
        return out


def blend(top, bottom, line, mask, bite=2):
    """top with rounded edges over bottom; mask: the neighbours (n, e, s, w, ne, se, sw, nw) that are not top"""
    n, e, s, w, ne, se, sw, nw = mask
    out = bottom.copy()

    def inside(x, y):
        wob = (0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 1, 0)
        if n and y < bite + wob[x % 16] or s and y > 15 - bite - wob[(x + 5) % 16]:
            return False
        if w and x < bite + wob[(y + 3) % 16] or e and x > 15 - bite - wob[(y + 9) % 16]:
            return False
        r = 7
        for a, b, cx, cy in ((n, w, r + 1, r + 1), (n, e, 14 - r, r + 1), (s, w, r + 1, 14 - r), (s, e, 14 - r, 14 - r)):
            if a and b and (x < cx if cx > 7 else x > cx) and (y < cy if cy > 7 else y > cy) and math.hypot(x - cx, y - cy) > r - .3:
                return False
        for d, cx, cy in ((ne, 16, -1), (se, 16, 16), (sw, -1, 16), (nw, -1, -1)):
            if d and math.hypot(x - cx, y - cy) < 3.6 + bite * .4:
                return False
        return True
    for y in range(16):
        for x in range(16):
            if inside(x, y):
                edge = not all(inside(x + i, y + j) for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0)) if 0 <= x + i < 16 and 0 <= y + j < 16)
                out.putpixel((x, y), line if edge else top.getpixel((x, y)))
    return out


def cobbles():
    p = art.Pic(16, 16)
    a, b, c, d = art.WALL[0], WHITE[1], WHITE[2], WHITE[0]
    p.r(0, 0, 16, 16, c)
    for x, y, w, h in ((0, 0, 7, 4), (8, 0, 7, 4), (-4, 5, 7, 5), (4, 5, 7, 5), (12, 5, 7, 5), (0, 11, 7, 4), (8, 11, 7, 4)):
        p.r(x, y, w, h, a if (x + y) % 3 else b); p.r(x, y, w, 1, d)
    return p.im


class Island:
    def __init__(self):
        self.kind = [[SEA] * W for _ in range(H)]
        self.mid = Image.new('RGBA', (W * 16, H * 16))
        self.high = Image.new('RGBA', (W * 16, H * 16))
        self.solid = [[False] * W for _ in range(H)]
        self.used = [[False] * W for _ in range(H)]
        self.ground = {}                                 # cell -> metatile of the primary tileset
        self.behavior = {}
        self.rnd = random.Random(7)

    def area(self, x, y, w=1, h=1):
        return [(i, j) for j in range(y, y + h) for i in range(x, x + w)]

    def fill(self, x, y, w, h, kind):
        for i, j in self.area(x, y, w, h):
            self.kind[j][i] = kind

    def put(self, im, x, y, over=0, solid=True, dx=0, dy=0):
        """places a picture at cell x, y; its first `over` rows cover the player"""
        w, h = -(-im.width // 16), -(-im.height // 16)
        full = Image.new('RGBA', (w * 16, h * 16))
        full.alpha_composite(im, (dx, dy))
        for i, j in self.area(x, y, w, h):
            c = full.crop(((i - x) * 16, (j - y) * 16, (i - x) * 16 + 16, (j - y) * 16 + 16))
            if c.getbbox() is None:
                continue
            top = j - y < over
            (self.high if top else self.mid).alpha_composite(c, (i * 16, j * 16))
            self.used[j][i] = True
            if solid and not top:
                self.solid[j][i] = True

    def free(self, x, y, w, h, kind=GRASS, gap=0):
        for i, j in self.area(x - gap, y - gap, w + 2 * gap, h + 2 * gap):
            if not (0 <= i < W and 0 <= j < H) or self.used[j][i] or self.kind[j][i] != kind or (i, j) in self.ground:
                return False
        return True

    def shape(self):
        for y in range(H):
            for x in range(W):
                dx, dy = (x + .5 - CX) / 27.5, (y + .5 - CY) / 25
                a = math.atan2(dy, dx)
                r = math.hypot(dx, dy) + .035 * math.sin(3 * a + 1) + .025 * math.sin(5 * a + 2) + .015 * math.sin(9 * a)
                self.kind[y][x] = SEA if r > .97 else SHALLOW if r > .87 else SAND if r > .68 else GRASS
        # every area is at least two cells thick, so that the edges fit
        for _ in range(4):
            for k in (SHALLOW, SAND, GRASS):
                for y in range(1, H - 1):
                    for x in range(1, W - 1):
                        if self.kind[y][x] == k:
                            v = [self.kind[y + j][x + i] >= k for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
                            if not (v[0] or v[1]) or not (v[2] or v[3]):
                                self.kind[y][x] = k - 1

    # the village
    def village(self):
        # lanes of sand between the houses
        for x, y, w, h in ((18, 22, 28, 2), (24, 19, 2, 3), (38, 19, 2, 3), (31, 22, 2, 26), (18, 34, 26, 2), (19, 32, 2, 2), (42, 33, 2, 1), (44, 22, 8, 2)):
            self.fill(x, y, w, h, SAND)
        for y in range(24, 33):                          # the square in the middle
            for x in range(24, 40):
                if math.hypot((x + .5 - 32) / 5.9, (y + .5 - 28.5) / 4.7) < 1 and 25 < x < 38:
                    self.kind[y][x] = STONE
        self.doors = dict(home=(24, 18), blue=(38, 18), mint=(19, 31), gold=(43, 32))
        self.put(art.house(7, RED, PINK, gable=True), 21, 14, over=1)
        self.put(art.house(5, BLUE, PINK), 36, 14, over=1)
        self.put(art.house(5, MINT, GOLD), 17, 27, over=1)
        self.put(art.house(5, GOLD, PINK), 41, 28, over=1)
        for x, y in self.doors.values():
            self.behavior[x, y] = MB_DOOR
            self.solid[y][x] = False
        self.put(art.fountain(), 31, 27)
        for x, y in ((26, 25), (37, 25)):
            self.put(art.lamppost(), x, y, over=1)
        for x, y in ((28, 31), (34, 31)):
            self.put(art.bench(), x, y)
        self.put(art.mailbox(), 26, 18 + 1)
        # gardens
        self.put(art.fence(3), 21, 20); self.put(art.fence(3), 35, 20); self.put(art.fence(2), 16, 33); self.put(art.fence(2), 45, 33)
        for i, (x, y, c) in enumerate(((21, 19, PINK), (22, 19, GOLD), (23, 19, RED), (35, 19, LILAC), (36, 19, PINK), (37, 19, GOLD),
                                       (17, 32, RED), (18, 32, GOLD), (45, 32, LILAC), (46, 32, PINK), (28, 19, GOLD), (29, 19, PINK), (28, 20, LILAC), (29, 20, RED))):
            self.put(art.flowerbed(c, i % 4), x, y, solid=False)
        for x, y, c in ((20, 18, PINK), (28, 18, None), (35, 18, None), (41, 18, PINK), (16, 31, None), (22, 31, PINK), (40, 32, None), (46, 31, GOLD)):
            if not self.used[y][x]:
                self.put(art.bush(c), x, y)

    # the pier and the beach
    def beach(self):
        self.pier = (30, 45, 4, 9)
        x, y, w, h = self.pier
        self.put(art.pier(w, h), x, y, solid=False)
        self.put(art.lighthouse(), 52, 14, over=2)
        for x, y, c in ((22, 45, RED), (26, 46, BLUE), (38, 45, GOLD), (42, 44, RED), (11, 32, BLUE)):
            self.put(art.umbrella(c), x, y, over=1)
        self.put(art.sandcastle(), 46, 42)
        for x, y in ((19, 43), (34, 43), (28, 43), (45, 38), (9, 24), (9, 34), (13, 39), (52, 28), (53, 33), (49, 40), (14, 12), (49, 10), (24, 5), (38, 5), (30, 4), (9, 18), (55, 22), (17, 8), (44, 7)):
            if self.free(x, y, 2, 3, SAND):
                self.put(art.palm(), x, y, over=1)
        palms = []
        while len(palms) < 13:                           # and some more, not too close together
            x, y = self.rnd.randrange(4, W - 5), self.rnd.randrange(4, H - 6)
            if self.free(x, y, 2, 3, SAND) and all(math.hypot(x - a, y - c) > 5 for a, c in palms) and not (18 < x < 47 and y > 18) and self.free(x - 1, y + 2, 4, 2, SAND):
                self.put(art.palm(), x, y, over=1)
                palms.append((x, y))
        n = 0
        while n < 16:
            x, y = self.rnd.randrange(W), self.rnd.randrange(H)
            if self.free(x, y, 1, 1, SAND, 0) and all(self.kind[y + j][x + i] == SAND for i in (-1, 0, 1) for j in (-1, 0, 1)) and not 29 < x < 34 and not (17 < x < 46 and 18 < y < 36):
                self.put(art.shells(n % 2), x, y, solid=False)
                n += 1
        for x, y in ((4, 9), (6, 47), (57, 8), (59, 44), (3, 30), (61, 24), (13, 52), (48, 53), (20, 2), (45, 2), (2, 18), (60, 35), (53, 4), (10, 4)):
            for i, j in ((0, 0), (1, 1), (0, 2))[:2 + (x + y) % 2]:
                if self.kind[y + j][x + i] == SEA:
                    self.ground[x + i, y + j] = M_ROCK
                    self.solid[y + j][x + i] = True

    # meadow, trees, flowers
    def nature(self):
        self.signs = dict(village=(29, 24), pier=(29, 44), meadow=(47, 21), lighthouse=(51, 20))
        for x, y in self.signs.values():
            self.put(art.sign(), x, y)
        for cx, cy, rx, ry in ((45, 16, 3.6, 2.6), (48, 27, 3.2, 3), (15, 18, 2.8, 3), (32, 13, 3.4, 1.8), (26, 39, 4, 2.4), (38, 39, 3.6, 2.2)):
            for y in range(H):
                for x in range(W):
                    if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1 and self.free(x, y, 1, 1) and all(
                            self.kind[y + j][x + i] == GRASS for i in (-1, 0, 1) for j in (-1, 0, 1)):
                        self.ground[x, y] = M_TALL
        kinds = [art.tree(), art.tree(PINK, dark=PINK[3]), art.tree(LEAF, RED)]
        spots = [(17, 11, 0), (19, 10, 1), (22, 9, 0), (25, 9, 2), (27, 10, 1), (36, 9, 1), (39, 9, 0), (42, 10, 2), (12, 22, 0), (12, 26, 1), (14, 24, 2),
                 (50, 24, 1), (49, 30, 0), (47, 35, 1), (44, 37, 2), (41, 37, 0), (22, 37, 1), (19, 37, 0), (16, 36, 2), (29, 36, 1), (34, 36, 0), (27, 14, 1), (34, 16, 0) , (42, 24, 1), (21, 24, 1), (40, 25, 0), (22, 28, 0)]
        for x, y, k in spots:
            if all(self.kind[j][i] == GRASS and not self.used[j][i] for i, j in self.area(x, y, 2, 3)):
                for c in self.area(x, y, 2, 3):
                    self.ground.pop(c, None)
                self.put(kinds[k], x, y, over=1)
        n = 0
        while n < 46:
            x, y = self.rnd.randrange(W), self.rnd.randrange(H)
            if self.free(x, y, 1, 1):
                self.put(art.flowerbed((PINK, GOLD, RED, LILAC)[n % 4], self.rnd.randrange(4)), x, y, solid=False)
                n += 1

    def edges(self, x, y, test):
        def out(i, j):
            i, j = x + i, y + j
            return not (0 <= i < W and 0 <= j < H and test(i, j))
        n, e, s, w = out(0, -1), out(1, 0), out(0, 1), out(-1, 0)
        return (n, e, s, w, out(1, -1) and not (n or e), out(1, 1) and not (s or e), out(-1, 1) and not (s or w), out(-1, -1) and not (n or w))

    def water(self, x, y):
        """shallow and sand cells next to the water use the edges of the primary tileset"""
        k = self.kind[y][x]
        base = {SHALLOW: 0x1AD, SAND: 0x195}[k]
        n, e, s, w, ne, se, sw, nw = self.edges(x, y, lambda i, j: self.kind[j][i] >= k)
        if n or e or s or w:
            return base + (0 if n else 16 if s else 8) + (0 if w else 2 if e else 1)
        for f, m in ((nw, 0), (ne, 1), (sw, 8), (se, 9)):
            if f:
                return {SHALLOW: 0x19B, SAND: 0x185}[k] + m
        return {SHALLOW: M_SHALLOW, SAND: M_SAND}[k]

    def build(self, preview=None):
        P = Primary('data/tilesets/primary/general')
        b = Builder('data/tilesets/primary/general')
        grass, sand = P.picture(M_GRASS), P.picture(M_SAND)
        # edges between grass and sand use palette 5 of the primary tileset, like its own sandy paths
        green = (112, 192, 160, 255)
        plain = Image.new('RGBA', (16, 16), green)
        line = (200, 152, 80)
        stone = cobbles()
        # fewer colours: ramps share their darkest and lightest steps
        for a, c in ((GREY[0], WHITE[2]), (GREY[1], WHITE[3]), (GREY[2], BLUE[3]), (OAK[2], WALNUT[0]), (OAK[3], WALNUT[1]), (MINT[3], LEAF[3]),
                     (PINK[3], RED[3]), (GOLD[3], WALNUT[1]), (LILAC[0], PINK[0]), (LILAC[1], BLUE[1]), (LILAC[2], BLUE[2]), (LILAC[3], BLUE[3]),
                     (art.WALL[1], art.WALL[0]), (art.WALL[2], OAK[0]), (art.WALL[3], WALNUT[0])):
            b.alias[a] = c
        # the door comes first: its number is known to the door animation
        frames = [art.door_frame(i) for i in range(4)]
        b.joint([c for f in frames for c in f.getcolors()])
        door = b.cell(None, frames[0].crop((0, 16, 16, 32)), None, MB_DOOR, base=P.meta[M_GRASS][:4])
        blocks = []
        for y in range(H):
            for x in range(W):
                k = self.kind[y][x]
                box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
                mid, high = self.mid.crop(box), self.high.crop(box)
                mid, high = (i if i.getbbox() else None for i in (mid, high))
                low, m, beh, z, base = None, None, 0, 3, None
                if (x, y) in self.ground:
                    m = self.ground[x, y]
                elif k == SEA:
                    m = M_SEA
                elif k in (SHALLOW, SAND):
                    m = self.water(x, y)
                elif k == GRASS:
                    e = self.edges(x, y, lambda i, j: self.kind[j][i] >= GRASS)
                    if any(e):
                        low = blend(plain, sand, line + (255,), e)
                        if not (mid and high):           # quarters without an edge keep the real grass
                            base = [v if low.crop((i % 2 * 8, i // 2 * 8, i % 2 * 8 + 8, i // 2 * 8 + 8)).getcolors() == [(64, green)] else None
                                    for i, v in enumerate(P.meta[M_GRASS][:4])]
                    else:
                        m = M_GRASS
                else:
                    e = self.edges(x, y, lambda i, j: self.kind[j][i] == STONE)
                    sandy = any(self.kind[y + j][x + i] == SAND for i in (-1, 0, 1) for j in (-1, 0, 1))
                    low = blend(stone, sand if sandy else plain, WHITE[3] + (255,), e) if any(e) else stone
                if m is not None and (P.attr[m] & 0xFF) in (0x15, 0x10, 0x11, 0x12):
                    z = 1
                planks = self.pier[0] <= x < self.pier[0] + self.pier[2] and self.pier[1] <= y < self.pier[1] + self.pier[3]
                if planks:
                    z = 3
                if self.behavior.get((x, y)) == MB_DOOR:
                    n = door
                elif mid is None and high is None and m is not None:
                    n = m
                else:
                    if m is not None:
                        beh = P.attr[m] & 0xFF
                        if any(P.meta[m][4:]) and any((v & 1023) for v in P.meta[m][4:]):
                            low = P.picture(m)
                    if planks or self.solid[y][x]:
                        beh = 0
                    n = b.cell(low, mid if high is None else None, high, beh, base=base if low else P.meta[m][:4],
                               merge=mid if high is not None else None)
                blocks.append(n | (1 if self.solid[y][x] else 0) << 10 | z << 12)
        b.build(SEC + 'tm_island')
        register('TmIsland', 'tm_island', 'LAYOUT_TM_ISLAND', 'gTileset_General', W, H, blocks, [M_SEA | 1 << 12] * 4)
        self.door_art(b, frames)
        return blocks

    def door_art(self, b, frames):
        """the opening door: 3 pictures of 16x32"""
        p = b.sets[b.joints[0]]
        lut = {c: i for i, c in reversed(list(enumerate(b.lists[p]))) if i}
        im = Image.new('P', (16, 96))
        im.putpalette([i * 17 for i in range(16) for _ in range(3)])
        for n, f in enumerate(frames[1:]):
            for y in range(32):
                for x in range(16):
                    im.putpixel((x, n * 32 + y), lut[tuple(v >> 3 for v in b.alias.get(f.getpixel((x, y))[:3], f.getpixel((x, y)))[:3])])
        im.save('graphics/door_anims/tm_island.png', bits=4)
        t = open('src/field_door.c').read()
        s = 'static const u8 sDoorAnimPalettes_TmIsland[] = {%s};\n' % ', '.join([str(p)] * 8)
        if 'sDoorAnimPalettes_TmIsland[]' in t:
            t = re.sub(r'static const u8 sDoorAnimPalettes_TmIsland\[\] = .*\n', s, t)
        else:
            t = t.replace('static const u8 sDoorAnimTiles_Littleroot[]', 'static const u8 sDoorAnimTiles_TmIsland[] = INCGFX_U8("graphics/door_anims/tm_island.png", ".4bpp");\nstatic const u8 sDoorAnimTiles_Littleroot[]', 1)
            t = t.replace('static const u8 sDoorAnimPalettes_Littleroot[]', s + 'static const u8 sDoorAnimPalettes_Littleroot[]', 1)
            i = t.index('    {\n', t.index('sDoorAnimGraphicsTable[] ='))
            t = t[:i] + ('    {   // Tourmaline: the houses on the starting island (the first metatile of their tileset)\n        .metatileNum = NUM_METATILES_IN_PRIMARY,\n'
                         '        .tileset = &gTileset_TmIsland,\n        .sound = DOOR_SOUND_NORMAL,\n        .size = DOOR_SIZE_1x1,\n'
                         '        .tiles = sDoorAnimTiles_TmIsland,\n        .palettes = sDoorAnimPalettes_TmIsland\n    },\n') + t[i:]
        open('src/field_door.c', 'w').write(t)


def main():
    build_room('kids', 'TmHomeKids', 'tm_home_kids', 'LAYOUT_TM_HOME_KIDS')
    build_room('hall', 'TmHomeHall', 'tm_home_hall', 'LAYOUT_TM_HOME_HALL')
    build_room('living', 'TmHomeLiving', 'tm_home_living', 'LAYOUT_TM_HOME_LIVING')
    build_room('parents', 'TmHomeParents', 'tm_home_parents', 'LAYOUT_TM_HOME_PARENTS')
    i = Island()
    i.shape(); i.village(); i.beach(); i.nature()
    i.build()


if __name__ == '__main__':
    main()
