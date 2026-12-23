"""Tourmaline: the battle and encounter themes for battle_music_v3.py.

Each entry: key and mode, tempo, meter, form, instruments and grooves, chord progressions as scale
degrees ('1', '5M' = major, '4m', '17' = with seventh, 'b2M', '4|5' = two chords in one bar) and the
melody motif in scale degrees ('5:2' = degree 5 for 2 units, units are eighths; 8 = tonic an
octave up, 0 = the step below the tonic, 'b'/'#' alter a note, 'r' is a rest).
All melodies are original.
"""

THEMES = {
    # ================================================================ the old themes, rewritten
    # normal trainers: brassy hard rock in D minor
    'trainer': dict(
        key='D', mode='aeolian', bpm=152, lead='trumpet', comp=('riff', 'power8'), bass=('synth', 'octave8'),
        drums='rock', chip='sq1', counter='horn', prog=['1', '6', '7', '4|5'],
        b_prog=['4', '5', '3', '6', '4', '5', '6', '5M'], b_comp='stabs', lead_b='strings',
        motif=['1:1 5:1 8:2 7:1 8:1 9:2', '10:3 9:1 8:2 5:2', '6:1 7:1 8:1 6:1 5:2 3:2', '4:2 3:1 2:1 #7:4'],
        b_motif=['3:3 4:1 5:2 8:2', '7:3 6:1 5:4'],
        intro_mel=['8:1 8:1 8:1 r:1 7:1 7:1 6:1 6:1', '5:4 #7:4']),
    # ace trainers and veterans: thrash metal in E phrygian
    'ace': dict(
        key='E', mode='phrygian', bpm=168, lead='guitar', comp=('riff', 'gallop'), bass=('synth', 'gallop'),
        drums='metal', b_drums='halftime', counter='strings', form=['A', 'C', 'B', 'A2'], c_comp='power_sync',
        prog=['1', '2', '1', '7'], b_prog=['6', '7', '4', '5M'],
        motif=['8:1 8:1 9:1 8:1 7:2 5:2', '6:1 7:1 6:1 5:1 4:2 2:2', '1:1 2:1 3:1 5:1 4:2 3:1 2:1', '1:6 r:2'],
        b_motif=['5:2 6:2 8:2 9:2', '10:4 9:2 8:2']),
    # wild Pokémon: a GBA chiptune romp in A dorian
    'wild': dict(
        key='A', mode='dorian', bpm=162, lead='sq1', lead_vol=60, comp=('pizz', 'arp8'), bass=('wave', 'octave8'),
        bass_vol=70, drums='dnb', chip='sq2', counter='xylo', prog=['1', '7', '4', '1'], b_prog=['6', '7', '4', '5'],
        motif=['5:1 8:1 5:1 3:1 4:1 5:1 r:2', '6:1 5:1 4:1 3:1 2:2 1:2', '3:1 5:1 7:1 9:1 8:2 7:2', '6:1 4:1 2:1 7:1 5:4'],
        b_motif=['8:2 10:1 9:1 8:2 5:2', '6:2 7:2 5:4']),
    # raid bosses: a giant in C minor, taiko and choir, half time
    'raid': dict(
        key='C', mode='harmonic', bpm=138, lead='horn', lead_b='trumpet', comp=('strings', 'tremolo'),
        bass=('tuba', 'half'), drums='halftime', b_drums='tribal', perc=('taiko', 'taiko'), pad='choir',
        counter='trumpet', form=['A', 'B', 'C', 'A2'], c_comp='pluck', prog=['1', '6', '4', '5'], b_prog=['6', '3', '7', '5'],
        motif=['1:3 2:1 3:2 5:2', '4:3 3:1 2:4', '6:2 5:2 4:2 3:2', '0:6 r:2'],
        b_motif=['8:4 7:2 6:2', '5:6 4:1 3:1']),
    # gym leaders: stadium funk in E flat major
    'gym_leader': dict(
        key='Eb', mode='major', bpm=158, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('slap', 'slap'),
        drums='disco', perc=('clap', 'clap'), counter='strings', b_comp='stabs',
        prog=['1', '5', '6', '4'], b_prog=['2', '5', '3', '6', '4', '5', '1', '5'],
        motif=['5:2 8:1 7:1 8:2 5:2', '6:1 5:1 4:1 3:1 2:4', '3:2 5:1 8:1 10:2 9:1 8:1', '9:4 7:2 5:2'],
        b_motif=['4:1 5:1 6:2 8:2 6:2', '5:3 3:1 2:4']),
    # the Elite Four: a gothic cathedral in C sharp minor, church organ over drum and bass
    'elite_four': dict(
        key='C#', mode='harmonic', bpm=150, lead='church', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('fretless', 'pedal8'), drums='halftime', b_drums='dnb', pad='choir', counter='horn', extra='bell',
        prog=['1', '4', '7', '1', '6', '2', '5', '5'], b_prog=['6', '3', '4', '5'],
        motif=['5:2 4:1 3:1 2:2 1:2', '0:2 1:1 2:1 3:4', '8:3 7:1 6:2 5:2', '4:2 3:2 2:2 0:2'],
        b_motif=['1:2 3:2 5:2 8:2', '7:4 5:4']),
    # the Champion: symphonic rock in G lydian
    'champion': dict(
        key='G', mode='lydian', bpm=170, lead='strings', lead_vol=104, lead_b='trumpet', comp=('riff', 'power_sync'),
        bass=('synth', 'octave8'), drums='rock', b_drums='blast', counter='trumpet', pad='choir', chip='sq1',
        form=['A', 'B', 'C', 'A2'], c_comp='arp16', prog=['1', '2', '6', '5'], b_prog=['6', '3', '2', '5', '6', '3', '2M', '2'],
        motif=['1:1 2:1 3:2 4:1 5:1 8:2', '7:3 5:1 6:4', '5:2 8:2 10:2 12:2', '11:6 r:2'],
        b_motif=['10:3 9:1 8:2 6:2', '9:6 r:2']),
    # the rival: punk rock in D mixolydian
    'rival': dict(
        key='D', mode='mixolydian', bpm=178, lead='overdrive', comp=('riff', 'power8'), bass=('synth', 'octave8'),
        drums='punk', b_drums='rock', chip='sq1', counter='organ', prog=['1', '7', '4', '1'], b_prog=['4', '5', '7', '1'],
        motif=['8:1 8:1 7:1 8:1 r:1 5:1 7:2', '8:1 8:1 7:1 8:1 r:1 9:1 10:2', '11:2 10:2 9:2 7:2', '8:4 r:4'],
        b_motif=['5:1 6:1 7:2 5:1 6:1 7:2', '10:4 9:4']),
    # legendary Pokémon: a slow, enormous B flat minor, horns, choir and taiko
    'legendary': dict(
        key='Bb', mode='aeolian', bpm=126, lead='horn', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('tuba', 'half'), drums='halftime', perc=('taiko', 'taiko'), pad='choir', counter='trumpet',
        form=['A', 'C', 'B', 'A2'], prog=['1', '6', '3', '7'], b_prog=['4', '1', '6', '5M'],
        motif=['1:4 5:2 4:1 3:1', '4:4 3:2 2:2', '6:2 5:2 8:4', '7:6 5:2'],
        b_motif=['8:2 7:2 6:2 5:2', '4:2 5:2 1:4']),
    # mythical Pokémon: koto, gamelan and shakuhachi in 12/8
    'mythical': dict(
        key='A', mode='harmonic', meter='12/8', bpm=132, lead='koto', lead_b='shaku', comp=('harp', 'six8'),
        bass=('fretless', 'six8'), drums='gallop68', perc=('gamelan', 'gamelan'), pad='choir', counter='flute',
        extra='bell', prog=['1', '6', '2', '5'], b_prog=['4', '1', '6', '5'],
        motif=['5:3 8:3 7:2 6:1 5:3', '4:2 3:1 2:3 1:6', '1:1 2:1 3:1 5:3 6:1 5:1 3:1 2:3', '0:3 1:3 2:3 0:3'],
        b_motif=['8:6 7:3 6:3', '5:9 r:3']),
    # Eternatus: industrial metal in F minor, acid bass and blast beats
    'eternatus': dict(
        key='F', mode='aeolian', bpm=174, lead='guitar', comp=('riff', 'power_sync'), bass=('acid', 'acid16'),
        drums='industrial', b_drums='metal', arp=('sq2', 'arp16'), pad='choir', counter='church',
        perc=('clap', 'clap'), form=['A', 'C', 'B', 'A2'], prog=['1', 'b2M', '1', '7'], b_prog=['6', '7', '1', '5'],
        motif=['1:2 b2:2 1:2 5:2', '4:1 3:1 2:1 1:1 b2:4', '8:2 7:2 6:2 5:2', '4:2 b2:2 1:4'],
        b_motif=['5:2 6:2 7:2 8:2', 'b9:6 8:2']),
    # Zacian and Zamazenta: a knights' march in A flat
    'heroes': dict(
        key='Ab', mode='major', bpm=150, lead='trumpet', lead_b='horn', comp=('strings', 'stabs'),
        bass=('tuba', 'half'), drums='march', b_drums='rock', counter='strings', pad='choir',
        prog=['1', '4', '5', '1', '6', '4', '2', '5'], b_prog=['4', '5', '3', '6'],
        motif=['1:1 1:1 5:2 5:1 6:1 5:2', '4:1 4:1 3:2 2:2 5:2', '1:1 3:1 5:1 8:1 10:2 8:2', '9:6 r:2'],
        b_motif=['8:3 7:1 6:2 4:2', '5:6 r:2']),
    # Team Licht grunts: bright and cold, E lydian drum and bass with ride bell
    'licht': dict(
        key='E', mode='lydian', bpm=166, lead='flute', comp=('piano', 'arp16'), bass=('synth', 'octave8'),
        drums='dnb', perc=('ridebell', 'ridebell'), counter='bell', chip='sq2', prog=['1', '2', '7', '1'],
        b_prog=['6', '2', '5', '1'],
        motif=['3:1 5:1 8:1 9:1 10:2 9:2', '8:1 7:1 5:1 4:1 5:4', '6:1 8:1 10:1 11:1 12:2 10:2', '9:6 r:2'],
        b_motif=['12:2 11:2 10:2 9:2', '8:6 r:2']),
    # Team Licht leader and admins: a hymn turned to metal, C dorian
    'licht_boss': dict(
        key='C', mode='dorian', bpm=158, lead='church', lead_b='guitar', comp=('riff', 'power8'),
        bass=('synth', 'pedal8'), drums='metal', b_drums='halftime', pad='choir', counter='horn',
        prog=['1', '4', '7', '1'], b_prog=['3', '7', '4', '5M'],
        motif=['1:2 3:2 5:2 4:2', '6:4 5:2 3:2', '8:2 7:2 6:2 4:2', '5:6 r:2'],
        b_motif=['5:1 6:1 8:2 10:2 9:2', '8:6 r:2']),
    # Team Eternity grunts: gothic techno in G sharp phrygian, organ and acid bass
    'eternity': dict(
        key='G#', mode='phrygian', bpm=160, lead='sq1', lead_vol=60, chip='sq2', comp=('organ', 'restrike'),
        bass=('acid', 'acid16'), drums='industrial', perc=('clap', 'clap'), pad='choir', counter='strings',
        prog=['1', '2', '1', '7'], b_prog=['6', '7', '4', '2'],
        motif=['1:1 2:1 1:1 r:1 5:1 4:1 2:2', '1:1 2:1 1:1 r:1 6:1 5:1 4:2', '3:1 4:1 5:1 7:1 8:2 9:2', '8:2 7:2 5:4'],
        b_motif=['8:3 9:1 8:2 7:2', '5:6 r:2']),
    # Team Eternity leader and admins: choir metal in D sharp minor
    'eternity_boss': dict(
        key='D#', mode='harmonic', bpm=164, lead='guitar', lead_b='voice', comp=('riff', 'gallop'),
        bass=('synth', 'gallop'), drums='metal', b_drums='blast', pad='choir', counter='church',
        perc=('taiko', 'taiko'), prog=['1', '6', '4', '5'], b_prog=['1', '5', '6', '3'],
        motif=['1:1 2:1 3:1 1:1 5:2 3:2', '6:2 5:1 4:1 3:2 0:2', '1:1 3:1 5:1 8:1 10:2 8:1 7:1', '6:2 5:2 0:4'],
        b_motif=['8:4 9:2 10:2', '11:6 r:2']),
    # Team Magma and Team Aqua: surf rock in A minor with an organ
    'evil_team': dict(
        key='A', mode='aeolian', bpm=168, lead='overdrive', comp=('organ', 'skank'), bass=('fretless', 'walking'),
        drums='rock', chip='sq1', counter='trumpet', prog=['1', '7', '6', '5M'], b_prog=['4', '1', '4', '5M'],
        motif=['8:1 7:1 5:1 7:1 8:2 r:2', '8:1 7:1 5:1 7:1 6:2 r:2', '5:1 6:1 7:1 8:1 9:1 10:1 9:2', '#7:4 5:4'],
        b_motif=['3:2 5:2 3:2 1:2', '2:6 r:2']),
    # Maxie and Archie: F sharp minor, brass over slap bass and congas
    'evil_leader': dict(
        key='F#', mode='harmonic', bpm=152, lead='trumpet', lead_b='guitar', comp=('strings', 'tremolo'),
        bass=('slap', 'slap'), drums='rock', b_drums='halftime', counter='horn', pad='choir', perc=('conga', 'conga'),
        prog=['1', '6', '2', '5'], b_prog=['4', '5', '6', '5'],
        motif=['5:2 6:1 5:1 4:2 3:2', '2:1 3:1 4:1 2:1 0:4', '1:1 5:1 8:1 9:1 10:2 9:1 8:1', '7:6 r:2'],
        b_motif=['10:3 9:1 8:2 7:2', '6:2 5:2 0:4']),
    # the Frontier Brains: fast big band swing in F
    'frontier_brain': dict(
        key='F', mode='mixolydian', bpm=196, lead='trumpet', lead_b='organ', comp=('piano', 'stabs'),
        bass=('fretless', 'walking'), drums='swing', counter='strings', pad='organ',
        prog=['1', '4', '2', '5'], b_prog=['4', '7', '1', '6'],
        motif=['1:1 3:1 5:1 7:1 8:2 7:1 5:1', '6:1 5:1 #4:1 5:1 3:4', '8:1 10:1 12:1 10:1 9:2 8:2', '7:3 5:1 4:4'],
        b_motif=['5:2 r:1 5:1 6:2 8:2', '7:6 r:2']),
    # shiny wild Pokémon: sparkling chiptune in C major
    'shiny': dict(
        key='C', mode='major', bpm=172, lead='sq1', lead_vol=60, chip='sq2', comp=('glock', 'arp8'),
        bass=('wave', 'octave8'), bass_vol=70, drums='dnb', counter='xylo', perc=('ridebell', 'ridebell'),
        prog=['1', '5', '6', '4'], b_prog=['2', '5', '3', '6'],
        motif=['5:1 6:1 8:2 10:1 9:1 8:2', '9:1 8:1 6:1 5:1 6:4', '3:1 5:1 8:1 10:1 12:2 10:2', '9:4 7:4'],
        b_motif=['8:1 10:1 12:1 10:1 8:2 5:2', '6:4 5:4']),
    # double battles: a funk duet in F dorian
    'double': dict(
        key='F', mode='dorian', bpm=136, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('slap', 'slap'),
        drums='disco', perc=('clap', 'clap'), counter='strings', chip='sq1',
        prog=['17', '47', '17', '57'], b_prog=['37', '47', '57', '17'],
        motif=['8:1 r:1 8:1 10:1 r:1 11:1 10:2', '8:1 r:1 7:1 5:1 r:1 4:1 3:2', '4:1 5:1 7:1 8:1 10:1 8:1 7:1 5:1', '8:6 r:2'],
        b_motif=['5:1 4:1 3:1 1:1 3:2 4:2', '5:6 r:2']),

    # ================================================================ the villain teams
    # Team Flare: baroque violin over rock drums, F sharp minor
    'flare': dict(
        key='F#', mode='harmonic', bpm=166, lead='strings', lead_vol=104, lead_b='trumpet', comp=('pizz', 'arp16'),
        bass=('fretless', 'octave8'), drums='rock', b_drums='march', counter='oboe', pad='church', pad_vol=50,
        prog=['1', '4', '7', '1', '6', '2', '5', '5'], b_prog=['3', '6', '2', '5'],
        motif=['8:0.5 7:0.5 8:0.5 5:0.5 6:0.5 5:0.5 3:0.5 5:0.5 1:2 r:2',
               '4:0.5 3:0.5 4:0.5 6:0.5 5:0.5 4:0.5 3:0.5 2:0.5 0:4',
               '1:1 3:1 5:1 8:1 7:1 5:1 3:1 5:1', '4:2 2:2 0:2 r:2'],
        b_motif=['10:3 9:1 8:2 6:2', '7:6 r:2']),
    # Lysandre: church organ and metal
    'flare_boss': dict(
        key='F#', mode='harmonic', bpm=150, lead='church', lead_b='guitar', comp=('riff', 'power_sync'),
        bass=('synth', 'pedal8'), drums='metal', b_drums='halftime', pad='choir', counter='strings',
        form=['A', 'B', 'C', 'A2'], prog=['1', '6', '4', '5'], b_prog=['1', '4', '6', '5'],
        motif=['1:1 5:1 8:1 5:1 7:2 5:2', '6:1 4:1 2:1 4:1 0:4', '8:1 9:1 10:1 8:1 11:2 10:2', '9:2 8:2 7:4'],
        b_motif=['8:2 10:2 13:2 12:2', '11:6 r:2']),
    # Team Skull: half-time hip-hop with hi-hat rolls, brass and a whistle, B phrygian
    'skull': dict(
        key='B', mode='phrygian', bpm=172, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('acid', 'half'),
        drums='trap', perc=('clap', 'clap'), chip='sq1', counter='whistle', pad='organ', pad_vol=46,
        b_comp='power_sync', prog=['1', '2', '1', '7'], b_prog=['6', '7', '1', '1'],
        motif=['1:1 1:1 r:1 2:1 1:1 r:1 5:2', '4:1 4:1 r:1 2:1 1:2 r:2', '8:1 8:1 r:1 7:1 5:1 r:1 6:2', '5:1 4:1 2:1 1:1 r:4'],
        b_motif=['5:2 4:1 2:1 r:2 1:2', '2:6 r:2']),
    # Guzma and Plumeria: Skull's beat with metal guitars
    'skull_boss': dict(
        key='B', mode='phrygian', bpm=180, lead='guitar', comp=('riff', 'power_sync'), bass=('synth', 'pedal8'),
        drums='metal', b_drums='trap', perc=('clap', 'clap'), pad='organ', counter='trumpet',
        prog=['1', '2', '6', '7'], b_prog=['1', '2', '4', '5d'],
        motif=['1:1 1:1 2:1 1:1 r:1 b5:1 4:2', '3:1 2:1 1:1 2:1 r:1 1:1 0:2', '8:2 b12:2 11:2 9:2', '8:6 r:2'],
        b_motif=['5:1 6:1 5:1 b5:1 4:2 2:2', '1:6 r:2']),
    # the Aether Foundation: clean white drum and bass, piano and harp, D lydian
    'aether': dict(
        key='D', mode='lydian', bpm=176, lead='piano', lead_b='strings', comp=('harp', 'arp16'),
        bass=('synth', 'octave8'), drums='dnb', perc=('ridebell', 'ridebell'), counter='flute', chip='sq2',
        prog=['1', '2', '7', '5'], b_prog=['3', '6', '2', '5'],
        motif=['3:1 5:1 7:1 9:2 8:1 7:1 5:1', '6:2 4:1 2:1 3:4', '5:1 7:1 9:1 11:2 10:1 9:1 7:1', '8:6 r:2'],
        b_motif=['12:3 11:1 10:2 9:2', '8:2 6:2 5:4']),
    # Lusamine: an eerie fast waltz, a lone voice over harp and strings, A minor
    'aether_boss': dict(
        key='A', mode='harmonic', meter='3/4', bpm=180, lead='voice', lead_b='strings', comp=('harp', 'oompah'),
        bass=('fretless', 'waltz'), drums='fastwaltz', counter='bell', chip='sq2',
        prog=['1', '4', '5', '1', '6', '4', '2', '5'], b_prog=['6', '3', '4', '5'],
        motif=['5:2 4:1 3:1 2:2', '1:3 0:1 1:2', '3:1 5:1 8:2 7:2', '6:4 5:2'],
        b_motif=['10:2 9:2 8:2', '7:4 5:2']),
    # Team Galactic: cold space techno with tritones, C phrygian
    'galactic': dict(
        key='C', mode='phrygian', bpm=150, lead='sq1', lead_vol=62, comp=('strings', 'hold'), arp=('sq2', 'arp16'),
        bass=('acid', 'acid16'), drums='industrial', perc=('ridebell', 'ridebell'), counter='whistle', pad='choir',
        prog=['1', '7', '6', '7'], b_prog=['4', '2', '1', '7'],
        motif=['1:2 5:2 b5:2 4:2', '3:2 2:2 1:4', '8:2 12:2 b12:2 11:2', '10:2 9:2 8:4'],
        b_motif=['6:4 5:4', 'b5:4 4:2 2:2']),
    # Cyrus: a cold orchestra in 7/8
    'galactic_boss': dict(
        key='D', mode='phrygian', meter='7/8', bpm=168, lead='strings', lead_b='trumpet', comp=('piano', 'arp8'),
        bass=('synth', 'seven'), drums='seven', pad='choir', counter='horn', perc=('ridebell', 'ridebell'),
        prog=['1', '2', '1', '7'], b_prog=['6', '7', '4', '5d'],
        motif=['1:2 2:2 1:1 5:1 4:1', '3:2 2:2 1:3', '5:2 6:2 5:1 8:1 9:1', '8:4 r:3'],
        b_motif=['8:2 9:2 10:3', '9:2 8:2 7:3']),
    # Team Plasma: a church hymn marching to war, B flat minor
    'plasma': dict(
        key='Bb', mode='aeolian', bpm=140, lead='church', lead_b='horn', comp=('choir', 'hold'), bass=('tuba', 'half'),
        drums='march', b_drums='halftime', counter='trumpet', perc=('taiko', 'taiko'),
        prog=['1', '4', '6', '5M', '1', '4', '7', '1'], b_prog=['6', '3', '7', '4'],
        motif=['1:2 1:2 3:2 2:2', '1:2 0:2 1:4', '5:2 5:2 6:2 5:2', '4:2 3:2 2:4'],
        b_motif=['8:4 7:2 6:2', '5:6 r:2']),
    # Ghetsis: organ, choir and crushing guitars in G minor
    'plasma_boss': dict(
        key='G', mode='harmonic', bpm=136, lead='church', lead_b='voice', comp=('riff', 'power8'),
        bass=('synth', 'pedal8'), drums='halftime', b_drums='metal', pad='choir', counter='horn',
        perc=('taiko', 'taiko'), form=['A', 'C', 'B', 'A2'], prog=['1', 'b2M', '1', '5'], b_prog=['6', '2', '5', '1'],
        motif=['1:4 b2:2 1:2', '0:4 1:4', '5:2 6:2 5:2 4:2', '3:2 b2:2 1:4'],
        b_motif=['8:2 b9:2 8:2 7:2', '5:6 r:2']),
    # Macro Cosmos: corporate funk in E dorian
    'cosmos': dict(
        key='E', mode='dorian', bpm=128, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('slap', 'slap'),
        drums='disco', perc=('clap', 'clap'), counter='strings', chip='sq2',
        prog=['17', '47', '17', '27'], b_prog=['37', '47', '57', '67'],
        motif=['1:1 r:1 3:1 4:1 5:2 r:1 7:1', '8:2 7:1 5:1 4:2 r:2', '5:1 6:1 8:1 9:1 10:2 9:1 8:1', '7:2 5:2 4:2 r:2'],
        b_motif=['10:1 9:1 8:1 6:1 8:2 9:2', '10:6 r:2']),
    # Chairman Rose: a corporate anthem in D major
    'cosmos_boss': dict(
        key='D', mode='major', bpm=148, lead='trumpet', lead_b='strings', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='disco', pad='choir', counter='horn', perc=('clap', 'clap'),
        prog=['1', '5', '6', '4', '1', '5', '4', '5'], b_prog=['2', '5', '1', '6', '2', '5', '3', '5'],
        motif=['1:2 5:2 8:3 7:1', '6:2 5:2 4:2 3:2', '2:2 3:1 4:1 5:2 8:2', '7:6 r:2'],
        b_motif=['8:2 9:2 10:3 9:1', '8:6 r:2']),
    # Team Rocket: noir swing in A minor
    'rocket': dict(
        key='A', mode='aeolian', bpm=204, lead='trumpet', lead_b='organ', comp=('piano', 'stabs'),
        bass=('fretless', 'walking'), drums='swing', counter='xylo', pad='organ', pad_vol=44,
        prog=['1', '4', '1', '5M'], b_prog=['6', '2', '5M', '1'],
        motif=['1:1 3:1 #4:1 5:1 r:1 3:1 1:2', '7:1 6:1 5:1 3:1 r:2 5:2', '8:1 r:1 8:1 7:1 5:1 r:1 #4:2', '5:6 r:2'],
        b_motif=['3:1 5:1 7:1 9:1 8:2 5:2', '#7:4 r:4']),
    # Giovanni: a tango in D minor, accordion and pizzicato
    'rocket_boss': dict(
        key='D', mode='harmonic', bpm=132, lead='accordion', lead_b='strings', comp=('pizz', 'tango'),
        bass=('tuba', 'half'), drums='tango', counter='trumpet',
        prog=['1', '4', '5', '1', '6', '2', '5', '5'], b_prog=['4', '5', '1', '6'],
        motif=['5:1.5 4:0.5 3:1 2:1 1:2 r:2', '0:1.5 1:0.5 2:1 3:1 4:2 r:2',
               '8:1.5 7:0.5 6:1 5:1 4:1 3:1 2:1 1:1', '0:6 r:2'],
        b_motif=['10:3 9:1 8:2 6:2', '5:6 r:2']),

    # ================================================================ the main characters
    # Gladion: a lone wolf, galloping rock in 12/8, F sharp minor
    'gladion': dict(
        key='F#', mode='aeolian', meter='12/8', bpm=116, lead='guitar', lead_b='strings', comp=('riff', 'six8'),
        bass=('synth', 'six8'), drums='gallop68', counter='horn', chip='sq1',
        prog=['1', '6', '3', '7'], b_prog=['4', '5', '6', '5M'],
        motif=['1:2 2:1 3:3 5:2 4:1 3:3', '2:2 1:1 0:3 -2:6', '8:3 7:2 6:1 5:3 3:3', '4:2 3:1 2:3 1:6'],
        b_motif=['10:6 9:3 8:3', '7:9 r:3']),
    # Marnie: Spikemuth punk with an organ, G dorian
    'marnie': dict(
        key='G', mode='dorian', bpm=182, lead='overdrive', lead_b='organ', comp=('riff', 'power8'),
        bass=('synth', 'octave8'), drums='punk', b_drums='rock', pad='organ', pad_vol=48, counter='sq1', chip='sq2',
        perc=('clap', 'clap'), prog=['1', '3', '4', '4|5'], b_prog=['4', '1', '7', '5'],
        motif=['5:1 5:1 4:1 5:1 r:1 7:1 8:2', '7:1 5:1 4:1 3:1 r:2 4:2', '8:1 8:1 9:1 10:1 r:1 9:1 8:2', '7:6 r:2'],
        b_motif=['3:2 4:2 5:2 7:2', '8:6 r:2']),
    # Hop: the tournament, a stadium anthem in A major
    'hop': dict(
        key='A', mode='major', bpm=160, lead='trumpet', lead_b='strings', comp=('epiano', 'ep_sync'),
        bass=('synth', 'disco'), drums='disco', b_drums='rock', perc=('clap', 'clap'), counter='horn', chip='sq1',
        prog=['1', '4', '6', '5'], b_prog=['4', '5', '3', '6', '2', '5', '4', '5'],
        motif=['1:1 3:1 5:2 6:1 5:1 3:2', '4:1 5:1 6:2 8:2 r:2', '8:1 7:1 6:1 5:1 6:2 4:2', '5:6 r:2'],
        b_motif=['3:2 5:2 8:2 9:2', '10:6 r:2']),
    # Barry: no time to lose, hyper chiptune punk in B flat
    'barry': dict(
        key='Bb', mode='major', bpm=186, lead='sq1', lead_vol=62, chip='sq2', comp=('riff', 'power8'),
        bass=('wave', 'octave8'), bass_vol=70, drums='punk', b_drums='dnb', counter='xylo',
        prog=['1', 'b7M', '4', '1'], b_prog=['6', '4', '5', '5'],
        motif=['1:0.5 2:0.5 3:0.5 5:0.5 8:1 5:1 6:1 5:1 3:2', '4:1 3:1 2:1 1:1 b7:2 1:2',
               '8:0.5 9:0.5 10:0.5 12:0.5 10:1 9:1 8:2 5:2', '6:2 b7:2 8:4'],
        b_motif=['5:1 6:1 8:1 9:1 10:2 8:2', '9:4 r:4']),
    # Cynthia: piano and strings over drum and bass, B minor
    'cynthia': dict(
        key='B', mode='harmonic', bpm=152, lead='piano', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('fretless', 'octave8'), drums='dnb', b_drums='halftime', pad='choir', counter='horn',
        arp=('harp', 'arp16'), prog=['1', '6', '4', '5'], b_prog=['6', '3', '4', '5'],
        motif=['5:1 4:1 3:1 4:1 5:2 8:2', '7:1 6:1 5:1 4:1 3:4', '6:1 5:1 4:1 5:1 6:2 9:2', '0:6 r:2'],
        b_motif=['8:3 9:1 10:2 12:2', '11:6 r:2']),
    # Leon: the unbeaten Champion, a stadium rock anthem in C lydian
    'leon': dict(
        key='C', mode='lydian', bpm=164, lead='trumpet', lead_b='guitar', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='disco', pad='choir', counter='strings', perc=('clap', 'clap'),
        form=['A', 'B', 'C', 'A2'], c_comp='arp16', prog=['1', '2', '3', '2'], b_prog=['6', '5', '2', '5'],
        motif=['5:1 6:1 8:2 9:2 12:2', '11:3 9:1 8:4', '6:1 8:1 9:2 11:2 9:2', '8:6 r:2'],
        b_motif=['12:2 11:2 9:2 8:2', '9:6 r:2']),
    # Diantha: Kalos elegance, a fast waltz in A flat
    'diantha': dict(
        key='Ab', mode='major', meter='3/4', bpm=184, lead='strings', lead_b='flute', comp=('harp', 'oompah'),
        bass=('fretless', 'waltz'), drums='fastwaltz', pad='choir', counter='oboe', extra='bell',
        prog=['1', '6', '2', '5', '1', '6', '4', '5'], b_prog=['4', '5', '3', '6'],
        motif=['5:2 8:2 7:1 6:1', '5:4 3:2', '4:1 5:1 6:2 8:2', '7:4 5:2'],
        b_motif=['10:2 9:1 8:1 7:2', '8:6']),
    # Alder: folk and drums in 12/8, D dorian
    'alder': dict(
        key='D', mode='dorian', meter='12/8', bpm=128, lead='flute', lead_b='whistle', comp=('nylon', 'six8'),
        bass=('fretless', 'six8'), drums='gallop68', perc=('conga', 'conga'), counter='horn',
        prog=['1', '4', '1', '7'], b_prog=['3', '4', '7', '1'],
        motif=['1:2 3:1 5:3 4:2 3:1 2:3', '1:2 2:1 3:3 1:6', '5:2 6:1 8:3 7:2 6:1 5:3', '4:3 2:3 1:6'],
        b_motif=['8:3 10:3 9:3 7:3', '8:9 r:3']),
    # N: a restless piano in 7/8, A minor
    'n': dict(
        key='A', mode='aeolian', meter='7/8', bpm=150, lead='piano', lead_b='flute', comp=('harp', 'arp8'),
        bass=('fretless', 'seven'), drums='seven', counter='bell', chip='sq2',
        prog=['1', '6', '3', '7'], b_prog=['4', '5', '6', '7'],
        motif=['5:1 3:1 5:1 3:1 8:3', '7:1 5:1 7:1 5:1 6:3', '3:1 1:1 3:1 1:1 5:1 4:1 3:1', '2:7'],
        b_motif=['8:2 9:2 10:3', '9:7']),
    # Mustard: the dojo, shakuhachi, koto and taiko in G minor
    'mustard': dict(
        key='G', mode='aeolian', bpm=168, lead='shaku', lead_b='koto', comp=('koto', 'pluck'),
        bass=('fretless', 'pedal8'), drums='tribal', b_drums='rock', perc=('taiko', 'taiko'), counter='flute',
        prog=['1', '7', '6', '7'], b_prog=['4', '5', '1', '1'],
        motif=['1:1 3:1 4:1 5:1 7:2 5:2', '4:1 3:1 1:2 r:1 7:1 8:2', '8:1 7:1 5:1 7:1 8:2 10:2', '8:6 r:2'],
        b_motif=['5:3 4:1 3:2 1:2', '-1:6 r:2']),
    # Zinnia: the Draconid legend, A phrygian dominant, a voice, taiko and choir
    'zinnia': dict(
        key='A', mode='phrydom', bpm=164, lead='voice', lead_b='flute', comp=('strings', 'tremolo'),
        bass=('synth', 'gallop'), drums='tribal', b_drums='metal', perc=('taiko', 'taiko'), pad='choir', counter='horn',
        prog=['1', '2', '1', '7'], b_prog=['4', '2', '1', '1'],
        motif=['1:2 2:1 3:1 2:2 1:2', '5:1 4:1 3:1 2:1 1:4', '8:2 9:1 10:1 9:2 8:2', '7:2 6:2 5:4'],
        b_motif=['8:3 10:1 12:2 10:2', '9:6 r:2']),
}

# Encounter themes (when the trainer spots you): the same motif, lighter, in an 8-bar loop.
# The value is what changes from the battle theme.
ENCOUNTERS = {
    'flare': dict(comp=('pizz', 'arp8')),
    'skull': dict(),
    'aether': dict(comp=('harp', 'arp8')),
    'galactic': dict(),
    'plasma': dict(comp=('church', 'hold')),
    'cosmos': dict(),
    'rocket': dict(),
    'gladion': dict(comp=('riff', 'six8')),
    'marnie': dict(comp=('organ', 'skank')),
    'hop': dict(),
    'barry': dict(),
    'cynthia': dict(comp=('piano', 'arp8')),
    'leon': dict(comp=('epiano', 'ep_sync')),
    'diantha': dict(),
    'alder': dict(),
    'n': dict(),
    'mustard': dict(),
    'zinnia': dict(),
    # Lillie has no battle: only a gentle theme when she appears
    'lillie': dict(
        key='D', mode='major', meter='3/4', bpm=112, lead='flute', comp=('harp', 'arp8'), bass=('fretless', 'waltz'),
        drums='waltz', prog=['1', '4', '2', '5'], b_prog=['4', '5', '1', '1'],
        motif=['3:2 5:1 8:1 7:2', '6:3 5:3', '4:1 5:1 6:2 8:2', '7:6'],
        b_motif=['8:3 7:3', '5:6']),
}
