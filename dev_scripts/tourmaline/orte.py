#!/usr/bin/env python3
"""Tourmaline: die Orte der Raids und Totems auf den Karten.

  python3 dev_scripts/tourmaline/orte.py                  prüft alle .places in src/data/tourmaline/
  python3 dev_scripts/tourmaline/orte.py MAP_PALMERA_BEACH     schlägt gute Stellen auf einer Karte vor

Geprüft wird: Gibt es die Karte? Ist das Feld begehbar, frei und erreichbar? Bleibt der Weg offen,
wenn dort etwas steht? Ist eine Tür oder Treppe zu nah? Sieht ein Trainer den Spieler davor?
"""
import glob, json, os, re, struct, sys
from collections import deque

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
os.chdir(ROOT)

PER_ROW = 512  # Metatiles im ersten Tileset


def read(path):
    return open(path, encoding='utf8').read()


def behaviors():
    names, n = {}, 0
    text = read('include/constants/metatile_behaviors.h')
    m = re.search(r'enum[^{]*\{(.*?)\}', text, re.S)
    for line in re.sub(r'//.*', '', m.group(1)).split(','):
        line = line.strip()
        if not line:
            continue
        if '=' in line:
            line, v = [x.strip() for x in line.split('=')]
            n = int(v, 0) if re.match(r'^(0x)?[0-9A-Fa-f]+$', v) else names.get(v, n)
        names[line] = n
        n += 1
    return names


MB = behaviors()
# hier darf etwas stehen
GROUND = {v for k, v in MB.items() if k in (
    'MB_NORMAL', 'MB_SAND', 'MB_CAVE', 'MB_INDOOR_ENCOUNTER', 'MB_DEEP_SAND', 'MB_FOOTPRINTS',
    'MB_SECRET_BASE_WALL', 'MB_NO_RUNNING', 'MB_IMPASSABLE_NONE', 'MB_ASHGRASS', 'MB_MOUNTAIN_TOP')}
WATER = {v for k, v in MB.items() if re.search(r'WATER|OCEAN|CURRENT|SEAWEED|DIVE|WATERFALL', k)
         and 'PUDDLE' not in k and 'SHALLOW' not in k}

LAYOUTS = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
MAPS = {}
for path in glob.glob('data/maps/*/map.json'):
    j = json.load(open(path))
    MAPS[j['id']] = j


def attributes(tileset):
    """Datei metatile_attributes.bin eines Tilesets"""
    text = read('src/data/tilesets/metatiles.h')
    name = tileset.replace('gTileset_', 'gMetatileAttributes_')
    m = re.search(name + r'\[\]\s*=\s*INCBIN_U16\("([^"]+)"', text)
    if not m:
        m = re.search(name + r'\[\]\s*=[^"]*"([^"]+)"', text)
    raw = open(m.group(1), 'rb').read()
    return struct.unpack(f'<{len(raw) // 2}H', raw)


class Map:
    def __init__(self, map_id):
        self.j = MAPS[map_id]
        l = LAYOUTS[self.j['layout']]
        self.w, self.h = l['width'], l['height']
        raw = open(l['blockdata_filepath'], 'rb').read()
        self.blocks = struct.unpack(f'<{len(raw) // 2}H', raw)
        self.first, self.second = attributes(l['primary_tileset']), attributes(l['secondary_tileset'])
        self.used = set()
        for kind in ('object_events', 'warp_events', 'coord_events', 'bg_events'):
            for e in self.j.get(kind) or []:
                if 'x' in e:
                    self.used.add((e['x'], e['y']))
        self.doors = [(e['x'], e['y']) for e in self.j.get('warp_events') or []]
        self.seen = self.trainer_view()
        self.reached = self.reach()
        self.surfed = self.reach(surf=True)

    def inside(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def behavior(self, x, y):
        tile = self.blocks[y * self.w + x] & 0x3FF
        table, tile = (self.first, tile) if tile < PER_ROW else (self.second, tile - PER_ROW)
        return table[tile] & 0xFF if tile < len(table) else 0

    def walkable(self, x, y):
        return self.inside(x, y) and (self.blocks[y * self.w + x] >> 10) & 3 == 0 and self.behavior(x, y) not in WATER

    def same_height(self, a, b):
        h1, h2 = (self.blocks[y * self.w + x] >> 12 for x, y in (a, b))
        return h1 == h2 or 0 in (h1, h2) or 15 in (h1, h2)

    def reach(self, surf=False):
        """alles, was man von einem Rand oder Eingang aus erreicht, mit der Entfernung; surf: auch über das Wasser"""
        dist, todo = {}, deque()

        def way(x, y):
            return self.walkable(x, y) or (surf and self.inside(x, y) and self.behavior(x, y) in WATER
                                           and (self.blocks[y * self.w + x] >> 10) & 3 == 0)

        def height(a, b):
            return self.same_height(a, b) or (surf and any(self.behavior(*p) in WATER for p in (a, b)))

        start = [(e['x'], e['y']) for e in self.j.get('warp_events') or []]
        start += [(x + dx, y + dy) for x, y in start for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))]
        if self.j.get('connections'):
            start += [(x, y) for x in range(self.w) for y in (0, self.h - 1)]
            start += [(x, y) for y in range(self.h) for x in (0, self.w - 1)]
        for p in start:
            if way(*p) and p not in dist:
                dist[p] = 0
                todo.append(p)
        while todo:
            x, y = todo.popleft()
            for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if p not in dist and way(*p) and height((x, y), p):
                    dist[p] = dist[(x, y)] + 1
                    todo.append(p)
        return dist

    def trainer_view(self):
        """alle Felder, auf die ein Trainer schaut"""
        seen, ways = set(), {'DOWN': (0, 1), 'UP': (0, -1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
        for e in self.j.get('object_events') or []:
            if e.get('trainer_type', 'TRAINER_TYPE_NONE') == 'TRAINER_TYPE_NONE':
                continue
            named = [d for d in ways if re.search(rf'_{d}(_|$)', e['movement_type'])]
            for d in (named or ways):
                for k in range(1, int(e['trainer_sight_or_berry_tree_id']) + 1):
                    x, y = e['x'] + ways[d][0] * k, e['y'] + ways[d][1] * k
                    if not self.walkable(x, y):
                        break
                    seen.add((x, y))
        return seen

    def blocks_way(self, x, y):
        """TRUE, wenn die Felder ringsum ohne dieses Feld nicht mehr zusammenhängen"""
        near = {(x + dx, y + dy) for dx in range(-2, 3) for dy in range(-2, 3)
                if (dx or dy) and self.walkable(x + dx, y + dy) and (x + dx, y + dy) not in self.used}
        ring = [p for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if p in near]
        if not ring:
            return True
        seen, todo = {ring[0]}, [ring[0]]
        while todo:
            a, b = todo.pop()
            for p in ((a + 1, b), (a - 1, b), (a, b + 1), (a, b - 1)):
                if p in near and p not in seen:
                    seen.add(p)
                    todo.append(p)
        return any(p not in seen for p in ring)

    def problem(self, x, y, surf=False):
        if not self.inside(x, y):
            return f'liegt außerhalb der Karte ({self.w} x {self.h} Felder)'
        if (x, y) in self.used:
            return 'dort steht oder liegt schon etwas'
        if not self.walkable(x, y):
            return 'das Feld ist nicht begehbar'
        if self.behavior(x, y) not in GROUND:
            names = [k for k, v in MB.items() if v == self.behavior(x, y)]
            return f'kein freier Boden ({names[0] if names else self.behavior(x, y)})'
        if (x, y) not in (self.surfed if surf else self.reached):
            return 'das Feld ist nicht zu erreichen'
        if self.blocks_way(x, y):
            return 'es würde den Weg versperren'
        if any(abs(x - a) + abs(y - b) <= 2 for a, b in self.doors):
            return 'eine Tür oder Treppe ist zu nah'
        front = [p for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if self.walkable(*p)]
        if all(p in self.seen for p in front):
            return 'ein Trainer sieht jeden, der davor steht'
        return None

    def picture(self, x, y, r=6):
        rows = []
        for b in range(y - 4, y + 4):
            row = ''
            for a in range(x - r, x + r + 1):
                if (a, b) == (x, y):
                    row += 'X'
                elif not self.inside(a, b):
                    row += ' '
                elif (a, b) in self.used:
                    row += 'o'
                elif self.walkable(a, b):
                    row += '.' if self.behavior(a, b) in GROUND else ','
                else:
                    row += '~' if self.behavior(a, b) in WATER else '#'
            rows.append(row)
        return rows


def suggest(map_id, count=6):
    m = Map(map_id)
    found = []
    for y in range(m.h):
        for x in range(m.w):
            if m.problem(x, y):
                continue
            room = sum(m.walkable(x + a, y + b) and (x + a, y + b) not in m.used for a in range(-2, 3) for b in range(-1, 3))
            events = min([abs(x - a) + abs(y - b) for a, b in m.used] or [9])
            found.append((room + min(events, 6), x, y))
    found.sort(reverse=True)
    picked = []
    for s, x, y in found:
        if all(abs(x - a) + abs(y - b) >= 8 for a, b in picked):
            picked.append((x, y))
        if len(picked) == count:
            break
    print(f'{map_id} ({m.w} x {m.h}): X = Vorschlag, . = frei, , = Gras o. Ä., # = Wand, ~ = Wasser, o = belegt')
    pics = [[f'({x}, {y})'.ljust(15)] + [r.ljust(15) for r in m.picture(x, y)] for x, y in picked]
    for row in zip(*pics):
        print('  ' + ''.join(row))


def check():
    bad = n = 0
    taken = {}
    for path in sorted(glob.glob('src/data/tourmaline/raids/*.h') + glob.glob('src/data/tourmaline/totems/*.h')):
        text = re.sub(r'//.*', '', read(path))
        places = re.findall(r'\{\s*(MAP_\w+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*\}', text) + re.findall(r'= NEST\((MAP_\w+), (\d+), (\d+)\)', text)
        if not places:
            print(f'{path}: steht auf keiner Karte')
        for map_id, x, y in places:
            x, y, n = int(x), int(y), n + 1
            if map_id not in MAPS:
                why = 'diese Karte gibt es nicht'
            elif (map_id, x, y) in taken:
                why = f'dort steht schon {taken[(map_id, x, y)]}'
            else:
                m = Map(map_id)
                why = m.problem(x, y, surf=True)
                if not why and (x, y) not in m.reached:
                    print(f'{path}: {map_id} ({x}, {y}): nur über das Wasser zu erreichen')
            taken[(map_id, x, y)] = os.path.basename(path)
            if why:
                bad += 1
                print(f'{path}: {map_id} ({x}, {y}): {why}')
    print(f'{n} Orte geprüft, {bad} Fehler')
    return bad


if __name__ == '__main__':
    if len(sys.argv) > 1:
        for arg in sys.argv[1:]:
            suggest(arg)
    else:
        sys.exit(1 if check() else 0)
