"""Tourmaline: victories, fanfares and the evolution. The places: place_themes.py. All composed for this game; notation: arranger.py."""

# ------------------------------------------------------------------ victories: F two bars of triumph, then the form (forms.py) again and again
VICTORY = {
    # a little party in the grass
    'wild':     dict(key='C', mode='major', bpm=152, lead='xylo', lead_b='flute', second='flute', answer='glock', pad='strings', guitar='nylon', guitar_vol=108, drums='samba', bass_a='jump', riff_a='clave', triumph='chip', form=['A dbg', 'B dbg2a'],
        F=['5:0.5 5:0.5 5:1 8:2 7:1 8:1 9:2', '10:3 9:1 10:4'],
        A=['5:1 3:1 5:1 8:1 -:1 7:1 6:2', '6:1 4:1 6:1 9:1 -:1 8:1 7:2', '5:1 6:1 7:1 8:1 10:2 9:2', '8:2 9:2 5:4', '5:1 3:1 5:1 8:1 -:1 10:1 9:2', '9:1 8:1 6:1 11:1 -:1 10:1 9:2', '8:1 9:1 10:1 8:1 7:2 9:2', '8:4 r:4'],
        B=['12:3 10:1 8:4', '11:3 9:1 7:4', '10:2 9:2 8:2 6:2', '9:8']),
    # shake hands, off to the next one: ska
    'trainer':  dict(key='D', mode='mixolydian', bpm=168, lead='trumpet', lead_b='brass', second='brass', answer='organ', pad='organ', guitar='organ', guitar_vol=88, drums='ska', drums_b2='surf', bass_a='walk', riff_a='skank', bass='finger', triumph='brass', form=['A dbga', 'A dbg2', 'B dbg2p'],
        F=['8:1 r:1 8:1 9:1 10:2 8:2', '12:1 11:1 10:1 9:1 8:4'],
        A=['8:1 8:1 r:1 5:1 7:1 6:1 5:2', '6:1 6:1 r:1 4:1 5:4', '8:1 8:1 r:1 5:1 10:1 9:1 8:2', '9:6 r:2'],
        B=['10:3 11:1 12:4', '11:3 10:1 9:4', '8:2 9:2 7:2 6:2', '5:8']),
    # the whole stadium sings
    'gym':      dict(key='E', mode='major', bpm=116, lead='brass', lead_b='choir', second='trumpet', answer='horn', pad='choir', guitar='power', guitar_vol=76, drums='stomp', drums_b2='half', bass_a='stomp', riff_a='stomp', kit=dict(s=39), triumph='brass', form=['A dbgt', 'A dbg2apt', 'B dbgpct'],
        F=['5:1 5:0.5 5:0.5 8:2 5:1 8:1 10:2', '12:2 13:2 12:4'],
        A=['8:2 8:1 9:1 10:2 8:2', '9:2 9:1 10:1 9:4', '8:2 8:1 9:1 10:2 12:2', '13:4 12:4', '12:2 11:2 10:2 9:2', '10:2 9:1 8:1 6:4', '8:2 9:2 10:2 9:2', '8:8'],
        B=['10:8', '12:8', '11:4 10:4', '9:8']),
    # laughing at each other: pop punk
    'rival':    dict(key='F', mode='major', bpm=186, lead='overdrive', lead_b='saw', second='overdrive', answer='trumpet', pad='organ', guitar='power', guitar_vol=84, drums='punk', drums_b2='drive', bass_a='drive', riff_a='eighth', riff_b='long', triumph='drums', form=['A dbgx', 'B dbg2', 'A dbg2ax'],
        F=['8:1 8:1 5:1 8:1 9:1 9:1 10:2', '12:1 12:1 10:2 12:4'],
        A=['5:1 5:1 8:1 5:1 9:1 8:1 5:2', '6:1 6:1 8:1 6:1 5:4', '5:1 5:1 8:1 5:1 10:1 9:1 8:2', '9:4 7:4'],
        B=['10:2 10:2 11:2 10:2', '9:4 8:4', '6:2 8:2 9:2 7:2', '8:8']),
    # you have driven off TEAM LICHT: their hymn, but now everybody claps. A gospel in twelve
    'licht':    dict(key='G', mode='major', bpm=118, bar=12, lead='organ', lead_b='choir', second='choir', answer='trumpet', pad='organ', guitar='piano', guitar_vol=112, drums='swing', bass_a='swing', riff_a='gallop', kit=dict(s=39, h=54), fill='stop', triumph='solo', form=['A dbg', 'B dbg2pa'],
        F=['1:2 5:1 4:2 5:1 8:6', '10:3 9:3 8:6'],
        A=['1:3 5:2 4:1 5:6', '8:3 6:2 5:1 6:6', '5:3 8:2 9:1 10:3 8:3', '9:9 r:3', '10:3 9:2 8:1 6:6', '8:2 9:1 8:2 6:1 5:6', '6:3 5:3 8:3 7:3', '8:9 r:3'],
        B=['12:6 10:3 8:3', '11:3 10:3 9:6', '8:3 9:3 10:3 6:3', '8:12']),
    # the clockwork stands still: an old console takes its ticking and dances
    'eternity': dict(key='C', mode='mixolydian', bpm=132, lead='sq25', lead_b='glock', second='sq12', answer='sqs', pad='epiano', guitar='epiano', guitar_vol=100, drums='house', bass_a='octave', riff_a='off', bass='synth', arp='wide', triumph='chip', form=['A dbgq', 'B dbg2qp'],
        F=['8:2 7:2 8:1 5:3', '10:2 9:2 8:4'],
        A=['8:1 8:1 7:2 8:1 5:3', '6:1 6:1 5:2 6:1 3:3', '4:1 4:1 5:2 7:1 9:3', '8:6 r:2', '8:1 8:1 7:2 8:1 10:3', '9:1 9:1 8:2 9:1 7:3', '6:2 8:2 7:2 9:2', '8:6 r:2'],
        B=['12:2 10:2 8:2 10:2', '11:2 9:2 7:4', '10:2 8:2 6:2 9:2', '8:8']),
    # a giant has fallen: a big band goes wild
    'raid':     dict(key='A', mode='major', bpm=176, lead='brass', lead_b='trumpet', second='trumpet', answer='brass', pad='choir', guitar='brass', guitar_vol=66, drums='latin', drums_b2='samba', bass_a='latin', riff_a='push', bass='slap', kit=dict(h=54), fill='toms', triumph='drums', form=['A dbgt', 'A dbg2at', 'B dbg2pt', '! dbg n=4'],
        F=['5:0.5 6:0.5 7:0.5 8:0.5 9:2 10:2 12:2', '13:2 12:2 12:4'],
        A=['8:1.5 8:1.5 8:1 10:2 9:2', '6:1.5 6:1.5 6:1 9:2 8:2', '8:1.5 8:1.5 8:1 12:2 10:2', '11:2 10:1 9:5'],
        B=['12:4 13:2 12:2', '10:6 9:2', '11:4 10:2 9:2', '8:4 9:4']),
    # the totem bows: flutes around the fire
    'totem':    dict(key='F', mode='dorian', bpm=112, bar=12, lead='shaku', lead_b='horn', second='koto', answer='koto', pad='strings', guitar='nylon', guitar_vol=112, drums='tribal', bass_a='jig', riff_a='jig', kit=dict(s=65, h=63), fill='toms', triumph='solo', form=['A dbg', 'B dbg2a'],
        F=['1:1 3:1 5:1 7:3 8:6', '10:3 9:3 8:6'],
        A=['8:3 7:1 5:2 4:3 5:3', '7:3 5:1 4:2 3:6', '4:3 5:1 7:2 8:3 7:3', '5:9 r:3', '8:3 9:1 10:2 9:3 8:3', '7:3 8:1 7:2 5:6', '4:3 3:3 2:3 4:3', '1:9 r:3'],
        B=['10:6 9:3 8:3', '9:3 7:3 5:6', '8:6 7:3 5:3', '8:12']),
    # the Champion: a great waltz, the whole region is invited
    'champion': dict(key='D', mode='major', bpm=168, bar=6, lead='strings', lead_b='trumpet', second='horn', answer='trumpet', pad='strings', guitar='harp', guitar_vol=100, drums='waltz', bass_a='waltz', riff_a='waltz', arp='up', fill='roll', timp='X...........', triumph='brass', form=['A dbgq', 'B dbg2apt', 'A dbg2apqt'],
        F=['5:1 5:1 5:1 8:1 10:1 12:1', '15:6'],
        A=['5:3 8:1 9:1 10:1', '12:4 10:2', '11:3 10:1 9:1 8:1', '9:6', '10:3 9:1 8:1 6:1', '8:4 10:2', '9:3 8:1 7:1 6:1', '5:6', '5:3 8:1 9:1 10:1', '12:4 15:2', '13:3 12:1 11:1 10:1', '11:6', '10:2 12:2 10:2', '9:2 11:2 9:2', '8:6', '8:4 r:2'],
        B=['13:4 12:2', '11:6', '12:4 10:2', '8:6', '9:2 10:2 11:2', '10:4 8:2', '9:4 6:2', '9:6']),
}

# ------------------------------------------------------------------ fanfares: tune, harmony (degree of the major key, 'm' minor) for each step of the tune
FANFARES = {
    # a skip upwards
    'level_up':        dict(key='D', bpm=176, lead='trumpet', T=['1:0.5 3:0.5 5:0.5 8:0.5 r:0.5 7:0.5 8:3'], H=[(0, 1), (2, 5), (3, 1)]),
    # a small box opens
    'obtain_item':     dict(key='A', bpm=156, lead='xylo', T=['5:0.5 8:0.5 7:0.5 8:0.5 9:1 8:0.5 9:0.5 10:3 r:1'], H=[(0, 1), (2, 4), (3, 5), (4, 1)]),
    # a machine learns to sing
    'obtain_tmhm':     dict(key='C', bpm=148, lead='sqs', T=['8:0.5 8:0.5 5:0.5 8:0.5 10:1 9:0.5 8:0.5 9:1 11:1 10:4'], H=[(0, 1), (2, 6), (3, 4), (4, 5), (6, 1)]),
    # the motif of the game in brass: sol la DO mi re, and higher
    'obtain_badge':    dict(key='D', bpm=132, lead='brass', T=['5:0.5 6:0.5 8:2 10:1 9:1.5 8:0.5 9:1 11:1', '10:1 9:1 11:1 9:1 12:6'], H=[(0, 1), (3, 6), (4, 5), (7, 4), (8, 1), (10, 5), (12, 1)]),
    # shake the tree
    'obtain_berry':    dict(key='G', bpm=178, lead='glock', T=['5:0.5 3:0.5 5:0.5 6:0.5 r:0.5 8:0.5 6:1 8:3 r:1'], H=[(0, 1), (1.5, 4), (3, 5), (4, 1)]),
    # a deep breath, all is well
    'heal':            dict(key='F', bpm=120, lead='epiano', T=['5:0.5 6:0.5 8:1.5 10:0.5 9:1 8:3 r:1'], H=[(0, 1), (1, 4), (3, 5), (4, 1)]),
    # somebody new stands there
    'evolved':         dict(key='E', bpm=146, lead='brass', T=['5:0.5 6:0.5 8:1.5 9:0.5 10:1 11:1 10:1 12:1 11:1', '9:1 11:1 10:6'], H=[(0, 1), (3, 6), (4, 1), (5, 4), (7, 2), (8, 5), (10, 1)]),
    'rg_obtain_key_item': dict(key='Bb', bpm=136, lead='trumpet', T=['5:0.5 5:0.5 8:1 9:0.5 8:0.5 11:1 9:1 10:3'], H=[(0, 1), (2, 4), (4, 5), (5, 1)]),
    'move_deleted':    dict(key='A', bpm=112, lead='bell', minor=True, T=['8:1 5:1 7:1 4:1 5:1 2:1 1:2'], H=[(0, 1), (2, 4), (4, 5), (6, 1)]),
    'register_match_call': dict(key='C', bpm=160, lead='sq25', T=['8:0.5 r:0.5 8:0.5 12:0.5 11:1 9:1 10:2'], H=[(0, 1), (2, 5), (4, 1)]),
    'obtain_b_points': dict(key='F', bpm=144, lead='trumpet', T=['5:1 8:0.5 5:0.5 9:1 8:1 11:1 10:1 8:1 9:1', '7:1 9:1 8:4'], H=[(0, 1), (2, 5), (4, 4), (6, 5), (10, 1)]),
    'obtain_symbol':   dict(key='A', bpm=138, lead='brass', T=['5:0.5 6:0.5 8:1 10:1 12:1 11:1.5 10:0.5 9:1 8:1', '11:2 9:2 12:4'], H=[(0, 1), (3, 6), (4, 4), (6, 5), (8, 2), (10, 5), (12, 1)]),
}
