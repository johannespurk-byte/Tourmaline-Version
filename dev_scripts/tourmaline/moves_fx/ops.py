"""Tourmaline: the short words classic.txt is written in. One line per attack:

    NAME PALETTE: word arguments; word arguments; ...

Numbers and names in order, or name=value. Every word below is one function; its arguments stand in its head.
x is counted from the attacker forwards, y downwards. w waits (2 = one frame on the screen)."""
import re
import fxlib
from fxlib import *

PAL = {'normal': 'NORMAL', 'fighting': 'FIGHT', 'flying': 'FLYING', 'poison': 'POISON', 'ground': 'GROUND', 'rock': 'ROCK', 'bug': 'BUG', 'ghost': 'GHOST', 'steel': 'STEEL', 'fire': 'FIRE',
       'water': 'WATER', 'grass': 'GRASS', 'electric': 'ELECTRIC', 'psychic': 'PSYCHIC', 'ice': 'ICE', 'dragon': 'DRAGON', 'dark': 'DARK', 'fairy': 'FAIRY', 'sound': 'SOUND', 'mystery': 'NORMAL'}
SHOT = dict(NORMAL='whoosh', FIGHT='power', FLYING='wind', POISON='goo', ACID='goo', GROUND='rumble', ROCK='rocks', BUG='buzz', GHOST='hex', STEEL='gear', FIRE='flame', WATER='splash', GRASS='leaf', ELECTRIC='zap',
            PSYCHIC='mind', ICE='freeze', DRAGON='roar', DARK='hex', FAIRY='sparkle', SOUND='buzz', GOLD='star', RED='power', WHITE='ray', TEAL='mind')
PART = dict(NORMAL='puffs', FIGHT='sparks', FLYING='feathers', POISON='bubbles', ACID='bubbles', GROUND='rocks', ROCK='rocks', BUG='dots', GHOST='flames', STEEL='shards', FIRE='flames', WATER='drops', GRASS='leaves', ELECTRIC='sparks',
            PSYCHIC='glyphs', ICE='flakes', DRAGON='flames', DARK='shards', FAIRY='stars', SOUND='notes', GOLD='stars', RED='sparks', WHITE='stars', TEAL='glyphs')
SPOTS = ((-12, -14), (12, 4), (-4, 14), (14, -12), (-14, 6), (4, -4), (0, 16), (10, 12))
OPS = {}


def op(f): OPS[f.__name__.rstrip('_')] = f; return f
def own(): return fxlib.cur.pal
def part(pic): return PART[own()] if pic == '*' else pic
def snd(name, at=T): se('TM_A_' + name.upper(), at)
def rot_ends(rot, r):
    import math
    a = rot * math.tau / 256
    return int(r * math.cos(a)), int(r * math.sin(a))


# ------------------------------------------------------------------ the stage
@op
def w_(n): w(n)
@op
def se_(name, at=T): snd(name, at)
@op
def old(name, at=T): se(name, at)                       # a sound of EMERALD
@op
def dark(pal, n=7): bg(pal, n)
@op
def flash_(pal=None): flash(pal or own())
@op
def quake_(a=5, n=24): quake(a, n)
@op
def back(name, dx=0, dy=0): scene(name, dx, dy)         # a picture behind everything
@op
def turn(): second_turn()
@op
def hide():                                            # the attacker is gone when the animation is over
    c = fxlib.cur; c.hide = True
    i, t0, args = c.mon[A]
    c.lines[i] = 'createvisualtask AnimTask_TmMon, 5, %d, TM_MON_%s, %d, 0x1000 + %d' % tuple(args)
@op
def show(): fxlib.cur.lines.append('visible ANIM_ATTACKER')
@op
def cry(kind='GROWL'): cry_(kind)

# ------------------------------------------------------------------ the two Pokémon
@op
def me(motion, strength=0, frames=36): mon(A, motion, strength, frames)
@op
def it(motion, strength=0, frames=30): mon(T, motion, strength, frames)
@op
def go(s=46, f=34, sound='dash'): mon(A, 'LUNGE', s, f); snd(sound, A); w(f * 2 // 5)
@op
def rush(pic='*', n=8, s=62, f=38, p=None):             # runs, and leaves a trail
    mon(A, 'LUNGE', s, f); snd('dash', A); stream(part(pic), n, 2, 24, var=(8, 12), y0=10, y1=6, p=p); w(f // 2)
@op
def warp(f=54, sound='dash', at=.42): mon(A, 'DASH', 0, f); snd(sound, A); w(int(f * at))
@op
def jump(h=40, f=40, sound='whoosh'): mon(A, 'STOMP', h, f); snd(sound, A); w(f * 9 // 16)
@op
def glow(p=None, f=36, n=9): tint(A, p or own(), f, n)
@op
def mark(p=None, f=36, n=9): tint(T, p or own(), f, n)

# ------------------------------------------------------------------ power gathers
@op
def aura(pic='*', n=10, r=58, sound='charge', p=None, s=45): gather(part(pic), A, n, r, p=p, s=s); snd(sound, A); tint(A, p or own(), 40, 7)
@op
def core(pic='orb', s=70, life=40, p=None, x=22, y=0, spin=0): fx(pic, a=A, b=A, x0=x, x1=x, y0=y, y1=y, s=(8, s), life=life, p=p, solid=1, spin=spin)
@op
def seal(pic='sigil', s=110, life=44, p=None, at=A, y=16): fx(pic, a=at, b=at, y0=y, y1=y, s=(20, s), h=(8, s // 2), life=life, p=p, spin=0)
@op
def sway(n=10, f=44): mon(A, 'SWAY', n, f)

# ------------------------------------------------------------------ blows
@op
def hit_(k=1, p='WHITE'): hit(k, p)
@op
def bur(pic='*', n=9, r=50, g=14, p=None, life=30, y=0): burst(part(pic), n=n, r=r, g=g, p=p, life=life, y=y)
@op
def th(pic, s=90, x=0, y=0, p=None, life=24, rot=0, w_=11, flip=0): thrust(pic, life, s=(s * 6 // 10, s), x1=x, y1=y, y0=0, p=p, rot=rot, noaim=rot != 0, flip=flip); w(w_)
@op
def side(pic, s=90, rot=0, x=-56, y=-10, p=None, life=24, w_=11, flip=0): fx(pic, a=T, b=T, x0=x, x1=x // 6, y0=y, y1=y // 6, s=(s * 7 // 10, s), rot=rot, life=life, ease='hit', p=p, flip=flip); w(w_)
@op
def drop_(pic, s=100, y=-90, p=None, life=28, w_=13, rot=0): drop(pic, y, life, s=(s * 7 // 10, s), p=p, rot=rot); w(w_)
@op
def flurry(pic='fist', n=3, s=60, k=0, gap=10, p=None):
    for i in range(n):
        x, y = SPOTS[i % 8]
        thrust(pic, 20, s=s, x0=0, x1=x, y1=y, p=p, solid=1); w(gap - 2)
        hit_sound(); pop('impact', s=(20, 62), life=12, x=x, y=y, p='WHITE'); w(2)
    mon(T, 'SHAKE', 3 + k, 24)
@op
def cut(rot=0, s=150, p=None, life=18, x=0, y=0, sound='cut', h=None): snd(sound); fx('slash', a=T, b=T, x0=x - 10, x1=x + 10, y0=y, y1=y, rot=rot, s=(s * 4 // 10, s), h=h and (h, h), life=life, ease='out', p=p)
@op
def claw_(s=120, p=None, flip=0, sound='cut'): snd(sound); fx('claw', a=T, b=T, x0=-22 if not flip else 22, x1=10 if not flip else -10, y0=-26, y1=12, s=(s // 2, s), life=24, ease='out', p=p, flip=flip)
@op
def bite(s=100, p=None, life=24, sound='bite', turn=0): snd(sound); jaws(T, life, s, p=p, turn=turn); w(life // 2)
@op
def nail(pic, n=5, iv=4, life=18, s=45, p=None, y=18, sound=None): snd(sound or 'swing'); stream(pic, n, iv, life, s=s, p=p, aim=1, var=(4, y), at='end'); w(iv * n // 2 + life - 6)
@op
def whip(s=150, p=None): cut(20, s, p, 20); w(7); cut(118, s, p, 20); w(4)

# ------------------------------------------------------------------ from far
@op
def vol(pic='*', n=8, iv=3, life=24, y=14, p=None, sound=None, arc=0, wave=0, spin=0, s=60, w_=None):
    snd(sound or SHOT[p or own()], A); stream(part(pic), n, iv, life, var=(4, y), at='end', p=p, arc=arc, wave=wave, spin=spin, s=s); w(w_ if w_ is not None else life + n * iv // 3)
@op
def orb(s0=40, s1=90, life=26, p=None, pic='orb', trail=None, arc=0, spin=0, sound=None):
    snd(sound or SHOT[own()], A); shot(pic, life, s=(s0, s1), p=p, arc=arc, spin=spin)
    if trail: stream(part(trail), 7, 3, 26, var=(7, 7), arc=arc)
    w(life - 2)
@op
def beam(h=70, n=9, p=None, p2=None, sound='beam', iv=3, life=22):
    snd(sound, A); stream('beam', n, iv, life, s=100, h=(h * 6 // 10, h), aim=1, p=p)
    if p2: w(3); stream('beam', n - 1, iv, life, s=100, h=(h // 4, h // 3), aim=1, p=p2); w(life - 3)
    else: w(life)
@op
def spray(pic='*', n=14, iv=2, life=22, y=20, p=None, sound=None): snd(sound or SHOT[own()], A); stream(part(pic), n, iv, life, var=(3, y), at='end', p=p, cycle=1); w(life + 4)
@op
def rings(n=5, s=110, p=None, sound='buzz', iv=6, life=26, pic='wave'): snd(sound, A); stream(pic, n, iv, life, s=(30, s), p=p, aim=1); w(life)
@op
def bolts(n=2, s=150, p=None, gap=7, sound='zap'):
    for i in range(n):
        x = (0, -20, 20, -8)[i % 4]
        snd(sound) if i % 2 == 0 else None
        fx('bolt', a=T, b=T, x0=x, x1=x, y0=-60, y1=-14, s=(60, 90), h=(100, s), life=16, ease='hit', p=p); w(gap)
@op
def fall(pic='*', n=10, var=30, p=None, sound=None, s=60, iv=3, life=22): snd(sound or SHOT[own()]); fx(part(pic), a=T, b=T, y0=-76, y1=14, n=n, iv=iv, life=life, var=(var, 8), solid=1, p=p, s=s, ease='in'); w(life)
@op
def slide(pic='surge', s=150, life=34, p=None, sound=None, y=14, w_=None): snd(sound or SHOT[own()], A); fx(pic, a=A, b=T, x0=-20, x1=20, y0=y, y1=y, s=(s // 2, s), life=life, solid=1, p=p); w(w_ or life * 2 // 3)
@op
def rise(pic='spike', s=130, p=None, life=34, sound='rumble', x=0, y=24, w_=8): snd(sound); fx(pic, a=T, b=T, x0=x, x1=x, y0=y + 20, y1=y - 14, s=(s // 2, s), h=(20, s), life=life, ease='hit', p=p); w(w_)
@op
def tower(s=90, p=None, life=34, sound=None): snd(sound or SHOT[own()]); fx('pillar', a=T, b=T, y0=-16, y1=-16, s=(20, s), h=190, life=life, ease='hit', p=p); w(life // 3)
@op
def wind(s=140, p=None, life=50, sound='wind', pic='vortex', at=T): snd(sound, at); fx(pic, a=at, b=at, y0=4, y1=-4, s=(50, s), life=life, ease='hit', p=p); w(life // 3)
@op
def blast(p=None, s=170, sound='boom'): snd(sound); ring(T, (20, s), 26, pic='shock', p=p); pop('impact', s=(40, min(190, s)), life=24, p=p)
@op
def meteors(n=3, s=80, p='ROCK', pic='boulder', tail='flames', tp='FIRE', gap=9):
    for i in range(n):
        x, y = SPOTS[i]; snd('star') if i % 2 == 0 else None
        fx(pic, a=T, b=T, x0=-90 + x, x1=x, y0=-90, y1=y, s=(s // 2, s), life=20, ease='in', p=p, spin=20, solid=1); fx(tail, a=T, b=T, x0=-90 + x, x1=x, y0=-90, y1=y, n=5, iv=2, life=22, var=(6, 6), p=tp); w(gap)

# ------------------------------------------------------------------ around somebody
@op
def pop_(pic, s=100, at=T, p=None, x=0, y=0, life=28, s0=10, rot=0, spin=0): pop(pic, at, x, y, life, s=(s0, s), p=p, rot=rot, spin=spin)
@op
def ring_(at=T, s0=20, s1=150, life=26, p=None, n=1, y=0): ring(at, (s0, s1), life, p=p, n=n, iv=7, y=y)
@op
def shock(at=T, s=170, p=None, life=28): ring(at, (20, s), life, pic='shock', p=p)
@op
def ground(at=T, s=180, p=None, n=2): ring(at, (30, s), 26, h=(10, s // 3), y=26, n=n, iv=7, p=p)
@op
def orbit(pic='*', n=6, r=34, at=A, life=44, p=None, spin=12, s=45, y=0): fx(part(pic), a=at, b=at, path='polar', flat=1, x0=r + 10, x1=r, y0=y, y1=y, n=n, spin=spin, life=life, p=p, s=s, solid=1)
@op
def up(pic='*', n=8, at=A, p=None, iv=3, life=32): floaty(part(pic), at, n, iv, p=p, life=life)
@op
def sink(pic='*', n=8, at=T, p=None, iv=3, life=32): fx(part(pic), a=at, b=at, y0=-34, y1=24, n=n, iv=iv, life=life, var=(26, 4), p=p)
@op
def spill(pic='*', n=12, at=A, r=60, p=None, g=0): burst(part(pic), at=at, n=n, r=r, p=p, g=g)
@op
def steal(pic='dots', n=10, p=None, sound='drain', s=30): snd(sound); stream(part(pic), n, 3, 26, a=T, b=A, var=(18, 18), at='start', wave=7, p=p, s=s); w(30)
@op
def eyes(p='RED', at=A, s=70, x=10, y=-14, life=36): fx('eye', a=at, b=at, x0=x, x1=x, y0=y, y1=y, s=s, h=(4, s), life=life, ease='hit', p=p)
@op
def aim_(p='RED', s=90): snd('lock'); fx('ring', a=T, b=T, s=(190, s), life=34, ease='hit', p=p); pop('cross', s=(10, s), life=34, p=p); w(20)

# ------------------------------------------------------------------ what helps and what hurts without a blow
@op
def better(pic='bars', p=None, n=6, pic2=None):         # values go up
    snd('up', A); ring(A, (150, 50), 30, h=(50, 18), y=26, y1=-24, p=p); floaty(part(pic), A, n, 3, p=p); tint(A, p or own(), 36, 8)
    if pic2: pop(pic2, A, s=(10, 110), life=30, p=p, y=-8)
    w(20)
@op
def worse(pic='bars', p=None, n=6):
    snd('down'); ring(T, (50, 150), 30, h=(18, 50), y=-24, y1=26, p=p); fx(part(pic), a=T, b=T, y0=-30, y1=24, n=n, iv=3, life=30, var=(24, 4), p=p); tint(T, p or own(), 36, 8); w(20)
@op
def heal_(p='GRASS', pic='stars', n=8, at=A): snd('heal', at); floaty(part(pic), at, n, 3, p=p); ring(at, (30, 130), 30, p=p); tint(at, p, 40, 9); w(22)
@op
def wall(p=None, pic='shield', s=130, life=46, x=22): snd('shield', A); fx(pic, a=A, b=A, x0=x, x1=x, s=(20, s), life=life, ease='hit', p=p); w(10); pop('cross', A, x + 10, -20, 20, s=(10, 80), p='WHITE'); w(12)
@op
def stare(p='RED', s=90, sound='hex'): eyes(p, A, s); snd(sound, A); w(16); mon(T, 'SHAKE', 2, 30); tint(T, p, 30, 8)
@op
def cloud_(p=None, pic='cloud', s=120, n=3, sound='gas', at=T): snd(sound, A); fx(pic, a=A, b=at, x0=10, n=n, iv=6, life=36, s=(30, s), var=(8, 12), at='end', p=p); w(30)
@op
def sing(n=9, p='SOUND', pic='notes', sound=None): snd(sound or 'sparkle', A); stream(pic, n, 4, 36, wave=10, var=(4, 16), at='end', p=p); mon(A, 'SWAY', 5, 40); w(32)
@op
def zzz(p='PSYCHIC'): snd('yawn'); floaty('bubbles', T, 5, 5, p=p); w(20)


@op
def punch(p=None, s=110, k=2, pic='*', n=9): thrust('fist', 24, s=(s // 2, s), x1=-4, p=p); stream(part(pic), 5, 2, 18, var=(8, 8), p=p); w(10); hit(k); burst(part(pic), n=n, r=52, g=10, p=p)
@op
def kick(p=None, s=100, k=2, x=-60, y=-20, rot=0): fx('foot', a=T, b=T, x0=x, x1=x // 8, y0=y, y1=y // 8, rot=rot, s=(s * 6 // 10, s), life=22, ease='hit', p=p); snd('swing'); w(10); hit(k)


# ------------------------------------------------------------------ small scenes
@op
def shine(): snd('shield', A); fx('slash', a=A, b=A, x0=-30, x1=30, y0=24, y1=-24, rot=-32, s=(60, 110), h=(20, 30), life=24, p='WHITE'); pop('cross', A, 16, -20, 22, s=(10, 90), p='WHITE'); w(12)
@op
def shower(pic='*', p=None): fx(part(pic), a=A, b=A, y0=-70, y1=20, n=14, iv=2, life=26, var=(34, 8), p=p); w(10)
@op
def selfcut(): snd('cut', A); fx('slash', a=A, b=A, rot=32, s=(50, 130), life=18, ease='out', p='RED'); mon(A, 'SHAKE', 4, 18); w(8)
@op
def swap():
    snd('whoosh', A)
    fx('orb', a=A, b=T, arc=50, s=(50, 50), life=34, p='GOLD', solid=1); fx('orb', a=T, b=A, arc=-40, s=(50, 50), life=34, p='TEAL', solid=1)
@op
def beamup(p='GOLD'): fx('pillar', a=A, b=A, y0=-16, y1=-16, s=(20, 110), h=190, life=44, ease='hit', p=p)
@op
def topbolt(): snd('zap', A); fx('bolt', a=A, b=A, y0=-60, y1=-20, s=(60, 90), h=(100, 150), life=18, ease='hit')
@op
def upbolts(): fx('bolt', a=T, b=T, x0=-20, x1=-20, y0=20, y1=-30, s=80, h=(60, 150), life=20, ease='hit'); fx('bolt', a=T, b=T, x0=20, x1=20, y0=20, y1=-30, s=80, h=(60, 150), life=20, ease='hit'); w(6)
@op
def raise_(p='GOLD'): snd('up'); ring(T, (150, 50), 30, h=(50, 18), y=26, y1=-24, p=p); floaty('bars', T, 6, 3, p=p); tint(T, p, 36, 8); w(16)
@op
def send(pic='slash', s=120, n=2): snd('swing', A); stream(pic, n, 6, 20, s=(s // 2, s), aim=1); w(18)
@op
def retreat(pic='*', n=8): stream(part(pic), n, 2, 22, a=T, b=A, var=(8, 10), arc=14)
@op
def wings(p=None): fx('wing', a=A, b=A, x0=-26, x1=-26, y0=-6, y1=-22, s=(70, 110), life=36, p=p, flip=1); fx('wing', a=A, b=A, x0=26, x1=26, y0=-6, y1=-22, s=(70, 110), life=36, p=p); snd('whoosh', A); w(14)
@op
def grow(pic='spike', p=None): snd('rumble', A); fx(pic, a=A, b=A, x0=24, x1=24, y0=40, y1=6, s=(60, 130), h=(20, 130), life=40, ease='hit', p=p); w(8)
@op
def roots(): snd('rumble', A); fx('web', a=A, b=A, y0=30, y1=26, s=(30, 170), h=(10, 60), life=50, ease='hit', p='GROUND'); w(12)
@op
def chain(p=None): snd('chain'); fx('ring', a=A, b=T, n=7, iv=3, life=26, s=(36, 36), h=(24, 24), p=p, solid=1); w(22)
@op
def crash(p=None): snd('dash', A); fx('lance', a=T, b=T, x0=-90, x1=0, y0=-90, y1=0, rot=32, s=(120, 180), life=18, ease='in', p=p); w(16)
@op
def upper(p=None): snd('swing'); fx('fist', a=T, b=T, x0=-10, x1=0, y0=56, y1=-30, rot=-64, s=(80, 140), life=24, ease='hit', p=p); w(10)
@op
def lob(pic='boulder', p=None): snd('swing', A); fx(pic, a=A, b=T, x0=10, arc=60, spin=24, s=(50, 80), life=26, solid=1, p=p); w(25)
@op
def lobbig(pic='orb', s=150, p=None): snd(SHOT[own()], A); fx(pic, a=A, b=T, x0=20, y0=-30, arc=70, s=(s * 6 // 10, s), life=30, solid=1, p=p); stream(part('*'), 7, 3, 28, arc=70, var=(8, 8)); w(28)
@op
def geyser(p=None): fx('pillar', a=A, b=A, x0=14, x1=14, y0=-20, y1=-30, s=(30, 110), h=190, life=30, ease='hit', p=p); snd('boom', A); w(14)
@op
def burst5(): fx('flames', a=T, b=T, path='polar', x0=4, x1=62, n=5, rot=-64, life=36, ease='out')
@op
def sunlight(): fx('sun', a=A, b=A, x0=-10, x1=-10, y0=-50, y1=-46, s=(40, 130), life=56, spin=6, p='GOLD', solid=1); snd('moon', A)
@op
def dewdrop(): fx('drops', a=A, b=A, y0=-60, y1=10, n=3, iv=8, life=24, ease='in', p='WATER'); w(18)
@op
def surge_a(): fx('surge', a=A, b=A, x0=-50, x1=50, y0=18, y1=18, s=(60, 100), life=44)
@op
def staff(p='SOUND'): fx('staff', a=A, b=T, x0=-10, x1=10, y0=-10, y1=-10, s=(90, 180), h=(50, 90), life=46, p=p, wave=8)
@op
def streaks():
    for r in (0, 42, 84): fx('slash', a=A, b=A, rot=r, s=(40, 150), h=(20, 40), life=26, p='WHITE')
@op
def sharpen(): snd('cut', A); fx('claw', a=A, b=A, x0=-10, x1=20, y0=-20, y1=10, s=(70, 120), life=22, p='WHITE'); w(12); snd('cut', A); fx('claw', a=A, b=A, x0=20, x1=-10, y0=-20, y1=10, s=(70, 120), life=22, p='WHITE', flip=1)
@op
def swingfoot(): snd('swing', A); fx('foot', a=A, b=A, x0=-10, x1=26, y0=10, y1=4, rot=-20, s=(70, 90), life=20, ease='hit'); w(8)
@op
def rings_around(n=4, s=170): ring(A, (20, s), 28, pic='shock', n=n, iv=7)


def perform(line):
    name, rest = line.split(':', 1)
    name, pal = name.split()
    M(name, pal)
    for part_ in rest.split(';'):
        words = part_.split()
        if not words: continue
        f = OPS.get(words[0])
        if not f: raise SystemExit('%s: no word %s' % (name, words[0]))
        val = lambda v: int(v) if re.fullmatch(r'-?\d+', v) else float(v) if re.fullmatch(r'-?\d*\.\d+', v) else {'A': A, 'T': T}.get(v, v)
        args, kw = [], {}
        for v in words[1:]:
            if '=' in v: k, v = v.split('=', 1); kw['w_' if k == 'w' else k] = val(v)
            else: args.append(val(v))
        try: f(*args, **kw)
        except TypeError as e: raise SystemExit('%s: %s: %s' % (name, part_.strip(), e))
