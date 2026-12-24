"""Tourmaline: the battle and encounter themes for battle_music_v4.py, all newly composed.

Each entry: key and mode, tempo, meter, form, instruments and grooves, chord progressions as scale
degrees ('1', '5M' = major, '4m', '17' = with seventh, 'b2M', '4|5' = two chords in one bar) and the
melody motifs in scale degrees ('5:2' = degree 5 for 2 units, units are eighths; 8 = tonic an
octave up, 0 = the step below the tonic, 'b'/'#' alter a note, 'r' is a rest).
Sections: A (main theme, 16 bars from the 4-bar motif), B (second theme from b_motif), C (breakdown),
D (solo / bridge from d_motif over d_prog), A2 (last chorus with harmony and octave doubling).
All melodies and harmonies are original.
"""

THEMES = {
    # ================================================================ everyday battles
    # normal trainers: bright pop-rock in B flat, trumpet hook
    'trainer': dict(
        key='Bb', mode='major', bpm=160, lead='trumpet', lead_b='strings', comp=('riff', 'power8'),
        bass=('synth', 'octave8'), drums='rock', chip='sq1', counter='horn', form=['A', 'B', 'A2'],
        prog=['1', '5', '6', '4'], b_prog=['2', '5', '3', '6', '4', '5', '1', '5'], b_comp='stabs',
        motif=['5:1 6:1 8:2 9:1 8:1 6:2', '5:1 3:1 5:2 6:2 r:2', '8:1 9:1 10:2 12:1 10:1 9:2', '8:3 6:1 5:4'],
        b_motif=['3:2 4:1 5:1 6:2 8:2', '7:4 5:4'],
        intro_mel=['5:1 5:1 r:1 5:1 6:1 r:1 8:2', '7:4 5:4']),
    # ace trainers and veterans: a speed metal gallop in C sharp minor with a guitar solo
    'ace': dict(
        key='C#', mode='aeolian', bpm=176, lead='guitar', comp=('riff', 'gallop'), bass=('synth', 'gallop'),
        drums='metal', b_drums='halftime', d_drums='blast', counter='strings', form=['A', 'B', 'D', 'A2'],
        prog=['1', '6', '7', '1'], b_prog=['4', '5', '6', '7'], d_prog=['1', '7', '6', '5M'], d_lead='overdrive',
        motif=['1:1 3:1 5:1 3:1 8:2 7:2', '6:1 5:1 3:1 5:1 4:4', '1:1 2:1 3:1 5:1 6:1 5:1 3:1 2:1', '1:4 #7:4'],
        b_motif=['8:3 7:1 6:2 5:2', '4:2 3:2 2:4'],
        d_motif=['8:0.5 7:0.5 6:0.5 5:0.5 6:0.5 5:0.5 4:0.5 3:0.5 4:1 5:1 6:2', '10:1 9:1 8:1 7:1 8:4']),
    # wild Pokémon: a quick GBA chiptune in G mixolydian
    'wild': dict(
        key='G', mode='mixolydian', bpm=168, lead='sq1', lead_vol=60, comp=('pizz', 'arp8'), bass=('wave', 'octave8'),
        bass_vol=70, drums='dnb', chip='sq2', counter='xylo', prog=['1', '7', '4', '1'], b_prog=['4', '5', '6', '7'],
        motif=['8:1 7:1 5:1 7:1 8:2 5:2', '6:1 7:1 8:1 6:1 5:4', '3:1 4:1 5:1 8:1 7:1 5:1 4:1 3:1', '2:2 7:2 8:4'],
        b_motif=['5:1 6:1 7:1 8:1 9:2 7:2', '8:6 r:2']),
    # gym leaders: a big stadium march-rock in E major with brass
    'gym_leader': dict(
        key='E', mode='major', bpm=154, lead='trumpet', lead_b='horn', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='march', perc=('clap', 'clap'), counter='strings',
        form=['A', 'B', 'D', 'A2'], prog=['1', '4', '6', '5'], b_prog=['4', '5', '3', '6'],
        d_prog=['6', '4', '1', '5'], d_lead='guitar', d_comp='arp16',
        motif=['1:1 3:1 5:2 6:1 5:1 3:2', '4:2 3:1 2:1 5:4', '6:1 8:1 9:2 10:1 9:1 8:2', '7:4 5:4'],
        b_motif=['10:2 9:2 8:2 6:2', '5:6 r:2'],
        d_motif=['3:1 5:1 8:1 10:1 12:2 10:2', '11:2 9:2 8:4']),
    # the Elite Four: dark choir and organ over drum and bass, G sharp minor
    'elite_four': dict(
        key='G#', mode='harmonic', bpm=156, lead='church', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('fretless', 'pedal8'), drums='dnb', b_drums='halftime', pad='choir', counter='horn', extra='bell',
        form=['A', 'B', 'C', 'A2'], prog=['1', '6', '4', '5'], b_prog=['6', '7', '3', '5M'],
        motif=['1:2 3:2 5:2 4:2', '3:2 2:2 #7:4', '8:2 7:2 6:2 5:2', '4:2 3:2 2:2 0:2'],
        b_motif=['5:3 6:1 8:2 9:2', '8:6 r:2']),
    # the Champion: a heroic symphonic metal anthem in D lydian with a solo
    'champion': dict(
        key='D', mode='lydian', bpm=172, lead='strings', lead_vol=104, lead_b='trumpet', comp=('riff', 'power_sync'),
        bass=('synth', 'octave8'), drums='rock', b_drums='blast', d_drums='metal', counter='trumpet', pad='choir',
        form=['A', 'B', 'D', 'C', 'A2'], c_comp='arp16', prog=['1', '2', '7', '1'],
        b_prog=['6', '7', '1', '5', '6', '7', '2M', '5'], d_prog=['1', '2', '3', '2'], d_lead='guitar',
        motif=['5:1 8:1 9:2 10:2 12:2', '11:2 10:1 9:1 8:4', '6:1 8:1 9:1 10:1 11:2 12:2', '13:6 r:2'],
        b_motif=['10:2 12:2 11:2 9:2', '8:6 r:2'],
        d_motif=['8:0.5 9:0.5 10:0.5 12:0.5 13:1 12:1 10:2 9:2', '11:1 12:1 13:2 12:4']),
    # legendary Pokémon: an ancient storm in E flat minor, horns, choir, taiko
    'legendary': dict(
        key='Eb', mode='aeolian', bpm=128, lead='horn', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('tuba', 'half'), drums='halftime', perc=('taiko', 'taiko'), pad='choir', counter='trumpet',
        form=['A', 'C', 'B', 'A2'], prog=['1', '7', '6', '7'], b_prog=['4', '6', '3', '5M'],
        motif=['1:3 2:1 3:2 5:2', '4:6 3:2', '6:2 7:2 8:3 7:1', '5:6 r:2'],
        b_motif=['8:2 10:2 9:2 7:2', '8:6 r:2']),
    # mythical Pokémon: a mysterious koto and harp dance in 12/8, E harmonic minor
    'mythical': dict(
        key='E', mode='harmonic', meter='12/8', bpm=128, lead='koto', lead_b='flute', comp=('harp', 'six8'),
        bass=('fretless', 'six8'), drums='six8', b_drums='gallop68', perc=('gamelan', 'gamelan'), pad='choir',
        counter='shaku', extra='bell', prog=['1', '4', '5', '1'], b_prog=['6', '3', '4', '5'],
        motif=['1:1 3:1 5:1 8:3 7:3 5:3', '6:3 5:3 4:3 3:3', '5:1 6:1 7:1 8:3 10:3 8:3', '7:6 #7:6'],
        b_motif=['10:6 9:3 8:3', '7:9 r:3']),
    # Eternatus: an apocalyptic industrial pulse in B flat phrygian
    'eternatus': dict(
        key='Bb', mode='phrygian', bpm=170, lead='guitar', comp=('riff', 'power_sync'), bass=('acid', 'acid16'),
        drums='industrial', b_drums='blast', arp=('sq2', 'arp16'), pad='choir', counter='church',
        perc=('clap', 'clap'), form=['A', 'C', 'B', 'A2'], prog=['1', 'b2M', '7', '1'], b_prog=['6', 'b2M', '1', '5d'],
        motif=['1:1 1:1 b2:2 1:2 5:2', 'b6:2 5:2 4:2 b2:2', '8:2 b9:2 8:2 5:2', '4:2 b2:2 1:4'],
        b_motif=['5:2 b6:2 8:2 b9:2', '8:6 r:2']),
    # Zacian and Zamazenta: a knightly cavalry charge in C major
    'heroes': dict(
        key='C', mode='major', bpm=158, lead='trumpet', lead_b='strings', comp=('strings', 'stabs'),
        bass=('tuba', 'half'), drums='march', b_drums='rock', counter='horn', pad='choir',
        prog=['1', '5', '6', '3', '4', '1', '2', '5'], b_prog=['6', '4', '1', '5'],
        motif=['5:1 5:1 8:2 8:1 9:1 10:2', '9:2 8:1 7:1 5:4', '6:1 7:1 8:1 9:1 10:2 12:2', '11:6 r:2'],
        b_motif=['10:3 9:1 8:2 6:2', '7:6 r:2']),
    # the Frontier Brains: hot latin big band in A minor, congas and brass
    'frontier_brain': dict(
        key='A', mode='dorian', bpm=188, lead='trumpet', lead_b='piano', comp=('piano', 'stabs'),
        bass=('fretless', 'tumbao'), drums='samba', perc=('conga', 'conga'), counter='strings', pad='organ',
        form=['A', 'B', 'D', 'A2'], prog=['1', '4', '1', '5'], b_prog=['4', '7', '3', '6'],
        d_prog=['17', '47', '17', '57'], d_lead='organ',
        motif=['8:1 r:1 8:1 7:1 5:1 r:1 6:2', '5:1 3:1 4:1 5:1 r:2 1:2', '3:1 5:1 7:1 8:1 9:1 8:1 7:1 5:1', '6:6 r:2'],
        b_motif=['10:2 9:1 8:1 7:2 5:2', '6:6 r:2'],
        d_motif=['5:1 6:1 8:1 10:1 r:1 10:1 9:2', '8:1 7:1 5:1 3:1 5:4']),
    # shiny wild Pokémon: a sparkling glockenspiel chiptune in A major
    'shiny': dict(
        key='A', mode='major', bpm=176, lead='sq1', lead_vol=60, chip='sq2', comp=('glock', 'arp8'),
        bass=('wave', 'octave8'), bass_vol=70, drums='dnb', counter='xylo', perc=('ridebell', 'ridebell'),
        prog=['1', '6', '4', '5'], b_prog=['4', '5', '3', '6'],
        motif=['8:1 10:1 12:1 10:1 8:2 5:2', '6:1 8:1 9:2 8:4', '5:1 6:1 8:1 9:1 10:2 12:2', '11:4 12:4'],
        b_motif=['12:1 11:1 10:1 9:1 8:2 6:2', '5:6 r:2']),
    # double battles: a two-voice funk duel in G minor
    'double': dict(
        key='G', mode='dorian', bpm=132, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('slap', 'slap'),
        drums='disco', perc=('clap', 'clap'), counter='strings', chip='sq1', form=['A', 'B', 'D', 'A2'],
        prog=['17', '47', '17', '47'], b_prog=['37', '47', '57', '17'], d_prog=['47', '57', '67', '57'],
        d_lead='organ',
        motif=['1:1 r:1 3:1 4:1 r:1 5:1 7:2', '8:1 r:1 7:1 5:1 r:1 4:1 3:2', '5:1 7:1 8:1 10:1 r:1 9:1 8:2', '7:6 r:2'],
        b_motif=['8:1 7:1 5:1 4:1 3:2 1:2', '2:6 r:2'],
        d_motif=['8:1 8:1 r:1 10:1 r:1 8:1 7:2', '5:1 7:1 8:2 r:4']),

    # ================================================================ the rivals
    # May / Brendan: an upbeat pop-punk race in E major
    'rival': dict(
        key='E', mode='major', bpm=182, lead='overdrive', lead_b='strings', comp=('riff', 'power8'),
        bass=('synth', 'octave8'), drums='punk', b_drums='rock', chip='sq1', counter='trumpet',
        prog=['1', '5', '6', '4'], b_prog=['4', '1', '5', '6', '4', '1', '2', '5'],
        motif=['5:1 5:1 6:1 5:1 r:1 8:1 9:2', '8:1 6:1 5:1 3:1 r:2 2:2', '1:1 3:1 5:1 6:1 8:2 9:2', '10:6 r:2'],
        b_motif=['10:2 9:2 8:2 6:2', '5:2 6:2 5:4']),
    # Wally: fragile and brave, piano and strings over a growing rock beat, F major
    'wally': dict(
        key='F', mode='major', bpm=150, lead='piano', lead_b='strings', comp=('harp', 'arp16'),
        bass=('fretless', 'octave8'), drums='rock', b_drums='dnb', counter='flute', pad='strings',
        form=['A', 'B', 'D', 'A2'], prog=['1', '3', '6', '4'], b_prog=['4', '5', '3', '6'],
        d_prog=['6', '4', '1', '5'], d_lead='guitar', d_comp='power8',
        motif=['3:2 2:1 3:1 5:2 3:2', '2:1 1:1 6:2 5:4', '3:1 5:1 8:2 7:1 6:1 5:2', '6:4 5:4'],
        b_motif=['8:3 7:1 6:2 5:2', '4:2 3:2 2:4'],
        d_motif=['5:1 6:1 8:2 9:1 10:1 9:2', '8:6 r:2']),
    # Barry: impatient! hyper chiptune punk in D major
    'barry': dict(
        key='D', mode='major', bpm=192, lead='sq1', lead_vol=62, chip='sq2', comp=('riff', 'power8'),
        bass=('wave', 'octave8'), bass_vol=70, drums='punk', b_drums='dnb', counter='xylo',
        prog=['1', '4', 'b7M', '4'], b_prog=['6', '5', '4', '5'],
        motif=['8:0.5 7:0.5 8:0.5 9:0.5 10:1 8:1 5:2 r:2', '6:0.5 5:0.5 6:0.5 8:0.5 7:1 5:1 4:2 r:2',
               '3:1 4:1 5:1 6:1 b7:2 8:2', '9:4 8:4'],
        b_motif=['5:1 8:1 10:1 8:1 9:2 7:2', '8:6 r:2']),
    # Hop: a bright stadium anthem in G major, claps and brass
    'hop': dict(
        key='G', mode='major', bpm=164, lead='trumpet', lead_b='strings', comp=('epiano', 'ep_sync'),
        bass=('synth', 'disco'), drums='disco', b_drums='rock', perc=('clap', 'clap'), counter='horn', chip='sq1',
        prog=['1', '5', '4', '4|5'], b_prog=['6', '4', '1', '5'],
        motif=['5:1 8:1 8:1 7:1 8:2 5:2', '6:1 5:1 4:1 3:1 2:4', '3:1 5:1 6:1 8:1 9:2 10:2', '9:4 8:4'],
        b_motif=['10:1 9:1 8:1 6:1 8:2 5:2', '6:6 r:2']),
    # Gladion: a lone wolf, galloping dark rock in 12/8, C minor
    'gladion': dict(
        key='C', mode='harmonic', meter='12/8', bpm=118, lead='guitar', lead_b='strings', comp=('riff', 'six8'),
        bass=('synth', 'six8'), drums='gallop68', b_drums='six8', counter='horn', chip='sq1',
        prog=['1', '6', '4', '5'], b_prog=['6', '7', '3', '5M'],
        motif=['5:3 6:2 5:1 3:3 1:3', '2:2 3:1 4:3 #7:6', '8:3 7:2 6:1 5:3 4:3', '3:2 2:1 1:3 1:6'],
        b_motif=['10:6 8:3 9:3', '7:9 r:3']),
    # Marnie: cool Spikemuth goth-punk in A dorian with an organ
    'marnie': dict(
        key='A', mode='dorian', bpm=180, lead='overdrive', lead_b='organ', comp=('riff', 'power8'),
        bass=('synth', 'octave8'), drums='punk', b_drums='trap', pad='organ', pad_vol=48, counter='sq1', chip='sq2',
        perc=('clap', 'clap'), prog=['1', '7', '4', '1'], b_prog=['6', '7', '1', '1'],
        motif=['1:1 3:1 5:1 r:1 4:1 3:1 1:2', '7:1 1:1 3:1 r:1 2:1 1:1 0:2', '5:1 6:1 8:1 r:1 7:1 6:1 5:2',
               '4:2 3:2 1:4'],
        b_motif=['8:1 r:1 8:1 7:1 r:1 6:1 5:2', '4:6 r:2']),
    # Hugh: hot-blooded, fast hard rock in F sharp minor with a horn section
    'hugh': dict(
        key='F#', mode='aeolian', bpm=178, lead='guitar', lead_b='trumpet', comp=('riff', 'power_sync'),
        bass=('synth', 'gallop'), drums='rock', b_drums='metal', counter='horn', pad='strings',
        form=['A', 'B', 'D', 'A2'], prog=['1', '6', '3', '7'], b_prog=['4', '5', '6', '5M'],
        d_prog=['6', '7', '1', '1'], d_comp='gallop',
        motif=['1:1 1:1 3:1 5:1 7:2 5:2', '6:1 5:1 3:1 1:1 2:4', '8:1 7:1 5:1 7:1 8:2 10:2', '9:4 #7:4'],
        b_motif=['5:2 6:2 8:2 7:2', '5:6 r:2'],
        d_motif=['8:0.5 10:0.5 12:0.5 10:0.5 8:1 7:1 5:2 3:2', '4:1 5:1 7:2 8:4']),
    # N: a restless, sad piano in 7/8, B minor
    'n': dict(
        key='B', mode='aeolian', meter='7/8', bpm=152, lead='piano', lead_b='flute', comp=('harp', 'arp8'),
        bass=('fretless', 'seven'), drums='seven', counter='bell', chip='sq2', pad='strings',
        prog=['1', '4', '7', '3'], b_prog=['6', '7', '1', '5'],
        motif=['8:1 5:1 8:1 5:1 7:3', '6:1 4:1 6:1 4:1 5:3', '3:1 4:1 5:1 6:1 7:1 6:1 5:1', '4:7'],
        b_motif=['10:2 9:2 8:3', '7:7']),

    # ================================================================ the villain teams
    # Team Aqua grunts: surf rock with an organ, E minor, waves of reverb guitar
    'aqua': dict(
        key='E', mode='dorian', bpm=172, lead='overdrive', comp=('organ', 'skank'), bass=('fretless', 'walking'),
        drums='rock', chip='sq1', counter='trumpet', prog=['1', '4', '1', '7'], b_prog=['4', '5', '1', '1'],
        motif=['5:1 3:1 5:1 6:1 8:2 r:2', '7:1 6:1 5:1 3:1 4:2 r:2', '5:1 6:1 8:1 9:1 10:1 9:1 8:2', '7:4 5:4'],
        b_motif=['3:2 4:2 5:2 7:2', '8:6 r:2']),
    # Team Aqua admins: a darker undertow, brass and slap bass, C sharp minor
    'aqua_admin': dict(
        key='C#', mode='aeolian', bpm=164, lead='trumpet', lead_b='overdrive', comp=('strings', 'tremolo'),
        bass=('slap', 'slap'), drums='rock', b_drums='halftime', counter='horn', perc=('conga', 'conga'),
        prog=['1', '6', '7', '1'], b_prog=['4', '5', '6', '5M'],
        motif=['1:1 3:1 5:1 3:1 6:2 5:2', '4:1 3:1 1:1 3:1 2:4', '5:1 6:1 8:1 9:1 10:2 8:2', '7:4 #7:4'],
        b_motif=['8:3 7:1 6:2 5:2', '4:6 r:2']),
    # Archie: a pirate captain's sea storm, accordion and choir in D minor, 12/8
    'aqua_boss': dict(
        key='D', mode='harmonic', meter='12/8', bpm=124, lead='accordion', lead_b='horn', comp=('strings', 'six8'),
        bass=('tuba', 'six8'), drums='gallop68', b_drums='six8', pad='choir', counter='trumpet', perc=('taiko', 'taiko'),
        form=['A', 'B', 'C', 'A2'], prog=['1', '4', '5', '1'], b_prog=['6', '3', '4', '5'],
        motif=['5:3 8:3 7:2 6:1 5:3', '4:2 3:1 2:3 #7:6', '1:1 2:1 3:1 5:3 6:3 5:3', '4:3 2:3 1:6'],
        b_motif=['8:6 10:3 9:3', '8:9 r:3']),
    # Team Magma grunts: volcanic hard rock in A minor, power chords
    'magma': dict(
        key='A', mode='aeolian', bpm=170, lead='guitar', comp=('riff', 'power8'), bass=('synth', 'octave8'),
        drums='rock', chip='sq2', counter='trumpet', prog=['1', '6', '4', '5M'], b_prog=['6', '7', '1', '1'],
        motif=['1:1 1:1 5:1 1:1 b7:1 1:1 5:2', '6:1 5:1 4:1 3:1 2:2 1:2', '8:1 8:1 7:1 5:1 6:2 8:2', '7:4 #7:4'],
        b_motif=['3:1 4:1 5:2 6:1 5:1 3:2', '2:6 r:2']),
    # Team Magma admins: a lava flow, half time with taiko, F minor
    'magma_admin': dict(
        key='F', mode='harmonic', bpm=150, lead='trumpet', lead_b='guitar', comp=('riff', 'power_sync'),
        bass=('synth', 'half'), drums='halftime', b_drums='rock', perc=('taiko', 'taiko'), counter='horn',
        prog=['1', 'b2M', '7', '1'], b_prog=['6', '4', '5', '5'],
        motif=['1:2 3:2 5:2 b2:2', '1:3 #7:1 1:4', '5:2 6:2 8:2 7:2', '6:2 5:2 3:4'],
        b_motif=['8:2 9:2 10:2 8:2', '7:6 r:2']),
    # Maxie: an eruption, organ and choir over thrash, B flat phrygian dominant
    'magma_boss': dict(
        key='Bb', mode='phrydom', bpm=162, lead='church', lead_b='guitar', comp=('riff', 'gallop'),
        bass=('synth', 'gallop'), drums='metal', b_drums='halftime', d_drums='blast', pad='choir', counter='strings',
        form=['A', 'B', 'D', 'A2'], prog=['1', '2', '1', '7'], b_prog=['4', '2', '6', '5'],
        d_prog=['1', 'b2M', '1', '7'], d_lead='guitar',
        motif=['1:2 2:2 3:2 2:2', '1:3 7:1 1:4', '5:2 6:2 5:2 3:2', '2:2 1:2 7:4'],
        b_motif=['8:3 9:1 10:2 9:2', '8:6 r:2'],
        d_motif=['8:0.5 7:0.5 6:0.5 5:0.5 4:0.5 3:0.5 2:0.5 1:0.5 2:2 3:2', '5:2 6:2 8:4']),
    # Team Rocket grunts: noir surf swing in G minor
    'rocket': dict(
        key='G', mode='aeolian', bpm=200, lead='trumpet', lead_b='organ', comp=('piano', 'stabs'),
        bass=('fretless', 'walking'), drums='swing', counter='xylo', pad='organ', pad_vol=44,
        prog=['1', '6', '4', '5M'], b_prog=['4', '1', '6', '5M'],
        motif=['5:1 r:1 5:1 6:1 b5:1 r:1 4:2', '3:1 4:1 5:1 r:1 1:2 r:2', '8:1 7:1 5:1 r:1 6:1 5:1 3:2', '#7:6 r:2'],
        b_motif=['1:1 3:1 5:1 7:1 8:2 b5:2', '5:6 r:2']),
    # Team Rocket executives: a spy thriller, tremolo strings and timpani, E minor
    'rocket_admin': dict(
        key='E', mode='harmonic', bpm=168, lead='strings', lead_b='trumpet', comp=('pizz', 'arp16'),
        bass=('fretless', 'octave8'), drums='dnb', b_drums='halftime', counter='horn', extra='timp',
        prog=['1', '4', '1', '5'], b_prog=['6', '2', '5', '1'],
        motif=['1:1 2:1 3:1 1:1 #7:2 1:2', '6:1 5:1 4:1 3:1 #7:4', '8:1 9:1 10:1 8:1 #7:2 8:2', '5:6 r:2'],
        b_motif=['10:2 9:2 8:2 #7:2', '8:6 r:2']),
    # Giovanni: a cold tango in F minor, accordion, pizzicato and brass
    'rocket_boss': dict(
        key='F', mode='harmonic', bpm=128, lead='accordion', lead_b='strings', comp=('pizz', 'tango'),
        bass=('tuba', 'half'), drums='tango', counter='trumpet', pad='strings', pad_vol=48,
        form=['A', 'B', 'D', 'A2'], prog=['1', '4', '5', '1', '6', '2', '5', '5'], b_prog=['4', '1', '6', '5'],
        d_prog=['1', '6', '4', '5'], d_lead='piano',
        motif=['1:1.5 2:0.5 3:1 5:1 4:2 r:2', '3:1.5 2:0.5 1:1 #7:1 1:2 r:2', '5:1.5 6:0.5 8:1 7:1 6:1 5:1 4:1 3:1',
               '2:6 r:2'],
        b_motif=['8:3 7:1 6:2 5:2', '4:6 r:2'],
        d_motif=['5:1 8:1 7:1 6:1 5:1 4:1 3:2', '2:1 3:1 #7:2 1:4']),
    # Team Galactic grunts: cold synth techno in D phrygian with tritones
    'galactic': dict(
        key='D', mode='phrygian', bpm=152, lead='sq1', lead_vol=62, comp=('strings', 'hold'), arp=('sq2', 'arp16'),
        bass=('acid', 'acid16'), drums='industrial', perc=('ridebell', 'ridebell'), counter='whistle', pad='choir',
        prog=['1', '2', '1', '7'], b_prog=['6', '7', '4', '2'],
        motif=['1:2 b5:2 4:2 2:2', '1:2 7:2 1:4', '8:2 b12:2 11:2 9:2', '8:6 r:2'],
        b_motif=['5:4 b5:4', '4:2 2:2 1:4']),
    # Galactic commanders: a cosmic pulse in E locrian-tinged minor, half time
    'galactic_admin': dict(
        key='E', mode='phrygian', bpm=144, lead='strings', lead_b='sq1', comp=('piano', 'arp8'),
        bass=('synth', 'pedal8'), drums='halftime', b_drums='industrial', pad='choir', counter='horn',
        arp=('sq2', 'arp16'), prog=['1', 'b2M', '7', '6'], b_prog=['4', '5d', '1', '1'],
        motif=['5:2 4:2 2:2 1:2', 'b2:3 1:1 7:4', '1:2 2:2 3:2 5:2', '4:6 r:2'],
        b_motif=['8:2 9:2 8:2 b5:2', '4:6 r:2']),
    # Cyrus: a frozen, mechanical orchestra in 7/8, C minor
    'galactic_boss': dict(
        key='C', mode='harmonic', meter='7/8', bpm=170, lead='strings', lead_b='church', comp=('piano', 'arp8'),
        bass=('synth', 'seven'), drums='seven', pad='choir', counter='horn', perc=('ridebell', 'ridebell'),
        form=['A', 'B', 'C', 'A2'], prog=['1', '6', '2', '5'], b_prog=['6', '7', '3', '5M'],
        motif=['5:1 4:1 3:1 2:1 1:3', '#7:2 1:2 2:3', '5:1 6:1 8:1 9:1 8:3', '#7:4 r:3'],
        b_motif=['10:2 9:2 8:3', '#7:4 5:3']),
    # Team Plasma grunts: a hymn marching to war, C minor
    'plasma': dict(
        key='C', mode='aeolian', bpm=144, lead='church', lead_b='horn', comp=('choir', 'hold'), bass=('tuba', 'half'),
        drums='march', b_drums='rock', counter='trumpet', perc=('taiko', 'taiko'),
        prog=['1', '6', '4', '5M'], b_prog=['6', '7', '3', '4'],
        motif=['5:2 5:2 4:2 3:2', '4:2 3:2 2:4', '1:2 3:2 5:2 6:2', '5:4 #7:4'],
        b_motif=['8:3 7:1 6:2 5:2', '4:6 r:2']),
    # the Seven Sages and the Shadow Triad: an ominous chant over tribal drums, F minor
    'plasma_admin': dict(
        key='F', mode='aeolian', bpm=150, lead='voice', lead_b='church', comp=('strings', 'tremolo'),
        bass=('synth', 'pedal8'), drums='tribal', b_drums='halftime', pad='choir', counter='horn', perc=('taiko', 'taiko'),
        prog=['1', '7', '6', '5M'], b_prog=['4', '6', '7', '1'],
        motif=['1:2 b2:2 1:2 7:2', '1:6 r:2', '5:2 6:2 5:2 4:2', '3:2 2:2 1:4'],
        b_motif=['8:2 7:2 6:2 4:2', '5:6 r:2']),
    # Ghetsis: a tyrant's cathedral, organ, choir and crushing guitars in B flat minor
    'plasma_boss': dict(
        key='Bb', mode='harmonic', bpm=134, lead='church', lead_b='voice', comp=('riff', 'power8'),
        bass=('synth', 'pedal8'), drums='halftime', b_drums='metal', d_drums='blast', pad='choir', counter='horn',
        perc=('taiko', 'taiko'), form=['A', 'C', 'B', 'D', 'A2'], prog=['1', '6', 'b2M', '5'],
        b_prog=['4', '1', '6', '5'], d_prog=['1', 'b2M', '1', '5'], d_lead='guitar',
        motif=['1:4 3:2 2:2', '1:2 #7:2 1:4', '5:2 6:2 5:2 3:2', '4:2 b2:2 1:4'],
        b_motif=['8:4 7:2 6:2', '5:6 r:2'],
        d_motif=['1:0.5 2:0.5 3:0.5 5:0.5 b6:1 5:1 b2:2 1:2', '#7:2 1:2 2:4']),
    # Colress: the scientist, a glitchy electronic machine in B dorian, 7/8 solo
    'colress': dict(
        key='B', mode='dorian', bpm=158, lead='sq1', lead_vol=64, lead_b='epiano', comp=('epiano', 'ep_sync'),
        bass=('acid', 'acid16'), drums='industrial', b_drums='dnb', d_drums='trap', arp=('sq2', 'arp16'),
        perc=('ridebell', 'ridebell'), counter='glock', pad='strings', pad_vol=44, form=['A', 'B', 'D', 'C', 'A2'],
        c_comp='arp16', prog=['1', '4', '6', '5'], b_prog=['17', '47', '37', '67'], d_prog=['1', '2', '1', '7'],
        d_lead='whistle',
        motif=['1:0.5 5:0.5 8:0.5 5:0.5 1:0.5 5:0.5 8:0.5 5:0.5 7:2 6:2', '4:1 6:1 8:1 9:1 8:4',
               '3:0.5 5:0.5 7:0.5 9:0.5 10:1 9:1 7:1 5:1 6:2', '5:2 4:2 1:4'],
        b_motif=['8:1 r:1 9:1 r:1 10:1 12:1 11:2', '10:6 r:2'],
        d_motif=['12:1 11:1 9:1 8:1 9:1 8:1 6:2', '5:2 6:2 8:4']),
    # Team Flare grunts: baroque violin over disco, G minor
    'flare': dict(
        key='G', mode='harmonic', bpm=164, lead='strings', lead_vol=104, lead_b='trumpet', comp=('pizz', 'arp16'),
        bass=('fretless', 'disco'), drums='disco', b_drums='rock', counter='oboe', pad='church', pad_vol=50,
        prog=['1', '4', '7', '3', '6', '2', '5', '5'], b_prog=['6', '3', '4', '5'],
        motif=['5:0.5 4:0.5 5:0.5 8:0.5 7:0.5 8:0.5 5:0.5 3:0.5 4:2 r:2',
               '3:0.5 2:0.5 3:0.5 5:0.5 4:0.5 3:0.5 2:0.5 1:0.5 #7:4',
               '1:1 2:1 3:1 5:1 8:1 7:1 6:1 5:1', '4:2 3:2 2:2 r:2'],
        b_motif=['8:3 7:1 6:2 5:2', '#7:6 r:2']),
    # Team Flare scientists and admins: a cold harpsichord-like waltz in E minor
    'flare_admin': dict(
        key='E', mode='harmonic', meter='3/4', bpm=176, lead='pizz', lead_vol=104, lead_b='strings',
        comp=('harp', 'oompah'), bass=('fretless', 'waltz'), drums='fastwaltz', counter='oboe', extra='bell',
        prog=['1', '4', '5', '1', '6', '2', '5', '5'], b_prog=['6', '3', '4', '5'],
        motif=['8:1 7:1 6:1 5:1 4:1 3:1', '2:2 #7:2 1:2', '3:1 4:1 5:2 8:2', '7:4 #7:2'],
        b_motif=['10:2 9:2 8:2', '#7:4 r:2']),
    # Lysandre: a burning palace, church organ and metal in F sharp phrygian dominant
    'flare_boss': dict(
        key='F#', mode='phrydom', bpm=152, lead='church', lead_b='guitar', comp=('riff', 'power_sync'),
        bass=('synth', 'pedal8'), drums='metal', b_drums='halftime', pad='choir', counter='strings',
        form=['A', 'B', 'D', 'A2'], prog=['1', '2', '6', '7'], b_prog=['4', '6', '2', '1'],
        d_prog=['1', '2', '1', '2'], d_lead='guitar',
        motif=['1:1 3:1 5:1 3:1 2:2 1:2', '7:2 1:2 2:2 3:2', '5:1 6:1 8:1 6:1 5:2 3:2', '2:6 r:2'],
        b_motif=['8:2 9:2 10:2 9:2', '8:6 r:2'],
        d_motif=['8:0.5 9:0.5 10:0.5 9:0.5 8:0.5 7:0.5 6:0.5 5:0.5 6:2 5:2', '3:2 2:2 1:4']),
    # Team Skull grunts: half-time hip-hop with hi-hat rolls and a whistle, C sharp phrygian
    'skull': dict(
        key='C#', mode='phrygian', bpm=170, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('acid', 'half'),
        drums='trap', perc=('clap', 'clap'), chip='sq1', counter='whistle', pad='organ', pad_vol=46,
        b_comp='power_sync', prog=['1', '7', '1', '2'], b_prog=['6', '7', '1', '1'],
        motif=['1:1 r:1 1:1 2:1 r:1 1:1 7:2', '1:1 r:1 3:1 2:1 r:1 1:1 r:2', '5:1 r:1 5:1 6:1 r:1 5:1 4:2',
               '3:1 2:1 1:2 r:4'],
        b_motif=['8:1 r:1 7:1 5:1 r:1 4:1 3:2', '2:6 r:2']),
    # Plumeria: the big sister, a heavy groove with a bass solo, B minor
    'skull_admin': dict(
        key='B', mode='aeolian', bpm=160, lead='overdrive', lead_b='trumpet', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='trap', b_drums='halftime', perc=('clap', 'clap'), pad='organ', counter='horn',
        prog=['1', '6', '7', '1'], b_prog=['4', '5', '6', '7'],
        motif=['1:1 3:1 r:1 4:1 5:2 r:2', '3:1 1:1 r:1 7:1 1:4', '5:1 6:1 r:1 8:1 7:2 5:2', '4:2 3:2 1:4'],
        b_motif=['8:2 7:2 5:2 4:2', '3:6 r:2']),
    # Guzma: destruction in human form, metal with rap-rock grooves, A phrygian
    'skull_boss': dict(
        key='A', mode='phrygian', bpm=180, lead='guitar', comp=('riff', 'power8'), bass=('synth', 'pedal8'),
        drums='metal', b_drums='trap', d_drums='blast', perc=('clap', 'clap'), pad='organ', counter='trumpet',
        form=['A', 'B', 'D', 'A2'], prog=['1', '2', '1', '7'], b_prog=['6', '7', '1', '5d'],
        d_prog=['1', 'b2M', '7', '1'],
        motif=['1:1 1:1 2:1 1:1 r:1 b5:1 4:2', '1:1 1:1 2:1 3:1 r:1 2:1 1:2', '8:2 9:2 b12:2 11:2', '8:6 r:2'],
        b_motif=['5:1 4:1 2:1 1:1 r:2 1:2', '2:6 r:2'],
        d_motif=['8:0.5 7:0.5 6:0.5 5:0.5 b5:1 4:1 2:2 1:2', '7:2 1:2 2:4']),
    # Team Yell grunts: a football terrace chant over punk, D mixolydian
    'yell': dict(
        key='D', mode='mixolydian', bpm=186, lead='overdrive', comp=('riff', 'power8'), bass=('synth', 'octave8'),
        drums='punk', perc=('clap', 'clap'), chip='sq1', counter='trumpet', pad='organ', pad_vol=46,
        prog=['1', '7', '4', '1'], b_prog=['4', '5', '7', '1'],
        motif=['8:1 8:1 8:1 r:1 7:1 8:1 9:2', '8:1 7:1 5:1 r:1 4:1 5:1 3:2', '5:1 5:1 6:1 7:1 8:2 7:2', '8:6 r:2'],
        b_motif=['3:1 3:1 4:1 5:1 7:2 5:2', '8:6 r:2']),
    # Team Yell captains: louder, faster, a ska break, G mixolydian
    'yell_admin': dict(
        key='G', mode='mixolydian', bpm=192, lead='trumpet', lead_b='overdrive', comp=('organ', 'skank'),
        bass=('fretless', 'walking'), drums='punk', b_drums='rock', perc=('clap', 'clap'), counter='strings', chip='sq2',
        prog=['1', '4', '7', '4'], b_prog=['6', '7', '1', '1'],
        motif=['5:1 8:1 r:1 8:1 7:1 5:1 7:2', '8:1 9:1 r:1 8:1 7:1 5:1 4:2', '3:1 5:1 7:1 8:1 9:2 10:2', '8:6 r:2'],
        b_motif=['10:1 9:1 8:1 7:1 8:2 5:2', '7:6 r:2']),
    # Piers: the frontman of Spikemuth, punk rock ballad turning to full speed, E minor
    'yell_boss': dict(
        key='E', mode='aeolian', bpm=176, lead='overdrive', lead_b='voice', comp=('riff', 'power8'),
        bass=('synth', 'octave8'), drums='punk', b_drums='halftime', d_drums='rock', pad='organ', counter='horn',
        perc=('clap', 'clap'), form=['A', 'B', 'D', 'A2'], prog=['1', '6', '3', '7'], b_prog=['4', '1', '5', '6'],
        d_prog=['4', '5', '6', '6'], d_lead='guitar',
        motif=['5:1 5:1 6:1 5:1 r:1 3:1 5:2', '4:1 3:1 2:1 1:1 r:2 7:2', '8:1 8:1 9:1 10:1 r:1 9:1 8:2', '7:6 r:2'],
        b_motif=['3:3 4:1 5:2 3:2', '2:6 r:2'],
        d_motif=['8:1 10:1 12:2 11:1 10:1 8:2', '9:6 r:2']),
    # the Aether Foundation: clean white drum and bass, piano and harp, E lydian
    'aether': dict(
        key='E', mode='lydian', bpm=174, lead='piano', lead_b='strings', comp=('harp', 'arp16'),
        bass=('synth', 'octave8'), drums='dnb', perc=('ridebell', 'ridebell'), counter='flute', chip='sq2',
        prog=['1', '2', '6', '5'], b_prog=['4', '2', '3', '5'],
        motif=['5:1 6:1 8:1 9:2 8:1 6:1 5:1', '4:2 3:1 2:1 1:4', '3:1 5:1 7:1 9:2 8:1 7:1 5:1', '6:6 r:2'],
        b_motif=['12:3 11:1 9:2 8:2', '6:2 5:2 3:4']),
    # Faba: a vain, nervous little march, bassoon-like tuba and pizzicato, B flat major
    'aether_admin': dict(
        key='Bb', mode='major', bpm=166, lead='oboe', lead_b='trumpet', comp=('pizz', 'arp8'), bass=('tuba', 'half'),
        drums='march', b_drums='rock', counter='xylo', extra='timp',
        prog=['1', '5', '1', '5', '4', '1', '2', '5'], b_prog=['6', '3', '4', '5'],
        motif=['1:1 3:1 5:1 #4:1 5:2 r:2', '4:1 2:1 7:1 2:1 1:2 r:2', '3:1 5:1 8:1 7:1 6:1 5:1 #4:1 5:1', '2:6 r:2'],
        b_motif=['8:1 7:1 6:1 5:1 #4:2 5:2', '1:6 r:2']),
    # Lusamine: an eerie, beautiful waltz turning violent, D minor
    'aether_boss': dict(
        key='D', mode='harmonic', meter='3/4', bpm=184, lead='voice', lead_b='strings', comp=('harp', 'oompah'),
        bass=('fretless', 'waltz'), drums='fastwaltz', counter='bell', chip='sq2', pad='choir',
        form=['A', 'B', 'C', 'A2'], c_comp='tremolo', prog=['1', '6', '4', '5', '1', '6', '2', '5'],
        b_prog=['6', '3', '4', '5'],
        motif=['8:2 7:1 6:1 5:2', '4:3 3:1 2:2', '3:1 5:1 8:2 #7:2', '8:4 5:2'],
        b_motif=['10:2 9:2 8:2', '#7:4 5:2']),
    # Macro Cosmos staff: corporate funk in F dorian
    'cosmos': dict(
        key='F', mode='dorian', bpm=126, lead='trumpet', comp=('epiano', 'ep_sync'), bass=('slap', 'slap'),
        drums='disco', perc=('clap', 'clap'), counter='strings', chip='sq2',
        prog=['17', '47', '17', '57'], b_prog=['37', '47', '57', '67'],
        motif=['5:1 r:1 5:1 7:1 r:1 8:1 7:2', '5:1 4:1 3:1 1:1 r:2 3:2', '4:1 5:1 7:1 8:1 9:2 8:1 7:1', '5:6 r:2'],
        b_motif=['8:1 7:1 5:1 4:1 5:2 7:2', '8:6 r:2']),
    # Oleana: efficient and cold, a ticking clock of strings and synth, C minor
    'cosmos_admin': dict(
        key='C', mode='aeolian', bpm=150, lead='strings', lead_b='epiano', comp=('pizz', 'arp16'),
        bass=('synth', 'pedal8'), drums='industrial', b_drums='disco', counter='horn', pad='strings', pad_vol=46,
        perc=('ridebell', 'ridebell'), prog=['1', '4', '6', '5M'], b_prog=['6', '7', '1', '5M'],
        motif=['5:1 5:1 5:1 4:1 3:2 r:2', '4:1 4:1 4:1 3:1 2:2 r:2', '1:1 3:1 5:1 8:1 7:2 5:2', '#7:6 r:2'],
        b_motif=['8:2 7:2 6:2 5:2', '4:2 3:2 2:4']),
    # Chairman Rose: a corporate empire anthem in E flat major, brass and choir
    'cosmos_boss': dict(
        key='Eb', mode='major', bpm=150, lead='trumpet', lead_b='strings', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='march', d_drums='metal', pad='choir', counter='horn',
        perc=('clap', 'clap'), form=['A', 'B', 'D', 'A2'], prog=['1', '6', '4', '5'],
        b_prog=['2', '5', '1', '6', '2', '5', '3', '5'], d_prog=['6', '5', '4', '5'], d_lead='guitar',
        motif=['1:2 3:2 5:3 4:1', '3:2 2:2 1:2 5:2', '6:2 5:1 6:1 8:2 9:2', '8:6 r:2'],
        b_motif=['10:2 9:2 8:3 7:1', '6:6 r:2'],
        d_motif=['5:1 8:1 9:1 10:1 12:2 10:2', '9:2 8:2 6:4']),
    # Team Licht grunts: bright and cold, F sharp lydian drum and bass with ride bell
    'licht': dict(
        key='F#', mode='lydian', bpm=168, lead='flute', comp=('piano', 'arp16'), bass=('synth', 'octave8'),
        drums='dnb', perc=('ridebell', 'ridebell'), counter='bell', chip='sq2', prog=['1', '2', '1', '7'],
        b_prog=['6', '2', '5', '1'],
        motif=['5:1 8:1 9:1 10:1 11:2 10:2', '9:1 8:1 6:1 5:1 6:4', '3:1 5:1 8:1 9:1 10:2 8:2', '9:6 r:2'],
        b_motif=['12:2 11:2 10:2 8:2', '9:6 r:2']),
    # Team Licht admins: a crystalline choir over halftime drums, D dorian
    'licht_admin': dict(
        key='D', mode='dorian', bpm=152, lead='choir', lead_b='flute', comp=('glock', 'arp8'),
        bass=('fretless', 'octave8'), drums='halftime', b_drums='dnb', pad='strings', counter='horn', extra='bell',
        prog=['1', '4', '1', '7'], b_prog=['3', '4', '5', '5'],
        motif=['1:2 3:2 5:2 6:2', '5:4 4:2 3:2', '5:2 6:2 8:2 10:2', '9:6 r:2'],
        b_motif=['8:2 7:2 6:2 5:2', '4:6 r:2']),
    # Team Licht leader: a hymn of blinding light turned to metal, A dorian with a solo
    'licht_boss': dict(
        key='A', mode='dorian', bpm=160, lead='church', lead_b='guitar', comp=('riff', 'power8'),
        bass=('synth', 'pedal8'), drums='metal', b_drums='halftime', d_drums='blast', pad='choir', counter='horn',
        form=['A', 'B', 'D', 'A2'], prog=['1', '4', '7', '1'], b_prog=['3', '7', '4', '5M'],
        d_prog=['1', '2', '4', '5M'], d_lead='guitar',
        motif=['5:2 6:2 8:2 7:2', '6:4 4:2 3:2', '1:2 3:2 5:2 7:2', '8:6 r:2'],
        b_motif=['10:2 9:2 8:2 6:2', '7:6 r:2'],
        d_motif=['8:0.5 9:0.5 10:0.5 11:0.5 12:1 11:1 10:2 9:2', '8:2 6:2 5:4']),
    # Team Eternity grunts: gothic techno in A phrygian, organ and acid bass
    'eternity': dict(
        key='A', mode='phrygian', bpm=162, lead='sq1', lead_vol=60, chip='sq2', comp=('organ', 'restrike'),
        bass=('acid', 'acid16'), drums='industrial', perc=('clap', 'clap'), pad='choir', counter='strings',
        prog=['1', '2', '7', '1'], b_prog=['6', '7', '4', '2'],
        motif=['8:1 7:1 8:1 r:1 5:1 6:1 5:2', '4:1 3:1 2:1 r:1 1:1 2:1 1:2', '5:1 6:1 8:1 9:1 10:2 9:2',
               '8:2 7:2 8:4'],
        b_motif=['5:3 6:1 5:2 4:2', '2:6 r:2']),
    # Team Eternity admins: dark waltz of the forever night, F minor
    'eternity_admin': dict(
        key='F', mode='harmonic', meter='3/4', bpm=172, lead='church', lead_b='voice', comp=('strings', 'oompah'),
        bass=('fretless', 'waltz'), drums='fastwaltz', pad='choir', counter='horn', extra='bell',
        prog=['1', '4', '5', '1', '6', '4', '2', '5'], b_prog=['6', '7', '3', '5'],
        motif=['5:2 6:1 5:1 4:2', '3:4 #7:2', '1:1 3:1 5:2 8:2', '7:4 5:2'],
        b_motif=['8:2 7:2 6:2', '5:6']),
    # Team Eternity leader: choir metal in E minor with a blast-beat solo
    'eternity_boss': dict(
        key='E', mode='harmonic', bpm=166, lead='guitar', lead_b='voice', comp=('riff', 'gallop'),
        bass=('synth', 'gallop'), drums='metal', b_drums='halftime', d_drums='blast', pad='choir', counter='church',
        perc=('taiko', 'taiko'), form=['A', 'B', 'D', 'C', 'A2'], prog=['1', '6', '4', '5'],
        b_prog=['1', '5', '6', '3'], d_prog=['6', '7', '1', '5'],
        motif=['5:1 4:1 3:1 5:1 8:2 7:2', '6:2 5:1 4:1 #7:4', '1:1 3:1 5:1 8:1 9:2 8:1 #7:1', '8:6 r:2'],
        b_motif=['10:4 9:2 8:2', '#7:6 r:2'],
        d_motif=['8:0.5 #7:0.5 8:0.5 9:0.5 10:1 9:1 8:2 6:2', '5:2 #7:2 8:4']),

    # ================================================================ champions and guests
    # Cynthia: piano and strings over drum and bass, C sharp minor
    'cynthia': dict(
        key='C#', mode='harmonic', bpm=154, lead='piano', lead_b='strings', comp=('strings', 'tremolo'),
        bass=('fretless', 'octave8'), drums='dnb', b_drums='halftime', pad='choir', counter='horn',
        arp=('harp', 'arp16'), form=['A', 'B', 'C', 'A2'], prog=['1', '4', '6', '5'], b_prog=['6', '7', '3', '5M'],
        motif=['8:1 #7:1 8:1 5:1 6:2 5:2', '4:1 3:1 2:1 3:1 #7:4', '5:1 6:1 8:1 9:1 10:2 9:2', '8:6 r:2'],
        b_motif=['10:3 9:1 8:2 6:2', '5:6 r:2']),
    # Leon: the unbeaten Champion, a stadium rock anthem in B flat lydian
    'leon': dict(
        key='Bb', mode='lydian', bpm=166, lead='trumpet', lead_b='guitar', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='disco', d_drums='metal', pad='choir', counter='strings',
        perc=('clap', 'clap'), form=['A', 'B', 'D', 'A2'], prog=['1', '2', '5', '1'], b_prog=['6', '5', '2', '5'],
        d_prog=['1', '2', '6', '5'], d_lead='guitar',
        motif=['1:1 3:1 5:2 4:2 3:2', '2:3 3:1 5:4', '6:1 8:1 9:2 10:2 11:2', '12:6 r:2'],
        b_motif=['10:2 12:2 11:2 9:2', '8:6 r:2'],
        d_motif=['8:1 9:1 10:1 11:1 12:2 10:2', '11:2 12:2 13:4']),
    # Diantha: Kalos elegance, a fast waltz in B flat
    'diantha': dict(
        key='Bb', mode='major', meter='3/4', bpm=186, lead='strings', lead_b='flute', comp=('harp', 'oompah'),
        bass=('fretless', 'waltz'), drums='fastwaltz', pad='choir', counter='oboe', extra='bell',
        prog=['1', '3', '6', '4', '2', '5', '1', '5'], b_prog=['4', '5', '6', '5'],
        motif=['3:2 5:2 8:1 7:1', '6:4 5:2', '4:1 5:1 6:2 9:2', '8:4 7:2'],
        b_motif=['10:2 9:1 8:1 6:2', '5:6']),
    # Alder: folk and drums in 12/8, E dorian
    'alder': dict(
        key='E', mode='dorian', meter='12/8', bpm=126, lead='flute', lead_b='whistle', comp=('nylon', 'six8'),
        bass=('fretless', 'six8'), drums='gallop68', perc=('conga', 'conga'), counter='horn',
        prog=['1', '7', '4', '1'], b_prog=['3', '4', '7', '1'],
        motif=['5:2 6:1 8:3 7:2 6:1 5:3', '4:2 3:1 2:3 1:6', '1:2 3:1 5:3 6:2 7:1 8:3', '7:3 5:3 4:6'],
        b_motif=['8:3 9:3 10:3 8:3', '7:9 r:3']),
    # Mustard: the dojo, shakuhachi, koto and taiko in A minor
    'mustard': dict(
        key='A', mode='aeolian', bpm=166, lead='shaku', lead_b='koto', comp=('koto', 'pluck'),
        bass=('fretless', 'pedal8'), drums='tribal', b_drums='rock', perc=('taiko', 'taiko'), counter='flute',
        prog=['1', '6', '7', '1'], b_prog=['4', '5', '6', '7'],
        motif=['5:1 4:1 3:1 1:1 3:2 4:2', '5:1 7:1 8:2 r:1 7:1 5:2', '3:1 4:1 5:1 7:1 8:2 7:2', '5:6 r:2'],
        b_motif=['8:3 7:1 5:2 4:2', '3:6 r:2']),
    # Zinnia: the Draconid legend, B phrygian dominant, a voice, taiko and choir
    'zinnia': dict(
        key='B', mode='phrydom', bpm=166, lead='voice', lead_b='flute', comp=('strings', 'tremolo'),
        bass=('synth', 'gallop'), drums='tribal', b_drums='metal', perc=('taiko', 'taiko'), pad='choir', counter='horn',
        prog=['1', '2', '7', '1'], b_prog=['4', '6', '2', '1'],
        motif=['5:2 4:1 3:1 2:2 1:2', '2:1 3:1 4:1 3:1 2:4', '5:2 6:1 8:1 9:2 8:2', '6:2 5:2 3:4'],
        b_motif=['8:3 9:1 10:2 9:2', '8:6 r:2']),
    # ================================================================ raids and totems
    # raids: a colossus in D minor that never stops marching; choir, taiko, horns and a guitar bridge
    'raid': dict(
        key='D', mode='harmonic', bpm=146, lead='horn', lead_b='trumpet', comp=('strings', 'tremolo'),
        bass=('synth', 'gallop'), drums='tribal', b_drums='rock', d_drums='metal', perc=('taiko', 'taiko'), pad='choir',
        counter='trumpet', form=['A', 'B', 'D', 'C', 'A2'], c_comp='pluck', d_comp='tremolo', d_lead='guitar',
        prog=['1', '6', '4', '5'], b_prog=['6', '7', '1', '5'], d_prog=['4', '1', '6', '5'],
        motif=['1:1.5 1:0.5 5:2 4:1 3:1 4:2', '6:3 5:1 4:4', '8:1.5 8:0.5 7:2 6:1 5:1 4:2', '5:3 #7:1 8:4'],
        b_motif=['10:3 9:1 8:2 5:2', '6:2 8:2 7:4'],
        d_motif=['4:0.5 6:0.5 8:0.5 11:0.5 10:2 8:1 6:1 8:2', '9:2 7:2 5:4']),
    # Mega raids: the stone awakens; a racing F sharp minor with a guitar lead and a bell
    'raid_mega': dict(
        key='F#', mode='aeolian', bpm=172, lead='guitar', lead_b='strings', comp=('riff', 'gallop'),
        bass=('synth', 'octave8'), drums='metal', b_drums='dnb', d_drums='halftime', pad='choir', counter='horn',
        extra='bell', form=['A', 'B', 'D', 'A2'], prog=['1', '6', '3', '7'], b_prog=['4', '6', '7', '5M'],
        d_prog=['6', '7', '1', '1'], d_lead='voice', d_comp='tremolo',
        motif=['5:1 8:2 7:1 8:1 9:1 10:2', '10:1 9:1 8:1 6:1 8:4', '5:1 10:2 9:1 8:1 7:1 5:2', '7:1.5 9:1.5 7:1 9:4'],
        b_motif=['8:2 11:3 10:1 9:2', '8:1 9:1 10:2 7:4'],
        d_motif=['3:4 8:4', '7:2 9:2 8:4']),
    # Tera raids: light in a thousand facets; glass and harp over drum and bass, A lydian
    'raid_tera': dict(
        key='A', mode='lydian', bpm=164, lead='glock', lead_vol=92, lead_b='strings', comp=('harp', 'arp16'),
        bass=('synth', 'octave8'), drums='dnb', b_drums='trap', pad='choir', counter='flute', extra='bell',
        form=['A', 'B', 'C', 'A2'], c_comp='pluck', prog=['1', '2', '6', '3'], b_prog=['4d', '5', '6', '2'],
        motif=['8:1 12:1 11:1 9:1 10:2 5:2', '6:1 9:1 11:2 9:4', '10:1 12:1 13:1 12:1 10:2 8:2', '7:3 9:1 10:4'],
        b_motif=['11:3 10:1 9:2 11:2', '12:3 9:1 10:4']),
    # Dynamax raids: a stadium full of people; claps, brass and slap bass in B flat minor
    'raid_dynamax': dict(
        key='Bb', mode='dorian', bpm=140, lead='trumpet', lead_b='organ', comp=('riff', 'power_sync'),
        bass=('slap', 'slap'), drums='rock', b_drums='march', d_drums='halftime', perc=('clap', 'clap'), pad='choir',
        counter='horn', form=['A', 'B', 'D', 'A2'], prog=['1', '4', '1', '7'], b_prog=['3', '4', '7', '1'],
        d_prog=['1', '3', '4', '4'], d_lead='overdrive', d_comp='tremolo',
        motif=['1:1 1:1 r:1 3:1 5:2 r:2', '6:1 5:1 r:1 4:1 6:2 r:2', '8:1 8:1 r:1 7:1 5:2 3:2', '4:1 3:1 2:2 7:2 r:2'],
        b_motif=['10:2 9:1 7:1 10:4', '11:2 10:1 8:1 9:4'],
        d_motif=['8:3 10:1 12:4', '11:2 10:2 8:4']),
    # primal raids: older than the continents; slow, enormous, C phrygian dominant
    'raid_primal': dict(
        key='C', mode='phrydom', bpm=118, lead='horn', lead_b='church', comp=('strings', 'tremolo'),
        bass=('tuba', 'pedal8'), drums='tribal', b_drums='halftime', d_drums='metal', perc=('taiko', 'taiko'),
        pad='choir', counter='tuba', extra='bell', form=['A', 'C', 'B', 'D', 'A2'], c_comp='pluck',
        prog=['1', '2', '1', '7'], b_prog=['4', '1', '2', '1'], d_prog=['1', '2', '4', '2'], d_lead='trumpet',
        motif=['1:3 2:1 3:4', '2:3 4:1 6:4', '5:3 6:1 8:2 5:2', '4:2 2:2 1:4'],
        b_motif=['8:4 6:2 5:2', '8:2 9:2 8:4'],
        d_motif=['5:1 6:1 5:1 3:1 5:2 8:2', '9:2 8:1 6:1 9:4']),
    # the last phase of a raid: everything at once, E minor at full speed
    'raid_final': dict(
        key='E', mode='harmonic', bpm=184, lead='strings', lead_vol=104, lead_b='trumpet', comp=('riff', 'power8'),
        bass=('synth', 'gallop'), drums='blast', b_drums='metal', d_drums='punk', pad='choir', counter='horn',
        extra='bell', form=['A', 'B', 'D', 'A2'], prog=['1', '4', '6', '5'], b_prog=['6', '7', '1', '5M'],
        d_prog=['4', '1', '5', '1'], d_lead='guitar',
        motif=['8:1 7:1 8:1 5:1 8:2 10:2', '11:1 10:1 8:1 6:1 8:4', '10:1 9:1 10:1 8:1 13:2 10:2', '9:2 7:2 12:4'],
        b_motif=['13:2 12:1 10:1 8:4', '9:1 10:1 11:2 14:4'],
        d_motif=['11:0.5 10:0.5 8:0.5 6:0.5 4:1 6:1 8:2 11:2', '10:1 8:1 5:2 8:4']),
    # totems: a ritual by night in C sharp minor; gamelan, taiko and a voice that calls, the band answers
    'totem': dict(
        key='C#', mode='hungarian', bpm=158, lead='shaku', lead_b='voice', comp=('gamelan', 'arp8'),
        bass=('fretless', 'pedal8'), drums='tribal', b_drums='dnb', d_drums='metal', perc=('taiko', 'taiko'),
        pad='choir', counter='strings', form=['A', 'B', 'D', 'C', 'A2'], c_comp='pluck',
        prog=['1', '1', '6', '5M'], b_prog=['6', '1', '6', '5M'], d_prog=['1', '6', '1', '5M'], d_lead='guitar',
        d_comp='arp16',
        motif=['5:1 r:1 5:1 6:1 5:1 4:1 3:2', '1:1 r:1 3:1 4:1 5:4', '8:1 r:1 8:1 7:1 6:1 5:1 6:2', '5:2 4:1 5:1 2:4'],
        b_motif=['8:4 10:2 8:2', '10:1 9:1 8:2 5:4'],
        d_motif=['1:1 3:1 5:1 8:1 7:1 8:1 5:2', '6:1 8:1 10:2 9:4']),
    # totems of jungle and fire: congas, flute and heat, G dorian in twelve
    'totem_wild': dict(
        key='G', mode='dorian', meter='12/8', bpm=138, lead='flute', lead_b='horn', comp=('xylo', 'arp8'),
        bass=('fretless', 'six8'), drums='gallop68', perc=('conga', 'conga'), pad='choir', counter='trumpet',
        prog=['1', '4', '1', '7'], b_prog=['3', '4', '6d', '5M'],
        motif=['5:1 7:1 8:1 5:3 4:1 3:1 1:1 3:3', '4:2 6:1 8:3 6:2 4:1 6:3', '8:1 9:1 10:1 8:3 7:1 5:1 4:1 5:3', '4:2 2:1 7:3 9:6'],
        b_motif=['10:6 9:3 7:3', '8:3 11:3 10:6']),
    # totems of sea and ice: the deep is slow, then it pulls; E flat minor, harp and choir
    'totem_deep': dict(
        key='Eb', mode='aeolian', bpm=150, lead='oboe', lead_b='strings', comp=('harp', 'arp16'),
        bass=('fretless', 'half'), drums='halftime', b_drums='dnb', d_drums='tribal', perc=('taiko', 'taiko'),
        pad='choir', counter='glock', extra='bell', form=['A', 'B', 'D', 'A2'], prog=['1', '3', '6', '4'],
        b_prog=['6', '7', '5', '1'], d_prog=['4', '1', '7', '5M'], d_lead='voice', d_comp='tremolo',
        motif=['5:3 3:1 5:2 8:2', '7:3 5:1 7:4', '8:3 6:1 10:2 8:2', '6:1 5:1 4:2 1:4'],
        b_motif=['8:1 10:1 13:2 12:2 10:2', '11:2 9:2 7:4'],
        d_motif=['8:4 6:4', '5:2 8:2 10:4']),
    # totems of the storm: sparks in B minor; acid bass, square waves and thunder drums
    'totem_storm': dict(
        key='B', mode='aeolian', bpm=174, lead='sq1', lead_vol=66, lead_b='trumpet', comp=('riff', 'power_sync'),
        bass=('acid', 'acid16'), drums='dnb', b_drums='punk', d_drums='halftime', perc=('taiko', 'taiko'), pad='choir',
        counter='strings', chip='sq2', form=['A', 'B', 'D', 'A2'], prog=['1', '7', '6', '7'], b_prog=['4', '7', '3', '5M'],
        d_prog=['6', '6', '7', '7'], d_lead='horn',
        motif=['8:0.5 8:0.5 5:1 8:1 9:1 10:2 8:2', '9:0.5 9:0.5 7:1 9:1 11:1 9:4', '10:0.5 10:0.5 8:1 10:1 11:1 13:2 10:2', '11:1 9:1 7:2 9:4'],
        b_motif=['11:3 10:1 8:2 6:2', '9:2 11:2 7:4'],
        d_motif=['8:3 6:1 10:4', '9:3 7:1 11:4']),
    # a totem in its last stand: the ritual breaks loose, C sharp minor, twice as angry
    'totem_final': dict(
        key='C#', mode='harmonic', bpm=182, lead='guitar', lead_b='voice', comp=('strings', 'tremolo'),
        bass=('synth', 'octave8'), drums='metal', b_drums='blast', d_drums='tribal', perc=('taiko', 'taiko'),
        pad='choir', counter='shaku', form=['A', 'B', 'D', 'A2'], prog=['1', '6', '4', '5'],
        b_prog=['6', '7', '1', '5M'], d_prog=['1', '4', '1', '5M'], d_lead='shaku', d_comp='arp16',
        motif=['8:1 5:1 8:1 9:1 10:1 9:1 8:2', '6:1 8:1 10:1 8:1 6:4', '11:1 8:1 11:1 10:1 8:1 6:1 8:2', '9:2 11:1 9:1 7:4'],
        b_motif=['10:3 8:1 13:4', '11:2 9:2 7:4'],
        d_motif=['5:1 r:1 5:1 6:1 5:1 4:1 3:2', '4:1 6:1 8:2 6:4']),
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
        key='Eb', mode='major', meter='3/4', bpm=108, lead='flute', comp=('harp', 'arp8'), bass=('fretless', 'waltz'),
        drums='waltz', prog=['1', '6', '4', '5'], b_prog=['4', '5', '1', '1'],
        motif=['5:2 3:1 5:1 8:2', '7:3 6:3', '4:1 5:1 6:2 5:2', '3:6'],
        b_motif=['8:3 7:3', '5:6']),
}
