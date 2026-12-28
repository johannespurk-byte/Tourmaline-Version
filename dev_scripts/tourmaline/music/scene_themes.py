"""Tourmaline: the tunes outside battles: maps, victories, fanfares, evolution. All composed for this game; notation: arranger.py."""

# ------------------------------------------------------------------ maps
# comp: how the chords are played, perc: percussion, bass: BASSES of the arranger, sea: waves roll onto the beach
MAPS = {
    # CORALIA ISLE: home. The first tune of the adventure: a call (5 8), a sigh, and a long look at the horizon
    'coralia': dict(key='F', mode='major', bpm=100, lead='flute', lead2='nylon', second='strings', answer='glock', comp='arp', comp_v='harp', walk='latin', perc='island', sea=True,
        A=['5:2 8:3 7:1 5:2', '6:3 5:1 3:4', '4:2 6:2 8:2 9:2', '7:6 5:2', '5:2 8:3 9:1 10:2', '9:3 8:1 6:4', '4:2 6:1 8:1 7:2 5:2', '8:6 r:2'],
        B=['10:3 9:1 10:2 12:2', '11:3 10:1 8:4', '9:3 8:1 9:2 11:2', '10:6 r:2', '8:3 7:1 6:2 8:2', '10:2 9:2 5:4', '6:2 8:2 11:2 10:2', '9:4 7:4']),
    # at home: the same call as a music box
    'coralia_home': dict(key='Bb', mode='major', bpm=84, lead='epiano', lead2='flute', second='strings', answer='glock', comp='rock', comp_v='piano', walk='half', perc='none',
        A=['5:3 8:1 7:2 5:2', '6:4 3:4', '4:3 5:1 6:2 4:2', '5:6 r:2', '5:3 8:1 10:2 9:2', '8:3 7:1 6:4', '4:2 6:2 5:2 2:2', '1:6 r:2'],
        B=['3:2 5:2 8:4', '7:2 6:2 5:4', '6:3 7:1 8:2 6:2', '5:6 r:2', '4:2 6:2 9:4', '8:2 7:2 3:4', '4:2 5:2 6:2 7:2', '9:4 7:4']),
    # the beaches: barefoot, a steel-drum tune over an offbeat guitar
    'coralia_beach': dict(key='A', mode='major', bpm=124, lead='xylo', lead2='whistle', second='flute', answer='nylon', comp='strum', comp_v='nylon', walk='latin', perc='calypso', sea=True,
        A=['5:1 5:1 6:1 8:2 6:1 5:2', '3:1 5:1 r:1 6:3 5:2', '4:1 4:1 6:1 8:2 9:1 8:2', '7:1 5:1 r:1 9:3 r:2', '5:1 5:1 6:1 8:2 10:1 9:2', '8:1 6:1 r:1 8:3 5:2', '4:1 6:1 8:1 9:2 8:1 7:2', '8:4 r:4'],
        B=['10:3 9:3 8:2', '6:1 8:1 r:1 9:3 r:2', '9:3 8:3 6:2', '5:1 6:1 r:1 8:3 r:2', '6:3 8:3 10:2', '9:1 8:1 r:1 6:3 5:2', '4:1 5:1 6:1 8:2 9:1 11:2', '9:4 7:4']),
    # the paths inland: leaves, light, and something that watches kindly
    'coralia_forest': dict(key='D', mode='dorian', bpm=96, lead='oboe', lead2='flute', second='strings', answer='glock', comp='arp', comp_v='harp', walk='half', perc='shaker',
        A=['1:3 2:1 3:2 5:2', '6:3 5:1 4:4', '3:2 4:1 3:1 1:2 0:2', '2:6 r:2', '1:3 2:1 3:2 5:2', '8:3 7:1 6:4', '5:2 4:1 3:1 4:2 2:2', '1:6 r:2'],
        B=['8:3 9:1 10:2 8:2', '9:2 7:2 5:4', '6:3 7:1 8:2 6:2', '5:6 r:2', '4:3 5:1 6:2 8:2', '7:2 5:2 3:4', '4:2 6:2 5:2 7:2', '9:4 5:4']),
    # MOSSGROVE: a village dance in three, wooden shoes and an accordion
    'mossgrove': dict(key='G', mode='major', bpm=138, bar=6, lead='accordion', lead2='flute', second='oboe', answer='pizz', comp='waltz', comp_v='pizz', walk='long', perc='waltz',
        A=['5:2 6:1 5:1 3:2', '8:4 7:2', '6:2 7:1 6:1 4:2', '5:6', '3:2 4:1 5:1 8:2', '10:3 9:1 8:2', '7:2 6:2 9:2', '7:4 5:2', '5:2 6:1 5:1 3:2', '8:4 10:2', '9:2 8:1 7:1 6:2', '8:6', '6:2 8:2 6:2', '5:3 4:1 3:2', '2:2 5:2 7:2', '8:5 r:1'],
        B=['10:3 11:1 10:2', '9:2 8:2 5:2', '6:3 7:1 8:2', '7:6', '9:3 10:1 9:2', '8:2 7:2 3:2', '6:2 5:2 4:2', '5:6', '10:3 11:1 12:2', '11:2 10:2 8:2', '6:2 8:2 11:2', '10:6', '9:2 8:2 6:2', '5:2 8:2 10:2', '9:4 7:2', '9:6']),
    # its houses: an evening by the stove
    'mossgrove_home': dict(key='D', mode='major', bpm=92, bar=6, lead='nylon', lead2='oboe', second='strings', answer='glock', comp='waltz', comp_v='harp', walk='long', perc='none',
        A=['5:2 6:1 5:1 3:2', '8:4 7:2', '6:3 5:1 4:2', '5:6', '3:2 5:2 8:2', '7:3 6:1 5:2', '4:2 3:2 2:2', '1:5 r:1'],
        B=['8:3 9:1 10:2', '9:4 5:2', '6:3 7:1 8:2', '7:6', '4:3 5:1 6:2', '5:2 8:2 10:2', '9:2 8:2 7:2', '9:4 7:2']),
    'grove_center': dict(key='F', mode='major', bpm=112, lead='glock', lead2='flute', second='epiano', answer='pizz', comp='rock', comp_v='piano', walk='latin', perc='light',
        A=['5:1 6:1 5:1 3:1 8:4', '7:1 8:1 7:1 5:1 6:4', '4:1 5:1 4:1 2:1 6:2 5:2', '3:6 r:2', '5:1 6:1 5:1 3:1 10:4', '9:1 10:1 9:1 7:1 8:4', '6:2 8:2 7:1 6:1 7:2', '8:6 r:2'],
        B=['10:2 8:2 9:2 7:2', '8:2 6:2 5:4', '6:2 4:2 8:2 6:2', '5:6 r:2', '10:2 8:2 12:2 10:2', '9:2 7:2 8:4', '6:1 7:1 8:1 9:1 10:2 8:2', '9:4 7:4']),
    'grove_mart': dict(key='C', mode='major', bpm=140, lead='xylo', lead2='trumpet', second='pizz', answer='glock', comp='strum', comp_v='piano', walk='octave', perc='dance',
        A=['1:1 3:1 5:1 r:1 8:1 r:1 5:2', '6:1 r:1 6:1 5:1 3:4', '4:1 6:1 8:1 r:1 9:1 r:1 8:2', '7:1 r:1 6:1 7:1 5:4', '1:1 3:1 5:1 r:1 10:1 r:1 8:2', '9:1 r:1 9:1 8:1 6:4', '4:1 5:1 6:1 r:1 7:1 r:1 9:2', '8:4 r:4'],
        B=['8:3 6:1 8:2 9:2', '10:3 8:1 5:4', '6:3 5:1 6:2 8:2', '7:3 5:1 2:4', '8:3 6:1 8:2 9:2', '10:3 12:1 10:4', '11:2 10:2 9:2 8:2', '9:4 7:4']),
    # the laboratory: glass tubes, blinking lights, a professor who hums
    'lab': dict(key='E', mode='dorian', bpm=118, lead='epiano', lead2='flute', second='pizz', answer='bell', comp='tick', comp_v='pizz', walk='sync', perc='electro',
        A=['1:1 5:1 r:1 4:1 5:1 7:1 5:2', '6:1 5:1 r:1 3:1 4:4', '1:1 5:1 r:1 4:1 5:1 8:1 7:2', '5:6 r:2', '1:1 5:1 r:1 4:1 5:1 7:1 8:2', '9:1 8:1 r:1 7:1 6:4', '4:1 5:1 r:1 6:1 5:1 3:1 2:2', '1:6 r:2'],
        B=['8:3 7:1 5:2 7:2', '6:3 5:1 3:4', '4:3 5:1 6:2 8:2', '7:6 r:2', '10:3 9:1 8:2 7:2', '6:3 8:1 5:4', '4:2 6:2 5:2 3:2', '2:4 5:4']),
    # the BLOSSOM WOODS and the trial: petals, bells, an old promise
    'blossom_woods': dict(key='B', mode='aeolian', bpm=104, lead='flute', lead2='koto', second='choir', answer='glock', comp='arp', comp_v='harp', walk='tres', perc='tribal',
        A=['5:3 6:1 5:2 3:2', '4:3 3:1 1:4', '3:2 4:2 5:2 7:2', '5:6 r:2', '8:3 9:1 8:2 5:2', '7:3 6:1 5:4', '6:2 5:2 4:2 2:2', '1:6 r:2'],
        B=['10:3 9:1 8:4', '7:2 8:2 5:4', '6:3 7:1 8:2 10:2', '9:6 r:2', '10:3 9:1 8:2 12:2', '10:2 9:2 7:4', '6:2 8:2 7:2 5:2', '2:4 7:4']),
    # the lighthouse in the shadow: clockwork, a fog horn, six floors of silence
    'lighthouse': dict(key='C', mode='harmonic', bpm=104, lead='glock', lead2='strings', second='choir', answer='horn', comp='tick', comp_v='pizz', walk='pulse8', perc='clock', sea=True,
        A=['1:3 2:1 3:4', '5:2 4:2 3:4', '2:3 3:1 4:2 6:2', '5:6 r:2', '8:3 7:1 5:4', '6:2 5:2 3:4', '4:2 3:2 2:2 4:2', '1:6 r:2'],
        B=['8:4 10:4', '9:3 8:1 7:4', '6:4 8:4', '5:6 r:2', '4:3 5:1 6:2 8:2', '7:2 5:2 3:4', '4:2 6:2 5:2 2:2', '7:8']),
    # its light is golden again: the same steps in major
    'lighthouse_day': dict(key='Eb', mode='major', bpm=108, lead='flute', lead2='strings', second='horn', answer='glock', comp='arp', comp_v='harp', walk='half', perc='light', sea=True,
        A=['1:3 2:1 3:4', '5:2 4:2 3:4', '2:3 3:1 4:2 6:2', '5:6 r:2', '8:3 7:1 5:4', '10:2 9:2 8:4', '6:2 8:2 7:2 5:2', '8:6 r:2'],
        B=['10:4 12:4', '11:3 10:1 9:4', '8:4 10:4', '9:6 r:2', '6:3 7:1 8:2 10:2', '9:2 8:2 5:4', '4:2 6:2 8:2 9:2', '7:4 9:4']),
    # the nightmare: the call of the island, broken
    'nightmare': dict(key='C#', mode='locrian', bpm=76, lead='choir', lead2='bell', second='strings', answer='sq12', comp='trem', comp_v='strings', walk='heart', perc='heart',
        A=['5:4 8:4', '7:3 6:1 5:4', '4:4 2:4', '5:6 r:2', '5:4 8:4', '9:3 8:1 6:4', '4:2 5:2 2:4', '1:6 r:2'],
        B=['8:6 9:2', '8:4 5:4', '6:6 7:2', '5:8', '4:4 6:4', '5:4 2:4', '4:3 3:1 2:4', '5:8']),
    # PALMERA on the mainland: a harbour town in the evening sun, everybody has time
    'palmera': dict(key='D', mode='major', bpm=120, lead='nylon', lead2='trumpet', second='flute', answer='accordion', comp='strum', comp_v='nylon', walk='latin', perc='bossa', sea=True,
        A=['3:1 5:2 6:1 5:2 3:2', '8:3 7:1 6:4', '4:1 6:2 8:1 7:2 6:2', '5:6 r:2', '3:1 5:2 6:1 8:2 10:2', '9:3 8:1 6:4', '4:1 6:2 5:1 4:2 2:2', '1:6 r:2'],
        B=['10:3 9:1 8:2 6:2', '9:3 8:1 5:4', '8:3 6:1 4:2 6:2', '5:6 r:2', '6:3 7:1 8:2 10:2', '12:3 10:1 9:4', '8:2 6:2 9:2 8:2', '7:4 9:4']),
    'palmera_home': dict(key='G', mode='major', bpm=96, lead='piano', lead2='nylon', second='flute', answer='glock', comp='strum', comp_v='nylon', walk='half', perc='light',
        A=['3:1 5:2 6:1 5:2 3:2', '8:3 7:1 6:4', '4:1 6:2 5:1 4:2 2:2', '3:6 r:2', '3:1 5:2 6:1 8:2 10:2', '9:3 8:1 6:4', '4:2 5:2 6:2 7:2', '8:6 r:2'],
        B=['6:2 8:2 10:4', '9:2 8:2 5:4', '6:2 5:2 4:2 6:2', '5:6 r:2', '6:2 8:2 10:4', '12:2 10:2 9:4', '8:2 6:2 4:2 6:2', '5:4 7:4']),
    # the gym of MOSSGROVE: a clearing full of wings. Everything hums
    'gym': dict(key='A', mode='dorian', bpm=132, lead='trumpet', lead2='saw', second='strings', answer='xylo', comp='tick', comp_v='pizz', walk='classic', perc='march',
        A=['1:3 5:1 4:2 5:2', '7:3 5:1 4:4', '3:2 4:2 5:2 3:2', '2:6 r:2', '1:3 5:1 4:2 5:2', '8:3 7:1 5:4', '6:2 5:2 4:2 3:2', '4:4 5:4'],
        B=['8:2 9:2 10:4', '9:2 8:2 7:4', '6:2 7:2 8:4', '7:2 5:2 4:4', '8:2 9:2 10:4', '11:2 10:2 9:4', '8:2 7:2 6:2 4:2', '5:4 7:4']),
    # before a raid: the giant waits behind the light
    'raid_lobby': dict(key='D', mode='phrygian', bpm=126, lead='horn', lead2='brass', second='choir', answer='bell', comp='tick', comp_v='chug', walk='pulse8', perc='raid',
        A=['1:4 2:2 3:2', '5:6 4:2', '3:4 2:2 3:2', '1:6 r:2', '1:4 2:2 3:2', '5:4 8:4', '7:4 6:2 5:2', '4:4 2:4'],
        B=['8:4 9:2 10:2', '9:6 8:2', '7:4 8:2 9:2', '8:6 r:2', '6:4 7:2 8:2', '10:4 9:4', '8:2 7:2 6:2 5:2', '4:4 2:4']),
}

# ------------------------------------------------------------------ victories: F two bars of triumph, then A comes again and again
VICTORY = {
    'wild':     dict(key='C', mode='major', bpm=150, lead='trumpet', second='strings', perc='pop', walk='octave',
        F=['5:0.5 5:0.5 5:1 8:2 7:1 8:1 9:2', '10:3 9:1 10:4'],
        A=['5:1 3:1 5:1 8:3 7:2', '6:1 4:1 6:1 9:3 8:2', '7:1 5:1 7:1 10:3 9:2', '8:2 9:2 5:4', '5:1 3:1 5:1 8:3 10:2', '9:1 8:1 6:1 11:3 10:2', '9:2 8:2 7:2 9:2', '8:4 5:2 r:2']),
    'trainer':  dict(key='D', mode='major', bpm=146, lead='brass', second='trumpet', perc='drive', walk='classic', guitar='power',
        F=['8:1 8:0.5 8:0.5 8:1 5:1 10:2 9:2', '12:3 11:1 10:4'],
        A=['3:3 5:1 8:2 10:2', '9:3 8:1 6:4', '4:3 6:1 9:2 8:2', '7:3 6:1 5:4', '3:3 5:1 8:2 12:2', '11:3 10:1 9:4', '6:2 8:2 7:2 9:2', '8:6 r:2']),
    'gym':      dict(key='E', mode='major', bpm=140, lead='brass', second='strings', perc='march', walk='classic', guitar='power',
        F=['5:1 5:0.5 5:0.5 8:2 5:1 8:1 10:2', '12:2 13:2 12:4'],
        A=['8:3 9:1 10:4', '12:3 10:1 9:4', '6:3 7:1 8:2 10:2', '9:6 5:2', '8:3 9:1 10:4', '12:3 13:1 12:4', '11:2 10:2 9:2 7:2', '8:6 r:2']),
    'rival':    dict(key='F', mode='major', bpm=156, lead='saw', second='trumpet', perc='drive', walk='octave', guitar='power',
        F=['8:1 5:1 8:1 9:1 10:2 8:2', '12:3 10:1 12:4'],
        A=['5:2 8:3 9:1 10:2', '9:3 8:1 5:4', '6:2 8:3 9:1 10:2', '9:6 r:2', '5:2 8:3 9:1 12:2', '11:3 10:1 8:4', '6:2 9:3 8:1 7:2', '8:6 r:2']),
    # you have driven off TEAM LICHT: their hymn, but now in your key
    'licht':    dict(key='G', mode='major', bpm=138, lead='trumpet', second='choir', perc='dance', walk='octave', guitar='power',
        F=['1:1 5:1 4:1 5:1 8:4', '10:2 9:2 8:4'],
        A=['1:3 5:1 4:2 5:2', '8:4 6:4', '4:3 6:1 5:2 4:2', '3:4 2:4', '1:3 5:1 4:2 5:2', '10:4 9:4', '8:3 7:1 6:2 7:2', '8:6 r:2']),
    'eternity': dict(key='C', mode='mixolydian', bpm=136, lead='saw', second='brass', perc='electro', walk='sync', guitar='power',
        F=['8:2 7:2 8:1 5:3', '10:2 9:2 8:4'],
        A=['8:2 7:2 8:1 5:3', '6:2 5:2 6:1 3:3', '4:2 3:2 4:1 6:3', '5:6 r:2', '8:2 7:2 8:1 10:3', '9:2 8:2 9:1 6:3', '4:2 6:2 7:2 9:2', '8:6 r:2']),
    'raid':     dict(key='A', mode='major', bpm=152, lead='brass', second='choir', perc='punk', walk='classic', guitar='power',
        F=['5:0.5 6:0.5 7:0.5 8:0.5 9:2 10:2 12:2', '13:2 12:2 12:4'],
        A=['5:3 8:3 10:2', '9:3 8:1 9:4', '6:3 9:3 11:2', '10:3 9:1 10:4', '12:3 10:3 8:2', '11:3 10:1 9:4', '6:2 8:2 9:2 7:2', '8:6 r:2']),
    'totem':    dict(key='F', mode='mixolydian', bpm=132, lead='shaku', second='horn', perc='tribal', walk='gallop', guitar='nylon',
        F=['1:1 3:1 5:1 7:1 8:4', '10:2 9:2 8:4'],
        A=['8:3 7:1 5:4', '6:3 5:1 3:4', '4:3 5:1 7:2 5:2', '5:6 r:2', '8:3 9:1 10:4', '9:3 8:1 7:4', '6:2 5:2 4:2 7:2', '8:6 r:2']),
    'champion': dict(key='D', mode='major', bpm=128, lead='brass', second='strings', perc='march', walk='classic', guitar='power',
        F=['5:1 5:0.5 5:0.5 8:2 10:2 12:2', '15:4 12:4'],
        A=['5:3 8:1 9:2 10:2', '12:4 10:4', '11:3 10:1 9:2 6:2', '9:6 5:2', '10:3 9:1 8:2 10:2', '13:4 12:4', '11:2 10:2 9:2 7:2', '8:6 r:2']),
}

# ------------------------------------------------------------------ fanfares: tune, harmony (degree of the major key, 'm' minor) for each step of the tune
FANFARES = {
    'level_up':        dict(key='F', bpm=168, lead='trumpet', T=['5:0.5 5:0.5 5:0.5 r:0.5 8:1 10:3'], H=[(0, 5), (3, 1)]),
    'obtain_item':     dict(key='G', bpm=150, lead='glock', T=['1:0.5 3:0.5 5:1 8:0.5 7:0.5 8:1 10:3 r:1'], H=[(0, 1), (2, 4), (3, 5), (4, 1)]),
    'obtain_tmhm':     dict(key='A', bpm=144, lead='saw', T=['5:0.5 5:0.5 8:1 9:1 10:1 9:0.5 10:0.5 11:1 12:4'], H=[(0, 1), (2, 5), (3, 6), (4, 4), (6, 1)]),
    'obtain_badge':    dict(key='E', bpm=138, lead='brass', T=['5:1 5:0.5 5:0.5 8:2 9:1 10:1 9:1 8:1', '11:2 10:1 9:1 12:6'], H=[(0, 1), (4, 5), (6, 6), (8, 4), (10, 5), (12, 1)]),
    'obtain_berry':    dict(key='D', bpm=170, lead='xylo', T=['8:0.5 r:0.5 5:0.5 6:0.5 8:1 9:1 8:3 r:1'], H=[(0, 1), (2, 4), (3, 5), (4, 1)]),
    'heal':            dict(key='Bb', bpm=126, lead='glock', T=['8:0.5 7:0.5 8:0.5 10:0.5 9:1 8:1 12:3 r:1'], H=[(0, 4), (2, 5), (4, 1)]),
    'evolved':         dict(key='C', bpm=140, lead='brass', T=['5:0.5 6:0.5 7:0.5 8:0.5 9:1 10:1 11:1 10:1 9:1 11:1', '10:1 9:1 12:6'], H=[(0, 1), (2, 5), (3, 6), (4, 4), (6, 2), (8, 5), (10, 1)]),
    'rg_obtain_key_item': dict(key='F', bpm=132, lead='trumpet', T=['8:0.5 8:0.5 9:0.5 10:1.5 9:1 8:1 12:3'], H=[(0, 4), (3, 5), (5, 1)]),
    'move_deleted':    dict(key='C', bpm=120, lead='epiano', minor=True, T=['8:1 7:1 6:1 5:1 3:1 2:1 1:2'], H=[(0, 1), (2, 4), (4, 5), (6, 1)]),
    'register_match_call': dict(key='A', bpm=156, lead='sq25', T=['12:0.5 10:0.5 12:0.5 10:0.5 9:1 12:1 10:2'], H=[(0, 1), (2, 5), (4, 1)]),
    'obtain_b_points': dict(key='Eb', bpm=140, lead='trumpet', T=['1:1 5:0.5 5:0.5 8:1 7:1 6:1 8:1 9:1 10:1', '9:1 7:1 8:4'], H=[(0, 1), (4, 4), (6, 5), (10, 1)]),
    'obtain_symbol':   dict(key='G', bpm=134, lead='brass', T=['5:1 8:1 9:1 10:1 12:2 11:1 10:1', '9:2 11:1 9:1 10:4'], H=[(0, 1), (4, 6), (6, 4), (8, 5), (12, 1)]),
}
