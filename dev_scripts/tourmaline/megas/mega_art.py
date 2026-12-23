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
