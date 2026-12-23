"""Tourmaline: hand-drawn additions for the five new Mega sprites.

Every addition is a small pixel stamp, written as text. A letter is a colour (see COLORS),
'#' is the outline colour of the sprite, '.' leaves the pixel as it is. Stamps are placed
per animation frame, because the two front frames show different poses.
"""

COLORS = {
    'K': (16, 16, 16),     # outline / black
    'W': (248, 248, 248),  # white
    'P': (248, 120, 200),  # ghost pink
    'Q': (200, 64, 160),   # deep pink
    'V': (120, 40, 136),   # violet shadow
    'I': (168, 224, 240),  # ice light
    'J': (80, 160, 216),   # ice mid
    'D': (40, 88, 160),    # ice dark
    'T': (104, 248, 232),  # sound teal light
    'S': (32, 160, 144),   # sound teal dark
    'N': (24, 24, 56),     # speaker cone
    'R': (224, 16, 48),    # crimson
    'M': (120, 0, 24),     # dark crimson
    'G': (56, 56, 64),     # dark grey
    'F': (248, 168, 208),  # flower petal
    'Y': (248, 232, 64),   # flower centre
    'L': (112, 232, 96),   # leaf light
    'E': (40, 144, 72),    # leaf dark
}

def S(text):
    return [r for r in text.strip('\n').split('\n')]

WISP = S('''
...#...
..#P#..
..#PP#.
.#PWP#.
.#PWWP#
#PWWWP#
#QPWPQ#
.#QQQ#.
..###..
''')
WISP_S = S('''
..#..
.#P#.
.#PP#
#PWP#
#QPQ#
.###.
''')
FLAME = S('''
..#.
.#P#
.#P#
#PP#
#PW#
''')
ICE_BIG = S('''
....#....
...#I#...
...#IJ#..
..#IIJ#..
..#IIJJ#.
.#IIIJJ#.
.#IWIJJD#
#IIWIJJD#
#IIIIJDD#
.#IIIJDD#
.#IIJJD#.
..#IJD#..
..#IJD#..
...#D#...
....#....
''')
ICE_SMALL = S('''
..#..
.#I#.
#IWJ#
#IJD#
.#J#.
..#..
''')
ICICLE = S('''
#.......
#I#.....
.#IJ#...
..#IJJ#.
...#IJD#
....#JD#
.....##.
''')
WAVE = S('''
.TT...
...T..
....T.
....T.
.....T
.....T
....T.
....T.
...T..
.TT...
''')
WAVE2 = S('''
.TT....
...TT..
.....T.
......T
......T
......T
.....T.
...TT..
.TT....
''')
FEATHER = S('''
##.......
#RR##....
.#MRR##..
..#GMRR##
...##GMR#
.....##G#
.......##
''')
FEATHER_L = [r[::-1] for r in FEATHER]
FLOWER = S('''
.#F#.
#FYF#
.#F#.
''')
FLOWER_B = S('''
.#.#.
#F#F#
.#Y#.
#F#F#
.#.#.
''')
LEAF = S('''
..##.
.#LL#
#LLE#
#LE#.
.##..
''')

def speaker(r):
    """A round speaker cone: dark cone, teal rim, light centre."""
    rows = []
    for y in range(-r, r + 1):
        line = ''
        for x in range(-r, r + 1):
            d = (x * x + y * y) ** 0.5
            line += 'W' if d < 0.8 else ('S' if d < 1.8 else ('N' if d < r - 1.2 else ('K' if d < r - 0.2 else '.')))
        rows.append(line)
    return rows

MANE = S('''
..#.....#.....#.......
.#P#...#P#...#P#....#.
.#PP#..#PP#..#PP#..#P#
#PWP#.#PWP#.#PWWP#.#P#
#PWP##PWWP#.#PWWP##PP#
#PWWPPWWWP##PWWWPPPWP#
#QPWWPWWWPPPWWWPPWWP#.
.#QPWWWWWWPWWWWPWWPQ#.
.#QQPWWWWWWWWWWWWPQ#..
..#QQPPWWWWWWWWPPQ#...
...#QQQPPPPPPPPQQ#....
....###QQQQQQQQ##.....
.......########.......
''')
WISP_B = S('''
....#....
...#P#...
...#PP#..
..#PWP#..
..#PWWP#.
.#PWWWP#.
.#PWWWWP#
#PWWWWWP#
#PWWWWWP#
#QPWWWPQ#
.#QPPPQ#.
..#QQQ#..
...###...
''')
ICE_XL = S('''
.....#.....
....#I#....
....#IJ#...
...#IIJ#...
...#IWJJ#..
..#IIWJJ#..
..#IWIJJD#.
.#IIWIJJD#.
.#IWIIJJDD#
#IIWIIJJDD#
#IIIIIJJDD#
.#IIIIJJD#.
.#IIIIJJD#.
..#IIIJD#..
..#IIJJD#..
...#IJD#...
...#IJD#...
....#D#....
.....#.....
''')
ICE_CROWN = S('''
..#.......#.....
.#I#.....#I#....
.#IJ#...#IWJ#.#.
#IWJ#..#IWJJ##I#
#IWJD#.#IWJD##IJ#
.#IJD##IIWJD#IJD#
.#IJJD#IWJJD#IJ#.
..#IJD#IWJD#IJD#.
...#JD#IJJD#JD#..
''')
ARC = S('''
TT.....
.STT...
...ST..
....ST.
.....ST
.....ST
.....ST
....ST.
...ST..
.STT...
TT.....
''')
ARC_S = S('''
TT...
.ST..
..ST.
...ST
...ST
..ST.
.ST..
TT...
''')
BLOSSOM = S('''
..###..
.#FWF#.
#FFWFF#
#WWYWW#
#FFWFF#
.#FWF#.
..###..
''')
LEAF2 = S('''
...##.
..#LL#
.#LLL#
#LLE#.
#LE#..
.##...
''')

GWING = S('''
..................#.
................##P#
..............##PPP#
............##PPWPP#
..........##PPWWPP#.
........##PPWWWPPQ#.
......##PPWWWPPQQ#..
.....#PPWWWPPPQQ#...
....#PWWWPPPQQ#P#...
...#PWWPPPQQ##PP#...
..#PWPPPQQ##PPWP#...
..#PPPQQ##PPWWPQ#...
.#PPQQ##PPWWPPQ#....
.#PQ##PPWWPPQQ#.....
#PQ#PPWWPPPQ#P#.....
#P#PWWPPQQ##PQ#.....
#P#PWPPQ##PPQ#......
.##PPQ##PPWQ#.......
..#PQ#PPWPQ#........
..#Q#PWPQQ#.........
...##PPQQ#..........
....#PQQ#...........
.....###............
''')

def ring(cx, cy, rx, ry, w=2):
    pts = {}
    for y in range(64):
        for x in range(64):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            inner = ((x - cx) / (rx - w)) ** 2 + ((y - cy) / (ry - w)) ** 2
            if d <= 1 and inner > 1:
                pts[(x, y)] = 'R' if y < cy else 'M'
    for (x, y) in list(pts):
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            if (x + dx, y + dy) not in pts and 0 <= x + dx < 64 and 0 <= y + dy < 64:
                d = ((x + dx - cx) / rx) ** 2 + ((y + dy - cy) / ry) ** 2
                pts.setdefault((x + dx, y + dy), '#')
    rows = [['.'] * 64 for _ in range(64)]
    for (x, y), c in pts.items():
        rows[y][x] = c
    return [''.join(r) for r in rows]

ART = {
    'CalyrexShadowMega': {
        'front': [[(GWING, 43, 0, 'u'), (WISP, 1, 52), (WISP_S, 58, 27)]],
        'back': [(GWING, 42, 2, 'u'), (WISP_B, 2, 40)],
    },
    'CalyrexIceMega': {
        'front': [[(ICE_CROWN, 0, 0, 'u'), (ICE_XL, 52, 0), (ICE_SMALL, 46, 21), (ICE_SMALL, 57, 47),
                   (ICE_SMALL, 6, 43), (ICE_SMALL, 25, 45)]],
        'back': [(ICE_XL, 1, 4), (ICE_SMALL, 56, 8), (ICE_CROWN, 46, 14, 'u')],
    },
    'ExploudMega': {
        'front': [[(speaker(5), 50, 15), (speaker(3), 37, 15), (speaker(3), 4, 11), (ARC, 47, 0), (ARC, 55, 0)],
                  [(speaker(5), 52, 17), (speaker(3), 40, 18), (speaker(3), 4, 12), (ARC, 49, 2), (ARC, 56, 2)]],
        'back': [(speaker(4), 4, 52), (ARC_S, 2, 2), (ARC_S, 7, 1)],
    },
    'YveltalMega': {
        'front': [[(ring(38, 26, 26, 15), 0, 0, 'u')], [(ring(32, 26, 28, 15), 0, 0, 'u')]],
        'back': [(ring(34, 44, 30, 12), 0, 0, 'u')],
    },
    'XerneasMega': {
        'front': [[(BLOSSOM, 0, 2), (BLOSSOM, 16, 0), (BLOSSOM, 37, 0), (BLOSSOM, 52, 3), (LEAF2, 14, 29), (LEAF2, 26, 30),
                   (LEAF2, 51, 13), (LEAF2, 55, 18)],
                  [(BLOSSOM, 6, 6), (BLOSSOM, 14, 0), (BLOSSOM, 38, 0), (BLOSSOM, 46, 4), (LEAF2, 13, 27), (LEAF2, 27, 33),
                   (LEAF2, 53, 14), (LEAF2, 57, 19)]],
        'back': [(BLOSSOM, 8, 1), (BLOSSOM, 28, 0), (BLOSSOM, 50, 3)],
    },
}

# ---------------------------------------------------------------- more Megas (second batch)
COLORS.update({
    'O': (248, 136, 40),   # flame orange
    'H': (248, 224, 96),   # hot yellow
    'B': (120, 232, 248),  # electric cyan
    'Z': (128, 232, 64),   # toxic green
    'X': (40, 120, 40),    # toxic dark green
    'U': (168, 112, 240),  # ghost / psychic violet
    'A': (112, 72, 40),    # root brown
    'C': (248, 248, 248),  # steam white
    'g': (176, 192, 208),  # steam grey
})

def tint(st, mapping):
    return [''.join(mapping.get(c, c) for c in row) for row in st]

ANT_L = S('''
#......
.#.....
..#....
...#...
...#...
....#..
....#..
''')
ANT_R = [r[::-1] for r in ANT_L]
BUGWING = S('''
.........##.......
.......##CC#......
.....##CCCC#......
....#CCCgCC#......
...#CCgCCCC#......
..#CgCCCCCg#......
..#CCCCCgC#.......
.#CgCCCCCC#.......
.#CCCCgCC#........
#CCCCCCC#.........
#CCCgCC#..........
.#CCC##...........
..###.............
''')
SPARK = S('''
.#.
#Y#
.#.
''')
STEAM = S('''
...####...
..#CCCC#..
.#CCCCCC##
#CCgCCCCCC#
#CCCCCCgCC#
.#CgCCCCC#.
..##CCC##..
....###....
''')
STEAM_S = S('''
.###.
#CCC#
#CgC#
.###.
''')
BUBBLE = S('''
.###.
#ZWZ#
#ZZX#
#XXX#
.###.
''')
BUBBLE_S = S('''
.##.
#ZW#
#XZ#
.##.
''')
CRACK = S('''
.H......
.OH.....
..OH....
..HO....
...OH...
....OH..
...HO...
...OH...
....OH..
.....O..
''')
SNOW = S('''
..I..
I.I.I
.III.
IIWII
.III.
I.I.I
..I..
''')
BOLT = S('''
....##
...#H#
..#H#.
.#HH##
#HHHH#
##HH#.
.#H#..
#H#...
##....
''')
ORB = S('''
.###.
#UWU#
#UUU#
.###.
''')
GHOST = tint(WISP, {'P': 'U', 'Q': 'V'})
GHOST_S = tint(WISP_S, {'P': 'U', 'Q': 'V'})
SCALE_A = tint(SPARK, {'Y': 'F'})
SCALE_B = tint(SPARK, {'Y': 'I'})
SCALE_C = tint(SPARK, {'Y': 'L'})

def ring2(cx, cy, rx, ry, c1, c2, w=2):
    return [r.replace('R', c1).replace('M', c2) for r in ring(cx, cy, rx, ry, w)]

ART.update({
    'FlygonMega': {
        'front': [[(ANT_L, 8, 0), (ANT_R, 24, 0), (BUGWING, 45, 0, 'u')],
                  [(ANT_L, 10, 0), (ANT_R, 26, 0), (BUGWING, 46, 0, 'u')]],
        'back': [],
    },
    'VivillonMega': {
        'front': [[(SPARK, 8, 12), (SCALE_A, 14, 26), (SCALE_B, 48, 10), (SCALE_C, 52, 26), (SPARK, 18, 48),
                   (SCALE_B, 44, 50), (SCALE_C, 6, 30), (SCALE_A, 56, 16)],
                  [(SPARK, 14, 14), (SCALE_A, 18, 28), (SCALE_B, 40, 12), (SCALE_C, 44, 28), (SPARK, 20, 50),
                   (SCALE_B, 42, 50)]],
        'back': [],
    },
    'GogoatMega': {
        'front': [[(LEAF2, 2, 0), (BLOSSOM, 13, 0), (LEAF2, 26, 1), (LEAF2, 9, 47), (LEAF2, 52, 45)],
                  [(LEAF2, 14, 0), (BLOSSOM, 26, 0), (LEAF2, 40, 1), (LEAF2, 21, 47), (LEAF2, 56, 45)]],
        'back': [],
    },
    'VolcanionMega': {
        'front': [[(STEAM, 1, 3), (STEAM_S, 9, 15), (STEAM_S, 57, 2)],
                  [(STEAM, 1, 5), (STEAM_S, 8, 17), (STEAM_S, 57, 3)]],
        'back': [(STEAM, 50, 2)],
    },
    'EternatusMega': {
        'front': [[(BUBBLE, 46, 2), (BUBBLE_S, 55, 9), (BUBBLE, 52, 54), (BUBBLE_S, 2, 47)]],
        'back': [(BUBBLE, 2, 4), (BUBBLE_S, 56, 6)],
    },
    'LunatoneMega': {
        'front': [[(GHOST, 4, 6), (GHOST_S, 52, 4), (GHOST, 54, 50), (GHOST_S, 6, 52)],
                  [(GHOST, 4, 8), (GHOST_S, 54, 6), (GHOST, 54, 50), (GHOST_S, 4, 50)]],
        'back': [(GHOST, 4, 4)],
    },
    'SolrockMega': {
        'front': [[(ring2(32, 32, 27, 27, 'O', 'H'), 0, 0, 'u')], [(ring2(33, 32, 27, 27, 'O', 'H'), 0, 0, 'u')]],
        'back': [(ring2(32, 36, 28, 24, 'O', 'H'), 0, 0, 'u')],
    },
    'HoOhMega': {
        'front': [[(ring2(29, 13, 9, 9, 'H', 'O'), 0, 0, 'u'), (SCALE_A, 3, 50), (SPARK, 58, 48)],
                  [(ring2(30, 13, 9, 9, 'H', 'O'), 0, 0, 'u'), (SCALE_A, 3, 50), (SPARK, 58, 48)]],
        'back': [],
    },
    'LugiaMega': {
        'front': [[(ORB, 20, 4), (ORB, 28, 14), (ORB, 50, 50)], [(ORB, 2, 52), (ORB, 46, 2), (ORB, 54, 10)]],
        'back': [(ORB, 4, 4)],
    },
    'GroudonMega': {
        'front': [[(CRACK, 14, 26), (CRACK, 24, 32)], [(CRACK, 22, 26), (CRACK, 33, 32)]],
        'back': [],
    },
    'KyogreMega': {
        'front': [[(SNOW, 30, 2), (SNOW, 48, 3), (SNOW, 2, 50), (ICE_SMALL, 58, 44)],
                  [(SNOW, 30, 3), (SNOW, 48, 2), (SNOW, 3, 52), (ICE_SMALL, 58, 46)]],
        'back': [(SNOW, 4, 4), (SNOW, 54, 6)],
    },
    'RayquazaPrimal': {
        'front': [[(BOLT, 15, 1), (BOLT, 55, 18), (BOLT, 56, 48)], [(BOLT, 16, 2), (BOLT, 55, 20), (BOLT, 56, 50)]],
        'back': [(BOLT, 4, 4)],
    },
    'RegigigasMega': {
        'front': [[(LEAF2, 10, 2), (LEAF2, 29, 0), (LEAF2, 50, 4), (LEAF2, 2, 30)],
                  [(LEAF2, 14, 2), (LEAF2, 33, 0), (LEAF2, 52, 8), (LEAF2, 4, 36)]],
        'back': [],
    },
})


# ---------------------------------------------------------------- third batch: Zoroark, Hisuian Zoroark,
# Luxray, Galvantula, Tropius, Furret, Flamigo
import math

def web(n, flip=False):
    """A corner cobweb n x n: rays from the corner and three threads across them."""
    rows = [['.'] * n for _ in range(n)]
    for a in (0, 22, 45, 68, 90):
        for r in range(n):
            x = round(r * math.cos(math.radians(a)))
            y = round(r * math.sin(math.radians(a)))
            if x < n and y < n:
                rows[y][x] = 'C'
    for rad in (n * 0.35, n * 0.62, n * 0.9):
        for t in range(0, 91, 3):
            x = round(rad * math.cos(math.radians(t)))
            y = round(rad * math.sin(math.radians(t)))
            if x < n and y < n and rows[y][x] == '.':
                rows[y][x] = 'g'
    out = [''.join(r) for r in rows]
    return [r[::-1] for r in out] if flip else out

FIGHT_FLAME = tint(FLAME, {'P': 'O', 'W': 'H'})
WIND = tint(ARC, {'T': 'C', 'S': 'g'})

ART.update({
    'ZoroarkMega': {
        'front': [[(GHOST, 53, 1), (GHOST_S, 2, 47), (GHOST_S, 44, 54)],
                  [(GHOST, 53, 3), (GHOST_S, 2, 45), (GHOST_S, 44, 54)]],
        'back': [(GHOST, 54, 2)],
    },
    'ZoroarkHisuiMega': {
        'front': [[(GHOST, 1, 2), (GHOST_S, 57, 2), (GHOST_S, 30, 0)]],
        'back': [(GHOST_S, 56, 4)],
    },
    'LuxrayMega': {
        'front': [[(BOLT, 1, 1), (BOLT, 1, 44)], [(BOLT, 1, 2), (BOLT, 1, 45)]],
        'back': [(BOLT, 4, 4)],
    },
    'GalvantulaMega': {
        'front': [[(web(16), 0, 0), (web(16, True), 48, 0), (SPARK, 4, 52), (SPARK, 56, 52)],
                  [(web(16), 0, 0), (web(16, True), 48, 0), (SPARK, 6, 50), (SPARK, 54, 50)]],
        'back': [(web(14), 0, 0), (web(14, True), 50, 0)],
    },
    'TropiusMega': {
        'front': [[(LEAF2, 2, 48), (SPARK, 57, 52)], [(LEAF2, 2, 50), (SPARK, 57, 50)]],
        'back': [],
    },
    'FurretMega': {
        'front': [[(FIGHT_FLAME, 3, 3), (FIGHT_FLAME, 56, 4), (FIGHT_FLAME, 57, 40)],
                  [(FIGHT_FLAME, 3, 5), (FIGHT_FLAME, 56, 2), (FIGHT_FLAME, 57, 42)]],
        'back': [(FIGHT_FLAME, 4, 4)],
    },
    'FlamigoMega': {
        'front': [[(WIND, 4, 20), (WIND, 12, 32), (FIGHT_FLAME, 6, 50)]],
        'back': [],
    },
})
