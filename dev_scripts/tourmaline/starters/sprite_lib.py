"""Tourmaline: a small shape renderer for original Pokemon pixel art.

A figure is a list of parts drawn back to front. Every part has a material (a ramp of
palette indices, dark to light) and is shaded as a soft dome: pixels that face the light
(top left) get the light shades. The figure's edge gets the outline colour, and a part
drawn over another gets a dark line on the part below. Details such as eyes and stripes
are flat parts with one fixed palette index.
"""
import math
from collections import deque
from PIL import Image

OUTLINE = 1
LIGHT = (-0.55, -0.65, 0.55)
_ln = math.sqrt(sum(v * v for v in LIGHT))
LIGHT = tuple(v / _ln for v in LIGHT)


def leaf(x, y, ang, length, width, n=10, bend=0.0, tip=1.0):
    """A pointed lens shape from (x, y) along angle `ang` (degrees, 0 = up)."""
    a = math.radians(ang)
    dx, dy = math.sin(a), -math.cos(a)
    px, py = -dy, dx
    pts_l, pts_r = [], []
    for i in range(n + 1):
        t = i / n
        w = width / 2 * math.sin(math.pi * t ** tip) if t < 1 else 0
        b = bend * length * t * t
        cx = x + dx * length * t + px * b
        cy = y + dy * length * t + py * b
        pts_l.append((cx + px * w, cy + py * w))
        pts_r.append((cx - px * w, cy - py * w))
    return pts_l + pts_r[::-1]


class Part:
    def __init__(self, kind, geo, mat, flat=None, tag=None, group=None, pattern=None, sep=True, dome=1.0):
        self.kind, self.geo, self.mat, self.flat = kind, geo, mat, flat
        self.tag, self.group, self.pattern, self.sep, self.dome = tag, group, pattern, sep, dome


def E(cx, cy, rx, ry, mat, rot=0, **k):
    return Part('ell', (cx, cy, rx, ry, rot), mat, **k)


def T(points, mat, **k):
    """A tube through points (x, y, radius)."""
    return Part('tube', points, mat, **k)


def P(points, mat, **k):
    return Part('poly', points, mat, **k)


def L(points, mat, **k):
    """A one pixel line (flat)."""
    return Part('line', points, mat, **k)


def translate(part, dx, dy):
    import copy
    q = copy.copy(part)
    if part.kind == 'ell':
        cx, cy, rx, ry, rot = part.geo
        q.geo = (cx + dx, cy + dy, rx, ry, rot)
    elif part.kind == 'tube':
        q.geo = [(x + dx, y + dy, r) for x, y, r in part.geo]
    else:
        q.geo = [(x + dx, y + dy) for x, y in part.geo]
    return q


def _in_poly(x, y, pts):
    inside = False
    n = len(pts)
    j = n - 1
    for i in range(n):
        xi, yi = pts[i]
        xj, yj = pts[j]
        if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi + 1e-9) + xi:
            inside = not inside
        j = i
    return inside


def _seg(px, py, ax, ay, bx, by):
    vx, vy = bx - ax, by - ay
    l2 = vx * vx + vy * vy
    t = 0 if l2 == 0 else max(0, min(1, ((px - ax) * vx + (py - ay) * vy) / l2))
    qx, qy = ax + vx * t, ay + vy * t
    return math.hypot(px - qx, py - qy), t


class Figure:
    def __init__(self, mats, w=64, h=64):
        self.mats = mats      # name -> list of palette indices, dark to light
        self.w, self.h = w, h

    def raster(self, part, tf):
        """Pixels covered by a part; tf maps figure coords to pixel coords."""
        s, ox, oy, sx = tf
        X = lambda x: ox + (x - 32) * s * sx + 32 * (self.w / 64) if False else ox + x * s * sx
        Y = lambda y: oy + y * s
        cells = {}
        if part.kind == 'ell':
            cx, cy, rx, ry, rot = part.geo
            cx, cy, rx, ry = X(cx), Y(cy), max(0.5, rx * s * abs(sx)), max(0.5, ry * s)
            r = math.radians(rot) * (1 if sx > 0 else -1)
            cr, sr = math.cos(r), math.sin(r)
            R = max(rx, ry) + 1
            for y in range(int(cy - R), int(cy + R) + 2):
                for x in range(int(cx - R), int(cx + R) + 2):
                    dx, dy = x + 0.5 - cx, y + 0.5 - cy
                    u, v = dx * cr + dy * sr, -dx * sr + dy * cr
                    if (u / rx) ** 2 + (v / ry) ** 2 <= 1.0:
                        cells[(x, y)] = 0
        elif part.kind == 'tube':
            pts = [(X(x), Y(y), max(0.45, r * s)) for x, y, r in part.geo]
            seglen = [math.hypot(pts[i + 1][0] - pts[i][0], pts[i + 1][1] - pts[i][1]) for i in range(len(pts) - 1)]
            total = sum(seglen) or 1
            xs = [p[0] for p in pts]; ys = [p[1] for p in pts]; R = max(p[2] for p in pts) + 1
            for y in range(int(min(ys) - R), int(max(ys) + R) + 2):
                for x in range(int(min(xs) - R), int(max(xs) + R) + 2):
                    acc = 0
                    for i in range(len(pts) - 1):
                        (ax, ay, ar), (bx, by, br) = pts[i], pts[i + 1]
                        d, t = _seg(x + 0.5, y + 0.5, ax, ay, bx, by)
                        if d <= ar + (br - ar) * t:
                            cells[(x, y)] = (acc + seglen[i] * t) / total
                            break
                        acc += seglen[i]
        elif part.kind == 'poly':
            pts = [(X(x), Y(y)) for x, y in part.geo]
            xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
            for y in range(int(min(ys)) - 1, int(max(ys)) + 2):
                for x in range(int(min(xs)) - 1, int(max(xs)) + 2):
                    if _in_poly(x + 0.5, y + 0.5, pts):
                        cells[(x, y)] = 0
        elif part.kind == 'line':
            pts = [(X(x), Y(y)) for x, y in part.geo]
            for i in range(len(pts) - 1):
                (ax, ay), (bx, by) = pts[i], pts[i + 1]
                n = int(max(abs(bx - ax), abs(by - ay))) + 1
                for k in range(n + 1):
                    t = k / n
                    cells[(int(ax + (bx - ax) * t), int(ay + (by - ay) * t))] = 0
        return {c: v for c, v in cells.items() if 0 <= c[0] < self.w and 0 <= c[1] < self.h}

    def render(self, parts, s=1.0, ox=0.0, oy=0.0, flip=False, skip=(), xs=1.0, shift=None):
        if flip:
            tf = (s, ox + 64 * s * xs, oy, -xs)
        else:
            tf = (s, ox, oy, xs)
        if shift:
            parts = [translate(p, shift[p.tag], 0) if p.tag in shift else p for p in parts]
        W, H = self.w, self.h
        idx = [[0] * W for _ in range(H)]
        owner = [[-1] * W for _ in range(H)]
        info = []
        for pi, part in enumerate(parts):
            if part.tag in skip:
                info.append(None)
                continue
            cells = self.raster(part, tf)
            info.append(cells)
            if not cells:
                continue
            if part.flat is not None or part.kind == 'line':
                for (x, y), t in cells.items():
                    c = part.flat if part.flat is not None else self.mats[part.mat][0]
                    if callable(c):
                        c = c((x + 0.5 - tf[1]) / (tf[0] * tf[3]), (y + 0.5 - tf[2]) / tf[0], t)
                    if c is None:
                        continue
                    idx[y][x] = c
                    owner[y][x] = pi
                continue
            # soft dome: distance to the part's own edge
            dist = {}
            q = deque()
            for (x, y) in cells:
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    if (x + dx, y + dy) not in cells:
                        dist[(x, y)] = 1
                        q.append((x, y))
                        break
            while q:
                x, y = q.popleft()
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    c = (x + dx, y + dy)
                    if c in cells and c not in dist:
                        dist[c] = dist[(x, y)] + 1
                        q.append(c)
            R = max(dist.values()) if dist else 1
            hgt = {c: math.sqrt(min(1.0, d / max(1.0, R * 0.9))) for c, d in dist.items()}
            ramp_all = self.mats[part.mat]
            for (x, y), t in cells.items():
                hx = hgt.get((x + 1, y), 0) - hgt.get((x - 1, y), 0)
                hy = hgt.get((x, y + 1), 0) - hgt.get((x, y - 1), 0)
                k = max(1.5, R * 0.6) * part.dome
                nx, ny, nz = -hx * k, -hy * k, 1.0
                nl = math.sqrt(nx * nx + ny * ny + nz * nz)
                i = (nx * LIGHT[0] + ny * LIGHT[1] + nz * LIGHT[2]) / nl
                ramp = ramp_all
                if part.pattern:
                    alt = part.pattern((x + 0.5 - tf[1]) / (tf[0] * tf[3]), (y + 0.5 - tf[2]) / tf[0], t)
                    if alt:
                        ramp = self.mats[alt]
                n = len(ramp)
                if n == 1:
                    c = ramp[0]
                elif n == 2:
                    c = ramp[1] if i > 0.62 else ramp[0]
                elif n == 3:
                    c = ramp[2] if i > 0.82 else ramp[1] if i > 0.5 else ramp[0]
                else:
                    c = ramp[3] if i > 0.93 else ramp[2] if i > 0.74 else ramp[1] if i > 0.42 else ramp[0]
                idx[y][x] = c
                owner[y][x] = pi
        # separation lines: a part drawn over another darkens the edge of the part below
        out = [row[:] for row in idx]
        for y in range(H):
            for x in range(W):
                o = owner[y][x]
                if o < 0 or parts[o].flat is not None or parts[o].kind == 'line':
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    xx, yy = x + dx, y + dy
                    if 0 <= xx < W and 0 <= yy < H:
                        o2 = owner[yy][xx]
                        if o2 > o and parts[o2].sep and parts[o2].flat is None and parts[o2].kind != 'line' and \
                                (parts[o2].group is None or parts[o2].group != parts[o].group) and \
                                parts[o2].mat != parts[o].mat:
                            out[y][x] = self.mats[parts[o].mat][0]
                            break
        # outline on the inside of the silhouette
        for y in range(H):
            for x in range(W):
                if idx[y][x] == 0:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    xx, yy = x + dx, y + dy
                    if not (0 <= xx < W and 0 <= yy < H) or idx[yy][xx] == 0:
                        if not (0 <= yy < H) and yy >= H:
                            continue   # a sprite cut at the bottom (back view) gets no outline there
                        out[y][x] = OUTLINE
                        break
        return out


def to_image(grid, pal):
    h, w = len(grid), len(grid[0])
    im = Image.new('P', (w, h))
    im.putdata([c for row in grid for c in row])
    flat = [v for c in pal for v in c]
    im.putpalette(flat + [0] * (768 - len(flat)))
    return im


def paste(dst, src, x, y):
    for yy, row in enumerate(src):
        for xx, c in enumerate(row):
            if c and 0 <= y + yy < len(dst) and 0 <= x + xx < len(dst[0]):
                dst[y + yy][x + xx] = c


def blank(w, h):
    return [[0] * w for _ in range(h)]


def bbox(grid):
    ys = [y for y, row in enumerate(grid) if any(row)]
    xs = [x for x in range(len(grid[0])) if any(row[x] for row in grid)]
    if not ys:
        return 0, 0, 0, 0
    return min(xs), min(ys), max(xs), max(ys)
