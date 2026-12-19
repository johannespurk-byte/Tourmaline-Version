"""Generate the backgrounds of the Tourmaline professor speech (src/main_menu.c).

Run from the repository root:  python3 dev_scripts/tourmaline/make_birch_gfx.py [preview_dir]

Writes into graphics/tourmaline_birch/:
  scene.png / scene.bin      BG2: a terrace at dusk; the Tourmaline crystal glows on a hill,
                             the professor's lab stands on the right (BG palette 3)
  scene_dusk.pal             colours of the scene during the professor's talk
  scene_night.pal            the same scene at night, while the player builds their character
  platform.png / platform.bin BG1: the round platform the speakers stand on (BG palette 0, colours 1-8)
  platform.pal
The floor under the platform is one flat colour (index 12), so the platform can fade into it.
"""
import math
import os
import random
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
from gfxlib import make_tilemap, write_jasc, gba, indexed, bayer  # noqa: E402

OUT = 'graphics/tourmaline_birch/'
random.seed(4711)

DUSK = [(0, 0, 0),
        (24, 28, 72), (46, 40, 104), (84, 56, 132), (138, 76, 150), (196, 104, 150), (242, 160, 150),
        (92, 56, 110), (52, 32, 74),
        (232, 96, 160), (96, 208, 160), (250, 240, 250),
        (70, 52, 96), (40, 26, 60), (110, 84, 140), (255, 230, 200)]
NIGHT = [(0, 0, 0),
         (6, 6, 24), (12, 10, 40), (22, 16, 60), (36, 24, 82), (54, 34, 104), (80, 50, 124),
         (30, 22, 60), (16, 12, 36),
         (255, 110, 190), (110, 255, 190), (255, 255, 255),
         (32, 26, 56), (16, 12, 32), (58, 46, 94), (220, 220, 255)]
PLATFORM = [(0, 0, 0),
            (40, 24, 56), (236, 220, 250), (170, 60, 120), (226, 110, 170),
            (40, 140, 110), (100, 210, 160), (255, 250, 255), (30, 20, 44)]

HORIZON = 78            # where the terrace floor starts
FLOOR = 12
CRYSTAL_X, CRYSTAL_TOP, CRYSTAL_BOTTOM = 44, 12, 54


def far_mountains(x):
    return 60 + 7 * math.sin(x * 0.045) + 4 * math.sin(x * 0.11 + 1.3)


def hill(x):
    # the crystal's hill on the left, a lower ridge on the right under the lab
    left = 54 + 0.010 * (x - CRYSTAL_X) ** 2
    right = 66 + 0.006 * (x - 212) ** 2
    return min(left, right, HORIZON)


def crystal_mask(x, y):
    """Hexagonal prism standing upright with a pointed top. Returns 0 outside, else a facet id."""
    w = 9
    if y < CRYSTAL_TOP or y > CRYSTAL_BOTTOM:
        return 0
    if y < CRYSTAL_TOP + 10:  # the point
        half = (y - CRYSTAL_TOP) * w / 10
    else:
        half = w
    dx = x - CRYSTAL_X
    if abs(dx) > half:
        return 0
    if dx < -half / 3:
        return 1  # lit facet
    if dx < half / 3:
        return 2
    return 3      # dark facet


def build_scene():
    img = indexed((240, 160), DUSK)
    p = img.load()
    # sky: dithered gradient 1..6
    for y in range(HORIZON):
        for x in range(240):
            v = y / (HORIZON - 1) * 5
            lvl = int(v)
            if v - lvl > bayer(x, y) and lvl < 5:
                lvl += 1
            p[x, y] = 1 + lvl
    # glow of the crystal in the sky
    for y in range(0, HORIZON):
        for x in range(0, 110):
            d = math.hypot((x - CRYSTAL_X) * 0.8, y - (CRYSTAL_TOP + CRYSTAL_BOTTOM) / 2)
            g = max(0.0, 1 - d / 46)
            if g > 0 and g * 2.2 > bayer(x, y) + 0.2:
                p[x, y] = min(6, p[x, y] + (2 if g > 0.55 else 1))
    # stars
    for _ in range(46):
        x, y = random.randrange(240), random.randrange(0, 42)
        if crystal_mask(x, y) == 0 and abs(x - CRYSTAL_X) > 16:
            p[x, y] = 15 if random.random() < 0.7 else 11
    # far mountains, then the hills
    for x in range(240):
        for y in range(int(far_mountains(x)), HORIZON):
            p[x, y] = 7
        for y in range(int(hill(x)), HORIZON):
            p[x, y] = 8
    # the professor's lab on the right ridge: a house with a dome and lit windows
    for x in range(196, 230):
        for y in range(50, int(hill(x)) + 1):
            p[x, y] = 8
    for x in range(204, 222):
        for y in range(42, 50):
            if math.hypot(x - 213, (y - 50) * 1.6) <= 9:
                p[x, y] = 8
    for wx in (200, 208, 216, 224):
        for y in range(54, 58):
            for x in range(wx - 1, wx + 2):
                if x < 230:
                    p[x, y] = 15
    p[213, 40] = 15
    # the crystal: pink above, green below, a bright edge on the lit facet
    mid = (CRYSTAL_TOP + CRYSTAL_BOTTOM) // 2 + 4
    for y in range(CRYSTAL_TOP, CRYSTAL_BOTTOM + 1):
        for x in range(CRYSTAL_X - 10, CRYSTAL_X + 11):
            f = crystal_mask(x, y)
            if not f:
                continue
            top = y < mid or (y == mid and bayer(x, y) < 0.5)
            c = 9 if top else 10
            if f == 1:
                c = 11 if (x + y) % 5 == 0 or crystal_mask(x - 1, y) == 0 else c
            elif f == 3 and bayer(x, y) < 0.45:
                c = 8
            p[x, y] = c
    for x in range(CRYSTAL_X - 6, CRYSTAL_X + 7):  # base where it sits in the hill
        p[x, CRYSTAL_BOTTOM + 1] = 8
    # the terrace: dark edge, flat floor, the crystal's reflection on the left
    for x in range(240):
        p[x, HORIZON] = 13
        p[x, HORIZON + 1] = 13 if x % 2 else 14
        for y in range(HORIZON + 2, 160):
            p[x, y] = FLOOR
    for y in range(HORIZON + 4, 108):
        for x in range(CRYSTAL_X - 7, CRYSTAL_X + 8):
            fade = (y - HORIZON) / 30
            if bayer(x, y) > fade + 0.15 and (y // 2) % 2 == 0:
                p[x, y] = 9 if y < 92 else 10
    # railing posts at the front of the terrace, outside the platform's band
    for px in (8, 64, 232):
        for y in range(HORIZON + 2, HORIZON + 22):
            p[px, y] = 13
            p[px + 1, y] = 14
    return img


def build_platform():
    img = indexed((256, 160), PLATFORM)
    p = img.load()
    cx, cy, rx, ry = 120, 96, 44, 10
    for y in range(cy - ry - 2, cy + ry + 5):
        for x in range(cx - rx - 3, cx + rx + 4):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            ds = ((x - cx) / rx) ** 2 + ((y - cy - 3) / ry) ** 2
            if d <= 1.0:
                if d > 0.86:
                    c = 1
                elif d > 0.74:
                    c = 2
                else:
                    # tourmaline halves: pink on the left, green on the right, split by a slanted line
                    left = (x - cx) + (y - cy) * 1.5 < 0
                    shade = (y - cy) / ry + (bayer(x, y) - 0.5) * 0.6
                    if left:
                        c = 4 if shade < 0.1 else 3
                    else:
                        c = 6 if shade < 0.1 else 5
                    # the emblem: a small diamond in the middle
                    if abs(x - cx) / 10 + abs(y - cy) / 4 <= 1:
                        c = 7 if abs(x - cx) / 10 + abs(y - cy) / 4 <= 0.6 else 2
                p[x, y] = c
            elif ds <= 1.0:
                p[x, y] = 8  # shadow under the rim
    return img


def save_bg(img, name, palnum, max_tiles):
    sheet, tmap, n = make_tilemap(img, palnum, 32, 32, max_tiles)
    sheet.save(OUT + name + '.png')
    open(OUT + name + '.bin', 'wb').write(tmap)
    print(name, 'tiles:', n)


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    scene = build_scene()
    save_bg(scene, 'scene', 3, 1000)
    write_jasc(OUT + 'scene_dusk.pal', [gba(c) for c in DUSK])
    write_jasc(OUT + 'scene_night.pal', [gba(c) for c in NIGHT])
    plat = build_platform()
    save_bg(plat, 'platform', 0, 300)
    write_jasc(OUT + 'platform.pal', [gba(c) for c in PLATFORM])
    if len(sys.argv) > 1:
        d = sys.argv[1]
        for name, pal in (('dusk', DUSK), ('night', NIGHT)):
            s = scene.copy()
            s.putpalette([v for c in pal for v in gba(c)] + [0] * (768 - 48))
            base = s.convert('RGBA')
            pl = plat.crop((0, 0, 240, 160)).convert('RGBA')
            mask = Image.frombytes('L', (240, 160), bytes(255 if v else 0 for v in plat.crop((0, 0, 240, 160)).tobytes()))
            base.paste(pl, (0, 0), mask)
            base.resize((480, 320), Image.NEAREST).save(d + '/birch_%s.png' % name)
