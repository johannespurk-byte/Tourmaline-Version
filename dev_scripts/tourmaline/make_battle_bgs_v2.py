# Tourmaline: battle backgrounds, version 2.
# Every scene is painted in full colour (256x112, the map wraps at 256),
# then reduced to two 15-colour GBA palettes: palette 2 for tile rows 0-5
# (sky, walls, far scenery) and palette 3 for rows 6-13 (ground, platforms).
# Gradients use an ordered dither between the two nearest palette colours.
# Palette 4 is copied from the environment whose entry animation is reused.
# Output: graphics/battle_environment/tm/<name>/{tiles.png,map.bin,palette.pal}
import math, os, random, struct, sys
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else '.'
PREVIEW = sys.argv[2] if len(sys.argv) > 2 else None
ONLY = sys.argv[3].split(',') if len(sys.argv) > 3 and sys.argv[3] else None
SRC = os.path.join(ROOT, 'graphics/battle_environment')
OUT = os.path.join(SRC, 'tm')

W, H, HZ = 256, 112, 48
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]
TAU = 2 * math.pi

# ---------------------------------------------------------------- colour
def hx(s):
    s = s.lstrip('#')
    return (int(s[0:2], 16), int(s[2:4], 16), int(s[4:6], 16))

def C(c):
    return hx(c) if isinstance(c, str) else tuple(c)

def mix(a, b, t):
    a, b = C(a), C(b)
    return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t)

def grad(cols, t):
    t = max(0.0, min(1.0, t))
    n = len(cols) - 1
    if n == 0:
        return C(cols[0])
    v = t * n
    i = min(int(v), n - 1)
    return mix(cols[i], cols[i + 1], v - i)

def hn(x, y, s=0):
    h = (x * 374761393 + y * 668265263 + s * 1442695041) & 0xffffffff
    h = ((h ^ (h >> 13)) * 1274126177) & 0xffffffff
    return ((h ^ (h >> 16)) & 0xffff) / 65536.0

# ---------------------------------------------------------------- canvas
class Img:
    def __init__(self, c='000000'):
        c = C(c)
        self.p = [[c] * W for _ in range(H)]

    def copy(self):
        n = Img.__new__(Img)
        n.p = [r[:] for r in self.p]
        return n

    def set(self, x, y, c):
        y = int(math.floor(y))
        if 0 <= y < H:
            self.p[y][int(math.floor(x)) % W] = C(c)

    def get(self, x, y):
        return self.p[int(y)][int(x) % W]

    def blend(self, x, y, c, a):
        y = int(math.floor(y))
        if 0 <= y < H and a > 0:
            xi = int(math.floor(x)) % W
            self.p[y][xi] = mix(self.p[y][xi], c, min(1.0, a))

def rows(img, y0, y1, cols):
    for y in range(max(0, y0), min(H, y1)):
        c = grad(cols, (y - y0) / max(1, y1 - y0 - 1))
        img.p[y] = [c] * W

def rect(img, x0, y0, x1, y1, c):
    for y in range(y0, y1):
        for x in range(x0, x1):
            img.set(x, y, c)

def glow(img, cx, cy, r, col, strength=0.6, y0=0, y1=H, sy=1.0):
    for y in range(max(y0, int(cy - r * sy)), min(y1, int(cy + r * sy) + 1)):
        for x in range(int(cx - r), int(cx + r) + 1):
            d = math.hypot(x + 0.5 - cx, (y + 0.5 - cy) / sy) / r
            if d < 1:
                img.blend(x, y, col, strength * (1 - d) ** 2)

def disc(img, cx, cy, r, col, y0=0, y1=H, edge=None):
    for y in range(max(y0, int(cy - r - 1)), min(y1, int(cy + r) + 2)):
        for x in range(int(cx - r - 1), int(cx + r) + 2):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - cy)
            if d <= r:
                img.set(x, y, edge if edge and d > r - 1 else col)

def sun(img, cx, cy, r, core, halo, glowr=None, strength=0.55, y1=HZ):
    glow(img, cx, cy, glowr or r * 4, halo, strength, 0, y1)
    glow(img, cx, cy, r * 1.8, core, 0.6, 0, y1)
    disc(img, cx, cy, r, core, 0, y1)

def moon(img, cx, cy, r, light, dark, halo, y1=HZ, phase=None):
    glow(img, cx, cy, r * 3.5, halo, 0.35, 0, y1)
    for y in range(int(cy - r - 1), int(cy + r) + 2):
        for x in range(int(cx - r - 1), int(cx + r) + 2):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - cy)
            if d <= r and 0 <= y < y1:
                if phase and math.hypot(x + 0.5 - cx - phase, y + 0.5 - cy + phase * 0.4) < r:
                    continue
                c = light
                if (x - cx) > r * 0.3 or hn(x // 2, y // 2, 9) > 0.86:
                    c = dark
                img.set(x, y, c)

def stars(img, rng, n, cols, y0=0, y1=HZ, cross=4):
    for _ in range(n):
        img.set(rng.randrange(W), rng.randrange(y0, y1), rng.choice(cols))
    for _ in range(cross):
        x, y = rng.randrange(W), rng.randrange(y0 + 2, y1 - 2)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            img.set(x + dx, y + dy, cols[-1])
        img.set(x, y, cols[0])

# ---------------------------------------------------------------- noise
def fbm1(seed, cells=4, octaves=4, gain=0.5):
    r = random.Random(seed)
    tabs = [[r.random() for _ in range(cells << o)] for o in range(octaves)]
    def f(x):
        tot = norm = 0.0
        amp = 1.0
        for t in tabs:
            n = len(t)
            u = x * n / W
            i = math.floor(u)
            fr = u - i
            s = fr * fr * (3 - 2 * fr)
            a, b = t[i % n], t[(i + 1) % n]
            tot += amp * (a + (b - a) * s)
            norm += amp
            amp *= gain
        return tot / norm
    return f

def heights(seed, base, amp, cells=3, octaves=5, gain=0.55):
    f = fbm1(seed, cells, octaves, gain)
    v = [f(x) for x in range(W)]
    lo, hi = min(v), max(v)
    return [base - amp * (a - lo) / (hi - lo) for a in v]

# ---------------------------------------------------------------- scenery
def cloud(img, rng, cx, cy, w, h, lit, mid, dark, y1=HZ):
    n = max(3, int(w / h * 2.4))
    blobs = []
    for i in range(n):
        t = (i + 0.5) / n
        peak = 1 - abs(t - 0.5) * 1.5
        r = h * (0.42 + 0.5 * peak) * rng.uniform(0.8, 1.12)
        bx = cx - w / 2 + t * w + rng.uniform(-2, 2)
        by = cy + h * 0.5 - r * rng.uniform(0.7, 0.95)
        blobs.append((bx, by, r))
    blobs.sort(key=lambda b: b[1] + b[2] * 0.3)
    bottom = cy + h * 0.5
    for y in range(int(cy - h * 1.3), int(bottom) + 1):
        if y < 0 or y >= y1:
            continue
        for x in range(int(cx - w / 2 - h), int(cx + w / 2 + h) + 1):
            hit = None
            for bx, by, r in blobs:
                if (x + 0.5 - bx) ** 2 + (y + 0.5 - by) ** 2 <= r * r:
                    hit = (bx, by, r)
            if hit is None:
                continue
            bx, by, r = hit
            v = -0.62 * (y + 0.5 - by) / r - 0.38 * (x + 0.5 - bx) / r
            if y >= bottom - 1.5:
                v = min(v, -0.6)
            img.set(x, y, lit if v > 0.18 else (mid if v > -0.32 else dark))

def ridge(img, hs, lit, shadow, deep, y1=HZ, snow=None, snowline=0, seed=0, fog=None, rim=None, deepen=1.2):
    sn = fbm1(seed + 7, 16, 2)
    for x in range(W):
        top = hs[x]
        sl = hs[(x + 2) % W] - hs[(x - 2) % W]
        for y in range(max(0, int(math.ceil(top))), y1):
            t = (y - top) / max(1.0, y1 - top)
            c = lit if sl < 0 else shadow
            c = mix(c, deep, min(1.0, t * deepen))
            if snow and y < snowline + (sn(x) - 0.4) * 9 and y < top + 9:
                c = snow[0] if sl < 0 else snow[1]
            if rim and y == int(math.ceil(top)) and sl < 0:
                c = rim
            if fog:
                c = mix(c, fog[0], fog[1])
            img.set(x, y, c)

def hills(img, seed, base, amp, cells, top, body, deep, y1=HZ, octaves=2, lit=None):
    hs = heights(seed, base, amp, cells, octaves, 0.35)
    for x in range(W):
        t0 = int(round(hs[x]))
        sl = hs[(x + 3) % W] - hs[(x - 3) % W]
        for y in range(max(0, t0), y1):
            t = (y - t0) / max(1, y1 - t0)
            c = mix(body, deep, min(1.0, t * 1.1))
            if lit and sl < -0.4:
                c = mix(c, lit, 0.5)
            if y <= t0 + 1:
                c = top
            img.set(x, y, c)
    return hs

def treeline(img, rng, base, var, rmin, rmax, cols, y1=HZ, step=(7, 12), seed=0):
    hi, mid, lo, dark = cols
    x = rng.randrange(8)
    trees = []
    while x < W:
        trees.append((x, base + rng.randrange(-var, var + 1), rng.randrange(rmin, rmax + 1)))
        x += rng.randrange(*step)
    for tx, cy, r in trees:
        for yy in range(cy - r, y1):
            for xx in range(tx - r, tx + r + 1):
                dx, dy = xx + 0.5 - tx, yy + 0.5 - cy
                if dy < 0 and dx * dx + dy * dy > r * r:
                    continue
                v = -0.6 * dx / r - 0.75 * dy / r + (hn(xx // 2 % 128, yy // 2, seed) - 0.5) * 0.5
                c = hi if v > 0.5 else (mid if v > -0.15 else lo)
                if dy > r * 0.6:
                    c = dark if hn(xx, yy, seed + 1) < min(1, (dy - r * 0.6) / r) + 0.2 else lo
                img.set(xx, yy, c)

def round_tree(img, x, ybase, r, cols, trunk, seed=0):
    hi, mid, lo, dark = cols
    for yy in range(ybase - 3, ybase + 1):
        img.set(x, yy, trunk[0]); img.set(x + 1, yy, trunk[1])
    cy = ybase - 3 - r
    for yy in range(int(cy - r), int(cy + r) + 1):
        for xx in range(int(x - r), int(x + r) + 2):
            dx, dy = xx + 0.5 - x - 0.5, yy + 0.5 - cy
            if dx * dx + dy * dy * 1.15 > r * r:
                continue
            v = -0.6 * dx / r - 0.8 * dy / r + (hn(xx, yy, seed) - 0.5) * 0.45
            c = hi if v > 0.45 else (mid if v > -0.2 else (lo if v > -0.75 else dark))
            img.set(xx, yy, c)

def pines(img, rng, base, hmin, hmax, cols, y1=HZ, step=(6, 11), snow=None):
    hi, mid, lo = cols
    x = rng.randrange(6)
    while x < W:
        h = rng.randrange(hmin, hmax + 1)
        top = base - h
        for yy in range(top, y1):
            k = yy - top
            half = max(0, int(k * 0.42 + 1 - (k % 7) * 0.45 * min(1, k / 7)))
            if yy >= base:
                half = 1
            for xx in range(x - half, x + half + 1):
                c = hi if xx < x else mid
                if xx == x + half or (k % 7 == 6 and yy < base):
                    c = lo
                if snow and k % 7 in (0, 1) and xx <= x and yy < base:
                    c = snow
                img.set(xx, yy, c)
        x += rng.randrange(*step)

def sea_band(img, y0, y1, cols, glint, sunx=None, rng=None, seed=3):
    for y in range(y0, y1):
        c = grad(cols, (y - y0) / max(1, y1 - y0 - 1))
        for x in range(W):
            img.p[y][x] = c
        for x in range(0, W):
            if hn(x // 3 % 22, y, seed) > 0.93:
                img.set(x, y, glint)
            if sunx is not None and abs(x - sunx) < 3 + (y - y0) * 0.9 and hn(x // 2, y, seed + 1) > 0.45:
                img.set(x, y, glint)

# ---------------------------------------------------------------- ground
def scatter(img, rng, n, fn, y0=HZ + 1, y1=H, period=64):
    for _ in range(n):
        x, y = rng.randrange(period), rng.randrange(y0, y1)
        s = (y - HZ) / (H - HZ)
        for k in range(W // period):
            fn(img, x + k * period, y, s)

def tuft(cols):
    def f(img, x, y, s):
        h = 1 + int(s * 3.5)
        for k in range(h):
            img.set(x - (k + 1) // 2, y - k, cols[1] if k < h - 1 else cols[0])
            img.set(x + 1 + (k + 1) // 2, y - k, cols[2] if k < h - 1 else cols[1])
        img.set(x, y, cols[2]); img.set(x + 1, y, cols[2])
    return f

def blade(cols, tall=6):
    def f(img, x, y, s):
        h = 2 + int(s * tall)
        lean = 1 if (x // 7) % 2 else -1
        for k in range(h):
            xx = x + (lean * k * k) // (h * 2 + 1)
            img.set(xx, y - k, cols[0] if k > h * 0.6 else (cols[1] if k > h * 0.25 else cols[2]))
    return f

def flower(c, ci):
    def f(img, x, y, s):
        img.set(x, y, c)
        if s > 0.45:
            img.set(x + 1, y, c); img.set(x, y - 1, c); img.set(x + 1, y - 1, ci)
    return f

def pebble(lit, mid, dark):
    def f(img, x, y, s):
        w = 1 + int(s * 3)
        for dx in range(w + 1):
            img.set(x + dx, y, mid)
            img.set(x + dx, y + 1, dark)
        for dx in range(w):
            img.set(x + dx, y - 1, lit)
    return f

def dash(c, c2=None, ln=3):
    def f(img, x, y, s):
        n = 1 + int(s * ln)
        for k in range(n):
            img.set(x + k, y, c)
        if c2:
            img.set(x + n, y, c2)
    return f

def spark(c):
    def f(img, x, y, s):
        img.set(x, y, c)
        if s > 0.5:
            img.set(x - 1, y, c); img.set(x + 1, y, c); img.set(x, y - 1, c); img.set(x, y + 1, c)
    return f

def ripple(c, c2):
    def f(img, x, y, s):
        n = 2 + int(s * 7)
        for k in range(n):
            img.set(x + k, y + (1 if 0 < k < n - 1 else 0) * 0, c if 0 < k < n - 1 else c2)
        if n > 4:
            for k in range(1, n - 1):
                img.set(x + k, y + 1, c2)
    return f

def persp(img, line, alt=None, tile=16, vpx=128, vpy=-40, y0=HZ, y1=H, k=7, alt_amt=0.12, xoff=0):
    for y in range(y0, y1):
        depth = y - vpy
        row = int(math.log(y - y0 + 6) * k)
        prev = int(math.log(y - 1 - y0 + 6) * k)
        for x in range(W):
            u = (x - vpx) * 60.0 / depth + xoff
            if row != prev:
                img.set(x, y, line)
            elif abs(u - round(u / tile) * tile) < 60.0 / depth * 0.55:
                img.set(x, y, line)
            elif alt and (int(math.floor(u / tile)) + row // 2) % 2 == 0:
                img.blend(x, y, alt, alt_amt)

# ---------------------------------------------------------------- platforms
def plat(top, side, rim, edge, thick=4, **kw):
    d = dict(top=top, side=side, rim=rim, edge=edge, thick=thick, kind='solid', shadow=0.38)
    d.update(kw)
    return d

def platform(img, cx, cy, rx, ry, st, rng):
    kind = st['kind']
    if kind == 'water':
        return water_platform(img, cx, cy, rx, ry, st, rng)
    if kind == 'cloud':
        return cloud_platform(img, cx, cy, rx, ry, st, rng)
    th = st['thick']
    sh = st['shadow']
    if sh:
        for y in range(int(cy - ry), int(cy + ry + th + 7)):
            if HZ <= y < H:
                for x in range(int(cx - rx - 2), int(cx + rx + 12)):
                    e = ((x + 0.5 - cx - 7) / (rx + 3)) ** 2 + ((y + 0.5 - cy - th - 3) / (ry + 2)) ** 2
                    if e <= 1:
                        img.blend(x, y, st.get('shadowc', '000000'), sh * min(1, (1 - e) * 2.2))
    hi, mid, lo = st['top']
    shi, slo = st['side']
    for y in range(int(cy - ry - 1), int(cy + ry + th + 2)):
        if not HZ <= y < H:
            continue
        for x in range(int(cx - rx - 1), int(cx + rx + 2)):
            nx = (x + 0.5 - cx) / rx
            et = nx * nx + ((y + 0.5 - cy) / ry) ** 2
            eb = nx * nx + ((y + 0.5 - cy - th) / ry) ** 2
            if et <= 1 or eb > 1 or y < cy:
                continue
            c = mix(shi, slo, min(1, (nx + 1) / 2 * 0.85 + (y - cy - ry * 0.5) / (ry + th) * 0.4))
            if st.get('bands') and (y - int(cy)) % st['bands'] == 0:
                c = mix(c, slo, 0.5)
            if eb > 0.86:
                c = st['edge']
            img.set(x, y, c)
    glow_ring = st.get('glow')
    for y in range(int(cy - ry - 1), int(cy + ry + 2)):
        if not HZ <= y < H:
            continue
        for x in range(int(cx - rx - 1), int(cx + rx + 2)):
            nx, ny = (x + 0.5 - cx) / rx, (y + 0.5 - cy) / ry
            e = nx * nx + ny * ny
            if e > 1:
                continue
            lum = 0.6 - 0.28 * nx - 0.42 * ny + 0.18 * (1 - e)
            if st.get('tex'):
                lum += (hn(x // 2, y, 5) - 0.5) * st['tex']
            c = grad([lo, mid, hi], lum)
            for col, e0, e1 in st.get('rings', ()):
                if e0 < e <= e1:
                    c = col
            if st.get('center') and e < st['center'][1]:
                c = mix(st['center'][0], hi, max(0, 0.5 - nx - ny) * 0.6)
            if st.get('spokes'):
                a = math.atan2(ny, nx)
                if 0.12 < e < 0.86 and abs(((a / TAU * st['spokes']) % 1) - 0.5) > 0.5 - 0.03 / max(0.3, math.sqrt(e)):
                    c = mix(c, lo, 0.55)
            if e > 0.9:
                c = st['rim'] if ny > -0.2 else mix(lo, st['edge'], 0.4)
            img.set(x, y, c)
    if glow_ring:
        col, e0 = glow_ring
        for y in range(int(cy - ry - 1), int(cy + ry + 2)):
            for x in range(int(cx - rx - 1), int(cx + rx + 2)):
                nx, ny = (x + 0.5 - cx) / rx, (y + 0.5 - cy) / ry
                e = math.sqrt(nx * nx + ny * ny)
                d = abs(e - e0)
                if e <= 0.95 and d < 0.12 and y >= HZ:
                    img.blend(x, y, col, (1 - d / 0.12) * 0.55)
    if st.get('specks'):
        cols, n = st['specks']
        for _ in range(int(n * rx / 60)):
            a, r = rng.uniform(0, TAU), math.sqrt(rng.uniform(0, 0.75))
            x, y = cx + math.cos(a) * r * rx, cy + math.sin(a) * r * ry
            if y >= HZ:
                img.set(x, y, rng.choice(cols))
                if rng.random() < 0.4:
                    img.set(x + 1, y, rng.choice(cols))
    if st.get('cracks'):
        hot, core, n = st['cracks']
        for _ in range(n):
            a, r = rng.uniform(0, TAU), math.sqrt(rng.uniform(0.05, 0.6))
            x, y = cx + math.cos(a) * r * rx, cy + math.sin(a) * r * ry
            dx = rng.choice((-1, 1))
            for k in range(rng.randrange(6, 16)):
                if y >= HZ:
                    img.set(x, y, core if k % 3 else hot)
                    img.blend(x, y - 1, hot, 0.35)
                x += dx
                if rng.random() < 0.35:
                    y += rng.choice((-1, 1))
    if st.get('fringe'):
        fhi, fmid, flo = st['fringe']
        for _ in range(int(rx * 6)):
            a = rng.uniform(0, TAU)
            ex, ey = cx + math.cos(a) * (rx - 0.5), cy + math.sin(a) * (ry - 0.5)
            if math.sin(a) > -0.05:
                L = rng.randrange(1, st['thick'] + 3)
                for k in range(L):
                    if HZ <= ey + k < H:
                        img.set(ex, ey + k, fmid if k < L - 1 else flo)
            else:
                L = rng.randrange(1, 4)
                for k in range(L):
                    if HZ <= ey - k < H:
                        img.set(ex, ey - k, fhi if k == L - 1 else fmid)
        for _ in range(int(rx * 0.5)):
            a, r = rng.uniform(0, TAU), math.sqrt(rng.uniform(0, 0.7))
            x, y = cx + math.cos(a) * r * rx, cy + math.sin(a) * r * ry
            if y >= HZ + 1:
                img.set(x, y, fmid); img.set(x - 1, y - 1, fhi); img.set(x + 1, y - 1, fhi)

def water_platform(img, cx, cy, rx, ry, st, rng):
    hi, mid, lo = st['top']
    for y in range(int(cy - ry - 1), int(cy + ry + 2)):
        if not HZ <= y < H:
            continue
        for x in range(int(cx - rx - 1), int(cx + rx + 2)):
            nx, ny = (x + 0.5 - cx) / rx, (y + 0.5 - cy) / ry
            e = nx * nx + ny * ny
            if e > 1:
                continue
            if e > 0.8:
                img.set(x, y, hi if hn(x // 3, y, 4) > 0.3 else mid)
            elif 0.42 < e < 0.5 or 0.12 < e < 0.16:
                img.set(x, y, mid if hn(x // 2, y, 6) > 0.25 else lo)
            else:
                img.blend(x, y, lo, 0.35)
    for _ in range(int(rx / 6)):
        a = rng.uniform(0, TAU)
        x, y = cx + math.cos(a) * rx * 1.05, cy + math.sin(a) * ry * 1.05
        if y >= HZ:
            for k in range(3):
                img.set(x + k, y, hi)

def cloud_platform(img, cx, cy, rx, ry, st, rng):
    hi, mid, lo = st['top']
    puffs = [(cx + math.cos(a) * rx * 0.82, cy + math.sin(a) * ry * 0.7 + 2, rng.uniform(7, 11))
             for a in [i * TAU / 14 for i in range(14)]]
    puffs.sort(key=lambda p: p[1])
    for y in range(int(cy - ry - 8), int(cy + ry + 12)):
        if not HZ <= y < H:
            continue
        for x in range(int(cx - rx - 10), int(cx + rx + 10)):
            nx, ny = (x + 0.5 - cx) / rx, (y + 0.5 - cy) / ry
            hit = None
            if nx * nx + ny * ny <= 0.85:
                hit = (cx, cy - ry * 0.3, ry * 1.6)
            for p in puffs:
                if (x + 0.5 - p[0]) ** 2 + ((y + 0.5 - p[1]) * 1.3) ** 2 <= p[2] ** 2:
                    hit = p
            if hit:
                v = -0.7 * (y + 0.5 - hit[1]) / hit[2] - 0.3 * (x + 0.5 - hit[0]) / hit[2]
                img.set(x, y, hi if v > 0.1 else (mid if v > -0.45 else lo))

# ---------------------------------------------------------------- icons (9x9)
ICONS = {
    'flame': ['....#....', '...##....', '...###.#.', '..#####..', '.###+###.', '.##+++##.', '.##+++##.', '..##+##..', '...###...'],
    'drop': ['....#....', '...###...', '...###...', '..#####..', '.###++##.', '.##+++##.', '.##++###.', '..#####..', '...###...'],
    'leaf': ['......##.', '....####.', '...#####.', '..##+###.', '.##+####.', '.#+####..', '.+####...', '+.##.....', '.........'],
    'bolt': ['....###..', '...###...', '..###....', '.######..', '...####..', '...###...', '..###....', '..##.....', '.#.......'],
    'eye': ['.........', '..#####..', '.##+++##.', '##+###+##', '#++#+#++#', '##+###+##', '.##+++##.', '..#####..', '.........'],
    'rock': ['.........', '...###...', '..##++#..', '.##++###.', '.#++####.', '##+######', '#########', '.#######.', '.........'],
    'fist': ['.........', '.###.....', '.####....', '.######..', '.#+#+#+#.', '.#######.', '.######..', '..####...', '..####...'],
    'wing': ['.........', '#........', '##.......', '###+.....', '####++...', '.#####++.', '..######+', '...#####.', '.....##..'],
    'bubble': ['....##...', '...#++#..', '...####..', '.##..##..', '#++#.....', '####.###.', '.##.#++##', '....#####', '.....###.'],
    'ground': ['.........', '.........', '....#....', '...###...', '..##+##..', '.##+++##.', '##+++++##', '#########', '.........'],
    'star': ['....#....', '....#....', '...###...', '#########', '.#######.', '..#####..', '..##.##..', '.##...##.', '.#.....#.'],
    'snow': ['....#....', '.#..#..#.', '..#.#.#..', '...###...', '#########', '...###...', '..#.#.#..', '.#..#..#.', '....#....'],
    'ghost': ['...###...', '..#####..', '.##+#+##.', '.#######.', '.#######.', '.#######.', '.#######.', '.##.#.##.', '.#..#..#.'],
    'dragon': ['.#.....#.', '.##...##.', '..#####..', '.##+#+##.', '.#######.', '..#####..', '...###...', '..#.#.#..', '.........'],
    'moon': ['...###...', '..##.....', '.##......', '.##......', '.##......', '.##......', '..##.....', '...###...', '.........'],
    'crown': ['.........', '#...#...#', '##.###.##', '#########', '#+#+#+#+#', '#########', '#########', '.........', '.........'],
    'sun': ['....#....', '.#..#..#.', '..#####..', '..#+++#..', '###+++###', '..#+++#..', '..#####..', '.#..#..#.', '....#....'],
    'infinity': ['.........', '.........', '.##...##.', '#..#.#..#', '#...#...#', '#..#.#..#', '.##...##.', '.........', '.........'],
    'volcano': ['..#.#.#..', '...#.#...', '...###...', '..##+##..', '..#+++#..', '.##+++##.', '.#######.', '#########', '.........'],
    'wave': ['.........', '..###....', '.#+++#...', '#+#..##..', '#.....##.', '...#...##', '..###+###', '.#########', '.........'],
}

def icon(img, x0, y0, name, col, hi=None, scale=1):
    for j, row in enumerate(ICONS[name]):
        for i, ch in enumerate(row):
            if ch == '.':
                continue
            for a in range(scale):
                for b in range(scale):
                    img.set(x0 + i * scale + a, y0 + j * scale + b, col if ch == '#' else (hi or col))

# ---------------------------------------------------------------- indoor kits
def banners(img, accent, dark, trim, ico, icol, ihi=None, y0=6, y1=29, xs=(32, 96, 160, 224), w=7):
    for bx in xs:
        for y in range(y0, y1):
            half = w if y < y1 - 5 else w - (y - (y1 - 5)) * w // 5
            for x in range(bx - half, bx + half + 1):
                c = accent
                if abs(x - bx) >= half - 0 or y == y0:
                    c = dark
                elif x - bx < -half + 2:
                    c = mix(accent, trim, 0.35)
                img.set(x, y, c)
        for x in range(bx - w - 1, bx + w + 2):
            img.set(x, y0 - 1, trim)
        if ico:
            icon(img, bx - 4, y0 + 5, ico, icol, ihi)

def stands(img, rng, y0, y1, step, seat, crowd, wall_dark, tier=5):
    for y in range(y0, y1):
        k = (y - y0) % tier
        depth = 1 - (y - y0) / max(1, y1 - y0)
        for x in range(W):
            if k == 0:
                c = step
            else:
                c = seat
                col = x // 3
                if hn(col % 85, (y - y0) // tier, 11) < 0.78:
                    pc = crowd[int(hn(col % 85, (y - y0) // tier, 12) * len(crowd))]
                    if x % 3 != 2:
                        if k == 1:
                            c = crowd[0] if hn(col, y, 13) < 0.7 else crowd[-1]
                        elif k in (2, 3):
                            c = pc
            img.set(x, y, mix(c, wall_dark, depth * 0.45))

def court(img, line, y0=52):
    for x in range(18, 239):
        img.set(x, y0, line)
    for y in range(y0, H):
        t = (y - y0)
        img.set(18 - t * 0.9, y, line)
        img.set(238 + t * 0.9, y, line)
        img.set(128 + t * 0.0, y, line)

def floor_reflect(img, col, y0=HZ, n=10, a=0.35):
    for y in range(y0, y0 + n):
        f = (1 - (y - y0) / n) * a
        for x in range(W):
            img.blend(x, y, col, f)

def panels(img, y0, y1, seam, lit, period=32):
    for y in range(y0, y1):
        for x in range(W):
            if x % period == 0:
                img.set(x, y, seam)
            elif x % period == 1:
                img.set(x, y, lit)

# ---------------------------------------------------------------- arenas
def stadium(a):
    def paint(img, rng):
        rows(img, 0, HZ, a['wall'])
        top = 6
        if a.get('open'):
            rows(img, 0, 12, a['open'])
            for i, cx in enumerate((40, 130, 210)):
                cloud(img, rng, cx, 6 + i % 2 * 2, 34, 7, 'ffffff', 'e8f2fc', 'c0d8f0', y1=12)
            top = 12
        else:
            for x in range(8, W, 32):
                rect(img, x - 2, 1, x + 2, 3, a['lamp'])
                glow(img, x, 2, 7, a['lamp'], 0.4, 0, HZ)
        stands(img, rng, top, 34, a['step'], a['seat'], a['crowd'], C(a['wall'][0]))
        for bx in (40, 168):
            for y in range(4, HZ):
                spread = (y - 4) * 0.45 + 3
                for x in range(int(bx - spread), int(bx + spread) + 1):
                    img.blend(x + (y - 4) * 0.5, y, a['lamp'], 0.10 * (1 - abs(x - bx) / spread))
        banners(img, a['accent'], a['accent_dark'], a['trim'], a['icon'], a['icol'], a.get('ihi'), y0=top, y1=top + 22)
        rows_ = [(34, a['rail']), (35, a['accent_dark'])]
        for y, c in rows_:
            for x in range(W):
                img.set(x, y, c)
        for y in range(36, 39):
            for x in range(W):
                img.set(x, y, a['accent'] if y == 37 else a['accent_lit'])
        for y in range(39, HZ):
            c = grad(a['barrier'], (y - 39) / 8)
            for x in range(W):
                cc = c
                if (x // 4) % 16 in (3, 4, 5, 6, 7, 8) and 41 <= y <= 45:
                    cc = mix(c, a['accent_lit'], 0.22)
                img.set(x, y, cc)
        a['floor'](img, rng)
        floor_reflect(img, a['accent_lit'], HZ, 8, 0.28)
        if a.get('court'):
            court(img, a['court'])
    return paint

def floor_tiles(cols, line, alt=None):
    def f(img, rng):
        rows(img, HZ, H, cols)
        persp(img, line, alt or cols[0], alt_amt=0.15)
    return f

def floor_stripes(cols, alt):
    def f(img, rng):
        rows(img, HZ, H, cols)
        for y in range(HZ, H):
            depth = y + 40
            for x in range(W):
                u = (x - 128) * 60.0 / depth
                if int(math.floor(u / 12)) % 2 == 0:
                    img.blend(x, y, alt, 0.5)
    return f

def floor_water(cols, hi, mid):
    def f(img, rng):
        rows(img, HZ, H, cols)
        scatter(img, rng, 70, ripple(hi, mid))
        for y in (60, 86):
            for x in range(W):
                img.set(x, y, 'f8f8f8' if (x // 4) % 2 else 'e04040')
    return f

def floor_stone(cols, line, moss=None):
    def f(img, rng):
        rows(img, HZ, H, cols)
        persp(img, line, None, tile=24, k=5)
        for y in range(HZ, H):
            for x in range(W):
                if hn(x // 3 % 86, y // 2, 21) > 0.9:
                    img.blend(x, y, moss or line, 0.45)
    return f

def floor_wood(cols, line):
    def f(img, rng):
        rows(img, HZ, H, cols)
        for y in range(HZ, H):
            depth = y + 40
            for x in range(W):
                u = (x - 128) * 60.0 / depth
                if abs(u - round(u / 10) * 10) < 60.0 / depth * 0.55:
                    img.set(x, y, line)
                elif hn(int(math.floor(u / 10)) & 63, (y * 3) // 5, 31) > 0.9:
                    img.blend(x, y, line, 0.35)
    return f

def floor_lava(cols, hot, core):
    def f(img, rng):
        rows(img, HZ, H, cols)
        persp(img, cols[-1], None, tile=24, k=5)
        for _ in range(14):
            x, y = rng.randrange(64), rng.randrange(HZ + 2, H - 2)
            dx = rng.choice((-1, 1))
            pts = []
            for k in range(rng.randrange(8, 22)):
                pts.append((x, y))
                x += dx
                if rng.random() < 0.3:
                    y += rng.choice((-1, 1))
            for rep in range(4):
                for px, py in pts:
                    img.blend(px + rep * 64, py - 1, hot, 0.4)
                    img.set(px + rep * 64, py, core)
    return f

def floor_sand(cols, ripple_c):
    def f(img, rng):
        rows(img, HZ, H, cols)
        scatter(img, rng, 60, dash(ripple_c, None, 6))
    return f

def floor_ice(cols, line, shine):
    def f(img, rng):
        rows(img, HZ, H, cols)
        persp(img, line, shine, tile=20, alt_amt=0.25)
        scatter(img, rng, 20, dash(shine, None, 5))
    return f

def arena_theme(name, seed, accent, accent_dark, accent_lit, icon_name, wall, step, seat, crowd, floor, **kw):
    a = dict(accent=accent, accent_dark=accent_dark, accent_lit=accent_lit, icon=icon_name, icol='ffffff',
             ihi=accent_lit, trim='f0d060', wall=wall, step=step, seat=seat, crowd=crowd, lamp='fff8e0',
             rail='e8e8f0', barrier=(mix(wall[1], '000000', 0.25), mix(wall[1], '000000', 0.55)), floor=floor)
    a.update(kw)
    return dict(name=name, entry='building', seed=seed, paint=stadium(a), plat=a['plat'])

def stage_plat(top, side, ring, rim='ffffff', edge='202028'):
    return plat(top, side, rim, edge, thick=6, rings=[(ring, 0.42, 0.5)], spokes=0, glow=(ring, 0.68), shadow=0.45, bands=3)

# ---------------------------------------------------------------- halls (Elite Four, Champion)
def hall(a):
    def paint(img, rng):
        rows(img, 0, HZ, a['wall'])
        for wx in (32, 96, 160, 224):
            for y in range(6, 38):
                for x in range(wx - 11, wx + 12):
                    dx = x - wx
                    if y < 16 and dx * dx + (y - 16) ** 2 * 1.2 > 121:
                        continue
                    c = grad(a['window'], (y - 6) / 32)
                    img.set(x, y, c)
            for x in range(wx - 12, wx + 13):
                img.set(x, 38, a['sill'])
            if a.get('wfx'):
                a['wfx'](img, rng, wx)
        for px in (0, 64, 128, 192):
            for y in range(0, 41):
                for x in range(px - 7, px + 8):
                    d = x - px
                    c = a['pillar'][0] if d < -3 else (a['pillar'][1] if d < 3 else a['pillar'][2])
                    if y in (0, 1, 38, 39, 40):
                        c = a['pillar'][0] if y in (0, 38) else a['pillar'][2]
                    img.set(x, y, c)
            if a.get('torch'):
                for y in range(18, 24):
                    img.set(px, y, a['pillar'][2])
                glow(img, px, 14, 10, a['torch'][1], 0.5, 0, HZ)
                for k, (dx, dy) in enumerate(((0, 0), (0, -1), (-1, -1), (1, -1), (0, -2), (0, -3), (-1, 0), (1, 0))):
                    img.set(px + dx, 17 + dy, a['torch'][0] if k < 2 else a['torch'][1])
        for y in range(41, HZ):
            c = grad(a['base'], (y - 41) / 6)
            img.p[y] = [c] * W
        if a.get('trimline'):
            img.p[41] = [C(a['trimline'])] * W
        rows(img, HZ, H, a['floor'])
        persp(img, a['floorline'], a['floor'][0], tile=24, k=6, alt_amt=0.2)
        for y in range(HZ, H):
            t = (y - HZ) / (H - HZ)
            half = 22 + t * 70
            for x in range(int(128 - half), int(128 + half) + 1):
                edge = abs(x - 128) > half - 2 - t * 3
                img.set(x, y, a['carpet'][1] if edge else grad([a['carpet'][2], a['carpet'][0]], t * 0.7 + (hn(x // 2, y, 41) - 0.5) * 0.05))
        floor_reflect(img, a['reflect'], HZ, 10, 0.3)
    return paint

# ---------------------------------------------------------------- hideouts (teams)
def hideout(a):
    def paint(img, rng):
        rows(img, 0, HZ, a['wall'])
        panels(img, 6, 40, a['seam'], a['panel_lit'])
        for y in range(1, 6):
            c = a['pipe'][0] if y == 2 else (a['pipe'][1] if y < 5 else a['pipe'][2])
            img.p[y] = [C(c)] * W
        for x in range(0, W, 48):
            rect(img, x, 1, x + 3, 6, a['pipe'][2])
        for mx in (64, 192):
            for y in range(9, 31):
                for x in range(mx - 24, mx + 24):
                    edge = y in (9, 30) or x in (mx - 24, mx + 23)
                    c = a['frame'] if edge else grad(a['screen'], (y - 9) / 21)
                    if not edge and (y % 3 == 0):
                        c = mix(c, a['screen'][0], 0.25)
                    img.set(x, y, c)
            icon(img, mx - 9, 11, a['icon'], a['accent_lit'], 'ffffff', scale=2)
            glow(img, mx, 20, 30, a['accent'], 0.18, 0, HZ)
        for x in range(4, W, 16):
            if x % 128 not in (52, 68, 180 % 128, 196 % 128):
                img.set(x, 34, a['accent_lit']); img.set(x + 1, 34, a['accent'])
                glow(img, x, 34, 4, a['accent_lit'], 0.3, 0, HZ)
        for y in range(40, HZ):
            for x in range(W):
                img.set(x, y, a['accent'] if ((x + y) // 4) % 2 else a['stripe_dark'])
        img.p[40] = [C(a['panel_lit'])] * W
        rows(img, HZ, H, a['floor'])
        persp(img, a['floorline'], a['floor'][0], tile=12, k=9, alt_amt=0.18)
        floor_reflect(img, a['accent'], HZ, 10, 0.3)
    return paint

# ---------------------------------------------------------------- scenes
GRASS_FR = ('b8ec80', '78c050', '3c7a30')
S = []

def scene(name, entry, seed, plat_style):
    def deco(fn):
        S.append(dict(name=name, entry=entry, seed=seed, paint=fn, plat=plat_style))
        return fn
    return deco

# --- plain: the default outdoor background, a bright open meadow
@scene('plain', 'building', 101,
       plat(('f0dca8', 'd8b880', 'b8945c'), ('9a7448', '5e4428'), 'fff0c8', '3e2c18', thick=5,
            fringe=('b8ec80', '6cb848', '3a7a2c'), specks=(('fff4d8', 'a8845a'), 14), tex=0.12))
def s_plain(img, rng):
    rows(img, 0, HZ, ['3a78d8', '68a4ea', 'a8d0f4', 'e4f0f0'])
    sun(img, 36, 9, 5, 'fffff0', 'fff0b0', 30, 0.45)
    for cx, cy, w, h in ((96, 12, 46, 10), (172, 8, 34, 8), (230, 16, 28, 6), (20, 22, 22, 5)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e6eef8', 'b8c8e4')
    hs = heights(5, 30, 20, 3, 5)
    ridge(img, hs, '9aaad8', '7484bc', 'a4b8dc', snow=('ffffff', 'd0dcf4'), snowline=19, seed=5, fog=('d8e8f0', 0.25))
    hills(img, 6, 40, 7, 4, 'c8ec88', '84c45c', '5aa444', lit='a8dc70')
    for x, b, r in ((20, 41, 5), (58, 39, 4), (140, 41, 6), (200, 40, 4), (236, 42, 3)):
        round_tree(img, x, b, r, ('a0dc68', '5ea844', '3c8034', '285a28'), ('6a4a2a', '4a321c'), seed=x)
    rows(img, HZ, H, ['94d064', '6cb84c', '4c9a3c', '3a8034'])
    for y in range(HZ, H):
        t = y - HZ
        pc = 100 + t * 1.15 + 9 * math.sin(t / 8.0)
        hw = 3 + t * 0.55
        for x in range(int(pc - hw - 2), int(pc + hw + 3)):
            d = abs(x + 0.5 - pc) / hw
            if d <= 1:
                img.set(x, y, grad(['f4e0b0', 'dcbc88', 'b8955e'], d * 0.8 + (y % 5 == 0) * 0.1))
            elif d < 1.25 and hn(x, y, 3) > 0.4:
                img.set(x, y, '5aa444')
    scatter(img, rng, 120, tuft(('b8ec80', '5aa444', '3a7a30')))
    scatter(img, rng, 18, flower('fffaf0', 'f8e060'))
    scatter(img, rng, 10, flower('f8a0c8', 'fffaf0'))
    scatter(img, rng, 8, pebble('f4e0b0', 'c8a878', '8a6a48'), period=256)

# --- grass: midday route with tall grass
@scene('grass', 'tall_grass', 102,
       plat(('b8ec80', '88cc58', '5ea840'), ('8a6a40', '553e24'), 'd8f8a0', '2e4a1c', thick=4,
            fringe=GRASS_FR, tex=0.15))
def s_grass(img, rng):
    rows(img, 0, HZ, ['3c88e0', '7cbcf0', 'c8ecf8'])
    for cx, cy, w, h in ((60, 9, 36, 8), (150, 14, 26, 6), (214, 8, 30, 7)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e8f0f8', 'bcd0ea')
    treeline(img, rng, 32, 3, 6, 9, ('8cc0a0', '6aa088', '548874', '44706a'), step=(7, 11), seed=1)
    treeline(img, rng, 40, 3, 7, 11, ('8ed060', '58a440', '3c8434', '24582a'), step=(9, 15), seed=2)
    rows(img, HZ, H, ['8cd060', '62b448', '45983c', '357c32'])
    scatter(img, rng, 220, blade(('b8ec80', '6cbc4c', '3a7a30'), 7))
    scatter(img, rng, 10, flower('fff8f0', 'f8e060'))

# --- long grass: golden afternoon, swaying reeds
@scene('long_grass', 'long_grass', 103,
       plat(('a8d870', '78b450', '508c3c'), ('7a5a38', '4a3420'), 'e0f4a0', '28381a', thick=4,
            fringe=('d0e888', '78b450', '3c6a2c'), tex=0.15))
def s_long_grass(img, rng):
    rows(img, 0, HZ, ['4a68c0', '9a90c8', 'f0b890', 'f8dca8'])
    sun(img, 206, 34, 7, 'fff8d8', 'f8c878', 40, 0.5)
    for cx, cy, w, h in ((70, 10, 44, 6), (150, 6, 30, 5)):
        cloud(img, rng, cx, cy, w, h, 'fff0d8', 'f0c8b0', 'b898b8')
    hs = heights(13, 38, 10, 2, 3)
    ridge(img, hs, '8a80b0', '766c9e', '8e86b0', fog=('f0c8a0', 0.2))
    treeline(img, rng, 43, 2, 5, 8, ('a0a860', '788a48', '5a7040', '445838'), step=(8, 14), seed=3)
    rows(img, HZ, H, ['b0c068', '86a84c', '5e8a3c', '466e30'])
    scatter(img, rng, 260, blade(('e8e098', '98b858', '4a7a34'), 12))

# --- sand: dunes by the sea
@scene('sand', 'sand', 104,
       plat(('fff0c0', 'f0d898', 'd8b878'), ('c8a068', '8a6a40'), 'fffae0', '6a4a28', thick=4,
            specks=(('ffffff', 'f8b0a0', 'c09868'), 16), tex=0.1))
def s_sand(img, rng):
    rows(img, 0, HZ, ['3480d8', '78b8ee', 'c8e8f8'])
    sun(img, 200, 8, 5, 'ffffff', 'fff8d0', 26, 0.4)
    for cx, cy, w, h in ((60, 12, 40, 7), (128, 7, 24, 5)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e8f4fc', 'b8d4ec')
    sea_band(img, 30, 40, ['2a78c8', '3c98d8'], 'e8f8ff', None)
    hs = heights(21, 44, 8, 2, 3)
    for x in range(W):
        for y in range(int(hs[x]), HZ):
            sl = hs[(x + 2) % W] - hs[(x - 2) % W]
            img.set(x, y, mix('f8e8b8' if sl < 0 else 'e0c890', 'e8d4a0', (y - hs[x]) / 8))
        if hs[x] < 42 and hn(x, 0, 7) > 0.7:
            for k in range(1, 4):
                img.set(x + (k // 2), hs[x] - k, '88a858')
    rows(img, HZ, H, ['f4e4b4', 'ecd49c', 'e0c488', 'd4b478'])
    scatter(img, rng, 70, dash('fff4d0', 'c8a870', 6))
    scatter(img, rng, 10, flower('f8c0b0', 'ffffff'))
    scatter(img, rng, 14, tuft(('a8c870', '78a050', '587838')))

# --- beach: tropical sunset with palms
@scene('beach', 'sand', 13,
       plat(('f8d8a8', 'e8b880', 'c89060'), ('a87048', '6a4428'), 'fff0d0', '4a2818', thick=4,
            specks=(('fff8e8', 'f8a090'), 14), tex=0.1))
def s_beach(img, rng):
    rows(img, 0, HZ, ['2c2060', '7a3880', 'e06878', 'f8a860', 'f8d088'])
    sun(img, 72, 36, 9, 'fff8d0', 'f8b060', 46, 0.55)
    for cx, cy, w, h in ((150, 10, 50, 5), (220, 16, 34, 4), (20, 8, 30, 4)):
        cloud(img, rng, cx, cy, w, h, 'f8b8a0', 'd8788a', '8a4a80')
    sea_band(img, 37, HZ, ['b05878', '5a3a78'], 'f8d088', 72)
    for px, h, lean in ((150, 30, 1), (190, 26, -1), (14, 32, 1)):
        for y in range(HZ - h, HZ):
            x = px + lean * (HZ - y) ** 2 // 90
            img.set(x, y, '2a1830'); img.set(x + 1, y, '3a2040')
        tx, ty = px + lean * h * h // 90, HZ - h
        for a in range(-4, 5):
            ang = a * 0.42 + (math.pi / 2 if a else 0)
            for k in range(13):
                xx = tx + int(k * math.cos(a * 0.38) * (1 if a >= 0 else -1))
                yy = ty - 3 + int(k * k * 0.045 * (1 + abs(a) * 0.3)) + (abs(a) - 2) * k // 10
                img.set(xx, yy, '2a1830'); img.set(xx, yy + 1, '2a1830')
    rows(img, HZ, H, ['c89078', 'e8b088', 'f0c490', 'e8b880'])
    for y in range(HZ, HZ + 10):
        for x in range(W):
            if abs(x - 72) < 4 + (y - HZ) * 1.5 and hn(x // 2, y, 8) > 0.55:
                img.set(x, y, 'f8d898')
    scatter(img, rng, 50, dash('f8d0a0', 'c08868', 5))
    scatter(img, rng, 8, flower('fff4f0', 'f8a090'))

# --- desert
@scene('desert', 'sand', 14,
       plat(('f0c890', 'd8a468', 'b88048'), ('9a6038', '5e3820'), 'f8e0b0', '3e2010', thick=5,
            cracks=('c08050', '7a4828', 6), tex=0.12))
def s_desert(img, rng):
    rows(img, 0, HZ, ['d87838', 'f0a858', 'f8d090', 'fff0c8'])
    sun(img, 190, 9, 6, 'ffffff', 'fff0b0', 36, 0.5)
    for mx, w, h in ((40, 30, 16), (120, 18, 12), (214, 40, 20)):
        for x in range(mx - w // 2 - 6, mx + w // 2 + 7):
            d = abs(x - mx) - w // 2
            top = HZ - 6 - h + max(0, d) * 2
            for y in range(int(top), HZ - 4):
                c = 'c86848' if x < mx - w // 4 else 'a04c38'
                if y == int(top):
                    c = 'e8906a'
                if (y - int(top)) % 5 == 4:
                    c = mix(c, '702c20', 0.4)
                img.set(x, y, mix(c, 'f8c898', 0.25))
    hs = heights(31, 44, 6, 3, 3)
    for x in range(W):
        for y in range(int(hs[x]), HZ):
            sl = hs[(x + 2) % W] - hs[(x - 2) % W]
            img.set(x, y, 'f8d498' if sl < 0 else 'e0b070')
    rows(img, HZ, H, ['f0c888', 'e8b874', 'dca864', 'cc9858'])
    for y in range(HZ, H):
        for x in range(W):
            v = math.sin(x / 9.0 + y * 0.9 + math.sin(x / 23.0) * 2)
            if v > 0.93:
                img.set(x, y, 'f8dca0')
            elif v < -0.96:
                img.set(x, y, 'b88850')
    scatter(img, rng, 10, pebble('e0b080', 'a87848', '6a4828'))

# --- water: open sea
@scene('water', 'water', 105,
       plat(('f0fcff', 'b0e0f8', '3c8cd0'), ('', ''), 'ffffff', '', kind='water'))
def s_water(img, rng):
    rows(img, 0, HZ, ['2c6ad0', '6aaaf0', 'b8e0f8', 'e0f4fc'])
    for cx, cy, w, h in ((40, 10, 40, 8), (120, 16, 30, 6), (200, 8, 44, 9)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e4f0fa', 'b4cce8')
    for x in range(150, 214):
        d = abs(x - 182) / 32
        top = 41 + d * d * 6
        for y in range(int(top), 45):
            img.set(x, y, '6aa070' if x < 182 else '508a60')
    for y in range(42, 45):
        img.set(198, y, '5a4030')
    sea_band(img, 45, HZ, ['3a90d8', '3a88d0'], 'ffffff')
    rows(img, HZ, H, ['4ca0e0', '3888d0', '2a70b8', '205aa0'])
    scatter(img, rng, 110, ripple('c8ecff', '78c0f0'))
    scatter(img, rng, 14, spark('ffffff'))

# --- pond
@scene('pond', 'pond_water', 106,
       plat(('e8f8f0', '98d0c0', '3a8870'), ('', ''), 'ffffff', '', kind='water'))
def s_pond(img, rng):
    rows(img, 0, HZ, ['68a0e0', 'a8d0f0', 'd8f0f0'])
    for cx, cy, w, h in ((90, 8, 40, 6), (200, 12, 26, 5)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e8f4f8', 'c0d8e8')
    treeline(img, rng, 30, 4, 8, 12, ('7cbc58', '4c9640', '347834', '205028'), step=(9, 15), seed=4)
    for x in range(W):
        if hn(x, 1, 9) > 0.55:
            h = 2 + int(hn(x, 2, 9) * 6)
            for k in range(h):
                img.set(x, HZ - 1 - k, '6a9a40' if k < h - 1 else 'a8c870')
    rows(img, HZ, H, ['2e6a48', '3a7a68', '4a8c88', '3c7c80'])
    for y in range(HZ, HZ + 12):
        for x in range(W):
            src = img.get(x, HZ - 1 - (y - HZ) * 2) if HZ - 1 - (y - HZ) * 2 >= 0 else None
            if src and hn(x // 3, y, 2) > 0.3:
                img.blend(x, y, src, 0.35)
    def lily(img, x, y, s):
        r = 2 + int(s * 4)
        for dy in range(-r // 2, r // 2 + 1):
            for dx in range(-r, r + 1):
                if dx * dx + dy * dy * 4 <= r * r and not (dx > 0 and abs(dy) < 1 and dx < r):
                    img.set(x + dx, y + dy, '58a040' if dy < 0 else '3c8434')
        if s > 0.5:
            img.set(x - 1, y - 1, 'f8c0d8'); img.set(x, y - 1, 'fff0f8')
    scatter(img, rng, 10, lily)
    scatter(img, rng, 60, ripple('a8e0d8', '68b0a8'))

# --- mountain
@scene('mountain', 'rock', 107,
       plat(('c8b8a0', 'a89880', '807060'), ('6a5a48', '403428'), 'e0d4c0', '28201a', thick=6,
            cracks=('d8ccb8', '5a4c3e', 4), tex=0.2, specks=(('e8dcc8', '6a5a4a'), 18), bands=3))
def s_mountain(img, rng):
    rows(img, 0, HZ, ['4a7cc8', '8ab8e8', 'd0e4f0'])
    for cx, cy, w, h in ((180, 8, 40, 6),):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e0ecf8', 'b0c4e0')
    hs = heights(41, 26, 22, 3, 5, 0.6)
    ridge(img, hs, 'b8b4c8', '8a88a8', 'a8a8c0', snow=('ffffff', 'c8d0e8'), snowline=14, seed=41, fog=('d0e4f0', 0.3))
    hs2 = heights(42, 38, 14, 4, 5, 0.6)
    ridge(img, hs2, 'b09a80', '806a58', '6a5a4a', seed=42, rim='d8c4a8')
    rows(img, HZ, H, ['a89478', '948066', '806c56', '6c5a48'])
    scatter(img, rng, 70, pebble('c8b498', '8a765e', '5a4a3a'))
    scatter(img, rng, 30, tuft(('a8b870', '7a8a50', '5a6838')))

# --- cave
@scene('cave', 'cave', 108,
       plat(('8a7c74', '6c605a', '4e4440'), ('4a3e3a', '2a2220'), 'a89a90', '181212', thick=6,
            tex=0.25, specks=(('a8e0f8', '5a4c48'), 10), bands=3))
def s_cave(img, rng):
    rows(img, 0, HZ, ['1a1620', '2c2632', '40363e', '4c4048'])
    for y in range(HZ):
        for x in range(W):
            v = hn(x // 4 % 64, y // 3, 51) * 0.6 + hn(x // 2 % 128, y // 2, 52) * 0.4
            if v > 0.72:
                img.blend(x, y, '6a5a60', 0.5)
            elif v < 0.22:
                img.blend(x, y, '100c14', 0.5)
    x = 3
    while x < W:
        h = rng.randrange(5, 16)
        w = rng.randrange(2, 5)
        for y in range(0, h):
            half = w * (1 - y / h)
            for xx in range(int(x - half), int(x + half) + 1):
                img.set(xx, y, '5a4c54' if xx < x else '3a3038')
        x += rng.randrange(9, 20)
    for cx, cy in ((48, 38), (176, 34), (232, 40)):
        glow(img, cx, cy, 16, '60c8f0', 0.35, 0, HZ)
        for k, (dx, h) in enumerate(((-3, 6), (0, 10), (3, 7), (5, 4))):
            for y in range(cy - h + 6, cy + 6):
                for xx in (cx + dx - 1, cx + dx):
                    img.set(xx, y, 'c8f4ff' if xx == cx + dx - 1 else '58b0e0')
    rows(img, HZ, H, ['4c4046', '5a4c4c', '4a3e3e', '3a302e'])
    scatter(img, rng, 60, pebble('7a6a64', '54484a', '2c2426'))
    scatter(img, rng, 6, spark('a8e8ff'))

# --- building: a warm wooden hall
@scene('building', 'building', 109,
       plat(('d86050', 'b84038', '902c28'), ('6a4a30', '3e2a18'), 'f8d070', '2a1a10', thick=3,
            rings=[('f0c050', 0.55, 0.62), ('f0c050', 0.12, 0.16)], shadow=0.3))
def s_building(img, rng):
    rows(img, 0, HZ, ['d8c8a8', 'e8dcc0'])
    for y in range(0, 30):
        for x in range(W):
            if x % 12 in (0, 1):
                img.set(x, y, 'cfbc98')
            if x % 12 == 6 and y % 6 == 3:
                img.set(x, y, 'c0a880')
    for wx in (64, 192):
        for y in range(4, 26):
            for x in range(wx - 18, wx + 18):
                edge = y in (4, 25) or x in (wx - 18, wx + 17) or x == wx or y == 14
                img.set(x, y, '8a6040' if edge else grad(['78b8f0', 'c8e8f8'], (y - 4) / 21))
        cloud(img, rng, wx - 6, 10, 14, 4, 'ffffff', 'e8f4fc', 'c8dcf0', y1=14)
        for x in range(wx - 20, wx + 20):
            img.set(x, 26, 'a87850'); img.set(x, 27, '6a4a30')
    img.p[30] = [C('6a4a30')] * W
    img.p[31] = [C('c89868')] * W
    for y in range(32, HZ):
        for x in range(W):
            c = grad(['b08058', '8a6040'], (y - 32) / 16)
            if x % 32 in (0, 31) or y in (33, 46):
                c = '6a4628'
            elif x % 32 == 1 or y == 34:
                c = mix(c, 'd8a878', 0.5)
            img.set(x, y, c)
    floor_wood(['c89868', 'b48258', '9c6c48', '8a5c3c'], '6a4228')(img, rng)
    floor_reflect(img, 'f8e8c8', HZ, 6, 0.25)

# --- underwater
@scene('underwater', 'underwater', 110,
       plat(('a8b8a0', '889a88', '647a70'), ('4a6060', '2a3a40'), 'c8d8c0', '182428', thick=5,
            fringe=('78d0a0', '3c9a78', '206050'), specks=(('f8a0b0', 'f8e0a0'), 10), tex=0.15))
def s_underwater(img, rng):
    rows(img, 0, HZ, ['48a8e0', '2a7cc8', '1a58a8', '154a90'])
    for rx0 in (20, 90, 150, 220):
        for y in range(0, HZ):
            for x in range(int(rx0 + y * 0.5), int(rx0 + y * 0.5 + 6 + y * 0.15)):
                img.blend(x, y, 'c8f0ff', 0.16 * (1 - y / HZ))
    x = 5
    while x < W:
        h = rng.randrange(14, 32)
        for y in range(HZ - h, HZ):
            xx = x + int(2 * math.sin((y + x) / 4.0))
            img.set(xx, y, '1e6a70'); img.set(xx + 1, y, '185860')
        x += rng.randrange(10, 22)
    for _ in range(26):
        bx, by = rng.randrange(W), rng.randrange(2, HZ - 4)
        r = rng.choice((1, 1, 2))
        if r == 1:
            img.set(bx, by, 'c8f0ff')
        else:
            for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1)):
                img.set(bx + dx, by + dy, 'a8e0f8')
            img.set(bx, by, '3a90d0')
    rows(img, HZ, H, ['5a7a88', '7a8c88', '988e78', 'a89a78'])
    scatter(img, rng, 50, dash('c0b890', '706850', 6))
    def coral(img, x, y, s):
        h = 2 + int(s * 6)
        for k in range(h):
            img.set(x, y - k, 'f07890'); img.set(x + (k // 2) * (1 if k % 2 else -1), y - k, 'f8a0b0')
    scatter(img, rng, 8, coral)

# --- forest
@scene('forest', 'tall_grass', 11,
       plat(('a8d870', '6eb04c', '4a8a38'), ('6a4a2c', '3e2a18'), 'd0f098', '22301a', thick=5,
            fringe=('a8e070', '58a040', '2c5a24'), specks=(('f8f0d0', 'e05040'), 8), tex=0.2))
def s_forest(img, rng):
    rows(img, 0, HZ, ['1e4a2c', '2e6a3c', '4a8a4c', '6aa060'])
    for y in range(HZ):
        for x in range(W):
            if hn(x // 3 % 86, y // 3, 61) > 0.8 and y < 20:
                img.blend(x, y, 'c8f0a0', 0.5)
    treeline(img, rng, 14, 4, 8, 12, ('5a9a58', '3e7a44', '2c5e38', '1e4430'), step=(8, 14), y1=26, seed=5)
    for tx in (12, 58, 104, 150, 196, 236):
        w = 5 + (tx * 7) % 4
        for y in range(10, HZ):
            for x in range(tx - w, tx + w + 1):
                d = x - tx
                c = '6a5038' if d < -w // 3 else ('4a3626' if d < w // 2 else '2e2018')
                if hn(x, y // 3, 62) > 0.85:
                    c = '7a6048'
                img.set(x, y, c)
        for y in range(HZ - 3, HZ):
            img.set(tx - w - 1, y, '4a3626'); img.set(tx + w + 1, y, '2e2018')
    treeline(img, rng, 4, 3, 7, 10, ('4a8a4a', '2e6a3a', '205030', '163a26'), step=(10, 16), y1=12, seed=6)
    for y in range(HZ):
        for x in range(W):
            if (x - y * 0.6) % 70 < 8 and y > 10:
                img.blend(x, y, 'f0f8c0', 0.12)
    rows(img, HZ, H, ['4a7a3a', '3e6c34', '345e2e', '2a5028'])
    scatter(img, rng, 90, tuft(('7ab050', '3e7a34', '24502a')))
    scatter(img, rng, 30, dash('8a6a38', '5a4424', 2))
    def shroom(img, x, y, s):
        img.set(x, y, 'f0e0c0'); img.set(x - 1, y - 1, 'e04040'); img.set(x, y - 1, 'f87060'); img.set(x + 1, y - 1, 'c03030')
    scatter(img, rng, 5, shroom)

# --- city: dusk skyline
@scene('city', 'building', 12,
       plat(('c8c8d0', 'a8a8b8', '8a8a9c'), ('6a6a80', '40405a'), 'e8e8f0', '202030', thick=5,
            rings=[('f8c848', 0.5, 0.58)], spokes=8, shadow=0.4))
def s_city(img, rng):
    rows(img, 0, HZ, ['1e2450', '4a3a78', 'b05878', 'f0906a', 'f8c080'])
    sun(img, 120, 40, 8, 'fff0c0', 'f8a060', 40, 0.4)
    for layer, (base, lo, cols, lit) in enumerate(((34, 14, ('7a5a8a', '6a4c7c', '5a4070'), 'f8b870'),
                                                    (40, 22, ('3a2c50', '2e2444', '221a38'), 'f8d070'))):
        x = rng.randrange(6)
        while x < W:
            w, h = rng.randrange(12, 26), rng.randrange(lo, base)
            top = HZ - (HZ - h)
            for y in range(h, HZ):
                for xx in range(x, x + w):
                    c = cols[0] if xx < x + 2 else (cols[2] if xx >= x + w - 2 else cols[1])
                    if layer == 1 and y > h + 2 and (xx - x) % 4 in (1, 2) and (y - h) % 4 in (1, 2) and xx < x + w - 2:
                        c = lit if hn(xx // 4, y // 4, layer) < 0.45 else cols[2]
                    img.set(xx, y, c)
            if hn(x, 0, 71) < 0.35:
                for y in range(h - 6, h):
                    img.set(x + w // 2, y, cols[2])
                img.set(x + w // 2, h - 7, 'f84040')
            x += w + rng.randrange(0, 3)
    rows(img, HZ, H, ['8a8aa0', '9a9ab0', 'a4a4b8', '9898ac'])
    persp(img, '6e6e88', 'b8b8cc', tile=16, alt_amt=0.25)
    floor_reflect(img, 'f8b070', HZ, 10, 0.35)

# --- ash
@scene('ash', 'sand', 15,
       plat(('d0d0cc', 'b0b0ac', '90908c'), ('6a6a68', '444442'), 'e8e8e4', '262624', thick=4,
            specks=(('f0f0ec', '707070'), 26), fringe=('b8c0a8', '8a9478', '5a6050'), tex=0.15))
def s_ash(img, rng):
    rows(img, 0, HZ, ['6a6870', '8e8a90', 'b8b2b0', 'cfc8c0'])
    for x in range(W):
        d = abs(x - 70)
        top = 10 + d * 0.6 if d > 8 else 14
        for y in range(int(top), HZ):
            img.set(x, y, mix('7a7072' if x < 70 else '625a5e', 'a8a0a0', (y - top) / 40))
    for k in range(40):
        cx = 70 + k * 1.6 + math.sin(k / 3.0) * 4
        cy = 12 - k * 0.3
        glow(img, cx, cy, 6 + k * 0.15, 'd8d0d0', 0.25, 0, HZ)
    treeline(img, rng, 42, 2, 5, 8, ('a8aca0', '8a8e84', '70746c', '5a5e58'), step=(8, 13), seed=7)
    for _ in range(70):
        img.set(rng.randrange(W), rng.randrange(HZ), rng.choice(('e8e4e0', 'f8f8f8', 'c8c4c0')))
    rows(img, HZ, H, ['c0bcb8', 'aeaaa6', '9c9894', '8a8682'])
    scatter(img, rng, 70, tuft(('c8ccb8', '9a9e8c', '6a6e60')))
    scatter(img, rng, 60, spark('e8e8e4'))

# --- snow
@scene('snow', 'building', 16,
       plat(('ffffff', 'e8f2fc', 'c0d4ec'), ('a0b8d8', '6a84b0'), 'ffffff', '384a70', thick=5,
            specks=(('ffffff', 'b8d0f0'), 20), tex=0.08))
def s_snow(img, rng):
    rows(img, 0, HZ, ['8aa4d0', 'b8cce4', 'e4ecf4'])
    hs = heights(81, 28, 14, 3, 4)
    ridge(img, hs, 'f0f4fc', 'c4d0e8', 'd8e2f2', fog=('e4ecf4', 0.25))
    pines(img, rng, 44, 14, 22, ('5a7e98', '3e6080', '2a4664'), step=(7, 12), snow='f0f6ff')
    rows(img, HZ, H, ['f4f8ff', 'e4eefa', 'd4e2f4', 'c4d6ee'])
    scatter(img, rng, 40, dash('ffffff', 'b8cce8', 6))
    scatter(img, rng, 30, spark('ffffff'))
    for _ in range(90):
        x, y = rng.randrange(W), rng.randrange(H)
        img.set(x, y, 'ffffff')
        if rng.random() < 0.3:
            img.set(x + 1, y, 'ffffff'); img.set(x, y + 1, 'ffffff'); img.set(x + 1, y + 1, 'ffffff')

# --- volcano
@scene('volcano', 'rock', 17,
       plat(('6a5050', '524040', '3a2c2e'), ('3a2a2a', '1e1416'), '8a6a62', '0c0808', thick=6,
            cracks=('f89040', 'fff080', 7), tex=0.18, glow=('f86020', 0.8), bands=3))
def s_volcano(img, rng):
    rows(img, 0, HZ, ['1a0a10', '4a1418', 'a03818', 'f08030'])
    for x in range(W):
        d = abs(x - 140)
        top = 6 + d * 0.55 if d > 10 else 11
        for y in range(int(top), HZ):
            c = '4a2a2c' if x < 140 else '30181c'
            img.set(x, y, mix(c, '1a0c10', (y - top) / 50))
        if d < 10:
            for y in range(int(top) - 1, int(top) + 1):
                img.set(x, y, 'fff080')
    for sx, ln in ((134, 26), (148, 22), (126, 14)):
        x, y = sx, 12
        for k in range(ln):
            img.set(x, y, 'f86020'); img.set(x + 1, y, 'fff080')
            y += 1
            x += 1 if sx > 140 else -1 if k % 2 else 0
    glow(img, 140, 8, 30, 'f87030', 0.45, 0, HZ)
    for k in range(30):
        cx = 140 + math.sin(k / 2.5) * (3 + k * 0.3) - k * 0.6
        glow(img, cx, 6 - k * 0.2, 4 + k * 0.25, '3a2a2a', 0.4, 0, HZ)
    for _ in range(60):
        img.set(rng.randrange(W), rng.randrange(HZ), rng.choice(('f8a040', 'fff080')))
    hs = heights(91, 42, 8, 4, 3)
    ridge(img, hs, '2a1a1e', '201418', '140c0e', rim='6a3a30')
    floor_lava(['3a2a2c', '342628', '2c2022', '241a1c'], 'f86020', 'fff080')(img, rng)
    floor_reflect(img, 'f87030', HZ, 10, 0.35)

# --- burial ground (Mt. Pyre)
@scene('burial_ground', 'building', 18,
       plat(('a8a8b8', '8a8a9c', '6a6a80'), ('505068', '30304a'), 'c8c8d8', '181828', thick=5,
            rings=[('c8a0f8', 0.45, 0.52)], glow=('a070f0', 0.7), tex=0.15))
def s_burial_ground(img, rng):
    rows(img, 0, HZ, ['10142c', '2a2a58', '5a5088', '8a7aa8'])
    stars(img, rng, 40, ('f8f0ff', 'b8b0d8'), 0, 26)
    moon(img, 196, 13, 8, 'f8f4e8', 'd8d0c0', 'c8c0f0')
    hs = heights(101, 30, 12, 3, 4)
    ridge(img, hs, '4a4470', '3a3660', '3c3864', fog=('8a7aa8', 0.15))
    for i in range(10):
        x = i * 26 + rng.randrange(-4, 4)
        w, h = rng.randrange(5, 9), rng.randrange(7, 13)
        y0 = HZ - h
        for yy in range(y0, HZ):
            for xx in range(x, x + w):
                if yy < y0 + 3 and (xx + 0.5 - x - w / 2) ** 2 + (yy - y0 - 3) ** 2 > (w / 2) ** 2:
                    continue
                img.set(xx, yy, '8a88a0' if xx < x + 2 else ('3e3c54' if xx == x + w - 1 else '6a6884'))
        if i % 3 == 1:
            for yy in range(y0 - 6, y0):
                img.set(x + w // 2, yy, '6a6884')
            for xx in range(x + w // 2 - 2, x + w // 2 + 3):
                img.set(xx, y0 - 4, '6a6884')
    for y in range(36, HZ):
        for x in range(W):
            img.blend(x, y, 'b0a8d0', 0.25 * (math.sin(x / 13.0 + y) * 0.5 + 0.5))
    for cx, cy in ((40, 24), (120, 30), (230, 22)):
        glow(img, cx, cy, 5, 'a8f0ff', 0.6, 0, HZ)
        img.set(cx, cy, 'ffffff')
    rows(img, HZ, H, ['4a5a58', '3e4e4c', '344240', '2a3634'])
    scatter(img, rng, 70, tuft(('6a7a70', '4a5a52', '2e3a36')))
    for y in range(HZ, HZ + 14):
        for x in range(W):
            img.blend(x, y, 'a098c0', 0.3 * (1 - (y - HZ) / 14) * (math.sin(x / 17.0 + y * 0.3) * 0.5 + 0.5))

# --- soaring: above the clouds
@scene('soaring', 'building', 19,
       plat(('ffffff', 'e0eefa', 'b0cce8'), ('', ''), 'ffffff', '', kind='cloud'))
def s_soaring(img, rng):
    rows(img, 0, HZ, ['1848b8', '3c80e0', '88c0f4', 'd0ecff'])
    sun(img, 56, 12, 6, 'ffffff', 'fff8d8', 40, 0.5)
    for cx, cy, w, h in ((150, 20, 50, 7), (220, 10, 30, 5)):
        cloud(img, rng, cx, cy, w, h, 'ffffff', 'e0eefa', 'b8d4f0')
    for x in range(W):
        top = 38 + 3 * math.sin(x / 9.0) + 2 * math.sin(x / 4.0 + 1)
        for y in range(int(top), HZ):
            img.set(x, y, 'ffffff' if y < top + 2 else 'e4f0fc')
    rows(img, HZ, H, ['e8f4fe', 'd0e4f8', 'b8d4f2', 'a8c8ee'])
    for y in range(HZ, H):
        for x in range(W):
            v = math.sin(x / (6.0 + (y - HZ) * 0.3) + y * 0.4) + math.sin(x / 15.0 - y * 0.2)
            if v > 1.2:
                img.set(x, y, 'ffffff')
            elif v < -1.4:
                img.set(x, y, 'a0bce8')

# --- puddle: rain
@scene('puddle', 'pond_water', 20,
       plat(('a89878', '8a7a5e', '6a5c46'), ('5a4a38', '382c20'), 'c8b898', '201810', thick=4,
            specks=(('a8c0e0', '5a4c38'), 14), tex=0.18))
def s_puddle(img, rng):
    rows(img, 0, HZ, ['4a5464', '6a7684', '98a4b0'])
    for cx, cy, w, h in ((40, 6, 60, 8), (150, 4, 70, 9), (240, 8, 40, 6)):
        cloud(img, rng, cx, cy, w, h, '8a96a4', '6a7684', '4e5866')
    treeline(img, rng, 34, 3, 7, 10, ('6a8a7a', '5a7a6c', '4a6a5e', '3c5a50'), step=(8, 13), seed=8)
    rows(img, HZ, H, ['7a6c56', '6c5e4a', '5e5240', '524636'])
    def puddle(img, x, y, s):
        w = 4 + int(s * 12)
        for dy in range(1 + int(s * 3)):
            for dx in range(-w + dy * 2, w - dy * 2):
                img.set(x + dx, y + dy, '98a8b8' if dy == 0 else '7a8a9c')
        img.set(x - w // 2, y, 'd0dce8')
    scatter(img, rng, 12, puddle, y0=HZ + 3)
    for _ in range(160):
        x, y = rng.randrange(W), rng.randrange(H)
        for k in range(4):
            img.blend(x - k // 2, y + k, 'd8e4f0', 0.55)

# --- marsh
@scene('marsh', 'pond_water', 21,
       plat(('98b880', '789a68', '5a7a50'), ('5a4a38', '382c20'), 'c0d8a8', '202818', thick=4,
            fringe=('b0c890', '6a8a58', '3c5a34'), specks=(('6a98a0', '4a6a48'), 14), tex=0.15))
def s_marsh(img, rng):
    rows(img, 0, HZ, ['7a98a8', 'a8c0c0', 'd0dcc8'])
    treeline(img, rng, 32, 3, 6, 9, ('8aa888', '74947a', '64846c', '56745e'), step=(9, 15), seed=9)
    for x in range(0, W, 3):
        if hn(x, 3, 1) > 0.5:
            h = 6 + int(hn(x, 4, 1) * 12)
            for k in range(h):
                img.set(x, HZ - 1 - k, '7a8a48' if k < h - 2 else 'a08a58')
    for y in range(26, HZ):
        for x in range(W):
            img.blend(x, y, 'e0e8d8', 0.25 * (math.sin(x / 19.0 + y * 0.2) * 0.5 + 0.5))
    rows(img, HZ, H, ['6a8a5a', '5a7a4c', '4c6a40', '405c36'])
    def pool(img, x, y, s):
        w = 3 + int(s * 10)
        for dx in range(-w, w):
            img.set(x + dx, y, '7aa8b0'); img.set(x + dx // 1, y + 1, '5a8890')
    scatter(img, rng, 14, pool)
    scatter(img, rng, 70, blade(('b8c880', '6a8a50', '3c5a30'), 6))

# --- swamp: night
@scene('swamp', 'pond_water', 22,
       plat(('5a6a48', '48583a', '38482e'), ('34402a', '1c2418'), '78886a', '0c140c', thick=4,
            fringe=('6a8a58', '485a3a', '28341e'), specks=(('c8f070', '2a3820'), 6), tex=0.18))
def s_swamp(img, rng):
    rows(img, 0, HZ, ['0a1418', '162a2c', '284440', '3a5a50'])
    stars(img, rng, 20, ('c8e0d0', '80a0a0'), 0, 20, 2)
    moon(img, 60, 10, 6, 'e8f0d8', 'c8d0b8', '90b0a0', phase=3)
    x = 8
    while x < W:
        h = rng.randrange(20, 38)
        for y in range(HZ - h, HZ):
            img.set(x, y, '1a2420'); img.set(x + 1, y, '141c18')
        for b in range(4):
            by = HZ - h + 3 + b * 5
            d = 1 if b % 2 else -1
            for k in range(7):
                img.set(x + d * k, by - k // 3, '1a2420')
                if k > 3 and hn(x, b * 9 + k, 3) > 0.4:
                    for m in range(1, 5):
                        img.set(x + d * k, by - k // 3 + m, '2c4434')
        x += rng.randrange(22, 34)
    for _ in range(18):
        cx, cy = rng.randrange(W), rng.randrange(14, HZ)
        glow(img, cx, cy, 3, 'd8f880', 0.6, 0, HZ)
        img.set(cx, cy, 'f0ffb0')
    rows(img, HZ, H, ['263a32', '22342c', '1c2c26', '182420'])
    scatter(img, rng, 40, ripple('3a5848', '2a4038'))
    for _ in range(10):
        cx, cy = rng.randrange(W), rng.randrange(HZ + 2, H)
        glow(img, cx, cy, 3, 'd8f880', 0.5, HZ, H)
        img.set(cx, cy, 'f0ffb0')

# --- ice cave
@scene('ice', 'cave', 23,
       plat(('f0faff', 'c0e4f8', '88c0e8'), ('6aa0d8', '3a70b0'), 'ffffff', '1c3a70', thick=6,
            specks=(('ffffff', 'a0d8f8'), 16), tex=0.1, bands=3))
def s_ice(img, rng):
    rows(img, 0, HZ, ['0e2244', '1e4a80', '3a78b0', '68a8d8'])
    for y in range(HZ):
        for x in range(W):
            if (x + y * 2) % 37 < 2 and hn(x // 8, y // 8, 2) > 0.5:
                img.blend(x, y, 'a8e0ff', 0.35)
    x = 2
    while x < W:
        h = rng.randrange(6, 20)
        w = rng.randrange(2, 4)
        for y in range(0, h):
            half = w * (1 - y / h)
            for xx in range(int(x - half), int(x + half) + 1):
                img.set(xx, y, 'd8f4ff' if xx <= x else '88c4f0')
        x += rng.randrange(6, 12)
    x = 6
    while x < W:
        h = rng.randrange(10, 28)
        w = rng.randrange(3, 7)
        for y in range(HZ - h, HZ):
            half = w * min(1, (y - HZ + h + 2) / 5)
            for xx in range(int(x - half), int(x + half) + 1):
                img.set(xx, y, 'e8f8ff' if xx < x - 1 else ('a8dcf8' if xx <= x + 1 else '68a8e0'))
        x += rng.randrange(14, 26)
    rows(img, HZ, H, ['a8d8f4', 'c0e4f8', 'b0dcf4', '98ccee'])
    persp(img, '88bce4', 'ffffff', tile=24, k=5, alt_amt=0.2)
    scatter(img, rng, 26, dash('ffffff', None, 6))
    scatter(img, rng, 12, spark('ffffff'))

# --- Sky Pillar
@scene('sky_pillar', 'building', 24,
       plat(('a8b8a0', '8a9c88', '6a7e6c'), ('586a5a', '34443a'), 'c8d8c0', '18221c', thick=6,
            rings=[('50c890', 0.45, 0.52)], glow=('50e0a0', 0.68), spokes=12, tex=0.18, bands=3))
def s_sky_pillar(img, rng):
    rows(img, 0, HZ, ['142848', '28507a', '5a8aa8', '98c0c8'])
    for cx, cy, w, h in ((40, 30, 60, 6), (160, 34, 70, 5), (230, 24, 40, 5)):
        cloud(img, rng, cx, cy, w, h, 'd8ecf0', 'a8c8d8', '6a90a8')
    stars(img, rng, 20, ('ffffff', 'a8c8e8'), 0, 14, 2)
    for px, h, broken in ((24, 40, 0), (88, 32, 1), (168, 40, 0), (232, 28, 1)):
        top = HZ - h
        for y in range(top, HZ):
            for x in range(px - 6, px + 7):
                d = x - px
                if broken and y < top + 4 and hn(x, 0, px) * 4 > y - top:
                    continue
                c = '9ab0a0' if d < -2 else ('7a9484' if d < 3 else '58705e')
                if (y - top) % 9 == 0:
                    c = '4a5e50'
                if hn(x // 2, y // 2, px) > 0.82:
                    c = '5a8a50'
                img.set(x, y, c)
        if not broken:
            for x in range(px - 9, px + 10):
                img.set(x, top, 'b8ccb8'); img.set(x, top + 1, '7a9484'); img.set(x, top + 2, '4a5e50')
    rows(img, HZ, H, ['8a9c88', '7a8c78', '6a7c6a', '5c6e5e'])
    persp(img, '4a5a4c', '9aac98', tile=20, k=6, alt_amt=0.2)
    for y in range(HZ, H):
        for x in range(W):
            if hn(x // 3 % 86, y // 2, 81) > 0.88:
                img.blend(x, y, '5a9a50', 0.6)

# --- Distortion World
@scene('distortion_world', 'building', 25,
       plat(('5a4a70', '463a5c', '322840'), ('2a2038', '140e1e'), '8a78a8', '06040a', thick=7,
            rings=[('70f0a0', 0.45, 0.5)], glow=('50f090', 0.6), tex=0.2, bands=2))
def s_distortion_world(img, rng):
    rows(img, 0, HZ, ['06040c', '1a0e2c', '3a1e50', '5a3070'])
    for y in range(HZ):
        for x in range(W):
            a = math.atan2(y - 20, (x - 128) * 0.5)
            r = math.hypot((x - 128) * 0.5, y - 20)
            v = math.sin(a * 3 + r * 0.25)
            if v > 0.85 and r < 60:
                img.blend(x, y, '8050b0', 0.5 * (1 - r / 60))
    glow(img, 128, 20, 18, '70f0a0', 0.35, 0, HZ)
    for cx, cy, r, inv in ((30, 14, 9, 0), (84, 34, 6, 1), (196, 10, 8, 1), (232, 34, 5, 0)):
        for yy in range(cy - r, cy + r + 1):
            for xx in range(cx - r, cx + r + 1):
                dx = abs(xx - cx)
                ty = (yy - cy) * (-1 if inv else 1)
                if ty < 0 and -ty * 2 > r - dx:
                    continue
                if ty >= 0 and dx > r - ty * 0.6:
                    continue
                c = '7a6a98' if ty < 0 else ('4a3c64' if dx < r * 0.4 else '2e2444')
                if ty < 0 and ty > -2:
                    c = '6a9a70'
                img.set(xx, yy, c)
    rows(img, HZ, H, ['2a2040', '342850', '2c2244', '221a36'])
    persp(img, '50c890', None, tile=24, k=5)
    for y in range(HZ, H):
        for x in range(W):
            if img.get(x, y) == C('50c890') and hn(x, y, 91) > 0.5:
                img.set(x, y, '3a2c54')

# --- space
@scene('space', 'building', 26,
       plat(('b8b8c0', '989aa2', '78787f'), ('5a5a62', '34343a'), 'd8d8e0', '18181c', thick=5,
            specks=(('e0e0e8', '50505a'), 24), tex=0.22))
def s_space(img, rng):
    rows(img, 0, HZ, ['02020a', '0a0c24', '141a3c'])
    for y in range(HZ):
        for x in range(W):
            v = math.sin(x / 30.0 + y / 12.0) + hn(x // 4 % 64, y // 4, 99) * 0.8
            if v > 1.2:
                img.blend(x, y, '6a3a98', 0.35)
            elif v > 0.9:
                img.blend(x, y, '2a4a98', 0.3)
    stars(img, rng, 110, ('ffffff', 'b8c8f8', '6878a8'), 0, HZ, 8)
    cx, cy, r = 190, 22, 14
    for y in range(cy - r - 2, cy + r + 3):
        for x in range(cx - r - 3, cx + r + 4):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - cy)
            if d <= r:
                l = ((x - cx + 6) ** 2 + (y - cy + 6) ** 2) / (r * r)
                band = math.sin((y - cy) * 0.6 + (x - cx) * 0.1)
                c = grad(['f8d8a0', 'd89a68', '8a5040', '3a2030'], l * 0.55 + band * 0.08)
                img.set(x, y, c)
            if abs(((x - cx) / (r * 1.9)) ** 2 + ((y - cy) / (r * 0.38)) ** 2 - 1) < 0.12 and not (d < r and y < cy):
                img.set(x, y, 'e8d0b0')
    rows(img, HZ, H, ['a8a8b0', '9a9aa2', '8a8a94', '7a7a86'])
    def crater(img, x, y, s):
        w = 3 + int(s * 9)
        hgt = 1 + int(s * 3)
        for dy in range(-hgt, hgt + 1):
            for dx in range(-w, w + 1):
                if (dx / w) ** 2 + (dy / hgt) ** 2 <= 1:
                    img.set(x + dx, y + dy, '6a6a76' if dy < 0 else 'b8b8c4')
        for dx in range(-w + 1, w):
            img.set(x + dx, y - hgt, '5a5a64')
    scatter(img, rng, 10, crater, y0=HZ + 3)
    scatter(img, rng, 50, dash('c0c0c8', '6a6a74', 1))

# --- Ultra Space
@scene('ultra_space', 'building', 27,
       plat(('fff4fc', 'f4d8f0', 'd8b0e0'), ('b890c8', '8060a0'), 'ffffff', '503070', thick=6,
            rings=[('70e8f8', 0.45, 0.52)], glow=('a0f8ff', 0.7), specks=(('ffffff', 'f8a8e0'), 12), bands=3))
def s_ultra_space(img, rng):
    rows(img, 0, HZ, ['f0a8d8', 'f8c8e0', 'd0e8f8', 'fff4d0'])
    for y in range(HZ):
        for x in range(W):
            v = math.sin(x / 18.0 + math.sin(y / 7.0) * 1.5) * 0.5 + 0.5
            if 6 < y < 26:
                img.blend(x, y, grad(['a8f0ff', 'f8f0a0', 'f8a8f0'], (x % 128) / 127), 0.35 * v)
    x = 4
    while x < W:
        h = rng.randrange(8, 26)
        w = rng.randrange(3, 7)
        for y in range(HZ - h, HZ):
            half = w * (y - HZ + h) / h
            for xx in range(int(x - half), int(x + half) + 1):
                img.set(xx, y, 'ffffff' if xx < x - 1 else ('d8b8f0' if xx <= x + 1 else 'a888d8'))
        x += rng.randrange(12, 22)
    rows(img, HZ, H, ['f8e8f8', 'f0d8f0', 'e8c8ec', 'dcb8e4'])
    persp(img, 'c8a0e0', 'ffffff', tile=20, alt_amt=0.25)
    scatter(img, rng, 20, spark('ffffff'))

# --- raids and totems: every arena is a place of its own. The boss stands at x = 176, its health box
# covers the top left, so the eye-catchers stand around x = 112-240.
def beam(img, cx, col, core, w0=10, w1=20, a=0.6, y0=0, y1=HZ):
    """a pillar of light behind the boss"""
    for y in range(y0, y1):
        w = w0 + (w1 - w0) * (y - y0) / max(1, y1 - y0)
        for x in range(int(cx - w), int(cx + w) + 1):
            img.blend(x, y, col, a * max(0.0, 1 - abs(x - cx) / w) ** 1.3)
        for x in range(int(cx - w * 0.16), int(cx + w * 0.16) + 1):
            img.blend(x, y, core, 0.8)

def bolt(img, rng, x, y0, y1, col, core, forks=2):
    y = y0
    while y < y1:
        n = rng.randrange(3, 7)
        dx = rng.choice((-1, 1))
        for k in range(n):
            if y >= y1:
                break
            x += dx if k % 2 else 0
            img.set(x - 1, y, col); img.set(x, y, core); img.set(x + 1, y, col)
            y += 1
        if forks and rng.random() < 0.4:
            fx, fy, d = x, y, -dx
            for k in range(rng.randrange(5, 11)):
                fx += d; fy += 1 if k % 2 else 0
                if fy < y1:
                    img.set(fx, fy, col)
            forks -= 1

def crystal(img, x, yb, h, w, lean, cols):
    """a crystal with four faces; cols = lit, mid, dark, edge"""
    lit, mid, dk, ed = cols
    for y in range(int(yb - h), int(yb)):
        t = (y - (yb - h)) / h
        half = w * min(1.0, t * 3.2 + 0.12)
        cx = x + lean * (1 - t) * h
        for xx in range(int(cx - half), int(cx + half) + 1):
            u = (xx - cx) / max(1, half)
            c = ed if abs(u) > 0.93 else (lit if u < -0.35 else (mid if u < 0.25 else dk))
            if t * 3.2 < 0.88 and u > -0.1 and u < 0.3:
                c = lit
            img.set(xx, y, c)

def column(img, x, y0, y1, cols, w=4, cap=True, broken=False):
    lit, mid, dk, ed = cols
    for y in range(y0, y1):
        for dx in range(-w, w + 1):
            if broken and y < y0 + 4 and hn(x + dx, y0, 7) > 0.35 + (y - y0) * 0.2:
                continue
            c = lit if dx < -w * 0.4 else (mid if dx < w * 0.45 else dk)
            if (dx + w) % 3 == 2:
                c = mix(c, dk, 0.5)
            if abs(dx) == w:
                c = ed
            img.set(x + dx, y, c)
    for dx in range(-w - 2, w + 3):
        if cap and not broken:
            img.set(x + dx, y0 - 2, lit); img.set(x + dx, y0 - 1, mid); img.set(x + dx, y0, ed)
        img.set(x + dx, y1 - 2, lit); img.set(x + dx, y1 - 1, dk)

def idol(img, x, yb, cols, eye, core, kind='owl', s=1.0):
    """a stone idol, about 26 x 40: cols = lit, mid, dark, edge"""
    lit, mid, dk, ed = cols
    def shade(u):
        return lit if u < -0.4 else (mid if u < 0.35 else dk)
    def block(x0, x1, y0, y1, bev=0):
        for y in range(y0, y1):
            cut = max(0, bev - (y - y0))
            for xx in range(x0 + cut, x1 + 1 - cut):
                u = (xx - (x0 + x1) / 2) / max(1, (x1 - x0) / 2)
                edge = xx in (x0 + cut, x1 - cut) or y in (y0, y1 - 1)
                img.set(xx, y, ed if edge else shade(u))
    block(x - 13, x + 13, yb - 6, yb)                      # foot
    block(x - 10, x + 10, yb - 20, yb - 5, 2)              # body
    block(x - 12, x + 12, yb - 36, yb - 18, 4)             # head
    for k in range(3):                                     # belly marks
        for dx in range(-6 + k * 2, 7 - k * 2):
            img.set(x + dx, yb - 16 + k * 4, dk); img.set(x + dx, yb - 15 + k * 4, lit)
    ey = yb - 29
    if kind == 'owl':
        for sx in (-1, 1):
            for y in range(-3, 4):
                for dx in range(-3, 4):
                    d = math.hypot(dx, y)
                    if d <= 3.6:
                        img.set(x + sx * 5 + dx, ey + y, core if d < 1.5 else (eye if d < 2.7 else ed))
            for k in range(6):                              # ears
                for j in range(3 - k // 2):
                    img.set(x + sx * (9 + k // 2 - j), yb - 36 - k, ed if j == 0 else lit)
        for k in range(4):
            for dx in range(-(3 - k) // 2, (3 - k) // 2 + 1):
                img.set(x + dx, ey + 4 + k, lit if k < 2 else dk)
    else:                                                   # beast: slanted eyes, fangs, horns
        for sx in (-1, 1):
            for k in range(6):
                for j in range(3):
                    img.set(x + sx * (3 + k), ey + 1 - k // 2 + j, core if j == 1 and 0 < k < 5 else eye)
                img.set(x + sx * (2 + k), ey - 2 - k // 2, ed)
            for k in range(9):                              # horns
                for j in range(max(1, 4 - k // 2)):
                    img.set(x + sx * (9 + k // 2 + (k * k) // 26) - sx * j, yb - 35 - k, ed if j == 0 else (lit if sx < 0 else mid))
        for dx in range(-7, 8):
            img.set(x + dx, ey + 6, ed); img.set(x + dx, ey + 7, ed)
            if dx % 3 == 0:
                img.set(x + dx, ey + 7, core); img.set(x + dx, ey + 8, lit)
        img.set(x - 1, ey + 3, ed); img.set(x + 1, ey + 3, ed)

def runes(img, y, col, seed=0, step=13):
    for x in range(3, W, step):
        for dy in range(4):
            for dx in range(4):
                if hn(x + dx, dy, seed) > 0.45:
                    img.set(x + dx, y + dy, col)

def totem_pole(img, x, y1, faces, cols, eye, w=6, fh=13):
    """faces from the ground up; cols = dark, mid, lit, edge"""
    dk, md, lt, ed = cols
    for f in range(faces):
        yb = y1 - f * fh
        for y in range(yb - fh, yb):
            k = y - (yb - fh)
            half = w - (1 if k in (0, fh - 1) else 0)
            for xx in range(x - half, x + half + 1):
                u = (xx - x) / half
                c = lt if u < -0.45 else (md if u < 0.4 else dk)
                if k in (0, fh - 1) or abs(xx - x) == half:
                    c = ed
                img.set(xx, y, c)
        t = yb - fh
        for s in (-1, 1):
            for k in range(3):                      # brow, eye
                img.set(x + s * (1 + k), t + 4 - k // 2, ed)
                img.set(x + s * (2 + k // 2), t + 5, eye)
            img.set(x + s * 2, t + 6, eye)
        for k in range(3):
            img.set(x, t + 5 + k, lt)
        img.set(x - 1, t + 7, md); img.set(x + 1, t + 7, ed)
        for k in range(-3, 4):
            img.set(x + k, t + 10, ed if k % 2 else lt)
            img.set(x + k, t + 9, ed)
        if f % 2:                                    # wings on every second face
            for s in (-1, 1):
                for k in range(1, 9):
                    for j in range(max(1, 5 - k // 2)):
                        img.set(x + s * (w + k), t + 3 - k // 3 + j, lt if j == 0 else (md if j < 3 else ed))
    t = y1 - faces * fh
    for s in (-1, 1):
        for k in range(6):
            img.set(x + s * (w - 3 + k // 2), t - k, lt if s < 0 else md)
            img.set(x + s * (w - 2 + k // 2), t - k, ed)

def brazier(img, x, y, flame, core, stone=('5a5060', '2a2430')):
    glow(img, x, y - 5, 15, flame, 0.45)
    for k in range(8):
        half = max(0, int(2.6 - k * 0.33 + (0.7 if k % 3 == 1 else 0)))
        for dx in range(-half, half + 1):
            img.set(x + dx + (1 if k > 5 else 0), y - 2 - k, core if abs(dx) < half and k < 5 else flame)
    for dx in range(-4, 5):
        img.set(x + dx, y - 1, stone[0]); img.set(x + dx, y, stone[1] if dx > 0 else stone[0])
    for k in range(1, 6):
        img.set(x - 1, y + k, stone[0]); img.set(x, y + k, stone[0]); img.set(x + 1, y + k, stone[1])

# a den: a hole in the roof, crystals, and energy that shoots up from the ground
@scene('raid', 'cave', 28,
       plat(('7a5c74', '5c4460', '422f48'), ('3a2840', '180e1e'), 'b088a8', '0a0610', thick=7,
            rings=[('ff70c8', 0.45, 0.52), ('ff70c8', 0.86, 0.9)], glow=('ff50c0', 0.7), cracks=('ff70c8', 'ffd0f0', 4), bands=3))
def s_raid(img, rng):
    rows(img, 0, HZ, ['1a0c26', '341640', '5c2458', '84306c'])
    glow(img, 176, 0, 46, 'ffd8f8', 0.6)
    beam(img, 176, 'ff60c0', 'ffe8fc', 16, 24, 0.75)
    back = heights(113, 34, 14, 6, 4)
    ridge(img, back, '4c2850', '3a1c40', '281030', rim='9c4c84')
    top = heights(114, 17, 12, 7, 4)                  # the roof with its hole
    for x in range(W):
        hole = max(0.0, 1 - abs(x - 176) / 30.0)
        lim = (26 - top[x]) * (1 - hole * 1.15) + 3 * hn(x // 3, 1, 5)
        for y in range(int(max(0, lim))):
            img.set(x, y, '6c3c60' if y >= lim - 1.5 else ('2a1630' if hn(x // 4, y // 3, 8) > 0.6 else '1e0e24'))
    for x, h, w, ln in ((120, 26, 5, -0.12), (131, 17, 4, 0.18), (111, 14, 3, -0.3), (229, 30, 5, 0.14), (218, 16, 4, -0.2), (241, 18, 4, 0.3), (20, 24, 5, -0.1), (60, 18, 4, 0.15)):
        crystal(img, x, HZ, h, w, ln, ('ffc8f0', 'e068b8', '903880', '481848'))
    for _ in range(34):
        img.set(rng.randrange(118, 236), rng.randrange(HZ), rng.choice(('ff90d8', 'ffe0f8')))
    floor_lava(['4a3048', '40293f', '342034', '281828'], 'ff60c0', 'ffd0f0')(img, rng)
    floor_reflect(img, 'ff60c0', HZ, 12, 0.4)

# Mega raids: a sanctuary with a giant Mega Stone
@scene('raid_mega', 'cave', 281,
       plat(('d8d0e8', 'b0a4cc', '8878ac'), ('5c4c84', '241a40'), 'f8f4ff', '100a20', thick=7,
            rings=[('ff70a8', 0.40, 0.46), ('60d8ff', 0.62, 0.67), ('ffd860', 0.86, 0.91)], glow=('c080ff', 0.45), bands=3))
def s_raid_mega(img, rng):
    rows(img, 0, HZ, ['100a2c', '281a58', '4c2c88', '8848b0'])
    stars(img, rng, 40, ('c8b8ff', '8070c0', 'ffffff'))
    cx, cy, r = 176, 21, 22                            # the stone: a sphere with a double helix
    glow(img, cx, cy, 46, 'c070ff', 0.75, 0, HZ)
    for y in range(int(cy - r), min(HZ, int(cy + r) + 1)):
        for x in range(cx - r, cx + r + 1):
            d = math.hypot(x + 0.5 - cx, y + 0.5 - cy) / r
            if d > 1:
                continue
            u, v = (x - cx) / r, (y - cy) / r
            wave = 0.42 * math.sin(v * 3.6 + 0.4)
            c = mix('f8f0ff', '7c50c8', min(1, d * d * 0.75 + max(0, u + v) * 0.3))
            if abs(u - wave) < 0.15:
                c = 'ff6098'
            elif abs(u + wave) < 0.15:
                c = '40c0f8'
            if d > 0.93:
                c = '482890'
            if math.hypot(u + 0.42, v + 0.45) < 0.17:
                c = 'ffffff'
            img.set(x, y, c)
    st = ('b8a8dc', '8470b4', '503c84', '1c1238')
    for x, y0 in ((118, 8), (138, 18), (214, 18), (234, 8), (16, 8), (58, 18)):
        column(img, x, y0, HZ, st, 5 if y0 == 8 else 4)
    for x in range(W):                                  # steps
        for k in range(3):
            if abs(x - 176) < 34 + k * 9:
                img.set(x, HZ - 6 + k * 2, 'dcd0f4'); img.set(x, HZ - 5 + k * 2, '6c5898')
    floor_tiles(['7c68a8', '6c5898', '584684', '44346c'], '34265c', '9c88c8')(img, rng)
    floor_reflect(img, 'c080ff', HZ, 14, 0.4)

# Tera raids: a cave of crystal, light in every colour
@scene('raid_tera', 'cave', 282,
       plat(('d0f4f8', '98d0e8', '6898cc'), ('4468a8', '182858'), 'ffffff', '0c1430', thick=7,
            rings=[('fff0a0', 0.42, 0.47), ('ffa0e0', 0.86, 0.91)], glow=('80f0ff', 0.5), spokes=6, bands=3))
def s_raid_tera(img, rng):
    rows(img, 0, HZ, ['142058', '2454a0', '50a0d8', 'b0f0f8'])
    for k in range(15):                                 # rays in rainbow colours
        a0 = math.pi * (k + 0.5) / 15
        col = ('ff90c0', 'ffe080', '90ffb0', '80e0ff', 'c0a0ff')[k % 5]
        for rr in range(8, 130):
            for j in range(-rr // 22, rr // 22 + 1):
                x, y = 176 + math.cos(a0) * rr + j, 40 - math.sin(a0) * rr
                if 0 <= y < HZ:
                    img.blend(x, y, col, 0.33 * (1 - rr / 150))
    glow(img, 176, 34, 40, 'ffffff', 0.8, 0, HZ)
    pal = [('f0ffff', '98e0f8', '4890d0', '204888'), ('ffe8f8', 'f0a0e0', 'a858b8', '502870'), ('fffce0', 'f0d878', 'c09040', '604820')]
    for i, (x, h, w, ln) in enumerate(((108, 24, 5, -0.2), (118, 40, 7, -0.08), (133, 25, 5, 0.12), (144, 13, 3, 0.25), (246, 26, 5, 0.22), (233, 42, 7, 0.08), (219, 24, 5, -0.14), (208, 12, 3, -0.3),
                                         (10, 34, 6, -0.1), (30, 22, 5, 0.16), (70, 26, 5, -0.1))):
        crystal(img, x, HZ, h, w, ln, pal[i % 3 if i % 4 else 0])
    for x in range(6, W, 22):                           # crystals hang from the roof
        h = 5 + (x * 7) % 9
        for y in range(h):
            for dx in range(-(h - y) // 3, (h - y) // 3 + 1):
                img.set(x + dx, y, 'c8f8ff' if dx < 0 else '5890d0')
    for _ in range(9):
        x, y = rng.randrange(116, 238), rng.randrange(4, 40)
        for d in (-1, 1):
            img.set(x + d, y, 'ffffff'); img.set(x, y + d, 'ffffff')
        img.set(x, y, 'ffffff')
    rows(img, HZ, H, ['88c8e8', '70a8d8', '5888c0', '4468a0'])
    persp(img, '3c60a0', 'd8ffff', tile=22, alt_amt=0.3)
    scatter(img, rng, 22, spark('f0ffff')); scatter(img, rng, 8, spark('ffc0f0'))

# Dynamax raids: a stadium under a red vortex
@scene('raid_dynamax', 'building', 283,
       plat(('f8e8f0', 'd8a8c0', 'a86488'), ('782850', '2c0c24'), 'ffffff', '18060f', thick=7,
            rings=[('e02060', 0.40, 0.47), ('e02060', 0.84, 0.91)], center=('ff4880', 0.05), glow=('ff3070', 0.35), bands=3))
def s_raid_dynamax(img, rng):
    rows(img, 0, HZ, ['180818', '4c1038', '901848', 'd83860'])
    for y in range(HZ):                                 # the vortex of energy clouds
        for x in range(W):
            dx, dy = x - 176, (y - 6) * 3.0
            d = math.hypot(dx, dy)
            v = math.sin(math.atan2(dy, dx) * 2 + d * 0.13)
            if v > 0.25:
                img.blend(x, y, 'ff5088' if v > 0.75 else 'b02058', 0.62 * max(0, 1 - d / 150))
            elif v < -0.6:
                img.blend(x, y, '200818', 0.45 * max(0, 1 - d / 150))
    glow(img, 176, 6, 34, 'ffd8e8', 0.9, 0, HZ)
    for x in range(W):                                  # the stands: two tiers and floodlights
        roof = 27 + int(3 * math.cos((x - 176) / W * TAU))
        for y in range(roof, HZ):
            t = y - roof
            if t < 2:
                c = 'f0d8e4' if t == 0 else '8c5878'
            elif t in (9, 10):
                c = 'e02860' if (x // 16) % 2 else 'f8f0f4'
            elif t > 16:
                c = '3c1430'
            else:
                v = hn(x // 2, y // 2, 31)
                c = rng.choice(('f8d0b0', 'ff7098', 'ffe080', 'ffffff')) if v > 0.72 and (y - roof) % 2 else ('5c2448' if (y // 2) % 2 else '481a3a')
            img.set(x, y, c)
    for x in (122, 230, 22, 74):
        for y in range(8, 30):
            img.set(x, y, '604058'); img.set(x + 1, y, '301828')
        for y in range(4, 10):
            for dx in range(-6, 8):
                img.set(x + dx, y, '301828' if y in (4, 9) or dx in (-6, 7) else ('ffffff' if (dx + 6) % 3 else 'f8c0d8'))
        glow(img, x, 7, 16, 'ffe8f0', 0.55, 0, HZ)
    rows(img, HZ, H, ['a84068', '94345c', '7c2850', '601c40'])
    floor_stripes(['a84068', '94345c', '7c2850', '601c40'], 'c05c80')(img, rng)
    court(img, 'f8d8e4')

# primal raids: the cave where land and sea meet, magma on one side, water on the other
@scene('raid_primal', 'cave', 284,
       plat(('a89078', '7c6858', '584840'), ('4c3830', '1c100c'), 'e0c8a0', '100806', thick=8,
            rings=[('ff8030', 0.43, 0.49), ('40b0ff', 0.85, 0.91)], cracks=('ff7828', 'fff0a0', 5), bands=3))
def s_raid_primal(img, rng):
    for y in range(HZ):
        for x in range(W):
            t = 0.5 - 0.5 * math.cos((x - 176 + 64) / W * TAU)   # red on the left of the boss, blue on the right
            img.set(x, y, mix(grad(['38100c', '701c10', 'c84418', 'ff9838'], y / HZ), grad(['0a1038', '14306c', '2468a8', '60c8e8'], y / HZ), t))
    ridge(img, heights(285, 33, 13, 5, 4), '4c3430', '38241f', '241612', rim='a87050')
    top = heights(286, 14, 12, 8, 4)
    for x in range(W):                                  # roof with stalactites
        lim = 20 - top[x] + 6 * max(0, math.sin(x * 0.42)) * hn(x // 15, 2, 3) * 2
        for y in range(int(max(1, lim))):
            img.set(x, y, '7c5444' if y >= lim - 1.4 else ('2c1a18' if hn(x // 4, y // 3, 6) > 0.5 else '201210'))
    for x0, a, b, c in ((121, 'ffe890', 'ff9030', 'd84010'), (138, 'ffd070', 'f87020', 'b83008'), (216, 'e0ffff', '70d0f8', '2878c8'), (233, 'f8ffff', '88dcf8', '3088d0'), (18, 'ffe890', 'ff9030', 'd84010'), (66, 'e0ffff', '70d0f8', '2878c8')):
        for y in range(8, HZ):                          # falls of lava and water
            w = 4 + (y > 40) * 2
            for dx in range(-w, w + 1):
                v = hn(x0 + dx, (y + dx * 3) // 5, 41)
                img.set(x0 + dx, y, a if v > 0.7 else (b if v > 0.28 else c))
        glow(img, x0, 44, 16, b, 0.5, 0, HZ)
    for s, (e0, e1) in ((-1, ('ff5010', 'fff0a0')), (1, ('2070ff', 'c8f8ff'))):   # two old signs in the rock
        cx = 176 + s * 15
        for k in range(9):
            for j in range(2):
                img.set(cx + s * (k - 4), 24 + (k * k) // 7 + j * 4, e0); img.set(cx + s * (k - 4), 25 + (k * k) // 7 + j * 4, e1)
    floor_lava(['64483c', '543c32', '443028', '32221c'], 'ff7828', 'fff0a0')(img, rng)
    for y in range(HZ, H):                              # and the sea runs in from the right
        lim = 196 + 9 * math.sin(y * 0.33) - (y - HZ) * 0.25
        for x in range(int(lim), W + 14):
            img.set(x % W, y, 'd8ffff' if x < lim + 1.5 else ('88dcf8' if hn(x // 4, y, 9) > 0.86 else grad(['48a0d8', '2c78b8', '1c5494'], (y - HZ) / (H - HZ))))

# totem of the night: two owl idols, a blood moon, cloth and candles
@scene('totem_night', 'cave', 211,
       plat(('7c6aa4', '5c4c80', '40335c'), ('2c2044', '100a1c'), 'c0a4f0', '0a0612', thick=8,
            rings=[('c070ff', 0.36, 0.42), ('ff60b0', 0.62, 0.66), ('c070ff', 0.85, 0.91)], glow=('9050f0', 0.55), cracks=('b070ff', 'ecd8ff', 4), bands=3))
def s_totem_night(img, rng):
    rows(img, 0, HZ, ['0a0620', '1c0c3c', '441868', '8c3090'])
    stars(img, rng, 55, ('d8c8ff', '9078c8', 'ffffff'))
    glow(img, 176, 20, 60, 'ff70c0', 0.55, 0, HZ)
    for y in range(HZ):
        for x in range(150, 203):
            d = math.hypot(x + 0.5 - 176, y + 0.5 - 21)
            if d <= 22:
                img.set(x, y, 'e068a4' if x + y > 211 or any(math.hypot(x - 176 - a, y - 21 - b) < q for a, b, q in ((-9, -6, 5), (4, -10, 3), (-3, 7, 4), (9, 3, 5), (-14, 5, 3))) else ('ffc0e0' if d < 20 else 'ff90c8'))
    ridge(img, heights(212, 42, 12, 6, 4), '341c54', '24123e', '180a2c', rim='7a3c90')
    st = ('8c78b8', '5c4a88', '362a58', '140c26')
    idol(img, 122, HZ + 1, st, 'c050ff', 'fff0ff'); idol(img, 231, HZ + 1, st, 'c050ff', 'fff0ff'); idol(img, 20, HZ + 1, st, 'c050ff', 'fff0ff')
    for x in range(136, 218):                           # a garland of cloth between them
        y = 9 + 7 * (1 - ((x - 177) / 41.0) ** 2)
        img.set(x, y, '2a1440')
        if x % 9 < 5:
            for k in range(5 - abs(x % 9 - 2)):
                img.set(x, y + 1 + k, 'f060b0' if x % 18 < 9 else '9858e0')
    for x in (144, 152, 202, 210):
        brazier(img, x, HZ - 6, 'c060ff', 'ffe8ff')
    floor_stone(['5c4a7c', '4c3c6c', '3c2e58', '2c2044'], '1a1030', '7c68a4')(img, rng)
    floor_reflect(img, 'ff70c0', HZ, 12, 0.35)
    scatter(img, rng, 10, spark('d898ff'))

# totem of the jungle: an overgrown stepped temple with a waterfall and two poles
@scene('totem_jungle', 'tall_grass', 221,
       plat(('c8c088', 'a09860', '787844'), ('5c6034', '28301a'), 'f0f0b0', '1a2010', thick=8,
            rings=[('5c9c38', 0.36, 0.42), ('e0b848', 0.62, 0.66), ('5c9c38', 0.86, 0.91)], fringe=('b0d860', '6ca440', '386828'), bands=3))
def s_totem_jungle(img, rng):
    rows(img, 0, HZ, ['387c78', '68b080', 'b0d888', 'f0f0a0'])
    glow(img, 176, 6, 60, 'fffcc8', 0.8, 0, HZ)
    treeline(img, rng, 26, 5, 10, 15, ('8cc87c', '64a868', '488c5c', '347050'), seed=3)
    for k in range(6):                                  # the temple fills the middle
        y0 = 6 + k * 7
        hw = 13 + k * 8
        for y in range(y0, min(HZ, y0 + 7)):
            for x in range(176 - hw, 176 + hw + 1):
                u = (x - 176) / hw
                c = 'f0e8b0' if y == y0 else ('504c2c' if y == y0 + 6 else ('c4b880' if u < -0.3 else ('a09460' if u < 0.4 else '787048')))
                if (x + k * 5) % 11 == 0 and y != y0:
                    c = '686040'
                if hn(x // 3, y // 2, 15) > 0.8:
                    c = '5c9440'
                img.set(x, y, c)
    for y in range(6, HZ):                              # water runs down the stairs
        for dx in range(-5, 6):
            v = hn(dx, (y - abs(dx)) // 3, 17)
            img.set(176 + dx, y, 'ffffff' if (y - 6) % 7 == 0 or v > 0.75 else ('98e0f0' if v > 0.35 else '50a8d0'))
    glow(img, 176, HZ - 2, 14, 'ffffff', 0.7, 0, HZ)
    wood = ('7c3c24', 'b0602c', 'f0a050', '38180c')
    totem_pole(img, 121, HZ + 1, 3, wood, 'fff078', 7); totem_pole(img, 232, HZ + 1, 3, wood, 'fff078', 7); totem_pole(img, 20, HZ + 1, 3, wood, 'fff078', 7)
    for x0 in range(2, W, 9):                           # a roof of leaves and lianas
        n = 3 + (x0 * 13) % 9
        if 150 < x0 < 204:
            n = n // 3
        for y in range(n):
            for dx in range(-4 + y // 3, 5 - y // 3):
                img.set(x0 + dx, y, '2c6c34' if dx < 0 else '1c4c28')
        if x0 % 4 == 2:
            for y in range(n, n + 9):
                img.set(x0 + (y // 3) % 2, y, '3c8038')
            img.set(x0, n + 9, 'ff78a8'); img.set(x0 + 1, n + 9, 'ffd0e0')
    rows(img, HZ, H, ['7cac4c', '689c44', '54883c', '407030'])
    scatter(img, rng, 26, tuft(('b8e068', '80b84c', '407030')))
    scatter(img, rng, 9, blade(('d0f078', '78a848', '3c6830')))
    scatter(img, rng, 5, flower('ff70a8', 'ffe0e8'))
    scatter(img, rng, 5, pebble('d0c898', '989468', '505434'))

# totem of the fire: horned beasts in front of a volcano that erupts
@scene('totem_fire', 'rock', 231,
       plat(('80584c', '5c3c38', '402829'), ('30181a', '120608'), 'f09058', '080203', thick=8,
            rings=[('ffb040', 0.36, 0.42), ('ff5818', 0.62, 0.66), ('ffb040', 0.86, 0.91)], glow=('ff5010', 0.6), cracks=('ff7020', 'fff0a0', 6), bands=3))
def s_totem_fire(img, rng):
    rows(img, 0, HZ, ['1c060c', '4c0c14', 'a02818', 'ff8830'])
    for y in range(20):                                 # ash clouds, lit from below
        for x in range(W):
            v = hn(x // 9, y // 4, 71) * 0.5 + hn(x // 5, y // 3, 72) * 0.5
            if v > 0.5 + y * 0.012:
                img.blend(x, y, 'c84820' if v > 0.72 else '2c1014', 0.6)
    glow(img, 176, 10, 40, 'ffd070', 0.9, 0, HZ)
    for y in range(13, HZ):                             # the volcano
        hw = 10 + (y - 13) * 1.35
        for x in range(int(176 - hw), int(176 + hw) + 1):
            u = (x - 176) / hw
            img.set(x, y, '6c3028' if u < -0.35 else ('4c2020' if u < 0.35 else '341416'))
            if abs(abs(u) - 1) < 1.3 / hw:
                img.set(x, y, 'e06830')
    for k in range(26):                                 # its eruption
        a = math.pi * (0.12 + 0.76 * k / 25)
        L = 9 + 7 * hn(k, 3, 5)
        for rr in range(int(L)):
            x, y = 176 + math.cos(a) * rr * 1.7, 13 - math.sin(a) * rr + rr * rr * 0.045
            if y >= 0:
                img.set(x, y, 'fff8c0' if rr < 5 else ('ffc048' if rr < 10 else 'ff7020'))
    for s in (-0.55, -0.1, 0.42):                        # rivers of lava
        x = 176 + s * 8
        for y in range(13, HZ):
            x += s * 1.25 + 0.9 * math.sin(y * 0.6 + s * 9) * 0.6
            for dx in range(-1, 2 + (y > 32)):
                img.set(x + dx, y, 'fff0a0' if dx == 0 else 'ff7820')
    st = ('9c5848', '683830', '3c1c1c', '120607')
    idol(img, 120, HZ + 1, st, 'ffb030', 'fffcd0', 'beast'); idol(img, 233, HZ + 1, st, 'ffb030', 'fffcd0', 'beast'); idol(img, 20, HZ + 1, st, 'ffb030', 'fffcd0', 'beast')
    for _ in range(40):
        img.set(rng.randrange(W), rng.randrange(HZ - 6), rng.choice(('ffa040', 'ffe080', 'ff6020')))
    floor_lava(['64403a', '543430', '442828', '30191b'], 'ff6818', 'ffe880')(img, rng)
    floor_reflect(img, 'ff8030', HZ, 13, 0.5)

# totem of the sea: a sunken temple with the statue of a sea dragon
@scene('totem_sea', 'underwater', 241,
       plat(('d0f0e0', '9cd0c4', '6ca4a4'), ('40747c', '16303e'), 'f8fff4', '0c2430', thick=8,
            rings=[('30d8d0', 0.36, 0.42), ('f8e890', 0.62, 0.66), ('30d8d0', 0.86, 0.91)], glow=('30c8d0', 0.4), bands=3))
def s_totem_sea(img, rng):
    rows(img, 0, HZ, ['c0fff8', '58c8e0', '2488c0', '145c98'])
    for x0, w0 in ((20, 7), (62, 5), (112, 8), (150, 6), (184, 9), (226, 6)):   # light from above
        for y in range(HZ):
            for x in range(int(x0 + y * 0.45), int(x0 + y * 0.45 + w0 + y * 0.14)):
                img.blend(x, y, 'f0fffc', 0.42 * (1 - y / HZ))
    ridge(img, heights(242, 38, 12, 5, 4), '2478a4', '18608e', '104c78')
    st = ('d8fcf0', '94d0cc', '5094a4', '1c4c64')
    for x in range(134, 219):                            # the gable
        for y in range(int(3 + abs(x - 176) * 0.17), 14):
            img.set(x, y, 'e8fff8' if y < 4.5 + abs(x - 176) * 0.17 else ('94d0cc' if y < 11 else '5094a4'))
    for x in (140, 153, 200, 213):
        column(img, x, 15, HZ, st, 4)
    for t in range(150):                                 # the dragon: an S-shaped neck, a head, a crest
        u = t / 149
        x = 176 + 9 * math.sin(u * 5.6 + 0.5) * (1 - u * 0.25)
        y = 46 - u * 30
        w = 5.4 - u * 2.0
        for dx in range(-int(w), int(w) + 1):
            img.set(x + dx, y, 'f8e8a0' if dx < -w * 0.3 else ('d0a850' if dx < w * 0.4 else '8c6830'))
        if t % 12 == 0:
            for k in range(4):
                img.set(x + w + k, y - k // 2, '8c6830')
    hx0 = 176 + 9 * math.sin(6.1) * 0.75
    for dx in range(-11, 6):
        for dy in range(-3, 4):
            if abs(dy) <= 3 - max(0, (-dx - 3) // 3):
                img.set(hx0 + dx, 16 + dy, 'f8e8a0' if dy < 0 else 'd0a850')
    for k in range(7):
        img.set(hx0 + 4 + k, 13 - k, 'f8e8a0'); img.set(hx0 + 5 + k, 13 - k, '8c6830'); img.set(hx0 + 4 + k, 17 + k // 2, 'd0a850')
    img.set(hx0 - 2, 15, 'ff4060'); img.set(hx0 - 1, 15, 'ff4060')
    coral = ('1c5870', '409898', '98e0c8', '0a2c44')
    totem_pole(img, 120, HZ + 1, 3, coral, 'fff0a0', 7); totem_pole(img, 233, HZ + 1, 3, coral, 'fff0a0', 7); totem_pole(img, 20, HZ + 1, 3, coral, 'fff0a0', 7)
    for k in range(9):                                   # chains of bubbles
        x, y = rng.randrange(W), rng.randrange(20, HZ)
        for j in range(4):
            img.set(x + (j % 2), y - j * 4, 'f8ffff'); img.set(x + 1 + (j % 2), y - j * 4, 'a0f0f8')
    floor_stone(['78ccc4', '64b8b8', '50a0a8', '3c8898'], '2c6880', 'a4e8d8')(img, rng)
    scatter(img, rng, 10, blade(('80e898', '40b078', '1c7068')))
    scatter(img, rng, 5, flower('ff88a0', 'ffe0e0'))
    scatter(img, rng, 5, spark('f0fffc'))

# totem of the storm: a peak above the clouds, rods of copper, lightning
@scene('totem_storm', 'rock', 251,
       plat(('b0b4c0', '848a9c', '5c6278'), ('444a60', '181c2c'), 'f0f4ff', '0a0c18', thick=8,
            rings=[('ffe840', 0.36, 0.42), ('60c8ff', 0.62, 0.66), ('ffe840', 0.86, 0.91)], glow=('ffe030', 0.45), cracks=('ffd830', 'ffffd0', 3), bands=3))
def s_totem_storm(img, rng):
    rows(img, 0, HZ, ['10122c', '262c54', '485488', '8890b8'])
    for i in range(9):                                   # thunder clouds, lit from the inside
        cloud(img, rng, 10 + i * 30, 5 + (i * 5) % 7, 46, 11, '7078a4' if i % 3 else 'c8c8f0', '444c78', '262a4c')
    glow(img, 176, 14, 44, 'fff8b0', 0.75, 0, HZ)
    r2 = random.Random(77)
    bolt(img, r2, 154, 4, 40, 'ffe040', 'ffffff'); bolt(img, r2, 199, 2, 38, 'ffe040', 'ffffff'); bolt(img, r2, 72, 4, 36, '8cd0ff', 'ffffff')
    ridge(img, heights(252, 43, 18, 6, 5), '5c6488', '404868', '2c3250', rim='a8b0d8')
    for x in (119, 235, 20):                             # rods with coils, sparks at the top
        for y in range(10, HZ):
            for dx in range(-3, 4):
                img.set(x + dx, y, 'f0a860' if dx < -1 else ('b87038' if dx < 2 else '70401c'))
            if y % 6 < 2:
                for dx in range(-6, 7):
                    img.set(x + dx, y, 'ffd090' if y % 6 == 0 and dx < 2 else '905024')
        glow(img, x, 7, 15, 'fff060', 0.9, 0, HZ)
        disc(img, x, 7, 4.6, 'fff078', 0, HZ, 'c89820')
        img.set(x - 2, 5, 'ffffff'); img.set(x - 1, 5, 'ffffff')
    wood = ('343c5c', '58648c', '98a4d0', '141828')
    totem_pole(img, 137, HZ + 1, 2, wood, 'fff040'); totem_pole(img, 216, HZ + 1, 2, wood, 'fff040')
    for x in range(W):                                   # a sea of clouds below the edge
        h = 3 + 3 * abs(math.sin(x * 0.11)) + 2 * abs(math.sin(x * 0.27))
        for y in range(int(HZ - h), HZ):
            img.set(x, y, 'e8ecff' if y < HZ - h + 1.5 else 'a8b0d8')
    floor_stone(['7c8298', '6c7288', '585e74', '444a60'], '2c3048', 'a0a8c0')(img, rng)
    floor_reflect(img, 'ffe860', HZ, 9, 0.3)
    scatter(img, rng, 8, spark('fff070'))

# totem of the ice: a hall of ice under the northern lights
@scene('totem_ice', 'cave', 261,
       plat(('f0fcff', 'b8e0f0', '84b4d8'), ('5888b8', '1c3460'), 'ffffff', '10203c', thick=8,
            rings=[('60d0ff', 0.36, 0.42), ('d0a0ff', 0.62, 0.66), ('60d0ff', 0.86, 0.91)], glow=('80e8ff', 0.4), bands=3))
def s_totem_ice(img, rng):
    rows(img, 0, HZ, ['0c1440', '183070', '3468a8', '88c8e8'])
    stars(img, rng, 45, ('d0e8ff', '90b0e0', 'ffffff'))
    for x in range(W):                                   # curtains of light
        for k, (col, y0, a) in enumerate((('60ffb0', 11, 0.75), ('b080ff', 5, 0.6), ('60e0ff', 18, 0.45))):
            y1 = y0 + 5 * math.sin(x / W * TAU * (2 + k) + k * 2)
            L = 10 + 9 * hn(x // 3, k, 90)
            for y in range(int(max(0, y1 - L)), int(y1) + 4):
                img.blend(x, y, col, a * (1 - abs(y - y1) / (L + 1)))
    ridge(img, heights(262, 37, 15, 5, 4), 'd8f0ff', '88b4dc', '5888bc', rim='ffffff')
    ic = ('f0ffff', 'a8dcf4', '6098cc', '2c5488')
    for x, y0 in ((138, 12), (214, 12), (52, 12)):       # an arch of ice
        column(img, x, y0, HZ, ic, 4)
    for x in range(134, 219):
        y = 3 + ((x - 176) / 42.0) ** 2 * 9
        for k in range(5):
            img.set(x, y + k, 'ffffff' if k == 0 else ('a8dcf4' if k < 4 else '4c80b8'))
        if x % 5 == 0:
            for k in range(3 + x % 4):
                img.set(x, y + 5 + k, 'd8f8ff')
    st = ('e0f8ff', '98ccec', '5488c0', '1c3868')
    idol(img, 118, HZ + 1, st, 'c070ff', 'ffffff'); idol(img, 235, HZ + 1, st, 'c070ff', 'ffffff'); idol(img, 20, HZ + 1, st, 'c070ff', 'ffffff')
    for _ in range(40):
        img.set(rng.randrange(W), rng.randrange(HZ), 'ffffff')
    floor_ice(['c8e8f8', 'a8d4ec', '88bce0', '68a0d0'], '5890c4', 'ffffff')(img, rng)
    floor_reflect(img, '80ffd0', HZ, 10, 0.35)

# --- gym arenas
CROWD = ('f0c8a0', 'e05050', '5080e0', 'f0d050', '60b060', 'f8f8f8', '303040')

def type_arena(name, seed, accent, dark, lit, ico, wall, floor, platc, **kw):
    step = kw.pop('step', mix(wall[1], 'ffffff', 0.25))
    seat = kw.pop('seat', mix(wall[1], '000000', 0.2))
    return arena_theme(name, seed, accent, dark, lit, ico, wall, step, seat,
                       CROWD, floor,plat=stage_plat(platc[0], platc[1], lit, rim=platc[2] if len(platc) > 2 else 'ffffff'), **kw)

ARENAS = [
    type_arena('arena_normal', 40, 'd05050', '8a2c2c', 'f8a0a0', 'star', ('3a3030', '8a7a6a'),
               floor_tiles(['c8b8a0', 'd8c8b0', 'e0d0b8', 'd0c0a8'], 'a89880'),
               (('f8f0e0', 'e0d4c0', 'c0b098'), ('9a8a78', '5a4c40')), court='f8f8f0'),
    type_arena('arena_rock', 41, 'b08850', '6a5030', 'e8c890', 'rock', ('2c241e', '7a6a58'),
               floor_stone(['a89478', 'b4a084', 'a89478', '98846a'], '6a5a48', '8a7a5a'),
               (('d8c8b0', 'b8a88e', '988870'), ('7a6a58', '4a3e30'))),
    type_arena('arena_fight', 42, 'e04040', '8a1c1c', 'f89070', 'fist', ('2a1810', '8a5838'),
               floor_wood(['d8a870', 'c89060', 'b88050', 'a87048'], '7a4a28'),
               (('f8e8d0', 'e8d0b0', 'c8b090'), ('8a6040', '503420'))),
    type_arena('arena_electric', 43, 'f8d020', 'a07810', 'fff890', 'bolt', ('12122a', '40467e'),
               floor_tiles(['3a4070', '485088', '545c98', '4a5290'], '2a2e58', '6a74b8'),
               (('e0e8ff', 'c0c8f0', 'a0a8d8'), ('6a70a8', '383c70')), lamp='fff8a0', court='f8e048'),
    type_arena('arena_fire', 44, 'f06020', '902810', 'f8c050', 'flame', ('2a0808', '8a3018'),
               floor_lava(['5a3a34', '4e322c', '442a26', '3a2420'], 'f86020', 'fff080'),
               (('8a6a60', '6a5048', '4a3634'), ('3a2a2a', '1e1416'), 'f8a060'), lamp='ffd8a0'),
    type_arena('arena_flying', 45, '58a8f0', '2868b0', 'c8ecff', 'wing', ('5890d8', 'b8dcf8'),
               floor_tiles(['d0e4f8', 'e0eefa', 'eef6fc', 'e4f0fa'], 'a8c4e0', 'ffffff'),
               (('ffffff', 'eef6fc', 'd0e2f2'), ('98b8d8', '6a8ab0')), open=['3a80d8', '88c0f0'],
               step='d8e8f8', seat='a8c8e8', rail='ffffff'),
    type_arena('arena_psychic', 46, 'e060c0', '8a2878', 'f8b0f0', 'eye', ('1a0828', '6a3888'),
               floor_tiles(['a080c8', 'b494d8', 'c0a4e0', 'b498d8'], '7a5aa0', 'f0d0ff'),
               (('f0e0ff', 'd8c0f0', 'b8a0d8'), ('8a70b0', '503878'))),
    type_arena('arena_water', 47, '3898e8', '1c5898', 'a8e0ff', 'drop', ('0c2040', '2c6aa0'),
               floor_water(['70c0f0', '58b0e8', '48a0e0', '3a90d8'], 'd8f4ff', '98d4f8'),
               (('ffffff', 'e0f0fc', 'c0dcf0'), ('7aa8d0', '3a6a98'))),
    type_arena('arena_grass', 48, '58b048', '2c6a28', 'b8f088', 'leaf', ('142a14', '4a8040'),
               floor_stripes(['78c058', '6ab04c', '5ca040', '50903a'], '98d870'),
               (('e0f8c0', 'c0e8a0', '98d078'), ('6a8a48', '3a5a28')), court='f0fff0'),
    type_arena('arena_poison', 49, 'a050d0', '5a2080', 'd8a0ff', 'bubble', ('180a20', '5a3070'),
               floor_tiles(['5a4070', '664c80', '6e5488', '624a7c'], '3e2850', 'b8f060'),
               (('d8c8e8', 'bca8d4', '9c88b8'), ('6a5088', '3a2850'))),
    type_arena('arena_ground', 50, 'c89050', '7a5028', 'f0d090', 'ground', ('2a1c10', '8a6a40'),
               floor_sand(['d8b480', 'ccaa74', 'c0a068', 'b49460'], 'e8c898'),
               (('f0dcb8', 'd8c098', 'b8a078'), ('8a6a48', '5a422a'))),
]
S.extend(ARENAS)

# --- Team Licht and Team Eternity stages
S.append(dict(name='licht', entry='building', seed=60, plat=stage_plat(('ffffff', 'fff6e0', 'ecdcb0'), ('c8b080', '8a7040'), 'f8d040', rim='ffffff', edge='4a3a18'),
              paint=hall(dict(wall=['b88a30', 'f8e8b8'], window=['fff8d8', 'f8e0a0', 'f0c870'], sill='ffffff',
                              pillar=('ffffff', 'f0e4c8', 'c8b088'), base=['e8d8b0', 'c8b080'], trimline='f8d040',
                              floor=['f0e4c4', 'f8ecd0', 'fff4e0', 'f8ecd4'], floorline='d8c498',
                              carpet=('f8d040', 'c89820', 'e8b830'), reflect='fff0b0',
                              wfx=lambda img, rng, wx: sun(img, wx, 18, 4, 'ffffff', 'fff0a0', 14, 0.5)))))
S.append(dict(name='eternity', entry='building', seed=61, plat=stage_plat(('5a4870', '463a5c', '2c243e'), ('2a1c3a', '100a18'), 'c070ff', rim='a080d0', edge='06040a'),
              paint=hideout(dict(wall=['06020e', '2a1048'], seam='140a20', panel_lit='3a2458', pipe=('5a4870', '3a2c50', '1a1028'),
                                 frame='5a4870', screen=['1a0830', '3a1858'], icon='infinity', accent='a060e0', accent_lit='e0b0ff',
                                 stripe_dark='140a20', floor=['2a2040', '342850', '3a2e58', '30264c'], floorline='1a1028'))))

# --- Team Magma and Team Aqua hideouts
S.append(dict(name='magma', entry='building', seed=62, plat=stage_plat(('8a6a60', '6a5048', '4a3634'), ('3a2a2a', '1a1012'), 'f86020', rim='c89080', edge='0c0606'),
              paint=hideout(dict(wall=['1a0806', '5a2418'], seam='2a100c', panel_lit='7a3a28', pipe=('a86040', '6a3a28', '3a1e14'),
                                 frame='8a4a30', screen=['3a0c08', '7a1c10'], icon='volcano', accent='e04020', accent_lit='f8a060',
                                 stripe_dark='2a1010', floor=['4a3430', '5a403a', '4e3632', '42302c'], floorline='2a1a18'))))
S.append(dict(name='aqua', entry='building', seed=63, plat=stage_plat(('c0d8f0', '98b8d8', '7090b8'), ('4a6890', '243a60'), '40b0f8', rim='ffffff', edge='0c1830'),
              paint=hideout(dict(wall=['061428', '1c4878'], seam='0c2240', panel_lit='2a5a90', pipe=('6a98c8', '3a6898', '1a3a60'),
                                 frame='3a6898', screen=['08203c', '14406a'], icon='wave', accent='2090e8', accent_lit='a0e0ff',
                                 stripe_dark='0c2240', floor=['2a4a6a', '345a7c', '2e5274', '284866'], floorline='16304a'))))

# --- Elite Four and Champion halls
def night_window(moonc):
    def f(img, rng, wx):
        for _ in range(6):
            img.set(wx + rng.randrange(-9, 10), rng.randrange(8, 34), 'f0f0ff')
        if wx == 96 or wx == 224:
            moon(img, wx + 3, 14, 4, moonc, mix(moonc, '000000', 0.2), moonc)
    return f

def halls():
    return [
        dict(name='sidney', entry='building', seed=70,
             plat=stage_plat(('5a5060', '463e4e', '2e2836'), ('2a2430', '120e16'), 'e03050', rim='8a7a9a', edge='060408'),
             paint=hall(dict(wall=['0c0810', '2a2030'], window=['140c20', '2a1838', '4a1830'], sill='5a4a68',
                             pillar=('4a4258', '342e40', '1e1a26'), base=['2a2434', '18141e'], trimline='e03050',
                             floor=['2a2432', '342c3e', '3a3244', '322a3c'], floorline='18141e',
                             carpet=('c02040', '6a1020', 'a01830'), reflect='e03050', torch=('fff0f0', 'f04060'),
                             wfx=night_window('f86070')))),
        dict(name='phoebe', entry='building', seed=71,
             plat=stage_plat(('8a7aa0', '6c5e88', '4e426a'), ('3e3456', '1c1630'), 'b070f8', rim='c8b8e8', edge='0a0614'),
             paint=hall(dict(wall=['120a20', '3a2858'], window=['1a1030', '3a2860', '6a4a90'], sill='7a68a0',
                             pillar=('6a5a88', '4e4270', '30284a'), base=['3a3058', '201a34'], trimline='b070f8',
                             floor=['3a3058', '463a68', '4e4272', '443866'], floorline='221a38',
                             carpet=('7a40b0', '402060', '5a3088'), reflect='b070f8', torch=('e0ffff', '60e0f0'),
                             wfx=night_window('e8f0ff')))),
        dict(name='glacia', entry='building', seed=72,
             plat=stage_plat(('f0faff', 'c8e8f8', '98cce8'), ('6aa0d0', '3a6aa0'), '80d8ff', rim='ffffff', edge='183058'),
             paint=hall(dict(wall=['2a5888', 'a8d4f0'], window=['d8f0ff', 'a8d8f8', '78b8e8'], sill='ffffff',
                             pillar=('ffffff', 'c8e8f8', '88bce0'), base=['b8dcf4', '88b8e0'], trimline='ffffff',
                             floor=['c8e4f8', 'd8eefc', 'e8f6ff', 'dcf0fc'], floorline='a0c8e8',
                             carpet=('88c8f0', '4a88c0', '68a8e0'), reflect='ffffff',
                             wfx=lambda img, rng, wx: [img.set(wx + rng.randrange(-9, 10), rng.randrange(8, 36), 'ffffff') for _ in range(10)]))),
        dict(name='drake', entry='building', seed=73,
             plat=stage_plat(('b8a080', '98806a', '786250'), ('5a4838', '30241a'), 'f0a030', rim='e0d0b0', edge='140c06'),
             paint=hall(dict(wall=['1a0c08', '5a3020'], window=['f8b860', 'e07040', '903030'], sill='c8a878',
                             pillar=('a88a68', '806850', '544030'), base=['6a4a30', '3a2818'], trimline='f0a030',
                             floor=['7a6048', '8a6e54', '967a5e', '8a6e54'], floorline='4a3828',
                             carpet=('c03028', '6a1810', 'a02820'), reflect='f0a030', torch=('fff8c0', 'f89030'),
                             wfx=lambda img, rng, wx: icon(img, wx - 4, 18, 'dragon', '5a1810', '903020')))),
        dict(name='champion', entry='building', seed=74,
             plat=stage_plat(('ffffff', 'f4f0e8', 'dcd4c4'), ('b8a888', '7a6a48'), 'f8d040', rim='ffffff', edge='2a2010'),
             paint=hall(dict(wall=['1a2a5a', '5a78b8'], window=['3a70d0', '88b8f0', 'e8f4ff'], sill='f8e8b8',
                             pillar=('ffffff', 'e8e0d0', 'b8a888'), base=['e8dcc0', 'b8a480'], trimline='f8d040',
                             floor=['e8e4dc', 'f4f0ea', 'fcfaf6', 'f0ece4'], floorline='c8bca8',
                             carpet=('d03040', '7a1820', 'b02838'), reflect='f8e0a0',
                             wfx=lambda img, rng, wx: icon(img, wx - 4, 18, 'crown', 'f8d040', 'fff8c0')))),
    ]
S.extend(halls())

# ---------------------------------------------------------------- quantize
def gba(c):
    return tuple(min(248, ((int(round(max(0, min(255, v)))) + 4) >> 3) << 3) for v in c)

def make_palette(pixels, n=15):
    im = Image.new('RGB', (len(pixels), 1))
    im.putdata([tuple(int(max(0, min(255, v))) for v in c) for c in pixels])
    q = im.quantize(colors=n, method=Image.Quantize.MEDIANCUT, kmeans=6)
    raw = q.getpalette()[:n * 3]
    pal = []
    for i in range(0, len(raw), 3):
        c = gba(raw[i:i + 3])
        if c not in pal:
            pal.append(c)
    pal.sort(key=lambda c: c[0] * 2 + c[1] * 4 + c[2])
    while len(pal) < n:
        pal.append(pal[-1])
    return pal

def cdist(a, b):
    dr, dg, db = a[0] - b[0], a[1] - b[1], a[2] - b[2]
    return 3 * dr * dr + 4 * dg * dg + 2 * db * db

class Mapper:
    def __init__(self, pal, dither=True):
        self.pal, self.cache, self.dither = pal, {}, dither

    def nearest(self, c):
        best, bi = None, 0
        for i, p in enumerate(self.pal):
            d = cdist(c, p)
            if best is None or d < best:
                best, bi = d, i
        return bi

    def plan(self, c):
        key = (int(c[0]) >> 2, int(c[1]) >> 2, int(c[2]) >> 2)
        r = self.cache.get(key)
        if r is None:
            i1 = self.nearest(c)
            p1 = self.pal[i1]
            ratio, i2 = 0.0, i1
            if self.dither:
                i2 = self.nearest((c[0] * 2 - p1[0], c[1] * 2 - p1[1], c[2] * 2 - p1[2]))
                if i2 != i1:
                    p2 = self.pal[i2]
                    d = (p2[0] - p1[0], p2[1] - p1[1], p2[2] - p1[2])
                    dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2]
                    ratio = ((c[0] - p1[0]) * d[0] + (c[1] - p1[1]) * d[1] + (c[2] - p1[2]) * d[2]) / dd
                    ratio = max(0.0, min(0.5, ratio))
                    if ratio < 0.09:
                        ratio = 0.0
            r = (i1, i2, ratio)
            self.cache[key] = r
        return r

    def index(self, c, x, y):
        i1, i2, ratio = self.plan(c)
        if ratio > 0 and (BAYER[y & 3][x & 3] + 0.5) / 16 < ratio:
            return i2 + 1
        return i1 + 1

# ---------------------------------------------------------------- tiles
def build(sc):
    rng = random.Random(sc['seed'])
    base = Img('000000')
    sc['paint'](base, rng)
    full = base.copy()
    platform(full, 175.5, 63.5, 63, 15, sc['plat'], random.Random(sc['seed'] + 1))
    platform(full, 64, 116, 60, 15, sc['plat'], random.Random(sc['seed'] + 2))
    skyp = [full.p[y][x] for y in range(HZ) for x in range(W)]
    gndp = [full.p[y][x] for y in range(HZ, H) for x in range(W)]
    sky_pal, gnd_pal = make_palette(skyp), make_palette(gndp)
    ms, mg = Mapper(sky_pal), Mapper(gnd_pal)
    def idx(img):
        return [[(ms if y < HZ else mg).index(img.p[y][x], x, y) for x in range(W)] for y in range(H)]
    fi, bi = idx(full), idx(base)
    tiles, lookup = [bytes(64)], {bytes(64): (0, 0, 0)}
    def tile_of(p, tx, ty):
        return bytes(p[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
    def add(data):
        if data in lookup:
            return lookup[data]
        i = len(tiles)
        tiles.append(data)
        r = [data[k * 8:(k + 1) * 8] for k in range(8)]
        lookup[data] = (i, 0, 0)
        lookup.setdefault(b''.join(x[::-1] for x in r), (i, 1, 0))
        lookup.setdefault(b''.join(r[::-1]), (i, 0, 1))
        lookup.setdefault(b''.join(x[::-1] for x in r[::-1]), (i, 1, 1))
        return lookup[data]
    m = [0] * 2048
    for blk, p in ((0, fi), (1, bi)):
        for ty in range(14):
            for tx in range(32):
                i, hf, vf = add(tile_of(p, tx, ty))
                m[blk * 1024 + ty * 32 + tx] = i | hf << 10 | vf << 11 | (2 if ty < 6 else 3) << 12
        for ty in (30, 31):
            for tx in range(32):
                m[blk * 1024 + ty * 32 + tx] = m[blk * 1024 + tx]
    return tiles, m, fi, sky_pal, gnd_pal

def read_pal(p):
    l = open(p).read().split('\n')
    return [tuple(int(v) for v in l[3 + i].split()) for i in range(int(l[2]))]

def write(sc):
    tiles, m, fi, sky_pal, gnd_pal = build(sc)
    if len(tiles) > 512:
        raise SystemExit('%s: %d tiles' % (sc['name'], len(tiles)))
    d = os.path.join(OUT, sc['name'])
    os.makedirs(d, exist_ok=True)
    sky = [sky_pal[0]] + sky_pal
    gnd = [gnd_pal[0]] + gnd_pal
    entry = read_pal(os.path.join(SRC, sc['entry'], 'palette.pal'))[32:48]
    pal = sky + gnd + entry
    with open(os.path.join(d, 'palette.pal'), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n%d\n' % len(pal))
        for c in pal:
            f.write('%d %d %d\n' % c)
    nrows = (len(tiles) + 15) // 16
    im = Image.new('P', (128, nrows * 8))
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
            pp[x, y] = (sky if y < HZ else gnd)[fi[y][x]]
    return prev, len(tiles)

if __name__ == '__main__':
    previews = []
    for sc in S:
        if ONLY and sc['name'] not in ONLY:
            continue
        im, n = write(sc)
        previews.append((sc['name'], im))
        print('%-18s %3d tiles' % (sc['name'], n), flush=True)
    if PREVIEW:
        cols = 4
        nr = (len(previews) + cols - 1) // cols
        sheet = Image.new('RGB', (cols * 244, nr * 116), (40, 40, 40))
        for i, (n, im) in enumerate(previews):
            sheet.paste(im, ((i % cols) * 244 + 2, (i // cols) * 116 + 2))
        sheet = sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST)
        sheet.save(PREVIEW)
