"""Tourmaline: turns painted pictures into a secondary tileset (tiles, palettes, metatiles).

A cell of 16x16 pixels has up to two layers: what lies below the player and what covers the player.
Every 8x8 tile may use 15 colours; the tiles are sorted into the 7 palettes of a secondary tileset,
or use a palette of the primary tileset when all their colours are in it."""
import os
import random
import struct
from PIL import Image


def c5(c):
    return tuple(v >> 3 for v in c[:3])


def rgb8(c):
    return tuple(v * 8 for v in c)


def read_pal(p):
    return [tuple(int(v) >> 3 for v in l.split()) for l in open(p).read().split('\n')[3:19]]


class Builder:
    def __init__(self, primary):
        """primary: the folder of the primary tileset that it stands on; None: this becomes a primary tileset itself"""
        self.ppals = [read_pal('%s/palettes/%02d.pal' % (primary, i)) for i in range(6)] if primary else []
        self.first, self.pal0 = (512, 6) if primary else (0, 0)
        self.meta, self.index, self.joints, self.alias = [], {}, [], {}
        self.squeeze = False

    def joint(self, colors):
        """these colours (the result of getcolors) come into one palette"""
        self.joints.append(frozenset(c5(self.alias.get(c[1][:3], c[1])) for c in colors if c[1][3] >= 128))

    def cell(self, low, mid=None, high=None, behavior=0, base=None, merge=None):
        """low, mid: under the player, high: above, merge: painted onto low, base: finished
        entries of the primary tileset instead of (parts of) low. Returns the metatile number (from 512)."""
        if merge is not None:
            mid = merge if low is not None else None
            if low is None or base is not None:
                raise SystemExit('merge needs a picture below')
        def tiles(im):
            if im is None:
                return [None] * 4
            im = im.convert('RGBA')
            out = []
            for k in range(4):
                t = [im.getpixel((k % 2 * 8 + i % 8, k // 2 * 8 + i // 8)) for i in range(64)]
                t = tuple(None if p[3] < 128 else c5(self.alias.get(p[:3], p)) for p in t)
                out.append(t if any(t) else None)
            return out
        l, m, h = tiles(low), tiles(mid), tiles(high)
        if base is not None:
            l = [i if a is None else a for a, i in zip(base, l)]
        if any(h):
            if any(m):
                l = [tuple(b if b is not None else a for a, b in zip(x or (None,) * 64, y or (None,) * 64)) for x, y in zip(l, m)]
            key = (tuple(l), tuple(h), behavior)  # layer type NORMAL
        else:
            key = (tuple(l), tuple(m), behavior | 0x1000)  # COVERED
        if key not in self.index:
            self.index[key] = len(self.meta)
            self.meta.append(key)
        return self.first + self.index[key]

    def build(self, out, npals=7, verbose=True):
        """if the colours do not fit, the most similar ones become the same"""
        for near in (0, 1, 2, 3):
            if self.try_build(out, npals, verbose, self.similar(near)):
                return
        self.squeeze = True
        if self.try_build(out, npals, verbose, self.similar(2)):
            return
        raise SystemExit('%s: too many colours' % out)

    @staticmethod
    def nearest(c, pal):
        return min(pal, key=lambda k: (3 * (c[0] - k[0]) ** 2 + 4 * (c[1] - k[1]) ** 2 + 2 * (c[2] - k[2]) ** 2, k))

    def fewer(self, rest, pals, npals):
        """gives up palettes: the tiles of the cheapest one move to the others and take their nearest colours"""
        count = {}
        for a, b, _ in self.meta:
            for t in a + b:
                if t is not None and not isinstance(t, int):
                    d = count.setdefault(frozenset(c for c in t if c is not None), {})
                    for c in t:
                        if c is not None:
                            d[c] = d.get(c, 0) + 1
        fixed = set(self.joints)

        def cost(s, p):
            e = 0
            for c in s - p:
                k = self.nearest(c, p)
                e += (3 * (c[0] - k[0]) ** 2 + 4 * (c[1] - k[1]) ** 2 + 2 * (c[2] - k[2]) ** 2) * count.get(s, {}).get(c, 1)
            return e if s not in fixed else e * 10000
        place = {s: min(i for i, p in enumerate(pals) if s <= p) for s in rest}
        while len(pals) > npals:
            best = None
            for v in range(len(pals)):
                others = [set(p) for i, p in enumerate(pals) if i != v]
                total, put = 0, {}
                for s in sorted((s for s in rest if place[s] == v), key=lambda s: (s not in fixed, -len(s), sorted(s))):
                    e, i = min((cost(s, p | s if len(p | s) <= 15 else p), i) for i, p in enumerate(others))
                    if len(others[i] | s) <= 15:
                        others[i] |= s
                    total += e
                    put[s] = i
                if best is None or total < best[0]:
                    best = (total, v, others, put)
            total, v, pals, put = best
            place = {s: put[s] if i == v else i - (i > v) for s, i in place.items()}
            print('    a palette less: error %d' % total)
        for _ in range(4):                               # every tile chooses again
            place = {s: min((cost(s, p), i) for i, p in enumerate(pals))[1] for s in rest}
        return pals, place

    def similar(self, near):
        """colour -> the colour that replaces it"""
        if not near:
            return {}
        count = {}
        for a, b, _ in self.meta:
            for t in a + b:
                if t is not None and not isinstance(t, int):
                    for c in t:
                        if c is not None:
                            count[c] = count.get(c, 0) + 1
        fixed = {c for j in self.joints for c in j} | {c for p in self.ppals for c in p[1:]}
        keep, lut = [], {}
        for c in sorted(count, key=lambda c: (c not in fixed, -count[c], c)):
            near_ = [(sum((a - b) ** 2 for a, b in zip(c, k)), k) for k in keep]
            if c not in fixed and near_ and min(near_)[0] <= near:
                lut[c] = min(near_)[1]
            else:
                keep.append(c)
        return lut

    def try_build(self, out, npals, verbose, lut):
        old = self.meta
        self.meta = [tuple(tuple(t if t is None or isinstance(t, int) else tuple(lut.get(c, c) for c in t) for t in k) for k in m[:2]) + (m[2],) for m in old]
        try:
            return self.write(out, npals, verbose, len(lut))
        finally:
            self.meta = old

    def write(self, out, npals, verbose, merged_colors):
        sets = {}
        for a, b, _ in self.meta:
            for t in a + b:
                if t is not None and not isinstance(t, int):
                    s = frozenset(c for c in t if c is not None)
                    if len(s) > 15:
                        if verbose:
                            print('    a tile has %d colours' % len(s), sorted(s))
                        return False
                    sets[s] = None
        for s in self.joints:
            sets[s] = None
        for s in sorted(sets, key=lambda s: (-len(s), sorted(s))):
            for i, p in enumerate(self.ppals):
                if s <= set(p[1:]):
                    sets[s] = i
                    break
        rest = [s for s in sorted(sets, key=lambda s: (-len(s), sorted(s))) if sets[s] is None]
        best = None
        for attempt in range(400):
            rnd, pals, ok = random.Random(attempt), [], {}
            todo = sorted(rest, key=lambda s: (-len(s) - rnd.random() * (attempt > 0) * 6, sorted(s)))
            for s in todo:
                c = [(len(s - p), len(p), i) for i, p in enumerate(pals) if len(p | s) <= 15]
                if c and (min(c)[0] < len(s) or len(pals) >= npals):
                    i = min(c)[2]
                    pals[i] |= s
                else:
                    pals.append(set(s))
                    i = len(pals) - 1
            # merge palettes that fit together
            merged = True
            while merged:
                merged = False
                for i in range(len(pals)):
                    for j in range(i + 1, len(pals)):
                        if len(pals[i] | pals[j]) <= 15:
                            pals[i] |= pals.pop(j)
                            merged = True
                            break
                    if merged:
                        break
            if best is None or len(pals) < len(best):
                best = pals
            if len(best) <= npals:
                break
        pals = best
        place = {}
        if len(pals) > npals and self.squeeze:
            pals, place = self.fewer(rest, pals, npals)
        if len(pals) > npals:
            if verbose:
                print('   ', len(pals), 'palettes', [len(p) for p in pals])
            return False
        for s in rest:
            sets[s] = self.pal0 + (place[s] if place else next(i for i, p in enumerate(pals) if s <= p))
        lists = {i: p for i, p in enumerate(self.ppals)}
        self.sets, self.lists = sets, lists
        lists.update({self.pal0 + i: [(0, 0, 0)] + sorted(p) for i, p in enumerate(pals)})
        tiles, known, meta, attr = [[0] * 64], {(0,) * 64: (0, 0)}, [], []

        def entry(t):
            if t is None:
                return 0
            if isinstance(t, int):
                return t
            p = sets[frozenset(c for c in t if c is not None)]
            lut = {c: i for i, c in reversed(list(enumerate(lists[p]))) if i}
            for c in t:
                if c is not None and c not in lut:
                    lut[c] = lut[self.nearest(c, lists[p][1:])]
            q = tuple(0 if c is None else lut[c] for c in t)
            if q not in known:
                n = len(tiles)
                tiles.append(q)
                for f in (3, 2, 1, 0):
                    r = [q[(7 - i // 8 if f & 2 else i // 8) * 8 + (7 - i % 8 if f & 1 else i % 8)] for i in range(64)]
                    known[tuple(r)] = (n, f)
            n, f = known[q]
            return (self.first + n) | f << 10 | p << 12
        for a, b, at in self.meta:
            meta += [entry(t) for t in a] + [entry(t) for t in b]
            attr.append(at)
        if len(tiles) > 512 or len(self.meta) > 512:
            raise SystemExit('%s: %d tiles, %d metatiles' % (out, len(tiles), len(self.meta)))
        os.makedirs(out + '/palettes', exist_ok=True)
        im = Image.new('P', (128, -(-len(tiles) // 16) * 8))
        im.putpalette([i * 17 for i in range(16) for _ in range(3)])
        for n, t in enumerate(tiles):
            for i, v in enumerate(t):
                im.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), v)
        im.save(out + '/tiles.png', bits=4)
        for i in range(16):
            p = lists.get(i, [])
            p = [rgb8(c) for c in p] + [(0, 0, 0)] * (16 - len(p))
            open('%s/palettes/%02d.pal' % (out, i), 'w', newline='').write(
                'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in p))
        open(out + '/metatiles.bin', 'wb').write(struct.pack('<%dH' % len(meta), *meta))
        open(out + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(attr), *attr))
        if verbose:
            print('%s: %d tiles, %d metatiles, %d palettes %s, %d colours merged' % (out, len(tiles), len(self.meta), len(pals), [len(p) for p in pals], merged_colors))
        return True
