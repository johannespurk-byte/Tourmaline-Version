"""Tourmaline: the words choreo.py is written in. Every call adds a line to the script of the current move."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import art

A, T, MID, SCR = 'A', 'T', 'MID', 'SCR'
BIG = {f.__name__ for f in art.BIG}
SMALL = {f.__name__ for f in art.SMALL}
PATH = {'move': 'PATH_MOVE', 'polar': 'PATH_POLAR'}
EASE = {'lin': 'EASE_LINEAR', 'in': 'EASE_IN', 'out': 'EASE_OUT', 'hit': 'EASE_HIT'}
AT = {A: 'AT_ATTACKER', T: 'AT_TARGET', MID: 'AT_MIDDLE', SCR: 'AT_SCREEN'}
moves = []          # (name, script lines)
effects = []        # rows of the table
effect_no = {}
templates = {}
warnings = []
TIME = 2            # steps per step of the choreography; larger = slower
SONGS = set(re.findall(r'\b(SE_\w+)', open('include/constants/songs.h').read()))
cur = None
TYPE = {n: t.lower() for n, t in re.findall(r'\n    \[MOVE_(\w+)\] =\n(?:(?!\n    \},)[\s\S])*?\.type = [^,]*?TYPE_(\w+),', open('src/data/moves_info.h').read())}
MANY = {n for n, b in re.findall(r'\n    \[MOVE_(\w+)\] =\n    \{([\s\S]*?)\n    \},', open('src/data/moves_info.h').read()) if 'strikeCount' in b or 'EFFECT_MULTI_HIT' in b}


class Move:
    def __init__(s, name, pal):
        s.name, s.pal, s.lines, s.now, s.bg, s.mon, s.live, s.pics, s.pals, s.count = name, pal, [], 0, None, {}, [], set(), set(), 0
        s.scene = s.cry = s.hide = False; s.first = None


def warn(t): warnings.append('%s: %s' % (cur.name, t))


def M(name, pal):
    global cur
    finish()
    cur = Move(name, pal)
    cur.lines.append('setalpha 12, 8')


def finish():
    if cur is None: return
    c = cur
    c.lines.append('waitforvisualfinish')
    if c.hide: c.lines.append('invisible ANIM_ATTACKER')
    if c.cry: c.lines += ['createvisualtask SoundTask_WaitForCry, 5', 'waitforvisualfinish']
    if c.scene: c.lines += ['restorebg', 'waitbgfadeout', 'setarg 7, -1', 'waitbgfadein']
    if c.bg:
        c.lines.append('createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, %d, 0, %s' % (c.bg[1], c.bg[0]))
        c.lines.append('waitforvisualfinish')
    c.lines += ['blendoff', 'end']
    big = [p for p in c.pics if p in BIG]
    if len(big) > 5: warn('%d big pictures' % len(big))
    if len(c.pals) > 6: warn('%d palettes' % len(c.pals))
    for t in range(0, c.now + 60, 4):
        n = sum(1 for a, b, k in c.live if a <= t < b); m = sum(1 for a, b, k in c.live if a <= t < b and k)
        if n > 38 or m > 20: warn('%d sprites, %d of them big, at step %d' % (n, m, t)); break
    if c.now < (30 if c.name in MANY else 70): warn('only %d steps' % c.now)
    if c.first is not None:
        n = ''.join(x.capitalize() for x in c.name.split('_'))
        c.lines = ['choosetwoturnanim Tm%s_Turn1, Tm%s_Turn2' % (n, n), 'end', 'Tm%s_Turn1:' % n] + c.first + ['Tm%s_Turn2:' % n] + c.lines
    moves.append((c.name, c.lines))


def second_turn():
    """what came so far is the first turn of an attack that takes two"""
    global cur
    c = cur
    lines = len(moves); finish(); first = moves.pop()[1]
    assert lines == len(moves)
    cur = Move(c.name, c.pal); cur.lines.append('setalpha 12, 8'); cur.first = first


def scene(name, dx, dy):
    sides = ['BG_%s_OPPONENT' % name, 'BG_%s_PLAYER' % name]
    cur.lines.append('fadetobgfromset %s, %s, %s' % (sides[0], sides[1], sides[0]) if sides[0] in BGS else 'fadetobg BG_' + name)
    cur.lines.append('waitbgfadeout')
    if dx or dy: cur.lines.append('createvisualtask AnimTask_StartSlidingBg, 5, %d, %d, 1, -1' % (dx, dy))
    cur.lines.append('waitbgfadein'); cur.scene = True


def cry_(kind):
    cur.cry = True
    cur.lines.append({'GROWL': 'createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL', 'ROAR': 'createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR',
                      'HIGH': 'createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2', 'ECHO': 'createvisualtask SoundTask_PlayCryWithEcho, 2, FALSE'}[kind])


BGS = set(re.findall(r'\b(BG_\w+)', open('include/constants/battle_anim.h').read()))


def w(n):
    cur.now += n * TIME
    cur.lines.append('delay %d' % (n * TIME))


def rgb(c): return 'RGB(%d, %d, %d)' % tuple(v >> 3 for v in c)
def main(p):
    if p not in art.PALETTES: raise SystemExit('%s: no palette %s' % (cur.name, p))
    return rgb(art.PALETTES[p][1])


def se(name, at=T):
    s = 'SE_' + name if name.startswith('TM_') else 'SE_M_' + name
    if s not in SONGS: raise SystemExit('%s: no sound %s' % (cur.name, s))
    cur.lines.append('playsewithpan %s, %s' % (s, 'SOUND_PAN_ATTACKER' if at == A else 'SOUND_PAN_TARGET'))


def two(v): return v if isinstance(v, tuple) else (v, v)


def fx(pic, a=T, b=None, path='move', x0=0, y0=0, x1=0, y1=0, x=0, var=(0, 0), n=1, iv=0, life=30, arc=0, wave=0, s=100, h=None, rot=0, spin=0,
       ease='lin', p=None, aim=0, blend=0, solid=0, behind=0, flat=0, cycle=0, at='both', flip=0):
    p = p or cur.pal; rot = (rot + 128) % 256 - 128
    if p not in art.PALETTES: raise SystemExit('%s: no palette %s' % (cur.name, p))
    if pic not in BIG and pic not in SMALL: raise SystemExit('%s: no picture %s' % (cur.name, pic))
    b = b or a
    s = two(s); h = s if h is None else two(h)
    if pic in SMALL: s = h = (0, 0); blend = 0
    if max(s + h) > 200: raise SystemExit('%s: too big' % cur.name)
    n = max(1, n); iv = iv * TIME if n > 1 else 0; life *= TIME
    if life > 255: raise SystemExit('%s: too long' % cur.name)
    key = (pic, p); templates.setdefault(key, len(templates))
    fl = [f for f, v in (('FX_AIM', aim), ('FX_BLEND', blend), ('FX_SOLID', solid), ('FX_BEHIND', behind), ('FX_FLAT', flat), ('FX_CYCLE', cycle),
                         ('FX_VAR_START', at == 'start'), ('FX_VAR_END', at == 'end'), ('FX_FLIP', flip)) if v]
    layer = max(2, 19 - cur.count); cur.count += 1          # later pictures lie on top of earlier ones
    row = '{ %d, %s, %s, %s, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s }' % (
        templates[key], PATH[path], EASE[ease], AT[a], AT[b], x0, y0, x1, y1, x, var[0], var[1], n, iv, life, arc, wave, s[0], s[1], h[0], h[1], rot, spin, layer,
        ' | '.join(fl) or '0')
    for v in (x0, y0, x1, y1, x, arc, wave, rot, spin):
        if not -128 <= v <= 127: raise SystemExit('%s: %d does not fit' % (cur.name, v))
    if path == 'polar' and (x0 < 0 or x1 < 0): raise SystemExit('%s: negative radius' % cur.name)
    if row not in effect_no:
        effect_no[row] = len(effects); effects.append((row, pic, p, cur.name))
    cur.pics.add(pic); cur.pals.add(p)
    cur.live += [(cur.now + i * iv, cur.now + i * iv + life, pic in BIG) for i in range(n)]
    cur.lines.append('createvisualtask AnimTask_TmFx, 5, %d @ %s %s' % (effect_no[row], pic, p))


def mon(who, motion, strength, frames):
    frames *= TIME
    if who in cur.mon:                                       # a Pokémon does one thing at a time: the older movement ends now
        i, t0, args = cur.mon[who]
        if t0 + args[3] > cur.now:
            args[3] = max(1, cur.now - t0 - 1)
            cur.lines[i] = 'createvisualtask AnimTask_TmMon, 5, %d, TM_MON_%s, %d, %d' % tuple(args)
    args = [int(who == T), motion, strength, frames]
    cur.mon[who] = (len(cur.lines), cur.now, args)
    cur.lines.append('createvisualtask AnimTask_TmMon, 5, %d, TM_MON_%s, %d, %d' % tuple(args))


def tint(who, pal, life, strength=9):
    cur.lines.append('blend_color_cycle selector=%s, delay=%d, num_blends=2, initial_blend_y=0, target_blend_y=%d, color=%s' % (
        'F_PAL_ATTACKER' if who == A else 'F_PAL_TARGET', max(0, life * TIME // (2 * strength) - 1), strength, main(pal)))


def bg(pal, strength):
    c = rgb(tuple(int(v * .42) for v in art.PALETTES[pal][1]))
    cur.lines.append('createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, %d, %s' % (strength, c))
    cur.bg = (c, strength)


def flash(pal):
    cur.lines.append('createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, %s' % rgb(art.PALETTES[pal][2]))
    cur.bg = None


def quake(a, n): cur.lines.append('createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, %d, %d' % (max(1, a - 3), n))


# ------------------------------------------------------------ what is needed again and again
def shot(pic, life, **k): fx(pic, a=A, b=T, life=life, solid=1, **{**dict(x0=20), **k})
def thrust(pic, life, noaim=0, **k): fx(pic, a=A, b=T, life=life, ease='hit', aim=not noaim, **{**dict(x0=0, x1=-6), **k})
def drop(pic, y, life, at=T, **k): fx(pic, a=at, b=at, y0=y, life=life, ease='hit', **k)
def pop(pic, at=T, x=0, y=0, life=24, **k): fx(pic, a=at, b=at, x0=x, x1=x, y0=y, y1=y, life=life, ease='out', **k)
def burst(pic, at=T, n=10, r=46, g=0, x=0, y=0, life=30, **k): fx(pic, a=at, b=at, path='polar', x=x, x0=4, x1=r, y0=y, y1=y, n=n, arc=g, life=life, ease='out', **k)
def gather(pic, at=A, n=12, r=58, life=26, **k): fx(pic, a=at, b=at, path='polar', x0=r, x1=5, n=n, iv=2, life=life, ease='in', **k)
def stream(pic, n, iv, life, a=A, b=T, **k): fx(pic, a=a, b=b, n=n, iv=iv, life=life, solid=1, **k)
def rain(pic, at, n, iv, life, var=30, **k): fx(pic, a=at, b=at, y0=-70, y1=30, n=n, iv=iv, life=life, var=(var, 4), solid=1, **k)
def floaty(pic, at, n, iv, y0=22, y1=-36, var=(26, 4), life=36, **k): fx(pic, a=at, b=at, y0=y0, y1=y1, n=n, iv=iv, life=life, var=var, ease='out', **k)
def ring(at, s, life, pic='ring', y=0, y1=None, **k): fx(pic, a=at, b=at, s=s, life=life, y0=y, y1=y if y1 is None else y1, ease='out', **k)


def jaws(at, life, size, p=None, turn=0, blend=0):
    o = 46 * size // 100 + 14; e = 10 * size // 100
    if turn:
        fx('jaw', a=at, b=at, x0=-o, x1=-e, rot=-64, s=size, life=life, ease='hit', p=p, blend=blend)
        fx('jaw', a=at, b=at, x0=o, x1=e, rot=64, s=size, life=life, ease='hit', p=p, blend=blend)
    else:
        fx('jaw', a=at, b=at, y0=-o, y1=-e, s=size, life=life, ease='hit', p=p, blend=blend)
        fx('jaw', a=at, b=at, y0=o, y1=e, rot=127, s=size, life=life, ease='hit', p=p, blend=blend)


def hit_sound(): se('TM_HIT_' + TYPE.get(cur.name, 'normal').replace('mystery', 'normal').upper())


def hit(k, p='WHITE'):
    hit_sound()
    if k >= 3: se('TM_A_STOMP')
    fx('impact', s=(30, 70 + 35 * k), life=14 + 2 * k, ease='out', p=p)
    mon(T, 'KNOCK', 6 + 5 * k, 20 + 4 * k)
