"""Tourmaline: what the battle backgrounds show. One function for each of them."""
from kit import *        # noqa: F401,F403
from symbols import ICONS

ALL = {}


def scene(name, seed, plat, **more):
    def deco(f):
        ALL[name] = dict(name=name, seed=seed, plat=plat, paint=f, **more)
        return f
    return deco


# ---------------------------------------------------- what one stands on
def turf(dark, mid, light, rim, earth=('3a2618', '6e4a2c', '94683e'), **kw):
    return dict(dict(kind='solid', top=(dark, mid, light), side=earth, rim=rim, thick=4, wob=0.06, tuft=(dark, mid, rim), tex=0.5), **kw)


def earth(dark, mid, light, rim, side, **kw):
    return dict(dict(kind='solid', top=(dark, mid, light), side=side, rim=rim, thick=4, wob=0.09, tex=0.55), **kw)


def slab(dark, mid, light, rim, side, **kw):
    return dict(dict(kind='solid', top=(dark, mid, light), side=side, rim=rim, thick=5.5, wob=0.1, tex=0.6, rough=0.9, grain=0.2), **kw)


def disc(dark, mid, light, glow, **kw):
    return dict(dict(kind='solid', top=(dark, mid, light), side=(mix(dark, '000000', 0.6), dark, mid), rim=light, thick=4.5, glow=glow,
                     ring=mix(glow, 'ffffff', 0.45), hex=12, tex=0.12, grain=0.05, dash=6), **kw)


GREENS = ('14402c', '24683a', '449a44', '8cd058', 'd0f088')


# ---------------------------------------------------------------- nature
@scene('plain', 101, turf('3a8a3c', '62b848', '98dc60', 'd8f890'))
def plain(c):
    c.sky(['2a62c8', '4a94e8', '9cd4f8', 'e8f6f0'])
    c.sun(52, 8, 4, size=70)
    c.clouds('ffffff', 'dceafa', '9cb8e4', 0.5, 30, -6, 40, seed=3)
    c.ridge(line(4, 29, 13, 34), 'a8bce4', '7490cc', base='b4d0ec', snow=('ffffff', 'c0d0f0'), snowy=0.25)
    c.ridge(line(8, 39, 7, 46, 3), '84c070', '5ca068', base='9cd078', rough=12, tilt=0.4)
    c.trees(44, 3, 5.5, GREENS, 5, 1.5)
    c.ground(['348a3c', '5cb448', '8cd458', 'b8ec74'], haze='a8dc80')
    u, z, t = c.depth()
    way = 8 * np.sin(z / 68.0) - 24 + z * 0.023
    d = np.abs(u - way) + (fbm(u / 2, z / 2, 5, 3) - 0.5) * 5
    c.put(smooth(6.5, 5.2, d) * (Y > HZ), ramp(['b0844c', 'd8b074', 'f0d49c'], fbm(u / 3, z / 3, 8, 3) * 1.1))
    c.blades(150, ('2c7a38', '60b848', 'b8ec70'), 5)
    c.dots(46, ['ffffff', 'ffe070', 'f8a0c8'], (0.9, 1.4))
    c.near('0c3020', 0.25)


@scene('grass', 102, turf('2c7c3c', '4cac48', '84d458', 'c8f480'))
def grass(c):
    c.sky(['3478dc', '78bcf4', 'd0f0f4'])
    c.clouds('ffffff', 'e0eefc', 'a4c4ec', 0.47, 24, -4, 30)
    c.trees(26, 7, 11, ('4c8c84', '68a88c', '8cc49c', 'b4dcac'), 8, 3, rows=1)
    c.trees(34, 7, 12, GREENS, 9, 3, rows=2)
    c.ground(['1c6434', '349044', '5cb84c', '8cd85c'], haze='5cb050')
    c.rays(200, -20, 'fff8c0', 6, 0.3, 90)
    c.blades(620, ('1c5c30', '3c9c44', 'a8e468'), 10, lean=0.3)
    c.dots(18, ['ffffff', 'f8e878'], (0.8, 1.2))
    c.near('0c2c20', 0.3)


@scene('beach', 13, earth('c8885c', 'f0b87c', 'ffdca4', 'fff0c8', ('6a3c40', '94584c', 'b87858'), spots=(('fff8e8', 'f89888'), 12)))
def beach(c):
    c.sky(['28185c', '6c2c80', 'd84c78', 'f88c58', 'ffd480'], 40)
    c.clouds('ffc890', 'e86c80', '6c3084', 0.5, 34, -4, 32, sun=(-0.3, 1), flat=3.6)
    c.sun(76, 35, 7.5, 'fff8d8', 'ff9c50', 80, 1.1)
    c.ridge(line(4, 36, 6, 40), '8c4480', '60307c', y1=39)
    c.sea(37, 52, ['f09070', 'a04c84', '5c2c78'], 'ffe8a8', 76)
    c.ground(['b06c5c', 'e0a070', 'f8c88c', 'ffe0ac'], hz=51, haze='c87868')
    wet = 53.5 + 1.6 * np.sin(X / 17.0) + 1.0 * np.sin(X / 7.0)
    c.put(smooth(1.0, 0.2, np.abs(Y - wet)) * 0.9, 'fff0e0')
    c.put(smooth(wet + 5, wet, Y) * (Y > wet) * 0.35, '8c4c70')
    c.palm(150, 53, 36, 7, ('1c1038', '30184c', '4c2858'), size=15)
    c.palm(162, 54, 27, -8, ('1c1038', '30184c', '4c2858'), size=12)
    c.palm(12, 56, 44, 10, ('1c1038', '30184c', '4c2858'), size=18)
    c.dots(20, ['fff4e0', 'f8a090', 'd88870'], (0.8, 1.4), 60)
    c.near('401848', 0.3)


@scene('cave', 108, slab('4c4058', '786880', 'a898a8', 'd8ccd4', ('1c1626', '3c3048', '5c4c64')))
def cave(c):
    c.sky(['140e20', '2c2038', '483854'])
    c.light(np.exp(-((X - 150) / 60) ** 2 - ((Y - 30) / 22) ** 2) * 0.9, '6890b8')
    for i, (b, a, l, d) in enumerate(((26, 16, '5c6084', '403c60'), (40, 14, '484460', '2c2440'))):
        c.ridge(line(11 + i, b, a, 14, 4, 0.6), l, d, rough=5, seed=i)
    top = 13 + 10 * (fbm(xs / 9, xs * 0, 21, 4, 0.6) * 2 - 1) + 7 * (noise(xs / 4.0, xs * 0, 5) > 0.66)
    c.put(smooth(0.5, -0.5, Y - top[None, :]), ramp(['0c0814', '241a30', '3c3048'], fbm(X / 5, Y / 9, 7, 4)))
    for x, h, w, le in ((34, 17, 4, -3), (40, 11, 3, 3), (118, 14, 3.5, 2), (222, 20, 4.5, 3), (214, 12, 3, -4)):
        c.crystal(x, 50, h, w, le, ('1c4c8c', '3c98d8', '8ce4f8', 'f0ffff'), '48b8f0')
    c.ground(['241a30', '3c3048', '5c4c64', '806c84'], haze='3c3858', patch=0.7)
    for x, y, r in ((18, 60, 8), (100, 56, 5), (240, 90, 12), (128, 98, 9)):
        c.rock(x, y, r, r * 0.8, ('1c1626', '4c4058', '847488'), x)
    c.motes(26, '90e0ff', r=(0.3, 0.7))
    c.near('000000', 0.4)


@scene('mountain', 107, slab('6c5c54', 'a08c78', 'd0bc9c', 'f4e4c4', ('34282c', '5c4a44', '846c5c')))
def mountain(c):
    c.sky(['2c64b8', '68a8e4', 'd0e8f4'])
    c.clouds('ffffff', 'dce8f8', '94b0dc', 0.42, 26, -6, 30)
    c.ridge(line(5, 23, 18, 30, 5), 'b4c0dc', '7884b0', base='b8ccE4'.lower(), snow=('ffffff', 'b8c8ec'), snowy=0.45)
    c.ridge(line(9, 36, 15, 20, 5, 0.55), 'c09c80', '6c5464', base='a89090', rough=5)
    c.ground(['5c4a44', '8c7460', 'b49c7c', 'd8c49c'], haze='a89484', patch=0.7)
    for x, y, r in ((26, 58, 10), (44, 54, 6), (112, 54, 6), (244, 84, 15), (130, 100, 9)):
        c.rock(x, y, r, r * 0.85, ('3c3034', '8c7464', 'e0c8a4'), x)
    c.blades(50, ('4c6434', '88a04c', 'd0d878'), 5)
    c.dots(40, ['e0cca8', '5c4a44'], (0.7, 1.5), shape=0.7)
    c.near('201820', 0.3)


@scene('water', 105, dict(kind='water', top=('1c60b0', '70c8f8', 'f0ffff'), shadow=0))
def water(c):
    c.sky(['2460c8', '58a8f0', 'bce8fc', 'f4fcfc'])
    c.sun(188, 10, 4.5, 'ffffff', 'fff0b0', 70, 0.9)
    c.clouds('ffffff', 'd8ecfc', '8cb8e8', 0.52, 30, 4, 46, sun=(0.5, -1))
    c.ridge(line(14, 42, 7, 24), '78b498', '4c8c8c', y1=46, base='90c4c0')
    c.sea(45, H, ['78ccf0', '2c8cdc', '1c64b8', '104890'], 'e0fcff', 188, 1.0)
    u, z, t = c.depth(45)
    n = np.abs(fbm(u / 7, z / 7, 55, 3) - 0.5)
    c.put(smooth(0.05, 0.01, n) * (Y > 52) * 0.35, '88dcfc')
    c.near('041c50', 0.35)


@scene('long_grass', 103, turf('6c7c30', 'a8a840', 'dccc60', 'f8ec98'))
def long_grass(c):
    c.sky(['3c4c9c', '9c78a8', 'f0a078', 'ffdc98'])
    c.sun(196, 32, 6, 'fffce0', 'ffb060', 80, 1.1)
    c.clouds('ffe0b0', 'e8a090', '806898', 0.46, 34, -4, 34, sun=(0.4, 1), flat=3.4)
    c.ridge(line(13, 37, 9, 50, 3), 'a8789c', '7c5c8c', base='d89888', rough=10)
    c.trees(41, 4, 7, ('3c3c38', '64602c', '9c8838', 'dcb850', 'ffe890'), 6, 2)
    c.ground(['5c6428', '8c8c34', 'c0b048', 'e8d470'], haze='d8a860')
    c.blades(520, ('4c5820', 'a09838', 'ffe884'), 16, lean=0.35)
    c.motes(22, 'fff0a0', 30, 100, (0.4, 0.8))
    c.near('2c2018', 0.35)


@scene('sand', 104, earth('d8b074', 'f0d498', 'fff0c0', 'fffae0', ('7c5838', 'a87c4c', 'd0a468'), spots=(('ffffff', 'f8b0a0'), 9)))
def sand(c):
    c.sky(['2468cc', '5cb0f0', 'c8f0fc'])
    c.sun(60, 10, 4.5, 'ffffff', 'fff0b0', 60)
    c.clouds('ffffff', 'dcf0fc', '90c0ec', 0.45, 26, 2, 36)
    c.sea(32, 47, ['2878c8', '38a8dc', '78dce4'], 'ffffff', 60, 0.7)
    c.ridge(line(21, 42, 7, 60, 3), 'fce8b4', 'd8b07c', base='f0d098', rough=14, tilt=1.6)
    c.ground(['c49c64', 'e0bc80', 'f4d89c', 'fff0c0'], haze='f0d8a0')
    u, z, t = c.depth()
    wave = np.sin(z / 5.0 + 3 * fbm(u / 9, z / 20, 4, 3) * 4)
    c.put((wave > 0.55) * (Y > HZ + 3) * 0.28, 'fff8dc')
    c.put((wave < -0.75) * (Y > HZ + 3) * 0.2, 'a87c50')
    c.blades(46, ('5c8c48', '90b858', 'd8e888'), 8)
    c.dots(16, ['ffffff', 'f8a8a0', 'e0905c'], (0.9, 1.5), 56)
    c.near('583820', 0.25)


@scene('desert', 14, slab('b87444', 'e0a060', 'f8cc88', 'ffe8b0', ('5c2c20', '8c4c30', 'b87044'), cracks=('8c5030', 0.6)))
def desert(c):
    c.sky(['c0603c', 'f09850', 'ffd088', 'fff0c0'])
    c.sun(200, 12, 6, 'ffffff', 'fff0a0', 90, 1.2)
    for mx, w, h, k in ((30, 20, 24, 0.0), (112, 12, 16, 0.25), (152, 7, 20, 0.25), (226, 22, 27, 0.0)):
        d = np.abs(X - mx) - w * (1 + 0.16 * (fbm(X / 4, Y / 3, mx, 3) - 0.5) * 2)
        top = 45 - h + np.clip(d, 0, None) * 1.9 + 2 * noise(X / 3, X * 0, mx)
        lay = np.sin((Y + 2 * fbm(X / 9, Y / 9, 3, 2)) * 1.5) * 0.14
        k2 = 0.62 + (mx - X) / w * -0.3 + lay + (fbm(X / 2, Y / 8, mx, 3) - 0.5) * 0.9
        cc = ramp(['702c34', 'a84c3c', 'e0804c', 'ffbc78'], k2)
        c.put(smooth(0.5, -0.5, top - Y + 0) * 0 + (Y > top) * (d < 14) * (Y < 48), cc * (1 - k) + col('f8b878') * k)
    c.ridge(line(31, 43, 5, 50, 3), 'ffd898', 'd08c54', base='f0b878', rough=14, tilt=1.8)
    c.ground(['b06c3c', 'd4945c', 'f0bc78', 'ffdca0'], haze='f8c888')
    u, z, t = c.depth()
    wave = np.sin(z / 4.0 + 12 * fbm(u / 11, z / 26, 4, 3))
    c.put((wave > 0.45) * (Y > HZ + 2) * 0.34, 'ffe8b0')
    c.put((wave < -0.7) * (Y > HZ + 2) * 0.28, '94502c')
    for x, y, r in ((98, 62, 6), (246, 92, 12)):
        c.rock(x, y, r, r * 0.8, ('5c2828', 'a85c40', 'f0b078'), x)
    c.near('40140c', 0.35)


@scene('pond', 106, dict(kind='water', top=('186068', '58c8b8', 'e8fff0'), shadow=0))
def pond(c):
    c.sky(['4c90d0', '98d0e8', 'dcf4e4'])
    c.trees(20, 9, 14, ('4c8478', '6cac94', '98ccA8'.lower(), 'c8e8bc'), 10, 3, rows=1)
    c.trees(30, 9, 14, GREENS, 10, 3, rows=2)
    c.rays(190, -25, 'fff8c8', 7, 0.45, 80)
    c.sea(46, H, ['2c6c50', '2c8878', '207080', '144c68'], 'b8f4e0', 190, 0.7)
    refl = fbm(X / 5, Y / 20, 8, 3)
    c.put(smooth(0.45, 0.65, refl) * (Y > 46) * smooth(84, 48, Y) * 0.5, '1c5840')
    for x, y, r in ((22, 60, 7), (38, 66, 5), (98, 58, 5), (118, 88, 9), (232, 92, 10), (212, 100, 7), (8, 86, 8)):
        d = np.hypot((X - x) / r, (Y - y) / (r * 0.36))
        cut = np.abs(np.arctan2(Y - y, X - x) + 0.9) < 0.22
        c.put(smooth(1.15, 0.9, np.hypot((X - x) / r, (Y - y - 1) / (r * 0.36))) * 0.5, '0c3040')
        c.put(smooth(1.05, 0.95, d) * ~cut, ramp(['2c7838', '5cb048', 'a8e068'], 0.5 - (X - x) / r * 0.4 + 0.2 * (d > 0.8)))
    for x, y in ((38, 64), (232, 89)):
        for a in (-1.2, -0.6, 0, 0.6, 1.2):
            c.blob(x + 2.6 * np.sin(a), y - 1.5 - 1.6 * np.cos(a), 1.3, 2.1, ('c04c88', 'f090b8', 'fff0f8'), 0.0)
    c.blades(40, ('1c5038', '3c9448', 'b0e070'), 12, 108, 118)
    c.near('04202c', 0.35)


@scene('building', 109, disc('a83c44', 'd05c58', 'f08c78', 'f8d880', hex=0, thick=2, tex=0.2, grain=0.2, dash=0,
                                         rings=((0.86, 0.035, 0.9), (0.52, 0.03, 0.7)), side=('541c28', '802c38', 'a84048'), rim='f8d890'))
def building(c):
    c.sky(['e8dcc4', 'f4ecd8', 'f8f0dc', 'e8d4b0'])
    c.put(((X % 16) < 8) * 0.12, 'd8b88c')
    for x in (60, 188):
        c.rect(x - 24, 3, x + 24, 35, '8c5c3c', 1.5)
        c.rect(x - 22, 5, x + 22, 33, 'b8804c', 1)
        s = (np.abs(X - x) < 20) & (Y > 7) & (Y < 31)
        c.put(s, ramp(['4c9cec', '98d4f8', 'e8fbff'], (Y - 7) / 24))
        cl = smooth(0.5, 0.62, fbm(X / 9, Y / 4, x, 4))
        c.put(s * cl * 0.9, 'ffffff')
        c.put(s * smooth(24, 25, Y + 2 * np.sin(X / 5)), '64b058')
        c.rect(x - 0.8, 7, x + 0.8, 31, 'b8804c')
        c.rect(x - 20, 18.4, x + 20, 19.8, 'b8804c')
        c.rect(x - 27, 32.5, x + 27, 35, 'd8a468')
        for d in (-1, 1):
            k = np.abs(X - x - d * 23)
            c.put(smooth(5.5, 4.5, k + np.clip(Y - 18, -9, 9) * d * 0) * (Y > 4) * (Y < 36), ramp(['a83848', 'd85c5c', 'f89888'], 0.5 + 0.5 * np.sin(X * 1.5)))
    c.rect(-16, 36, 256, 48, 'b0784c')
    c.put((Y > 36) * (Y < 48) * ((X % 20) < 1) * 0.6, '704428')
    c.rect(-16, 36, 256, 37.4, 'f0c080')
    c.rect(-16, 46, 256, 48, '8c5838')
    c.rect(112, 22, 140, 46, '7c4c30')
    for i in range(3):
        c.rect(114, 24 + i * 7.3, 138, 30 + i * 7.3, '4c2c20')
        for k in range(8):
            c.rect(114.5 + k * 2.9, 25 + i * 7.3 + (k * 7 % 3) * 0.5, 117 + k * 2.9, 30 + i * 7.3, ('d05c58', '5c90d0', '68b070', 'e8c060', '9c70c0')[(k + i * 3) % 5])
    c.planks(['9c6440', 'c08854', 'dca870', 'ecc48c'], '5c3420')
    for x in (60, 188):
        m = smooth(1, 0, np.abs(X - x - (Y - 50) * 0.5) / (18 + (Y - 48) * 0.4)) * (Y > 48) * smooth(104, 54, Y)
        c.light(m * 0.45, 'fff0c0')
    c.near('402014', 0.3)


@scene('underwater', 110, earth('5c8878', '94b894', 'c8e0b4', 'f0fcd8', ('24404c', '3c6464', '5c8c80'), spots=(('ffffff', 'f890a8', 'f8d078'), 12)))
def underwater(c):
    c.sky(['68dcf0', '2ca0dc', '1c68b8', '18488c'], 56)
    c.ridge(line(7, 32, 14, 26), '2878b0', '1c5898', base='2c70ac', rough=8)
    c.ridge(line(3, 43, 9, 18), '2c6090', '1c406c', base='285c84', rough=6, seed=2)
    c.ground(['285c70', '4c8c88', '84b898', 'bcdcac'], haze='2c6c94')
    c.rays(128, -30, 'c8ffff', 9, 0.65, 110, seed=8)
    for x, yb, h, k in ((18, 62, 34, 0), (30, 60, 22, 1), (94, 56, 26, 0), (104, 58, 16, 1), (224, 54, 32, 0), (234, 56, 20, 1), (122, 54, 14, 0)):
        for t in np.linspace(0, 1, 46):
            px, py = x + 3 * np.sin(t * 7 + x), yb - h * t
            s = c.box(px - 3, py - 1, px + 3, py + 1)
            if s:
                side = 1.9 * (1 - t * 0.7) * (1 + 0.5 * np.sin(t * 40))
                c.put_in(s, smooth(side, side - 0.7, np.hypot(X[s] - px, Y[s] - py)), mix(('1c6c54', '2c8c58')[k], ('78d888', 'b8f088')[k], t))
    for x, y, r, cc in ((48, 62, 7, ('a82c60', 'f06890', 'ffc0c0')), (114, 68, 6, ('c06028', 'f8a048', 'ffe898')), (246, 78, 11, ('7838a0', 'c070d8', 'f8c0f8')), (6, 84, 9, ('c06028', 'f8a048', 'ffe898'))):
        for i in range(9):
            a = -0.2 - i * 0.345
            for t in np.linspace(0.2, 1, 12):
                c.blob(x + np.cos(a) * r * t, y + np.sin(a) * r * t, r * 0.17, r * 0.17, cc, 0, seed=i)
    for x, y, r in ((60, 30, 1.6), (62, 24, 1.1), (58, 19, 0.8), (150, 36, 1.5), (152, 29, 1), (210, 22, 1.4), (26, 20, 1.2)):
        d = np.hypot(X - x, Y - y)
        c.put(smooth(0.6, 0.2, np.abs(d - r)) * 0.9, 'e8ffff')
    u, z, t = c.depth()
    c.light(smooth(0.05, 0.0, np.abs(fbm(u / 6, z / 8, 77, 3) - 0.5)) * (Y > HZ) * 0.4, 'a0fff0')
    c.near('04203c', 0.4)


@scene('forest', 11, turf('205c38', '3c9048', '78c858', 'c0f080', tsize=4.0))
def forest(c):
    c.sky(['102c2c', '1c4c3c', '3c8454', 'a0d88c'], 54)
    for i, (w, cc, n) in enumerate(((2.0, ('2c6450', '4c8c64', '78b080'), 13), (3.4, ('1c3c30', '345c3c', '648c50'), 8))):
        for k in range(n):
            x = LEFT + (k + c.r.uniform(0.1, 0.9)) * PW / n
            c.trunk(x, 0, 47 + i * 3, w, cc, c.r.uniform(-0.05, 0.05), k)
    c.rays(150, -36, 'f0ffb0', 8, 0.8, 104, seed=5)
    c.trees(44, 4, 7, ('0c2c20', '1c5438', '3c8c48', '84cc60'), 7, 2, y1=54)
    c.ground(['143c28', '28603c', '489048', '88c860'], haze='3c8450', hz=50)
    for x, w, b in ((16, 8, 72), (246, 9, 82), (106, 6, 60)):
        c.trunk(x, 0, b, w, ('20141c', '4c3430', '845c40', 'b88c5c'), 0.02, int(x), flare=0.9)
    top = 9 + 8 * (fbm(xs / 14, xs * 0, 21, 4, 0.6) * 2 - 1)
    c.put(smooth(1, -1, Y - top[None, :] - 3 * (noise(X / 2, Y / 2, 9) - 0.5)), ramp(['08201c', '14402c', '2c7038'], fbm(X / 3, Y / 3, 7, 3)))
    u, z, t = c.depth(50)
    c.light(smooth(0.62, 0.78, fbm(u / 6, z / 9, 61, 2)) * (Y > 50) * 0.55, 'e8f888')
    c.blades(190, ('184c30', '3c9048', 'a8e468'), 7)
    for x, y, r in ((36, 74, 4), (43, 77, 3), (222, 96, 5)):
        c.rect(x - r * 0.28, y - r, x + r * 0.28, y, 'f0e4c8', 0.3)
        c.blob(x, y - r * 1.1, r, r * 0.62, ('901c30', 'd83c40', 'f89078'), 0.0)
        c.rect(x - r * 1.1, y - r * 0.95, x + r * 1.1, y - r * 0.5, 'f0e4c8', 0.3, 0.0)
    c.motes(20, 'f0ffa0', 16, 96, (0.4, 0.8))
    c.near('04180c', 0.4)


@scene('city', 12, disc('6c7c98', '9cacc4', 'd0dcec', '48d8f8', side=('242c44', '3c4864', '60708c')))
def city(c):
    c.sky(['1c2054', '4c3c84', 'c05c8c', 'f8a078'])
    c.clouds('f8b0a0', 'a05c94', '3c3070', 0.42, 34, -4, 30, sun=(0, 1), flat=3.4)
    for lay, (b, lo, hi, cc, lit) in enumerate(((49, 12, 34, '5c4480', 0.35), (49, 8, 24, '2c2858', 0.6), (50, 4, 13, '181c40', 0.8))):
        x = LEFT - 4.0
        while x < W:
            w = c.r.randint(9, 20)
            h = c.r.uniform(lo, hi)
            c.rect(x, b - h, x + w - 1, b, cc)
            c.rect(x, b - h, x + 1, b, mix(cc, 'f8a0a0', 0.25))
            c.rect(x, b - h, x + w - 1, b - h + 0.8, mix(cc, 'f8a0a0', 0.35))
            if c.r.rand() < 0.3:
                c.rect(x + w / 2, b - h - 5, x + w / 2 + 0.6, b - h, cc)
                c.dots(0, ['ff5060'])
            for wy in np.arange(b - h + 2.5, b - 2, 3.2):
                for wx in np.arange(x + 2, x + w - 3, 2.9):
                    if c.r.rand() < lit * 0.6:
                        c.rect(wx, wy, wx + 1.3, wy + 1.7, ('ffe8a0', 'ffc870', 'a8e8ff')[c.r.randint(3)], 0, 0.5 + 0.5 * lit)
            x += w
    for x, y, cc in ((40, 24, 'ff4c98'), (132, 30, '40e0ff'), (214, 20, 'ffb040')):
        c.light(np.exp(-np.hypot(X - x, Y - y) / 7) * 0.7, cc)
        c.rect(x - 2, y - 6, x + 2, y + 6, cc, 0.6)
        c.rect(x - 1.2, y - 5, x + 1.2, y + 5, mix(cc, 'ffffff', 0.6), 0.4)
    c.ground(['343c5c', '4c5878', '68789c', '8c9cbc'], haze='5c4c84', patch=0.25)
    c.grid('20284c', 15, 0.03, 0.6, lit='98a8d0')
    for x, cc in ((40, 'ff4c98'), (132, '40e0ff'), (214, 'ffb040'), (80, 'ffe0a0')):
        c.light(np.exp(-((X - x) / 7) ** 2) * (Y > HZ) * smooth(104, 50, Y) * (0.3 + 0.7 * noise(X / 5, Y * 1.1, 3)) * 0.75, cc)
    c.near('0c0c2c', 0.4)


@scene('ash', 15, slab('605c60', '949090', 'c4c0bc', 'ece8e0', ('28262c', '48464c', '6c6a6c'), wob=0.08))
def ash(c):
    c.sky(['3c3840', '68646c', 'a09894', 'd0b8a0'])
    c.clouds('a8a0a0', '6c686c', '38343c', 0.55, 30, -6, 26, flat=2.6)
    d = np.abs(X - 92)
    top = 10 + np.clip(d - 9, 0, None) * 0.62 + 2 * fbm(X / 4, X * 0, 3, 3)
    c.put((Y > top) * (Y < 48), ramp(['3c343c', '605860', '948880'], 0.55 - (X - 92) / 70 + (fbm(X / 4 + Y / 9, Y / 9, 4, 4) - 0.5) * 1.3))
    c.light(np.exp(-np.hypot((X - 92) / 12, (Y - 9) / 5)) * 1.0, 'ff8040')
    for i in range(10):
        c.blob(92 + i * 5 + 2 * np.sin(i), 6 - i * 0.7, 5 + i * 0.9, 4 + i * 0.5, ('484048', '74686c', 'a8a0a0', 'c8c0bc'), 0.3, seed=i)
    c.trees(44, 3, 6, ('34323a', '54525a', '808084', 'b0b0ac'), 6, 2)
    c.ground(['54525a', '7c7a7e', 'a4a2a2', 'd0ccc6'], haze='a09894')
    c.blades(170, ('44444c', '88888c', 'dcd8d0'), 7)
    c.dots(70, ['f4f0ec', 'd8d4d0'], (0.5, 1.1), 0, H, persp=False)
    c.near('181418', 0.35)


@scene('snow', 16, earth('a4c0e8', 'd8e8fc', 'ffffff', 'ffffff', ('5c7cb8', '88a8dc', 'b8d0f4'), wob=0.07, rimp=0.5))
def snow(c):
    c.sky(['5c84c8', '98bce8', 'd4e4f8', 'f8ecec'])
    c.clouds('ffffff', 'dce8f8', 'a0bce4', 0.45, 30, -6, 28)
    c.ridge(line(5, 24, 15, 32, 5), 'f4f8ff', '9cb4e0', base='c8dcf4', rough=6)
    c.ridge(line(15, 40, 6, 40, 3), 'ffffff', 'b8ccf0', base='e0ecfc', rough=12)
    xs_ = sorted(c.r.uniform(LEFT, W, 26))
    for x in xs_:
        c.pine(x, 49 + c.r.uniform(-2, 1), c.r.uniform(13, 25), ('1c3c58', '34647c', '5c98a0'), 'f8fcff')
    c.ground(['98b4e0', 'c4d8f4', 'eaf2fe', 'ffffff'], haze='e0ecfc', patch=0.45, grain=0.08)
    for x, y, h in ((20, 74, 40), (250, 84, 44)):
        c.pine(x, y, h, ('18344c', '2c5870', '5090a0'), 'ffffff', 0.34)
    c.dots(80, ['ffffff'], (0.5, 1.3), 0, H, persp=False)
    c.near('34508c', 0.25)


@scene('volcano', 17, slab('3c2428', '6c403c', 'a06854', 'f8a868', ('14080c', '34181c', '5c2c28'), cracks=('ff8030', 1.0), shadowc='200000'))
def volcano(c):
    c.sky(['180810', '4c1418', 'a8301c', 'f87828'])
    c.clouds('d84c28', '701c1c', '200c14', 0.56, 30, -6, 34, sun=(0, 1.2))
    d = np.abs(X - 96)
    top = 11 + np.clip(d - 8, 0, None) * 0.66 + 2 * fbm(X / 4, X * 0, 3, 3)
    k = 0.45 - (X - 96) / 90 + (fbm(X / 4 + Y / 9, Y / 9, 4, 4) - 0.5) * 1.3
    c.put((Y > top) * (Y < 48), ramp(['14080c', '341820', '6c302c'], k))
    c.light(np.exp(-np.hypot((X - 96) / 20, (Y - 9) / 10)) * 1.6, 'ff7020')
    for s_, w in ((-0.55, 1.6), (0.1, 2.1), (0.62, 1.4)):
        x = 96 + s_ * (Y - 9) * 0.9 + 2.5 * np.sin(Y / 4 + s_ * 9)
        m = smooth(w, w * 0.3, np.abs(X - x)) * (Y > 11) * (Y < 48)
        c.light(np.exp(-np.abs(X - x) / 4) * (Y > 11) * (Y < 48) * 0.5, 'ff6010')
        c.put(m, 'ff9030')
        c.put(smooth(w * 0.5, 0.1, np.abs(X - x)) * (Y > 11) * (Y < 48), 'fff080')
    c.ridge(line(9, 44, 7, 16, 5, 0.6), '5c2424', '1c0c10', rim='f87030')
    c.ground(['1c0e14', '34181c', '543028', '7c4838'], haze='7c2c1c', patch=0.7)
    c.glowing('f85818', 'fff088', 0.045, 9)
    for x, y, r in ((22, 62, 10), (118, 98, 9), (244, 90, 13)):
        c.rock(x, y, r, r * 0.9, ('14080c', '44242c', '9c5444'), x)
    c.motes(34, ['ffb050', 'ff7030'], r=(0.4, 0.9))
    c.near('100000', 0.35)


@scene('burial_ground', 18, slab('4c4864', '7c789c', 'b0acd0', 'd8d4f8', ('18142c', '302c4c', '504c70')))
def burial_ground(c):
    c.sky(['0c0c28', '241c50', '4c3c80', '8c6ca8'])
    c.stars(50, big=3)
    c.moon(196, 14, 9)
    c.clouds('9c88c8', '4c3c7c', '1c1844', 0.42, 36, 4, 40, sun=(0.6, -0.6), flat=3.6)
    c.ridge(line(7, 38, 9, 36, 4), '3c2f64', '241c48', base='5c4888', rough=9)
    for x, h, le in ((14, 42, 1), (236, 36, -1)):
        for t in np.linspace(0, 1, 60):
            px = x + le * 5 * np.sin(t * 2.4)
            c.blob(px, 58 - h * t, 3.2 * (1 - t) + 0.6, 1.6, ('08081c', '141030', '2c2450'), 0)
        for b in range(9):
            t0 = 0.4 + b * 0.065
            bx, by = x + le * 5 * np.sin(t0 * 2.4), 58 - h * t0
            dr = (1 if b % 2 else -1)
            for t in np.linspace(0, 1, 24):
                c.blob(bx + dr * 15 * t * (1.2 - t0 * 0.6), by - 7 * t ** 1.3 - 1.5 * np.sin(t * 9 + b), 1.1 * (1 - t) + 0.25, 0.9 * (1 - t) + 0.25, ('08081c', '141030', '2c2450'), 0)
    c.ground(['1c2038', '2c3450', '485070', '6c7498'], haze='5c4c88')
    c.blades(90, ('182034', '3c4c64', '7c90a8'), 7)
    for x, y, h, k in ((38, 58, 12, 0), (62, 55, 9, 1), (88, 57, 10, 0), (112, 56, 9, 1), (22, 80, 19, 1), (128, 94, 20, 0), (246, 94, 24, 0)):
        w = h * 0.38
        s = np.exp(-((X - x - 2) / (w * 1.5)) ** 2 - ((Y - y) / 1.8) ** 2)
        c.shade(s * 0.7)
        if k:
            c.rect(x - w, y - h, x + w, y, '504c70', w * 0.9)
            c.rect(x - w, y - h * 0.5, x + w, y, '504c70')
            c.rect(x - w + 0.9, y - h + 0.9, x + w * 0.5, y, '8884ac', w * 0.7, 0.8)
        else:
            c.rect(x - w * 0.3, y - h, x + w * 0.3, y, '6c6890')
            c.rect(x - w, y - h * 0.76, x + w, y - h * 0.5, '6c6890')
            c.rect(x - w * 0.3, y - h, x - w * 0.05, y, 'a8a4cc')
            c.rect(x - w, y - h * 0.76, x + w, y - h * 0.68, 'a8a4cc')
    fog = fbm(X / 26, Y / 7, 88, 4)
    c.light(smooth(0.45, 0.8, fog) * smooth(36, 52, Y) * smooth(96, 62, Y) * 0.55, 'a8a0f0')
    for x, y in ((74, 42), (136, 38), (216, 50)):
        c.light(np.exp(-np.hypot(X - x, Y - y) / 5) * 0.9, '60c8ff')
        c.blob(x, y, 2, 2.6, ('3c90f0', '90e0ff', 'ffffff'), 0)
    c.near('04041c', 0.4)


@scene('soaring', 19, dict(kind='cloud', top=('84a8e4', 'c0d4f8', 'ffffff', 'ffffff'), shadow=0.5, shadowc='4868b0'))
def soaring(c):
    c.sky(['1c4cb4', '3c88e4', '90ccf8', 'e0f4fc'], 60)
    c.sun(60, 12, 6, 'ffffff', 'fff4c0', 90, 1.1)
    c.stars(10, y1=14, big=0)
    c.clouds('ffffff', 'e4f0fc', 'a0c4f0', 0.4, 22, 8, 40)
    for i, (y, a, l, m, d) in enumerate(((44, 8, 'e0ecfc', '9cbcec', '5c8cd8'), (56, 9, 'f0f6ff', 'a8c4f0', '6898dc'), (76, 12, 'ffffff', 'b4ccf4', '74a0e0'), (102, 14, 'ffffff', 'c0d6f6', '80a8e4'))):
        x = LEFT - 8
        k = 0
        while x < W + 10:
            r = c.r.uniform(0.8, 1.3) * a
            c.blob(x, y + c.r.uniform(-3, 3), r * 1.3, r * 0.8, (d, m, l, l), 0.2, seed=i * 31 + k, leaf=4)
            x += r * 1.0
            k += 1
        c.put(smooth(y + 2, y + a, Y) * (Y > y), mix(m, d, 0.85 if i < 3 else 0.3))
    c.rays(60, 0, 'ffffff', 8, 0.18, 70)


@scene('puddle', 20, earth('4c5448', '788468', 'a8b488', 'd4e0a8', ('242420', '403c34', '645c4c')))
def puddle(c):
    c.sky(['2c3c54', '4c6480', '8098ac', 'acbcc0'])
    c.clouds('a8b8c8', '64788c', '30405c', 0.72, 32, -10, 36)
    c.trees(30, 8, 12, ('384c5c', '4c6870', '6c8c8c', '98b4a8'), 9, 3, rows=1)
    c.trees(38, 6, 10, ('142c2c', '28503c', '4c7c4c', '88ac6c'), 8, 3)
    c.ground(['343c34', '545c48', '7c8460', 'a8ac7c'], haze='788c84')
    c.puddles('3c5870', 'c8dce8', 0.5, 9)
    c.blades(120, ('243828', '54783c', 'a8c868'), 7)
    r = c.r
    for _ in range(130):
        x, y, l = r.uniform(LEFT, W + 20), r.uniform(-4, H), r.uniform(5, 10)
        s = c.box(x - l * 0.35, y, x, y + l)
        if s:
            t = (Y[s] - y) / l
            c.put_in(s, smooth(0.55, 0.15, np.abs(X[s] - x + t * l * 0.3)) * (t > 0) * (t < 1) * 0.5, 'd8ecf8')
    for _ in range(24):
        x, y = r.uniform(LEFT, W), r.uniform(56, H)
        k = 1 + (y - 50) / 26
        c.put(smooth(0.3, 0.05, np.abs(np.hypot((X - x) / k, (Y - y) / k * 2.8) - 1.4)) * 0.7, 'e0f0f8')
    c.near('0c1420', 0.3)


@scene('marsh', 21, turf('446048', '70905c', 'a8bc78', 'd8e8a0', ('282820', '484434', '6c644c')))
def marsh(c):
    c.sky(['6c98a8', 'a0c0bc', 'd4dcc4', 'f0e8c8'])
    c.trees(28, 8, 13, ('7ca09c', '94b4a4', 'b0c8ac', 'ccd8b8'), 10, 3, rows=1)
    c.trees(38, 6, 10, ('3c5c54', '587c60', '84a070', 'b4c48c'), 9, 3)
    c.ground(['3c5444', '5c7850', '88a064', 'b8c484'], haze='b0c0a0')
    c.puddles('5c8484', 'd8e8d8', 0.52, 10)
    for x, y, h in ((14, 64, 20), (20, 66, 26), (28, 65, 18), (104, 58, 15), (110, 59, 18), (228, 96, 30), (238, 98, 36), (248, 97, 28), (122, 104, 26)):
        c.rect(x - 0.45, y - h, x + 0.45, y, '5c7c40', 0.2)
        c.blob(x, y - h, 1.5, 4, ('4c2c20', '8c5838', 'c08c58'), 0)
        c.rect(x - 0.3, y - h - 7, x + 0.3, y - h - 3, '8c9c58', 0.2)
    c.blades(150, ('34503c', '6c9050', 'd0e090'), 11)
    fog = fbm(X / 30, Y / 6, 88, 4)
    c.light(smooth(0.48, 0.8, fog) * smooth(30, 46, Y) * smooth(84, 56, Y) * 0.5, 'f0f0d8')
    c.near('182820', 0.3)


@scene('swamp', 22, turf('28443c', '44684c', '74985c', 'b0d478', ('14141c', '2c2c30', '484840')))
def swamp(c):
    c.sky(['0c1428', '1c3440', '34605c', '64907c'])
    c.stars(24, big=2, y1=26)
    c.moon(70, 13, 7, 'e8f8d8', 'a8c8a8', '60a890', phase=-3)
    fog = fbm(X / 30, Y / 7, 88, 4)
    for k in range(13):
        x = LEFT + (k + c.r.uniform(0.1, 0.9)) * PW / 13
        c.trunk(x, 4, 48, 1.6, ('244448', '34585c', '4c7470'), c.r.uniform(-0.12, 0.12), k)
    c.light(smooth(0.4, 0.8, fog) * smooth(16, 40, Y) * (Y < 50) * 0.35, '80c8b0')
    c.trees(43, 4, 7, ('0c2024', '1c3c38', '34604c', '5c8c5c'), 7, 2)
    c.ground(['142828', '244038', '3c604c', '648c64'], haze='34605c')
    c.puddles('1c4048', '90d8b8', 0.55, 10)
    for x, w, b in ((22, 7, 66), (240, 8, 84)):
        c.trunk(x, -4, b, w, ('080c14', '1c2428', '34403c', '5c6c54'), 0.06 if x < 99 else -0.06, int(x), flare=1.3)
        for k in range(7):
            vx, vl = x - 14 + k * 5, 10 + (k * 37 % 15)
            c.rect(vx - 0.5, 0, vx + 0.5, vl, '2c5040', 0.2)
    c.blades(130, ('142c28', '3c6c48', '94c870'), 9)
    c.motes(24, ['d0ff80', '80ffc8'], 20, 100, (0.5, 0.9), 0.9)
    c.near('000c10', 0.4)


@scene('ice', 23, slab('6ca8dc', 'a8dcf8', 'e4fbff', 'ffffff', ('1c4484', '3c78bc', '74b4e4'), cracks=('ffffff', 0.6), tex=0.4))
def ice(c):
    c.sky(['0c2458', '1c4c94', '3c8ccc', '98dcf4'], 54)
    c.light(np.exp(-((X - 120) / 60) ** 2 - ((Y - 36) / 20) ** 2) * 0.8, 'a0f0ff')
    c.ridge(line(11, 30, 17, 15, 4, 0.6), '5cacdc', '2c64ac', rough=5, base='78c4e8')
    for x, h, w, le in ((26, 34, 7, -5), (38, 24, 5, 3), (14, 22, 5, -6), (106, 22, 5, 3), (114, 15, 4, -2), (212, 32, 7, 4), (224, 24, 5, -3), (236, 36, 8, 3)):
        c.crystal(x, 52, h, w, le, ('2c6cb8', '64b4e8', 'b4ecfc', 'ffffff'), '58c0ff')
    x = LEFT
    while x < W:
        h, w = c.r.uniform(5, 19), c.r.uniform(2, 4)
        m = smooth(0.4, -0.4, np.abs(X - x) - w * (1 - Y / h)) * (Y < h)
        c.put(m, ramp(['3c80c8', '90d4f4', 'f4ffff'], 0.6 - (X - x) / w * 0.5))
        x += w * 1.5
    c.ground(['4c94d0', '80c4ec', 'b4e8fc', 'ecfcff'], haze='7cc8ec', patch=0.55, grain=0.05)
    u, z, t = c.depth()
    c.put(smooth(0.03, 0.005, np.abs(fbm(u / 9, z / 12, 7, 3) - 0.5)) * (Y > HZ) * 0.55, 'ffffff')
    c.light(smooth(0.5, 0.9, noise(X / 7, Y / 40, 12)) * (Y > HZ) * smooth(90, 50, Y) * 0.4, 'ffffff')
    c.motes(30, 'ffffff', r=(0.4, 0.8))
    c.near('0c2c6c', 0.35)


@scene('sky_pillar', 24, disc('5c7868', '8cac90', 'c4dcb8', '58f0b0', thick=6, tex=0.5, grain=0.2, wob=0.02))
def sky_pillar(c):
    c.sky(['14285c', '2c60a0', '60a8cc', 'c8e8dc'])
    c.stars(26, y1=20, big=3)
    c.clouds('ffffff', 'c4dcec', '6c98c8', 0.66, 26, 20, 52, sun=(-0.6, -1))
    for x, t, w, br in ((22, -2, 7, 0), (66, 14, 5, 7), (112, -2, 5, 0), (214, 6, 6, 8), (246, -2, 8, 0)):
        c.column(x, t, 54, w, ('2c4448', '5c7c74', '98b89c', 'd8ecc8'), broken=br, band='58f0b0')
        for k in range(4):
            c.blob(x + c.r.uniform(-w, w), c.r.uniform(18, 52), 2.5, 2, ('1c5038', '4c9450', 'a0d870'), 0.5, seed=k)
    c.ground(['405c54', '5c8070', '88a88c', 'b8d0a8'], haze='8cb8a8', patch=0.5, grain=0.18)
    c.grid('28443c', 17, 0.045, 0.75, lit='b8d8b0')
    u, z, t = c.depth()
    c.put(smooth(0.6, 0.68, fbm(u / 8, z / 10, 9, 4)) * (Y > HZ) * 0.6, '4c9450')
    c.motes(16, '90ffc8')
    c.near('081c24', 0.35)


@scene('distortion_world', 25, slab('2c2444', '54447c', '8c78b8', 'c0a8f0', ('08061a', '1c1438', '3c2c60'), cracks=('58f8d8', 0.9)))
def distortion_world(c):
    c.sky(['0c0820', '1c1440', '3c2464', '28506c'])
    for cx, cy, k, cc in ((70, 20, 1, 'b060f0'), (196, 14, -1, '40d8d8')):
        d, a = np.hypot(X - cx, (Y - cy) * 1.5), np.arctan2((Y - cy) * 1.5, X - cx)
        sp = np.sin(a * 2 * k + np.log(d + 1) * 5.0)
        c.light(smooth(0.1, 1, sp) * np.exp(-d / 30) * 1.4, cc)
        c.light(np.exp(-d / 5), 'ffffff')
    for x, y, w, h, up in ((32, 32, 17, 15, 1), (118, 20, 12, 11, -1), (150, 38, 9, 8, 1), (230, 30, 15, 15, 1), (100, 42, 6, 5, 1)):
        d = (Y - y) * up
        half = w * (1 - np.clip(d / h, 0, 1) ** 0.8) * (0.86 + 0.28 * noise(Y / 2, Y * 0 + x, 3))
        m = smooth(0.6, -0.4, np.abs(X - x) - half) * (d > 0) * (d < h)
        c.put(m, ramp(['0c081c', '342858', '6c58a0'], 0.5 - (X - x) / w * 0.5 + (fbm(X / 3, Y / 3, 8, 3) - 0.5)))
        c.rect(x - w, y - (1.2 if up > 0 else 0), x + w, y + (0 if up > 0 else 1.2), '8c78c8', 0.5)
        c.light(np.exp(-np.abs(d) / 1.6) * (np.abs(X - x) < w) * 0.5, '60f0d8')
    c.ground(['100c24', '1c163c', '30245c', '503c8c'], haze='2c3c64', patch=0.7)
    c.glowing('38d8c0', 'e0fff8', 0.03, 12)
    c.motes(24, ['70ffe0', 'd090ff'])
    c.near('04000c', 0.4)


@scene('space', 26, slab('5c5c74', '9090a8', 'c8c8dc', 'f4f4ff', ('1c1c30', '3c3c54', '60607c'), wob=0.05))
def space(c):
    c.sky(['04041c', '0c0c34', '1c1854'])
    neb = fbm(X / 34 + 2 * fbm(X / 30, Y / 30, 2), Y / 20, 3, 5)
    c.light(smooth(0.48, 0.8, neb) * (Y < 60) * 0.9, '7040d0')
    c.light(smooth(0.5, 0.82, fbm(X / 28, Y / 16 + 5, 31, 5)) * (Y < 60) * 0.7, '2080e0')
    c.stars(130, big=7)
    d = np.hypot(X - 66, Y - 22)
    c.light(np.exp(-np.maximum(d - 15, 0) / 5) * 0.8, '58a8ff')
    c.put(smooth(15.4, 14.6, d), ramp(['081c50', '1c5cb0', '48a8e8', 'c0f0ff'], 0.72 - (X - 66) / 24 - (Y - 22) / 60 + (fbm(X / 7, Y / 4, 9, 5) - 0.5) * 0.9))
    r = np.hypot(X - 66, (Y - 22 - (X - 66) * 0.22) * 4.6)
    ring = smooth(2.5, 1.5, np.abs(r - 25)) * 0.8 + smooth(1, 0.5, np.abs(r - 20.5)) * 0.6
    c.put(ring * ~((d < 15) & (Y < 22 + (X - 66) * 0.22)), 'e8d8f8')
    c.ground(['3c3c54', '5c5c78', '8888a4', 'bcbcd4'], hz=49, patch=0.6)
    for x, y, rr in ((24, 64, 13), (98, 58, 7), (118, 90, 16), (236, 92, 15), (200, 104, 9)):
        e = np.hypot((X - x) / rr, (Y - y) / (rr * 0.32))
        c.put(smooth(1.05, 0.9, e) * (Y > 49), ramp(['34344c', '6c6c88', '9898b4'], 0.3 + (Y - y) / (rr * 0.5) * 0.5))
        c.put(smooth(0.13, 0.04, np.abs(e - 1)) * (Y > y - 1) * 0.8, 'dcdcf0')
    c.near('04041c', 0.4)


@scene('ultra_space', 27, disc('9c8cd8', 'd0c8f8', 'ffffff', '60f0ff', side=('4c3c98', '7c6cc8', 'b0a4f0')))
def ultra_space(c):
    c.sky(['3c1c8c', '9c4cd0', 'f898d8', 'fff0e0'])
    d, a = np.hypot(X - 88, (Y - 20) * 1.35), np.arctan2((Y - 20) * 1.35, X - 88)
    c.light(smooth(0.2, 1, np.sin(a * 5 + d * 0.16)) * np.exp(-d / 40) * 1.0, '60e0ff')
    c.light(np.exp(-d / 9) * 2, 'ffffff')
    c.put(smooth(1.4, 0.5, np.abs(d - 13 - 2 * np.sin(a * 7))) * 0.9, 'f0ffff')
    for i in range(26):
        x = LEFT + i * 10.6 + c.r.uniform(-3, 3)
        h = c.r.uniform(8, 30)
        c.crystal(x, 51, h, h * 0.16 + 1, c.r.uniform(-5, 5), ('8060d0', 'b898f0', 'e8d0ff', 'ffffff') if i % 3 else ('3c90d8', '80d4f8', 'd0f8ff', 'ffffff'))
    c.ground(['9c84e0', 'c0a8f4', 'e0d0ff', 'fff4ff'], haze='f0c0f0', patch=0.5, grain=0.04)
    c.grid('8060d0', 17, 0.03, 0.45, rot=True, lit='ffffff')
    c.light(smooth(0.5, 0.95, noise(X / 8, Y / 60, 12)) * (Y > HZ) * smooth(96, 50, Y) * 0.6, 'c0ffff')
    c.motes(30, ['ffffff', 'a0ffff'], r=(0.4, 1.0))
    c.near('3c2490', 0.25)


# ---------------------------------------------------------------- arenas
def stadium(c, a):
    """a hall with people, lamps and a large screen. a = its colours."""
    acc, lit, wall = a['accent'], a['light'], a['wall']
    c.sky([mix(wall, '000000', 0.72), mix(wall, '000000', 0.45), wall, mix(wall, acc, 0.25)])
    # the rows of seats bend around the field
    bow = ((X - 120) / 130) ** 2 * 7
    v = Y + bow
    for i in range(7):
        y0 = 12 + i * 4.6
        m = (v > y0) * (v < y0 + 4.6)
        c.put(m, mix(mix(wall, '000000', 0.5 - i * 0.05), acc, 0.1))
        c.put((np.abs(v - y0) < 0.45) * 1.0, mix(wall, acc, 0.45))
        for k in range(74):
            x = LEFT + (k + (i % 2) * 0.5) * 3.7 + c.r.uniform(-0.6, 0.6)
            y = y0 + 2.5 - ((x - 120) / 130) ** 2 * 7
            s = c.box(x - 1, y - 2, x + 1, y + 2)
            if s is None or c.r.rand() < 0.08:
                continue
            cc = a.get('crowd', ('f0c8a0', 'e08868', '78a0e0', 'e8d878', '90c890', 'c890d0', 'f0f0f0'))[c.r.randint(7)]
            cc = mix(mix(cc, wall, 0.42), '000000', 0.24 - i * 0.03)
            c.put_in(s, smooth(1.35, 0.9, np.hypot(X[s] - x, (Y[s] - y - 1.4) * 0.9)), mix(cc, '000000', 0.25))
            c.put_in(s, smooth(0.95, 0.5, np.hypot(X[s] - x, Y[s] - y)), cc)
    c.put((v < 12) * 1.0, mix(wall, '000000', 0.72))
    for i in range(-1, 9):      # beams of the roof
        c.put(smooth(0.9, 0.4, np.abs(X - 8 - i * 32 + (Y - 6) * (i - 3.5) * 0.5)) * (v < 12) * 0.8, mix(wall, '000000', 0.35))
    if a.get('open'):
        o = a['open']
        c.put((v < 12) * 1.0, ramp(o, Y / 12))
        c.put((v < 12) * smooth(0.5, 0.64, fbm(X / 14, Y / 5, 3, 4)) * 0.9, 'ffffff')
    c.put(smooth(1.0, 0.5, np.abs(v - 12)), mix(acc, 'ffffff', 0.3))
    # the lamps and their light
    for x in (20, 76, 164, 220):
        y = 9 - ((x - 120) / 130) ** 2 * 7
        for k in range(-2, 3):
            c.rect(x + k * 2.6 - 0.9, y - 1.2, x + k * 2.6 + 0.9, y + 1.2, 'ffffff', 0.5)
        c.light(np.exp(-np.hypot((X - x) / 9, (Y - y) / 5)) * 1.0, mix(lit, 'ffffff', 0.4))
        aim = (150 - x) * 0.5
        d = np.abs(X - x - aim * (Y - y) / 60) / (4 + (Y - y) * 0.3)
        c.light(smooth(1, 0.1, d) * (Y > y) * smooth(92, 10, Y) * 0.22, lit)
    # the screen
    c.rect(96, 9, 144, 37, mix(wall, '000000', 0.7), 1.5)
    c.rect(97.2, 10.2, 142.8, 35.8, mix(acc, '000000', 0.72), 1)
    c.put((np.abs(X - 120) < 22) * (Y > 11) * (Y < 35) * smooth(0.3, 1, np.sin((X + Y) * 0.55)) * 0.25, acc)
    c.light(np.exp(-np.hypot((X - 120) / 30, (Y - 23) / 16) ** 2) * 0.32, acc)
    c.bits(ICONS[a['symbol']], 120, 23, 2.2, mix(acc, 'ffffff', 0.2), acc, 'ffffff')
    # the wall around the field, with a strip of light
    c.rect(-16, 43, 256, 49, mix(wall, '000000', 0.45))
    c.rect(-16, 44.4, 256, 46, acc)
    c.put((np.abs(Y - 45.2) < 0.8) * (((X + 4) % 32) < 16) * 0.85, mix(acc, 'ffffff', 0.55))
    c.light(np.exp(-np.abs(Y - 45.2) / 3) * 0.5, acc)


def court(c, line_, power=0.85):
    """the lines of the field"""
    t = np.clip(Y - HZ, 0, None) + 20.0
    u, z = (X - 120) * 68 / t, 1500.0 / t
    px = 68 / t
    for a, b in ((-104, 104),):
        for e in (a, b):
            c.put(smooth(1.6 + px, 1.0, np.abs(u - e)) * (Y > 52) * power, line_)
    for e in (54.5,):
        c.put(smooth(0.9, 0.4, np.abs(Y - e)) * (np.abs(u) < 104) * power, line_)
    c.put(smooth(0.8, 0.3, np.abs(Y - 77)) * (np.abs(u) < 104) * power, line_)
    d = np.hypot((X - 120) / 34, (Y - 77) / 10)
    c.put(smooth(0.05, 0.015, np.abs(d - 1)) * power, line_)


def shine(c, cc, power=0.5):
    """a polished floor: the lamps are mirrored in it"""
    for x in (20, 76, 120, 164, 220):
        c.light(np.exp(-((X - x) / 8) ** 2) * (Y > HZ) * smooth(100, 50, Y) * (0.5 + 0.5 * noise(X / 6, Y * 0.9, 8)) * power, cc)


def arena(name, seed, symbol, accent, light, wall, plat, **more):
    def deco(f):
        def paint(c):
            stadium(c, dict(accent=accent, light=light, wall=wall, symbol=symbol, **more))
            f(c)
            c.near('000000', 0.35)
        ALL[name] = dict(name=name, seed=seed, plat=plat, paint=paint)
        return f
    return deco


@arena('arena_normal', 40, 'star', 'f06060', 'fff0e0', '54404c', disc('a88c80', 'dcc8b8', 'fff8ec', 'ff8070'))
def arena_normal(c):
    c.ground(['a88c74', 'c8b098', 'dcc8b0', 'f0e0cc'], haze='a07c74', patch=0.15, grain=0.05)
    c.grid('8c7060', 15, 0.025, 0.4, alt='f8ecd8')
    court(c, 'ffffff')
    shine(c, 'fff8f0', 0.35)


@arena('arena_rock', 41, 'rock', 'e0a850', 'ffe8b8', '4c3c34', slab('7c6450', 'b4946c', 'e4c898', 'fff0c8', ('34241c', '64483c', '94745c')))
def arena_rock(c):
    c.ground(['6c5444', '947658', 'bc9c74', 'dcc49c'], haze='7c6450', patch=0.7)
    u, z, t = c.depth()
    c.put(smooth(0.03, 0.008, np.abs(fbm(u / 6, z / 9, 7, 3) - 0.5)) * (Y > HZ) * 0.6, '4c3428')
    for x, y, r in ((14, 62, 12), (34, 58, 7), (108, 57, 7), (244, 92, 16), (126, 102, 11), (4, 84, 9)):
        c.rock(x, y, r, r * 0.95, ('3c2c28', '8c6c54', 'e4c494'), x)


@arena('arena_fight', 42, 'fist', 'f05038', 'ffd8a8', '582820', disc('a05c38', 'd8945c', 'ffd8a0', 'ff7048', hex=8))
def arena_fight(c):
    c.planks(['8c4c30', 'b87044', 'd89860', 'f0bc84'], '502418')
    court(c, 'e04030', 0.8)
    shine(c, 'ffe0b0', 0.45)


@arena('arena_electric', 43, 'bolt', 'ffd820', 'fff8a0', '282c5c', disc('3c4478', '6c78b8', 'b0c0f8', 'ffe848'), crowd=('ffe070', 'a0b0ff', '78a0e0', 'e8d878', '90c8e8', 'c8a0f0', 'f0f0f0'))
def arena_electric(c):
    c.ground(['20244c', '2c3468', '3c4888', '5464a8'], haze='2c3060', patch=0.2, grain=0.05)
    c.grid('ffd830', 17, 0.02, 0.75, lit='141838')
    for x in (30, 66, 176, 212):
        c.column(x, 28, 50, 2.6, ('282c50', '5c6890', 'a8b8e0', 'ffffff'), flutes=1)
        c.blob(x, 27, 3.8, 3.2, ('c89010', 'ffe040', 'fffcd0', 'ffffff'), 0)
        c.light(np.exp(-np.hypot(X - x, Y - 27) / 5) * 0.9, 'ffe860')
    for x0, x1 in ((30, 66), (176, 212)):
        y = 27 + 7 * (fbm(X / 5, X * 0, x0, 4, 0.7) - 0.5) * 2
        m = (X > x0) * (X < x1)
        c.light(np.exp(-np.abs(Y - y) / 2.4) * m * 0.9, 'ffe040')
        c.put(smooth(0.9, 0.3, np.abs(Y - y)) * m, 'ffffe8')
    shine(c, 'fff080', 0.5)


@arena('arena_fire', 44, 'flame', 'ff6820', 'ffc070', '4c1818', slab('4c3030', '7c4c40', 'b87c5c', 'ffb060', ('180c10', '3c2020', '683830'), glow='ff7020', rings=((0.84, 0.03, 0.9),), ring='ffc060', wob=0.02))
def arena_fire(c):
    c.ground(['241014', '3c1c1c', '5c302c', '7c483c'], haze='6c2c20', patch=0.6)
    c.glowing('f86018', 'fff088', 0.035, 9)
    for x, h in ((14, 26), (66, 20), (176, 20), (228, 26)):
        c.rect(x - 5, 46, x + 5, 51, '2c1c20', 1)
        for k in range(14):
            t = k / 13
            c.blob(x + 2.2 * np.sin(t * 6 + x), 46 - h * t, 5 * (1 - t) ** 0.7 + 0.5, 4 * (1 - t) + 1, ('e83810', 'ff8820', 'ffd850', 'fffcd0'), 0.3, seed=k + x, sun=(0, 0.7))
        c.light(np.exp(-np.hypot((X - x) / 9, (Y - 38) / 14) ** 2) * 0.7, 'ff7020')
    c.motes(26, ['ffc060', 'ff8030'], r=(0.4, 0.8))


@arena('arena_flying', 45, 'wing', '50a8f8', 'ffffff', '5880b8', disc('98bce0', 'd8ecfc', 'ffffff', '60c0ff', side=('4c6ca0', '84a8d4', 'b8d4f0')), open=('2c70d0', '70b8f4', 'c8ecfc'))
def arena_flying(c):
    c.ground(['98b8dc', 'bcd8f0', 'dceefa', 'f8fcff'], haze='a8c8e8', patch=0.15, grain=0.03)
    c.grid('88a8d4', 17, 0.025, 0.6, alt='ffffff', rot=True)
    for k in range(5):
        y = 58 + k * 11 + 3 * np.sin(X / 24 + k * 2)
        c.put(smooth(1.2, 0.2, np.abs(Y - y)) * smooth(0.45, 0.7, fbm(X / 30, X * 0 + k, 3, 2)) * 0.8, 'ffffff')
    court(c, '50a0f0', 0.7)


@arena('arena_psychic', 46, 'eye', 'f070d0', 'f8c8ff', '40205c', disc('7c5ca8', 'b894e0', 'f0d8ff', 'ff80e0'), crowd=('f0a0e0', 'c088f0', '78a0e0', 'e8b8f8', '90a8f0', 'c890d0', 'f0f0f0'))
def arena_psychic(c):
    c.ground(['4c3080', '6c48a4', '9068c4', 'b894e4'], haze='5c3488', patch=0.2, grain=0.04)
    u, z, t = c.depth()
    d = np.hypot(u * 1.0, (z - 26) * 0.22)
    c.light(smooth(0.5, 1, np.sin(d * 1.2)) * (Y > HZ) * 0.35, 'ff80e0')
    for x, y, r in ((30, 30, 5), (62, 20, 3.4), (178, 20, 3.4), (208, 30, 5)):
        c.light(np.exp(-np.hypot(X - x, Y - y) / (r * 1.3)) * 0.8, 'ff70e0')
        c.blob(x, y, r, r, ('5c1c90', 'b858e0', 'ffa8f8', 'ffffff'), 0.0)
        c.put(smooth(0.1, 0.02, np.abs(np.hypot((X - x) / (r * 1.7), (Y - y) / (r * 0.5)) - 1)) * 0.9, 'ffe0ff')
    shine(c, 'f8c0ff', 0.5)


@arena('arena_water', 47, 'drop', '40b0f8', 'd0f4ff', '204070', disc('7ca8d0', 'c8e4f8', 'ffffff', '50d0ff', side=('2c5088', '5c88bc', '98c0e4')))
def arena_water(c):
    c.sea(HZ, H, ['5cc4f0', '38a4e8', '2484d4', '1c68b8'], 'f0ffff', None, 0.9)
    u, z, t = c.depth()
    n = np.abs(fbm(u / 5, z / 9, 55, 3) - 0.5)
    c.put(smooth(0.06, 0.012, n) * (Y > HZ) * 0.55, 'b8f0ff')
    tt = np.clip(Y - HZ, 0, None) + 20.0
    for e in (-70, 70):
        m = smooth(3.0, 2.0, np.abs((X - 120) * 68 / tt - e)) * (Y > 51)
        c.put(m, 'f04848')
        c.put(m * ((1500 / tt % 8) < 4), 'ffffff')
    for x in (12, 228):
        for k in range(20):
            t = k / 19
            c.blob(x + (18 * t if x < 99 else -18 * t), 46 - 62 * t * (1 - t) * 1.6, 1.8, 1.8, ('60c0f0', 'c8f4ff', 'ffffff'), 0.1, seed=k)
    shine(c, 'ffffff', 0.35)


@arena('arena_grass', 48, 'leaf', '70d850', 'f0ffc0', '204830', turf('3c9440', '68c04c', 'a8e868', 'e8ffa0', glow='b0ff70', rings=((0.84, 0.03, 0.8),), ring='f0ffc8'))
def arena_grass(c):
    c.ground(['2c803c', '48a044', '6cbc50', '90d864'], haze='3c7c44', patch=0.15, grain=0.16)
    tt = np.clip(Y - HZ, 0, None) + 20.0
    c.put((((X - 120) * 68 / tt / 30) % 2 > 1) * (Y > HZ) * 0.3, 'b0f080')
    court(c, 'ffffff')
    for x in range(-12, 256, 15):
        c.blob(x + 3, 49, 7, 5, GREENS, 0.4, seed=x + 20)
        for k in range(3):
            c.blob(x + c.r.uniform(-4, 9), 48 + c.r.uniform(-3, 2), 1.3, 1.2, (('e04878', 'ff98b8', 'fff0f0'), ('e8b020', 'fff080', 'fffff0'))[k % 2], 0)
    c.blades(80, ('2c7c38', '60b848', 'd0f888'), 5)


@arena('arena_poison', 49, 'bubble', 'b860f0', 'e8c0ff', '341c48', disc('5c4478', '8c70a8', 'd0b8e8', 'b8ff50', side=('1c1028', '3c2850', '644880')))
def arena_poison(c):
    c.ground(['2c1c3c', '443058', '604878', '806898'], haze='442c5c', patch=0.3)
    c.grid('1c1028', 16, 0.03, 0.6, lit='9478b0')
    c.puddles('8c30c0', 'e898ff', 0.4, 7)
    u, z, t = c.depth()
    for x in (16, 62, 180, 226):
        c.rect(x - 7, 26, x + 7, 48, '20142c', 2)
        c.rect(x - 5.6, 28, x + 5.6, 46, '64207c', 1.5)
        s = (np.abs(X - x) < 5.4) & (Y > 33 + np.sin(X)) & (Y < 46)
        c.put(s, ramp(['d8ff70', '90e030', '4ca020'], (Y - 32) / 14))
        for k in range(6):
            c.blob(x + c.r.uniform(-4, 4), c.r.uniform(35, 45), 0.9, 0.9, ('b0f060', 'f0ffb0'), 0)
        c.rect(x - 4.6, 29, x - 3.4, 44, 'ffffff', 0.4, 0.5)
        c.light(np.exp(-np.hypot((X - x) / 10, (Y - 38) / 12) ** 2) * 0.35, 'a0ff40')
    c.motes(24, ['d070ff', 'b8ff60'], 46, 108, (0.6, 1.3))


@arena('arena_ground', 50, 'ground', 'e0a050', 'ffe0a8', '503820', slab('a87c4c', 'd4a870', 'f8dca4', 'fff4cc', ('4c3020', '805438', 'b08054')))
def arena_ground(c):
    c.ground(['94683c', 'bc9058', 'dcb47c', 'f4d8a4'], haze='a07c50', patch=0.6)
    u, z, t = c.depth()
    c.put((np.sin(z / 5 + 9 * fbm(u / 10, z / 30, 4, 3)) > 0.5) * (Y > 51) * 0.3, 'ffe8b8')
    for x, h in ((18, 19), (58, 13), (182, 13), (222, 19)):
        d = np.abs(X - x)
        m = (Y > 50 - h + d * 0.95 + 1.5 * noise(X / 2, Y / 2, x)) * (Y < 50)
        c.put(m, ramp(['64402c', 'a87848', 'e8bc80'], 0.6 - (X - x) / h * 0.5 + 0.2 * np.sin(Y * 1.6)))
    court(c, 'fff8e0', 0.6)
    c.dots(40, ['f4dcb0', '7c5434'], (0.6, 1.4), 52, shape=0.7)


# ------------------------------------------------------- halls and hideouts
def hall(c, a):
    """a long room with pillars, high windows and a carpet"""
    w = a['wall']
    c.sky([mix(w, '000000', 0.5), w, mix(w, 'ffffff', 0.12)])
    c.put(smooth(0.55, 0.9, np.abs(np.sin(X / 8 * np.pi / 2))) * 0.1, '000000')
    for x in (24, 88, 152, 216):
        top = 7
        d = np.hypot((X - x) / 14, np.clip(20 - Y, 0, None) / 13)
        for g, cc in ((1.16, a['frame'][0]), (1.07, a['frame'][1])):
            c.put(smooth(g + 0.04, g - 0.02, d) * (Y < 41) * (Y > 2), cc)
        m = smooth(1.02, 0.95, d) * (Y < 39)
        c.put(m, ramp(a['glass'], (Y - top) / 32))
        if a.get('view'):
            a['view'](c, x, m)
        for gx in (-5, 5):
            c.put(m * smooth(0.7, 0.3, np.abs(X - x - gx)), a['frame'][0])
        c.put(m * smooth(0.7, 0.3, np.abs(Y - 21)), a['frame'][0])
        c.rect(x - 17, 39, x + 17, 41.4, a['frame'][1])
        c.light(np.exp(-np.hypot((X - x) / 15, (Y - 24) / 17) ** 4) * a.get('inlight', 0.2), a['ray'])
    for x in (-8, 56, 120, 184, 248):
        c.column(x, -2, 51, 6.5, a['pillar'], band=a['trim'])
        if a.get('banner'):
            pass
        if a.get('fire'):
            f = a['fire']
            c.rect(x - 2.2, 26, x + 2.2, 28, a['trim'], 0.5)
            for k in range(7):
                t = k / 6
                c.blob(x + 0.7 * np.sin(k * 2 + x), 26 - 8 * t, 2.5 * (1 - t) + 0.4, 2.2 * (1 - t) + 0.6, f, 0.2, seed=k, sun=(0, 0.6))
            c.light(np.exp(-np.hypot(X - x, Y - 22) / 7) * 0.9, f[1])
    c.rect(-16, 46, 256, 49, mix(w, '000000', 0.55))
    c.rect(-16, 46, 256, 47, a['trim'])
    for x in (-8, 56, 120, 184, 248):
        c.column(x, 43, 52, 8.5, a['pillar'], flutes=1)
    c.ground(a['floor'], haze=a['haze'], patch=0.3, grain=0.05)
    c.grid(a['seam'], 15, 0.025, 0.55, alt=a.get('alt'), lit=a.get('floorlit'))
    t = np.clip(Y - HZ, 0, None) + 20.0
    u = (X - 120) * 68 / t
    m = smooth(37, 36, np.abs(u)) * (Y > 50)
    c.put(m, ramp(a['carpet'], 0.5 + (fbm(X / 2, Y / 1.4, 4, 3) - 0.5) * 0.7 - (Y - 80) / 130))
    c.put(smooth(1.6, 1.0, np.abs(np.abs(u) - 32)) * (Y > 50), a['trim'])
    for x in (24, 88, 152, 216):
        xx = x + (Y - 48) * (x - 120) * 0.006
        c.light(smooth(1, 0.5, np.abs(X - xx) / (13 + (Y - 48) * 0.16)) * (Y > HZ) * smooth(100, 50, Y) * 0.35, a['ray'])
    c.near('000000', 0.35)


def room(name, seed, plat, a, view=None):
    a['view'] = view
    ALL[name] = dict(name=name, seed=seed, plat=plat, paint=lambda c: hall(c, a))


def sky_view(kind, cc='ffffff', symbol=None):
    def f(c, x, m):
        if kind == 'moon' and x in (88, 216):
            c.put(m * smooth(5.3, 4.6, np.hypot(X - x - 2, Y - 16)), cc)
            c.light(m * np.exp(-np.hypot(X - x - 2, Y - 16) / 6) * 0.8, cc)
        if kind in ('moon', 'stars', 'snow'):
            for _ in range(9 if kind != 'snow' else 16):
                px, py = x + c.r.uniform(-12, 12), c.r.uniform(8, 38)
                c.put(m * smooth(0.8, 0.3, np.hypot(X - px, Y - py)), 'ffffff')
        if kind == 'sun':
            c.light(m * np.exp(-np.hypot(X - x, Y - 20) / 7) * 1.5, cc)
        if kind == 'clouds':
            c.put(m * smooth(0.48, 0.62, fbm(X / 10, Y / 5, x, 4)) * 0.9, 'ffffff')
        if symbol:
            c.bits(ICONS[symbol], x, 21, 1.6, cc, cc, 'ffffff')
    return f


room('licht', 60, disc('c8a868', 'f0dca8', 'ffffff', 'ffe050', side=('7c5c30', 'b08c50', 'e0c080')),
     dict(wall='c8a050', frame=('a87c30', 'fff0c0'), glass=['ffffff', 'fff0b8', 'ffd870'], ray='fff0b0', inlight=0.4, pillar=('a88c58', 'd8c090', 'f8ecc8', 'ffffff'), trim='ffd840',
          floor=['d8c08c', 'ecdcb0', 'f8f0d4', 'ffffff'], haze='e8c878', seam='c0a060', floorlit='ffffff', carpet=['c88c20', 'f0b830', 'ffe070']), sky_view('sun', 'ffffff'))
room('sidney', 70, disc('342c44', '5c506c', '948aa8', 'ff3858', side=('0c0814', '241c30', '40364c')),
     dict(wall='2c2238', frame=('140c1c', '5c4c6c'), glass=['180c28', '4c1438', 'a02848'], ray='ff4060', pillar=('100c18', '302840', '5c5070', '8c80a0'), trim='e03050',
          floor=['1c1828', '2c2638', '40384c', '5c5068'], haze='3c2038', seam='100c18', floorlit='6c6080', carpet=['5c0c20', 'a01830', 'd83850'], fire=('c01840', 'ff5068', 'ffc8c0', 'ffffff')), sky_view('moon', 'ff90a0'))
room('phoebe', 71, disc('5c4c84', '8c7cb8', 'c8b8f0', 'b878ff', side=('1c1438', '3c3064', '60508c')),
     dict(wall='3c2c60', frame=('20143c', '8070b0'), glass=['141040', '3c2c80', '7c5cc0'], ray='a890ff', pillar=('20183c', '4c4078', '8474b4', 'c0b0e8'), trim='b070f8',
          floor=['2c2450', '40366c', '584c8c', '7c70b0'], haze='4c3c80', seam='1c1438', floorlit='9484c8', carpet=['3c1870', '6c30a8', 'a060e0'], fire=('3060e0', '60c8ff', 'd0ffff', 'ffffff')), sky_view('moon', 'e8f0ff'))
room('glacia', 72, disc('7cb4e0', 'b8e4f8', 'ffffff', '70e0ff', side=('2c5ca0', '5c98d0', '98ccf0')),
     dict(wall='5c98cc', frame=('3c78b8', 'e8fbff'), glass=['3c80d0', '90d0f4', 'e8fbff'], ray='c8f8ff', inlight=0.3, pillar=('4c8cc8', '90c8ec', 'd0f0fc', 'ffffff'), trim='ffffff',
          floor=['84bce4', 'acd8f4', 'd4f0fc', 'ffffff'], haze='90c8ec', seam='6ca8dc', floorlit='ffffff', carpet=['3c80c8', '60b0e8', 'a8e0fc']), sky_view('snow'))
room('drake', 73, disc('7c5c40', 'b08c60', 'e8c890', 'ffb040', side=('2c1c14', '5c3c28', '8c6444')),
     dict(wall='64381f', frame=('381810', 'c09058'), glass=['702024', 'd05830', 'ffc060'], ray='ffb060', pillar=('44281c', '805838', 'b88c58', 'e8c890'), trim='f0a830',
          floor=['583c28', '785438', '98704c', 'c09868'], haze='804c28', seam='382418', floorlit='c8a070', carpet=['701818', 'b02c24', 'e05840'], fire=('d84010', 'ffa030', 'fff090', 'ffffff')), sky_view('none', 'ffe0a0', 'dragon'))
room('champion', 74, disc('c0b4a0', 'e8e0d4', 'ffffff', 'ffd840', side=('7c6440', 'b0945c', 'e0c888')),
     dict(wall='3c5498', frame=('2c3c78', 'ffe8a8'), glass=['2c68d0', '78b8f4', 'e0f4ff'], ray='fff4d0', inlight=0.25, pillar=('a89880', 'd8ccb8', 'f8f4ec', 'ffffff'), trim='ffd040',
          floor=['c4bcb0', 'dcd6cc', 'f0ece4', 'ffffff'], haze='b8b4c0', seam='a89c88', floorlit='ffffff', alt='d0c0a0', carpet=['881c30', 'c83040', 'f06060']), sky_view('clouds', 'ffe060', 'crown'))


def hideout(c, a):
    """a base of steel: pipes, screens and a warning stripe"""
    w = a['wall']
    c.sky([mix(w, '000000', 0.65), mix(w, '000000', 0.3), w])
    for x in np.arange(-16, 256, 32):
        c.rect(x + 0.8, 11, x + 31.2, 38, mix(w, 'ffffff', 0.07), 1.5)
        c.rect(x + 2, 12.4, x + 30, 36.6, mix(w, '000000', 0.25), 1)
        for dx in (3.6, 28.4):
            for y in (14, 35):
                c.rect(x + dx - 0.6, y - 0.6, x + dx + 0.6, y + 0.6, mix(w, 'ffffff', 0.45), 0.5)
    for y, r in ((3.5, 2.6), (8.4, 1.7)):
        c.put((np.abs(Y - y) < r), ramp([mix(w, '000000', 0.6), mix(w, 'ffffff', 0.15), mix(w, 'ffffff', 0.55)], 0.75 - (Y - y) / r * 0.5))
        for x in np.arange(-10, 256, 40):
            c.rect(x, y - r - 0.7, x + 3.2, y + r + 0.7, mix(w, 'ffffff', 0.3), 0.4)
    for x in (40, 200):
        c.rect(x - 25, 9, x + 25, 37, mix(w, '000000', 0.72), 2)
        m = (np.abs(X - x) < 23) & (np.abs(Y - 23) < 12)
        c.put(m, ramp([mix(a['accent'], '000000', 0.8), mix(a['accent'], '000000', 0.55)], (Y - 11) / 24))
        c.put(m * ((Y % 2) < 0.7) * 0.25, a['accent'])
        for k in range(9):
            h = 2 + 6 * _h(k + x)
            c.rect(x - 21 + k * 1.9, 34 - h, x - 19.8 + k * 1.9, 34, a['accent'], 0, 0.75)
            c.rect(x + 5 + k * 1.9, 34 - _h(k * 3 + x) * 6 - 1.5, x + 6.2 + k * 1.9, 34, a['light'], 0, 0.6)
        c.bits(ICONS[a['symbol']], x, 21, 2.0, a['light'], a['accent'], 'ffffff')
        c.light(np.exp(-np.hypot((X - x) / 36, (Y - 23) / 20) ** 2) * 0.35, a['accent'])
    c.rect(104, 12, 136, 48, mix(w, '000000', 0.72), 2)      # the gate
    c.rect(106, 14, 134, 48, mix(w, 'ffffff', 0.2), 1)
    c.rect(119.4, 14, 120.6, 48, mix(w, '000000', 0.75))
    for y in (22, 31, 40):
        c.rect(108, y, 118, y + 1.2, mix(w, '000000', 0.4))
        c.rect(122, y, 132, y + 1.2, mix(w, '000000', 0.4))
    c.rect(112, 9, 128, 11.4, a['light'], 0.6)
    c.light(np.exp(-np.hypot((X - 120) / 12, (Y - 10) / 6)) * 0.8, a['accent'])
    c.rect(-16, 41, 256, 48, mix(w, '000000', 0.6))
    c.put((np.abs(Y - 44) < 2.2) * (((X + Y) % 9) < 4.5) * ((X < 103) | (X > 137)), a['accent'])
    c.ground(a['floor'], haze=w, patch=0.3, grain=0.06)
    c.grid(mix(w, '000000', 0.75), 16, 0.03, 0.75, lit=mix(a['floor'][-1], 'ffffff', 0.2))
    t = np.clip(Y - HZ, 0, None) + 20.0
    u = np.abs((X - 120) * 68 / t)
    for e in (40, 92):
        c.light(np.exp(-np.abs(u - e) / 4) * (Y > 50) * 0.7, a['accent'])
        c.put(smooth(1.4, 0.8, np.abs(u - e)) * (Y > 50), a['light'])
    shine(c, a['accent'], 0.5)
    c.near('000000', 0.4)


def _h(k):
    return (k * 0.618034 * 7.3) % 1


def base(name, seed, plat, **a):
    ALL[name] = dict(name=name, seed=seed, plat=plat, paint=lambda c: hideout(c, a))


base('eternity', 61, disc('3c3054', '64548c', 'a890d0', 'c070ff', side=('0c0818', '241a38', '443660')),
     wall='342050', accent='a050f0', light='e8c0ff', symbol='infinity', floor=['181028', '281c40', '3c2c5c', '584480'])
base('magma', 62, disc('5c3c34', '8c6050', 'c89878', 'ff6828', side=('180c0c', '3c2420', '64402f')),
     wall='5c2c24', accent='f04820', light='ffb070', symbol='volcano', floor=['2c1c1c', '44302c', '5c443c', '806454'])
base('aqua', 63, disc('5c84b0', '98bce0', 'e0f4ff', '40c0ff', side=('14284c', '305888', '5c88b8')),
     wall='24507c', accent='2098f0', light='b0ecff', symbol='wave', floor=['1c3450', '2c4c70', '406890', '6090b8'])


# ----------------------------------------------------------------- raids
def den(c, top, bottom, power=1.0, x=120, w0=9, w1=34, core='ffffff', cc='ff60c0'):
    """the pillar of light in a den"""
    w = w0 + (w1 - w0) * smooth(40, 0, Y)
    d = np.abs(X - x)
    m = (Y < bottom) * smooth(top - 1, top + 3, Y)
    c.light(np.exp(-(d / (w * 1.5)) ** 2) * m * 0.9 * power, cc)
    c.light(smooth(w, w * 0.2, d) * m * (0.7 + 0.6 * fbm(X / 2.4, Y / 22, 5, 3)) * 1.3 * power, mix(cc, core, 0.5))
    c.light(np.exp(-(np.hypot((X - x) / 34, (Y - bottom) / 7)) ** 2) * 1.2 * power, cc)


def walls(c, cols, seed=5):
    for i, (b, a) in enumerate(((27, 17), (41, 12))):
        c.ridge(line(seed + i, b, a, 13, 4, 0.6), cols[i * 2 + 1], cols[i * 2], rough=5, seed=i)
    top = 11 + 9 * (fbm(xs / 9, xs * 0, seed + 9, 4, 0.6) * 2 - 1) + 6 * (noise(xs / 4.0, xs * 0, seed) > 0.66)
    c.put(smooth(0.5, -0.5, Y - top[None, :]), ramp([cols[4], cols[5]], fbm(X / 5, Y / 9, 7, 4)))


@scene('raid', 28, disc('502c58', '8c4c84', 'e090c0', 'ff60c0', side=('180820', '381840', '64306c'), tex=0.5, wob=0.02))
def raid(c):
    c.sky(['180824', '3c1448', '7c2c74'])
    walls(c, ['4c1c5c', '8c3c8c', '2c1040', '642c70', '100418', '341444'])
    den(c, -4, 48, 1.1)
    for x, h, w, le in ((20, 36, 7, -4), (34, 24, 5, 4), (74, 18, 4, -3), (160, 18, 4, 3), (206, 26, 5, -4), (222, 38, 8, 4)):
        c.crystal(x, 52, h, w, le, ('6c1c70', 'd048a8', 'ff9cd8', 'fff0ff'), 'ff50b8')
    c.ground(['240c30', '40184c', '642c6c', '90488c'], haze='802c78', patch=0.6)
    c.glowing('ff50b0', 'ffe0f8', 0.03, 10)
    c.motes(40, ['ffa0e0', 'ffffff'], r=(0.4, 0.9))
    c.near('080010', 0.4)


@scene('raid_mega', 281, disc('443c78', '7c70b8', 'd8d0ff', '70f0ff', side=('100c28', '2c2454', '504488'), ring='fff0a0'))
def raid_mega(c):
    c.sky(['080820', '1c1c54', '3c3c94', '6c5cc0'])
    c.stars(50, big=4)
    d = np.hypot(X - 120, Y - 24)
    c.light(np.exp(-d / 20) * 1.1, '80a0ff')
    a = np.arctan2(Y - 24, X - 120)
    c.put(smooth(19.6, 18.6, d), ramp(['ff60a8', 'ffb850', 'e8ff70', '58f0b0', '50b8ff', 'c070ff', 'ff60a8'], ((a / (2 * np.pi) + d * 0.022 + 0.5) % 1)))
    c.put(smooth(19.6, 18.8, d) * 0.45 * smooth(6, 19, d), '181848')
    for s_ in (-1, 1):      # the sign of the Mega Evolution: two strands
        xx = 120 + s_ * 6.5 * np.sin((Y - 24) / 5.6)
        c.put(smooth(2.6, 1.9, np.abs(X - xx)) * (d < 16), 'ffffff')
    c.put(smooth(1.1, 0.5, np.abs(d - 20.5)), 'ffffff')
    c.light(smooth(0.6, 1, np.sin(a * 12)) * np.exp(-np.maximum(d - 20, 0) / 16) * (d > 20) * 0.5, 'c0d0ff')
    for x, t in ((14, -2), (46, 12), (76, -2), (164, -2), (194, 12), (226, -2)):
        c.column(x, t, 52, 5, ('1c1844', '443c84', '8478c8', 'd0c8ff'), broken=6 if t > 0 else 0, band='70f0ff')
    c.ground(['1c1844', '302a68', '4c4490', '7468b8'], haze='5048a0', patch=0.3)
    c.grid('100c30', 16, 0.03, 0.7, lit='8c80d8')
    c.light(np.exp(-((X - 120) / 26) ** 2) * (Y > HZ) * smooth(108, 50, Y) * 0.6, 'a0b0ff')
    c.motes(30, ['ffc0e0', 'a0ffe0', 'ffffa0', 'a0d0ff'], r=(0.4, 0.9))
    c.near('000014', 0.4)


@scene('raid_tera', 282, disc('3c74b0', '78b8e4', 'e0fbff', '80ffff', side=('102c5c', '2c5c98', '5c9cd0'), ring='ffe0ff'))
def raid_tera(c):
    c.sky(['0c1c54', '1c4c9c', '48a0dc', 'b0ecf8'])
    c.rays(120, 46, 'ffffff', 10, 0.9, 400, seed=4, rot=0.0)
    hues = (('4c2c9c', 'a070f0', 'e0c0ff', 'ffffff'), ('1c5cb0', '48b0f0', 'b0f0ff', 'ffffff'), ('a8305c', 'f880a8', 'ffd8e8', 'ffffff'), ('a87818', 'f8d048', 'fff8b8', 'ffffff'), ('187868', '48d0a8', 'c0ffe0', 'ffffff'))
    for i, (x, h, w, le) in enumerate(((96, 30, 6, -7), (146, 30, 6, 7), (108, 40, 7, -4), (134, 40, 7, 4), (121, 46, 9, 0), (12, 42, 9, -6), (30, 30, 7, 5), (50, 20, 5, -3), (196, 22, 5, 3), (214, 32, 7, -4), (234, 44, 9, 6))):
        c.crystal(x, 52, h, w, le, hues[(i * 2 + 1) % 5], hues[(i * 2 + 1) % 5][1])
    c.ground(['2c64ac', '4c94d0', '84ccf0', 'd0f8ff'], haze='80c8f0', patch=0.5, grain=0.04)
    u, z, t = c.depth()
    k = np.floor(u / 4 + noise(u / 6, z / 12, 3) * 3) + np.floor(z / 12 + noise(u / 6, z / 12, 4) * 2) * 3
    c.put(((k % 4) == 0) * (Y > HZ) * 0.25, 'ffffff')
    c.put(((k % 4) == 2) * (Y > HZ) * 0.2, 'd8a8ff')
    c.motes(40, ['ffffff', 'ffe0ff', 'e0ffff'], r=(0.4, 1.0))
    c.near('0c1c5c', 0.35)


@scene('raid_dynamax', 283, disc('8c2450', 'd05080', 'ffc0d0', 'ff4080', side=('2c0820', '5c1838', '90305c')))
def raid_dynamax(c):
    c.sky(['1c0424', '5c0c40', 'b0204c', 'f05058'])
    c.clouds('ff6070', 'a01c48', '300828', 0.72, 30, -8, 34, sun=(0.2, 1.3), flat=2.2)
    for k in range(3):
        d = np.abs(Y - 9 - k * 7 - 3.0 * np.sin(X / 36 + k * 2.1))
        c.light(np.exp(-d / 2.0) * smooth(0.35, 0.6, fbm(X / 26, X * 0 + k, 9, 2)) * 0.9, 'ff3080')
    bow = ((X - 120) / 130) ** 2 * 6
    v = Y + bow
    c.put(smooth(33.5, 34.5, v), ramp(['2c0824', '4c1038', '2c0824'], (v - 34) / 14))
    for i in range(3):
        for k in range(90):
            x = LEFT + k * 3.05 + (i % 2) * 1.5
            y = 37 + i * 3.4 - ((x - 120) / 130) ** 2 * 6
            s = c.box(x - 1, y - 1, x + 1, y + 1)
            if s and c.r.rand() < 0.85:
                c.put_in(s, smooth(1.1, 0.5, np.hypot(X[s] - x, Y[s] - y)), mix(('ffc0a0', 'ff6080', '9060c0', 'ffe0c0')[c.r.randint(4)], '4c1038', 0.35))
    c.put(smooth(0.9, 0.4, np.abs(v - 34)), 'ff80a0')
    for x in (16, 84, 156, 224):
        c.rect(x - 1, 8, x + 1, 36, '200418')
        c.rect(x - 8, 3, x + 8, 11, '200418', 1)
        for i in range(4):
            for j in range(2):
                c.rect(x - 7 + i * 3.7, 4 + j * 3.4, x - 4.2 + i * 3.7, 6.6 + j * 3.4, 'ffffff', 0.5)
        c.light(np.exp(-np.hypot((X - x) / 13, (Y - 7) / 9)) * 1.0, 'ffb0c0')
    c.rect(-16, 45.5, 256, 49, '200418')
    c.rect(-16, 46.4, 256, 47.8, 'ff4880')
    c.ground(['5c1840', '8c2c58', 'b84874', 'e07c98'], haze='8c2450', patch=0.1, grain=0.08)
    tt = np.clip(Y - HZ, 0, None) + 20.0
    c.put((((X - 120) * 68 / tt / 30) % 2 > 1) * (Y > HZ) * 0.35, '5c1444')
    court(c, 'ffe0e8')
    c.motes(20, ['ff90b0', 'ffd0d0'])
    c.near('200018', 0.35)


@scene('raid_primal', 284, slab('4c3434', '846050', 'd0a078', 'ffd090', ('140c14', '382428', '684840'), glow='ff8030', rings=((0.84, 0.03, 0.9),), ring='ffe090', wob=0.03))
def raid_primal(c):
    c.sky(['140818', '3c1828', '7c3434'])
    side = smooth(110, 130, X)
    c.a = c.a * (1 - side[..., None]) + ramp(['08081c', '0c2454', '1c5c98'], Y / HZ) * side[..., None]
    for i, (b, a) in enumerate(((27, 17), (41, 12))):
        keep = np.array(c.a)
        h = line(5 + i, b, a, 13, 4, 0.6)
        c.ridge(h, ('a84c30', '6c2820')[i], ('5c2024', '2c1018')[i], rough=5, seed=i)
        warm = c.a
        c.a = keep
        c.ridge(h, ('3c88b8', '20507c')[i], ('143c6c', '0c1c40')[i], rough=5, seed=i)
        c.a = warm * (1 - side[..., None]) + c.a * side[..., None]
    for x, w in ((28, 5), (70, 3.5)):
        c.light(np.exp(-np.abs(X - x) / 9) * (Y < 50) * 0.7, 'ff6018')
        c.put(smooth(w, w - 1, np.abs(X - x - np.sin(Y / 5))) * (Y < 50), ramp(['e84810', 'ffa028', 'fff080'], fbm(X / 1.6, Y / 9, 3, 3)))
    for x, w in ((176, 3.5), (218, 6)):
        c.light(np.exp(-np.abs(X - x) / 9) * (Y < 50) * 0.5, '40b0ff')
        c.put(smooth(w, w - 1, np.abs(X - x - np.sin(Y / 5))) * (Y < 50), ramp(['2c88e0', '88d8ff', 'ffffff'], fbm(X / 1.6, Y / 9, 3, 3)))
    c.ground(['24141c', '40282c', '64443c', '8c6450'], haze='5c3434', patch=0.7)
    keep = np.array(c.a)
    c.glowing('f86018', 'fff088', 0.045, 9)
    lava = c.a
    c.a = keep
    c.sea(HZ, H, ['3c98d8', '2070b8', '184c94'], 'd0f8ff', None, 1.0)
    edge = smooth(-5, 5, X - 132 + 26 * (fbm(X / 30, Y / 12, 8, 3) - 0.5) - (Y - 48) * 0.55)[..., None]
    c.a = lava * (1 - edge) + c.a * edge
    c.put(smooth(0.16, 0.02, np.abs(edge[..., 0] - 0.5)) * (Y > HZ) * 0.9, 'fff8e8')
    c.motes(18, ['ffb060'], r=(0.4, 0.9))
    c.near('000008', 0.35)


# ---------------------------------------------------------------- totems
def idol(c, x, yb, h, cols, eye, horns='ears'):
    """a totem: three faces on top of each other"""
    w = h * 0.2
    for i in range(3):
        t0, t1 = yb - h * (i + 1) / 3.25, yb - h * i / 3.25
        ww = w * (1.1 - i * 0.07)
        k = 0.62 - (X - x) / ww * 0.38 + (fbm(X / 1.8, Y / 2.6, int(x) + i, 3) - 0.5) * 0.6
        m = (np.abs(X - x) < ww - smooth(1.6, 0, np.minimum(Y - t0, t1 - Y)) * 1.0) * (Y > t0) * (Y < t1)
        c.put(m, ramp(cols, k))
        c.put(m * (np.abs(Y - t1 + 0.5) < 0.6), cols[0])
        hh = t1 - t0
        for s_ in (-1, 1):
            ex = x + s_ * ww * 0.44
            c.put(smooth(hh * 0.2, hh * 0.13, np.hypot((X - ex) * 0.9, Y - t0 - hh * 0.38)), cols[0])
            c.put(smooth(hh * 0.13, hh * 0.06, np.hypot((X - ex) * 0.9, Y - t0 - hh * 0.38)), eye)
            c.light(np.exp(-np.hypot(X - ex, Y - t0 - hh * 0.38) / (hh * 0.22)) * 0.8, eye)
        mouth = (np.abs(X - x) < ww * 0.5) * (np.abs(Y - t0 - hh * 0.76) < hh * 0.09)
        c.put(mouth, cols[0])
        c.put(mouth * ((X * 1.1 % 2) < 1.1), cols[-1])
        if i == 1:
            for s_ in (-1, 1):
                u = (X - x) * s_ - ww
                c.put((u > 0) * (u < ww * 1.1) * (Y > t0 + hh * 0.15 + u * 0.25) * (Y < t0 + hh * 0.75 - u * 0.3), ramp(cols, 0.55 - 0.3 * s_ * 0.5 + 0.25 * np.sin(u * 2)))
    top = yb - h * 3 / 3.25
    for s_ in (-1, 1):
        u = (X - x) * s_
        c.put((u > w * 0.25) * (u < w * 1.05) * (Y < top + 1) * (Y > top - (u / w) ** 2 * h * 0.16), cols[1] if s_ > 0 else cols[2])


@scene('totem_night', 211, slab('3c2c68', '6c54a8', 'b898f0', 'e8d0ff', ('100824', '2c1c50', '503c84'), glow='d070ff', rings=((0.84, 0.03, 1.0), (0.5, 0.025, 0.6)), wob=0.03))
def totem_night(c):
    c.sky(['0c0424', '2c0c54', '6c208c', 'c850b0'])
    c.stars(70, big=6)
    c.moon(120, 19, 15, 'ffd8f8', 'd888d0', 'ff60d0')
    c.clouds('e070d0', '6c208c', '1c0840', 0.4, 36, 14, 48, flat=4)
    c.ridge(line(7, 41, 8, 30, 4), '401870', '1c0840', base='7c2c90', rough=8)
    for x in (22, 64, 178, 220):
        idol(c, x, 53, 42 if x in (22, 220) else 31, ('140828', '402c70', '7c5cb8', 'c8a8f8'), 'ff70f0')
    c.ground(['1c1040', '302060', '503888', '7c5cb8'], haze='6c2c90', patch=0.5)
    c.grid('100828', 17, 0.03, 0.6, lit='7c5cc0')
    c.light(np.exp(-((X - 120) / 22) ** 2) * (Y > HZ) * smooth(106, 50, Y) * 0.7, 'f080e0')
    c.motes(34, ['ff90f0', 'c0a0ff'], r=(0.4, 0.9))
    c.near('040014', 0.4)


@scene('totem_jungle', 221, turf('3c7c34', '68ac40', 'a8dc60', 'e8f890', glow='f0ff80', rings=((0.8, 0.025, 0.6),)))
def totem_jungle(c):
    c.sky(['5c9c9c', 'a0d0b0', 'e8f4c0'])
    c.trees(20, 9, 14, ('3c7c68', '5c9c7c', '88bc8c', 'b8dca8'), 9, 4, rows=1)
    for i in range(6):      # the temple
        w, y0 = 44 - i * 6, 46 - (i + 1) * 6.4
        k = 0.7 - (X - 120) / 90 + (fbm(X / 3, Y / 2, 5, 3) - 0.5) * 0.7
        m = (np.abs(X - 120) < w) * (Y > y0) * (Y < y0 + 6.6)
        c.put(m, ramp(['54603c', '94985c', 'd0cc88', 'f4f0b8'], k))
        c.put(m * (Y < y0 + 1.2) * 0.7, 'f8f4c0')
        c.put(m * (((X + i * 3) % 7) < 0.7) * 0.5, '4c5434')
        c.put(m * smooth(0.56, 0.66, fbm(X / 5, Y / 3, 9 + i, 3)) * 0.8, '58943c')
    c.put((np.abs(X - 120) < 7) * (Y > 8) * (Y < 48), ramp(['68b8e0', 'c8f0ff', 'ffffff'], fbm(X / 1.6, Y / 8, 3, 3)))
    c.light(np.exp(-np.hypot((X - 120) / 16, (Y - 48) / 5) ** 2) * 1.0, 'd0f8ff')
    for x in (20, 60, 182, 222):
        idol(c, x, 54, 42 if x in (20, 222) else 31, ('341c10', '8c4c24', 'd08c40', 'f8d088'), '80ff70')
    c.trees(50, 4, 7, GREENS, 9, 2, rows=1, y1=56)
    c.ground(['2c6c30', '4c943c', '78b84c', 'b0e068'], haze='78ac54', hz=52)
    c.rays(120, -30, 'fff8b0', 8, 0.5, 96)
    c.blades(260, ('20582c', '58a840', 'd0f070'), 8)
    c.dots(16, ['ff70a0', 'ffe060'], (1.0, 1.6), 58)
    c.near('0c2410', 0.35)


@scene('totem_fire', 231, slab('4c2c28', '8c5040', 'd89060', 'ffc070', ('180c0c', '402020', '703c30'), glow='ff7820', rings=((0.84, 0.03, 1.0), (0.5, 0.025, 0.6)), ring='ffe080', wob=0.03))
def totem_fire(c):
    c.sky(['1c0810', '601414', 'c83c18', 'ffa038'])
    c.clouds('ff8038', '8c2018', '2c0c14', 0.5, 30, -6, 32, sun=(0, 1.3))
    d = np.abs(X - 120)
    top = 12 + np.clip(d - 9, 0, None) * 0.74 + 2 * fbm(X / 4, X * 0, 3, 3)
    c.put((Y > top) * (Y < 50), ramp(['180810', '441c1c', '8c3c2c'], 0.5 - (X - 120) / 90 + (fbm(X / 4 + Y / 9, Y / 9, 4, 4) - 0.5) * 1.3))
    c.light(np.exp(-np.hypot((X - 120) / 22, (Y - 9) / 12)) * 2.0, 'ff8028')
    for s_, w in ((-0.9, 1.5), (-0.3, 2.0), (0.35, 2.2), (0.95, 1.4)):
        x = 120 + s_ * (Y - 9) * 0.85 + 2 * np.sin(Y / 4 + s_ * 9)
        c.light(np.exp(-np.abs(X - x) / 4) * (Y > 11) * (Y < 50) * 0.6, 'ff6010')
        c.put(smooth(w, w * 0.3, np.abs(X - x)) * (Y > 11) * (Y < 50), 'ffa030')
        c.put(smooth(w * 0.5, 0.1, np.abs(X - x)) * (Y > 11) * (Y < 50), 'fff8a0')
    for i in range(30):
        a = c.r.uniform(-1.1, 1.1)
        c.blob(120 + np.sin(a) * c.r.uniform(6, 24), 10 - np.cos(a) * c.r.uniform(2, 12), 1.1, 1.1, ('ff6010', 'ffc040', 'ffffc0'), 0)
    for x in (22, 62, 180, 220):
        idol(c, x, 54, 42 if x in (22, 220) else 31, ('140808', '4c2420', '985038', 'f0a068'), 'ffe040')
    c.ground(['20100f', '3c201c', '603830', '8c5840'], haze='80301c', patch=0.6)
    c.glowing('ff6018', 'fff890', 0.04, 10)
    c.motes(36, ['ffc060', 'ff7030'], r=(0.4, 1.0))
    c.near('100000', 0.35)


@scene('totem_sea', 241, slab('3c8c90', '70c8b8', 'c0f8e0', 'f0fff8', ('0c3448', '247078', '48a8a0'), glow='60ffe0', rings=((0.84, 0.03, 1.0), (0.5, 0.025, 0.6)), wob=0.03))
def totem_sea(c):
    c.sky(['88f0f0', '38b8d8', '1c78b0', '14508c'], 54)
    c.ridge(line(7, 36, 12, 24), '2c88a8', '18587c', base='2878a0', rough=8)
    for x in (84, 100, 140, 156):       # a sunken temple
        c.column(x, 17, 48, 4, ('2c7888', '60b0b0', 'a8e8d8', 'e8fff8'))
    c.put((np.abs(X - 120) < 46) * (Y > 11) * (Y < 17), ramp(['60b0b0', 'b0f0e0'], 1 - (Y - 11) / 6))
    c.put((Y > 11 - (1 - np.abs(X - 120) / 46) * 11) * (Y < 11) * (np.abs(X - 120) < 46), ramp(['48989c', '90d8cc'], 0.6 - (X - 120) / 90))
    c.bits(ICONS['wave'], 120, 7.5, 0.95, 'f0fff8', '60ffe0')
    c.rays(120, -30, 'd0ffff', 9, 0.7, 108, seed=8)
    for x in (20, 60, 182, 222):
        idol(c, x, 54, 42 if x in (20, 222) else 31, ('08283c', '20687c', '50b0b0', 'b0f8e0'), 'fff080')
    c.ground(['1c5c70', '388c90', '6cbcac', 'b0ecd0'], haze='2878a0', patch=0.5)
    c.grid('104458', 17, 0.03, 0.45, lit='a0f0d8')
    for x, y, r, cc in ((42, 60, 6, ('a82c60', 'f06890', 'ffc0c0')), (110, 64, 6, ('c06028', 'f8a048', 'ffe898')), (246, 84, 10, ('7838a0', 'c070d8', 'f8c0f8'))):
        for i in range(9):
            a = -0.2 - i * 0.345
            for t in np.linspace(0.2, 1, 12):
                c.blob(x + np.cos(a) * r * t, y + np.sin(a) * r * t, r * 0.17, r * 0.17, cc, 0, seed=i)
    for _ in range(18):
        x, y, r = c.r.uniform(0, 240), c.r.uniform(6, 90), c.r.uniform(0.7, 1.8)
        c.put(smooth(0.6, 0.2, np.abs(np.hypot(X - x, Y - y) - r)) * 0.9, 'e8ffff')
    c.near('04243c', 0.4)


@scene('totem_storm', 251, slab('44486c', '7078a4', 'b8c4f0', 'f0f4ff', ('0c0c20', '282c4c', '4c5480'), glow='ffe850', rings=((0.84, 0.03, 1.0), (0.5, 0.025, 0.6)), wob=0.03))
def totem_storm(c):
    c.sky(['10142c', '2c3458', '5c6488', '9c98a8'])
    c.clouds('a8b0d0', '484c74', '14162c', 0.85, 30, -10, 34, sun=(0.3, 1.0), flat=2.2)
    c.light(np.exp(-np.hypot((X - 120) / 30, (Y - 12) / 14) ** 2) * 0.9, 'fff0a0')
    for x0, s_ in ((120, 0), (88, 4), (154, 9)):
        y = np.arange(0, 48, 1 / SS)
        path = x0 + 15 * (fbm(y / 9, y * 0, 60 + s_, 4, 0.7) - 0.5) * 2
        path = np.concatenate([path, np.full(H * SS - len(path), path[-1])])
        d = np.abs(X - path[:, None])
        m = Y < 46
        c.light(np.exp(-d / 4) * m * 0.9, 'ffe860')
        c.put(smooth(1.4 - Y * 0.014, 0.3, d) * m, 'fffff0')
    c.ridge(line(7, 42, 7, 24, 5), '4c5480', '1c2040', base='5c6088', rough=6)
    for x in (22, 62, 180, 220):
        idol(c, x, 54, 42 if x in (22, 220) else 31, ('0c0c1c', '383c60', '707ca8', 'c0ccf4'), 'ffe840')
    c.ground(['1c2040', '30365c', '4c5480', '7480ac'], haze='4c5078', patch=0.5)
    c.grid('0c1028', 17, 0.03, 0.6, lit='8c98c8')
    c.glowing('ffe040', 'ffffe0', 0.016, 14, power=0.8)
    for _ in range(90):
        x, y, l = c.r.uniform(LEFT, W + 20), c.r.uniform(-4, H), c.r.uniform(5, 10)
        s = c.box(x - l * 0.4, y, x, y + l)
        if s:
            t = (Y[s] - y) / l
            c.put_in(s, smooth(0.5, 0.15, np.abs(X[s] - x + t * l * 0.36)) * (t > 0) * (t < 1) * 0.45, 'd0dcff')
    c.near('000010', 0.4)


@scene('totem_ice', 261, slab('7cb4e0', 'b0e4f8', 'f0ffff', 'ffffff', ('2c5ca0', '5c9cd8', '98d0f4'), glow='80ffe8', rings=((0.84, 0.03, 1.0), (0.5, 0.025, 0.6)), wob=0.03))
def totem_ice(c):
    c.sky(['0c1448', '1c3c84', '3c80b8', 'a0dce8'])
    c.stars(50, big=5)
    c.aurora(['40ff b0'.replace(' ', ''), '40d0ff', 'b070ff'], 15, 13)
    c.ridge(line(5, 33, 14, 30, 5), 'd8f0ff', '5c90cc', base='90c4e8', rough=6)
    d = np.hypot((X - 120) / 30, (Y - 48) / 34)
    c.put(smooth(0.2, 0.14, np.abs(d - 1)) * (Y < 50), ramp(['5ca0dc', 'b0e4fa', 'ffffff'], 0.6 - (X - 120) / 80 + (fbm(X / 3, Y / 3, 4, 3) - 0.5)))
    for x, h, le in ((84, 18, -4), (94, 12, 2), (146, 12, -2), (156, 18, 4)):
        c.crystal(x, 51, h, 4, le, ('3c7cc8', '70c0f0', 'c8f4ff', 'ffffff'), '60d0ff')
    for x in (20, 58, 184, 222):
        idol(c, x, 54, 42 if x in (20, 222) else 31, ('1c3c78', '5490d0', 'a8dcf8', 'ffffff'), '60ffd8')
    c.ground(['6cacdc', '9cd0f0', 'd0f0fc', 'ffffff'], haze='a0d4f0', patch=0.5, grain=0.05)
    c.grid('5c9cd4', 17, 0.025, 0.4, lit='ffffff')
    c.light(smooth(0.5, 0.95, noise(X / 8, Y / 50, 12)) * (Y > HZ) * smooth(92, 50, Y) * 0.5, '90ffe0')
    c.dots(46, ['ffffff'], (0.5, 1.2), 0, H, persp=False)
    c.near('0c2c70', 0.35)
