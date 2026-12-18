"""Generate the graphics of the Tourmaline intro.

Run from the repository root:  python3 dev_scripts/tourmaline/make_intro_gfx.py [preview_dir]

Writes into graphics/tourmaline_intro/:
  sky.png / sky.bin              BG3: gradient sky with stars (BG palette 0)
  sky_night.pal / sky_red.pal    the sky at night and on the Darkest Day
  clouds.png / clouds.bin        BG2: red storm clouds, loop horizontally (BG palette 1)
  clouds.pal
  eternatus.png / eternatus.bin  BG1: Eternatus without sky, 256x512 map (BG palette 14)
  eternatus.pal
  gem.png                        sprite: the falling tourmaline (32x32)
  sparkle.png                    sprite: 4 sparkle frames (8x8 each, stacked)
  sprites.pal
"""
import math
import os
import random
import sys
from PIL import Image

sys.path.insert(0, os.path.dirname(__file__))
from gfxlib import make_tilemap, write_jasc, gba, indexed, bayer  # noqa: E402
import make_title_gfx  # noqa: E402

OUT = 'graphics/tourmaline_intro/'
random.seed(1729)

# ------------------------------------------------------------------ sky + stars
NIGHT = [(4, 2, 14), (6, 4, 22), (10, 6, 32), (14, 8, 42),
         (20, 12, 54), (28, 16, 66), (38, 20, 80), (50, 26, 96)]
DAWN = [(10, 8, 34), (22, 14, 52), (40, 22, 70), (66, 32, 86),
        (104, 46, 96), (156, 70, 104), (214, 116, 112), (250, 178, 132)]
RED = [(36, 4, 24), (60, 6, 32), (90, 10, 40), (122, 14, 44),
       (156, 22, 48), (190, 34, 52), (220, 54, 60), (244, 88, 76)]
STARS_NIGHT = [(200, 200, 255), (255, 220, 240), (180, 255, 220), (255, 255, 255)]


def sky_palettes():
    night = [(0, 0, 0)] + NIGHT + STARS_NIGHT + [(0, 0, 0)] * 3
    # on the Darkest Day the stars disappear into the red sky
    red = [(0, 0, 0)] + RED + [RED[1], RED[2], RED[1], RED[2]] + [(0, 0, 0)] * 3
    return [gba(c) for c in night], [gba(c) for c in red]


def dawn_palette():
    # the morning after: the last stars fade into a warm sky
    return [gba(c) for c in [(0, 0, 0)] + DAWN + [(220, 200, 255), (255, 220, 230), (200, 240, 230), (255, 240, 220)] + [(0, 0, 0)] * 3]


def build_sky():
    night, _ = sky_palettes()
    img = indexed((240, 160), night)
    p = img.load()
    for y in range(160):
        for x in range(240):
            v = y / 159 * 7
            lvl = int(v)
            if v - lvl > bayer(x, y) and lvl < 7:
                lvl += 1
            p[x, y] = 1 + lvl
    for _ in range(70):
        x, y = random.randrange(2, 238), random.randrange(2, 150)
        c = 9 + random.randrange(4)
        p[x, y] = c
        if random.random() < 0.18:  # a few bigger stars
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                p[x + dx, y + dy] = c
    return img


# ------------------------------------------------------------------ clouds
CLOUD_PAL = [gba(c) for c in [(0, 0, 0), (58, 10, 52), (96, 20, 72), (150, 36, 96), (252, 150, 168)]]


def periodic_noise(w, h, cell, seed):
    rnd = random.Random(seed)
    gw, gh = w // cell, h // cell + 2
    grid = [[rnd.random() for _ in range(gw)] for _ in range(gh)]

    def smooth(t):
        return t * t * (3 - 2 * t)

    def val(x, y):
        gx, gy = x / cell, y / cell
        x0, y0 = int(gx), int(gy)
        fx, fy = smooth(gx - x0), smooth(gy - y0)
        a = grid[y0][x0 % gw]
        b = grid[y0][(x0 + 1) % gw]
        c = grid[y0 + 1][x0 % gw]
        d = grid[y0 + 1][(x0 + 1) % gw]
        return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy
    return val


def build_clouds():
    W, H = 256, 160
    n1 = periodic_noise(W, H, 64, 1)
    n2 = periodic_noise(W, H, 32, 2)
    n3 = periodic_noise(W, H, 16, 3)
    img = indexed((W, H), CLOUD_PAL)
    p = img.load()
    for y in range(H):
        # clouds gather at the top and the bottom of the screen
        band = max(0.0, 1 - y / 46) + max(0.0, (y - 92) / 68)
        for x in range(W):
            v = n1(x, y) * 0.55 + n2(x, y) * 0.3 + n3(x, y) * 0.15
            v = v * 0.75 + band * 0.55 - 0.42
            q = v * 4 + (bayer(x // 2, y // 2) - 0.5) * 0.9
            p[x, y] = max(0, min(4, int(q)))
    return img


# ------------------------------------------------------------------ Eternatus
def build_eternatus():
    et = make_title_gfx.eternatus_layer()       # 192x192, title palette indices
    img = indexed((256, 192), make_title_gfx.PAL14)
    img.paste(et, (24, 0))
    return img


# ------------------------------------------------------------------ sprites
SPR_PAL = [gba(c) for c in [
    (255, 0, 255),     # 0 transparent
    (40, 10, 40),      # 1 outline
    (255, 250, 255),   # 2 white
    (255, 176, 220),   # 3 light pink
    (236, 80, 160),    # 4 pink
    (150, 30, 100),    # 5 dark pink
    (150, 255, 200),   # 6 mint
    (50, 200, 130),    # 7 green
    (20, 110, 80),     # 8 dark green
    (255, 240, 150),   # 9 gold sparkle
    (255, 110, 130),   # 10 energy, light
    (220, 30, 70),     # 11 energy
    (120, 10, 50),     # 12 energy, dark
    (180, 235, 255),   # 13 shield, light
    (70, 150, 240),    # 14 shield
    (255, 200, 70),    # 15 gold
]]


def build_gem():
    """A small tourmaline crystal, tilted, pink at the top and green at the bottom."""
    S = 32
    img = indexed((S, S), SPR_PAL)
    p = img.load()
    cx, cy, ang = 16, 16, math.radians(-35)
    ca, sa = math.cos(ang), math.sin(ang)
    inside = {}
    for y in range(S):
        for x in range(S):
            # rotate into crystal space: u along the crystal, v across
            dx, dy = x + 0.5 - cx, y + 0.5 - cy
            u = dx * ca + dy * sa
            v = -dx * sa + dy * ca
            half = 4.6
            tip = 13 - abs(v) * 1.4
            if abs(v) <= half and -11 <= u <= tip:
                inside[(x, y)] = (u, v)
    for (x, y), (u, v) in inside.items():
        t = (u + 11) / 24
        facet = v > 0
        if t > 0.55:
            c = 3 if facet else 4
        elif t > 0.42:
            c = 2 if abs(v) < 1.2 else (4 if facet else 5)
        else:
            c = 6 if facet else 7
            if t < 0.15:
                c = 8
        if abs(v) < 0.8 and t > 0.6:
            c = 2
        p[x, y] = c
    for (x, y) in list(inside):
        for ddx, ddy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            q = (x + ddx, y + ddy)
            if q not in inside and 0 <= q[0] < S and 0 <= q[1] < S:
                p[q] = 1
    return img


def build_sparkles():
    img = indexed((8, 32), SPR_PAL)
    p = img.load()
    shapes = [
        ['...2....', '...2....', '..232...', '2233322.', '..232...', '...2....', '...2....', '........'],
        ['........', '...3....', '..393...', '.39993..', '..393...', '...3....', '........', '........'],
        ['........', '........', '...9....', '..999...', '...9....', '........', '........', '........'],
        ['........', '........', '........', '...6....', '........', '........', '........', '........'],
    ]
    for f, rows in enumerate(shapes):
        for y, row in enumerate(rows):
            for x, ch in enumerate(row):
                if ch != '.':
                    p[x, f * 8 + y] = int(ch)
    return img


def build_orb():
    """Eternatus' energy ball, 2 frames of 16x16."""
    img = indexed((16, 32), SPR_PAL)
    p = img.load()
    for f, (r_out, r_core) in enumerate(((6.8, 2.6), (5.6, 2.0))):
        for y in range(16):
            for x in range(16):
                d = math.hypot(x + 0.5 - 8, y + 0.5 - 8)
                if d <= r_core:
                    c = 2
                elif d <= r_core + 1.6:
                    c = 10
                elif d <= r_out - 1.2:
                    c = 11
                elif d <= r_out:
                    c = 12
                else:
                    continue
                p[x, f * 16 + y] = c
    return img


def build_shield():
    """Zamazenta's barrier: a glowing hexagon ring, 64x64."""
    S = 64
    img = indexed((S, S), SPR_PAL)
    p = img.load()
    for y in range(S):
        for x in range(S):
            dx, dy = x + 0.5 - 32, y + 0.5 - 32
            ang = math.atan2(dy, dx)
            k = math.cos(math.pi / 6) / math.cos((ang % (math.pi / 3)) - math.pi / 6)
            r = math.hypot(dx, dy) / k
            if 26.5 <= r <= 30.5:
                p[x, y] = 13 if r > 29 else 14
            elif 24 <= r < 26.5 and (int(ang * 6 / math.pi + 6) % 2 == 0):
                p[x, y] = 15
            elif 6 < r < 24 and ((x // 2 + y // 2) % 7 == 0):
                p[x, y] = 13
    return img


def build_impact():
    """A hit: 2 frames of a 32x32 star burst."""
    img = indexed((32, 64), SPR_PAL)
    p = img.load()
    for f, size in enumerate((14.0, 10.0)):
        for y in range(32):
            for x in range(32):
                dx, dy = x + 0.5 - 16, y + 0.5 - 16
                ang = math.atan2(dy, dx)
                spikes = 0.55 + 0.45 * abs(math.cos(ang * 4)) ** 3
                d = math.hypot(dx, dy) / (size * spikes)
                if d <= 0.35:
                    c = 2
                elif d <= 0.65:
                    c = 9 if f == 0 else 15
                elif d <= 1.0:
                    c = 15 if f == 0 else 11
                else:
                    continue
                p[x, f * 32 + y] = c
    return img


def build_gem_halves():
    """The broken tourmaline: frame 0 the pink half, frame 1 the green half (32x32 each)."""
    gem = build_gem()
    gp = gem.load()
    img = indexed((32, 64), SPR_PAL)
    p = img.load()
    pink = {2, 3, 4, 5}
    # the crack runs across the crystal where the pink part ends
    ang = math.radians(-35)
    ca, sa = math.cos(ang), math.sin(ang)
    for y in range(32):
        for x in range(32):
            c = gp[x, y]
            if c == 0:
                continue
            u = (x + 0.5 - 16) * ca + (y + 0.5 - 16) * sa
            pink_side = u > -0.8
            if pink_side and (c in pink or c == 1):
                p[x, y] = c
            if not pink_side and (c not in pink or c == 1):
                p[x, 32 + y] = c
    return img


def save_bg(img, name, palnum, map_h=32, max_tiles=511):
    sheet, tmap, n = make_tilemap(img, palnum, 32, map_h, max_tiles)
    sheet.save(OUT + name + '.png')
    open(OUT + name + '.bin', 'wb').write(tmap)
    print(name, 'tiles:', n)


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    night, red = sky_palettes()
    sky = build_sky()
    save_bg(sky, 'sky', 0)
    write_jasc(OUT + 'sky_night.pal', night)
    write_jasc(OUT + 'sky_red.pal', red)
    write_jasc(OUT + 'sky_dawn.pal', dawn_palette())
    clouds = build_clouds()
    save_bg(clouds, 'clouds', 1)
    write_jasc(OUT + 'clouds.pal', CLOUD_PAL)
    et = build_eternatus()
    save_bg(et, 'eternatus', 14, map_h=64)
    write_jasc(OUT + 'eternatus.pal', make_title_gfx.PAL14)
    gem = build_gem()
    gem.save(OUT + 'gem.png')
    sp = build_sparkles()
    sp.save(OUT + 'sparkle.png')
    write_jasc(OUT + 'sprites.pal', SPR_PAL)
    build_orb().save(OUT + 'orb.png')
    build_shield().save(OUT + 'shield.png')
    build_impact().save(OUT + 'impact.png')
    build_gem_halves().save(OUT + 'gem_halves.png')
    # where Eternatus' core is on screen once it has risen (target of the energy balls)
    core = [(x, y) for y in range(et.height) for x in range(et.width) if et.getpixel((x, y)) == 14]
    if core:
        print('core at', sum(x for x, _ in core) // len(core), sum(y for _, y in core) // len(core) - 6)
    if len(sys.argv) > 1:
        d = sys.argv[1]
        sky.convert('RGB').resize((480, 320), Image.NEAREST).save(d + '/i_sky.png')
        _, redp = sky_palettes()
        s2 = sky.copy()
        s2.putpalette([v for c in redp for v in c] + [0] * (768 - 48))
        base = s2.convert('RGBA')
        cl = clouds.convert('RGBA').crop((0, 0, 240, 160))
        cp = clouds.crop((0, 0, 240, 160)).load()
        mask = Image.new('L', (240, 160)); mask.putdata([150 if cp[x, y] else 0 for y in range(160) for x in range(240)])
        cl.putalpha(mask)
        base.alpha_composite(cl)
        e = et.convert('RGBA').crop((0, 0, 240, 160))
        e.putalpha(Image.frombytes('L', (240, 160), bytes(255 if v else 0 for v in et.crop((0, 0, 240, 160)).tobytes())))
        base.alpha_composite(e, (0, 0))
        g = gem.convert('RGBA')
        g.putalpha(Image.frombytes('L', gem.size, bytes(255 if v else 0 for v in gem.tobytes())))
        base.alpha_composite(g, (170, 20))
        base.resize((480, 320), Image.NEAREST).save(d + '/i_red.png')
        gem.convert('RGB').resize((192, 192), Image.NEAREST).save(d + '/i_gem.png')
