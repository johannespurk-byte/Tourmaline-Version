"""Tourmaline: designs of the nine new starters and their three Megas (original art)."""
import math
from sprite_lib import E, T, P, L, leaf

WHITE_I = 15


def eye(cx, cy, rx, ry, iris, tag='face', look=0.0, slit=False, white=WHITE_I, lid=False):
    out = [E(cx, cy, rx + 0.7, ry + 0.7, 'ol', flat=1, tag=tag),
           E(cx, cy, rx, ry, 'ol', flat=white, tag=tag),
           E(cx + look, cy + ry * 0.15, rx * 0.72, ry * 0.8, 'ol', flat=iris, tag=tag),
           E(cx + look, cy + ry * 0.2, rx * (0.18 if slit else 0.34), ry * 0.5, 'ol', flat=1, tag=tag),
           E(cx - rx * 0.35 + look, cy - ry * 0.4, 0.55, 0.6, 'ol', flat=white, tag=tag)]
    if lid:
        out.append(L([(cx - rx - 0.5, cy - ry * 0.55), (cx + rx + 0.5, cy - ry * 0.55 + (0.8 if lid == 'r' else -0.8 if lid == 'l' else 0))], 'ol', flat=1, tag=tag))
    return out


def ring(step, mat):
    return lambda x, y, t: mat if int(t * step) % 2 else None


def bands_from(bx, by, step, mat, mat2=None):
    """Bands by distance from a base point (fx, fy)."""
    def f(x, y, t):
        d = math.hypot(x - bx, y - by)
        k = int(d / step) % 2
        return mat if k else mat2
    return f


def rays_from(bx, by, deg, mat, mat2=None):
    def f(x, y, t):
        a = math.degrees(math.atan2(x - bx, -(y - by)))
        return mat if int((a + 720) / deg) % 2 else mat2
    return f


def beyond(bx, by, dist, mat):
    return lambda x, y, t: mat if math.hypot(x - bx, y - by) > dist else None


# ============================================================ palettes
def pal(*cols):
    assert len(cols) == 16, len(cols)
    return list(cols)

BG = (152, 208, 160)
# Grass line: 1 outline, 2-5 leaf, 6-8 petal, 9-10 cream, 11 eye dark, 12 eye, 13 gem, 14 gold, 15 white
GRASS = pal(BG, (24, 40, 32), (40, 96, 56), (64, 144, 72), (112, 192, 96), (176, 228, 136),
            (176, 64, 128), (232, 120, 176), (252, 192, 220), (200, 180, 140), (248, 236, 204),
            (88, 48, 136), (152, 104, 216), (224, 48, 136), (240, 200, 72), (248, 248, 248))
GRASS_SHINY = list(GRASS)
GRASS_SHINY[2:6] = [(136, 72, 32), (200, 112, 40), (240, 168, 64), (252, 216, 128)]
GRASS_SHINY[6:9] = [(120, 136, 200), (184, 200, 248), (232, 240, 252)]
GRASS_SHINY[12] = (64, 168, 200)
GRASS_MEGA = list(GRASS)
GRASS_MEGA[2:6] = [(24, 88, 80), (40, 136, 112), (80, 192, 152), (160, 232, 200)]
GRASS_MEGA[6:9] = [(136, 56, 168), (200, 112, 224), (240, 184, 248)]
GRASS_MEGA[11:13] = [(176, 120, 24), (248, 216, 88)]
GRASS_MEGA_SHINY = list(GRASS_MEGA)
GRASS_MEGA_SHINY[2:6] = GRASS_SHINY[2:6]
GRASS_MEGA_SHINY[6:9] = [(200, 168, 40), (244, 216, 96), (252, 244, 184)]

# Fire line: 1 outline, 2-5 fur, 6-7 cream, 8-10 ice, 11-12 flame, 13 dark, 14 eye, 15 white
FIRE = pal(BG, (40, 24, 24), (160, 64, 24), (216, 112, 40), (248, 160, 64), (252, 212, 128),
           (208, 176, 144), (248, 236, 216), (64, 120, 200), (128, 192, 240), (216, 240, 252),
           (224, 56, 32), (252, 220, 72), (96, 48, 32), (48, 168, 128), (248, 248, 248))
FIRE_SHINY = list(FIRE)
FIRE_SHINY[2:6] = [(96, 88, 136), (144, 136, 192), (192, 184, 232), (232, 228, 252)]
FIRE_SHINY[11:13] = [(64, 96, 232), (144, 216, 252)]
FIRE_SHINY[14] = (216, 104, 40)
FIRE_MEGA = list(FIRE)
FIRE_MEGA[11:13] = [(48, 200, 168), (168, 104, 232)]
FIRE_MEGA_SHINY = list(FIRE_SHINY)
FIRE_MEGA_SHINY[11:13] = [(232, 88, 160), (248, 200, 80)]

# Water line: 1 outline, 2-5 blue, 6-8 venom, 9-10 cream, 11-12 red, 13 eye, 14 navy, 15 white
WATER = pal(BG, (24, 24, 48), (32, 72, 152), (48, 120, 200), (88, 168, 232), (168, 216, 248),
            (88, 40, 128), (152, 72, 192), (208, 136, 232), (216, 204, 184), (248, 244, 232),
            (184, 48, 64), (240, 112, 104), (248, 208, 64), (24, 40, 96), (248, 248, 248))
WATER_SHINY = list(WATER)
WATER_SHINY[2:6] = [(40, 112, 64), (64, 160, 88), (120, 208, 120), (192, 240, 176)]
WATER_SHINY[11:13] = [(48, 48, 56), (104, 104, 120)]
WATER_MEGA = list(WATER)
WATER_MEGA[2:6] = [(24, 48, 112), (40, 88, 168), (72, 136, 216), (144, 192, 240)]
WATER_MEGA[11:13] = [(120, 40, 160), (200, 104, 232)]
WATER_MEGA_SHINY = list(WATER_SHINY)
WATER_MEGA_SHINY[11:13] = [(160, 40, 120), (232, 104, 184)]

GRASS_MATS = {'ol': [1], 'leaf': [2, 3, 4, 5], 'leaf2': [2, 3, 4], 'petal': [6, 7, 8], 'cream': [9, 10],
              'gem': [13, 8], 'gold': [14, 10], 'violet': [11, 12]}
FIRE_MATS = {'ol': [1], 'fur': [2, 3, 4, 5], 'cream': [6, 7], 'ice': [8, 9, 10], 'flame': [11, 12],
             'flame2': [12], 'dark': [13, 2], 'aur': [11, 9], 'aur2': [12, 10]}
WATER_MATS = {'ol': [1], 'blue': [2, 3, 4, 5], 'venom': [6, 7, 8], 'cream': [9, 10], 'red': [11, 12],
              'navy': [14, 2, 3], 'eye': [13]}


# ============================================================ Grass: Lotling, Lotari, Mandalotus
def lotus(cx, cy, size, open_=0.5, n=3, mat='petal'):
    out = []
    spread = 25 + 30 * open_
    angs = [0] if n == 1 else [(-spread + 2 * spread * i / (n - 1)) for i in range(n)]
    for a in sorted(angs, key=lambda a: -abs(a)):
        ln = size * (1.0 if a == 0 else 0.85)
        out.append(P(leaf(cx + a / 30, cy, a, ln, size * 0.62), mat))
    return out


def lotling(f=0):
    up = f
    p = []
    p.append(T([(39, 59, 2.8), (47, 57, 2.8), (51, 50 - up, 2.6), (49, 42 - up, 2.4), (44, 38 - up, 2.2)], 'leaf', pattern=ring(7, 'cream')))
    p.append(P(leaf(44, 38 - up, -70, 8, 6), 'leaf'))
    p.append(E(25.5, 61, 4, 2.2, 'leaf'))
    p.append(E(38.5, 61, 4, 2.2, 'leaf'))
    p.append(E(32, 53, 9, 8.5, 'leaf'))
    p.append(E(32, 55.5, 5.5, 5.5, 'cream', tag='front'))
    p.append(T([(25, 49, 2.1), (24, 55, 2)], 'leaf'))
    p.append(T([(39, 49, 2.1), (40, 55 - up, 2)], 'leaf'))
    ear = 4 * up
    p.append(P(leaf(24, 39, -58 - ear, 13, 8.5), 'leaf'))
    p.append(P(leaf(40, 39, 58 + ear, 13, 8.5), 'leaf'))
    p.append(P(leaf(25, 38.5, -58 - ear, 9, 4), 'petal', tag='front'))
    p.append(P(leaf(39, 38.5, 58 + ear, 9, 4), 'petal', tag='front'))
    p.append(E(32, 40.5, 10, 8.5, 'leaf'))
    p.append(E(32, 43.5, 7, 5, 'cream', tag='face'))
    p += lotus(32, 33, 9, 0.3, 3)
    p.append(E(32, 32.5, 1.6, 1.0, 'gold', flat=14))
    p += eye(28, 41, 2.2, 2.8, 12)
    p += eye(36, 41, 2.2, 2.8, 12)
    p.append(L([(32, 44), (32, 44)], 'ol', flat=1, tag='face'))
    if up:
        p.append(E(32, 46.5, 1.6, 1.2, 'ol', flat=6, tag='face'))
    else:
        p.append(L([(30, 46), (31, 46.8), (32, 46), (33, 46.8), (34, 46)], 'ol', flat=1, tag='face'))
    return p


def lotari(f=0):
    sw = f
    p = []
    p.append(T([(38, 47, 2.6), (47, 43, 2.6), (52, 34 - sw, 2.5), (50, 25 - sw, 2.3), (45, 20 - sw, 2.1)], 'leaf', pattern=ring(9, 'cream')))
    p.append(P(leaf(45, 20 - sw, -75, 9, 7), 'leaf'))
    p.append(T([(27, 47, 3.4), (25.5, 55, 3), (25, 60, 2.6)], 'leaf'))
    p.append(T([(37, 47, 3.4), (38.5, 55, 3), (39, 60, 2.6)], 'leaf'))
    p.append(E(24, 61, 4, 2.1, 'leaf'))
    p.append(E(40, 61, 4, 2.1, 'leaf'))
    p.append(E(32, 42, 8, 10, 'leaf'))
    p.append(E(32, 44.5, 5, 7, 'cream', tag='front'))
    for a in (145, 180, 215):
        p.append(P(leaf(32, 33, a, 11, 7), 'leaf2'))
    p.append(T([(25, 36, 2.2), (21.5, 43, 2), (22.5, 49, 1.9)], 'leaf'))
    p.append(T([(39, 36, 2.2), (42.5, 42 - 2 * sw, 2), (43, 36 - 4 * sw, 1.9)], 'leaf'))
    p.append(E(22.5, 49.5, 2, 1.8, 'cream'))
    p.append(E(43, 36 - 4 * sw, 2, 1.8, 'cream'))
    p.append(P(leaf(24, 26, -62, 14, 8), 'leaf'))
    p.append(P(leaf(40, 26, 62, 14, 8), 'leaf'))
    p.append(P(leaf(25, 25.5, -62, 10, 4), 'petal', tag='front'))
    p.append(P(leaf(39, 25.5, 62, 10, 4), 'petal', tag='front'))
    p.append(E(32, 26.5, 9, 8.5, 'leaf'))
    p.append(E(32, 29.5, 6.5, 4.8, 'cream', tag='face'))
    p += lotus(32, 19.5, 11, 0.55, 5)
    p.append(E(32, 19, 2, 1.2, 'gold', flat=14))
    p += eye(28.5, 26.5, 1.9, 2.4, 12, lid='l')
    p += eye(35.5, 26.5, 1.9, 2.4, 12, lid='r')
    p.append(L([(32, 29.5), (32, 29.5)], 'ol', flat=1, tag='face'))
    p.append(L([(30, 31.5), (31, 32), (33, 32), (34, 31.5)], 'ol', flat=1, tag='face'))
    return p


def halo(cx, cy, r, n, mat, wid=0.55, off=0):
    return [P(leaf(cx, cy, off + 360 * i / n, r, r * wid), mat) for i in range(n)]


def mandalotus(f=0, mega=False):
    g = f
    p = []
    if mega:
        p += halo(32, 21, 23, 12, 'violet', 0.42, 15)
        p += halo(32, 21, 19, 10, 'petal', 0.5)
        # lotus throne
        for a in (100, 125, 150, -100, -125, -150):
            p.append(P(leaf(32, 55, a, 17, 9), 'petal'))
        p.append(E(32, 56, 13, 3.6, 'gold'))
    else:
        p += halo(32, 21, 18, 8, 'petal', 0.55)
        p += halo(32, 21, 12, 8, 'petal', 0.6, 22.5)
    p.append(E(32, 21, 5, 5, 'gold'))
    lap_y = 52 if mega else 53
    p.append(E(32, lap_y, 14, 5.5, 'leaf'))
    p.append(E(21, lap_y, 3.5, 2.4, 'cream'))
    p.append(E(43, lap_y, 3.5, 2.4, 'cream'))
    p.append(E(32, 40, 9, 11, 'leaf'))
    p.append(E(32, 42, 5.5, 8, 'cream', tag='front'))
    p.append(P(leaf(25, 31, 195, 15, 8), 'leaf2'))
    p.append(P(leaf(39, 31, 165, 15, 8), 'leaf2'))
    if mega:
        # a second pair of arms holding orbs over the head
        p.append(T([(25, 33, 2.1), (16, 28, 1.9), (12, 20 - g, 1.8)], 'leaf'))
        p.append(T([(39, 33, 2.1), (48, 28, 1.9), (52, 20 - g, 1.8)], 'leaf'))
    p.append(T([(24.5, 33, 2.4), (21, 41, 2.2), (28.5, 45.5, 2)], 'leaf'))
    p.append(T([(39.5, 33, 2.4), (43, 41, 2.2), (35.5, 45.5, 2)], 'leaf'))
    p.append(E(30.5, 45.5, 2.2, 2, 'cream'))
    p.append(E(33.5, 45.5, 2.2, 2, 'cream'))
    tail = [(42, 50, 3), (48, 54, 3), (45, 59.5, 2.8), (33, 60.5, 2.6), (22, 59, 2.4)]
    p.append(T(tail, 'leaf', pattern=ring(11, 'cream')))
    p.append(P(leaf(22, 59, -100, 8, 6), 'leaf'))
    p.append(P(leaf(23.5, 20, -112, 15, 7.5), 'leaf'))
    p.append(P(leaf(40.5, 20, 112, 15, 7.5), 'leaf'))
    p.append(P(leaf(24, 20.5, -112, 11, 3.5), 'petal', tag='front'))
    p.append(P(leaf(40, 20.5, 112, 11, 3.5), 'petal', tag='front'))
    p.append(E(32, 22, 9, 8.5, 'leaf'))
    p.append(E(32, 25.5, 6.5, 4.8, 'cream', tag='face'))
    if mega:
        p += eye(32, 16, 1.7, 2.3, 13)
        p += eye(28, 23, 1.8, 2.2, 12)
        p += eye(36, 23, 1.8, 2.2, 12)
    else:
        p.append(E(32, 16.5, 1.5, 2.1 + 0.4 * g, 'gem'))
        p.append(L([(26.5, 23), (27.5, 24), (29, 24), (30, 23)], 'ol', flat=1, tag='face'))
        p.append(L([(34, 23), (35, 24), (36.5, 24), (37.5, 23)], 'ol', flat=1, tag='face'))
    p.append(L([(32, 25.5), (32, 25.5)], 'ol', flat=1, tag='face'))
    p.append(L([(30.5, 27.5), (32, 28), (33.5, 27.5)], 'ol', flat=1, tag='face'))
    # floating psychic orbs
    oy = 38 - 2 * g
    if mega:
        p.append(E(12, 17 - g, 3.2, 3.2, 'gem'))
        p.append(E(52, 17 - g, 3.2, 3.2, 'gem'))
        p.append(E(8, 44 + g, 2.4, 2.4, 'gem'))
        p.append(E(56, 44 + g, 2.4, 2.4, 'gem'))
    else:
        p.append(E(10, oy, 2.6, 2.6, 'gem'))
        p.append(E(54, oy + 4 * g - 2, 2.6, 2.6, 'gem'))
    return p


# ============================================================ Fire: Emberkit, Cinderlynx, Frostblaze
def flame(x, y, ang, ln, wid, mat='flame', inner=True):
    out = [P(leaf(x, y, ang, ln, wid, tip=0.8), mat)]
    if inner:
        out.append(P(leaf(x, y, ang, ln * 0.6, wid * 0.5, tip=0.8), 'flame2'))
    return out


def cat_head(cx, cy, rx, ry, ear_h, ear_tip, ruff, eye_r, frost=False, ear_mat='fur', mouth_open=False):
    p = []
    # ears: wide lynx ears with a tuft on the tip
    for sd in (-1, 1):
        ob = (cx + sd * rx * 0.98, cy - ry * 0.05)
        ib = (cx + sd * rx * 0.12, cy - ry * 0.8)
        tip = (cx + sd * rx * 0.78, cy - ry - ear_h)
        p.append(P([ob, tip, ib], ear_mat))
        p.append(P([(cx + sd * rx * 0.8, cy - ry * 0.3), (tip[0] - sd * 0.6, tip[1] + 3.5), (cx + sd * rx * 0.3, cy - ry * 0.75)], 'dark', tag='front'))
        if ear_tip == 'flame':
            p += flame(tip[0], tip[1] + 1.5, sd * 8, 6.5, 4)
        elif ear_tip == 'ice':
            p.append(P(leaf(tip[0], tip[1] + 1.5, sd * 6, 8, 3.2), 'ice'))
    # cheek ruffs
    rm = 'ice' if frost else 'fur'
    for sd in (-1, 1):
        p.append(P(leaf(cx + sd * rx * 0.75, cy + ry * 0.25, sd * 118, ruff, ruff * 0.6), rm))
    p.append(E(cx, cy, rx, ry, 'fur'))
    p.append(E(cx, cy + ry * 0.45, rx * 0.46, ry * 0.38, 'cream', tag='face'))
    p.append(E(cx, cy + ry * 0.25, 1.1, 0.8, 'ol', flat=11, tag='face'))
    ex = rx * 0.45
    p += eye(cx - ex, cy - ry * 0.1, eye_r, eye_r * 1.15, 14, slit=True, lid='l')
    p += eye(cx + ex, cy - ry * 0.1, eye_r, eye_r * 1.15, 14, slit=True, lid='r')
    my = cy + ry * 0.62
    if mouth_open:
        p.append(E(cx, my + 0.5, 1.8, 1.3, 'ol', flat=11, tag='face'))
    else:
        p.append(L([(cx - 2, my), (cx - 1, my + 0.8), (cx, my), (cx + 1, my + 0.8), (cx + 2, my)], 'ol', flat=1, tag='face'))
    p.append(L([(cx - 1, cy - ry * 0.9), (cx - 1, cy - ry * 0.6)], 'ol', flat=13, tag='front'))
    p.append(L([(cx + 1, cy - ry * 0.9), (cx + 1, cy - ry * 0.6)], 'ol', flat=13, tag='front'))
    return p


def emberkit(f=0):
    p = []
    p.append(T([(39, 59, 2.4), (46, 56, 2.3), (49, 49 - f, 2.1)], 'fur'))
    p += flame(49, 49 - f, 15 + 10 * f, 9, 6)
    p.append(E(24.5, 57.5, 4.5, 4.2, 'fur'))
    p.append(E(39.5, 57.5, 4.5, 4.2, 'fur'))
    p.append(E(32, 53.5, 8, 8, 'fur'))
    p.append(P(leaf(32, 45, 180, 12, 9), 'cream', tag='front'))
    p.append(T([(28, 52, 2.3), (28, 60.5, 2.2)], 'fur'))
    p.append(T([(36, 52, 2.3), (36, 60.5, 2.2)], 'fur'))
    p.append(E(28, 61, 2.6, 1.7, 'cream'))
    p.append(E(36, 61, 2.6, 1.7, 'cream'))
    p += cat_head(32, 39.5, 10, 8, 7, 'flame', 6, 2.2, mouth_open=bool(f))
    return p


def cinderlynx(f=0):
    p = []
    p.append(T([(42, 50, 3), (50, 45, 2.7), (53, 35 - f, 2.4)], 'fur', pattern=lambda x, y, t: 'dark' if 0.45 < t < 0.6 else None))
    p += flame(53, 36 - f, 12 + 8 * f, 12, 8)
    p.append(T([(22, 49, 4.2), (21, 56, 3.2), (21, 60.5, 2.8)], 'fur'))
    p.append(T([(42, 49, 4.2), (43, 56, 3.2), (43, 60.5, 2.8)], 'fur'))
    p.append(E(20.5, 61.2, 3.4, 1.8, 'cream'))
    p.append(E(43.5, 61.2, 3.4, 1.8, 'cream'))
    p.append(E(32, 47, 11, 8, 'fur'))
    for a in (-150, -120, -90, -60, 60, 90, 120, 150, 180):
        p.append(P(leaf(32, 31, a, 11 + f, 6, tip=0.8), 'flame'))
    p.append(P(leaf(32, 38, 180, 11, 9), 'cream', tag='front'))
    stripes = lambda x, y, t: 'dark' if 0.35 < t < 0.45 or 0.6 < t < 0.7 else None
    p.append(T([(27, 47, 3), (27, 60.5, 2.6)], 'fur', pattern=stripes))
    p.append(T([(37, 47, 3), (37, 60.5, 2.6)], 'fur', pattern=stripes))
    p.append(E(27, 61.2, 3, 1.8, 'cream'))
    p.append(E(37, 61.2, 3, 1.8, 'cream'))
    p += cat_head(32, 29.5, 9, 7.5, 10, 'flame', 8, 1.9, mouth_open=bool(f))
    return p


def frostblaze(f=0, mega=False):
    p = []
    if mega:
        for k, (dx, ph) in enumerate(((0, 0), (5, 1))):
            m = 'aur' if k == 0 else 'aur2'
            w = 2 * math.sin((f + ph) * math.pi)
            p.append(T([(44, 49, 3.2), (52, 44, 3), (56 + dx, 34 + w, 2.6), (54 + dx, 22 - w, 2.2), (58 + dx, 12, 1.4)], m))
    else:
        p.append(T([(44, 50, 3.5), (52, 43, 3.2), (55, 31 - f, 3)], 'fur', pattern=lambda x, y, t: 'ice' if t > 0.62 else None))
        p.append(P([(55, 31 - f), (51, 23 - f), (55, 15 - f), (59, 23 - f)], 'ice'))
    p.append(T([(20, 47, 5), (18.5, 55, 3.8), (18, 60.5, 3.3)], 'fur'))
    p.append(T([(44, 47, 5), (45.5, 55, 3.8), (46, 60.5, 3.3)], 'fur'))
    p.append(E(17.5, 61.2, 4, 2, 'ice'))
    p.append(E(46.5, 61.2, 4, 2, 'ice'))
    p.append(E(32, 45, 13, 9, 'fur'))
    if mega:
        angs = (-160, -135, -110, -85, -60, -35, 35, 60, 85, 110, 135, 160, 180)
        for i, a in enumerate(angs):
            m = ('aur', 'aur2')[i % 2]
            p.append(P(leaf(32, 25, a, 19 + f, 8, tip=0.8), m))
        for sd in (-1, 1):
            p.append(P([(32 + sd * 9, 38), (32 + sd * 17, 31), (32 + sd * 14, 41)], 'ice'))
            p.append(P([(32 + sd * 11, 41), (32 + sd * 19, 38), (32 + sd * 14, 45)], 'ice'))
    else:
        for a in (-160, -132, -104, -76, -48, 48, 76, 104, 132, 160, 180):
            p.append(P(leaf(32, 25, a, 16 + f, 8, tip=0.8), 'flame',
                       pattern=beyond(32, 25, 12, 'ice')))
    p.append(P(leaf(32, 34, 180, 14, 11), 'cream', tag='front'))
    stripes = lambda x, y, t: 'dark' if 0.3 < t < 0.4 or 0.55 < t < 0.65 else None
    p.append(T([(26, 46, 3.6), (25, 60.5, 3)], 'fur', pattern=stripes))
    p.append(T([(38, 46, 3.6), (39, 60.5, 3)], 'fur', pattern=stripes))
    p.append(E(25, 61.2, 3.5, 2, 'ice'))
    p.append(E(39, 61.2, 3.5, 2, 'ice'))
    p += cat_head(32, 24.5, 10, 8, 13, 'ice', 10, 2.0, frost=True, mouth_open=bool(f))
    p.append(P([(32, 14.5), (34, 17.5), (32, 20.5), (30, 17.5)], 'ice', tag='front'))
    if mega:
        p.append(P([(26, 17), (28, 9), (30, 16)], 'ice'))
        p.append(P([(38, 17), (36, 9), (34, 16)], 'ice'))
    # fangs
    p.append(L([(30.5, 30), (30.5, 30.5)], 'ol', flat=15, tag='face'))
    p.append(L([(33.5, 30), (33.5, 30.5)], 'ol', flat=15, tag='face'))
    return p


# ============================================================ Water: Finnip, Reeflance, Toxirion
def spines(cx, cy, angs, ln, r0=1.1, mat='cream', stripe='red', step=None):
    out = []
    for a in angs:
        rad = math.radians(a)
        x1, y1 = cx + math.sin(rad) * ln, cy - math.cos(rad) * ln
        out.append(T([(cx, cy, r0), (x1, y1, 0.45)], mat, pattern=ring(step or max(3, int(ln / 2.5)), stripe)))
    return out


def fan(x, y, ang, ln, wid, mat='cream', stripe='red', deg=14):
    return P(leaf(x, y, ang, ln, wid, tip=0.7), mat, pattern=rays_from(x, y, deg, stripe))


def finnip(f=0):
    b = -f
    p = []
    p += spines(32, 40 + b, (-40, -20, 0, 20, 40), 10 + f)
    p.append(fan(40, 49 + b, 105, 11, 10))
    p.append(fan(24, 49 + b, -105, 11, 10))
    p.append(P(leaf(32, 54 + b, 180, 7, 9), 'blue'))
    p.append(E(32, 46 + b, 10, 8.5, 'blue'))
    p.append(E(32, 50 + b, 6, 4, 'cream', tag='front'))
    p.append(fan(37, 51 + b, 140, 6, 5, deg=20))
    p.append(fan(27, 51 + b, -140, 6, 5, deg=20))
    p += eye(28, 44.5 + b, 2.5, 2.9, 13)
    p += eye(36, 44.5 + b, 2.5, 2.9, 13)
    p.append(E(32, 49.5 + b, 1.4, 1.1, 'ol', flat=11, tag='face'))
    p.append(E(25, 48 + b, 1.2, 0.7, 'ol', flat=12, tag='face'))
    p.append(E(39, 48 + b, 1.2, 0.7, 'ol', flat=12, tag='face'))
    return p


def reeflance(f=0):
    p = []
    p.append(T([(32, 50, 4), (37, 56, 3.4), (34, 60.5, 2.6), (26, 60, 2)], 'blue'))
    p.append(fan(25, 60, -95, 8, 7))
    p.append(fan(43, 39, 118 + 6 * f, 17, 14, deg=12))
    p.append(fan(21, 39, -118 - 6 * f, 17, 14, deg=12))
    p += spines(32, 24, (-55, -35, 35, 55), 11)
    p.append(T([(32, 26, 2.4), (32, 7 - f, 0.6)], 'cream', pattern=ring(6, 'red')))
    p.append(E(32, 40, 10, 12, 'blue'))
    p.append(E(32, 44, 6, 7.5, 'cream', tag='front', pattern=lambda x, y, t: 'red' if int(y / 3) % 2 else None))
    p.append(E(32, 27, 8.5, 7, 'blue'))
    p += eye(28.5, 26.5, 2.1, 2.4, 13, lid='l')
    p += eye(35.5, 26.5, 2.1, 2.4, 13, lid='r')
    p.append(L([(29.5, 31), (31, 31.8), (33, 31.8), (34.5, 31)], 'ol', flat=1, tag='face'))
    p.append(E(24, 30, 1.2, 0.7, 'ol', flat=12, tag='face'))
    p.append(E(40, 30, 1.2, 0.7, 'ol', flat=12, tag='face'))
    p.append(fan(39, 45, 150, 8, 6, deg=20))
    p.append(fan(25, 45, -150, 8, 6, deg=20))
    return p


def toxirion(f=0, mega=False):
    p = []
    if mega:
        for i, (x, y, r) in enumerate(((8, 20, 3), (56, 16, 3.4), (5, 40, 2.4), (59, 38, 2.6), (12, 54, 2), (52, 56, 2.2))):
            p.append(E(x, y - f * (1 if i % 2 else -1), r, r, 'venom'))
    p.append(T([(32, 50, 5.5), (42, 56, 4.8), (40, 61, 3.6), (28, 61, 3), (21, 58, 2.4)], 'blue',
               pattern=lambda x, y, t: 'navy' if int(t * 10) % 3 == 0 else None))
    p.append(fan(20, 57, -70, 9, 8))
    wing = 26 if mega else 23
    p.append(fan(43, 30, 125 + 5 * f, wing, wing * 0.75, deg=11))
    p.append(fan(21, 30, -125 - 5 * f, wing, wing * 0.75, deg=11))
    n = (-70, -50, -30, -10, 10, 30, 50, 70) if mega else (-50, -28, -8, 8, 28, 50)
    p += spines(32, 18, n, 16 if mega else 12, r0=1.3, mat='venom', stripe='red' if not mega else 'cream')
    p.append(E(32, 37, 11, 13, 'blue'))
    p.append(E(32, 41, 6.5, 9, 'cream', tag='front', pattern=lambda x, y, t: 'red' if int(y / 3) % 2 else None))
    p.append(E(23.5, 28, 3, 3, 'venom'))
    p.append(E(40.5, 28, 3, 3, 'venom'))
    p.append(T([(23, 32, 2.6), (18, 41, 2.4), (21, 48, 2.2)], 'blue'))
    p.append(T([(41, 32, 2.6), (46, 41, 2.4), (43, 48, 2.2)], 'blue'))
    p += spines(21, 48, (-160, -200), 6, r0=1, mat='venom', stripe='venom')
    p += spines(43, 48, (160, 200), 6, r0=1, mat='venom', stripe='venom')
    p.append(E(32, 22, 8.5, 7, 'blue'))
    p.append(P([(25, 24), (32, 29.5), (39, 24), (32, 27)], 'navy'))
    p += eye(28.5, 21.5, 2, 2.2, 13, lid='l')
    p += eye(35.5, 21.5, 2, 2.2, 13, lid='r')
    p.append(L([(29, 26.5), (35, 26.5)], 'ol', flat=1, tag='face'))
    p.append(L([(30, 27), (30, 27.5)], 'ol', flat=15, tag='face'))
    p.append(L([(34, 27), (34, 27.5)], 'ol', flat=15, tag='face'))
    if mega:
        p.append(P([(26, 16), (32, 8), (38, 16), (32, 13)], 'venom'))
    return p


# ============================================================ registry
# key: (function, palette, shiny palette, mats)
FORMS = {
    'LOTLING': (lotling, GRASS, GRASS_SHINY, GRASS_MATS),
    'LOTARI': (lotari, GRASS, GRASS_SHINY, GRASS_MATS),
    'MANDALOTUS': (mandalotus, GRASS, GRASS_SHINY, GRASS_MATS),
    'MANDALOTUS_MEGA': (lambda f=0: mandalotus(f, True), GRASS_MEGA, GRASS_MEGA_SHINY, GRASS_MATS),
    'EMBERKIT': (emberkit, FIRE, FIRE_SHINY, FIRE_MATS),
    'CINDERLYNX': (cinderlynx, FIRE, FIRE_SHINY, FIRE_MATS),
    'FROSTBLAZE': (frostblaze, FIRE, FIRE_SHINY, FIRE_MATS),
    'FROSTBLAZE_MEGA': (lambda f=0: frostblaze(f, True), FIRE_MEGA, FIRE_MEGA_SHINY, FIRE_MATS),
    'FINNIP': (finnip, WATER, WATER_SHINY, WATER_MATS),
    'REEFLANCE': (reeflance, WATER, WATER_SHINY, WATER_MATS),
    'TOXIRION': (toxirion, WATER, WATER_SHINY, WATER_MATS),
    'TOXIRION_MEGA': (lambda f=0: toxirion(f, True), WATER_MEGA, WATER_MEGA_SHINY, WATER_MATS),
}
