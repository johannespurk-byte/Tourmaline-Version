"""Fit a figure into a canvas: front (bottom aligned) and back (larger, cut at the bottom)."""
from sprite_lib import Figure, bbox


def measure(fig_mats, parts):
    big = Figure(fig_mats, 192, 192)
    g = big.render(parts, ox=64, oy=64, skip=('back',))
    x0, y0, x1, y1 = bbox(g)
    return x0 - 64, y0 - 64, x1 - 64, y1 - 64


def front(fig, parts, ground=62, size=64, maxh=None):
    x0, y0, x1, y1 = measure(fig.mats, parts)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    lim = (size - 2) if maxh is None else maxh
    s = min(1.0, lim / h, (size - 2) / w) if size == 64 else min(lim / h, (size - 2) / w)
    cx = (x0 + x1 + 1) / 2
    ox = size / 2 - cx * s
    oy = ground + 1 - (y1 + 1) * s
    return s, ox, oy


def front_grid(fig, parts, **k):
    s, ox, oy = front(fig, parts, **k)
    return fig.render(parts, s=s, ox=ox, oy=oy, skip=('back',))


def back_grid(fig, parts):
    x0, y0, x1, y1 = measure(fig.mats, parts)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    s = min(1.5, 60 / w, 74 / h)
    s = max(s, min(1.0, 62 / h))
    cx = (x0 + x1 + 1) / 2
    ox = 32 - cx * s
    top = 2
    oy = top - y0 * s
    return fig.render(parts, s=s, ox=ox, oy=oy, flip=True, skip=('face', 'front'))


def ow_frames(fig32, parts0, parts1, height):
    """Six 32x32 follower frames: south x2, north x2, west x2."""
    x0, y0, x1, y1 = measure(fig32.mats, parts0)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    s = min(height / h, 30 / w)
    cx = (x0 + x1 + 1) / 2
    ox = 16 - cx * s
    oy = 31 - (y1 + 1) * s
    out = []
    for parts, bob in ((parts0, 0), (parts1, 1)):
        out.append(fig32.render(parts, s=s, ox=ox, oy=oy - bob, skip=('back',)))
    for parts, bob in ((parts0, 0), (parts1, 1)):
        out.append(fig32.render(parts, s=s, ox=ox, oy=oy - bob, skip=('face', 'front')))
    xs = 0.82
    oxs = 16 - cx * s * xs
    for parts, bob in ((parts0, 0), (parts1, 1)):
        out.append(fig32.render(parts, s=s, ox=oxs, oy=oy - bob, skip=('back',), xs=xs, shift={'face': -4}))
    return out


def icon_frames(fig32, parts0, height):
    x0, y0, x1, y1 = measure(fig32.mats, parts0)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    s = min(height / h, 30 / w)
    cx = (x0 + x1 + 1) / 2
    ox = 16 - cx * s
    oy = 30 - (y1 + 1) * s
    return [fig32.render(parts0, s=s, ox=ox, oy=oy, skip=('back',)), fig32.render(parts0, s=s, ox=ox, oy=oy - 1, skip=('back',))]
