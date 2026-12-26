#!/usr/bin/env python3
"""Tourmaline: the north western corner of the mainland of ETERNIA: the beach where the boat arrives and PALMERA, the village right beside it.
   Uses the painter of the isle (make_world.py) with a world of its own; tilesets TmPalmeraBeach and TmPalmera. mainland.py puts the people in.
     python3 dev_scripts/tourmaline/island/mainland_world.py [preview.png]
   The roads to the south and to the east are closed for now; nothing is north east of the village but the sea."""
import importlib.util
import math
import os
import sys
import palm_art as palms
import island_art as art
import beach_art as beach
from home_art import BLUE, GOLD, LILAC, MINT, PINK, RED

_spec = importlib.util.spec_from_file_location('mainland_base', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'make_world.py'))
mw = importlib.util.module_from_spec(_spec)             # a second copy: the first one belongs to the isle
_spec.loader.exec_module(mw)
SEA, SHALLOW, SAND, GRASS, STONE = range(5)

W, H = 96, 52
BEACH, TOWN = 'Palmera_Beach', 'Palmera'
MAPS = {BEACH: (0, 0, 42, H, 'TmPalmeraBeach', 'LAYOUT_TM_PALMERA_BEACH'), TOWN: (42, 0, W - 42, H, 'TmPalmera', 'LAYOUT_TM_PALMERA')}
CONNECTIONS = {BEACH: [('right', TOWN)], TOWN: [('left', BEACH)]}
PIER = (13, 35, 4, 8)
DOORS = {'house1': (48, 19), 'house2': (55, 19), 'house3': (62, 19), 'house4': (80, 19), 'center': (49, 29), 'mart': (57, 29), 'house5': (75, 39),
         'house6': (48, 39), 'house7': (55, 39), 'house8': (68, 39), 'house9': (81, 39)}
SCHOOL = (77, 29)                                        # where its door is; still locked
ARENA = (67, 14)
GATE = ((70, 19), (71, 19))                              # the locked gate of the GYM, in the wall
SIGNS = dict(pier=(18, 34), beach=(36, 23), village=(45, 22), arena=(76, 19), school=(73, 29), south=(61, 44), east=(84, 29))
EAST, SOUTH = (85, 30), (62, 45)                         # the barriers, 2 cells tall / wide
FIRE = (28, 28)
for k, v in dict(W=W, H=H, MAPS=MAPS, CONNECTIONS=CONNECTIONS, WOODS=(TOWN,), TILESETS={'TmPalmeraBeach': 'tm_palmera_beach', 'TmPalmera': 'tm_palmera'}, TILESET={BEACH: 'TmPalmeraBeach', TOWN: 'TmPalmera'},
                 PIER=PIER, ARENA_DOOR=(), LIGHT_DOOR=None, SIGNS=SIGNS).items():
    setattr(mw, k, v)
mw.__dict__['LIGHT_DOOR'] = (-1, -1)
map_of = mw.map_of
# trainers on the beach: position, direction, sight
FIGHTERS = dict(Leni=((12, 19), (1, 0), 4), Rico=((24, 14), (0, 1), 3), Marisol=((33, 27), (0, -1), 4), Pedro=((26, 33), (0, -1), 3), Jaro=((38, 18), (0, 1), 3))


class Mainland(mw.World):
    def seam(self, x, y):
        return 34 <= x < 51

    def shape(self):
        def wave(v, seed):
            return 1.2 * math.sin(v * .33 + seed) + .7 * math.sin(v * .71 + 2 * seed)
        for y in range(H):
            for x in range(W):
                left = x - 8 - wave(y, 1)
                top = y - 10 - wave(x, 4) * .5
                down = 99 if x > 41 else min(43, 36 + wave(x, 2) * .8 + max(0, x - 26) * .9) - y
                d = min(left, top, down)
                sandy = min(x - 40 - .8 * math.sin(y * .5), y - 13)
                self.kind[y][x] = SEA if d < 0 else SHALLOW if d < 2.2 else SAND if sandy < 0 else GRASS
        for y in range(H):                               # tufts of grass behind the dunes
            for x in range(20, 40):
                for cx, cy, rx, ry in ((35, 32, 4.4, 3), (29, 20, 4, 2.6), (17, 25, 3.4, 2.6), (36, 13.8, 2.4, 1.6)):
                    if math.hypot((x + .5 - cx) / rx, (y + .5 - cy) / ry) < 1 and self.kind[y][x] == SAND:
                        self.kind[y][x] = GRASS
        for x, y in self.area(13, 22, 8, 6):
            if math.hypot((x + .5 - 17) / 3.6, (y + .5 - 25) / 2.6) < 1:
                self.kind[y][x] = GRASS
        for _ in range(5):
            for k in (SHALLOW, SAND, GRASS):
                for y in range(1, H - 1):
                    for x in range(1, W - 1):
                        if self.kind[y][x] == k:
                            v = [self.kind[y + j][x + i] >= k for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
                            if not (v[0] or v[1]) or not (v[2] or v[3]):
                                self.kind[y][x] = k - 1

        for y in range(14):                              # nothing at all in the north east
            for x in range(84, W):
                self.kind[y][x] = SEA if y < 12 else SAND if x < 86 else GRASS

    def reef(self):
        """rocks in the sea keep whoever can swim away from the edges of the maps"""
        rocks = [(x, 6) for x in range(42, W)] + [(42, y) for y in range(7)] + [(x, 46) for x in range(0, 42)] + [(85, y) for y in range(6, 12)]
        for x, y in rocks:
            if self.kind[y][x] == SEA:
                self.ground[x, y] = mw.M_ROCK
                self.solid[y][x] = True

    def village(self):
        for y in range(23, 29):                          # the square with the fountain
            for x in range(60, 70):
                if math.hypot((x + .5 - 65) / 4.9, (y + .5 - 26) / 3.1) < 1:
                    self.kind[y][x] = STONE
        self.path((36, 20), (83, 20)); self.path((44, 30), (90, 30)); self.path((46, 40), (83, 40))
        self.path((62, 21), (62, 50)); self.path((44, 20), (44, 40)); self.path((82, 20), (82, 40))
        self.path((70, 20), (70, 21))
        shades = (BLUE, PINK, MINT, PINK, MINT, MINT, BLUE, PINK, BLUE)
        for i in range(1, 10):
            x, y = DOORS['house%d' % i]
            self.put(palms.hut(5, shades[i - 1]), x - 2, y - 4, over=1)
        for n, im in (('center', palms.center()), ('mart', palms.mart())):
            x, y = DOORS[n]
            self.put(im, x - 2, y - 4, over=1)
        for x, y in DOORS.values():
            self.doors.add((x, y))
            self.solid[y][x] = False
        self.put(palms.arena(), *ARENA, over=1)
        self.put(palms.school(), SCHOOL[0] - 3, SCHOOL[1] - 4, over=1)
        self.put(art.fountain(), 64, 24)
        for x, y in ((60, 23), (70, 27), (46, 33), (60, 33), (66, 33), (77, 33), (60, 42), (65, 42)):
            self.put(palms.torch(), x, y, over=1)
        self.put(palms.barrier_east(), *EAST)
        self.put(palms.barrier(2), *SOUTH)
        self.put(palms.hammock(PINK), 50, 34); self.put(palms.hammock(BLUE), 72, 34)
        self.put(art.bench(), 67, 23, )
        for x, y, c in ((45, 17, PINK), (52, 17, None), (59, 17, PINK), (66, 17, None), (84, 18, PINK), (46, 27, None), (53, 27, PINK), (84, 26, None), (45, 37, PINK), (52, 37, None), (71, 37, PINK), (78, 37, None), (81, 27, PINK), (59, 37, PINK)):
            if self.free(x, y, 1, 1):
                self.put(art.bush(c), x, y)

    def woods(self):
        """the edge of what is not there yet"""
        def tree(x, y):
            if all(0 <= i < W and 0 <= j < H and self.kind[j][i] == GRASS and not self.used[j][i] and (i, j) not in self.lane for i, j in self.area(x, y, 2, 2)):
                for i, j in self.area(x, y, 2, 2):
                    self.wood[j][i] = self.solid[j][i] = True
        for y in range(0, H, 2):
            for x in range(0, W, 2):
                if x >= 86 or y >= 46 or 38 <= x < 44 and 26 <= y:
                    tree(x, y)

    def beaches(self):
        self.put(art.pier(PIER[2], PIER[3]), PIER[0], PIER[1], solid=False)
        x, y = FIRE
        self.put(self.centre(beach.firewood()), x - 1, y - 1)
        self.put(beach.log_seat(), x - 4, y); self.put(beach.log_seat(), x + 3, y); self.put(self.centre(beach.log_seat()), x - 1, y + 2)
        self.put(beach.stand(), 27, 14, over=1)
        self.put(beach.watchtower(), 13, 28, over=1)
        self.put(palms.canoe(), 21, 29); self.put(palms.canoe(), 16, 14)
        self.put(art.sandcastle(), 14, 17)
        self.put(beach.driftwood(), 11, 23); self.put(beach.driftwood(), 32, 36)
        self.put(beach.surfboard(MINT), 25, 16, over=1); self.put(beach.surfboard(RED), 26, 16, over=1)
        for x, y, c in ((20, 16, RED), (12, 30, BLUE), (31, 12, BLUE)):
            self.put(art.umbrella(c), x, y, over=1)
        for x, y, c in ((22, 18, BLUE), (15, 31, RED), (33, 14, MINT)):
            self.put(beach.lounger(c), x, y)
        for x, y in ((3, 8), (2, 20), (4, 32), (6, 40), (24, 42), (34, 44), (14, 5), (28, 6), (38, 4), (54, 9), (70, 8), (86, 9)):
            for i, j in ((0, 0), (1, 1), (0, 2))[:2 + (x + y) % 2]:
                if self.kind[y + j][x + i] == SEA and not self.used[y + j][x + i]:
                    self.ground[x + i, y + j] = mw.M_ROCK
                    self.solid[y + j][x + i] = True
        keep = set(SIGNS.values()) | {(a + i * k, b + j * k) for (a, b), (i, j), n in FIGHTERS.values() for k in range(n + 1)} | set(self.area(FIRE[0] - 4, FIRE[1] - 2, 9, 6)) | {c for d in DOORS.values() for c in self.area(d[0] - 2, d[1] - 4, 5, 6)}
        done = []

        def palm(x, y, gap=4):
            for k in (SAND, GRASS):
                if self.free(x, y, 2, 3, k) and not any(c in keep for c in self.area(x, y, 2, 3)) and all(math.hypot(x - a, y - c) > gap for a, c in done):
                    self.put(art.palm(), x, y, over=1)
                    done.append((x, y))
        for x, y in ((44, 12), (50, 12), (57, 12), (63, 12), (76, 12), (83, 12), (46, 23), (52, 23), (61, 34), (70, 32), (57, 33), (84, 33), (46, 42), (56, 42), (69, 42), (77, 42), (81, 23), (74, 22), (42, 23), (42, 16)):
            palm(x, y, 3)
        for _ in range(4000):
            if len(done) < 40:
                x, y = self.rnd.randrange(8, 42), self.rnd.randrange(10, 42)
                if self.free(x - 1, y + 2, 4, 2, SAND):
                    palm(x, y)
        n = 0
        while n < 22:
            x, y = self.rnd.randrange(8, 42), self.rnd.randrange(10, 42)
            if self.free(x, y, 1, 1, SAND, 0) and all(self.kind[y + j][x + i] == SAND for i in (-1, 0, 1) for j in (-1, 0, 1)) and (x, y) not in keep:
                self.put(beach.footprints() if n % 4 == 3 else art.shells(n % 2), x, y, solid=False)
                n += 1
        for cx, cy, rx, ry in ((35, 32, 3.6, 2.4), (29, 20.5, 3.2, 2), (17, 25, 2.6, 2)):
            self.meadow(cx, cy, rx, ry)
        self.flowers(((44, 14, 84, 20), (44, 22, 84, 30), (44, 32, 84, 38), (46, 41, 84, 45)), 44)

    def look_out(self, far):
        """the edges of the world must not be seen from the village; from the beach, only the sea may touch them"""
        bad = set()
        for x, y in far:
            for a, b in self.area(x - 8, y - 5, 17, 11):
                if 0 <= a < W and 0 <= b < H:
                    continue
                c = min(max(a, 0), W - 1), min(max(b, 0), H - 1)
                if map_of(x, y) == TOWN or self.kind[c[1]][c[0]] != SEA:
                    bad.add((x, y))
        return sorted(bad)

    def check(self):
        walk, far = self.reach((PIER[0] + 1, PIER[1])), self.reach((PIER[0] + 1, PIER[1]), True, True)
        print('mainland: %d cells, with SURF: %d' % (len(walk), len(far)))
        bad = self.look_out(far)
        if bad:
            print('  ! the edge of the world can be seen from', len(bad), bad[:12])
        for n, c in DOORS.items():
            if c not in walk or self.kind[c[1] + 1][c[0]] != SAND:
                print('  ! no way to the door', n)
        for n, ((x, y), (i, j), k) in FIGHTERS.items():
            if any(self.solid[y + j * t][x + i * t] for t in range(k + 1)) or (x, y) not in walk:
                print('  ! something in the way of', n)
        if any(x > EAST[0] or y > SOUTH[1] and x > 42 for x, y in walk):
            print('  ! a closed road is open')
        return walk, far


def main(preview=None):
    w = Mainland()
    w.rnd.seed(23)
    w.lane |= set(SIGNS.values())
    w.shape(); w.reef(); w.village(); w.woods(); w.beaches()
    for n, (x, y) in SIGNS.items():
        if w.used[y][x]:
            print('  ! no room for the sign', n)
        else:
            w.put(art.sign(), x, y)
    w.build(preview)
    return w


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else None).check()
