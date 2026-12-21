# Tourmaline: draws the new battle backgrounds.
# Each background is a 240x112 scene (sky/wall rows 0-5 in BG palette 2,
# ground rows 6-13 in palette 3) with the two battle platforms, cut into
# tiles for graphics/battle_environment/tm/<name>/{tiles.png,map.bin,palette.pal}.
# Palette 4 is copied from the environment whose entry animation is reused.
import math, os, random, struct, sys
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else '.'
PREVIEW = sys.argv[2] if len(sys.argv) > 2 else None
SRC = os.path.join(ROOT, 'graphics/battle_environment')
OUT = os.path.join(SRC, 'tm')

W, H, HZ = 256, 112, 48
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]

def hx(s):
    s = s.lstrip('#')
    return tuple(int(s[i:i + 2], 16) for i in (0, 2, 4))

def ramp(a, b, n):
    a, b = hx(a), hx(b)
    return ['%02x%02x%02x' % tuple(round(a[k] + (b[k] - a[k]) * i / (n - 1)) for k in range(3)) for i in range(n)]

def dith(x, y, f):
    return BAYER[y & 3][x & 3] < f * 16

# ---------------------------------------------------------------- canvas
class Canvas:
    def __init__(self):
        self.p = [[1] * W for _ in range(H)]
    def set(self, x, y, c):
        if 0 <= y < H:
            self.p[y][x % W] = c
    def get(self, x, y):
        return self.p[y][x % W]

# ---------------------------------------------------------------- sky / wall
def draw_sky(cv, t, rng):
    for y in range(HZ):
        v = y / (HZ - 1) * 5
        b = int(v); f = v - b
        for x in range(W):
            cv.set(x, y, 1 + min(5, b + (1 if dith(x, y, f) else 0)))
    kind = t.get('dk', 'none')
    if kind in ('stars', 'space'):
        for _ in range(55 if kind == 'stars' else 90):
            x, y = rng.randrange(W), rng.randrange(HZ - 6)
            cv.set(x, y, rng.choice((7, 8, 8, 9)))
        for _ in range(6):
            x, y = rng.randrange(W), rng.randrange(2, HZ - 10)
            for dx, dy in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)):
                cv.set(x + dx, y + dy, 7 if (dx, dy) == (0, 0) else 8)
    if kind == 'space':
        cx, cy, r = 196, 18, 13
        for y in range(cy - r - 2, cy + r + 3):
            for x in range(cx - r - 2, cx + r + 3):
                d = math.hypot(x - cx, y - cy)
                if d <= r:
                    lx = (x - cx + 6) ** 2 + (y - cy + 6) ** 2
                    cv.set(x, y, 7 if lx < 60 else 8 if lx < 260 else 9)
                elif d <= r + 1.6 and y < cy:
                    cv.set(x, y, 8)
    if kind in ('clouds', 'sun_clouds'):
        for i in range(5):
            cx, cy = 26 + i * 51 + rng.randrange(-8, 8), rng.randrange(8, 26)
            blobs = [(cx + rng.randrange(-14, 14), cy + rng.randrange(-3, 3), rng.randrange(5, 9)) for _ in range(5)]
            for y in range(cy - 12, cy + 10):
                for x in range(cx - 26, cx + 26):
                    inside = [b for b in blobs if (x - b[0]) ** 2 + ((y - b[1]) * 1.6) ** 2 <= b[2] ** 2]
                    if inside:
                        low = max((y - b[1]) * 1.6 / b[2] for b in inside)
                        cv.set(x, y, 8 if low > 0.45 else 7)
    if kind in ('sun', 'sun_clouds', 'moon'):
        cx, cy, r = (58, 15, 9) if kind != 'moon' else (200, 14, 8)
        for y in range(cy - r - 6, cy + r + 7):
            for x in range(cx - r - 6, cx + r + 7):
                d = math.hypot(x - cx, y - cy)
                if d <= r:
                    if kind == 'moon' and math.hypot(x - cx - 4, y - cy + 2) < r - 1:
                        continue
                    cv.set(x, y, 7)
                elif d <= r + 5 and dith(x, y, 1 - (d - r) / 5) and kind != 'moon':
                    cv.set(x, y, 8)
    if kind == 'embers':
        for _ in range(70):
            x, y = rng.randrange(W), rng.randrange(HZ - 4)
            cv.set(x, y, rng.choice((7, 8, 8)))
    if kind == 'snow':
        for _ in range(90):
            x, y = rng.randrange(W), rng.randrange(HZ - 2)
            cv.set(x, y, 7)
            if rng.random() < 0.3:
                cv.set(x + 1, y, 8)
    if kind == 'ash':
        for _ in range(80):
            x, y = rng.randrange(W), rng.randrange(HZ - 2)
            cv.set(x, y, rng.choice((7, 8, 9)))
    if kind == 'rain':
        for _ in range(70):
            x, y = rng.randrange(W), rng.randrange(HZ - 6)
            for k in range(4):
                cv.set(x - k // 2, y + k, 7 if k < 2 else 8)
    if kind == 'rays':
        for i in range(4):
            x0 = 20 + i * 64
            for y in range(HZ):
                for x in range(x0 + y // 2, x0 + y // 2 + 10):
                    if dith(x, y, 0.35) and cv.get(x, y) < 5:
                        cv.set(x, y, 7)
    if kind == 'spots':
        for i in range(4):
            x0 = 32 + i * 64
            for y in range(HZ):
                half = 3 + y // 4
                for x in range(x0 - half, x0 + half + 1):
                    f = 0.55 - abs(x - x0) / (half + 1) * 0.45
                    if dith(x, y, f):
                        cv.set(x, y, 7 if abs(x - x0) < half // 2 else 8)
            for x in range(x0 - 3, x0 + 4):
                cv.set(x, 0, 9); cv.set(x, 1, 7)
    if kind == 'beams':
        for i in range(5):
            x0 = 18 + i * 52 + rng.randrange(-6, 6)
            w = rng.randrange(2, 5)
            for y in range(HZ):
                for x in range(x0 - w - 2, x0 + w + 3):
                    d = abs(x - x0)
                    if d <= w:
                        cv.set(x, y, 7 if d < w - 1 else 8)
                    elif dith(x, y, 0.4):
                        cv.set(x, y, 9)
    if kind == 'nebula':
        for y in range(HZ):
            for x in range(W):
                v = math.sin(x / 19.0 + y / 9.0) + math.sin(x / 7.0 - y / 13.0) * 0.6
                if v > 1.05:
                    cv.set(x, y, 8 if v > 1.4 else 9)
        for _ in range(40):
            cv.set(rng.randrange(W), rng.randrange(HZ - 4), 7)
    if kind == 'aurora':
        for x in range(W):
            yc = 14 + 6 * math.sin(x / 21.0) + 3 * math.sin(x / 8.0)
            for y in range(int(yc) - 6, int(yc) + 7):
                d = abs(y - yc) / 6
                if d < 1 and dith(x, y, 1 - d):
                    cv.set(x, y, 7 if d < 0.35 else 8)

def silhouette(cv, kind, base, lo, rng, cols, period=256):
    """Draws a far/near layer. cols = (light, mid, dark)."""
    L, M, D = cols
    if kind == 'none':
        return
    tops = [HZ] * W
    shade = [[None] * W for _ in range(HZ)]
    if kind == 'mountains' or kind == 'snowpeaks' or kind == 'volcano_peaks':
        peaks = [(rng.randrange(period), rng.randrange(lo, base), rng.uniform(0.7, 1.2)) for _ in range(5)]
        if kind == 'volcano_peaks':
            peaks = [(150, 8, 0.75), (40, 28, 1.0), (230, 26, 1.1)]
        for x in range(W):
            best, side = HZ, 0
            for px, h, s in peaks:
                for off in (-period, 0, period):
                    d = x - (px + off)
                    y = h + abs(d) * s
                    if kind == 'volcano_peaks' and h == 8 and abs(d) < 9:
                        y = h + 2
                    if y < best:
                        best, side = y, d
            tops[x] = int(best)
            for y in range(int(best), HZ):
                c = L if side < 0 else M
                if y > HZ - 8 and dith(x, y, (y - HZ + 8) / 8):
                    c = D
                if kind == 'snowpeaks' and y < best + 4 + (x % 3):
                    c = 7
                shade[y][x] = c
    elif kind in ('treeline', 'reeds', 'deadtrees', 'pines', 'palms', 'tombs', 'city', 'pillars',
                  'crystals', 'stands', 'floatrocks', 'dunes', 'rocks', 'icicles', 'cloudsea', 'sea', 'banners', 'bricks'):
        pass
    if kind == 'dunes':
        for x in range(W):
            y0 = base + 5 * math.sin(x / 23.0) + 3 * math.sin(x / 9.0 + 1)
            for y in range(int(y0), HZ):
                f = (x / 23.0) % (2 * math.pi)
                shade[y][x] = L if math.cos(x / 23.0) > 0 else M
                if y > HZ - 5:
                    shade[y][x] = D if dith(x, y, 0.5) else shade[y][x]
    if kind == 'treeline':
        x = 0
        while x < period:
            r = rng.randrange(6, 11)
            cx, cy = x, base + rng.randrange(-4, 5)
            for yy in range(cy - r, HZ):
                for xx in range(cx - r, cx + r + 1):
                    if yy < cy and (xx - cx) ** 2 + (yy - cy) ** 2 > r * r:
                        continue
                    c = M
                    if yy < cy and (xx - cx + r * 0.4) ** 2 + (yy - cy + r * 0.4) ** 2 < (r * 0.55) ** 2:
                        c = L
                    if yy > cy + 4 or (xx - cx) > r * 0.5:
                        c = D if dith(xx, yy, 0.6) else M
                    for off in (0, period):
                        if 0 <= xx + off < W or 0 <= (xx + off) % W < W:
                            shade[yy][(xx + off) % W] = c
            x += rng.randrange(8, 14)
    if kind == 'pines':
        x = 0
        while x < period:
            h = rng.randrange(base - 10, base + 6)
            hgt = HZ - h
            for yy in range(h, HZ):
                half = int((yy - h) * 0.45) + 1
                if yy > HZ - 4:
                    half = 1
                for xx in range(x - half, x + half + 1):
                    c = L if xx < x else M
                    if (yy - h) % 6 == 5:
                        c = D
                    for off in (0, period):
                        shade[yy][(xx + off) % W] = c
            x += rng.randrange(9, 16)
    if kind == 'deadtrees' or kind == 'reeds':
        x = 0
        while x < period:
            h = rng.randrange(lo, base)
            for yy in range(h, HZ):
                for off in (0, period):
                    shade[yy][(x + off) % W] = M
                    if kind == 'deadtrees':
                        shade[yy][(x + 1 + off) % W] = D
            if kind == 'deadtrees':
                for b in range(3):
                    by = h + 4 + b * 6
                    dirn = 1 if b % 2 else -1
                    for k in range(5):
                        for off in (0, period):
                            if by - k // 2 < HZ:
                                shade[by - k // 2][(x + dirn * k + off) % W] = M
            else:
                for off in (0, period):
                    shade[h][(x + off) % W] = L
                    shade[h + 1][(x + off) % W] = L
            x += rng.randrange(4, 9) if kind == 'reeds' else rng.randrange(18, 30)
    if kind == 'palms':
        for x in (14, 132, 210):
            h = base
            for yy in range(h, HZ):
                xx = x + (yy - h) // 6
                shade[yy][xx % W] = M; shade[yy][(xx + 1) % W] = D
            for a in range(-3, 4):
                for k in range(14):
                    xx = x + int(k * math.cos(a * 0.55)) * (1 if a >= 0 else -1)
                    yy = h + int(k * 0.35 * abs(a)) - (4 if k < 6 else 4 - (k - 6) // 2)
                    if 0 <= yy < HZ:
                        shade[yy][xx % W] = L if a < 0 else M
    if kind == 'tombs':
        for i in range(10):
            x = i * 26 + rng.randrange(-4, 4)
            w, h = rng.randrange(6, 10), rng.randrange(8, 15)
            y0 = HZ - h
            for yy in range(y0, HZ):
                for xx in range(x, x + w):
                    if yy < y0 + 3 and (xx - x - w / 2) ** 2 + (yy - y0 - 3) ** 2 > (w / 2) ** 2:
                        continue
                    shade[yy][xx % W] = L if xx < x + 2 else (D if xx == x + w - 1 else M)
            if i % 3 == 1:
                for yy in range(y0 - 7, y0):
                    shade[yy][(x + w // 2) % W] = M
                for xx in range(x + w // 2 - 2, x + w // 2 + 3):
                    shade[y0 - 5][xx % W] = M
    if kind == 'city':
        x = 0
        while x < period:
            w, h = rng.randrange(14, 28), rng.randrange(lo, base)
            for yy in range(h, HZ):
                for xx in range(x, x + w):
                    c = M if xx > x + 2 else L
                    if xx == x + w - 1:
                        c = D
                    if yy > h + 2 and (xx - x) % 4 in (1, 2) and (yy - h) % 5 in (1, 2) and xx < x + w - 2:
                        c = 7 if rng.random() < 0.45 else D
                    for off in (0, period):
                        shade[yy][(xx + off) % W] = c
            if rng.random() < 0.4:
                for yy in range(h - 6, h):
                    for off in (0, period):
                        shade[yy][(x + w // 2 + off) % W] = D
            x += w + rng.randrange(0, 4)
    if kind in ('pillars', 'banners'):
        for i in range(W // 64 * 2):
            x = 16 + i * 32
            for yy in range(0, HZ):
                for xx in range(x - 5, x + 6):
                    d = xx - x
                    if kind == 'banners':
                        if yy > 34 or (yy > 28 and abs(d) > 34 - yy):
                            continue
                        c = M if abs(d) < 4 else L
                        if abs(d) == 5:
                            c = D
                        if 12 <= yy <= 16 and abs(d) < 3:
                            c = 7
                    else:
                        c = L if d < -2 else (D if d > 2 else M)
                        if yy < 4 or yy > HZ - 5:
                            c = L if yy in (2, HZ - 3) else D
                            if abs(d) > 5:
                                continue
                    shade[yy][xx % W] = c
    if kind == 'stands':
        for yy in range(lo, HZ):
            row = (yy - lo) // 4
            for x in range(W):
                if (yy - lo) % 4 == 0:
                    c = D
                else:
                    c = M if (x + row * 2) % 5 else L
                    if (yy - lo) % 4 == 1 and (x * 7 + row * 3) % 11 < 4:
                        c = 7
                shade[yy][x] = c
    if kind == 'crystals' or kind == 'rocks':
        x = 0
        while x < period:
            h = rng.randrange(lo, base)
            w = rng.randrange(5, 12)
            for yy in range(h, HZ):
                half = (yy - h) * w / max(1, HZ - h) if kind == 'crystals' else w * min(1, (yy - h + 3) / 6)
                for xx in range(int(x - half), int(x + half) + 1):
                    c = L if xx < x else M
                    if kind == 'rocks' and yy > HZ - 6:
                        c = D
                    for off in (0, period):
                        shade[yy][(xx + off) % W] = c
            x += rng.randrange(10, 22)
    if kind == 'icicles':
        x = 0
        while x < period:
            h = rng.randrange(6, 22)
            for yy in range(0, h):
                half = max(0, int((h - yy) * 0.25))
                for xx in range(x - half, x + half + 1):
                    for off in (0, period):
                        shade[yy][(xx + off) % W] = L if xx <= x else M
            x += rng.randrange(6, 13)
    if kind == 'floatrocks':
        for (cx, cy, r) in ((40, 18, 10), (120, 30, 6), (190, 12, 8), (235, 34, 5)):
            for yy in range(cy - r // 2, cy + r * 2):
                for xx in range(cx - r, cx + r + 1):
                    dx = abs(xx - cx)
                    if yy < cy:
                        if (yy - cy) * -2 > r - dx:
                            continue
                    elif dx > r - (yy - cy) * r / (r * 2):
                        continue
                    c = L if yy < cy else (M if dith(xx, yy, 0.6) else D)
                    shade[yy][xx % W] = c
    if kind == 'sea':
        for yy in range(base, HZ):
            for x in range(W):
                c = L if yy == base else (M if (yy - base) < 5 else D)
                if (x * 3 + yy * 7) % 23 == 0:
                    c = 7
                shade[yy][x] = c
    if kind == 'cloudsea':
        for x in range(W):
            y0 = base + 3 * math.sin(x / 11.0) + 2 * math.sin(x / 5.0)
            for yy in range(int(y0), HZ):
                c = L if yy < y0 + 3 else (M if yy < y0 + 9 else D)
                shade[yy][x] = c
    if kind == 'bricks':
        for yy in range(lo, HZ):
            for x in range(W):
                row = (yy - lo) // 6
                c = M
                if (yy - lo) % 6 == 0:
                    c = D
                elif (x + (row % 2) * 8) % 16 == 0:
                    c = D
                elif (yy - lo) % 6 == 1:
                    c = L
                shade[yy][x] = c
    for y in range(HZ):
        for x in range(W):
            if shade[y][x] is not None:
                cv.set(x, y, shade[y][x])

# ---------------------------------------------------------------- ground
def draw_ground(cv, t, rng):
    kind = t.get('gk', 'bands')
    for y in range(HZ, H):
        d = (y - HZ) / (H - HZ)
        v = d * 3.0
        b = int(v); f = v - b
        band = int(math.log(y - HZ + 4) * 6)
        for x in range(W):
            c = 1 + min(3, b + (1 if dith(x, y, f) else 0))
            if kind in ('bands', 'water', 'mud') and band % 2 == 1 and c < 4 and dith(x, y, 0.5):
                c += 1
            cv.set(x, y, c)
    if kind == 'tiles':
        vpx, vpy = 128, -40
        for y in range(HZ, H):
            depth = (y - vpy)
            row = int(math.log(y - HZ + 6) * 7)
            prev = int(math.log(y - 1 - HZ + 6) * 7)
            for x in range(W):
                u = (x - vpx) * 60.0 / depth
                if row != prev:
                    cv.set(x, y, 6)
                elif abs(u - round(u / 16.0) * 16) < 60.0 / depth * 0.6:
                    cv.set(x, y, 6)
                elif (int(u // 16) + row // 2) % 2 == 0 and cv.get(x, y) > 1:
                    cv.set(x, y, cv.get(x, y) - 1)
        return
    n = t.get('specks', 60)
    for _ in range(n):
        x, y = rng.randrange(64), rng.randrange(HZ + 2, H)
        size = 1 + (y - HZ) // 22
        for rep in range(4):
            xx = x + rep * 64
            if kind == 'grass':
                for k in range(size + 1):
                    cv.set(xx - k, y - k, 5); cv.set(xx + k, y - k, 5)
                cv.set(xx, y, 6)
            elif kind == 'cracks':
                for k in range(size * 4):
                    cv.set(xx + k, y + (k // 3) % 2, 14 if k % 3 else 15)
            elif kind == 'water':
                for k in range(size * 3):
                    cv.set(xx + k, y, 5)
            elif kind == 'snow':
                cv.set(xx, y, 5)
                if size > 1:
                    cv.set(xx + 1, y, 5); cv.set(xx, y - 1, 5)
            elif kind == 'puddles':
                for k in range(-size * 3, size * 3 + 1):
                    for j in range(size):
                        cv.set(xx + k, y + j, 14 if (k + j) % 4 else 15)
            elif kind == 'ripples':
                for k in range(size * 6):
                    cv.set(xx + k, y + int(math.sin(k / 3.0)), 5)
                    cv.set(xx + k, y + 1 + int(math.sin(k / 3.0)), 6)
            else:
                cv.set(xx, y, 5 if rng.random() < 0.5 else 6)
                if size > 1:
                    cv.set(xx + 1, y, 6)

# ---------------------------------------------------------------- platforms
def draw_platform(cv, cx, cy, rx, ry, t, rng):
    kind = t.get('pk', 'plain')
    thick = 4 if kind in ('stage', 'rock', 'ice', 'float', 'prism', 'ring') else 2
    for y in range(int(cy - ry - 1), int(cy + ry + thick + 2)):
        for x in range(int(cx - rx - 1), int(cx + rx + 2)):
            e = ((x - cx) / rx) ** 2 + ((y - cy - thick) / ry) ** 2
            if e <= 1 and 0 <= y < H and y >= HZ:
                cv.set(x, y, 11 if e > 0.75 or y > cy else 10)
    for y in range(int(cy - ry - 1), int(cy + ry + 2)):
        for x in range(int(cx - rx - 1), int(cx + rx + 2)):
            nx, ny = (x - cx) / rx, (y - cy) / ry
            e = nx * nx + ny * ny
            if e > 1 or y < HZ or y >= H:
                continue
            if e > 0.86:
                c = 7 if ny < 0.1 else 11
            else:
                lum = 0.55 - nx * 0.35 - ny * 0.45
                v = max(0.0, min(2.0, (1 - lum) * 2.0))
                b = int(v); f = v - b
                c = 8 + min(2, b + (1 if dith(x, y, f) else 0))
            if kind in ('ring', 'stage') and 0.40 < e < 0.50:
                c = 12
            if kind == 'ring' and e < 0.07:
                c = 13
            cv.set(x, y, c)
    det = {'grass': 26, 'sand': 30, 'rock': 22, 'ice': 10, 'snow': 30, 'lava': 10, 'cloud': 0,
           'water': 14, 'ash': 30, 'mud': 18, 'float': 14, 'prism': 12, 'plain': 18}.get(kind, 0)
    for _ in range(int(det * rx / 60)):
        a = rng.uniform(0, 2 * math.pi); r = math.sqrt(rng.uniform(0, 0.7))
        x, y = int(cx + math.cos(a) * r * rx), int(cy + math.sin(a) * r * ry)
        if y < HZ or y >= H:
            continue
        if kind == 'grass':
            for k in range(3):
                cv.set(x - k, y - k, 12); cv.set(x + k, y - k, 12)
            cv.set(x, y, 13)
        elif kind == 'ice' or kind == 'prism':
            for k in range(4):
                cv.set(x + k, y - k // 2, 12 if k else 13)
        elif kind == 'lava':
            for k in range(6):
                cv.set(x + k, y + (k // 2) % 2, 14 if k % 2 else 15)
        elif kind == 'water':
            for k in range(5):
                cv.set(x + k, y, 12)
        else:
            cv.set(x, y, 12); cv.set(x + 1, y, 13)

# ---------------------------------------------------------------- tiles
def build(t):
    rng = random.Random(t['seed'])
    bg = Canvas()
    draw_sky(bg, t, rng)
    silhouette(bg, t.get('fk', 'none'), t.get('farBase', 26), t.get('farLo', 8), rng, (10, 11, 12))
    silhouette(bg, t.get('nk', 'none'), t.get('nearBase', 36), t.get('nearLo', 24), rng, (13, 14, 15))
    draw_ground(bg, t, rng)
    full = Canvas()
    full.p = [row[:] for row in bg.p]
    draw_platform(full, 175.5, 63.5, 63, 15, t, rng)
    draw_platform(full, 64, 116, 60, 15, t, rng)
    tiles, lookup = [bytes(64)], {bytes(64): (0, 0, 0)}
    def tile_of(cv, tx, ty):
        return bytes(cv.p[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
    def add(data):
        if data in lookup:
            return lookup[data]
        idx = len(tiles)
        tiles.append(data)
        rows = [data[i * 8:(i + 1) * 8] for i in range(8)]
        hf = b''.join(r[::-1] for r in rows)
        vf = b''.join(rows[::-1])
        hvf = b''.join(r[::-1] for r in rows[::-1])
        lookup[data] = (idx, 0, 0)
        lookup.setdefault(hf, (idx, 1, 0))
        lookup.setdefault(vf, (idx, 0, 1))
        lookup.setdefault(hvf, (idx, 1, 1))
        return lookup[data]
    m = [0] * 2048
    for blk, cv in ((0, full), (1, bg)):
        for ty in range(14):
            for tx in range(32):
                i, h, v = add(tile_of(cv, tx, ty))
                pal = 2 if ty < 6 else 3
                m[blk * 1024 + ty * 32 + tx] = i | h << 10 | v << 11 | pal << 12
        for ty in (30, 31):
            for tx in range(32):
                m[blk * 1024 + ty * 32 + tx] = m[blk * 1024 + tx]
    return tiles, m, full

def read_pal(p):
    l = open(p).read().split('\n')
    return [tuple(int(v) for v in l[3 + i].split()) for i in range(int(l[2]))]

def gba(c):
    return tuple((v >> 3) << 3 for v in c)

def write(t):
    tiles, m, full = build(t)
    if len(tiles) > 512:
        raise SystemExit('%s: %d tiles' % (t['name'], len(tiles)))
    d = os.path.join(OUT, t['name'])
    os.makedirs(d, exist_ok=True)
    sky = [hx(t['sky'][0])] + [hx(c) for c in t['sky'] + t['deco'] + t['far'] + t['near']]
    gnd = [hx(t['ground'][0])] + [hx(c) for c in t['ground'] + t['gdet'] + t['plat'] + t['glow']]
    assert len(sky) == 16 and len(gnd) == 16, (t['name'], len(sky), len(gnd))
    entry = read_pal(os.path.join(SRC, t['entry'], 'palette.pal'))[32:48]
    pal = [gba(c) for c in sky + gnd] + entry
    with open(os.path.join(d, 'palette.pal'), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n%d\n' % len(pal))
        for c in pal:
            f.write('%d %d %d\n' % c)
    rows = (len(tiles) + 15) // 16
    im = Image.new('P', (128, rows * 8))
    im.putpalette([v for c in sky for v in c])
    px = im.load()
    for i, data in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(i % 16) * 8 + x, (i // 16) * 8 + y] = data[y * 8 + x]
    im.save(os.path.join(d, 'tiles.png'))
    open(os.path.join(d, 'map.bin'), 'wb').write(struct.pack('<2048H', *m))
    prev = Image.new('RGB', (240, 112))
    pp = prev.load()
    for y in range(112):
        for x in range(240):
            v = full.p[y][x]
            pp[x, y] = pal[(0 if y < HZ else 16) + v]
    return prev, len(tiles)

# ---------------------------------------------------------------- themes
def T(name, entry, seed, sky, deco, far, near, ground, gdet, plat, glow=('ffffff', 'ffffff'), **kw):
    d = dict(name=name, entry=entry, seed=seed, sky=list(sky), deco=list(deco), far=list(far), near=list(near),
             ground=list(ground), gdet=list(gdet), plat=list(plat), glow=list(glow))
    d.update(kw)
    return d

THEMES = [
    T('forest', 'tall_grass', 11, ramp('1f4a2a', '8fc97a', 6), ('f8f4b0', 'd8e890', '70a050'),
      ('5c9a52', '3f7a3c', '2a5a30'), ('2f6a34', '1f4f28', '143a1c'),
      ('6fb85a', '5aa04a', '4a8a3c', '3c7432'), ('a8e07a', '2e5a26'),
      ('e0f8a8', 'a0dc78', '78c058', '58a040', '2c6020', 'c8f090', '3a7a2a'),
      fk='treeline', farBase=18, nk='pines', nearBase=26, gk='grass', pk='grass', specks=50),
    T('city', 'building', 12, ramp('6aa8e8', 'd8ecf8', 6), ('fff4a0', 'e8e8f0', 'b8c8e0'),
      ('9fb4d0', '8098b8', '60789a'), ('6a7a98', '4c5a78', '343e58'),
      ('b8bcc8', 'a4a8b8', '9094a8', '7c8098'), ('d8dce8', '5c6078'),
      ('f0f0f8', 'd0d4e0', 'b4b8c8', '9498ac', '505470', 'f8d048', '7880a0'),
      dk='clouds', fk='city', farBase=20, farLo=4, nk='city', nearBase=30, nearLo=18, gk='tiles', pk='ring'),
    T('beach', 'sand', 13, ramp('3a88e0', 'b8e4f8', 6), ('ffffff', 'd8ecf8', '98c8f0'),
      ('70c8f0', '3898d8', '2070b8'), ('58a048', '387830', '6a4a28'),
      ('f8e8b0', 'f0dc98', 'e8d088', 'e0c478'), ('fff8e0', 'c8a868'),
      ('fffae0', 'f8e8b0', 'f0d898', 'e0c080', 'b09058', 'f8a8a0', 'ffffff'),
      dk='sun_clouds', fk='sea', farBase=36, nk='palms', nearBase=18, gk='sand', pk='sand', specks=40),
    T('desert', 'sand', 14, ramp('f0a858', 'f8e8b8', 6), ('fffce8', 'f8e0a0', 'e8b870'),
      ('e8b878', 'd09860', 'b07848'), ('c88850', 'a86838', '885028'),
      ('f0c888', 'e8b878', 'e0a868', 'd09858'), ('f8e0b0', 'b07840'),
      ('f8e0b0', 'f0c888', 'e0b070', 'c89458', '8a5a30', 'fff0c8', 'a06838'),
      dk='sun', fk='dunes', farBase=30, nk='dunes', nearBase=38, gk='ripples', pk='sand', specks=30),
    T('ash', 'sand', 15, ramp('707078', 'c8c8c8', 6), ('e8e8e8', 'a8a8a8', '585858'),
      ('9898a0', '787880', '585860'), ('6a6a60', '505048', '383830'),
      ('b8b8b0', 'a8a8a0', '989890', '888880'), ('d8d8d0', '606058'),
      ('e8e8e0', 'c8c8c0', 'b0b0a8', '989890', '585850', 'f0f0e8', '707068'),
      dk='ash', fk='snowpeaks', farBase=24, nk='treeline', nearBase=34, gk='snow', pk='ash', specks=70),
    T('snow', 'building', 16, ramp('8ab4e0', 'f0f8ff', 6), ('ffffff', 'e0f0ff', 'a8c8e8'),
      ('c8dcf0', 'a0bce0', '7898c8'), ('5878a0', '3c5a80', '2a4060'),
      ('f8fcff', 'e8f4ff', 'd8eaf8', 'c8dcf0'), ('ffffff', 'a0bcd8'),
      ('ffffff', 'f0f8ff', 'd8e8f8', 'b8d0e8', '7090b8', 'ffffff', 'a8c4e0'),
      dk='snow', fk='snowpeaks', farBase=22, nk='pines', nearBase=28, gk='snow', pk='snow', specks=60),
    T('volcano', 'rock', 17, ramp('301018', 'f07830', 6), ('fff080', 'f8a040', 'c04020'),
      ('583030', '402028', '281820'), ('302028', '201820', '100c10'),
      ('5a4040', '4a3434', '3c2a2a', '302020'), ('7a5a50', '1c1010'),
      ('8a6a60', '6a5048', '584040', '483434', '201418', 'fff080', 'f86020'),
      glow=('f86020', 'fff080'), dk='embers', fk='volcano_peaks', nk='rocks', nearBase=36, nearLo=28,
      gk='cracks', pk='lava', specks=22),
    T('burial_ground', 'building', 18, ramp('282040', 'a898b8', 6), ('f8f4e0', 'c8c0d8', '685878'),
      ('6a5a80', '524468', '3c3050'), ('8a8898', '686878', '484858'),
      ('6a7868', '5c6a5c', '4e5c50', '424e44'), ('8a9888', '303830'),
      ('c8c8d0', 'a8a8b8', '9090a0', '787888', '404050', 'd0b8f0', '606070'),
      dk='moon', fk='mountains', farBase=20, farLo=6, nk='tombs', gk='bands', pk='ring', specks=40),
    T('soaring', 'building', 19, ramp('2060c8', 'a8d8f8', 6), ('ffffff', 'e0f0ff', 'b8d8f0'),
      ('ffffff', 'd8ecfa', 'a8cce8'), ('ffffff', 'e8f4fc', 'c8e0f4'),
      ('ffffff', 'f0f8ff', 'e0eefa', 'd0e4f6'), ('ffffff', 'b8d4ee'),
      ('ffffff', 'f8fcff', 'e8f2fc', 'd0e4f6', '98bce0', 'ffffff', 'c0d8f0'),
      dk='sun', fk='cloudsea', farBase=34, gk='snow', pk='cloud', specks=20),
    T('puddle', 'pond_water', 20, ramp('586878', 'a8b8c8', 6), ('d8e8f8', 'b0c4d8', '788898'),
      ('4a6050', '3a4e42', '2c3c34'), ('3a4a40', '2c3a32', '202a24'),
      ('8a7a60', '7a6a52', '6a5a46', '5c4e3c'), ('a89878', '4a3c2c'),
      ('b0a080', '9a8a6c', '8a7a5e', '786a50', '4a3e2c', 'a8c0e0', '6a5a44'),
      glow=('7890b0', 'c0d4f0'), dk='rain', fk='treeline', farBase=24, gk='puddles', pk='mud', specks=14),
    T('marsh', 'pond_water', 21, ramp('6a8070', 'c8d8b8', 6), ('f0f8e0', 'c8d8b8', '8a9a80'),
      ('6a8a58', '50704a', '3c5838'), ('7a9a48', '5a7a38', '405a28'),
      ('6a8a5a', '5a7a4c', '4c6a40', '405c36'), ('8aa880', '2c4028'),
      ('9ab888', '7a9a6a', '688a5a', '587a4c', '304a28', '6a98a0', '405a38'),
      glow=('5a8890', '90c0c8'), dk='clouds', fk='treeline', farBase=26, nk='reeds', nearBase=34, nearLo=26,
      gk='puddles', pk='mud', specks=12),
    T('swamp', 'pond_water', 22, ramp('1a2828', '6a8070', 6), ('c8e0b0', '809878', '3c4c40'),
      ('3a4a3c', '2c3a30', '202a24'), ('2a3428', '1e281e', '141c14'),
      ('3e4a34', '34402c', '2a3626', '222c1e'), ('58684a', '161e12'),
      ('6a7a58', '56664a', '48583e', '3a4a32', '1c2618', '78a088', '34442c'),
      glow=('3a5850', '6a9888'), dk='stars', fk='deadtrees', farLo=6, farBase=16, gk='mud', pk='mud', specks=20),
    T('ice', 'cave', 23, ramp('183058', '90c8f0', 6), ('ffffff', 'c8ecff', '88b8e8'),
      ('d8f0ff', 'a8d4f4', '78b0e0'), ('c8eeff', '88c4f0', '5898d0'),
      ('d8f0ff', 'c4e4f8', 'b0d8f4', '9ccaf0'), ('ffffff', '78a8d8'),
      ('ffffff', 'e0f4ff', 'c0e4fa', 'a0d0f4', '5888c0', 'ffffff', 'b8e0ff'),
      dk='stars', fk='icicles', nk='crystals', nearBase=36, nearLo=24, gk='water', pk='ice', specks=24),
    T('sky_pillar', 'building', 24, ramp('1c3a3a', '5a8a80', 6), ('c8f0d8', '88c0a8', '3a5a50'),
      ('4a7068', '3a5a54', '2c4842'), ('8aa898', '6a8a7c', '4a6a5e'),
      ('7a9a88', '6c8c7a', '5e7e6c', '527060'), ('a0c0ac', '3a5446'),
      ('b8d8c4', '98b8a4', '84a490', '70907c', '3a5446', 'f0e070', '5a7a68'),
      fk='bricks', farLo=0, nk='pillars', gk='tiles', pk='ring'),
    T('distortion_world', 'building', 25, ramp('0c0818', '583870', 6), ('f0d8ff', 'a070d0', '603888'),
      ('5a4870', '403458', '2c2440'), ('3a2c50', '2a2038', '1a1428'),
      ('4a3a60', '3e3054', '342848', '2a2040'), ('7a60a0', '1a1028'),
      ('8a78a8', '6c5c8c', '5a4a78', '4a3c68', '201830', 'd090ff', '3e3058'),
      dk='nebula', fk='floatrocks', gk='tiles', pk='float'),
    T('space', 'building', 26, ramp('000008', '182850', 6), ('ffffff', 'b8c8f0', '5868a0'),
      ('2a3050', '20263e', '181c2e'), ('8a8890', '6a6870', '4a4850'),
      ('a8a8b0', '989aa2', '888a94', '7a7c86'), ('c8c8d0', '505058'),
      ('d0d0d8', 'b4b4bc', '9c9ca6', '868690', '45454e', 'e8e8f0', '68686f'),
      dk='space', gk='plain', pk='rock', specks=60),
    T('ultra_space', 'building', 27, ramp('f8a8d8', 'fff8c8', 6), ('ffffff', 'b8f8ff', 'f878c8'),
      ('f8d0f0', 'e0a8e0', 'c080c8'), ('a8f0f8', '78d0e8', '50a8d0'),
      ('fff0f8', 'f8e0f0', 'f0d0e8', 'e8c0e0'), ('ffffff', 'c898c8'),
      ('ffffff', 'fff0fa', 'f4d8f0', 'e8c0e6', 'a878b8', '88f0ff', 'f8a8e0'),
      dk='aurora', fk='crystals', farBase=30, farLo=10, gk='water', pk='prism', specks=30),
    T('raid', 'cave', 28, ramp('100818', '602848', 6), ('ffc8f0', 'f060b0', '702050'),
      ('3a2838', '2c1e2c', '201420'), ('4a3040', '382432', '281822'),
      ('4a3842', '3e2e38', '34262e', '2a1e26'), ('6a4a5a', '1a1016'),
      ('7a5a6a', '62485a', '523c4c', '443240', '1e121a', 'ff80d0', 'ffd0f0'),
      glow=('f050b0', 'ffc0f0'), dk='beams', fk='rocks', farBase=30, farLo=12, gk='cracks', pk='ring', specks=18),
]

def arena_theme(name, seed, wall, spot, stands, banner, floor, fdet, plat, ring):
    return T(name, 'building', seed, ramp(wall[0], wall[1], 6), spot, stands, banner,
             ramp(floor[0], floor[1], 4), fdet, plat, ring,
             dk='spots', fk='stands', farLo=26, nk='banners', gk='tiles', pk='stage')

ARENAS = [
    # name, wall top/bottom, spotlight (light, mid, dark), stands, banners, floor, floor lines, platform, glow
    ('arena_normal', ('483c30', 'b8a088'), ('fff8e0', 'e8d8b8', '6a5a48'), ('a89078', '8a7460', '6a5848'),
     ('f8f0e0', 'd8c8b0', 'a89880'), ('d8c8a8', 'b8a888'), ('e8dcc0', '8a7a60'),
     ('fff8e8', 'e8dcc4', 'd4c6a8', 'bcae90', '6a5a46', 'e05050', 'a89878')),
    ('arena_rock', ('3a3028', '9a8470'), ('fff0d0', 'd8c0a0', '5a4a3a'), ('8a7460', '6c5a4a', '504236'),
     ('c8a878', 'a08458', '785e3c'), ('a89078', '887058'), ('c0a88c', '5a4838'),
     ('d8c4a8', 'bca88a', 'a49072', '8c785c', '4a3a2a', 'f0c060', '786450')),
    ('arena_fight', ('301818', '985048'), ('fff0e0', 'e8b8a0', '603028'), ('8a5048', '6c3c36', '502c28'),
     ('f8f0e8', 'e04040', 'a02828'), ('c89868', 'a87848'), ('e8c090', '6a4426'),
     ('e8d0b0', 'd0b08c', 'bc9a74', 'a4805c', '5a3a22', 'e04040', 'f8f0e8')),
    ('arena_electric', ('181830', '505898'), ('ffff90', 'f8e040', '403868'), ('4a4878', '383860', '28284a'),
     ('fff070', 'e8c020', 'a88010'), ('6870a0', '484e80'), ('fff060', '303460'),
     ('c8d0f0', 'a0a8d8', '8890c8', '7078b0', '303460', 'fff060', 'f8c020')),
    ('arena_fire', ('381010', 'c05830'), ('fff0a0', 'f8a040', '702018'), ('8a3a28', '6c2c20', '501e18'),
     ('f8c040', 'e06020', 'a03018'), ('5a3a34', '3c2624'), ('f87830', '1c1010'),
     ('8a6a60', '6a5048', '584040', '483434', '201418', 'fff080', 'f86020')),
    ('arena_flying', ('3870c0', 'd0ecf8'), ('ffffff', 'e8f4fc', '7aa8d8'), ('a8c8e8', '88acd8', '6890c0'),
     ('ffffff', 'f0d878', 'c0a050'), ('e8f0f8', 'c8d8e8'), ('ffffff', '8aa8c8'),
     ('ffffff', 'eef6fc', 'd8e8f4', 'c0d6ea', '7898c0', 'f0d878', 'a8c4e0')),
    ('arena_psychic', ('200c30', '9050a8'), ('fff0ff', 'e8a8f0', '502860'), ('7a4890', '603878', '482860'),
     ('f8a8e8', 'e060c0', 'a03890'), ('6a4888', '4a3068'), ('f8a0f0', '2a1838'),
     ('d8c0f0', 'bca0e0', 'a488cc', '8c70b4', '402858', 'f8a0f0', 'ffe060')),
    ('arena_water', ('102848', '4890c8'), ('e0f8ff', 'a0d8f8', '28507a'), ('3a6a98', '2c5680', '204468'),
     ('a8e8ff', '50b0e8', '2878b8'), ('5898d0', '3870b0'), ('a8e0ff', '183858'),
     ('d8f0ff', 'b0dcf8', '90c8f0', '70b0e4', '285888', 'ffffff', '50a0e0')),
    ('arena_grass', ('183018', '68a858'), ('f8ffd0', 'c8e890', '385a30'), ('4a7a40', '3a6232', '2a4a26'),
     ('f8d0e8', 'e880b8', 'a85088'), ('6aa850', '4a8838'), ('a8e080', '2a5020'),
     ('d0f0a8', 'b0dc88', '90c870', '78b058', '386028', 'f880b8', 'fff0a0')),
    ('arena_poison', ('200c28', '7a4888'), ('f0d8ff', 'c890e0', '402050'), ('603878', '4c2c60', '382048'),
     ('c8f070', '90c040', '5a8820'), ('5a3868', '40284c'), ('b070d0', '1e1024'),
     ('b8a0c8', '9c84b0', '86709a', '705c84', '342440', 'b8f060', 'e090ff')),
    ('arena_ground', ('382818', 'a88050'), ('fff0c0', 'e8c890', '5a4428'), ('8a6a40', '6c5232', '503c24'),
     ('e8c070', 'c09040', '8a6428'), ('b08858', '906c40'), ('d8b080', '4a3420'),
     ('e0c49c', 'c8a880', 'b49068', 'a07c54', '5a4024', 'f0d070', '8a6a44')),
    ('licht', ('a87828', 'fff4d0'), ('ffffff', 'fff0a0', 'c89838'), ('e8d090', 'd0b468', 'b09040'),
     ('ffffff', 'f8d860', 'c8a030'), ('fff8e8', 'e8d8b0'), ('ffe070', 'b89050'),
     ('ffffff', 'fff8e8', 'f4e8c8', 'e4d0a0', 'a88a48', 'f8c830', 'fff0a0')),
    ('eternity', ('06020e', '3a1858'), ('e8c8ff', 'a060e0', '301048'), ('2a1840', '201230', '160c22'),
     ('1a1020', 'a060e0', '5a2888'), ('2a1c3a', '1c1228'), ('a060e0', '0c0814'),
     ('5a4870', '463a5c', '382e4c', '2c243e', '0e0a18', 'c070ff', 'f0d8ff')),
]
for i, (n, wall, spot, stands, banner, floor, fdet, plat) in enumerate(ARENAS):
    THEMES.append(arena_theme(n, 40 + i, wall, spot, stands, banner, floor, fdet, plat, (plat[5], plat[6])))

if __name__ == '__main__':
    previews = []
    for t in THEMES:
        im, n = write(t)
        previews.append((t['name'], im))
        print('%-18s %3d tiles' % (t['name'], n))
    if PREVIEW:
        cols = 4
        rows = (len(previews) + cols - 1) // cols
        sheet = Image.new('RGB', (cols * 244, rows * 116), (40, 40, 40))
        for i, (n, im) in enumerate(previews):
            sheet.paste(im, ((i % cols) * 244 + 2, (i // cols) * 116 + 2))
        sheet = sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST)
        sheet.save(PREVIEW)
