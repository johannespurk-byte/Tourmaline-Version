"""Tourmaline: the plan of the GYM of MOSSGROVE and the proof that its puzzle works. Used by gym_room.py (pictures) and gym.py (map).

   Nine chambers, 3 x 3, with webs of blue, golden and red thread in the openings. A spindle takes up or lets out
   the thread of its colour: every closed web of this colour opens, every open one closes. The curtain in front of
   SERICA hangs on six more threads; each TRAINER cuts one, so all six are mandatory.

   0 1 2     north, chamber 1 lies in front of the curtain
   3 4 5
   6 7 8     south, chamber 7 is the entrance"""
from collections import deque

W, H = 22, 27
COLORS = ('Blue', 'Gold', 'Red')
B, G, R = range(3)
FREE = 'free'
# (chamber, chamber): (colour, closed at the start?), or an opening without a web; all others are walls
WEBS = {(0, 1): (G, True), (1, 2): (G, False), (3, 4): (B, False), (4, 5): (R, True), (6, 7): (R, True), (7, 8): (G, False),
        (0, 3): (B, True), (2, 5): (G, True), (3, 6): FREE, (4, 7): (R, False)}
SPINDLES = {2: B, 4: B, 0: G, 7: R, 8: R}
START, END = 7, 1
CURTAIN = ((10, 7), (11, 7))
# chamber: name, place in the chamber (6 x 4 cells), direction, sight
FIGHTERS = {6: ('Luis', (4, 0), (0, 1), 3), 3: ('Anni', (0, 3), (1, 0), 4), 5: ('Kurt', (5, 3), (-1, 0), 4), 2: ('Frieda', (1, 3), (0, -1), 3),
            0: ('Rosalie', (4, 3), (0, -1), 3), 1: ('Nadja', (0, 0), (1, 0), 4)}
LEADER = (10, 3)


def corner(r):
    return 1 + r % 3 * 7, 8 + r // 3 * 5


def opening(a, b):
    """the two cells between two chambers and whether the wall between them runs from north to south"""
    x, y = corner(a)
    return (((x + 6, y + 1), (x + 6, y + 2)), True) if b == a + 1 else (((x + 2, y + 4), (x + 3, y + 4)), False)


def spindle(r):
    x, y = corner(r)
    return (x, y) if r != 7 else (x + 5, y)


def fighter(r):
    name, (i, j), d, n = FIGHTERS[r]
    x, y = corner(r)
    return name, (x + i, y + j), d, n


def walls():
    """True: a wall or something else nobody can walk through (webs do not count)"""
    s = [[x in (0, W - 1) or y < 2 or y in (7, 12, 17, 22) or x in (7, 14) and 7 < y < 22 for x in range(W)] for y in range(H)]
    for k in WEBS:
        for x, y in opening(*k)[0]:
            s[y][x] = False
    for x, y in CURTAIN + ((10, 22), (11, 22)):
        s[y][x] = False
    for x in range(W):
        s[H - 1][x] = x not in (10, 11)
    for r in SPINDLES:
        x, y = spindle(r)
        s[y][x] = True
    return s


def solve():
    """walks through every state that can be reached: (chamber, pulled colours, beaten TRAINERS)"""
    bit = {r: 1 << i for i, r in enumerate(FIGHTERS)}
    ways = {r: [] for r in range(9)}
    for (a, b), w in WEBS.items():
        ways[a].append((b, w)); ways[b].append((a, w))
    first = (START, 0, bit.get(START, 0))
    dist, back, todo = {first: (0, None)}, {}, deque([first])
    while todo:
        s = todo.popleft()
        r, c, m = s
        new = [((b, c, m | bit.get(b, 0)), 0) for b, w in ways[r] if w == FREE or (c >> w[0] & 1) == w[1]]
        if r in SPINDLES:
            new.append(((r, c ^ 1 << SPINDLES[r], m), 1))
        for n, cost in new:
            back.setdefault(n, []).append(s)
            if n not in dist or dist[n][0] > dist[s][0] + cost:
                dist[n] = dist[s][0] + cost, s
                (todo.append if cost else todo.appendleft)(n)
    goals = [s for s in dist if s[0] == END and s[2] == 2 ** len(bit) - 1]
    good, todo = set(goals), list(goals)
    while todo:
        for p in back.get(todo.pop(), ()):
            if p not in good:
                good.add(p); todo.append(p)
    if not goals or len(good) != len(dist):
        raise SystemExit('the puzzle of the GYM has a dead end')
    s, path = min(goals, key=lambda g: dist[g][0]), []
    n = dist[s][0]
    while s:
        path.append(s); s = dist[s][1]
    return n, path[::-1], len(dist)


def check():
    s = walls()
    webs = {c for k, w in WEBS.items() for c in opening(*k)[0]}
    for r in FIGHTERS:
        name, (x, y), (i, j), n = fighter(r)
        x0, y0 = corner(r)
        for k in range(n + 1):
            a, b = x + i * k, y + j * k
            if s[b][a] or not (x0 <= a < x0 + 6 and y0 <= b < y0 + 4):
                raise SystemExit('%s looks out of the chamber or at a wall' % name)
        for k in range(1, n + 1):                        # wherever the TRAINER stops, everything can still be reached
            stop = {(x + i * (k - 1), y + j * (k - 1))} if k > 1 else {(x, y)}
            free = {(a, b) for a in range(x0, x0 + 6) for b in range(y0, y0 + 4) if not s[b][a]} - stop
            seen, todo = set(), [min(free)]
            while todo:
                c = todo.pop()
                if c in free and c not in seen:
                    seen.add(c); todo += [(c[0] + 1, c[1]), (c[0] - 1, c[1]), (c[0], c[1] + 1), (c[0], c[1] - 1)]
            if seen != free or r in SPINDLES and not any(abs(a - spindle(r)[0]) + abs(b - spindle(r)[1]) == 1 for a, b in free):
                raise SystemExit('%s blocks the way' % name)
    return solve()


if __name__ == '__main__':
    n, path, states = check()
    print('%d pulls at least, %d states, no dead end' % (n, states))
    last = None
    for r, c, m in path:
        print('chamber %d  %s' % (r, 'spindle' if last == r else ''))
        last = r
