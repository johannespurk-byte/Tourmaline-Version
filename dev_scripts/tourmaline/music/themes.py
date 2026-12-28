"""Tourmaline: the tunes of the battle and encounter themes, all composed for this game. How to write one: arranger.py.
   GUESTS at the end keep their short motifs from battle_themes_v4.py; the new arranger makes new pieces of them."""

NORMAL = dict(intro='fall', drums='drive', bass_a='classic', riff_a='chug', bass_b='octave')
VILLAIN = dict(intro='alarm', drums='rush', bass_a='sync', riff_a='sync', bass_b='drive', arp='pedal')
RIVAL = dict(intro='groove', drums='drive', bass_a='drive', riff_a='tresillo', bass_b='octave', lead_b='saw')
EPIC = dict(intro='dark', drums='gallop', bass_a='gallop', riff_a='gallop', bass_b='pulse', lead='brass', second='strings')

THEMES = {
    # ================================================================ every day
    # trainers: always forward, with a hook that everybody can whistle
    'trainer': dict(NORMAL, key='A', mode='aeolian', bpm=184, lead='trumpet',
        A=['5:3 8:3 7:2', '8:1 7:1 5:4 3:1 4:1', '5:3 4:1 3:2 1:2', '2:3 3:1 4:4',
           '5:3 8:3 9:2', '10:1 9:1 8:4 7:1 8:1', '9:3 8:1 7:2 5:2', '#7:3 8:1 9:4'],
        B=['10:6 9:1 8:1', '7:4 5:4', '8:6 7:1 6:1', '5:8', '6:3 7:1 8:2 10:2', '9:3 8:1 7:4', '8:2 9:2 10:2 12:2', '11:4 #7:4'],
        C=['1:1 1:1 r:1 3:1 r:1 4:1 5:2', '7:1 5:1 r:1 4:1 3:2 1:2', '1:1 1:1 r:1 3:1 r:1 4:1 5:2', '8:2 7:2 5:4']),
    # wild POKéMON: short breaths, quick answers
    'wild': dict(NORMAL, key='D', mode='aeolian', bpm=190, lead='brass', lead_b='flute', drums='rush', bass_a='run', riff_a='off', intro='fall',
        A=['1:2 5:2 4:1 3:1 5:2', '-:2 6:1 5:1 4:1 3:1 2:2', '1:2 4:2 3:1 2:1 4:2', '-:2 5:1 4:1 3:1 2:1 #0:2',
           '1:2 5:2 4:1 3:1 8:2', '-:2 9:1 8:1 7:1 6:1 5:2', '6:2 4:2 5:1 6:1 8:2', '#7:4 5:2 r:2'],
        B=['8:4 10:3 9:1', '8:2 7:2 5:4', '6:4 8:3 7:1', '5:6 r:2', '4:2 5:2 6:2 8:2', '7:3 6:1 5:4', '6:2 7:2 8:2 9:2', '#7:6 r:2']),
    # ace trainers: a duel, gallop and high notes
    'ace': dict(NORMAL, key='C#', mode='aeolian', bpm=188, lead='saw', intro='rise', drums='gallop', bass_a='gallop', riff_a='gallop',
        A=['8:2 7:1 8:1 5:4', '6:2 5:1 6:1 3:4', '4:1 5:1 6:2 8:2 7:2', '5:6 3:1 4:1',
           '5:2 4:1 5:1 8:4', '10:2 9:1 8:1 7:4', '6:1 7:1 8:2 9:2 10:2', '9:4 #7:4'],
        B=['12:4 10:4', '11:3 10:1 9:4', '10:4 8:4', '9:3 8:1 7:4', '8:3 9:1 10:4', '11:3 10:1 9:2 8:2', '10:2 9:2 8:2 6:2', '#7:8']),
    # gym leaders: a stadium, brass and a tune that climbs
    'gym_leader': dict(NORMAL, key='E', mode='aeolian', bpm=182, lead='brass', lead_b='strings', intro='fanfare', bass_a='classic', b_shift=0,
        A=['1:3 5:3 8:2', '7:3 8:1 9:2 7:2', '8:3 6:3 5:2', '6:3 5:1 4:4', '1:3 5:3 8:2', '9:3 10:1 11:2 9:2', '10:3 9:1 8:2 6:2', '7:2 8:2 9:2 #7:2'],
        B=['12:6 10:2', '11:3 10:1 9:4', '10:6 8:2', '9:3 8:1 7:4', '8:3 9:1 10:2 12:2', '13:4 12:4', '11:2 10:2 9:2 8:2', '9:4 #7:4'],
        C=['8:1 8:1 5:1 8:1 9:1 8:1 5:2', '8:1 8:1 5:1 8:1 10:1 9:1 7:2', '8:1 8:1 5:1 8:1 9:1 10:1 12:2', '11:2 10:2 9:4']),
    # the Elite Four: an organ storm
    'elite_four': dict(EPIC, key='G#', mode='harmonic', bpm=192, lead='church', lead_b='strings', intro='dark', drums='metal', riff_a='chug',
        A=['8:2 7:1 8:1 9:2 8:2', '5:4 6:2 5:2', '4:2 3:1 4:1 5:2 4:2', '3:4 2:4', '8:2 7:1 8:1 10:2 9:2', '8:4 6:2 8:2', '7:2 6:1 5:1 4:2 2:2', '5:4 7:4'],
        B=['10:6 9:1 8:1', '9:4 7:4', '8:6 7:1 6:1', '7:4 5:4', '6:3 8:1 10:2 9:2', '8:3 9:1 10:4', '11:3 10:1 9:2 8:2', '7:8']),
    # the Champion: a hero, nothing is dark any more
    'champion': dict(EPIC, key='D', mode='mixolydian', bpm=190, lead='brass', lead_b='strings', intro='fanfare', drums='drive', bass_a='classic', riff_a='tresillo', c_shift=3,
        A=['5:3 8:3 9:2', '10:4 9:2 8:2', '7:3 9:3 8:2', '5:6 r:2', '6:3 8:3 10:2', '12:4 11:2 10:2', '9:3 10:1 11:2 9:2', '8:4 5:4'],
        B=['10:4 12:4', '13:3 12:1 10:4', '11:4 9:4', '10:3 9:1 8:4', '6:2 8:2 10:2 13:2', '12:4 10:4', '11:2 10:2 9:2 11:2', '9:8'],
        C=['8:1 r:1 8:1 r:1 9:1 8:1 5:2', '8:1 r:1 8:1 r:1 10:1 9:1 7:2', '8:1 r:1 8:1 r:1 9:1 10:1 12:2', '11:2 9:2 8:4']),
    # legends: slow giants, the ground shakes
    'legendary': dict(EPIC, key='Eb', mode='phrygian', bpm=168, lead='brass', lead_b='choir', drums='tribal', drums_b2='gallop', riff_a='sync', bass_a='gallop',
        A=['1:6 2:2', '3:4 2:2 1:2', '5:6 6:2', '5:4 4:2 2:2', '8:6 9:2', '10:4 9:2 8:2', '6:3 5:1 4:2 6:2', '5:4 2:4'],
        B=['8:4 7:2 8:2', '10:8', '9:4 8:2 7:2', '8:8', '6:4 7:2 8:2', '10:4 11:4', '9:3 8:1 7:2 6:2', '5:8']),
    # myths: bells and a dance that nobody knows
    'mythical': dict(NORMAL, key='F#', mode='harmonic', bpm=176, bar=12, lead='flute', second='harp', lead_b='voice', guitar='epiano', intro='dark', pulse=False,
        A=['1:3 5:3 8:4 7:1 6:1', '5:6 4:3 3:3', '4:3 6:3 8:4 7:1 8:1', '9:6 7:6', '8:3 10:3 12:4 11:1 10:1', '9:6 8:3 7:3', '6:3 7:3 8:3 9:3', '7:9 r:3'],
        B=['10:9 9:3', '8:6 6:6', '9:9 8:3', '7:6 5:6', '8:9 9:3', '10:6 12:6', '11:3 10:3 9:3 8:3', '7:12']),
    'eternatus': dict(EPIC, key='Bb', mode='phrygian', bpm=196, lead='saw', lead_b='church', intro='alarm', drums='metal', bass_a='pulse', riff_a='chug',
        A=['1:1 1:1 2:1 1:1 r:1 5:1 4:2', '1:1 1:1 2:1 1:1 r:1 6:1 5:2', '1:1 1:1 2:1 1:1 r:1 8:1 6:2', '5:2 4:2 2:4', '8:1 8:1 9:1 8:1 r:1 12:1 11:2', '10:2 9:2 8:4', '6:2 8:2 9:2 6:2', '5:4 2:4'],
        B=['12:6 11:2', '10:4 9:4', '8:6 9:2', '6:8', '10:6 9:2', '8:4 6:4', '9:3 8:1 6:2 5:2', '2:8']),
    'heroes': dict(EPIC, key='C', mode='major', bpm=184, lead='trumpet', lead_b='strings', intro='fanfare', drums='march', drums_b='half', bass_a='classic', riff_a='sync', c_shift=3,
        A=['5:3 5:1 8:4', '9:3 8:1 10:4', '6:3 6:1 9:2 8:2', '7:4 5:4', '5:3 5:1 10:4', '12:3 10:1 13:4', '12:3 11:1 10:2 9:2', '8:4 7:4'],
        B=['10:6 9:1 10:1', '12:4 8:4', '9:6 8:1 9:1', '10:8', '6:3 8:1 10:4', '9:3 8:1 5:4', '6:2 8:2 9:2 11:2', '9:8']),
    'frontier_brain': dict(RIVAL, key='F', mode='dorian', bpm=190, lead='trumpet', guitar='piano', guitar_vol=104, lead_b='saw', drums='funk', bass_a='funk', riff_a='tresillo',
        A=['5:1 8:1 r:1 7:3 5:2', '6:1 5:1 r:1 4:3 3:2', '4:1 6:1 r:1 5:3 4:2', '5:6 r:2', '5:1 8:1 r:1 9:3 8:2', '10:1 9:1 r:1 8:3 7:2', '6:1 8:1 r:1 9:3 6:2', '5:4 7:4'],
        B=['10:4 9:2 8:2', '7:3 8:1 5:4', '9:4 8:2 7:2', '6:8', '8:4 7:2 6:2', '5:3 6:1 8:4', '9:2 8:2 7:2 6:2', '7:8']),
    # shiny: everything glitters
    'shiny': dict(NORMAL, key='B', mode='major', bpm=192, lead='sq25', second='glock', lead_b='flute', guitar='epiano', chip='sq12', intro='rise', drums='dnb', bass_a='octave', riff_a='stabs', c_shift=3,
        A=['5:1 8:1 10:2 9:1 8:1 9:2', '-:2 8:1 6:1 5:4', '6:1 8:1 11:2 10:1 9:1 10:2', '-:2 9:1 8:1 9:4', '5:1 8:1 10:2 12:1 10:1 9:2', '-:2 10:1 9:1 8:4', '6:2 8:2 9:2 11:2', '10:2 9:2 7:2 r:2'],
        B=['12:4 10:4', '9:3 10:1 8:4', '11:4 9:4', '10:8', '13:4 12:4', '10:3 9:1 8:4', '9:2 10:2 11:2 13:2', '12:4 9:4']),
    'double': dict(NORMAL, key='G', mode='dorian', bpm=182, lead='trumpet', second='brass', lead_b='saw', intro='rise', drums='funk', bass_a='classic', riff_a='tresillo',
        A=['1:2 3:1 5:3 4:2', '3:2 4:1 5:3 7:2', '8:2 7:1 5:3 4:2', '5:4 r:2 5:1 7:1', '8:2 9:1 10:3 8:2', '9:2 8:1 7:3 5:2', '6:2 5:1 4:3 6:2', '5:4 #7:4'],
        B=['8:3 5:3 8:2', '10:4 9:4', '7:3 5:3 7:2', '9:4 8:4', '6:3 4:3 6:2', '8:4 7:4', '9:3 10:3 9:2', '#7:8']),

    # ================================================================ the rivals
    # a rival in general
    'rival': dict(RIVAL, key='B', mode='aeolian', bpm=186, lead='trumpet',
        A=['8:1 8:1 5:2 8:1 9:1 10:2', '-:2 9:2 8:2 7:2', '6:1 6:1 5:2 6:1 7:1 8:2', '-:2 7:2 5:4', '8:1 8:1 5:2 8:1 9:1 10:2', '-:2 11:2 10:2 9:2', '8:1 9:1 10:2 9:1 8:1 6:2', '#7:4 9:4'],
        B=['12:4 10:3 9:1', '8:4 5:4', '10:4 8:3 7:1', '6:4 5:4', '4:2 6:2 8:2 10:2', '9:4 7:4', '8:2 9:2 10:2 11:2', '9:8']),
    # CORVIN: proud and exact, every note is planned. Sharp accents, a piano that counts
    'corvin': dict(RIVAL, key='C', mode='harmonic', bpm=188, lead='brass', lead_b='strings', guitar='power', arp='pedal', intro='groove', drums='gallop', bass_a='run', riff_a='gallop',
        A=['1:1 r:1 1:1 2:1 3:2 5:2', '4:1 r:1 4:1 3:1 2:4', '1:1 r:1 1:1 2:1 3:2 8:2', '7:2 6:1 7:1 5:4', '8:1 r:1 8:1 9:1 10:2 8:2', '9:1 r:1 9:1 8:1 7:4', '6:1 r:1 6:1 5:1 4:2 6:2', '5:2 7:2 9:4'],
        B=['10:3 9:3 8:2', '7:3 8:1 5:4', '8:3 7:3 6:2', '5:3 6:1 3:4', '4:3 5:1 6:2 8:2', '10:3 9:1 8:4', '9:2 8:2 7:2 6:2', '7:4 5:4'],
        C=['1:0.5 2:0.5 3:0.5 5:0.5 8:2 7:1 5:1 3:2', '1:0.5 2:0.5 3:0.5 5:0.5 6:2 5:1 4:1 2:2', '1:0.5 2:0.5 3:0.5 5:0.5 8:2 9:1 8:1 10:2', '9:2 7:2 5:4']),
    # LINNEA: bright and brave, a tune with open arms
    'linnea': dict(RIVAL, key='F', mode='major', bpm=180, lead='flute', second='trumpet', lead_b='saw', chip='sq25', intro='rise', drums='punk', bass_a='octave', riff_a='chug', c_shift=2, enc_lead='flute',
        A=['5:2 8:3 9:1 10:2', '9:3 8:1 5:4', '6:2 8:3 9:1 10:2', '9:6 r:2', '5:2 8:3 9:1 12:2', '11:3 10:1 8:4', '6:2 10:3 9:1 8:2', '7:3 8:1 9:4'],
        B=['12:3 10:3 8:2', '11:3 10:1 9:4', '10:3 8:3 6:2', '9:3 8:1 5:4', '6:3 7:1 8:2 9:2', '10:4 13:4', '12:3 11:1 10:2 9:2', '8:4 7:4'],
        C=['5:1 5:1 8:1 5:1 9:1 8:1 5:2', '6:1 6:1 8:1 6:1 10:1 9:1 8:2', '5:1 5:1 8:1 5:1 9:1 10:1 12:2', '11:2 9:2 7:4']),

    # ================================================================ TEAM LICHT: a hymn that has become too bright. All three share the call 1 5 4 5 8
    'licht': dict(VILLAIN, key='D', mode='harmonic', bpm=178, lead='brass', lead_b='choir', second='strings', drums='dance', bass_a='pump', riff_a='tresillo', enc_drums='dance',
        A=['1:3 5:1 4:2 5:2', '8:4 7:2 5:2', '6:3 5:1 4:2 3:2', '2:6 r:2', '1:3 5:1 4:2 5:2', '9:4 8:2 7:2', '8:3 7:1 6:2 4:2', '5:4 7:4'],
        B=['8:4 5:4', '10:4 9:4', '8:4 6:4', '7:8', '10:4 8:4', '12:4 11:4', '10:2 9:2 8:2 6:2', '7:8']),
    'licht_admin': dict(VILLAIN, key='E', mode='harmonic', bpm=188, lead='trumpet', lead_b='church', drums='rush', bass_a='gallop', riff_a='gallop',
        A=['1:1 5:1 4:1 5:1 8:4', '7:1 8:1 7:1 5:1 6:4', '4:1 6:1 5:1 4:1 3:2 2:2', '5:4 7:2 r:2', '8:1 12:1 11:1 12:1 10:4', '9:1 10:1 9:1 8:1 7:4', '6:1 8:1 9:1 8:1 6:2 5:2', '7:2 8:2 9:4'],
        B=['12:3 11:1 10:4', '9:3 8:1 7:4', '10:3 9:1 8:4', '6:3 7:1 5:4', '4:2 6:2 8:2 11:2', '10:4 8:4', '9:3 10:1 9:2 8:2', '7:8'],
        C=['8:1 r:1 8:0.5 9:0.5 8:1 5:2 8:2', '6:1 r:1 6:0.5 7:0.5 6:1 4:2 6:2', '5:1 r:1 5:0.5 6:0.5 5:1 3:2 5:2', '7:2 8:2 9:4']),
    'licht_boss': dict(EPIC, key='F#', mode='harmonic', bpm=184, lead='church', lead_b='choir', second='brass', drums='metal', bass_a='pulse', riff_a='sync', intro='dark',
        A=['1:3 5:3 4:2', '5:2 8:6', '7:3 6:3 5:2', '4:2 2:6', '8:3 12:3 11:2', '12:2 10:6', '9:3 8:3 6:2', '7:4 5:4'],
        B=['8:8', '10:4 9:2 8:2', '7:8', '9:4 8:2 7:2', '6:6 7:2', '8:4 11:4', '10:3 9:1 8:2 6:2', '7:8'],
        C=['1:0.5 5:0.5 4:0.5 5:0.5 8:2 7:2 5:2', '1:0.5 5:0.5 4:0.5 5:0.5 9:2 8:2 6:2', '1:0.5 5:0.5 4:0.5 5:0.5 10:2 9:2 8:2', '7:4 9:4']),

    # ================================================================ TEAM ETERNITY: clockwork that cannot stop. All three share 8 7 b8 5 over ticking sixteenths
    'eternity': dict(VILLAIN, key='G', mode='phrygian', bpm=174, lead='saw', lead_b='strings', guitar='power', drums='dnb', bass_a='drive', riff_a='eighth', arp='pedal',
        A=['8:2 7:2 8:1 5:3', '6:2 5:2 6:1 3:3', '4:2 3:2 4:1 2:3', '1:4 5:4', '8:2 7:2 8:1 10:3', '9:2 8:2 9:1 7:3', '6:2 7:2 8:1 6:3', '5:4 2:4'],
        B=['5:4 8:4', '7:3 8:1 9:4', '8:4 6:4', '5:8', '6:4 8:4', '10:3 9:1 8:4', '9:2 8:2 7:2 6:2', '5:4 2:4']),
    'eternity_admin': dict(VILLAIN, key='A', mode='phrygian', bpm=186, lead='brass', lead_b='saw', drums='gallop', bass_a='run', riff_a='gallop',
        A=['8:1 7:1 8:1 5:1 r:1 6:1 5:2', '4:1 3:1 4:1 2:1 r:1 3:1 1:2', '8:1 7:1 8:1 5:1 r:1 9:1 8:2', '10:2 9:2 7:4', '8:1 7:1 8:1 10:1 r:1 9:1 8:2', '6:1 5:1 6:1 8:1 r:1 7:1 6:2', '5:2 6:2 8:2 9:2', '7:4 2:4'],
        B=['12:4 10:2 9:2', '8:6 7:1 8:1', '9:4 8:2 6:2', '5:8', '10:4 9:2 8:2', '6:3 7:1 8:4', '9:2 10:2 9:2 8:2', '7:4 5:4']),
    'eternity_boss': dict(EPIC, key='C#', mode='phrygian', bpm=190, lead='choir', second='church', lead_b='brass', drums='metal', bass_a='pulse', riff_a='chug', intro='alarm',
        A=['8:3 7:1 8:4', '5:3 6:1 5:4', '4:3 3:1 2:4', '1:4 2:2 5:2', '8:3 7:1 10:4', '9:3 8:1 6:4', '5:2 6:2 8:2 9:2', '7:4 2:4'],
        B=['12:6 13:2', '12:4 10:4', '9:6 10:2', '8:8', '6:4 8:4', '9:3 8:1 6:4', '10:2 9:2 8:2 6:2', '5:4 2:4'],
        C=['1:0.5 2:0.5 1:0.5 5:0.5 1:0.5 6:0.5 5:1 2:2 1:2', '1:0.5 2:0.5 1:0.5 5:0.5 1:0.5 8:0.5 6:1 5:2 4:2', '1:0.5 2:0.5 1:0.5 5:0.5 1:0.5 9:0.5 8:1 6:2 5:2', '4:2 2:2 1:4']),

    # ================================================================ raids: a team against one giant
    'raid': dict(EPIC, key='D', mode='aeolian', bpm=188, lead='brass', intro='alarm', drums='rush', bass_a='classic', riff_a='tresillo',
        A=['1:3 2:3 3:2', '5:3 4:1 3:2 2:2', '1:3 2:3 3:2', '4:3 5:1 7:4', '8:3 7:3 5:2', '6:3 5:1 4:2 3:2', '4:3 5:3 6:2', '5:4 #7:4'],
        B=['8:6 9:1 10:1', '9:4 5:4', '8:6 7:1 8:1', '6:4 5:4', '10:6 9:1 8:1', '7:3 8:1 9:4', '10:3 9:1 8:2 6:2', '#7:8']),
    'raid_mega': dict(EPIC, key='E', mode='phrygian', bpm=196, lead='saw', lead_b='brass', intro='alarm', drums='metal', bass_a='gallop', riff_a='gallop',
        A=['1:1 1:1 5:2 4:1 3:1 2:2', '1:1 1:1 6:2 5:1 4:1 2:2', '1:1 1:1 8:2 7:1 6:1 5:2', '4:2 3:2 2:4', '8:1 8:1 12:2 11:1 10:1 9:2', '8:1 8:1 10:2 9:1 8:1 7:2', '6:2 8:2 9:2 6:2', '5:4 2:4'],
        B=['8:4 9:2 10:2', '12:4 9:4', '10:4 8:2 6:2', '9:8', '6:4 8:2 10:2', '9:4 7:4', '8:2 6:2 5:2 6:2', '5:4 2:4']),
    'raid_tera': dict(EPIC, key='F#', mode='lydian', bpm=186, lead='glock', second='saw', lead_b='voice', intro='rise', drums='dance', bass_a='octave', riff_a='stabs', c_shift=3,
        A=['5:1 8:1 9:1 12:3 11:2', '10:1 9:1 8:1 9:3 5:2', '6:1 8:1 9:1 13:3 12:2', '11:2 10:2 9:4', '5:1 8:1 9:1 12:3 13:2', '12:1 11:1 10:1 9:3 8:2', '7:1 9:1 10:1 11:3 9:2', '10:2 9:2 7:4'],
        B=['12:6 11:2', '10:4 8:4', '9:6 8:2', '7:4 5:4', '6:6 8:2', '10:4 13:4', '12:2 11:2 10:2 9:2', '7:8']),
    'raid_dynamax': dict(EPIC, key='A', mode='mixolydian', bpm=178, lead='brass', intro='fanfare', drums='punk', bass_a='classic', riff_a='sync', c_shift=3,
        A=['1:2 5:2 8:4', '7:2 6:1 7:1 5:4', '4:2 6:2 8:3 9:1', '7:6 r:2', '8:2 9:2 10:4', '9:2 8:1 9:1 7:4', '6:2 8:2 11:3 10:1', '9:4 7:4'],
        B=['12:4 10:4', '11:3 10:1 9:4', '8:4 6:4', '7:3 8:1 5:4', '6:3 7:1 8:4', '10:3 9:1 8:4', '9:2 10:2 11:2 9:2', '7:8']),
    'raid_primal': dict(EPIC, key='C', mode='phrygian', bpm=170, lead='tuba', second='horn', lead_b='choir', drums='tribal', drums_b2='metal', bass_a='pulse', riff_a='sync', base=50, intro='dark',
        A=['1:4 2:4', '1:3 5:1 4:4', '1:4 6:4', '5:3 4:1 2:4', '8:4 9:4', '8:3 12:1 11:4', '10:2 9:2 8:2 6:2', '5:4 2:4'],
        B=['8:8', '9:4 8:4', '10:8', '9:4 6:4', '8:8', '12:4 11:4', '10:3 9:1 8:2 6:2', '5:8']),
    'raid_final': dict(EPIC, key='B', mode='harmonic', bpm=200, lead='brass', second='choir', lead_b='church', drums='metal', bass_a='gallop', riff_a='gallop', intro='fanfare',
        A=['8:2 9:1 10:3 9:2', '8:2 7:1 5:5', '6:2 7:1 8:3 9:2', '7:2 8:1 9:5', '8:2 9:1 10:3 12:2', '11:2 10:1 8:5', '9:2 10:1 11:3 9:2', '8:2 7:2 9:4'],
        B=['12:8', '11:3 10:1 9:4', '10:8', '9:3 8:1 7:4', '8:4 10:4', '13:4 12:4', '11:3 10:1 9:2 8:2', '7:4 9:4'],
        C=['8:0.5 7:0.5 8:0.5 9:0.5 10:2 8:2 5:2', '6:0.5 5:0.5 6:0.5 7:0.5 8:2 6:2 4:2', '5:0.5 4:0.5 5:0.5 7:0.5 8:2 9:2 10:2', '9:2 8:2 7:4']),

    # ================================================================ totems: drums, wood and something very old
    'totem': dict(EPIC, key='F', mode='dorian', bpm=172, lead='shaku', second='horn', answer='koto', lead_b='brass', drums='tribal', drums_b='tribal', drums_b2='gallop', bass_a='gallop', riff_a='sync', timp='X..x..X...x.X...',
        A=['1:3 3:1 4:4', '5:2 7:2 5:4', '4:3 3:1 1:4', '2:2 3:2 1:4', '5:3 7:1 8:4', '9:2 10:2 8:4', '7:3 5:1 4:2 3:2', '4:4 2:4'],
        B=['8:3 10:3 9:2', '8:4 7:4', '5:3 8:3 7:2', '5:8', '6:3 8:3 10:2', '9:4 8:4', '7:2 8:2 7:2 5:2', '4:4 2:4']),
    'totem_wild': dict(EPIC, key='A', mode='dorian', bpm=180, bar=12, lead='shaku', second='brass', answer='xylo', lead_b='horn', drums='tribal', riff_a='sync',
        A=['1:3 3:3 5:4 4:1 3:1', '5:6 1:6', '4:3 5:3 7:4 5:1 4:1', '3:6 2:6', '8:3 7:3 5:4 7:1 8:1', '9:6 7:6', '6:3 5:3 4:3 3:3', '2:6 7:6'],
        B=['10:9 9:3', '8:6 5:6', '9:9 8:3', '7:6 4:6', '8:9 7:3', '6:6 8:6', '9:3 8:3 7:3 5:3', '4:6 2:6']),
    'totem_deep': dict(EPIC, key='C', mode='hungarian', bpm=164, lead='horn', second='choir', answer='gamelan', lead_b='voice', drums='half', drums_b2='tribal', bass_a='pulse', riff_a='sync', intro='dark',
        A=['1:4 3:2 4:2', '5:6 6:1 5:1', '4:4 3:2 2:2', '1:6 r:2', '5:4 7:2 8:2', '9:6 8:1 7:1', '6:4 5:2 4:2', '5:4 7:4'],
        B=['8:8', '10:4 9:4', '8:6 7:2', '5:8', '6:8', '8:4 7:4', '9:4 8:2 6:2', '7:8']),
    'totem_storm': dict(EPIC, key='G', mode='aeolian', bpm=194, lead='brass', answer='koto', lead_b='saw', drums='rush', bass_a='gallop', riff_a='gallop', timp='X..x..X..x..X.x.',
        A=['5:1 5:1 8:2 7:1 5:1 7:2', '5:1 5:1 9:2 8:1 7:1 5:2', '4:1 4:1 8:2 6:1 5:1 4:2', '5:4 7:4', '8:1 8:1 10:2 9:1 8:1 9:2', '7:1 7:1 9:2 8:1 7:1 5:2', '6:1 6:1 8:2 9:1 10:1 11:2', '9:4 #7:4'],
        B=['12:4 11:2 10:2', '9:4 7:4', '10:4 9:2 8:2', '7:4 5:4', '8:4 9:2 10:2', '11:4 13:4', '12:2 10:2 9:2 8:2', '#7:8']),
    'totem_final': dict(EPIC, key='D#', mode='harmonic', bpm=188, lead='brass', second='choir', answer='koto', lead_b='shaku', drums='gallop', drums_c='tribal', bass_a='gallop', riff_a='gallop', intro='fanfare', timp='X..x..X...x.X.x.',
        A=['1:2 3:1 5:1 8:4', '7:2 6:1 5:1 7:4', '6:2 5:1 4:1 6:4', '5:2 4:1 3:1 2:4', '1:2 3:1 5:1 10:4', '9:2 8:1 7:1 9:4', '8:2 7:1 6:1 8:2 9:2', '7:4 9:4'],
        B=['10:6 9:1 8:1', '7:4 9:4', '8:6 7:1 6:1', '5:4 7:4', '6:6 7:1 8:1', '9:4 11:4', '10:2 9:2 8:2 6:2', '7:8']),
}

# what is different when somebody only spots you: a slower, more curious version of the tune
ENCOUNTERS = {
    'corvin': dict(bpm=150, enc_lead='trumpet', enc_drums='funk', enc_bass='sync'),
    'linnea': dict(bpm=146, enc_drums='soft', enc_bass='octave', guitar='epiano', guitar_vol=90),
    'licht': dict(bpm=140, enc_drums='dance', enc_bass='pump', enc_lead='brass'),
    'eternity': dict(bpm=136, enc_drums='half', enc_bass='pulse', enc_lead='saw'),
}

# ------------------------------------------------------------------ the guests from other regions
GUEST_STYLE = {
    'wally': NORMAL, 'barry': dict(RIVAL, drums='punk'), 'hop': RIVAL, 'gladion': dict(RIVAL, intro='alarm', lead='saw'), 'marnie': dict(RIVAL, drums='funk'),
    'hugh': dict(RIVAL, drums='gallop', riff_a='gallop'), 'n': dict(EPIC, lead='strings', lead_b='voice'),
    'aqua': VILLAIN, 'aqua_admin': dict(VILLAIN, drums='gallop'), 'aqua_boss': EPIC, 'magma': dict(VILLAIN, drums='drive'), 'magma_admin': dict(VILLAIN, drums='metal', riff_a='gallop'),
    'magma_boss': dict(EPIC, drums='metal'), 'rocket': dict(VILLAIN, lead='brass', drums='funk', bass_a='funk'), 'rocket_admin': VILLAIN, 'rocket_boss': dict(EPIC, intro='alarm'),
    'galactic': dict(VILLAIN, lead='saw', drums='dance', bass_a='octave'), 'galactic_admin': dict(VILLAIN, lead='saw'), 'galactic_boss': dict(EPIC, lead='saw'),
    'plasma': dict(VILLAIN, drums='march', lead='church', lead_b='strings'), 'plasma_admin': dict(VILLAIN, drums='metal'), 'plasma_boss': dict(EPIC, lead='church'),
    'colress': dict(VILLAIN, lead='saw', drums='dnb', bass_a='run'), 'flare': dict(VILLAIN, lead='saw', drums='dance', bass_a='pump'), 'flare_admin': VILLAIN, 'flare_boss': EPIC,
    'skull': dict(VILLAIN, drums='funk', bass_a='funk', guitar='power'), 'skull_admin': dict(VILLAIN, drums='funk'), 'skull_boss': dict(EPIC, intro='alarm', drums='funk'),
    'yell': dict(VILLAIN, drums='punk', bass_a='drive', riff_a='chug'), 'yell_admin': dict(VILLAIN, drums='punk'), 'yell_boss': dict(EPIC, drums='punk'),
    'aether': dict(VILLAIN, lead='strings', lead_b='voice', drums='dnb'), 'aether_admin': dict(VILLAIN, lead='flute', lead_b='strings'), 'aether_boss': dict(EPIC, lead='choir'),
    'cosmos': dict(VILLAIN, lead='saw', drums='dance', bass_a='octave'), 'cosmos_admin': dict(VILLAIN, lead='saw', drums='rush'), 'cosmos_boss': dict(EPIC, lead='saw'),
    'cynthia': dict(EPIC, guitar='piano', guitar_vol=104, lead='strings', lead_b='brass', intro='rise', riff_a='tresillo'), 'leon': dict(NORMAL, intro='fanfare', lead='brass'),
    'diantha': dict(EPIC, lead='strings', intro='rise'), 'alder': dict(EPIC, drums='tribal'), 'mustard': dict(NORMAL, lead='shaku', answer='koto', lead_b='brass'),
    'zinnia': dict(EPIC, lead='voice', lead_b='brass'), 'lillie': dict(NORMAL, lead='flute', guitar='epiano'),
}


def _move(bar, by):
    out = []
    for tok in bar.split():
        n, d = tok.split(':')
        if n != 'r':
            a = n[0] if n[0] in '#b' else ''
            n = (a if by == 0 else '') + str(int(n.lstrip('#b')) + by)
        out.append('%s:%s' % (n, d))
    return ' '.join(out)


def guests():
    """name -> theme: the motifs of the guests, developed to eight bars each"""
    from battle_themes_v4 import THEMES as OLD, ENCOUNTERS as OLD_ENC
    out, enc = {}, {}
    for name, style in GUEST_STYLE.items():
        o = OLD.get(name) or OLD_ENC[name]
        nb = {'3/4': 6, '12/8': 12, '7/8': 7}.get(o.get('meter'), 8)
        m, b = o['motif'], o['b_motif']
        A = m + [m[0], m[1], _move(m[2], 1), '9:%g 7:%g' % (nb // 2, nb - nb // 2)]
        B = [b[0], b[1], _move(b[0], -1), _move(b[1], -1), _move(b[0], 1), _move(b[1], 1), b[0], '9:%d' % nb]
        t = dict(style, key=o['key'], mode=o['mode'], bpm=min(196, max(172, o['bpm'] + (20 if nb == 8 else 0))), bar=nb, A=A, B=B)
        if nb == 6:
            t['bpm'] = min(210, o['bpm'] + 20)
        if name in OLD:
            out[name] = t
        if name in OLD_ENC:
            enc[name] = dict(t, bpm=min(150, t['bpm'] - 40))
    return out, enc
