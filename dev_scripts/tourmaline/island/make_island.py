#!/usr/bin/env python3
"""Tourmaline: builds the house of the starting island (tilesets and layouts). The isle itself: make_world.py.
   Run from the repository root: python3 dev_scripts/tourmaline/island/make_island.py"""
import json
import math
import os
import random
import re
import struct
import sys
from PIL import Image
import home_art
import grove_rooms
import island_art as art
from home_art import BLUE, GOLD, GREY, LILAC, LEAF, MINT, OAK, PINK, RED, WALNUT, WHITE
from tsbuild import Builder, read_pal

SEC = 'data/tilesets/secondary/'
MB_NONE, MB_TALL, MB_SAND, MB_NORTH_DOOR, MB_EXIT, MB_DOOR = 0, 2, 0x21, 0x60, 0x65, 0x69
MB_COUNTER = 0x80


def put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if not os.path.exists(path) or open(path, 'rb').read() != data:
        open(path, 'wb').write(data)


def words(v):
    return struct.pack('<%dH' % len(v), *v)


# ------------------------------------------------------------------ registration

def register(name, folder, layout, primary, w, h, blocks, border, tileset=None):
    """name: TmHomeKids, folder: tm_home_kids, layout: LAYOUT_TM_..., tileset: if several layouts share one"""
    lname, name = name, tileset or name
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
    d = 'data/layouts/%s' % lname
    put(d + '/map.bin', words(blocks))
    put(d + '/border.bin', words(border))
    raw = open('data/layouts/layouts.json').read()
    L = json.loads(raw)
    e = dict(id=layout, name=lname + '_Layout', width=w, height=h, primary_tileset=primary, secondary_tileset='gTileset_' + name,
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
            n = b.cell(low, mid, high, {'N': MB_NORTH_DOOR, 'S': MB_EXIT, 'C': MB_COUNTER}.get(ch, 0))
            blocks.append(n | (0 if ch in '.NS' else 1) << 10 | 3 << 12)
    b.build(SEC + folder)
    register(name, folder, layout, 'gTileset_Building', m.w, m.h, blocks, [black | 1 << 10] * 4)
    return m


# ------------------------------------------------------------------ helpers for the isle (make_world.py)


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


def main():
    build_room('kids', 'TmHomeKids', 'tm_home_kids', 'LAYOUT_TM_HOME_KIDS')
    build_room('hall', 'TmHomeHall', 'tm_home_hall', 'LAYOUT_TM_HOME_HALL')
    build_room('living', 'TmHomeLiving', 'tm_home_living', 'LAYOUT_TM_HOME_LIVING')
    build_room('lab', 'TmIslandLab', 'tm_island_lab', 'LAYOUT_TM_ISLAND_LAB')
    build_room('parents', 'TmHomeParents', 'tm_home_parents', 'LAYOUT_TM_HOME_PARENTS')
    build_room('center', 'TmGroveCenter', 'tm_grove_center', 'LAYOUT_TM_GROVE_CENTER')
    build_room('mart', 'TmGroveMart', 'tm_grove_mart', 'LAYOUT_TM_GROVE_MART')
    import gym_room
    gym_room.build()


if __name__ == '__main__':
    main()
