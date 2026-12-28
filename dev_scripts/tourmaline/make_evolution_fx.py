#!/usr/bin/env python3
"""Tourmaline: pictures of the evolution scene (src/tourmaline/evolution_fx.c). Run from the main folder.

  graphics/evolution_scene/vortex.png + .bin   a whirl of light: colours 1-15 follow each other along the spiral, the game
                                               moves the palette. Turning it by 180 degrees changes nothing, so half the
                                               tiles are enough; the second layer is the same whirl seen in a mirror.
  graphics/evolution_scene/star.png            four pictures of a star, 16x16"""
import math
import struct
from PIL import Image

CX, CY = 128, 72          # the middle of the whirl in the 256x256 picture (the POKéMON stands at 120, 64)


def value(x, y):
    dx, dy = x + .5 - CX, (y + .5 - CY) * 1.12
    r, a = math.hypot(dx, dy), math.atan2(dy, dx)
    v = 6.2 * math.log(r + 14) + 2 * a / (2 * math.pi) * 15          # two arms
    v += 1.4 * math.sin(4 * a + r / 17)                              # they are a little ragged
    return int(math.floor(v)) % 15 + 1


def main():
    # rows of tiles -9 .. 8 around the middle, 32 columns: the lower half is the upper half turned around
    tiles, where = [], {}
    grid = [[None] * 32 for _ in range(32)]
    for ty in range(32):
        for tx in range(32):
            # tile that lies opposite of this one through the middle
            ox, oy = 31 - tx, 17 - ty
            if 0 <= oy < 32 and (ox, oy) in where:
                grid[ty][tx] = where[ox, oy] | 0xC00
                continue
            if ty > 21:      # below the screen
                grid[ty][tx] = grid[ty - 18][tx]
                continue
            t = tuple(value(tx * 8 + x, ty * 8 + y) for y in range(8) for x in range(8))
            if t not in tiles:
                tiles.append(t)
            where[tx, ty] = grid[ty][tx] = tiles.index(t)
    n = len(tiles)
    h = -(-n // 16)
    im = Image.new('P', (128, h * 8))
    im.putpalette([c for i in range(16) for c in (i * 17,) * 3])
    for i, t in enumerate(tiles):
        for k, v in enumerate(t):
            im.putpixel((i % 16 * 8 + k % 8, i // 16 * 8 + k // 8), v)
    im.save('graphics/evolution_scene/vortex.png')
    pal = 10 << 12
    open('graphics/evolution_scene/vortex.bin', 'wb').write(struct.pack('<1024H', *(e | pal for r in grid for e in r)))
    print(n, 'tiles')

    st = Image.new('P', (16, 64))
    st.putpalette([255, 0, 255] + [c for i in range(15) for c in (80 + i * 12,) * 3])
    for f, (size, width) in enumerate(((2.2, .7), (4.5, 1.0), (7.9, 1.5), (5.8, 1.2))):
        for y in range(16):
            for x in range(16):
                dx, dy = abs(x - 7.5), abs(y - 7.5)
                # four rays that get thinner outwards, and a round heart
                b = max(0, 1 - dx / size) * max(0, 1 - dy / (width * (1.15 - dx / size))) if dx < size else 0
                b = max(b, max(0, 1 - dy / size) * max(0, 1 - dx / (width * (1.15 - dy / size))) if dy < size else 0)
                b = max(b, 1.25 - math.hypot(dx, dy) / (size * .36))
                if b > .06:
                    st.putpixel((x, f * 16 + y), min(15, 1 + int(min(1, b * 1.4) * 14)))
    st.save('graphics/evolution_scene/star.png')


if __name__ == '__main__':
    main()
