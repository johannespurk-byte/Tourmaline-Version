#!/usr/bin/env python3
"""Tourmaline: CORALIA ISLE. The whole isle is painted as one big world and then cut into the maps, so
   the edges between two maps always fit. Run from the repository root (then make_maps.py):
     python3 dev_scripts/tourmaline/island/make_world.py [preview.png]
   Three tilesets: TmIsland (village, beaches, the way inland), TmCoast (the coast with the lighthouse) and
   TmGrove (the village in the woods). Near the border between two of them, only metatiles of the primary tileset may be seen; the script checks that."""
import math
import random
import re
import sys
from PIL import Image
import beach_art as beach
import grove_rooms
import trial_art
import island_art as art
import frost_art
from home_art import BLUE, GOLD, GREY, LEAF, LILAC, MINT, OAK, PINK, RED, WALNUT, WHITE
from make_island import MB_DOOR, MB_NORTH_DOOR, SEC, Primary, blend, cobbles, register
from tsbuild import Builder

W, H = 184, 110
#        x, y, w, h in the world, layout, tileset
MAPS = {
    'CoraliaIsle': (26, 48, 40, 34, 'TmIsland', 'LAYOUT_TM_ISLAND'),
    'CoraliaIsle_WestBeach': (0, 48, 26, 34, 'TmIslandWest', 'LAYOUT_TM_ISLAND_WEST'),
    'CoraliaIsle_SouthBeach': (0, 82, 66, 28, 'TmIslandSouth', 'LAYOUT_TM_ISLAND_SOUTH'),
    'CoraliaIsle_Coast': (66, 48, 54, 62, 'TmIslandCoast', 'LAYOUT_TM_ISLAND_COAST'),
    'CoraliaIsle_Trail': (26, 8, 70, 40, 'TmIslandTrail', 'LAYOUT_TM_ISLAND_TRAIL'),
    'Mossgrove': (96, 8, 40, 40, 'TmGrove', 'LAYOUT_TM_GROVE'),
    'Mossgrove_TrialWoods': (136, 8, 48, 40, 'TmGroveTrial', 'LAYOUT_TM_GROVE_TRIAL'),
}
CONNECTIONS = {
    'CoraliaIsle': [('left', 'CoraliaIsle_WestBeach'), ('down', 'CoraliaIsle_SouthBeach'), ('right', 'CoraliaIsle_Coast'), ('up', 'CoraliaIsle_Trail')],
    'CoraliaIsle_WestBeach': [('right', 'CoraliaIsle'), ('down', 'CoraliaIsle_SouthBeach'), ('up', 'CoraliaIsle_Trail')],
    'CoraliaIsle_SouthBeach': [('up', 'CoraliaIsle_WestBeach'), ('up', 'CoraliaIsle'), ('right', 'CoraliaIsle_Coast')],
    'CoraliaIsle_Coast': [('left', 'CoraliaIsle'), ('left', 'CoraliaIsle_SouthBeach'), ('up', 'CoraliaIsle_Trail')],
    'CoraliaIsle_Trail': [('down', 'CoraliaIsle'), ('down', 'CoraliaIsle_Coast'), ('right', 'Mossgrove')],
    'Mossgrove': [('left', 'CoraliaIsle_Trail'), ('right', 'Mossgrove_TrialWoods')],
    'Mossgrove_TrialWoods': [('left', 'Mossgrove')],
}
WOODS = ('CoraliaIsle_Trail', 'Mossgrove', 'Mossgrove_TrialWoods')
TILESETS = {'TmIsland': 'tm_island', 'TmCoast': 'tm_coast', 'TmGrove': 'tm_grove'}
TILESET = {n: {'Mossgrove': 'TmGrove', 'Mossgrove_TrialWoods': 'TmGrove', 'CoraliaIsle_Coast': 'TmCoast'}.get(n, 'TmIsland') for n in MAPS}
SEA, SHALLOW, SAND, GRASS, STONE = range(5)
M_GRASS, M_TALL, M_SEA, M_SHALLOW, M_SAND, M_ROCK, M_FLOWER = 0x001, 0x00D, 0x170, 0x19E, 0x124, 0x18C, 0x004
FOREST = (0x1D4, 0x1D5, 0x1DC, 0x1DD)
# the village, moved from its old place in the middle of the isle
VX, VY = 13, 38
DOORS = dict(home=(24 + VX, 18 + VY), blue=(38 + VX, 18 + VY), mint=(19 + VX, 31 + VY), gold=(41 + VX, 32 + VY), lab=(51, 78))
SIGNS = dict(village=(47, 62), west=(24, 62), pier=(42, 95), trail=(42, 55), coast=(62, 62), lighthouse=(105, 71), lab=(47, 78), dunes=(71, 63),
             grove=(101, 25), arena=(119, 21), trail_end=(90, 24), sands=(12, 59),
             woods=(132, 30), trial=(145, 27), recipe=(162, 14))
GROVE_DOORS = dict(center=(110, 34), mart=(120, 34), house1=(107, 19), house2=(129, 27), house3=(104, 40), house4=(127, 40), herbs=(129, 19))
ARENA = (113, 15)
ARENA_DOOR = ((116, 20), (117, 20))
LIGHT_DOOR = (107, 71)
MOUNTAIN_GATE = (44, 14)                                # 6 x 4 cells: the tunnel to the FROSTHORN (see frost_world.py), its way in: + 2 and + 3, row + 3
MOUNTAIN_DOOR = ((46, 17), (47, 17))
FIRE = (52, 92)                                          # the flame; the logs lie around it
PIER = (43, 95, 4, 9)
PALOSSAND = (13, 66)
SANDYGAST = ((13, 62), (9, 63), (17, 63), (8, 66), (18, 66), (10, 69), (16, 69))


# the way inland: position, direction and sight of the trainers. They stand right beside the path. Nobody gets past them, except the third
TRAINERS = (((43, 42), (1, 0), 4), ((57, 32), (0, 1), 3), ((75, 35), (0, -1), 3), ((83, 31), (0, 1), 2), ((93, 25), (0, 1), 2))
BYPASS = ((75, 35),)
# items there: position, only with SURF and WATERFALL
# the first totem trial, in the woods east of MOSSGROVE (see trial.py)
ALTAR = (158, 12)                                        # 3 x 2 cells
WOODS_GATE = ((134, 28), (134, 29))                      # closed until SILVAN has been beaten
LILIES = ((171, 38), (176, 35), (181, 41))               # the dew is in the last one
FUNGI = ((140, 42), (143, 45), (147, 44))                # the last one glows
STUMP, NETTLE, HONEY_TREE = (141, 39), (180, 22), (143, 12)
TRIAL_FIGHTERS = dict(Flora=((177, 34), (-1, 0), 4), Till=((176, 20), (-1, 0), 3), Runa=((157, 17), (1, 0), 3))
ITEMS = dict(potion=(39, 29, False), balls=(43, 19, False), repel=(80, 37, False), hidden=(51, 19, False), kingdranite=(76, 11, True))


def map_of(x, y):
    for n, r in MAPS.items():
        if r[0] <= x < r[0] + r[2] and r[1] <= y < r[1] + r[3]:
            return n


class World:
    def __init__(self):
        self.kind = [[SEA] * W for _ in range(H)]
        self.mid = Image.new('RGBA', (W * 16, H * 16))
        self.high = Image.new('RGBA', (W * 16, H * 16))
        self.solid = [[False] * W for _ in range(H)]
        self.used = [[False] * W for _ in range(H)]
        self.wood = [[False] * W for _ in range(H)]
        self.ground = {}                                 # cell -> metatile of the primary tileset
        self.doors = set()
        self.lane = set()                                # keep these cells free
        self.rnd = random.Random(11)
        self.beds = []                                   # flowers in the grass: x, y, colour

    def area(self, x, y, w=1, h=1):
        return [(i, j) for j in range(y, y + h) for i in range(x, x + w)]

    def fill(self, x, y, w, h, kind):
        for i, j in self.area(x, y, w, h):
            self.kind[j][i] = kind

    def path(self, *pts):
        """a lane of sand, two cells wide, through these points"""
        for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
            for t in range(max(abs(x2 - x1), abs(y2 - y1)) + 1):
                n = max(1, max(abs(x2 - x1), abs(y2 - y1)))
                x, y = round(x1 + (x2 - x1) * t / n), round(y1 + (y2 - y1) * t / n)
                for c in self.area(x, y, 2, 2):
                    if self.kind[c[1]][c[0]] == GRASS:
                        self.kind[c[1]][c[0]] = SAND
                    self.lane.add(c)

    def put(self, im, x, y, over=0, solid=True):
        """places a picture at cell x, y; its first `over` rows cover the player"""
        w, h = -(-im.width // 16), -(-im.height // 16)
        if im.width != 64 and any(self.kind[y + h - 1][i] < SAND for i in range(x, x + w)):
            print('  ! in the water:', x, y)
        if any(self.used[y + j][i] for i in range(x, x + w) for j in range(over, h)):
            print('  ! on top of something else:', x, y)
        full = Image.new('RGBA', (w * 16, h * 16))
        full.alpha_composite(im)
        for i, j in self.area(x, y, w, h):
            c = full.crop(((i - x) * 16, (j - y) * 16, (i - x) * 16 + 16, (j - y) * 16 + 16))
            if c.getbbox() is None:
                continue
            top = j - y < over
            (self.high if top else self.mid).alpha_composite(c, (i * 16, j * 16))
            self.used[j][i] = True
            if solid and not top:
                self.solid[j][i] = True

    def block(self, x, y, rows):
        """a building of the primary tileset; the first row may be walked behind"""
        for j, r in enumerate(rows):
            for i, m in enumerate(r):
                self.ground[x + i, y + j] = m
                self.used[y + j][x + i] = True
                self.solid[y + j][x + i] = j > 0

    def free(self, x, y, w, h, kind=GRASS, gap=0, seam=False):
        if not seam and any(self.seam(i, j) for i, j in self.area(x, y, w, h)):
            return False
        for i, j in self.area(x - gap, y - gap, w + 2 * gap, h + 2 * gap):
            if not (0 <= i < W and 0 <= j < H) or self.used[j][i] or self.wood[j][i] or self.solid[j][i] or self.kind[j][i] != kind or (i, j) in self.ground or (i, j) in self.lane:
                return False
        return True

    # ------------------------------------------------------------------ land, sea and woods

    def shape(self):
        def coast(v, seed):
            return 1.3 * math.sin(v * .33 + seed) + .8 * math.sin(v * .71 + 2 * seed)
        for y in range(48, H):
            for x in range(W):
                left = x - 4 - coast(y, 1) - (max(0, 57 - y) * 1.5) - max(0, y - 92) * 1.2
                down = 98 + coast(x, 2) * .8 - max(0, x - 92) * .8 - max(0, 14 - x) * .9 - y
                right = 113 + coast(y, 3) - x - max(0, y - 76) * .5
                top = y - 53 - coast(x, 4) * .4 if x < 26 else y - 56 if x >= 110 else 99
                d = min(left, down, right, top)
                sandy = min(left - 13 - 6 * math.exp(-((y - 65) / 6) ** 2), down - 10, right - 4)
                if x > 66:
                    sandy = min(right - 4, down - 9 - 2 * math.sin(x * .3))
                self.kind[y][x] = SEA if d < 0 else SHALLOW if d < 2.2 else SAND if sandy < 0 else GRASS
        for y in range(56):
            for x in range(26, W if y < 48 else 40):
                self.kind[y][x] = GRASS
        for _ in range(5):                               # every area is at least two cells thick, so that the edges fit
            for k in (SHALLOW, SAND, GRASS):
                for y in range(49, H - 1):
                    for x in range(1, W - 1):
                        if self.kind[y][x] == k:
                            v = [self.kind[y + j][x + i] >= k for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
                            if not (v[0] or v[1]) or not (v[2] or v[3]):
                                self.kind[y][x] = k - 1

    def woods(self):
        """trees of the primary tileset, always on even cells"""
        def tree(x, y, on=True):
            for i, j in self.area(x // 2 * 2, y // 2 * 2, 2, 2):
                if 0 <= i < W and 0 <= j < H and (not on or self.kind[j][i] == GRASS):
                    self.wood[j][i] = on
        for y in range(0, 48, 2):                        # the inland is one big forest ...
            for x in range(26, W, 2):
                tree(x, y)
        for x0, y0, x1, y1 in CLEARINGS:                 # ... with clearings
            for x, y in self.area(x0, y0, x1 - x0, y1 - y0):
                self.wood[y][x] = False
        for y in range(48, 52, 2):                       # north of the village and of the coast
            for x in range(26, W, 2):
                if not 42 <= x < 48:
                    tree(x, y)
        for x0, y0, x1, y1 in ((66, 52, 120, 56), (78, 56, 112, 58), (90, 58, 112, 60), (64, 52, 70, 58), (26, 52, 34, 56), (26, 56, 30, 58), (56, 52, 64, 54), (20, 54, 28, 58)):
            for y in range(y0, y1, 2):
                for x in range(x0, x1, 2):
                    if all(self.kind[j][i] == GRASS for i, j in self.area(x, y, 2, 2)):
                        tree(x, y)
        for x, y in COPSE:
            if all(self.kind[j][i] == GRASS and (i, j) not in self.lane for i, j in self.area(x, y, 2, 2)):
                tree(x, y)
        for y in range(H):
            for x in range(W):
                if self.wood[y][x]:
                    self.solid[y][x] = True

    # ------------------------------------------------------------------ the village on the shore

    def village(self):
        v = lambda x, y: (x + VX, y + VY)
        for y in range(24, 33):                          # the square in the middle
            for x in range(24, 40):
                if math.hypot((x + .5 - 32) / 5.9, (y + .5 - 28.5) / 4.7) < 1 and 25 < x < 38:
                    self.kind[y + VY][x + VX] = STONE
        self.path((20, 60), (66, 60)); self.path((66, 60), (74, 60))
        self.path((44, 60), (44, 62)); self.path((44, 70), (44, 96)); self.path((44, 44), (44, 60)); self.path((31, 72), (56, 72))
        self.path((37, 57), (37, 60)); self.path((51, 57), (51, 60)); self.path((32, 70), (32, 72)); self.path((54, 71), (54, 72)); self.path((44, 79), (51, 79))
        for (n, (x, y)), a in zip(DOORS.items(), ((7, RED, PINK, True), (5, BLUE, PINK, False), (5, MINT, GOLD, False), (5, GOLD, PINK, False))):
            self.put(art.house(a[0], a[1], a[2], gable=a[3]), x - a[0] // 2, y - 4, over=1)
            self.doors.add((x, y))
            self.solid[y][x] = False
        x, y = DOORS['lab']
        self.put(beach.lab(), x - 3, y - 4, over=1)
        self.doors.add((x, y))
        self.solid[y][x] = False
        self.put(art.fountain(), *v(31, 27))
        for x, y in ((26, 25), (37, 25)):
            self.put(art.lamppost(), *v(x, y), over=1)
        for x, y in ((28, 31), (34, 31)):
            self.put(art.bench(), *v(x, y))
        self.put(art.mailbox(), *v(26, 19))
        for n, x, y in ((3, 21, 20), (3, 35, 20), (2, 16, 33), (2, 36, 33)):
            self.put(art.fence(n), *v(x, y))
        for i, (x, y, c) in enumerate(((21, 19, PINK), (22, 19, GOLD), (23, 19, RED), (35, 19, LILAC), (36, 19, PINK), (37, 19, GOLD),
                                       (17, 32, RED), (18, 32, GOLD), (36, 32, LILAC), (37, 32, PINK), (28, 19, GOLD), (29, 19, PINK), (28, 20, LILAC), (29, 20, RED))):
            self.put(art.flowerbed(c, i % 2), *v(x, y), solid=False)
        for x, y, c in ((20, 18, PINK), (28, 18, None), (35, 18, None), (41, 18, PINK), (16, 31, None), (22, 31, PINK), (38, 32, None), (44, 31, PINK)):
            if not self.used[y + VY][x + VX]:
                self.put(art.bush(c), *v(x, y))

    # ------------------------------------------------------------------ the beaches

    @staticmethod
    def centre(im):
        """two cells wide -> in the middle of three"""
        out = Image.new('RGBA', (48, im.height))
        out.paste(im, (8, 0))
        return out

    def beaches(self):
        self.put(art.pier(PIER[2], PIER[3]), PIER[0], PIER[1], solid=False)
        # west: the castles of sand; their POKéMON are objects
        keep = {c for x, y in SANDYGAST + (PALOSSAND,) for c in self.area(x - 2, y - 2, 5, 4)}
        keep |= set(self.area(FIRE[0] - 4, FIRE[1] - 3, 10, 8)) | set(self.area(18, 88, 17, 8))
        keep |= set(SIGNS.values())
        self.put(art.sandcastle(), 18, 75)
        self.put(beach.driftwood(), 9, 73)
        self.put(beach.driftwood(), 13, 78)
        self.put(beach.surfboard(BLUE), 21, 64, over=1); self.put(beach.surfboard(RED), 22, 64, over=1)
        self.put(art.umbrella(RED), 18, 71, over=1)
        self.put(beach.boat(), 15, 57)
        self.put(beach.bottle(), 7, 71)
        # south: the camp fire, the stand, volleyball
        x, y = FIRE
        self.put(self.centre(beach.firewood()), x - 1, y - 1)
        self.put(beach.log_seat(), x - 4, y); self.put(beach.log_seat(), x + 3, y); self.put(self.centre(beach.log_seat()), x - 1, y + 2)
        self.put(beach.stand(), 35, 86, over=1)
        self.put(beach.net(), 24, 91, over=1)
        self.put(beach.watchtower(), 38, 91, over=1)
        for i, (x, y, c) in enumerate(((13, 90, RED), (55, 87, RED), (29, 88, RED))):
            self.put(art.umbrella(c), x, y, over=1)
        for x, y, c in ((16, 91, BLUE), (52, 88, BLUE), (26, 89, BLUE)):
            self.put(beach.lounger(c), x, y)
        self.put(art.sandcastle(), 32, 92)
        for x, y in ((3, 60), (2, 90), (6, 102), (22, 104), (37, 103), (52, 104), (63, 101), (1, 70), (8, 50), (80, 101), (98, 98), (116, 82), (117, 62), (112, 92)):
            for i, j in ((0, 0), (1, 1), (0, 2))[:2 + (x + y) % 2]:
                if x + i < W and y + j < H and self.kind[y + j][x + i] == SEA and not self.used[y + j][x + i]:
                    self.ground[x + i, y + j] = M_ROCK
                    self.solid[y + j][x + i] = True
        for x in range(110, 120):                        # the end of the world in the north east
            if self.kind[54][x] == SEA:
                self.ground[x, 54] = M_ROCK
                self.solid[54][x] = True
        palms = []

        def palm(x, y):
            if self.free(x, y, 2, 3, SAND) and not any(c in keep for c in self.area(x, y, 2, 3)) and all(math.hypot(x - a, y - c) > 4 for a, c in palms):
                self.put(art.palm(), x, y, over=1)
                palms.append((x, y))
        for x, y in ((21, 57), (19, 67), (21, 73), (9, 59), (21, 77), (11, 80), (17, 84), (22, 86), (30, 86), (48, 86), (56, 84), (63, 84), (41, 85), (10, 86), (69, 90), (76, 88), (84, 88)):
            palm(x, y)
        for _ in range(4000):
            if len(palms) < 34:
                x, y = self.rnd.randrange(4, 118), self.rnd.randrange(54, 100)
                if self.free(x - 1, y + 2, 4, 2, SAND):
                    palm(x, y)
        n = 0
        while n < 34:
            x, y = self.rnd.randrange(2, 118), self.rnd.randrange(54, 100)
            if self.free(x, y, 1, 1, SAND, 0) and all(self.kind[y + j][x + i] == SAND for i in (-1, 0, 1) for j in (-1, 0, 1)) and (x, y) not in keep and map_of(x, y) != 'CoraliaIsle':
                self.put(beach.footprints() if n % 4 == 3 else art.shells(n % 2), x, y, solid=False)
                n += 1

    # ------------------------------------------------------------------ the way inland

    def trail(self):
        # the lake, the cliff and the pool above it
        for y in range(18, 32):
            for x in range(60, 82):
                d = math.hypot((x + .5 - 70.5) / 9.2, (y + .5 - 22.5) / 6.6) + .04 * math.sin(math.atan2(y - 22, x - 70) * 5)
                if d < 1 and y >= 20:
                    self.kind[y][x] = SEA if d < .66 else SHALLOW if d < .84 else SAND
        for x, y in self.area(63, 10, 16, 7):
            d = math.hypot((x + .5 - 70.5) / 6, (y + .5 - 14) / 4.4)
            self.kind[y][x] = SEA if d < .62 else SHALLOW if d < .86 else SAND if d < 1.1 else GRASS
        self.fill(66, 16, 9, 1, SAND); self.fill(67, 16, 7, 1, SHALLOW); self.fill(68, 20, 5, 2, SEA); self.fill(67, 20, 7, 1, SEA)
        for x in range(62, 80):                          # the cliff
            for y, m in ((17, 0x87), (18, 0xA9), (19, 0xA9)):
                self.ground[x, y] = m
                self.kind[y][x] = GRASS
                self.solid[y][x] = True
        for x in (69, 70, 71):
            self.kind[16][x] = self.kind[15][x] = SEA
            for y, m in ((17, 0xB3), (18, 0xB9), (19, 0xB9),):
                self.ground[x, y] = m
                self.solid[y][x] = False
        self.path((44, 47), (44, 34)); self.path((44, 34), (64, 33)); self.path((64, 33), (72, 33)); self.path((72, 33), (84, 32)); self.path((84, 32), (84, 26), (95, 26))
        for cx, cy, rx, ry in ((49, 37.5, 3.6, 2), (40.5, 34, 2.4, 3), (47.5, 25, 3.4, 4), (77.5, 27, 1.8, 3), (63, 28, 1.8, 3.2), (78.5, 36, 2.6, 1.6), (62, 36.4, 3, 1.4), (88, 30.5, 2.8, 2), (87.5, 23.4, 3, 1.2)):
            self.meadow(cx, cy, rx, ry)
        for x, y, c in ((43, 29, None), (52, 32, PINK), (39, 38, PINK), (60, 31, None), (81, 35, PINK), (68, 36, None), (74, 13, PINK), (65, 12, PINK), (90, 32, None)):
            if self.free(x, y, 1, 1):
                self.put(art.bush(c), x, y)
        for x, y, c in ((41, 30, RED), (52, 38, LILAC), (68, 34, RED), (82, 30, GOLD), (86, 33, RED), (45, 21, LILAC)):
            if self.free(x, y, 1, 1):
                self.put(beach.mushrooms(RED), x, y, solid=False)
        x0, y0 = MOUNTAIN_GATE
        for x in range(x0, x0 + 6):
            for y, m in ((y0 + 1, 0x87), (y0 + 2, 0xA9), (y0 + 3, 0xA9)):
                self.ground[x, y] = m
                self.solid[y][x] = True
        self.put(frost_art.tunnel_mouth(), x0 + 2, y0 + 2)
        for x, y in MOUNTAIN_DOOR:
            self.solid[y][x] = False
        self.path((46, 18), (46, 24)); self.path((46, 24), (44, 30))
        self.put(beach.stump(), 50, 20); self.put(beach.stump(), 80, 24)
        self.put(art.bush(PINK), 42, 42); self.put(art.bush(None), 83, 30)      # close the gaps behind two of the trainers
        self.flowers(((38, 28, 54, 40), (60, 24, 82, 38), (42, 18, 52, 30)), 22)

    def meadow(self, cx, cy, rx, ry):
        for y in range(H):
            for x in range(W):
                if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1 and self.free(x, y, 1, 1, seam=True) and all(
                        self.kind[y + j][x + i] == GRASS for i in (-1, 0, 1) for j in (-1, 0, 1) if y + j < H and x + i < W):
                    self.ground[x, y] = M_TALL

    def flowers(self, boxes, count):
        n = tries = 0
        while n < count and tries < 9000:
            tries += 1
            b = boxes[n % len(boxes)]
            x, y = self.rnd.randrange(b[0], b[2]), self.rnd.randrange(b[1], b[3])
            if self.free(x, y, 1, 1) and self.kind[y][x] == GRASS:
                self.put(art.flowerbed((PINK, GOLD, RED, LILAC)[n % 4], self.rnd.randrange(2)), x, y, solid=False)
                self.beds.append((x, y, n % 4))
                n += 1

    # ------------------------------------------------------------------ the coast with the lighthouse

    def coast(self):
        self.path((74, 60), (82, 66)); self.path((82, 66), (82, 74)); self.path((82, 74), (94, 78)); self.path((94, 78), (104, 73)); self.path((82, 74), (76, 82)); self.path((76, 82), (74, 90))
        self.put(art.lighthouse(), 106, 65, over=2)
        self.solid[LIGHT_DOOR[1]][LIGHT_DOOR[0]] = False
        self.put(art.bench(), 101, 71); self.put(art.fence(3), 102, 68)
        self.put(beach.tidepool(), 88, 91); self.put(beach.driftwood(), 80, 91); self.put(beach.boat(), 96, 88)
        self.put(art.umbrella(GOLD), 76, 93, over=1); self.put(beach.surfboard(MINT), 79, 93, over=1)
        kinds = [art.tree(), art.tree(PINK, dark=PINK[3]), art.tree(LEAF, RED)]
        for i, (x, y) in enumerate(((70, 65), (75, 71), (89, 62), (96, 63), (89, 81), (99, 80), (70, 77), (103, 61), (78, 62), (68, 84), (87, 70), (100, 66), (71, 58))):
            if self.free(x, y, 2, 3):
                self.put(kinds[i % 3], x, y, over=1)
        for cx, cy, rx, ry in ((77, 68, 3.2, 3), (72, 72, 3, 3), (91, 72, 4, 3), (95, 68, 3, 2.4), (86, 79, 3, 2), (72, 81, 2.6, 2.4), (94, 83, 3, 1.8), (86, 63, 3, 2)):
            self.meadow(cx, cy, rx, ry)
        self.flowers(((66, 58, 82, 86), (84, 58, 108, 84)), 30)
        for i, (x, y) in enumerate(((36, 78), (52, 76), (60, 66), (60, 78), (28, 64), (29, 74), (33, 64), (58, 54), (40, 76), (28, 79))):   # trees of the village
            if self.free(x, y, 2, 3):
                self.put(kinds[i % 2 * 2], x, y, over=1)
        self.flowers(((26, 52, 65, 82), (36, 62, 60, 82)), 26)

    # ------------------------------------------------------------------ the village in the woods

    def grove(self):
        self.path((96, 26), (112, 26)); self.path((113, 26), (113, 36)); self.path((112, 26), (124, 26)); self.path((116, 21), (116, 26)); self.path((107, 20), (107, 26))
        self.path((110, 36), (123, 36)); self.path((120, 35), (120, 36)); self.path((110, 35), (113, 35)); self.path((129, 20), (129, 22)); self.path((124, 22), (129, 22)); self.path((124, 22), (124, 36))
        self.path((126, 28), (129, 28)); self.path((108, 36), (112, 36)); self.path((108, 36), (108, 41), (104, 41)); self.path((123, 36), (123, 41), (127, 41))
        x, y = GROVE_DOORS['center']
        self.put(grove_rooms.center_house(), x - 2, y - 4, over=1)
        self.doors.add((x, y))
        x, y = GROVE_DOORS['mart']
        self.put(grove_rooms.mart_house(), x - 2, y - 4, over=1)
        self.doors.add((x, y))
        for n, a, b in (('house1', WALNUT, GOLD), ('house2', LEAF, RED), ('house3', LEAF, PINK), ('house4', WALNUT, RED)):
            x, y = GROVE_DOORS[n]
            self.put(art.house(5, a, b), x - 2, y - 4, over=1)
            self.doors.add((x, y))
        x, y = GROVE_DOORS['herbs']
        self.put(beach.herb_shop(), x - 2, y - 4, over=1)
        self.doors.add((x, y))
        for x, y in GROVE_DOORS.values():
            self.solid[y][x] = False
        self.path((129, 28), (139, 28))                  # to the woods in the east
        for y in (26, 30):
            self.put(trial_art.pole(), 133, y, over=1)
        self.put(beach.arena(), *ARENA, over=1)
        for x, y in ARENA_DOOR:
            self.solid[y][x] = False
        self.put(beach.well(), 116, 29)
        self.put(beach.stump(), 104, 23); self.put(beach.stump(), 122, 40); self.put(beach.stump(), 105, 29)
        for x, y in ((109, 24), (119, 24), (109, 38), (122, 38)):
            self.put(art.lamppost(), x, y, over=1)
        for x, y in ((114, 38), (106, 30)):
            self.put(art.bench(), x, y)
        for i, (x, y) in enumerate(((105, 20), (106, 20), (110, 20), (126, 20), (132, 20), (101, 41), (107, 41), (108, 41), (124, 41), (130, 41), (131, 41), (126, 28), (132, 28))):
            if self.free(x, y, 1, 1):
                self.put(art.flowerbed((PINK, GOLD, RED, LILAC)[i % 4], i % 4), x, y, solid=False)
        for i, (x, y) in enumerate(((105, 23), (99, 29), (106, 33), (115, 41), (118, 41), (122, 19), (101, 21), (133, 33), (128, 32), (100, 37))):
            if self.free(x, y, 1, 1):
                self.put(beach.mushrooms((RED, LILAC, GOLD)[i % 3]), x, y, solid=False)
        self.flowers(((104, 18, 134, 42),), 24)

    # ------------------------------------------------------------------ the woods of the first totem trial

    def trial_woods(self):
        self.path((139, 28), (158, 28)); self.path((158, 28), (158, 14)); self.path((142, 28), (142, 16)); self.path((142, 28), (142, 40))
        self.path((158, 28), (158, 32)); self.path((158, 32), (172, 32)); self.path((172, 32), (172, 36)); self.path((158, 24), (172, 24)); self.path((172, 24), (172, 18))
        for y in range(34, 46):                          # the pond
            for x in range(168, 184):
                d = math.hypot((x + .5 - 176.5) / 4.6, (y + .5 - 40) / 3.6)
                if d < 1.1 and self.kind[y][x] == GRASS:
                    self.kind[y][x] = SHALLOW if d < .74 else SAND
        self.put(trial_art.altar(), *ALTAR, over=0)
        for x in (155, 163):
            self.put(trial_art.pole(), x, 11, over=1)
        self.put(beach.stump(), *STUMP); self.put(art.bush(None), *NETTLE); self.put(art.tree(LEAF, GOLD), *HONEY_TREE, over=1)
        for c in LILIES:
            self.put(trial_art.lily(), *c)
        for c, k in zip(FUNGI, (RED, GOLD, BLUE)):
            self.put(beach.mushrooms(k), *c)
        for x, y, c in ((156, 12, PINK), (162, 12, PINK), (154, 14, None), (165, 13, None), (151, 12, PINK), (166, 16, PINK), (148, 27, None), (164, 34, PINK), (139, 18, None), (181, 34, PINK), (174, 15, None)):
            if self.free(x, y, 1, 1):
                self.put(art.bush(c), x, y)
        for i, (x, y) in enumerate(((156, 14), (157, 11), (161, 11), (162, 15), (156, 15), (157, 13), (161, 13), (153, 12), (165, 11), (154, 16), (163, 16))):
            if self.free(x, y, 1, 1):
                self.put(art.flowerbed((PINK, GOLD, LILAC)[i % 3], i % 2), x, y, solid=False)
        for cx, cy, rx, ry in ((154.5, 25, 2.8, 2.4), (154.5, 33, 2.8, 2.2), (163, 30.6, 2.8, 1.6), (146, 17, 2.4, 2.2), (146.5, 41, 2.8, 2.2), (176, 16.6, 4, 2), (178, 25, 3.4, 2.2), (170.6, 42, 2.4, 1.8)):
            self.meadow(cx, cy, rx, ry)
        self.flowers(((138, 24, 148, 34), (152, 22, 166, 36), (138, 38, 150, 46), (168, 30, 182, 44), (170, 14, 182, 28), (138, 12, 148, 20)), 42)

    # ------------------------------------------------------------------ metatiles

    def edges(self, x, y, test):
        def out(i, j):
            i, j = min(max(x + i, 0), W - 1), min(max(y + j, 0), H - 1)
            return not test(i, j)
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

    def tree_tile(self, x, y):
        w = lambda i, j: not (0 <= i < W and 0 <= j < H) or self.wood[j][i]
        a, b = x // 2 * 2, y // 2 * 2
        if y == b:
            return (0x1D4 if w(a - 1, y) else 0x1D6) if x == a else (0x1D5 if w(a + 2, y) else 0x1D7)
        if w(x, b + 2):
            return 0x1DC if x == a else 0x1DD
        return (0x1E4 if w(a - 1, y) else 0x1E6) if x == a else (0x1E5 if w(a + 2, y) else 0x1E7)

    def seam(self, x, y):
        return 87 <= x < 105 and y < 48 or 58 <= x < 74 and y >= 48

    def build(self, preview=None):
        P = self.P = Primary('data/tilesets/primary/general')
        grass, sand = P.picture(M_GRASS), P.picture(M_SAND)
        green = (112, 192, 160, 255)
        plain = Image.new('RGBA', (16, 16), green)
        line = (200, 152, 80, 255)
        stone = cobbles()
        frames = [art.door_frame(i) for i in range(4)]
        self.out = {}
        for tileset, folder in TILESETS.items():
            names = [n for n in MAPS if TILESET[n] == tileset]
            b = Builder('data/tilesets/primary/general')
            for a, c in ((GREY[0], WHITE[2]), (GREY[1], WHITE[3]), (GREY[2], BLUE[3]), (OAK[2], WALNUT[0]), (OAK[3], WALNUT[1]), (MINT[3], LEAF[3]),
                         (PINK[3], RED[3]), (GOLD[3], WALNUT[1]), (LILAC[0], PINK[0]), (LILAC[1], BLUE[1]), (LILAC[2], BLUE[2]), (LILAC[3], BLUE[3]),
                         (art.WALL[1], art.WALL[0]), (art.WALL[2], OAK[0]), (art.WALL[3], WALNUT[0])):
                b.alias[a] = c
            # the door comes first: its number is known to the door animation
            b.joint([c for f in frames for c in f.getcolors()])
            door = b.cell(None, frames[0].crop((0, 16, 16, 32)), None, MB_DOOR, base=P.meta[M_GRASS][:4])
            for name in names:
                x0, y0, w, h = MAPS[name][:4]
                blocks = [self.cell(b, x, y, door, plain, grass, sand, stone, line, green) for y in range(y0, y0 + h) for x in range(x0, x0 + w)]
                self.out[name] = blocks
            if 'Mossgrove' in names:                     # the door of the GYM with its padlock, for the script of the map
                x, y = ARENA
                self.mid.paste(beach.arena(True).crop((0, 16, 128, 96)), (x * 16, y * 16 + 16))
                self.locked = {c: self.cell(b, *c, door, plain, grass, sand, stone, line, green) & 1023 for c in self.area(x + 3, y + 4, 2, 2)}
                self.mid.paste(beach.arena().crop((0, 16, 128, 96)), (x * 16, y * 16 + 16))
            b.build(SEC + folder)
            for name in names:
                x0, y0, w, h, lname, layout = MAPS[name]
                border = [m | 1 << 10 for m in FOREST] if name in WOODS else [M_SEA | 1 << 12] * 4
                register(lname, folder, layout, 'gTileset_General', w, h, self.out[name], border, tileset)
            if self.doors & {(x, y) for n in names for x, y in self.area(*MAPS[n][:4])}:
                self.door_art(b, frames, tileset, folder)
        if preview:
            self.preview(preview)

    def look(self, x, y, plain, sand, stone, line):
        """(ground picture or None, primary metatile or None) of a cell"""
        k = self.kind[y][x]
        if (x, y) in self.ground:
            return None, self.ground[x, y]
        if self.wood[y][x]:
            return None, self.tree_tile(x, y)
        if y + 1 < H and self.wood[y + 1][x] and k == GRASS and not self.used[y][x] and not any(self.edges(x, y, lambda i, j: self.kind[j][i] >= GRASS)):
            return None, 0x1CE + x % 2                   # the top of the tree below
        if k == SEA:
            return None, M_SEA
        if k == SHALLOW:
            return None, self.water(x, y)
        if k == SAND:
            if self.seam(x, y) and all(self.kind[min(y + j, H - 1)][x + i] >= SAND for i in (-1, 0, 1) for j in (-1, 0, 1)):   # the straight sandy path of the primary tileset
                n, e, s, w = self.edges(x, y, lambda i, j: self.kind[j][i] == SAND)[:4]
                return None, 0x118 + (0 if n else 16 if s else 8) + (0 if w else 2 if e else 1)
            return None, self.water(x, y)
        if k == GRASS:
            e = self.edges(x, y, lambda i, j: self.kind[j][i] >= GRASS)
            if any(e) and not self.seam(x, y):
                return blend(plain, sand, line, e), None
            return None, M_GRASS
        e = self.edges(x, y, lambda i, j: self.kind[j][i] == STONE)
        sandy = any(self.kind[y + j][x + i] == SAND for i in (-1, 0, 1) for j in (-1, 0, 1))
        return (blend(stone, sand if sandy else plain, WHITE[3] + (255,), e) if any(e) else stone), None

    def cell(self, b, x, y, door, plain, grass, sand, stone, line, green):
        P = self.P
        box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
        mid, high = (i if i.getbbox() else None for i in (self.mid.crop(box), self.high.crop(box)))
        low, m = self.look(x, y, plain, sand, stone, line)
        base, beh, z = None, 0, 3
        if low is not None and self.kind[y][x] == GRASS and not (mid and high):   # quarters without an edge keep the real grass
            base = [v if low.crop((i % 2 * 8, i // 2 * 8, i % 2 * 8 + 8, i // 2 * 8 + 8)).getcolors() == [(64, green)] else None for i, v in enumerate(P.meta[M_GRASS][:4])]
        if m is not None and (P.attr[m] & 0xFF) in (0x15, 0x10, 0x11, 0x12, 0x13):
            z = 1
        planks = PIER[0] <= x < PIER[0] + PIER[2] and PIER[1] <= y < PIER[1] + PIER[3]
        if planks:
            z = 3
        if (x, y) in self.doors:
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
            if (x, y) in ARENA_DOOR + (LIGHT_DOOR,) + MOUNTAIN_DOOR:
                beh = MB_NORTH_DOOR
            n = b.cell(low, mid if high is None else None, high, beh, base=base if low else P.meta[m][:4], merge=mid if high is not None else None)
        return n | (1 if self.solid[y][x] else 0) << 10 | z << 12

    def preview(self, path):
        """the whole world as the game shows it, read back from the finished files"""
        im = Image.new('RGBA', (W * 16, H * 16))
        prim = {}
        for tileset, folder in TILESETS.items():
            second, pics = Primary(SEC + folder), {}
            for name, (x0, y0, w, h, _, _) in MAPS.items():
                if TILESET[name] != tileset:
                    continue
                for n, m in enumerate(self.out[name]):
                    m &= 1023
                    if m < 512:
                        if m not in prim:
                            prim[m] = self.P.picture(m)
                        c = prim[m]
                    else:
                        if m not in pics:
                            pics[m] = self.both(second, second.meta[m - 512])
                        c = pics[m]
                    im.paste(c, ((x0 + n % w) * 16, (y0 + n // w) * 16))
        im.convert('RGB').save(path)

    def both(self, second, entries):
        out = Image.new('RGBA', (16, 16))
        for k, e in enumerate(entries):
            t, p = e & 1023, e >> 12
            src, n = (self.P, t) if t < 512 else (second, t - 512)
            pal = (self.P if p < 6 else second).pals[p]
            for i in range(64):
                a = i ^ (7 if e & 0x400 else 0) ^ (56 if e & 0x800 else 0)
                v = src.px[n % src.w * 8 + a % 8, n // src.w * 8 + a // 8] & 15
                if v:
                    out.putpixel((k % 2 * 8 + i % 8, k // 2 % 2 * 8 + i // 8), pal[v] + (255,))
        return out

    # ------------------------------------------------------------------ checks

    def reach(self, start, surf=False, fall=False, closed=()):
        """all cells the player can get to"""
        seen, todo = {start}, [start]
        while todo:
            x, y = todo.pop()
            for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                c = x + i, y + j
                if c in seen or not (0 <= c[0] < W and 0 <= c[1] < H) or map_of(*c) is None or self.solid[c[1]][c[0]] or c in closed:
                    continue
                g = self.ground.get(c)
                pier = PIER[0] <= c[0] < PIER[0] + PIER[2] and PIER[1] <= c[1] < PIER[1] + PIER[3]
                water = (self.kind[c[1]][c[0]] == SEA and not pier) if g is None else self.P.attr[g] & 0xFF in (0x15, 0x10)
                if g is not None and self.P.attr[g] & 0xFF == 0x13 and not fall or water and not surf:
                    continue
                seen.add(c); todo.append(c)
        return seen

    def check(self):
        walk = self.reach((44, 61))
        far = self.reach((44, 61), True, True)
        print('walk: %d cells, with SURF and WATERFALL: %d' % (len(walk), len(far)))
        bad = {}
        for x, y in far:
            here = map_of(x, y)
            shown = {here} | {n for _, n in CONNECTIONS[here]}
            woods = here in WOODS
            for j in range(-5, 6):
                for i in range(-8, 9):
                    a, b = x + i, y + j
                    m = map_of(a, b)
                    if m in shown:
                        if TILESET[m] != TILESET[here] and not self.primary(a, b):
                            bad.setdefault((here, 'own metatile near the other tileset'), set()).add((a, b))
                        continue
                    for p, q in ((a - 1, b), (a + 1, b), (a, b - 1), (a, b + 1)):   # the border next to a map
                        if map_of(p, q) in shown and not (self.wood[q][p] if woods else self.kind[q][p] == SEA or p == 26 and q < 48):
                            bad.setdefault((here, 'land ends at the border of the map'), set()).add((p, q))
        for k, v in bad.items():
            print('  !', k, len(v), sorted(v)[:12])
        for (x, y), (i, j), n in TRAINERS:
            line = {(x + i * k, y + j * k) for k in range(n + 1)}
            if any(self.solid[b][a] for a, b in line) or (GROVE_DOORS['center'] in self.reach((44, 61), closed=line)) != ((x, y) in BYPASS):
                print('  ! wrong way around the trainer at', x, y, [c for c in line if self.solid[c[1]][c[0]]])
        for n, ((x, y), (i, j), k) in TRIAL_FIGHTERS.items():
            if any(self.solid[y + j * t][x + i * t] for t in range(k + 1)):
                print('  ! something in the way of', n)
        for n, (x, y, only) in ITEMS.items():
            if (x, y) not in far or only != ((x, y) not in walk):
                print('  ! item', n, (x, y) in walk, (x, y) in far)
        for x, y in SANDYGAST + (PALOSSAND,):
            if self.kind[y][x] != SAND or (x, y) not in walk:
                print('  ! no sand at', x, y)
        for n, c in list(DOORS.items()) + list(GROVE_DOORS.items()):
            if c not in walk or self.kind[c[1] + 1][c[0]] != SAND:
                print('  ! no way to the door', n)
        return walk, far

    def primary(self, x, y):
        box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
        return self.mid.crop(box).getbbox() is None and self.high.crop(box).getbbox() is None and (
            self.kind[y][x] != STONE and (self.seam(x, y) or self.kind[y][x] != GRASS or not any(self.edges(x, y, lambda i, j: self.kind[j][i] >= GRASS))))

    def door_art(self, b, frames, tileset, file):
        """the opening door: 3 pictures of 16x32"""
        p = b.sets[b.joints[0]]
        lut = {c: i for i, c in reversed(list(enumerate(b.lists[p]))) if i}
        im = Image.new('P', (16, 96))
        im.putpalette([i * 17 for i in range(16) for _ in range(3)])
        for n, f in enumerate(frames[1:]):
            for y in range(32):
                for x in range(16):
                    im.putpixel((x, n * 32 + y), lut[tuple(v >> 3 for v in b.alias.get(f.getpixel((x, y))[:3], f.getpixel((x, y)))[:3])])
        im.save('graphics/door_anims/%s.png' % file, bits=4)
        t = open('src/field_door.c').read()
        s = 'static const u8 sDoorAnimPalettes_%s[] = {%s};\n' % (tileset, ', '.join([str(p)] * 8))
        if 'sDoorAnimPalettes_%s[]' % tileset in t:
            t = re.sub(r'static const u8 sDoorAnimPalettes_%s\[\] = .*\n' % tileset, s, t)
        else:
            t = t.replace('static const u8 sDoorAnimTiles_', 'static const u8 sDoorAnimTiles_%s[] = INCGFX_U8("graphics/door_anims/%s.png", ".4bpp");\nstatic const u8 sDoorAnimTiles_' % (tileset, file), 1)
            t = t.replace('static const u8 sDoorAnimPalettes_', s + 'static const u8 sDoorAnimPalettes_', 1)
            i = t.index('    {', t.index('sDoorAnimGraphicsTable[] ='))
            t = t[:i] + ('    {   // Tourmaline: the houses on the starting island (the first metatile of their tileset)\n        .metatileNum = NUM_METATILES_IN_PRIMARY,\n'
                         '        .tileset = &gTileset_%s,\n        .sound = DOOR_SOUND_NORMAL,\n        .size = DOOR_SIZE_1x1,\n'
                         '        .tiles = sDoorAnimTiles_%s,\n        .palettes = sDoorAnimPalettes_%s\n    },\n') % ((tileset,) * 3) + t[i:]
        open('src/field_door.c', 'w').write(t)


CLEARINGS = (
    (42, 40, 48, 48), (38, 28, 54, 40), (42, 18, 52, 30), (44, 14, 50, 18),            # from the village to the first clearing and the one behind it
    (54, 32, 60, 36), (60, 20, 82, 38), (62, 8 + 2, 80, 20),         # the lake; the cliff above
    (82, 30, 92, 34), (84, 22, 92, 30), (92, 24, 96, 30),
    (96, 24, 104, 30), (100, 14, 134, 44), (98, 20, 100, 44),
    (134, 28, 138, 30), (138, 24, 148, 34), (148, 28, 152, 30), (152, 22, 166, 36), (158, 18, 160, 22), (150, 10, 168, 18),      # the woods of the trial
    (142, 20, 144, 24), (138, 12, 148, 20), (142, 34, 144, 38), (138, 38, 150, 46), (166, 32, 170, 34), (168, 30, 182, 44), (166, 24, 170, 26), (170, 14, 182, 28))
COPSE = ((26, 62), (30, 78), (26, 80), (58, 80), (62, 78), (64, 56), (62, 70), (64, 72), (64, 66), (58, 62), (66, 64), (70, 64), (72, 80), (58, 74), (70, 72), (26, 66), (26, 70), (68, 88 - 20), (84, 82), (92, 62), (98, 60), (104, 80),
         (80, 58), (86, 58), (66, 76), (66, 80), (110, 60), (108, 62), (110, 76), (108, 78),
         (100, 14), (100, 16), (102, 14), (102, 16), (110, 14), (122, 14), (122, 16), (124, 14), (100, 32), (98, 32), (98, 34), (100, 42), (98, 42), (98, 40), (112, 42), (110, 42), (70, 36), (72, 36), (74, 36), (116, 42), (118, 42), (120, 42), (132, 14), (132, 34), (132, 36), (132, 42), (132, 24), (132, 22), (98, 22), (98, 20), (94, 24), (94, 28), (126, 32), (128, 32), (104, 32), (102, 32), (114, 32), (116, 32), (102, 28), (108, 28), (118, 28), (122, 28))


def main():
    w = World()
    w.shape()
    w.village()
    w.woods()
    w.coast(); w.beaches(); w.trail(); w.grove(); w.trial_woods()
    for n, (x, y) in SIGNS.items():
        if not w.used[y][x]:
            if w.seam(x, y):
                w.ground[x, y] = 0x01B
                w.used[y][x] = w.solid[y][x] = True
            else:
                w.put(art.sign(), x, y)
        else:
            print('  ! no room for the sign', n)
    w.build(sys.argv[1] if len(sys.argv) > 1 else None)
    return w


if __name__ == '__main__':
    main().check()
