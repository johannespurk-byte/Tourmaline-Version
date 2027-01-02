"""Tourmaline: the brushes of the battle backgrounds (see paint.py)

Every picture is painted three times as large with soft brushes, in true
colour, and then made smaller. X and Y are always in pixels of the GBA screen:
the screen is 240x112 (below it is the text box), the map wraps at 256.
"""
import numpy as np

SS = 3                      # so many points per pixel in each direction
LEFT = -16                  # painted too, for a seam that nobody sees
W, H, HZ = 256, 112, 48
PW = W - LEFT
xs = (np.arange(PW * SS) + 0.5) / SS + LEFT
ys = (np.arange(H * SS) + 0.5) / SS
X, Y = np.meshgrid(xs, ys)


def col(c):
    if isinstance(c, str):
        c = c.lstrip('#')
        return np.array([int(c[i:i + 2], 16) / 255 for i in (0, 2, 4)])
    return np.asarray(c, float)


def mix(a, b, t):
    return col(a) * (1 - t) + col(b) * t


def smooth(a, b, v):
    t = np.clip((v - a) / (b - a + 1e-9), 0, 1)
    return t * t * (3 - 2 * t)


def ramp(cols, t):
    """a colour for every value of t: 0 = first, 1 = last"""
    cols = np.array([col(c) for c in cols])
    t = np.clip(t, 0, 1) * (len(cols) - 1)
    i = np.minimum(t.astype(int), len(cols) - 2)
    f = (t - i)[..., None]
    return cols[i] * (1 - f) + cols[i + 1] * f


# ------------------------------------------------------------------- noise
def _hash(x, y, s):
    h = (x.astype(np.int64) * 374761393 + y.astype(np.int64) * 668265263 + s * 1442695041) & 0xffffffff
    h = ((h ^ (h >> 13)) * 1274126177) & 0xffffffff
    return ((h ^ (h >> 16)) & 0xffff) / 65535.0


def noise(x, y, s=0):
    xi, yi = np.floor(x), np.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = _hash(xi, yi, s), _hash(xi + 1, yi, s)
    c, d = _hash(xi, yi + 1, s), _hash(xi + 1, yi + 1, s)
    return (a + (b - a) * fx) * (1 - fy) + (c + (d - c) * fx) * fy


def fbm(x, y, s=0, octaves=4, gain=0.5):
    t = n = 0
    a = 1.0
    for o in range(octaves):
        t = t + a * noise(x * 2 ** o, y * 2 ** o, s + o * 17)
        n += a
        a *= gain
    return t / n


def line(seed, base, amp, size, octaves=4, gain=0.5):
    """the height of a ridge for every column"""
    return base - amp * (fbm(xs / size, xs * 0 + seed * 3.7, seed, octaves, gain) * 2 - 1)


# ------------------------------------------------------------------ canvas
class Canvas:
    def __init__(self, seed):
        self.a = np.zeros((H * SS, PW * SS, 3))
        self.r = np.random.RandomState(seed)
        self.seed = seed

    def put(self, m, c):
        """covers the picture with a colour where m is 1"""
        m = np.clip(m, 0, 1)[..., None]
        self.a = self.a * (1 - m) + col(c) * m

    def light(self, m, c):
        """makes the picture lighter, like a lamp"""
        m = np.clip(m, 0, 4)[..., None]
        self.a = 1 - (1 - self.a) * np.exp(-m * col(c))

    def shade(self, m, c='000000'):
        m = np.clip(m, 0, 1)[..., None]
        self.a = self.a * (1 - m * (1 - col(c)))

    def box(self, x0, y0, x1, y1, pad=1):
        """the part of the canvas around a small thing"""
        ix0 = max(0, int((x0 - LEFT - pad) * SS))
        ix1 = min(PW * SS, int((x1 - LEFT + pad) * SS) + 1)
        iy0, iy1 = max(0, int((y0 - pad) * SS)), min(H * SS, int((y1 + pad) * SS) + 1)
        if ix0 >= ix1 or iy0 >= iy1:
            return None
        return slice(iy0, iy1), slice(ix0, ix1)

    def put_in(self, s, m, c):
        m = np.clip(m, 0, 1)[..., None]
        self.a[s] = self.a[s] * (1 - m) + col(c) * m

    # ---------------------------------------------------------------- sky
    def sky(self, cols, y1=HZ):
        self.a[:] = ramp(cols, Y / y1)

    def sun(self, cx, cy, r, core='fffef0', halo='ffd890', size=60, power=1.0):
        d = np.hypot(X - cx, Y - cy)
        self.light(np.exp(-d / (size * 0.35)) * 1.1 * power, halo)
        self.light(np.exp(-(d / (size * 0.9)) ** 2) * 0.35 * power, halo)
        self.put(smooth(r + 0.5, r - 0.5, d), core)

    def moon(self, cx, cy, r, c='f4f0ff', dark='b8b4d8', halo='8090e0', phase=0):
        d = np.hypot(X - cx, Y - cy)
        self.light(np.exp(-d / (r * 2.2)) * 0.8, halo)
        m = smooth(r + 0.4, r - 0.4, d)
        if phase:
            m = m * smooth(r - 0.4, r + 0.4, np.hypot(X - cx - phase, Y - cy + phase * 0.35))
        t = fbm(X / r * 1.6, Y / r * 1.6, self.seed + 5, 3)
        self.put(m, ramp([c, c, dark], smooth(0.35, 0.75, t) + (X - cx) / r * 0.2))

    def stars(self, n, cols=('ffffff', 'b8c8ff', 'ffe8c0'), y1=HZ, big=5):
        for i in range(n):
            x, y = self.r.uniform(LEFT, W), self.r.uniform(0, y1)
            c = cols[self.r.randint(len(cols))]
            f = 1 if i >= big else 2.2
            s = self.box(x, y, x, y, 5)
            d = np.hypot(X[s] - x, Y[s] - y)
            m = smooth(0.75, 0.3, d) * self.r.uniform(0.35, 1)
            if i < big:
                m = np.maximum(smooth(1, 0.4, d), np.exp(-np.abs(X[s] - x) * 2.2 - np.abs(Y[s] - y) * 0.7) + np.exp(-np.abs(Y[s] - y) * 2.2 - np.abs(X[s] - x) * 0.7)) * 0.9
            self.put_in(s, m, c)

    def clouds(self, lit, mid, dark, amount=0.5, size=26, y0=0, y1=HZ, sun=(-0.5, -1), seed=0, soft=0.12, flat=2.4, alpha=1.0):
        """heaped clouds: a field of noise, lit from the side of the sun"""
        s = self.seed + seed
        u, v = X / size, Y / size * flat

        def field(u, v):
            return fbm(u + 3.1 * noise(u * 1.3, v * 1.3, s + 50) * 0.3, v, s, 5, 0.52)
        f = field(u, v)
        g = field(u + sun[0] * 0.16, v + sun[1] * 0.2)
        edge = smooth(y0 - 3, y0 + 5, Y) * smooth(y1 + 3, y1 - 7, Y)
        t = 1 - amount * edge
        m = smooth(t - soft * 0.25, t + soft * 0.35, f) * alpha
        k = np.clip(0.5 + (f - g) * 4.2, 0, 1)
        self.put(m, ramp([dark, mid, lit, lit], k))

    def rays(self, cx, cy, c, n=9, power=0.35, y1=H, spread=1.0, seed=3, rot=0.0):
        a = np.arctan2(X - cx, Y - cy + 1e-6) + rot
        v = fbm(a * n * spread, a * 0 + seed, self.seed + seed, 2)
        d = np.hypot(X - cx, Y - cy)
        self.light(smooth(0.5, 0.85, v) * power * smooth(y1, y1 * 0.35, Y) * smooth(0, 14, d), c)

    def aurora(self, cols, cy=16, h=15, seed=9, power=0.8):
        for i, c in enumerate(cols):
            b = cy + i * 4 + 7 * np.sin(xs / (22 + i * 5) + seed + i * 2) + 4 * np.sin(xs / 9.0 + i)
            v = (b[None, :] - Y) / h
            cur = np.where(v >= 0, np.exp(-v * 2.4), np.exp(v * 9))
            self.light(cur * power * (0.45 + 0.75 * fbm(X / 3.2, Y * 0 + i, self.seed + i, 2)), c)

    # ------------------------------------------------------------ scenery
    def ridge(self, h, light, dark, base=None, y1=HZ, rough=7.0, snow=None, snowy=0.35, tilt=1.0, rim=None, seed=0, amount=1.0):
        """a mountain: h = its height for every column. Its faces are light or dark."""
        h2 = np.broadcast_to(h[None, :], X.shape)
        dep = Y - h2
        n1 = fbm((X + dep * 0.55) / rough, (X - dep * 0.9) / (rough * 1.8), self.seed + seed, 4, 0.55)
        n2 = fbm((X + 1.1 + dep * 0.55) / rough, (X + 1.1 - dep * 0.9) / (rough * 1.8), self.seed + seed, 4, 0.55)
        g = np.gradient(h, xs)
        k = 0.5 + (n1 - n2) * 3.8 + np.clip(g, -1, 1)[None, :] * 0.34 * tilt
        k = smooth(0.25, 0.75, k)
        c = ramp([dark, light], k)
        if snow:
            top = max(1.0, y1 - h.min())
            line_ = top * snowy + (n1 - 0.5) * 13
            m = smooth(line_ + 0.8, line_ - 0.8, Y - h.min())[..., None]
            c = c * (1 - m) + ramp([snow[1], snow[0]], k) * m
        if base is not None:
            t = smooth(0.1, 1, dep / max(1.0, y1 - h.min()))[..., None]
            c = c * (1 - t * 0.85) + col(base) * t * 0.85
        m = smooth(-0.4, 0.4, dep) * (Y < y1) * amount
        self.put(m, c)
        if rim:
            self.put(smooth(1.3, 0.2, np.abs(dep - 0.7)) * (Y < y1) * 0.75, rim)

    def blob(self, cx, cy, rx, ry, cols, rough=0.35, sun=(-0.5, -0.8), seed=0, leaf=2.2, y1=H):
        """a ball of leaves (or a bush, or a rock if rough is small)"""
        s = self.box(cx - rx * 1.3, cy - ry * 1.3, cx + rx * 1.3, cy + ry * 1.3)
        if s is None:
            return
        x, y = X[s], Y[s]
        nx, ny = (x - cx) / rx, (y - cy) / ry
        n = fbm(x / leaf, y / leaf, seed + 7, 3, 0.6) - 0.5
        d = np.hypot(nx, ny) + n * rough * 1.5
        nz = np.sqrt(np.clip(1 - nx * nx - ny * ny, 0, 1))
        k = 0.46 + 0.42 * (nx * sun[0] + ny * sun[1]) + 0.16 * nz + n * rough * 2.1
        self.put_in(s, smooth(1.03, 0.95, d) * (y < y1), ramp(cols, k))

    def trees(self, base, r0, r1, cols, step=6, var=3, y1=HZ, rows=2, seed=0, leaf=2.2):
        """the edge of a wood, in front of something"""
        for k in range(rows):
            x = LEFT - 10 + self.r.uniform(0, step)
            while x < W + 14:
                r = self.r.uniform(r0, r1)
                yb = base + k * (r1 * 0.5) + self.r.uniform(-var, var)
                self.blob(x, yb, r, r * 0.95, cols, 0.42, seed=seed + int(x * 7) % 97, y1=y1, leaf=leaf)
                x += step * self.r.uniform(0.6, 1.4)
        dark = cols[0]
        m = smooth(base + 1, base + r1 * 1.3, Y) * (Y < y1)
        self.put(m * 0.6, dark)

    def pine(self, x, yb, h, cols, snow=None, w=0.36):
        s = self.box(x - h * w, yb - h, x + h * w, yb + 1)
        if s is None:
            return
        px, py = X[s], Y[s]
        t = (py - (yb - h)) / h
        tier = (t * 4.6) % 1
        half = h * w * (0.1 + 0.62 * t + 0.34 * tier * (0.35 + t)) * (t > 0)
        n = fbm(px / 1.4, py / 1.4, int(x) + 3, 2) - 0.5
        m = smooth(0.5, -0.5, np.abs(px - x) - half + n * 2) * (t < 1) * (t > 0)
        k = 0.55 - (px - x) / (h * w) * 0.5 - tier * 0.35 + n * 0.6
        self.put_in(s, m, ramp(cols, k))
        if snow:
            self.put_in(s, m * smooth(0.45, 0.2, tier + n * 0.9 + (px - x) / (h * w) * 0.35), snow)

    def trunk(self, x, y0, y1, w, cols, lean=0.0, seed=0, flare=0.5):
        s = self.box(x - w * 2.5 - abs(lean) * (y1 - y0), y0, x + w * 2.5 + abs(lean) * (y1 - y0), y1)
        if s is None:
            return
        px, py = X[s], Y[s]
        t = (py - y0) / (y1 - y0)
        cx = x + lean * (y1 - py)
        half = w * (0.8 + 0.2 * t + flare * np.clip(t - 0.8, 0, 1) ** 2 * 18)
        u = (px - cx) / half
        n = fbm(px / 1.1 + seed, py / 7.0, seed + 11, 3) - 0.5
        self.put_in(s, smooth(1.04, 0.92, np.abs(u)) * (py < y1), ramp(cols, 0.62 - u * 0.45 + n * 0.9))

    def palm(self, x, yb, h, lean, cols, trunk=None, size=11, rim=None):
        trunk = trunk or cols
        ts = np.linspace(0, 1, 40)
        cx = x + lean * ts ** 1.7
        for t, u in zip(ts, cx):
            s = self.box(u - 2, yb - h * t - 1, u + 2, yb - h * t + 1)
            if s:
                self.put_in(s, smooth(1.5 - t * 0.6, 0.8 - t * 0.4, np.hypot(X[s] - u, (Y[s] - yb + h * t) * 0.8)), mix(trunk[0], trunk[-1], 0.35 + 0.4 * (int(t * 14) % 2)))
        tx, ty = x + lean, yb - h
        for i, a in enumerate((-2.9, -2.35, -1.75, -1.2, -0.7, -0.15, 0.3, 3.4)):
            le = size * (1.05 if i % 2 else 0.9)
            for t in np.linspace(0, 1, 26):
                px = tx + np.cos(a) * le * t
                py = ty + np.sin(a) * le * t * 0.75 + 7.5 * (le / 11) * t * t
                wd = 1.9 * (le / 11) * np.sin(np.pi * min(1, t * 0.9 + 0.1)) + 0.25
                s = self.box(px - 3, py - 1, px + 3, py + 4)
                if s:
                    self.put_in(s, smooth(1, 0.6, np.hypot((X[s] - px) / 0.9, (Y[s] - py - wd * 0.5) / (wd + 0.2))), mix(cols[0], cols[-1], 0.25 + 0.75 * (1 - t) * (0.5 + 0.5 * (i % 2))))

    def sea(self, y0, y1, cols, glint='ffffff', sunx=None, power=1.0, seed=2):
        d = np.clip((Y - y0) / (y1 - y0), 0, 1)
        m = (Y >= y0) * (Y < y1)
        v = noise(X / (4 + d * 22) + seed * 7, Y * (2.6 - d * 1.2), self.seed + seed)
        self.put(m, ramp(cols, d + (v - 0.5) * 0.35))
        g = smooth(0.78, 0.92, v) * 0.4
        if sunx is not None:
            wd = 5 + d * 16
            g = g + smooth(0.42, 0.72, noise(X / 3.2, Y * 1.7, self.seed + seed + 1)) * np.exp(-((X - sunx) / wd) ** 2) * 1.0
        self.put(m * np.clip(g * power, 0, 1), glint)

    # ------------------------------------------------------------- ground
    def depth(self, hz=HZ):
        """world coordinates of the ground: u to the right, z away from us"""
        t = np.clip(Y - hz, 0, None) + 5.0
        z = 560.0 / t
        return (X - 120) * z / 14.0, z * 5.5, np.clip((Y - hz) / (H - hz), 0, 1)

    def ground(self, cols, hz=HZ, patch=0.5, size=9.0, grain=0.14, haze=None, seed=0):
        """cols: dark ... light. haze: the colour far away"""
        u, z, t = self.depth(hz)
        n = fbm(u / size, z / size, self.seed + 20 + seed, 4, 0.55)
        fine = fbm(X / (1.1 + t * 1.3), Y / (0.6 + t * 0.7), self.seed + 30 + seed, 2) - 0.5
        k = 0.5 + (n - 0.5) * 2.2 * patch + fine * grain * 2
        c = ramp(cols, k)
        if haze is not None:
            m = (smooth(0.42, 0, t) * 0.75)[..., None]
            c = c * (1 - m) + col(haze) * m
        self.put((Y >= hz) * 1.0, c)

    def near(self, c='000000', power=0.4, y0=74):
        self.shade(smooth(y0, H + 16, Y) * power, c)

    def puddles(self, c, light, amount=0.5, size=7.0, seed=4, hz=HZ):
        u, z, t = self.depth(hz)
        n = fbm(u / size, z / size * 1.5, self.seed + seed, 3, 0.45)
        m = smooth(1 - amount - 0.012, 1 - amount + 0.012, n) * (Y > hz + 1)
        self.put(m, ramp([c, light], smooth(0.1, 0.9, 0.5 + (n - 1 + amount) * -6 + fbm(X / 14, Y / 2, 5, 2) * 0.7)))
        self.put(smooth(0.02, 0.004, np.abs(n - 1 + amount)) * (Y > hz + 1) * 0.6, light)
        return m

    def glowing(self, hot, core, amount=0.03, size=6.0, seed=6, hz=HZ, power=1.0):
        """cracks with light in them"""
        u, z, t = self.depth(hz)
        n = np.abs(fbm(u / size, z / size, self.seed + seed, 4, 0.55) - 0.5)
        m = (Y > hz) * (0.35 + 0.65 * t)
        self.light(smooth(amount * 3.2, 0, n) * m * 0.9 * power, hot)
        self.put(smooth(amount * 1.15, amount * 0.45, n) * m, hot)
        self.put(smooth(amount * 0.5, amount * 0.15, n) * m, core)

    def grid(self, c, tile=16.0, width=0.045, power=0.5, hz=HZ, alt=None, alt_power=0.25, rot=False, lit=None):
        """tiles that run away from us"""
        t = np.clip(Y - hz, 0, None) + 20.0
        u, z = (X - 120) * 68 / t / tile * 1.15, 5000.0 / t / tile * 1.15
        if rot:
            u, z = (u + z) * 0.72, (u - z) * 0.72
        m = (Y > hz)
        if alt is not None:
            self.put(m * (((np.floor(u) + np.floor(z)) % 2) > 0) * alt_power, alt)
        pix = 68 / t / tile * 1.15
        fu, fz = np.abs(u - np.round(u)), np.abs(z - np.round(z))
        w = width + 0
        a = np.maximum(smooth(w + pix * 0.7, w, fu), smooth(w + 5000 / t ** 2 / tile * 1.3, w, fz))
        if lit is not None:
            self.put(m * np.maximum(smooth(w * 2 + pix, w, np.abs(fu - w * 2)), 0) * power * 0.5, lit)
        self.put(m * a * power * smooth(hz, hz + 9, Y), c)

    def planks(self, cols, dark, hz=HZ, n=20, seed=0):
        t = np.clip(Y - hz, 0, None) + 20.0
        u = (X - 120) / t * n / 3.0
        i = np.floor(u)
        z = 1500.0 / t
        seg = np.floor(z / 14 + _hash(i, i * 0, 3) * 7)
        v = _hash(i, seg, self.seed + seed)
        grain_ = fbm(u * 5, z / 5, self.seed + 2, 3)
        self.put((Y > hz) * 1.0, ramp(cols, 0.15 + v * 0.55 + grain_ * 0.35))
        pix = n / 3.0 / t
        self.put((Y > hz) * smooth(0.02 + pix, 0.01, np.abs(u - np.round(u))) * 0.6, dark)
        zz = z / 14 + _hash(i, i * 0, 3) * 7
        self.put((Y > hz) * smooth(0.02 + 1500 / t ** 2 / 14, 0.0, np.abs(zz - np.round(zz))) * 0.4, dark)

    def blades(self, n, cols, h=5.0, hz=HZ + 2, y1=H + 4, seed=0, lean=0.25, spread=3):
        """grass: small far away, tall near us"""
        pts = sorted((hz + (y1 - hz) * self.r.uniform(0, 1) ** 0.75, self.r.uniform(LEFT, W)) for _ in range(n))
        for y, x in pts:
            k = 0.35 + 0.65 * (y - hz) / (H - hz)
            for j in range(spread):
                hh = h * k * self.r.uniform(0.6, 1.25)
                ln = self.r.uniform(-lean, lean) * hh + (j - spread / 2 + 0.5) * hh * 0.28
                bx = x + (j - spread / 2) * 1.0 * k
                s = self.box(min(bx, bx + ln), y - hh, max(bx, bx + ln), y, 1.5)
                if s is None:
                    continue
                t = np.clip((y - Y[s]) / hh, 0, 1)
                cx = bx + ln * t * t
                self.put_in(s, smooth(0.95 * (1 - t * 0.75) * max(0.7, k), 0.2, np.abs(X[s] - cx)) * (Y[s] < y) * (Y[s] > y - hh), ramp(cols, t))

    def dots(self, n, cols, r=(0.6, 1.3), y0=HZ + 3, y1=H, shape=1.0, glow=0.0, persp=True, a=1.0):
        """flowers, pebbles, snow, lights"""
        for _ in range(n):
            x, y = self.r.uniform(LEFT, W), self.r.uniform(y0, y1)
            k = (0.45 + 0.55 * (y - y0) / max(1, y1 - y0)) if persp else 1
            rr = self.r.uniform(*r) * k
            c = cols[self.r.randint(len(cols))]
            s = self.box(x, y, x, y, rr * (6 if glow else 1.5) + 1)
            if s is None:
                continue
            d = np.hypot(X[s] - x, (Y[s] - y) / shape)
            if glow:
                m = (np.exp(-d / (rr * 1.6)) * glow)[..., None]
                self.a[s] = 1 - (1 - self.a[s]) * np.exp(-m * col(c))
            self.put_in(s, smooth(rr + 0.3, rr - 0.3, d) * a, c)

    def rock(self, cx, cy, rx, ry, cols, seed=0):
        """a boulder with faces, it stands on cy"""
        s = self.box(cx - rx * 1.4, cy - ry * 1.3, cx + rx * 1.6, cy + 2)
        if s is None:
            return
        x, y = X[s], Y[s]
        self.put_in(s, np.exp(-((x - cx - rx * 0.25) / rx) ** 2 * 2 - ((y - cy) / 1.8) ** 2) * 0.5, '000000')
        a = np.arctan2(cy - y, x - cx)
        edge = 0.84 + 0.3 * (noise(a * 2.3 + seed, a * 0 + seed, seed) - 0.3)
        d = np.hypot((x - cx) / rx, (cy - y) / ry) / edge
        f = _facets((x - cx) / rx, (cy - y) / ry, seed)
        self.put_in(s, smooth(1.04, 0.97, d) * (y <= cy), ramp(cols, f))

    def crystal(self, x, yb, h, w, lean, cols, glow=None):
        """cols: dark, middle, light, white"""
        s = self.box(x - w - abs(lean) - 8, yb - h - 8, x + w + abs(lean) + 8, yb + 1)
        if s is None:
            return
        px, py = X[s], Y[s]
        t = (yb - py) / h
        cx = x + lean * t
        half = w * np.where(t < 0.72, 0.72 + 0.28 * t / 0.72, np.clip((1 - t) / 0.28, 0, 1))
        u = (px - cx) / np.maximum(half, 0.01)
        m = smooth(1.06, 0.94, np.abs(u)) * (t >= 0) * (t <= 1)
        if glow:
            d = np.maximum(np.abs(px - cx) - half, 0) + np.maximum(t - 1, 0) * h
            g = (np.exp(-d / 3.0) * 0.55 * (t >= 0))[..., None]
            self.a[s] = 1 - (1 - self.a[s]) * np.exp(-g * col(glow))
        k = np.where(u < -0.3, 0.72, np.where(u < 0.35, 0.5, 0.16)) + t * 0.22
        k = np.where((t > 0.72) & (u < 0.35), k + 0.16, k)
        self.put_in(s, m, ramp(cols, k))
        self.put_in(s, smooth(0.14, 0.02, np.abs(u + 0.3)) * m * 0.8, cols[-1])

    def column(self, x, y0, y1, w, cols, cap=True, flutes=3, broken=0, band=None):
        s = self.box(x - w * 1.6, y0, x + w * 1.6, y1)
        if s is None:
            return
        px, py = X[s], Y[s]
        u = (px - x) / w
        top = y0 + (broken * (0.5 + 0.5 * np.sin(px * 1.9 + x)) if broken else 0)
        k = 0.66 - u * 0.5 - 0.16 * np.abs(np.sin((u + 1) * np.pi * flutes / 2)) ** 3
        self.put_in(s, smooth(1.03, 0.94, np.abs(u)) * (py > top), ramp(cols, k))
        ends = ([(y0, y0 + w * 0.8)] if cap and not broken else []) + [(y1 - w * 0.7, y1)]
        for a, b in ends:
            v = (px - x) / (w * 1.4)
            self.put_in(s, smooth(1.03, 0.94, np.abs(v)) * (py >= a) * (py <= b), ramp(cols, 0.8 - v * 0.45 - (py - a) / (b - a) * 0.3))
        if band is not None:
            self.put_in(s, smooth(1.03, 0.94, np.abs(u)) * (np.abs(py - (y0 + (y1 - y0) * 0.35)) < 0.8), band)

    def rect(self, x0, y0, x1, y1, c, r=0.0, a=1.0):
        dx = np.maximum(np.maximum(x0 + r - X, X - x1 + r), 0)
        dy = np.maximum(np.maximum(y0 + r - Y, Y - y1 + r), 0)
        if r:
            self.put(smooth(r + 0.3, r - 0.3, np.hypot(dx, dy)) * a, c)
        else:
            self.put(((dx + dy) == 0) * a, c)

    def bits(self, rows, cx, cy, size, c, glow=None, hi=None):
        """a symbol from a 9x9 pattern, with round dots"""
        x0, y0 = cx - 4.5 * size, cy - 4.5 * size
        m = np.zeros(X.shape)
        mh = np.zeros(X.shape)
        i, j = np.floor((X - x0) / size).astype(int), np.floor((Y - y0) / size).astype(int)
        ok = (i >= 0) & (i < 9) & (j >= 0) & (j < 9)
        tab = np.array([[1 if ch == '#' else 2 if ch == '+' else 0 for ch in r.ljust(9, '.')[:9]] for r in rows])
        v = np.where(ok, tab[np.clip(j, 0, 8), np.clip(i, 0, 8)], 0)
        if glow:
            d = np.hypot(X - cx, Y - cy)
            self.light(np.exp(-(d / (size * 8)) ** 2) * 0.8, glow)
        m, mh = (v == 1) * 1.0, (v == 2) * 1.0
        self.put(m, c)
        self.put(mh, hi or c)

    def motes(self, n, c, y0=4, y1=H - 6, r=(0.5, 1.0), glow=0.7):
        self.dots(n, [c] if isinstance(c, str) else c, r, y0, y1, 1, glow, False)

    def grade(self, tint=None, contrast=1.06, sat=1.08):
        """the last look at the whole picture"""
        g = self.a.mean(axis=2, keepdims=True)
        self.a = g + (self.a - g) * sat
        self.a = (self.a - 0.5) * contrast + 0.5
        if tint is not None:
            self.a = self.a * (0.82 + 0.18 * 2 * col(tint))
        self.a = np.clip(self.a, 0, 1)

    def small(self):
        a = self.a.reshape(H, SS, PW, SS, 3).mean(axis=(1, 3))
        out = a[:, -LEFT:].copy()
        t = np.linspace(0, 1, -LEFT + 1)[1:][None, :, None]
        out[:, W + LEFT:] = out[:, W + LEFT:] * (1 - t) + a[:, :-LEFT] * t     # only seen while the battle slides in
        return out


def _facets(x, y, seed):
    r = np.random.RandomState(seed + 3)
    best, val = None, None
    for _ in range(9):
        px, py, v = r.uniform(-1, 1), r.uniform(0, 1), 0
        v = 0.45 - px * 0.34 + py * 0.36 + r.uniform(-0.14, 0.14)
        d = (x - px) ** 2 + (y - py) ** 2
        if best is None:
            best, val = d, np.full(x.shape, v)
        else:
            val = np.where(d < best, v, val)
            best = np.minimum(best, d)
    return val


# --------------------------------------------------------------- platforms
def platform(c, cx, cy, rx, ry, st):
    """what the Pokemon stand on"""
    kind = st['kind']
    a = np.arctan2((Y - cy) / ry, (X - cx) / rx)
    wob = st.get('wob', 0.0)
    nx, ny = (X - cx) / rx, (Y - cy) / ry
    e = np.hypot(nx, ny) * (1 + wob * (fbm(np.cos(a) * 2.2 + 5, np.sin(a) * 2.2 + 5, int(cx), 3) - 0.5) * 2)
    low = Y > HZ - 1
    th = st.get('thick', 3.0)
    eb = np.hypot(nx, (Y - cy - th) / ry) * (1 + wob * (fbm(np.cos(a) * 2.2 + 5, np.sin(a) * 2.2 + 5, int(cx), 3) - 0.5) * 2)
    below = np.hypot(nx - 0.03, (Y - cy - th - 2.5) / (ry + 2.5))
    shadow = st.get('shadow', 0.45)
    if shadow:
        c.shade(smooth(1.12, 0.82, below) * shadow * low * smooth(cy - 1, cy + 7, Y), st.get('shadowc', '000000'))
    if kind == 'water':
        u = 1 + 0.02 * np.sin(a * 9)
        c.put(smooth(1.02, 0.9, e) * 0.35 * low, st['top'][-1])
        for r0, w, p in ((0.95, 0.035, 0.95), (0.74, 0.03, 0.6), (0.5, 0.03, 0.4)):
            c.put(smooth(w * 1.6, w * 0.4, np.abs(e * u - r0)) * p * low * (0.55 + 0.45 * np.sin(a * 3 + r0 * 20)), st['top'][-1])
        return
    if kind == 'cloud':
        r = np.random.RandomState(int(cx))
        for i in range(46):
            an = r.uniform(0, 2 * np.pi)
            rr = np.sqrt(r.uniform(0.25, 1))
            px, py = cx + np.cos(an) * rx * rr * 0.9, cy + np.sin(an) * ry * rr * 0.75 + 2
            if py > HZ + 2:
                c.blob(px, py, r.uniform(7, 13), r.uniform(4, 6.5), st['top'], 0.16, seed=i)
        c.put(smooth(0.9, 0.3, e) * 0.75 * low, st['top'][-1])
        return
    side = st['side']
    body = (eb <= 1) | ((e <= 1))
    m = smooth(1.02, 0.985, np.where(Y > cy, np.minimum(e, eb), e)) * low
    k = 0.55 - nx * 0.5 + (fbm(X / 3, Y / 5, 4, 2) - 0.5) * st.get('rough', 0.3)
    c.put(m, ramp(side, k))
    top = smooth(1.015, 0.975, e) * low
    tex = fbm(X / st.get('tsize', 5.0), Y / st.get('tsize', 5.0) * 2.6, 9, 4, 0.55) - 0.5
    fine = fbm(X / 1.1, Y / 0.8, 12, 2) - 0.5
    lum = 0.56 - 0.2 * nx - 0.3 * ny + tex * st.get('tex', 0.5) + fine * st.get('grain', 0.15)
    c.put(top, ramp(st['top'], lum))
    if st.get('hex'):       # plates of an arena
        an = (a / (2 * np.pi) * st['hex']) % 1
        seam = smooth(0.03 / np.maximum(e, 0.25), 0.008, np.minimum(an, 1 - an)) * (e > 0.42) * (e < 0.93)
        c.put(top * seam * 0.45, st['side'][0])
        c.put(top * smooth(0.025, 0.008, np.abs(e - 0.42)) * 0.45, st['side'][0])
    if st.get('glow'):
        g = st['glow']
        for r0, w, p in st.get('rings', ((0.8, 0.03, 1.0),)):
            c.light(np.exp(-np.abs(e - r0) / 0.07) * p * 0.55 * top, g)
            dash = 1.0
            if st.get('dash'):
                dash = smooth(0.06, 0.1, np.abs(((a / (2 * np.pi) * st['dash']) % 1) - 0.5))
            c.put(smooth(w * 1.5, w * 0.6, np.abs(e - r0)) * p * top * dash, st.get('ring', g))
        c.light(smooth(2.2, 0.3, np.abs(Y - cy - th * 0.6 - ry * np.sqrt(np.clip(1 - nx ** 2, 0, 1)))) * (Y > cy) * (np.abs(nx) < 0.97) * low * 0.9, g)
    if st.get('spots'):
        r = np.random.RandomState(int(cx) + 1)
        for _ in range(st['spots'][1]):
            an, rr = r.uniform(0, 2 * np.pi), np.sqrt(r.uniform(0, 0.8))
            px, py = cx + np.cos(an) * rx * rr, cy + np.sin(an) * ry * rr
            sc = st['spots'][0][r.randint(len(st['spots'][0]))]
            s = c.box(px, py, px, py, 3)
            if s and py > HZ + 1:
                c.put_in(s, smooth(1.0, 0.5, np.hypot((X[s] - px) / 1.3, (Y[s] - py) / 0.7)), sc)
    if st.get('cracks'):
        hot, n = st['cracks']
        v = np.abs(fbm(X / 11, Y / 5, 31, 4, 0.55) - 0.5)
        c.put(smooth(0.022, 0.006, v) * top * n, hot)
    # the light on the edge towards the sky, and the dark line where it touches the ground
    c.put(smooth(0.05, 0.015, np.abs(e - 0.965)) * low * (0.25 + 0.75 * smooth(-0.3, 0.9, ny)) * st.get('rimp', 0.8), st['rim'])
    c.shade(smooth(0.05, 0.01, np.abs(eb - 1.0)) * smooth(cy + 1, cy + 6, Y) * low * 0.55)
    if st.get('tuft'):
        r = np.random.RandomState(int(cx) + 7)
        keep, c.r = c.r, r
        for i in range(int(rx * 3.4)):
            an = r.uniform(0, 2 * np.pi)
            px, py = cx + np.cos(an) * rx * 0.985, cy + np.sin(an) * ry * 0.985
            down = np.sin(an) > 0
            hh = r.uniform(2.0, 4.6) * (1.15 if down else 0.8)
            y0 = py + (th * 0.75 + 1 if down else 0.5)
            if y0 - hh < HZ - 2:
                hh = max(0.5, y0 - HZ + 2)
            s = c.box(px - 2, y0 - hh, px + 2, y0, 1)
            if s is None:
                continue
            t = np.clip((y0 - Y[s]) / hh, 0, 1)
            ln = r.uniform(-1.3, 1.3)
            c.put_in(s, smooth(0.95, 0.2, np.abs(X[s] - px - ln * t * t) + t * 0.45) * (Y[s] <= y0) * (Y[s] >= y0 - hh), ramp(st['tuft'], t))
        c.r = keep
