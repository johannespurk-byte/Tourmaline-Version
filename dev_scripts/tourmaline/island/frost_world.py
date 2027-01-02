#!/usr/bin/env python3
"""Tourmaline: the FROSTHORN, the mountain in the north of CORALIA ISLE: its slopes, the snowfield, the summit and FIRNHEIM, the village in the snow.
   Uses the painter of the isle (make_world.py) with a world of its own. The ground has a primary tileset of its own (TmFrost), so there is no seam
   anywhere; what stands on it is in TmFrosthorn and TmFirnheim. frost.py puts the people in.
     python3 dev_scripts/tourmaline/island/frost_world.py [preview.png]
   The land has LEVELS: every step up is a wall of rock two cells high, drawn by itself; STAIRS lead through it."""
import importlib.util
import math
import os
import sys
from PIL import Image
import frost_art as art
import island_art
import beach_art as beach
import trial_art
from home_art import BLUE, GOLD, LILAC, MINT, PINK, RED, LEAF, WALNUT
from tsbuild import Builder
from make_island import MB_DOOR, MB_NORTH_DOOR, MB_EXIT, SEC, Primary, blend, register, register_tileset

_spec = importlib.util.spec_from_file_location('frost_base', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'make_world.py'))
mw = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(mw)
WATER, ICE, DIRT, TROD, GRASS, SNOW = range(6)
W, H = 112, 126
PEAK, FIELD, TOWN, SLOPE = 'Frosthorn_Summit', 'Frosthorn_Snowfield', 'Firnheim', 'Frosthorn'
MAPS = {SLOPE: (0, 76, 60, 50, 'TmFrosthorn', 'LAYOUT_TM_FROSTHORN'), FIELD: (0, 30, 66, 46, 'TmFrosthornSnowfield', 'LAYOUT_TM_FROSTHORN_SNOWFIELD'),
        PEAK: (8, 0, 50, 30, 'TmFrosthornSummit', 'LAYOUT_TM_FROSTHORN_SUMMIT'), TOWN: (66, 32, 46, 42, 'TmFirnheim', 'LAYOUT_TM_FIRNHEIM')}
CONNECTIONS = {SLOPE: [('up', FIELD)], FIELD: [('down', SLOPE), ('up', PEAK), ('right', TOWN)], PEAK: [('down', FIELD)], TOWN: [('left', FIELD)]}
TILESETS = {'TmFrosthorn': 'tm_frosthorn', 'TmFirnheim': 'tm_firnheim'}
TILESET = {SLOPE: 'TmFrosthorn', FIELD: 'TmFrosthorn', PEAK: 'TmFrosthorn', TOWN: 'TmFirnheim'}
PRIMARY = 'data/tilesets/primary/tm_frost'
#         level, x0, y0, x1, y1 (the last ones still belong to it)
LEVELS = ((1, 4, 82, 55, 107), (1, 4, 82, 19, 113), (2, 10, 76, 55, 93), (2, 0, 60, 111, 81), (2, 60, 30, 111, 75), (2, 0, 30, 65, 75),
          (3, 4, 30, 43, 57), (3, 4, 30, 59, 51), (4, 10, 24, 55, 43), (4, 0, 0, 65, 31), (5, 14, 2, 51, 13), (5, 14, 2, 27, 17), (6, 24, 0, 39, 5),
          (3, 71, 30, 106, 43))
LEVELS_CUT = ((1, 10, 90, 33, 93), (3, 4, 36, 9, 43), (2, 4, 30, 9, 31))        # taken away again
STAIRS = ((38, 108), (20, 90), (24, 58), (50, 44), (36, 14), (88, 44))            # the upper left cell of 2 x 2
ENTRY = ((30, 125), (31, 125))
CAVE = (29, 4)                                           # the gate of the ICE HALL (6 x 4), its way in: + 2 and + 3, row + 3
CAVE_DOOR = ((31, 7), (32, 7))
HUT = (48, 100)
DOORS = dict(center=(76, 60), mart=(84, 60), bath=(99, 60), house1=(76, 52), house2=(105, 52), house3=(76, 69), house4=(105, 69))
ARENA = (84, 35)                                         # 8 x 6, door at + 3 and + 4, row + 5
ARENA_DOOR = ((87, 40), (88, 40))
SPRING = (103, 56)
GATE = ((62, 66), (62, 67))                              # the wall of snow before FIRNHEIM
MACHINE = (17, 22)
SIGNS = dict(foot=(33, 121), hut=(45, 102), field=(33, 74), town=(69, 65), fork=(58, 64), summit=(33, 27), arena=(85, 42), bath=(95, 62), lake=(27, 55))
#         position, direction, sight
FIGHTERS = dict(Anton=((34, 116), (-1, 0), 4), Berta=((44, 104), (-1, 0), 5), Gernot=((24, 101), (0, -1), 3), Milo=((22, 86), (-1, 0), 3), Jette=((34, 80), (-1, 0), 4),
                Lasse=((36, 70), (-1, 0), 4), Svea=((29, 62), (-1, 0), 4), Ivo=((52, 66), (0, 1), 2), Greta=((34, 49), (0, 1), 4), Nils=((44, 47), (1, 0), 4), Runar=((39, 19), (-1, 0), 4), Alma=((32, 12), (1, 0), 4))
LAKE = (21, 50, 9.5, 4.2)                                # frozen: middle and radii
POND = (98.5, 40.2, 4.6, 2.3)                            # the same before the GYM
TARN = (11, 121, 5.2, 2.6)
for k, v in dict(W=W, H=H, MAPS=MAPS, CONNECTIONS=CONNECTIONS, WOODS=tuple(MAPS), TILESETS=TILESETS, TILESET=TILESET, PIER=(-9, -9, 0, 0), ARENA_DOOR=(), LIGHT_DOOR=(-1, -1), SIGNS=SIGNS,
                 SAND=ICE, GRASS=GRASS).items():
    setattr(mw, k, v)
map_of = mw.map_of
MB_TALL, MB_ICE, MB_POND = 0x02, 0x20, 0x10


class Frost(mw.World):
    def __init__(self):
        mw.World.__init__(self)
        self.level = [[0] * W for _ in range(H)]
        self.step = {}                                   # cells of the stairs: -1 the left one, 1 the right one
        self.tall = set()
        self.slide = set()

    def cold(self, x, y):
        return y < 89 + 1.6 * math.sin(x * .5) + math.sin(x * .23 + 1)

    def shape(self):
        for l, x0, y0, x1, y1 in LEVELS:
            for y in range(max(0, y0), min(H, y1 + 1)):
                for x in range(x0, x1 + 1):
                    self.level[y][x] = max(l, self.level[y][x])
        for l, x0, y0, x1, y1 in LEVELS_CUT:
            for x, y in self.area(x0, y0, x1 - x0 + 1, y1 - y0 + 1):
                self.level[y][x] = min(l, self.level[y][x])
        for y in range(H):
            for x in range(W):
                self.kind[y][x] = SNOW if self.cold(x, y) else GRASS
        for x, y in self.area(0, 88, W, 12):             # the last snow lies in the shade
            for cx, cy, rx, ry in ((47, 92, 3.2, 1.7), (12, 95, 3.2, 2), (34, 97.5, 3, 1.6), (28, 93.5, 2.6, 1.4)):
                if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1:
                    self.kind[y][x] = SNOW
        for (cx, cy, rx, ry), k in ((LAKE, ICE), (POND, ICE), (TARN, WATER)):
            for y in range(H):
                for x in range(W):
                    if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1:
                        self.kind[y][x] = k
                        if k == ICE:
                            self.slide.add((x, y))
        for x, y in STAIRS:
            for i, j in self.area(0, 0, 2, 2):
                self.step[x + i, y + j] = 2 * i - 1
                self.lane.add((x + i, y + j))

    def is_face(self, x, y):
        return y > 1 and any(self.level[y - k][x] > self.level[y][x] for k in (1, 2))

    def cliffs(self):
        for y in range(H):
            for x in range(W):
                l = self.level[y][x]
                if (x, y) in self.step:
                    self.used[y][x] = True
                    continue
                if self.is_face(x, y):
                    self.solid[y][x] = self.used[y][x] = True
                elif any(0 <= x + i < W and 0 <= y + j and self.level[y + j][x + i] < l for i, j in ((-1, 0), (1, 0), (0, -1))):
                    self.solid[y][x] = self.used[y][x] = True

    def way(self, *pts):
        for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
            n = max(1, abs(x2 - x1), abs(y2 - y1))
            for t in range(n + 1):
                x, y = round(x1 + (x2 - x1) * t / n), round(y1 + (y2 - y1) * t / n)
                for c in [c for c in self.area(x, y, 2, 2) if c[1] < H]:
                    k = self.kind[c[1]][c[0]]
                    if k in (GRASS, SNOW) and not self.is_face(*c):
                        self.kind[c[1]][c[0]] = TROD if k == SNOW else DIRT
                    self.lane.add(c)

    def ways(self):
        self.way((30, 125), (30, 114), (38, 112), (38, 104), (20, 103), (20, 86), (31, 84), (31, 72), (31, 66), (24, 64), (24, 56), (32, 55), (34, 46), (50, 48), (50, 40), (32, 38), (32, 22), (36, 20), (36, 10), (31, 9))
        self.way((31, 66), (50, 66), (75, 66)); self.way((38, 104), (47, 103), (47, 101)); self.way((32, 24), (19, 25))
        self.way((75, 66), (88, 66), (104, 66)); self.way((88, 66), (88, 42), (87, 41)); self.way((76, 61), (88, 62)); self.way((76, 53), (88, 54), (104, 53)); self.way((88, 62), (99, 61))
        self.way((76, 70), (88, 70), (104, 70)); self.way((88, 66), (88, 70))

    def meadow(self, cx, cy, rx, ry):
        for y in range(H):
            for x in range(W):
                if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1 and self.kind[y][x] in (GRASS, SNOW) and self.open(x, y):
                    self.tall.add((x, y))

    def open(self, x, y, w=1, h=1, kinds=(GRASS, SNOW)):
        for i, j in self.area(x, y, w, h):
            if not (0 <= i < W and 0 <= j < H) or self.used[j][i] or self.wood[j][i] or self.solid[j][i] or self.kind[j][i] not in kinds or (i, j) in self.lane or (i, j) in self.tall:
                return False
        return True

    def forest(self):
        def tree(x, y):
            c = self.area(x // 2 * 2, y // 2 * 2, 2, 2)
            if all(0 <= i < W and 0 <= j < H and not self.used[j][i] and self.kind[j][i] in (GRASS, SNOW) and (i, j) not in self.lane for i, j in c):
                for i, j in c:
                    self.wood[j][i] = self.solid[j][i] = True
        for n, (x0, y0, w, h, _, _) in MAPS.items():     # a wall of firs around every map
            for y in range(y0, y0 + h, 2):
                for x in range(x0, x0 + w, 2):
                    edge = min(x - x0, x0 + w - 2 - x)
                    if edge < 4 or n == SLOPE and y >= 124 and x != 30 or n == TOWN and (y < 34 or y >= 72) or n == PEAK and y < 2 or n == FIELD and x >= 56 and not 32 <= y < 74:
                        if not (n == FIELD and x >= 62 and y == 66) and not (n == TOWN and x < 70 and y == 66):
                            tree(x, y)
        for x0, y0, x1, y1 in COPSES:
            for y in range(y0, y1, 2):
                for x in range(x0, x1, 2):
                    tree(x, y)

    def things(self):
        P = self.put
        P(art.tunnel(True), *CAVE, over=2)
        for c in CAVE_DOOR:
            self.solid[c[1]][c[0]] = False
        P(art.machine(), *MACHINE, over=1)
        P(art.chalet(5, WALNUT, RED), HUT[0] - 2, HUT[1] - 4, over=1)
        self.solid[HUT[1]][HUT[0]] = False
        P(art.logpile(), 51, 101); P(art.sled(), 43, 99); P(island_art.bench(), 41, 101)
        for x, y in ((27, 23), (40, 23), (29, 37), (44, 41), (34, 61), (41, 69), (22, 61), (47, 49)):
            P(art.flagpole((RED, LILAC, MINT)[x % 3]), x, y, over=1)
        for x, y in ((18, 8), (17, 4), (44, 6), (48, 10), (40, 4), (14, 37), (52, 33), (12, 26), (52, 20), (46, 24)):
            if self.open(x, y, 2, 2):
                P(art.crystal(2), x, y, over=1)
        for x, y in ((25, 11), (38, 9), (46, 13), (20, 31), (40, 33), (12, 52), (33, 52), (56, 47), (8, 62), (48, 60)):
            if self.open(x, y, 1, 2):
                P(art.crystal(1), x, y, over=1)
        for i, (x, y) in enumerate(((26, 118), (40, 118), (46, 113), (22, 112), (50, 110), (8, 110), (14, 104), (30, 99), (42, 97), (26, 105), (52, 90), (15, 88), (42, 83), (47, 78), (26, 79), (14, 80), (10, 70), (16, 66), (44, 72), (54, 62), (40, 54),
                                    (8, 48), (14, 41), (38, 41), (24, 29), (44, 28), (14, 19), (26, 20), (34, 105), (12, 98), (36, 88), (52, 105), (44, 120), (52, 117), (20, 117), (56, 72), (46, 56), (54, 50))):
            if self.open(x, y):
                P(art.boulder(self.cold(x, y)), x, y)
        for i, (x, y) in enumerate(((36, 73), (19, 70), (47, 63), (56, 64), (28, 59 + 2), (38, 44), (18, 40), (42, 37), (30, 31), (22, 26), (48, 17), (34, 5), (72, 64), (94, 70), (82, 72), (108, 62), (97, 50), (80, 47), (70, 57))):
            if self.open(x, y):
                P(art.drift(), x, y)
        for x, y in ((14, 50), (20, 48), (26, 51), (18, 52)):                       # stones in the ice stop whoever slides
            self.slide.discard((x, y))
            P(art.boulder(True), x, y)
        self.slide.discard((23, 47)); P(art.hole(), 23, 47, solid=True)

    def crowns(self):
        """the tops of the firs that stand before open ground"""
        for y in range(1, H, 2):
            for x in range(W):
                if y + 1 < H and self.wood[y + 1][x] and not self.wood[y][x]:
                    self.high.alpha_composite(art.conifer(self.cold(x // 2 * 2, y + 1)).crop((x % 2 * 16, 0, x % 2 * 16 + 16, 16)), (x * 16, y * 16))

    def village(self):
        P = self.put
        houses = dict(center=art.center(), mart=art.mart(), bath=art.bathhouse(), house1=art.chalet(5, RED, GOLD), house2=art.chalet(5, RED, GOLD), house3=art.chalet(5, RED, GOLD), house4=art.chalet(5, RED, GOLD))
        for n, im in houses.items():
            x, y = DOORS[n]
            P(im, x - im.width // 32, y - 4, over=1)
        P(art.arena(), *ARENA, over=1)
        for c in ARENA_DOOR:
            self.solid[c[1]][c[0]] = False
        self.solid[32][107] = True
        for c in list(DOORS.values()) + [HUT]:
            self.doors.add(c)
            self.solid[c[1]][c[0]] = False
        P(art.spring(), *SPRING)
        lamp = art.snowcap(island_art.lamppost(), 3)
        for x, y in ((86, 47), (91, 47), (86, 64), (91, 63), (80, 64), (97, 64), (91, 56), (91, 51), (86, 51)):
            P(lamp, x, y, over=1)
        P(art.snowman(), 93, 67, over=1); P(art.snowman(), 82, 68, over=1); P(art.sled(), 79, 67); P(art.logpile(), 72, 60); P(art.logpile(), 101, 68)
        P(art.snowcap(island_art.bench(), 3), 95, 68)
        for x, y in ((82, 37), (93, 37), (78, 38), (95, 36)):
            P(art.crystal(2 if x in (78, 95) else 1), x, y, over=1)
        for x, y in ((74, 37), (102, 36), (104, 40), (75, 41)):
            if self.open(x, y):
                P(art.boulder(True), x, y)

    # ------------------------------------------------------------------ the ground

    def ground_of(self, k):
        return self.pics[k]

    def terrain(self, b, x, y):
        """the metatile of the primary tileset for the ground of a cell"""
        key = self.terrain_key(x, y)
        if key not in self.known:
            low, high, beh = self.paint(key)
            self.known[key] = b.cell(low, None, high, beh)
        return self.known[key]

    def terrain_key(self, x, y):
        k, cold = self.kind[y][x], self.cold(x, y)
        L = lambda i, j: self.level[min(max(y + j, 0), H - 1)][min(max(x + i, 0), W - 1)]
        l = L(0, 0)
        if (x, y) in self.step:
            return 'stairs', cold, self.step[x, y]
        if self.is_face(x, y):
            row = 0 if L(0, -1) > l else 1
            f = lambda i: self.is_face(min(max(x + i, 0), W - 1), y) or (x + i, y) in self.step or L(i, 0) > l
            return 'face', row, not f(-1), not f(1), cold, x % 4
        if self.wood[y][x]:
            return 'tree', x % 2, y % 2, bool(y % 2 and y + 1 < H and self.wood[y + 1][x]), self.cold(x // 2 * 2, y // 2 * 2)
        r = (L(0, -1) < l, L(-1, 0) < l, L(1, 0) < l, L(-1, -1) < l, L(1, -1) < l)
        if any(r):
            return 'rim', k, r, cold
        if (x, y) in self.tall:
            return 'tall', k
        e = self.around(x, y)
        if any(e):
            low = min(self.kind[min(max(y + j, 0), H - 1)][min(max(x + i, 0), W - 1)] for i in (-1, 0, 1) for j in (-1, 0, 1))
            return 'edge', k, low, e
        return 'plain', k, ((x * 7 + y * 13 + x * y) % 11 % 5 if k == SNOW else (x * 5 + y * 3) % 7 == 0 if k == ICE else 0), (x, y) in self.slide

    def around(self, x, y):
        k = self.kind[y][x]
        return self.edges(x, y, lambda i, j: self.kind[j][i] >= k)

    def paint(self, key):
        P, what = self.P, key[0]
        if what == 'stairs':
            return art.stairs(key[1], key[2]), None, 0
        if what == 'face':
            _, row, l, r, cold, v = key
            out = self.pics[SNOW if cold else GRASS].copy()
            out.alpha_composite(art.face(row, l, r, cold, v))
            return out, None, 0
        if what == 'tree':
            _, i, j, below, cold = key
            out = self.pics[SNOW if cold else GRASS].copy()
            im = art.conifer(cold)
            out.alpha_composite(im.crop((i * 16, 16 + j * 16, i * 16 + 16, 32 + j * 16)))
            if below:
                out.alpha_composite(im.crop((i * 16, 0, i * 16 + 16, 16)))
            return out, None, 0
        if what == 'rim':
            _, k, (n, w, e, nw, ne), cold = key
            out = self.pics[k].copy()
            out.alpha_composite(art.rim(n, w, e, nw, ne, cold))
            return out, None, 0
        if what == 'tall':
            im = P.picture(mw.M_TALL)
            return (self.winter(im, .78) if key[1] == SNOW else im), None, MB_TALL
        if what == 'edge':
            _, k, low, e = key
            line = {SNOW: art.SNOW[3], GRASS: (88, 152, 112), DIRT: art.DIRT[3], TROD: art.SNOW[3], ICE: art.ICE[3]}[k]
            return blend(self.pics[k], self.pics[low], line + (255,), e), None, MB_ICE if k == ICE else 0
        _, k, v, slide = key
        if k == SNOW and v in (1, 2):
            return art.snow(v), None, 0
        if k == ICE:
            return art.ice(v), None, MB_ICE if slide else 0
        return self.pics[k], None, MB_POND if k == WATER else 0

    def winter(self, im, amount=1.0):
        out = art.frosty(im, amount)
        for y in range(16):
            for x in range(16):
                if im.getpixel((x, y))[:3] == (112, 192, 160) and im.getpixel((x, y))[3]:
                    out.putpixel((x, y), art.SNOW[1] + (255,))
        return out

    # ------------------------------------------------------------------ the tilesets

    def build(self, preview=None):
        P = self.P = Primary('data/tilesets/primary/general')
        self.pics = {WATER: P.picture(mw.M_SEA), ICE: art.ice(), DIRT: art.gravel(), TROD: art.trodden(), GRASS: P.picture(mw.M_GRASS), SNOW: art.snow()}
        self.known = {}
        b = Builder(None)
        b.cell(Image.new('RGBA', (16, 16), art.SNOW[1] + (255,)))
        ground = {(x, y): self.terrain(b, x, y) for x0, y0, w, h, _, _ in MAPS.values() for x, y in self.area(x0, y0, w, h)}
        firs = [b.cell(*(lambda q: (q[0], None, q[1], q[2]))(self.paint(k))) for k in [('tree', i, j, bool(j), True) for j in (0, 1) for i in (0, 1)]]
        woods = [b.cell(*(lambda q: (q[0], None, q[1], q[2]))(self.paint(('tree', i, j, bool(j), False)))) for j in (0, 1) for i in (0, 1)]
        b.build(PRIMARY, 6)
        register_tileset('TmFrost', PRIMARY, False)
        F = self.F = Primary(PRIMARY)
        frames = [island_art.door_frame(i) for i in range(4)]
        self.out = {}
        for tileset, folder in TILESETS.items():
            names = [n for n in MAPS if TILESET[n] == tileset]
            s = Builder(PRIMARY)
            s.joint([c for f in frames for c in f.getcolors()])
            door = s.cell(None, frames[0].crop((0, 16, 16, 32)), None, MB_DOOR, base=F.meta[0][:4])
            for name in names:
                x0, y0, w, h = MAPS[name][:4]
                blocks = []
                for x, y in self.area(x0, y0, w, h):
                    m = ground[x, y]
                    box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
                    mid, high = (i if i.getbbox() else None for i in (self.mid.crop(box), self.high.crop(box)))
                    beh = F.attr[m] & 0xFF
                    z = 1 if beh == MB_POND else 3
                    if (x, y) in self.doors:
                        n = door
                    elif (x, y) in ENTRY:
                        n = s.cell(None, None, None, MB_EXIT, base=F.meta[m][:4]) if not any(F.meta[m][4:]) or True else m
                    elif mid is None and high is None:
                        n = m
                    else:
                        low = F.picture(m) if any(v & 1023 for v in F.meta[m][4:]) else None
                        if self.solid[y][x]:
                            beh = 0
                        if (x, y) in ARENA_DOOR + CAVE_DOOR:
                            beh = MB_NORTH_DOOR
                        n = s.cell(low, mid if high is None else None, high, beh, base=None if low else F.meta[m][:4], merge=mid if high is not None else None) if not (high is not None and mid is not None and low is None) else \
                            s.cell(F.picture(m), None, high, beh, merge=mid)
                    blocks.append(n | (1 if self.solid[y][x] else 0) << 10 | z << 12)
                self.out[name] = blocks
            s.build(SEC + folder)
            for name in names:
                x0, y0, w, h, lname, layout = MAPS[name]
                border = [m | 1 << 10 | 3 << 12 for m in (woods if name == SLOPE else firs)]
                register(lname, folder, layout, 'gTileset_TmFrost', w, h, self.out[name], border, tileset)
            self.door_art(s, frames, tileset, folder)
        if preview:
            self.P, keep = F, self.P
            self.preview(preview)
            self.P = keep

    def reach(self, start, surf=False, closed=(), slide=True):
        """all cells the player can get to; on ice one slides on until something stops one"""
        seen, todo = {start}, [start]
        ok = lambda c: 0 <= c[0] < W and 0 <= c[1] < H and map_of(*c) is not None and not self.solid[c[1]][c[0]] and c not in closed and (surf or self.kind[c[1]][c[0]] != WATER)
        while todo:
            x, y = todo.pop()
            for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                c = x + i, y + j
                if not ok(c):
                    continue
                while slide and c in self.slide and ok((c[0] + i, c[1] + j)):
                    c = c[0] + i, c[1] + j
                if c not in seen:
                    seen.add(c); todo.append(c)
        return seen

    def check(self):
        walk, far = self.reach((30, 124)), self.reach((30, 124), True)
        print('FROSTHORN: %d cells' % len(walk))
        for n, c in list(DOORS.items()) + [('hut', HUT), ('cave', CAVE_DOOR[0]), ('arena', ARENA_DOOR[0])]:
            if c not in walk:
                print('  ! no way to the door', n)
        for n, ((x, y), (i, j), k) in FIGHTERS.items():
            if any(self.solid[y + j * t][x + i * t] for t in range(k + 1)) or (x, y) not in walk:
                print('  ! something in the way of', n, [(x + i * t, y + j * t) for t in range(k + 1) if self.solid[y + j * t][x + i * t]])
        if DOORS['center'] in self.reach((30, 124), closed=set(GATE)):
            print('  ! there is a way around the wall of snow')
        for x, y in far:
            n = map_of(x, y)
            if n and any(map_of(x + i, y + j) is None for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0))) and (x, y) not in ENTRY:
                print('  ! the map is open at', n, x, y)
        return walk, far


COPSES = ((4, 114, 8, 118), (40, 114, 46, 118), (48, 118, 56, 124), (18, 118, 24, 124), (44, 108 + 2, 50, 112), (26, 96, 32, 100), (4, 104, 8, 108), (40, 88, 46, 92), (48, 84, 54, 88), (12, 84, 16, 88), (38, 78, 44, 80),
          (8, 72, 16, 76), (40, 72, 44, 74), (50, 70, 60, 74), (4, 64, 10, 68), (40, 60, 46, 64), (52, 56, 60, 60), (34, 56 + 2, 40, 62), (44, 52 + 2, 50, 56), (10, 44, 16, 46), (36, 38, 42, 40), (14, 32, 20, 36), (52, 38, 54, 42),
          (40, 26, 46, 28), (46, 20, 52, 24), (12, 28, 18, 30), (70, 46, 74, 52), (80, 46, 84, 48), (96, 46, 100, 50), (70, 70, 74, 72), (108, 56, 110, 64), (72, 34, 76, 36), (98, 34, 108, 36))


def main(preview=None):
    w = Frost()
    w.rnd.seed(31)
    w.lane |= set(SIGNS.values()) | {(a + i * k, b + j * k) for (a, b), (i, j), n in FIGHTERS.values() for k in range(n + 1)}
    w.shape(); w.cliffs(); w.ways(); w.forest(); w.village(); w.things(); w.crowns()
    for n, (x, y) in SIGNS.items():
        if w.used[y][x] or w.wood[y][x]:
            print('  ! no room for the sign', n)
        else:
            w.put(art.snowcap(island_art.sign(), 2) if w.cold(x, y) else island_art.sign(), x, y)
    for m in ((27, 109, 5, 2.4), (13, 110, 4, 2.6), (49, 112.5, 4, 2), (48, 106, 4, 1.6), (29, 102 - 1, 4, 1.6), (12, 101, 4, 2.6), (36, 92, 3.4, 2.6), (14, 86, 3, 2), (44, 86, 4, 2.2), (26, 82, 3, 2.4), (50, 80, 4, 2.4),
              (20, 72, 5, 2.4), (38, 64, 3.6, 2), (14, 62, 4, 2.2), (47, 69.5, 3.4, 1.8), (36, 50, 3, 2.6), (54, 49, 3.6, 2.2), (10, 54, 3.6, 2.4), (24, 40, 4.4, 2.4), (46, 32.5, 4.4, 2), (38, 34, 3, 2.4),
              (24, 23, 3.4, 2), (44, 20, 4, 2.4), (22, 14, 4, 2.4), (44, 10, 4, 2.2)):
        w.meadow(*m)
    w.build(preview)
    return w


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else None).check()
