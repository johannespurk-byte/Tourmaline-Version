#!/usr/bin/env python3
"""Tourmaline: pixel art for Jukebox Rotom (Electric/Sound).

An arched orange jukebox cabinet with Rotom's face, glowing light tubes in the arch,
a speaker grille, and two teal music-note arms (teal = the Sound type's colour).
Writes graphics/pokemon/rotom/jukebox/. Run from the repository root.
"""
import math, os
from PIL import Image

OUT = 'graphics/pokemon/rotom/jukebox/'
BG, AURA_D, AURA_L, OR_D, BROWN, OR, OR_L, BLACK, WHITE, GRAY, CYAN, YELLOW, GRILLE, GRILLE_D, PINK, EYE = range(16)
PAL = [
    (152, 208, 160), (16, 118, 110), (88, 226, 200), (192, 72, 24), (120, 56, 32), (232, 112, 40),
    (248, 168, 128), (16, 16, 16), (248, 248, 248), (184, 184, 184), (150, 240, 248), (248, 224, 72),
    (72, 72, 80), (40, 40, 48), (240, 96, 184), (40, 150, 200),
]
# shiny: a cool blue-white cabinet with golden notes
SHINY = list(PAL)
SHINY[OR_D], SHINY[BROWN], SHINY[OR], SHINY[OR_L] = (96, 112, 176), (48, 48, 96), (150, 170, 224), (214, 226, 250)
SHINY[AURA_D], SHINY[AURA_L] = (168, 120, 16), (250, 210, 80)
SHINY[EYE] = (200, 60, 120)


class Canvas:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[BG] * w for _ in range(h)]

    def set(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def get(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            return self.px[y][x]
        return BG

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.set(x, y, c)

    def disc(self, cx, cy, r, c, ymax=None, rx=None):
        rx = r if rx is None else rx
        for y in range(int(cy - r - 1), int(cy + r + 2)):
            for x in range(int(cx - rx - 1), int(cx + rx + 2)):
                if ((x + 0.5 - cx) / rx) ** 2 + ((y + 0.5 - cy) / r) ** 2 <= 1.0 and (ymax is None or y <= ymax):
                    self.set(x, y, c)

    def outline(self, inner, color, only_bg=True):
        add = []
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x] != BG:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    if self.get(x + dx, y + dy) in inner:
                        add.append((x, y))
                        break
        for x, y in add:
            self.set(x, y, color)

    def image(self, pal):
        im = Image.new('P', (self.w, self.h))
        im.putdata([c for row in self.px for c in row])
        flat = [v for c in pal for v in c]
        im.putpalette(flat + [0] * (768 - len(flat)))
        return im


def note(cv, x, y, s, flip=False):
    """A teal eighth note with its head at (x, y)."""
    d = -1 if flip else 1
    cv.disc(x, y, 2.2 * s, AURA_L, rx=2.8 * s)
    stem_x = x + int(round(2.2 * s)) * d
    cv.rect(min(stem_x, stem_x + d), int(y - 9 * s), max(stem_x, stem_x + d) - (0 if s > 0.6 else 1), y, AURA_L)
    for i in range(int(4 * s) + 1):
        cv.set(stem_x + (i + 1) * d, int(y - 9 * s) + i, AURA_L)
        cv.set(stem_x + (i + 2) * d, int(y - 9 * s) + i + 1, AURA_L)
    if s > 0.6:
        cv.set(x - 1, y - 1, WHITE)


def bolt(cv, x0, y0, x1, y1):
    """A short electric arm from the cabinet to a note."""
    steps = max(abs(x1 - x0), abs(y1 - y0))
    for i in range(steps + 1):
        t = i / max(1, steps)
        x = round(x0 + (x1 - x0) * t)
        y = round(y0 + (y1 - y0) * t + (1 if (i // 2) % 2 else -1))
        cv.set(x, y, AURA_L)
        cv.set(x, y + 1, AURA_L)


def jukebox(w=64, h=64, s=1.0, ox=0, oy=0, frame=0, view='front'):
    cv = Canvas(w, h)
    S = lambda v: int(round(v * s))
    cx = ox + S(32)
    top = oy + S(13)
    r = S(17)
    acy = top + r          # centre of the arch
    bottom = oy + S(57)
    half = S(17) if view != 'side' else S(11)
    # cabinet: arch + body + plinth
    cv.disc(cx, acy, r, OR, rx=half)
    cv.rect(cx - half, acy, cx + half - 1, bottom - S(3), OR)
    cv.rect(cx - half - S(2), bottom - S(3), cx + half + S(2) - 1, bottom, OR_D)
    # shading: light left edge, dark right edge
    for y in range(h):
        row = [x for x in range(w) if cv.px[y][x] == OR]
        if row:
            for x in row[:max(1, S(3))]:
                cv.set(x, y, OR_L)
            for x in row[-max(1, S(4)):]:
                cv.set(x, y, OR_D)
    # Rotom's spike on top
    for i in range(S(6)):
        for x in range(cx - (S(6) - i) // 2 - 1, cx + (S(6) - i) // 2 + 1):
            cv.set(x, top - i + S(1), OR if x < cx else OR_D)
    if view == 'front':
        # light tubes in the arch (colours cycle with the frame)
        tubes = [YELLOW, PINK, CYAN]
        tubes = tubes[frame % 3:] + tubes[:frame % 3]
        for k, rr in enumerate((r - S(3), r - S(5), r - S(7))):
            for a in range(0, 181, 2):
                ang = math.radians(a)
                x = cx + int(round(math.cos(ang) * rr * half / r))
                y = acy - int(round(math.sin(ang) * rr))
                cv.set(x, y, tubes[k])
                if s >= 1:
                    cv.set(x, y + 1, tubes[k]) if cv.get(x, y + 1) in (OR, OR_L, OR_D) and k == 2 else None
        # the window inside the arch
        cv.disc(cx, acy, r - S(9), GRILLE_D, ymax=acy, rx=(r - S(9)) * half / r)
        # Rotom's face under the arch
        ey = acy + S(3)
        for side in (-1, 1):
            ex = cx + side * S(6)
            cv.rect(ex - S(3), ey - S(2), ex + S(3) - 1, ey + S(2), WHITE)
            cv.rect(ex - S(1) if side < 0 else ex - S(1), ey - S(1), ex + S(1), ey + S(2), EYE)
            if s >= 1:
                cv.set(ex, ey, WHITE)
            # angry brows
            for i in range(S(5)):
                cv.set(ex - side * S(3) + side * i, ey - S(4) + i // 2, BROWN)
                cv.set(ex - side * S(3) + side * i, ey - S(3) + i // 2, BROWN)
        my = ey + S(6)
        cv.rect(cx - S(7), my, cx + S(7) - 1, my + S(3), BLACK)
        for x in range(cx - S(6), cx + S(6), max(2, S(3))):
            cv.rect(x, my, x + max(1, S(2)) - 1, my + max(1, S(1)), WHITE)
            cv.rect(x, my + S(3) - max(1, S(1)) + 1, x + max(1, S(2)) - 1, my + S(3), WHITE)
        # speaker grille
        gy0, gy1 = my + S(6), bottom - S(5)
        cv.rect(cx - S(11), gy0, cx + S(11) - 1, gy1, GRILLE)
        for y in range(gy0 + 1, gy1, 2):
            cv.rect(cx - S(10), y, cx + S(10) - 2, y, GRILLE_D)
        if s >= 1:
            cv.disc(cx, (gy0 + gy1) / 2 + 0.5, S(3), GRAY)
            cv.disc(cx, (gy0 + gy1) / 2 + 0.5, S(1.5), GRILLE_D)
    elif view == 'back':
        # a back panel with vents and a power cord plug
        cv.rect(cx - S(11), acy - S(4), cx + S(11) - 1, bottom - S(6), OR_D)
        for y in range(acy - S(2), bottom - S(7), max(2, S(3))):
            cv.rect(cx - S(9), y, cx + S(9) - 1, y, BROWN)
    else:  # side
        cv.rect(cx - S(3), acy, cx + S(5), bottom - S(6), OR_D)
        cv.rect(cx + S(3), acy + S(2), cx + S(6), acy + S(5), WHITE)
        cv.rect(cx + S(5), acy + S(3), cx + S(6), acy + S(5), EYE)
    cv.outline({OR, OR_L, OR_D, YELLOW, PINK, CYAN, GRILLE, GRILLE_D}, BROWN)
    # the note arms
    bob = (0, -2, 0, 2)[frame % 4] if s >= 1 else (0, -1)[frame % 2]
    if view in ('front', 'back'):
        for side in (-1, 1):
            nx = cx + side * (half + S(9))
            ny = acy + S(10) + bob * (1 if side < 0 else -1)
            bolt(cv, cx + side * (half + S(1)), acy + S(8), nx - side * S(2), ny - S(2))
            note(cv, nx, ny, s, flip=(side < 0))
    else:
        note(cv, cx + half + S(9), acy + S(8) + bob, s)
        bolt(cv, cx + half + S(1), acy + S(7), cx + half + S(7), acy + S(6) + bob)
    # floating music note above
    if s >= 1:
        note(cv, cx + S(14), top + S(2) + bob, 0.7)
    cv.outline({AURA_L}, AURA_D)
    cv.outline({BROWN}, AURA_D)
    return cv


def save_pal(path, pal):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in pal:
            f.write('%d %d %d\n' % c)


def nearest(c, pal):
    return min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(c, pal[i])))


def main():
    os.makedirs(OUT, exist_ok=True)
    # front: two frames stacked
    front = Image.new('P', (64, 128))
    for f in range(2):
        front.paste(jukebox(frame=f).image(PAL), (0, 64 * f))
    front.putpalette([v for c in PAL for v in c] + [0] * 720)
    front.save(OUT + 'anim_front.png')
    jukebox(oy=4, view='back').image(PAL).save(OUT + 'back.png')
    save_pal(OUT + 'normal.pal', PAL)
    save_pal(OUT + 'shiny.pal', SHINY)
    # overworld: down, up, side, each twice (the follower layout of the other Rotom forms)
    ow = Image.new('P', (192, 32))
    views = ['front', 'front', 'back', 'back', 'side', 'side']
    for i, v in enumerate(views):
        ow.paste(jukebox(32, 32, 0.5, ox=0, oy=0, frame=i % 2, view=v).image(PAL), (32 * i, 0))
    ow.putpalette([v for c in PAL for v in c] + [0] * 720)
    ow.save(OUT + 'overworld.png')
    save_pal(OUT + 'overworld_normal.pal', PAL)
    save_pal(OUT + 'overworld_shiny.pal', SHINY)
    # icon: two 32x32 frames, fitted to the icon palette that matches best
    def rd(k):
        out = []
        for l in open('graphics/pokemon/icon_palettes/pal%d.pal' % k).read().split('\n')[3:19]:
            if l.strip():
                out.append(tuple(int(x) for x in l.split()))
        return out
    probe = jukebox(32, 32, 0.5, oy=1)
    used = [c for row in probe.px for c in row if c != BG]
    def err(ip):
        return sum(min(sum((a - b) ** 2 for a, b in zip(PAL[c], ip[i])) for i in range(1, 16)) for c in used)
    best = min(range(6), key=lambda k: err(rd(k)))
    print('icon palette', best)
    ipal = rd(best)
    icon = Image.new('P', (32, 64))
    for f in range(2):
        cv = jukebox(32, 32, 0.5, oy=1, frame=f)
        data = [0 if c == BG else nearest(PAL[c], ipal) for row in cv.px for c in row]
        fr = Image.new('P', (32, 32))
        fr.putdata(data)
        icon.paste(fr, (0, 32 * f))
    icon.putpalette([v for c in ipal for v in c] + [0] * (768 - 3 * len(ipal)))
    icon.save(OUT + 'icon.png')


if __name__ == '__main__':
    main()
