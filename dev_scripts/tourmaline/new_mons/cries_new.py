#!/usr/bin/env python3
"""Tourmaline: the cries of Plaguin and the new evolutions of Eevee, synthesised from scratch
with the voices of eternia_mons/make_cries.py. From the repository root."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'eternia_mons'))
from make_cries import *


def plaguin():
    b = B(1.0)                                              # a muffled honk behind a mask, breath, clinking glass
    noise(b, 0, .22, .3, .3, att=.08, rel=.1)
    throat(b, .14, .26, [(0, 300), (.4, 390), (1, 290)], [(0, 420), (1, 380)], [(0, 900), (1, 820)], growl=.35, bright=.75, rel=.08)
    throat(b, .44, .42, [(0, 330), (.3, 450), (1, 250)], [(0, 460), (1, 380)], [(0, 980), (1, 800)], growl=.45, bright=.75, vib=(11, .02), rel=.18)
    chime(b, .3, .3, 3300, .12); chime(b, .62, .35, 2794, .12)
    finish('plaguin', b, .24, .09)


def plaguin_mega():
    b = B(1.7)                                              # a storm of frost, a deep double call, shattering ice
    noise(b, 0, 1.2, .22, .2, att=.35, rel=.6)
    throat(b, .1, .5, [(0, 130), (.4, 185), (1, 140)], [(0, 400), (1, 420)], [(0, 850), (1, 900)], vol=.9, growl=.6, breath=.4, rel=.15)
    throat(b, .55, .85, [(0, 170), (.3, 265), (1, 115)], [(0, 480), (.4, 620), (1, 380)], [(0, 1000), (.4, 1250), (1, 800)], vol=1.0, growl=.6, breath=.3, vib=(7, .025), rel=.35)
    throat(b, .6, .7, [(0, 340), (.3, 530), (1, 260)], [(0, 700), (1, 600)], [(0, 1400), (1, 1200)], vol=.3, rel=.3)
    for i, hz in enumerate((3520, 2960, 2489, 3951)):
        chime(b, .7 + .11 * i, .4, hz, .13)
    finish('plaguin_mega', b, .3, .13, drive=1.2)


def valoreon():
    b = B(.85)                                              # two sharp battle shouts and a proud bark
    for st, hz in ((0, 560), (.16, 640)):
        throat(b, st, .12, [(0, hz), (.3, hz * 1.4), (1, hz)], [(0, 800), (1, 700)], [(0, 1700), (1, 1500)], growl=.3, att=.005, rel=.04)
        noise(b, st, .05, .3, .2, att=.002, rel=.04)
    throat(b, .34, .42, [(0, 520), (.25, 860), (1, 560)], [(0, 700), (.3, 1050), (1, 700)], [(0, 1600), (1, 1900)], growl=.35, rel=.16)
    finish('valoreon', b, .14, .08, drive=1.2)


def phanteon():
    b = B(1.15)                                             # a call that swells backwards and drifts away
    c = B(1.15)
    throat(c, .1, .6, [(0, 980), (.5, 700), (1, 620)], [(0, 700), (1, 500)], [(0, 1800), (1, 1300)], vib=(5, .03), breath=.35, rel=.45, att=.01)
    n = int(.72 * RATE)
    b[:n] = c[:n][::-1]
    throat(b, .62, .45, [(0, 640), (.4, 930), (1, 700)], [(0, 480), (1, 420)], [(0, 1300), (1, 1000)], vol=.45, vib=(7, .04), breath=.3, rel=.3)
    chime(b, .6, .5, 1865, .09)
    finish('phanteon', b, .42, .12)


def draceon():
    b = B(1.0)                                              # a young dragon: growl, then a rasping roar
    throat(b, 0, .22, [(0, 210), (1, 270)], [(0, 480), (1, 620)], [(0, 1200), (1, 1400)], growl=.7, breath=.3)
    throat(b, .18, .7, [(0, 320), (.25, 610), (.6, 560), (1, 300)], [(0, 520), (.3, 900), (1, 520)], [(0, 1300), (.3, 1800), (1, 1200)], growl=.55, vib=(15, .02), rel=.28)
    brass(b, .3, .5, 220, .18, .06, .25)
    finish('draceon', b, .2, .1, drive=1.3)


def chitineon():
    b = B(.85)                                              # clicking, whirring wings, a bright chirrup
    for i in range(5):
        noise(b, .045 * i, .02, .5, .05, att=.001, rel=.015, seed=i)
        chime(b, .045 * i, .04, 2300 + 200 * i, .25)
    throat(b, .26, .24, [(0, 1050), (1, 1380)], [(0, 1100), (1, 1300)], [(0, 2500), (1, 2700)], growl=.6, vib=(38, .09), rel=.06)
    throat(b, .5, .3, [(0, 1250), (.3, 1650), (1, 1100)], [(0, 1200), (1, 1100)], [(0, 2600), (1, 2300)], growl=.45, vib=(42, .07), rel=.12)
    finish('chitineon', b, .12, .06)


def ferreon():
    b = B(1.05)                                             # a drawn sword and a noble bark in a helmet
    noise(b, 0, .28, .2, .02, att=.12, rel=.1)
    chime(b, .12, .8, 1244, .3, ((1, 1), (2.32, .6), (3.9, .4), (4.7, .2)))
    throat(b, .28, .16, [(0, 430), (.4, 560), (1, 440)], [(0, 640), (1, 560)], [(0, 1450), (1, 1300)], att=.008, rel=.05)
    throat(b, .48, .42, [(0, 450), (.3, 690), (1, 470)], [(0, 640), (.3, 820), (1, 600)], [(0, 1500), (1, 1350)], growl=.2, rel=.18)
    chime(b, .48, .5, 933, .16, ((1, 1), (2.32, .6), (3.9, .3)))
    finish('ferreon', b, .3, .05)


def lithoreon():
    b = B(1.0)                                              # grinding stone, a deep hum, crystal notes
    noise(b, 0, .4, .4, .82, att=.03, rel=.2, crackle=.02)
    throat(b, .08, .3, [(0, 190), (1, 240)], [(0, 420), (1, 480)], [(0, 950), (1, 1050)], growl=.5, bright=.8)
    throat(b, .36, .5, [(0, 270), (.3, 380), (1, 240)], [(0, 480), (.3, 640), (1, 440)], [(0, 1100), (1, 1000)], growl=.3, bright=.85, rel=.2)
    for i, hz in enumerate((1568, 1976, 2349)):
        chime(b, .4 + .1 * i, .5, hz, .17)
    finish('lithoreon', b, .2, .11)


def terreon():
    b = B(.9)                                               # a fennec: quick chatter, then a long soft call; sand hisses
    for i in range(3):
        throat(b, .09 * i, .08, [(0, 880 + 60 * i), (1, 720)], [(0, 900), (1, 760)], [(0, 1900), (1, 1700)], att=.006, rel=.03, seed=i)
    throat(b, .3, .46, [(0, 700), (.35, 980), (1, 610)], [(0, 700), (.4, 950), (1, 640)], [(0, 1700), (1, 1450)], vib=(19, .03), rel=.2)
    noise(b, .2, .65, .1, .1, att=.25, rel=.3)
    finish('terreon', b, .16, .1)


def toxeon():
    b = B(.95)                                              # a croak like a tree frog, bubbles, a sly hiss
    for i in range(2):
        throat(b, .17 * i, .14, [(0, 480), (.5, 760), (1, 640)], [(0, 520), (1, 820)], [(0, 1500), (1, 1900)], growl=.7, att=.006, rel=.04, seed=i)
    throat(b, .38, .4, [(0, 560), (.35, 820), (1, 430)], [(0, 560), (.4, 860), (1, 500)], [(0, 1600), (1, 1300)], growl=.5, vib=(24, .05), rel=.15)
    for i in range(4):
        bubble(b, .3 + .12 * i, 380 + 70 * (i % 2), .28)
    noise(b, .62, .3, .16, .05, att=.05, rel=.2)
    finish('toxeon', b, .2, .08)


def soneon():
    b = B(1.1)                                              # three sung notes in thirds, a harp under them
    for i, (st, d, hz) in enumerate(((0, .2, 659), (.18, .2, 784), (.36, .55, 988))):
        for k, v in ((1, .6), (1.26, .35)):
            throat(b, st, d, [(0, hz * k), (1, hz * k)], [(0, 750), (1, 850)], [(0, 1700), (1, 1900)], vol=v, vib=(6, .012), att=.03, rel=.1 if i < 2 else .3)
    for i, hz in enumerate((330, 494, 659, 988, 1319)):
        chime(b, .07 * i, .6, hz, .14, ((1, 1), (2, .4), (3, .2)))
    finish('soneon', b, .28, .13)


def zephyreon():
    b = B(.95)                                              # wind, then a whistle that climbs like a lark
    noise(b, 0, .85, .2, .3, att=.3, rel=.45)
    throat(b, .1, .16, [(0, 900), (1, 1200)], [(0, 1000), (1, 1200)], [(0, 2300), (1, 2400)], breath=.3, rel=.05)
    throat(b, .28, .5, [(0, 1050), (.3, 1560), (.6, 1400), (1, 1750)], [(0, 1100), (1, 1500)], [(0, 2400), (1, 2700)], vib=(13, .035), breath=.25, rel=.22)
    finish('zephyreon', b, .25, .1)


def mareep_eternia():
    b = B(.95)                                              # a sleepy bleat and a music box
    for i, hz in enumerate((1568, 1319, 1047)):
        chime(b, .1 * i, .5, hz, .16)
    throat(b, .12, .55, [(0, 520), (.25, 640), (1, 430)], [(0, 700), (1, 560)], [(0, 1600), (1, 1300)], growl=.2, vib=(9, .06), breath=.15, rel=.25)
    finish('mareep_eternia', b, .28, .12)


def flaaffy_eternia():
    b = B(1.05)                                             # two bleats, the second one drifts off
    throat(b, 0, .2, [(0, 480), (.4, 600), (1, 520)], [(0, 680), (1, 600)], [(0, 1550), (1, 1400)], growl=.25, vib=(10, .06), rel=.08)
    throat(b, .26, .6, [(0, 540), (.2, 720), (1, 400)], [(0, 720), (1, 520)], [(0, 1650), (1, 1200)], growl=.2, vib=(8, .07), breath=.2, rel=.3)
    for i, hz in enumerate((1175, 1568, 1976)):
        chime(b, .3 + .12 * i, .5, hz, .14)
    finish('flaaffy_eternia', b, .3, .12)


def ampharos_eternia():
    b = B(1.5)                                              # a deep lullaby call under slow bells
    for i, hz in enumerate((392, 494, 587, 784)):
        chime(b, .16 * i, .9, hz * 2, .15)
    throat(b, .05, .45, [(0, 300), (.4, 390), (1, 340)], [(0, 520), (1, 600)], [(0, 1150), (1, 1250)], growl=.25, vib=(6, .03), rel=.15)
    throat(b, .5, .75, [(0, 360), (.3, 500), (1, 250)], [(0, 600), (.3, 720), (1, 440)], [(0, 1300), (1, 950)], growl=.25, vib=(5, .05), breath=.2, rel=.4)
    finish('ampharos_eternia', b, .36, .15)


def crackle(b, st, d, n, vol=.35, seed=0):
    """embers: short dry pops"""
    for i in range(n):
        noise(b, st + d * i / n + .013 * ((i * 7 + seed) % 3), .012, vol, .1, att=.001, rel=.012, seed=seed + i)


def drum(b, st, hz, vol=.9, d=.22):
    """a taiko: a low tone that drops, with a slap"""
    throat(b, st, d, [(0, hz * 1.7), (.18, hz), (1, hz * .8)], [(0, 300), (1, 240)], [(0, 700), (1, 600)], vol=vol, bright=.6, att=.003, rel=d * .7)
    noise(b, st, .03, .4 * vol, .4, att=.001, rel=.025)


def budew_eternia():
    b = B(.7)                                               # a tiny peep with a crackle
    crackle(b, 0, .5, 6, .3)
    throat(b, .04, .12, [(0, 900), (1, 1150)], [(0, 900), (1, 1100)], [(0, 2100), (1, 2300)], rel=.04)
    throat(b, .2, .28, [(0, 1050), (.4, 1380), (1, 980)], [(0, 950), (1, 850)], [(0, 2200), (1, 2000)], vib=(14, .04), rel=.12)
    finish('budew_eternia', b, .16, .08)


def roselia_eternia():
    b = B(.95)                                              # two graceful calls over a small flame
    noise(b, 0, .7, .12, .35, att=.1, rel=.3); crackle(b, .1, .6, 7, .25, 3)
    throat(b, .02, .18, [(0, 780), (.5, 990), (1, 880)], [(0, 800), (1, 900)], [(0, 1900), (1, 2050)], vib=(9, .02), rel=.06)
    throat(b, .26, .46, [(0, 940), (.3, 1240), (1, 760)], [(0, 900), (.3, 1050), (1, 700)], [(0, 2100), (1, 1700)], vib=(8, .035), rel=.2)
    finish('roselia_eternia', b, .24, .1)


def roserade_eternia():
    b = B(1.25)                                             # castanets, a sweeping cape of fire, a proud call
    for st in (0, .09, .18, .23):
        chime(b, st, .05, 1650, .3); noise(b, st, .015, .4, .1, att=.001, rel=.012)
    noise(b, .2, .6, .3, .45, att=.2, rel=.35)
    throat(b, .3, .2, [(0, 560), (.4, 740), (1, 660)], [(0, 700), (1, 780)], [(0, 1600), (1, 1700)], rel=.06)
    throat(b, .54, .55, [(0, 700), (.25, 1080), (.6, 960), (1, 620)], [(0, 760), (.3, 1000), (1, 640)], [(0, 1800), (1, 1500)], vib=(7, .04), growl=.15, rel=.25)
    crackle(b, .5, .6, 8, .3, 5)
    finish('roserade_eternia', b, .3, .11, drive=1.15)


def rolycoly_eternia():
    b = B(.8)                                               # a rolling pebble, a spark, a small hollow voice
    noise(b, 0, .3, .35, .75, att=.02, rel=.12, crackle=.03)
    throat(b, .1, .16, [(0, 330), (1, 400)], [(0, 480), (1, 560)], [(0, 1100), (1, 1200)], growl=.35, rel=.05)
    throat(b, .32, .28, [(0, 390), (.4, 520), (1, 360)], [(0, 520), (1, 460)], [(0, 1200), (1, 1050)], growl=.3, rel=.12)
    chime(b, .34, .35, 2093, .2)
    finish('rolycoly_eternia', b, .16, .08)


def carkol_eternia():
    b = B(1.05)                                             # wheels on rails, a humming load
    for i in range(4):
        noise(b, .1 * i, .05, .4, .6, att=.002, rel=.04, seed=i); chime(b, .1 * i, .08, 740, .14)
    throat(b, .3, .6, [(0, 200), (.35, 290), (1, 185)], [(0, 450), (.3, 580), (1, 420)], [(0, 1000), (1, 900)], growl=.5, vib=(30, .03), rel=.2)
    for i, hz in enumerate((1480, 1865)):
        chime(b, .45 + .14 * i, .45, hz, .17)
    finish('carkol_eternia', b, .22, .1, drive=1.15)


def coalossal_eternia():
    b = B(1.5)                                              # a mountain moves, then thunder in the crystals
    noise(b, 0, .8, .45, .88, att=.1, rel=.4, crackle=.02)
    throat(b, .1, .4, [(0, 105), (.4, 140), (1, 120)], [(0, 380), (1, 430)], [(0, 850), (1, 900)], growl=.6, rel=.12)
    throat(b, .5, .75, [(0, 130), (.25, 205), (1, 90)], [(0, 430), (.3, 560), (1, 350)], [(0, 950), (1, 780)], growl=.6, vib=(28, .03), rel=.32)
    for i, hz in enumerate((1109, 1397, 1661)):
        chime(b, .55 + .09 * i, .6, hz, .15)
    crackle(b, .6, .4, 9, .35, 2)
    finish('coalossal_eternia', b, .3, .13, drive=1.3)


def coalossal_eternia_mega():
    b = B(1.8)                                              # the same mountain with a storm on top
    noise(b, 0, 1.2, .45, .85, att=.15, rel=.6, crackle=.03)
    throat(b, .08, .45, [(0, 90), (.4, 130), (1, 105)], [(0, 380), (1, 430)], [(0, 850), (1, 900)], growl=.7, rel=.12)
    throat(b, .5, 1.0, [(0, 115), (.25, 220), (.7, 170), (1, 75)], [(0, 430), (.3, 620), (1, 340)], [(0, 950), (.3, 1250), (1, 760)], growl=.65, vib=(33, .04), rel=.4)
    throat(b, .55, .8, [(0, 230), (.25, 440), (1, 150)], [(0, 640), (1, 500)], [(0, 1400), (1, 1100)], vol=.3, growl=.4, rel=.35)
    for i, hz in enumerate((1109, 1397, 1661, 2217)):
        chime(b, .5 + .08 * i, .8, hz, .15)
    for k in range(3):
        crackle(b, .35 + .35 * k, .16, 9, .45, k * 5)
    finish('coalossal_eternia_mega', b, .32, .14, drive=1.45)


def caterpie_eternia():
    b = B(.7)                                               # small clicks and a thin squeak with an echo
    for i in range(3):
        noise(b, .05 * i, .018, .4, .06, att=.001, rel=.014, seed=i)
    throat(b, .16, .3, [(0, 1150), (.4, 1500), (1, 1200)], [(0, 1000), (1, 1150)], [(0, 2500), (1, 2400)], growl=.3, vib=(26, .05), rel=.12)
    finish('caterpie_eternia', b, .36, .13)


def metapod_eternia():
    b = B(1.0)                                              # rustling cloth and a muffled whisper
    for i in range(3):
        noise(b, .16 * i, .16, .3, .12 + .08 * i, att=.06, rel=.07, seed=i)
    throat(b, .3, .5, [(0, 420), (.5, 500), (1, 390)], [(0, 380), (1, 340)], [(0, 950), (1, 850)], breath=.55, bright=.7, vib=(6, .04), rel=.25)
    finish('metapod_eternia', b, .4, .14)


def butterfree_eternia():
    b = B(1.2)                                              # soft wing beats, a sad call, a glass bell
    for i in range(5):
        noise(b, .08 * i, .06, .25, .5, att=.02, rel=.03, seed=i)
    throat(b, .18, .28, [(0, 720), (.5, 900), (1, 820)], [(0, 650), (1, 760)], [(0, 1800), (1, 1950)], breath=.2, vib=(7, .03), rel=.1)
    throat(b, .5, .5, [(0, 860), (.25, 1120), (1, 640)], [(0, 780), (1, 560)], [(0, 1950), (1, 1450)], breath=.25, vib=(6, .05), rel=.28)
    chime(b, .5, .6, 1319, .13); chime(b, .64, .5, 1568, .1)
    finish('butterfree_eternia', b, .4, .14)


def butterfree_eternia_mega():
    b = B(1.7)                                              # a small choir under church bells
    for i, hz in enumerate((523, 659, 784)):
        throat(b, .15 + .07 * i, 1.0, [(0, hz), (.4, hz * 1.03), (1, hz * .94)], [(0, 600), (1, 680)], [(0, 1100), (1, 1300)], vol=.35, vib=(5 + i, .02), breath=.25, att=.15, rel=.4, seed=i)
    throat(b, .55, .65, [(0, 880), (.3, 1220), (1, 700)], [(0, 800), (1, 600)], [(0, 2000), (1, 1500)], breath=.2, vib=(6, .05), rel=.32)
    for st, hz in ((0, 392), (.4, 523)):
        chime(b, st, 1.0, hz, .25, ((1, 1), (2.4, .6), (3.0, .4), (4.5, .2)))
    finish('butterfree_eternia_mega', b, .42, .16)


def snivy_eternia():
    b = B(.75)                                              # a short hiss and a haughty chirp
    noise(b, 0, .2, .28, .05, att=.03, rel=.08)
    throat(b, .16, .13, [(0, 640), (.5, 860), (1, 760)], [(0, 700), (1, 850)], [(0, 1700), (1, 1900)], rel=.04)
    throat(b, .32, .26, [(0, 820), (.3, 1040), (1, 700)], [(0, 850), (1, 680)], [(0, 1950), (1, 1600)], growl=.15, rel=.1)
    finish('snivy_eternia', b, .16, .08)


def servine_eternia():
    b = B(.95)                                              # a rattle, a reed pipe, a hiss that runs out
    for i in range(6):
        noise(b, .035 * i, .02, .35, .08, att=.001, rel=.016, seed=i)
    throat(b, .2, .5, [(0, 520), (.2, 700), (.5, 620), (.75, 760), (1, 560)], [(0, 640), (.5, 800), (1, 600)], [(0, 1500), (1, 1450)], growl=.2, vib=(12, .03), rel=.18)
    noise(b, .5, .35, .22, .05, att=.1, rel=.22)
    finish('servine_eternia', b, .22, .1)


def serperior_eternia():
    b = B(1.4)                                              # sand, a regal hiss, a horn from a temple
    noise(b, 0, 1.1, .16, .15, att=.4, rel=.5); noise(b, .05, .35, .3, .05, att=.1, rel=.14)
    brass(b, .28, .8, 196, .22, .1, .3)
    throat(b, .3, .28, [(0, 330), (.4, 450), (1, 410)], [(0, 560), (1, 660)], [(0, 1250), (1, 1400)], growl=.3, rel=.08)
    throat(b, .62, .6, [(0, 420), (.25, 630), (.55, 560), (1, 340)], [(0, 640), (.3, 800), (1, 500)], [(0, 1400), (.3, 1650), (1, 1150)], growl=.3, vib=(9, .035), rel=.28)
    finish('serperior_eternia', b, .32, .13, drive=1.15)


def chimchar_eternia():
    b = B(.75)                                              # two quick beats and a cheeky screech
    drum(b, 0, 190, .7, .14); drum(b, .12, 230, .7, .14)
    for i in range(2):
        throat(b, .24 + .13 * i, .12, [(0, 900), (.5, 1250), (1, 1000)], [(0, 900), (1, 1050)], [(0, 2100), (1, 2000)], growl=.3, rel=.04, seed=i)
    finish('chimchar_eternia', b, .14, .07)


def monferno_eternia():
    b = B(1.0)                                              # three beats, then a howl in time
    for st, hz in ((0, 150), (.13, 150), (.24, 200)):
        drum(b, st, hz, .8, .18)
    throat(b, .3, .15, [(0, 620), (.5, 860), (1, 700)], [(0, 760), (1, 850)], [(0, 1700), (1, 1700)], growl=.4, rel=.05)
    throat(b, .49, .36, [(0, 680), (.3, 1010), (1, 600)], [(0, 800), (.3, 1000), (1, 700)], [(0, 1800), (1, 1500)], growl=.4, vib=(16, .03), rel=.15)
    finish('monferno_eternia', b, .18, .09, drive=1.2)


def infernape_eternia():
    b = B(1.45)                                             # a roll on five drums, a battle roar, one last beat
    for i in range(6):
        drum(b, .075 * i, 110 + 14 * i, .5 + .07 * i, .16)
    throat(b, .4, .18, [(0, 400), (.5, 590), (1, 500)], [(0, 680), (1, 780)], [(0, 1500), (1, 1550)], growl=.5, rel=.05)
    throat(b, .6, .6, [(0, 470), (.25, 800), (.6, 700), (1, 400)], [(0, 720), (.3, 980), (1, 600)], [(0, 1600), (.3, 1900), (1, 1300)], growl=.5, vib=(14, .035), rel=.25)
    drum(b, .62, 90, 1.0, .3); drum(b, 1.12, 82, .9, .3)
    finish('infernape_eternia', b, .24, .11, drive=1.35)


def spheal_eternia():
    b = B(.8)                                               # a happy bark in the bath
    for i in range(3):
        bubble(b, .06 + .1 * i, 420 + 90 * i, .3)
    throat(b, .02, .14, [(0, 460), (.4, 620), (1, 520)], [(0, 520), (1, 620)], [(0, 1300), (1, 1400)], rel=.05)
    throat(b, .22, .36, [(0, 500), (.35, 740), (1, 440)], [(0, 560), (.4, 720), (1, 480)], [(0, 1350), (1, 1150)], vib=(15, .05), rel=.15)
    finish('spheal_eternia', b, .22, .1)


def sealeo_eternia():
    b = B(1.05)                                             # a deep satisfied bark and escaping steam
    throat(b, 0, .2, [(0, 270), (.4, 370), (1, 310)], [(0, 480), (1, 560)], [(0, 1100), (1, 1200)], growl=.35, rel=.07)
    throat(b, .25, .5, [(0, 300), (.3, 440), (1, 250)], [(0, 520), (.35, 660), (1, 420)], [(0, 1200), (1, 980)], growl=.35, vib=(12, .04), rel=.2)
    noise(b, .4, .5, .24, .06, att=.15, rel=.28)
    for i in range(3):
        bubble(b, .3 + .13 * i, 300 + 60 * i, .28)
    finish('sealeo_eternia', b, .25, .11)


def walrein_eternia():
    b = B(1.5)                                              # a geyser and the bellow of an old bull
    for i in range(5):
        bubble(b, .07 * i, 190 + 45 * i, .32)
    noise(b, .2, .9, .3, .12, att=.3, rel=.45)
    throat(b, .15, .3, [(0, 150), (.4, 215), (1, 180)], [(0, 420), (1, 500)], [(0, 950), (1, 1020)], growl=.5, rel=.1)
    throat(b, .5, .8, [(0, 180), (.25, 290), (.6, 250), (1, 130)], [(0, 480), (.3, 640), (1, 380)], [(0, 1050), (.3, 1250), (1, 850)], growl=.5, vib=(10, .04), rel=.35)
    finish('walrein_eternia', b, .3, .13, drive=1.25)


if __name__ == '__main__':
    todo = [plaguin, plaguin_mega, valoreon, phanteon, draceon, chitineon, ferreon, lithoreon, terreon, toxeon, soneon, zephyreon, mareep_eternia, flaaffy_eternia, ampharos_eternia]
    todo += [f for n, f in list(globals().items()) if n.endswith(('_eternia', '_eternia_mega')) and f not in todo]
    for f in todo:
        if len(sys.argv) < 2 or f.__name__ in sys.argv[1:]:
            f()
    print('cries:', len(todo))
