"""Tourmaline: a shape renderer for original Pokemon pixel art (second generation).

A figure is a list of parts, back to front, in a 64x64 design space. Every part is drawn at
four times the resolution, shaded with hard cel tones (a crescent shadow away from the light
at the top left, a rim of light on the lit side) and then reduced by majority vote, which
gives clean pixel edges. Contours are coloured: the darkest tone of the material on the lit
side and between parts, the outline colour below. Eyes and other details are stamped as
single pixels at the end.
"""
import copy
import math
from PIL import Image

OUTLINE = 1
SS = 4


# ---------------------------------------------------------------- geometry
def spline(pts, closed=True, n=6):
    """Catmull-Rom curve through the points."""
    out = []
    m = len(pts)
    rng = range(m) if closed else range(m - 1)
    for i in rng:
        if closed:
            p0, p1, p2, p3 = pts[(i - 1) % m], pts[i], pts[(i + 1) % m], pts[(i + 2) % m]
        else:
            p0, p1, p2, p3 = pts[max(0, i - 1)], pts[i], pts[i + 1], pts[min(m - 1, i + 2)]
        for k in range(n):
            t = k / n
            out.append(tuple(0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3)
                             for a, b, c, d in zip(p0, p1, p2, p3)))
    if not closed:
        out.append(tuple(pts[-1]))
    return out


def leafpts(x, y, ang, length, width, bend=0.0, peak=0.45, n=10):
    a = math.radians(ang)
    dx, dy = math.sin(a), -math.cos(a)
    px, py = -dy, dx
    l, r = [], []
    e = math.log(0.5) / math.log(peak)
    for i in range(n + 1):
        t = i / n
        w = width / 2 * max(0.0, math.sin(math.pi * t ** e))
        b = bend * length * t * t
        cx, cy = x + dx * length * t + px * b, y + dy * length * t + py * b
        l.append((cx + px * w, cy + py * w))
        r.append((cx - px * w, cy - py * w))
    return l + r[::-1]


class Part:
    def __init__(self, polys, mat, tag=None, sep=True, flat=None, pat=None, depth=1.0, rim=True, group=None):
        self.polys, self.mat, self.tag, self.sep = polys, mat, tag, sep
        self.flat, self.pat, self.depth, self.rim, self.group = flat, pat, depth, rim, group
        self.px = None


def B(pts, mat, **k):
    """A smooth blob through points."""
    return Part([spline(pts)], mat, **k)


def G(pts, mat, **k):
    """A polygon with hard corners."""
    return Part([list(pts)], mat, **k)


def E(cx, cy, rx, ry, mat, rot=0, **k):
    r = math.radians(rot)
    pts = []
    for i in range(28):
        a = 2 * math.pi * i / 28
        u, v = rx * math.cos(a), ry * math.sin(a)
        pts.append((cx + u * math.cos(r) - v * math.sin(r), cy + u * math.sin(r) + v * math.cos(r)))
    return Part([pts], mat, **k)


def F(x, y, ang, length, width, mat, bend=0.0, peak=0.45, **k):
    """A leaf, spike or tuft."""
    return Part([leafpts(x, y, ang, length, width, bend, peak)], mat, **k)


def T(pts, mat, **k):
    """A tapering tube along (x, y, radius)."""
    c = spline(pts, closed=False, n=5)
    polys = []
    for (x0, y0, r0), (x1, y1, r1) in zip(c, c[1:]):
        d = math.hypot(x1 - x0, y1 - y0) or 1e-6
        nx, ny = -(y1 - y0) / d, (x1 - x0) / d
        polys.append([(x0 + nx * r0, y0 + ny * r0), (x1 + nx * r1, y1 + ny * r1), (x1 - nx * r1, y1 - ny * r1), (x0 - nx * r0, y0 - ny * r0)])
    for x, y, r in c:
        r = max(r, 0.05)
        polys.append([(x + r * math.cos(a * math.pi / 6), y + r * math.sin(a * math.pi / 6)) for a in range(12)])
    return Part(polys, mat, **k)


def S(cells, tag='face'):
    """Pixels stamped at native resolution: {(x, y): palette index}; only used at scale 1."""
    p = Part([], None, tag=tag)
    p.px = dict(cells)
    return p


def stamp(x, y, rows, key, tag='face', flip=False):
    c = {}
    for j, r in enumerate(rows):
        if flip:
            r = r[::-1]
        for i, ch in enumerate(r):
            if ch in key:
                c[(x + i, y + j)] = key[ch]
    return S(c, tag)


def shift(parts, dx, dy, tags=None):
    out = []
    for p in parts:
        if tags is not None and p.tag not in tags:
            out.append(p)
            continue
        q = copy.copy(p)
        q.polys = [[(x + dx, y + dy) for x, y in poly] for poly in p.polys]
        if p.px is not None:
            q.px = {(x + int(round(dx)), y + int(round(dy))): c for (x, y), c in p.px.items()}
        out.append(q)
    return out


# ---------------------------------------------------------------- rendering
def fill(polys, W, H):
    """Scanline union of polygons; returns rows of bytearrays."""
    rows = {}
    for poly in polys:
        ys = [p[1] for p in poly]
        for y in range(max(0, int(min(ys))), min(H - 1, int(max(ys)) + 1) + 1):
            yc = y + 0.5
            xs = []
            for (x0, y0), (x1, y1) in zip(poly, poly[1:] + poly[:1]):
                if (y0 <= yc) != (y1 <= yc):
                    xs.append(x0 + (yc - y0) * (x1 - x0) / (y1 - y0))
            xs.sort()
            for a, b in zip(xs[::2], xs[1::2]):
                i, j = max(0, math.ceil(a - 0.5)), min(W, math.floor(b - 0.5) + 1)
                if i < j:
                    r = rows.get(y)
                    if r is None:
                        r = rows[y] = bytearray(W)
                    r[i:j] = b'\x01' * (j - i)
    return rows


def render(parts, mats, w=64, h=64, s=1.0, ox=0.0, oy=0.0, flip=False, skip=(), px=True, line=True):
    W, H = w * SS, h * SS
    own = [[-1] * W for _ in range(H)]
    ton = [bytearray(W) for _ in range(H)]
    use = [p for p in parts if p.tag not in skip]
    k = s * SS
    for pi, p in enumerate(use):
        if not p.polys:
            continue
        if flip:
            polys = [[((64 - x) * k + ox * SS, y * k + oy * SS) for x, y in poly] for poly in p.polys]
        else:
            polys = [[(x * k + ox * SS, y * k + oy * SS) for x, y in poly] for poly in p.polys]
        rows = fill(polys, W, H)
        if not rows:
            continue
        n = sum(sum(r) for r in rows.values())
        ymin, ymax = min(rows), max(rows)
        # a typical thickness: the area divided by the longer side
        xmin = min(r.index(1) for r in rows.values()); xmax = max(r.rindex(1) for r in rows.values())
        th = min(n / max(xmax - xmin + 1, ymax - ymin + 1), 26 * s * 1.3)
        d = th * 0.34 * p.depth
        sh = (max(1, round(d * 0.55)), max(1, round(d)))        # shadow offset
        dp = (max(1, round(d * 0.22)), max(1, round(d * 0.42)))  # deep shadow
        hl = (max(1, round(d * 0.45)), max(1, round(d * 0.55)))
        empty = bytearray(W)
        ramp = mats[p.mat] if p.mat else [0]
        nr = len(ramp)
        for y, r in rows.items():
            r1 = rows.get(y + sh[1], empty)
            r2 = rows.get(y + dp[1], empty)
            r3 = rows.get(y - hl[1], empty)
            o, tn = own[y], ton[y]
            for x in range(r.index(1), r.rindex(1) + 1):
                if not r[x]:
                    continue
                if p.flat is not None:
                    c = p.flat
                else:
                    x1 = x + sh[0]; x2 = x + dp[0]; x3 = x - hl[0]
                    if not (x2 < W and r2[x2]):
                        t = 0
                    elif not (x1 < W and r1[x1]):
                        t = 1
                    elif p.rim and not (x3 >= 0 and r3[x3]):
                        t = 3
                    else:
                        t = 2
                    rp, m = ramp, nr
                    if p.pat:
                        fx = (x + 0.5 - ox * SS) / k
                        if flip:
                            fx = 64 - fx
                        alt = p.pat(fx, (y + 0.5 - oy * SS) / k)
                        if alt is not None:
                            rp = mats[alt]; m = len(rp)
                    if m == 1:
                        c = rp[0]
                    elif m == 2:
                        c = rp[0] if t <= 1 else rp[1]
                    elif m == 3:
                        c = rp[(0, 0, 1, 2)[t]]
                    else:
                        c = rp[t]
                o[x] = pi
                tn[x] = c
    # reduce by majority
    idx = [[0] * w for _ in range(h)]
    owner = [[-1] * w for _ in range(h)]
    need = SS * SS * 0.5
    for y in range(h):
        for x in range(w):
            cnt = {}
            tot = 0
            for j in range(y * SS, y * SS + SS):
                oj, tj = own[j], ton[j]
                for i in range(x * SS, x * SS + SS):
                    if oj[i] >= 0:
                        tot += 1
                        q = (oj[i], tj[i])
                        cnt[q] = cnt.get(q, 0) + 1
            if tot >= need:
                po = {}
                for (o, c), v in cnt.items():
                    po[o] = po.get(o, 0) + v
                bo = max(po, key=lambda o: (po[o], o))
                bc = max((v, c) for (o, c), v in cnt.items() if o == bo)[1]
                idx[y][x], owner[y][x] = bc, bo
    if line:
        out = [r[:] for r in idx]
        for y in range(h):
            for x in range(w):
                o = owner[y][x]
                if o < 0:
                    continue
                p = use[o]
                edge = None
                for dx, dy in ((0, 1), (1, 0), (-1, 0), (0, -1)):
                    xx, yy = x + dx, y + dy
                    if yy >= h:
                        continue
                    if not (0 <= xx < w and yy >= 0) or idx[yy][xx] == 0:
                        edge = 'low' if (dx, dy) in ((0, 1), (1, 0)) or edge == 'low' else 'lit'
                if edge:
                    dark = mats[p.mat][0] if p.mat else OUTLINE
                    out[y][x] = OUTLINE if edge == 'low' or len(mats.get(p.mat, [1])) < 3 else mats.get('_' + p.mat, [dark])[0]
                    continue
                if p.flat is not None:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    xx, yy = x + dx, y + dy
                    if 0 <= xx < w and 0 <= yy < h:
                        o2 = owner[yy][xx]
                        if o2 > o and use[o2].sep and use[o2].flat is None and (p.group is None or use[o2].group != p.group):
                            same = use[o2].mat == p.mat
                            out[y][x] = mats.get('_' + p.mat, [mats[p.mat][0]])[0] if same or len(mats[p.mat]) > 2 else mats[p.mat][0]
                            break
        idx = out
    if px and abs(s - 1) < 1e-6 and not flip:
        for p in use:
            if p.px:
                for (x, y), c in p.px.items():
                    xx, yy = int(x + round(ox)), int(y + round(oy))
                    if 0 <= xx < w and 0 <= yy < h:
                        idx[yy][xx] = c
    elif px:
        # reduced sizes: keep the darkest and the most colourful pixel of every detail
        for p in use:
            if p.px and p.tag == 'eye':
                xs = [q[0] for q in p.px]; ys = [q[1] for q in p.px]
                cx, cy = (min(xs) + max(xs) + 1) / 2, (min(ys) + max(ys) + 1) / 2
                if flip:
                    cx = 64 - cx
                xx, yy = int(cx * s + ox), int(cy * s + oy)
                for dy in (-1, 0):
                    if 0 <= xx < w and 0 <= yy + dy < h:
                        idx[yy + dy][xx] = OUTLINE
    return idx


# ---------------------------------------------------------------- helpers
def bbox(g):
    ys = [y for y, r in enumerate(g) if any(r)]
    xs = [x for x in range(len(g[0])) if any(r[x] for r in g)]
    return min(xs), min(ys), max(xs), max(ys)


def fbox(parts, skip=()):
    xs, ys = [], []
    for p in parts:
        if p.tag in skip:
            continue
        for poly in p.polys:
            xs += [q[0] for q in poly]
            ys += [q[1] for q in poly]
    return min(xs), min(ys), max(xs), max(ys)


def blank(w, h):
    return [[0] * w for _ in range(h)]


def paste(dst, src, x, y):
    for j, r in enumerate(src):
        for i, c in enumerate(r):
            if c and 0 <= y + j < len(dst) and 0 <= x + i < len(dst[0]):
                dst[y + j][x + i] = c


def to_image(grid, pal):
    im = Image.new('P', (len(grid[0]), len(grid)))
    im.putdata([c for r in grid for c in r])
    f = [v for c in pal for v in c]
    im.putpalette(f + [0] * (768 - len(f)))
    return im
