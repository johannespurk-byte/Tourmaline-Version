
# ------------------------------------------------------------------ each theme its own sound
# Every theme gets a B part (a bridge with its own melody and lead instrument) and its own mix of
# drum style, bass figure, arpeggio and brass rhythm. The loop is: A, B, then A again with
# everything (harmony voice, choir, more drums).
ARRANGEMENTS = {
    'mus_tm_vs_trainer': dict(
        drums='rock', b_drums='march', bass='eighth', arp_style='up', stabs='offbeat', b_lead='strings',
        b_chords=['Bb', 'C', 'Am', 'Dm', 'Bb', 'C', 'E', 'A'],
        b_mel=['F5:3 G5:1 A5:2 Bb5:2', 'G5:3 E5:1 C5:2 E5:2', 'A5:2 C6:2 E6:2 C6:2', 'D6:4 A5:2 F5:2',
               'Bb5:2 D6:2 F6:2 D6:1 Bb5:1', 'C6:2 E6:2 G6:2 E6:2', 'G#5:2 B5:2 E6:2 D6:2', 'C#6:4 E6:2 A6:2']),
    'mus_tm_vs_ace': dict(
        drums='drive', b_drums='break', bass='gallop', arp_style='down', stabs='push', b_lead='trumpet',
        b_chords=['C', 'D', 'Bm', 'Em', 'C', 'D', 'F#', 'B'],
        b_mel=['E5:2 G5:2 C6:2 B5:1 A5:1', 'F#5:2 A5:2 D6:2 C6:1 A5:1', 'B5:3 F#5:1 D5:2 F#5:2', 'G5:4 E5:2 B4:2',
               'C6:2 E6:2 G6:2 E6:2', 'D6:2 F#6:2 A6:2 F#6:2', 'F#6:3 E6:1 C#6:2 A#5:2', 'B5:4 D#6:2 F#6:2']),
    'mus_tm_vs_wild': dict(
        drums='break', b_drums='tribal', bass='octave', arp_style='updown', stabs='offbeat', b_lead='flute',
        b_chords=['F', 'G', 'Em', 'Am', 'F', 'G', 'Bb', 'E'],
        b_mel=['A5:1 C6:1 F6:2 E6:1 C6:1 A5:2', 'B5:1 D6:1 G6:2 F6:1 D6:1 B5:2', 'G5:2 B5:2 E6:2 B5:2', 'C6:4 A5:2 E5:2',
               'F5:1 A5:1 C6:1 F6:1 A6:2 F6:2', 'G5:1 B5:1 D6:1 G6:1 B6:2 G6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'E6:2 G#6:2 B6:2 G#6:2']),
    'mus_tm_vs_raid': dict(
        drums='epic', b_drums='tribal', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='horn',
        b_chords=['Ab', 'Bb', 'Gm', 'Cm', 'Ab', 'Bb', 'Db', 'G'],
        b_mel=['Eb5:3 C5:1 Ab5:2 C6:2', 'D6:3 Bb5:1 F5:2 D5:2', 'G5:2 Bb5:2 D6:2 Bb5:2', 'C6:4 G5:2 Eb5:2',
               'Ab5:2 C6:2 Eb6:2 C6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'Db6:3 F6:1 Ab6:2 F6:2', 'G6:4 D6:2 B5:2']),
    'mus_tm_vs_gym_leader': dict(
        drums='drive', b_drums='march', bass='gallop', arp_style='updown', stabs='charleston', b_lead='horn',
        b_chords=['Eb', 'F', 'Dm', 'Gm', 'Eb', 'F', 'A', 'D'],
        b_mel=['G5:2 Bb5:2 Eb6:2 D6:1 C6:1', 'C6:3 A5:1 F5:2 A5:2', 'D6:2 F6:2 A6:2 F6:2', 'G6:4 D6:2 Bb5:2',
               'Eb6:2 G6:2 Bb6:2 G6:2', 'F6:2 A6:2 C7:2 A6:2', 'A6:2 E6:2 C#6:2 E6:2', 'F#6:4 A6:2 D7:2']),
    'mus_tm_vs_elite_four': dict(
        drums='break', b_drums='epic', bass='sixteenth', arp_style='down', stabs='push', b_lead='choir',
        b_chords=['Db', 'Eb', 'Cm', 'Fm', 'Db', 'Eb', 'G', 'C'],
        b_mel=['F5:2 Ab5:2 Db6:2 C6:1 Ab5:1', 'G5:2 Bb5:2 Eb6:2 Bb5:2', 'C6:3 G5:1 Eb5:2 G5:2', 'F5:4 Ab5:2 C6:2',
               'Db6:2 F6:2 Ab6:2 F6:2', 'Eb6:2 G6:2 Bb6:2 G6:2', 'B5:2 D6:2 G6:2 D6:2', 'E6:4 G6:2 C7:2']),
    'mus_tm_vs_champion': dict(
        drums='drive', b_drums='blast', bass='gallop', arp_style='up', stabs='offbeat', b_lead='strings',
        b_chords=['G', 'A', 'F#m', 'Bm', 'G', 'A', 'C', 'A7'],
        b_mel=['B5:2 D6:2 G6:2 F#6:1 E6:1', 'E6:3 C#6:1 A5:2 C#6:2', 'F#6:2 C#6:2 A5:2 C#6:2', 'D6:4 B5:2 F#5:2',
               'G5:2 B5:2 D6:2 G6:2', 'A6:3 G6:1 E6:2 C#6:2', 'C6:2 E6:2 G6:2 E6:2', 'E6:2 G6:2 C#7:2 A6:2']),
    'mus_tm_vs_rival': dict(
        drums='blast', b_drums='drive', bass='syncop', arp_style='up', stabs='charleston', b_lead='horn',
        b_chords=['G', 'A', 'D', 'F#m', 'G', 'A', 'C#', 'F#'],
        b_mel=['D5:2 G5:2 B5:2 A5:1 G5:1', 'E5:2 A5:2 C#6:2 A5:2', 'F#5:3 A5:1 D6:2 F#6:2', 'C#6:4 A5:2 F#5:2',
               'B5:2 D6:2 G6:2 D6:2', 'C#6:2 E6:2 A6:2 E6:2', 'G#6:2 F6:2 C#6:2 F6:2', 'F#6:4 C#6:2 A#5:2']),
    'mus_tm_vs_legendary': dict(
        drums='epic', b_drums='tribal', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['Bb', 'F', 'C', 'Dm', 'Bb', 'F', 'Gm', 'A'],
        b_mel=['D5:3 F5:1 Bb5:4', 'C6:3 A5:1 F5:4', 'E5:2 G5:2 C6:2 E6:2', 'D6:4 A5:4',
               'F6:3 D6:1 Bb5:4', 'A5:2 C6:2 F6:2 A6:2', 'G6:3 F6:1 D6:2 Bb5:2', 'A5:2 C#6:2 E6:2 A6:2']),
    'mus_tm_vs_mythical': dict(
        drums='shuffle', b_drums='break', bass='walking', arp_style='updown', stabs='offbeat', b_lead='xylo',
        b_chords=['Am', 'D', 'G', 'C', 'Am', 'B', 'Em', 'B7'],
        b_mel=['A5:1 C6:1 E6:1 A6:1 G6:2 E6:2', 'F#6:1 A6:1 F#6:1 D6:1 A5:2 F#5:2', 'G5:1 B5:1 D6:1 G6:1 F#6:2 D6:2', 'E6:2 C6:2 G5:4',
               'C6:1 E6:1 A6:2 G6:1 E6:1 C6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'E6:2 G6:2 B6:2 G6:2', 'A6:2 F#6:2 D#6:2 B5:2']),
    'mus_tm_vs_eternatus': dict(
        drums='epic', b_drums='blast', bass='sixteenth', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['Gb', 'Ab', 'Fm', 'Bbm', 'Gb', 'Ab', 'A', 'F'],
        b_mel=['Db6:2 Gb6:2 Bb6:2 Ab6:1 Gb6:1', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'F6:3 C6:1 Ab5:2 C6:2', 'Bb5:4 Db6:2 F6:2',
               'Gb6:3 F6:1 Db6:2 Bb5:2', 'Ab6:3 Gb6:1 Eb6:2 C6:2', 'A6:2 E6:2 C#6:2 E6:2', 'C7:4 A6:2 F6:2']),
    'mus_tm_vs_heroes': dict(
        drums='drive', b_drums='march', bass='gallop', arp_style='up', stabs='hits', b_lead='strings',
        b_chords=['Ab', 'Eb', 'Bb', 'Cm', 'Ab', 'Eb', 'F', 'G'],
        b_mel=['C6:2 Eb6:2 Ab6:2 G6:1 F6:1', 'G6:3 Eb6:1 Bb5:2 Eb6:2', 'F6:3 D6:1 Bb5:2 D6:2', 'Eb6:4 C6:2 G5:2',
               'Ab5:2 C6:2 Eb6:2 Ab6:2', 'G6:2 Bb6:2 Eb7:2 Bb6:2', 'A6:2 F6:2 C6:2 F6:2', 'G6:2 D6:2 B5:2 G5:2']),
    'mus_tm_vs_licht': dict(
        drums='rock', b_drums='shuffle', bass='eighth', arp_style='updown', stabs='offbeat', b_lead='flute',
        b_chords=['F', 'G', 'A', 'A', 'F', 'G', 'E', 'E7'],
        b_mel=['A5:2 C6:2 F6:2 E6:1 C6:1', 'B5:2 D6:2 G6:2 D6:2', 'C#6:2 E6:2 A6:2 E6:2', 'C#7:4 A6:4',
               'F6:2 A6:2 C7:2 A6:2', 'G6:2 B6:2 D7:2 B6:2', 'G#6:2 B6:2 E7:2 B6:2', 'D7:2 B6:2 G#6:2 E6:2'],
        ),
    'mus_tm_vs_licht_boss': dict(
        drums='epic', b_drums='march', bass='octave', arp_style='down', stabs='push', b_lead='strings',
        b_chords=['Cm', 'D', 'Gm', 'Eb', 'Cm', 'D', 'Eb', 'D'],
        b_mel=['C6:3 Eb6:1 G6:2 Eb6:2', 'D6:3 F#6:1 A6:2 F#6:2', 'G6:3 D6:1 Bb5:2 D6:2', 'Eb6:4 G6:2 Bb6:2',
               'C7:2 G6:2 Eb6:2 G6:2', 'A6:2 F#6:2 D6:2 F#6:2', 'G6:2 Bb6:2 Eb7:2 Bb6:2', 'A6:4 F#6:2 D6:2'],
        ),
    'mus_tm_vs_eternity': dict(
        drums='drive', b_drums='break', bass='sixteenth', arp_style='up', stabs='charleston', b_lead='horn',
        b_chords=['D', 'A', 'E', 'F#m', 'D', 'A', 'B', 'C#'],
        b_mel=['F#5:2 A5:2 D6:2 C#6:1 A5:1', 'E5:2 A5:2 C#6:2 E6:2', 'E6:3 B5:1 G#5:2 B5:2', 'A5:4 F#5:2 C#5:2',
               'D6:2 F#6:2 A6:2 F#6:2', 'C#6:2 E6:2 A6:2 E6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'F6:4 G#6:2 C#7:2']),
    'mus_tm_vs_eternity_boss': dict(
        drums='epic', b_drums='blast', bass='syncop', arp_style='pulse', stabs='push', b_lead='choir',
        b_chords=['A', 'B', 'E', 'C#m', 'A', 'B', 'C', 'G#'],
        b_mel=['C#5:2 E5:2 A5:2 G#5:1 E5:1', 'D#5:2 F#5:2 B5:2 F#5:2', 'E5:3 G#5:1 B5:2 E6:2', 'C#6:4 G#5:2 E5:2',
               'A5:2 C#6:2 E6:2 C#6:2', 'B5:2 D#6:2 F#6:2 D#6:2', 'C6:2 E6:2 G6:2 E6:2', 'G#6:4 D#6:2 C6:2']),
}
for _name, _arr in ARRANGEMENTS.items():
    BATTLE_THEMES[_name].update(_arr)

# ------------------------------------------------------------------ five new themes
BATTLE_THEMES.update({
    # Team Magma and Team Aqua grunts and admins: sneaky, chromatic E minor
    'mus_tm_vs_evil_team': dict(
        bpm=176, lead='sq1', lead_vol=58, counter_prog='horn', drums='break', b_drums='blast', bass='syncop',
        arp_style='down', stabs='charleston', arp='sq2', double='xylo', double_transpose=0, b_lead='trumpet',
        intro=['B', 'B7'],
        intro_mel=['B4:1 C5:1 B4:1 A#4:1 B4:1 F5:1 E5:1 D#5:1', 'B4:4 r:4'],
        chords=['Em', 'Em', 'C', 'B', 'Em', 'Em', 'Am', 'B',
                'C', 'D', 'Em', 'Em', 'Am', 'C', 'B', 'B7'],
        mel=['E5:1 E5:1 G5:1 E5:1 B5:2 A#5:1 B5:1', 'G5:2 F#5:1 E5:1 D#5:2 E5:2', 'C6:1 C6:1 B5:1 C6:1 E6:2 C6:2', 'B5:3 A5:1 F#5:2 D#5:2',
             'E5:1 E5:1 G5:1 E5:1 B5:2 E6:2', 'D6:1 E6:1 D6:1 B5:1 G5:2 E5:2', 'A5:1 C6:1 E6:1 A6:1 G6:2 E6:2', 'F#6:4 D#6:2 B5:2',
             'G6:2 E6:1 C6:1 G5:2 C6:2', 'F#6:2 D6:1 A5:1 F#5:2 A5:2', 'B5:2 G5:2 E5:2 G5:2', 'E6:6 r:2',
             'C6:2 E6:2 A6:2 G6:1 E6:1', 'G6:2 E6:2 C6:2 E6:2', 'D#6:2 F#6:2 B6:2 F#6:2', 'A6:2 F#6:2 D#6:2 B5:2'],
        b_chords=['Am', 'B', 'Em', 'C', 'Am', 'B', 'C', 'B7'],
        b_mel=['A5:2 C6:1 E6:1 A6:2 E6:2', 'B5:2 D#6:1 F#6:1 B6:2 F#6:2', 'G6:3 E6:1 B5:2 G5:2', 'E6:2 G6:2 C7:2 G6:2',
               'A6:3 E6:1 C6:2 A5:2', 'F#6:2 D#6:2 B5:2 D#6:2', 'E6:2 G6:2 C7:2 B6:1 G6:1', 'A6:2 F#6:2 D#6:2 B5:2'],
        lead_transpose=-12, double_phrases=(0, 1, 2, 3), extra='glock', bells=True),
    # Maxie and Archie: a dark C minor march with choir
    'mus_tm_vs_evil_leader': dict(
        bpm=148, lead='horn', lead_vol=108, counter_prog='trumpet', drums='march', b_drums='epic', bass='octave',
        arp_style='pulse', stabs='hits', stab='tuba', double='choir', double_transpose=12, b_lead='strings',
        intro=['Cm', 'Ab', 'Fm', 'G'],
        intro_mel=['C4:2 C4:1 C4:1 Eb4:2 G4:2', 'Ab4:4 C5:4', 'F4:2 Ab4:2 C5:2 F5:2', 'D5:4 B4:4'],
        chords=['Cm', 'Cm', 'Fm', 'Fm', 'Ab', 'Ab', 'G', 'G',
                'Cm', 'Bb', 'Ab', 'G', 'Fm', 'Ab', 'G', 'G7'],
        mel=['G5:3 Eb5:1 C5:2 G5:2', 'Ab5:3 G5:1 F5:2 Eb5:2', 'F5:3 Ab5:1 C6:2 Ab5:2', 'G5:2 F5:2 Eb5:2 F5:2',
             'Eb5:2 Ab5:2 C6:2 Eb6:2', 'D6:3 C6:1 Ab5:4', 'G5:2 B5:2 D6:2 G6:2', 'F6:2 D6:2 B5:4',
             'C6:3 G5:1 Eb5:2 C6:2', 'D6:3 Bb5:1 F5:2 D6:2', 'Eb6:3 C6:1 Ab5:2 Eb6:2', 'D6:4 B5:2 G5:2',
             'C6:2 F6:2 Ab6:2 F6:2', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'G6:4 D6:2 B5:2', 'F6:2 D6:2 B5:2 G5:2'],
        b_chords=['Fm', 'G', 'Cm', 'Ab', 'Fm', 'Db', 'G', 'G7'],
        b_mel=['F5:3 Ab5:1 C6:4', 'G5:2 B5:2 D6:4', 'Eb6:3 C6:1 G5:4', 'Ab5:2 C6:2 Eb6:2 Ab6:2',
               'F6:3 C6:1 Ab5:2 F5:2', 'Db6:3 F6:1 Ab6:2 F6:2', 'D6:2 G6:2 B6:2 G6:2', 'F6:2 D6:2 B5:2 G5:2'],
        lead_transpose=-12, double_phrases=(2, 3), extra='bell', bells=True),
    # the Frontier Brains: proud E-flat major, trumpets and toms
    'mus_tm_vs_frontier_brain': dict(
        bpm=168, lead='trumpet', counter_prog='horn', drums='drive', b_drums='tribal', bass='gallop',
        arp_style='updown', stabs='offbeat', double='choir', double_transpose=0, b_lead='strings',
        intro=['Bb', 'Bb7'],
        intro_mel=['Bb4:1 Bb4:1 Bb4:1 r:1 D5:2 F5:2', 'Bb5:2 Ab5:1 F5:1 D5:4'],
        chords=['Eb', 'Bb', 'Cm', 'Ab', 'Eb', 'Bb', 'Ab', 'Bb',
                'Cm', 'Gm', 'Ab', 'Eb', 'Fm', 'Ab', 'Bb', 'Bb7'],
        mel=['Eb5:2 G5:1 Bb5:1 Eb6:2 D6:1 Eb6:1', 'F6:3 D6:1 Bb5:2 F5:2', 'G5:2 C6:1 Eb6:1 G6:2 F6:1 Eb6:1', 'Eb6:2 C6:2 Ab5:4',
             'Bb5:2 Eb6:1 G6:1 Bb6:2 Ab6:1 G6:1', 'F6:3 G6:1 F6:2 D6:2', 'C6:2 Eb6:2 Ab6:2 G6:1 F6:1', 'F6:4 D6:2 Bb5:2',
             'G6:3 Eb6:1 C6:2 Eb6:2', 'D6:3 Bb5:1 G5:2 Bb5:2', 'C6:2 Eb6:2 Ab6:2 C7:2', 'Bb6:6 r:2',
             'Ab6:2 F6:2 C6:2 F6:2', 'Eb6:2 Ab6:2 C7:2 Ab6:2', 'Bb6:3 Ab6:1 F6:2 D6:2', 'F6:2 Ab6:2 D7:2 Bb6:2'],
        b_chords=['Ab', 'Bb', 'Gm', 'Cm', 'Ab', 'Bb', 'C', 'F'],
        b_mel=['Ab5:2 C6:2 Eb6:2 C6:2', 'Bb5:2 D6:2 F6:2 D6:2', 'G5:2 Bb5:2 D6:2 G6:2', 'Eb6:4 C6:2 G5:2',
               'Ab5:2 C6:2 Eb6:2 Ab6:2', 'Bb6:3 F6:1 D6:2 Bb5:2', 'C6:2 E6:2 G6:2 C7:2', 'A6:2 F6:2 C6:2 A5:2'],
        lead_transpose=-12, double_phrases=(1, 3), extra='glock', bells=True),
    # a shiny wild Pokémon: sparkling E major, flute and glockenspiel
    'mus_tm_vs_shiny': dict(
        bpm=160, lead='flute', lead_vol=100, counter_prog='strings', drums='shuffle', b_drums='rock', bass='walking',
        arp_style='updown', stabs='offbeat', stab='pizz', arp='sq2', double='glock', double_transpose=0, b_lead='xylo',
        intro=['B', 'B7'],
        intro_mel=['B5:1 D#6:1 F#6:1 B6:1 F#6:1 D#6:1 B5:1 F#5:1', 'D#6:4 r:4'],
        chords=['E', 'B', 'C#m', 'A', 'E', 'B', 'A', 'B',
                'C#m', 'G#m', 'A', 'E', 'F#m', 'A', 'B', 'B7'],
        mel=['E5:1 G#5:1 B5:1 E6:1 D#6:2 B5:2', 'D#6:1 F#6:1 B6:2 A6:1 F#6:1 D#6:2', 'C#6:1 E6:1 G#6:2 F#6:1 E6:1 C#6:2', 'A5:2 C#6:2 E6:4',
             'G#5:1 B5:1 E6:1 G#6:1 F#6:2 E6:2', 'F#6:2 D#6:2 B5:4', 'A5:1 C#6:1 E6:1 A6:1 G#6:2 F#6:2', 'F#6:4 D#6:2 B5:2',
             'E6:2 G#6:2 C#7:2 B6:1 G#6:1', 'B6:2 G#6:2 D#6:2 B5:2', 'C#6:2 E6:2 A6:2 E6:2', 'G#6:6 r:2',
             'F#6:2 A6:2 C#7:2 A6:2', 'E6:2 A6:2 C#7:2 E7:2', 'D#7:4 B6:2 F#6:2', 'A6:2 F#6:2 D#6:2 B5:2'],
        b_chords=['A', 'B', 'G#m', 'C#m', 'A', 'B', 'C', 'B7'],
        b_mel=['A5:1 C#6:1 E6:1 A6:1 C#7:2 A6:2', 'B5:1 D#6:1 F#6:1 B6:1 D#7:2 B6:2', 'G#6:2 D#6:2 B5:2 D#6:2', 'C#6:4 E6:2 G#6:2',
               'A6:2 E6:2 C#6:2 E6:2', 'F#6:2 D#6:2 B5:2 D#6:2', 'E6:2 G6:2 C7:2 G6:2', 'F#6:2 A6:2 D#7:2 B6:2'],
        lead_transpose=-12, double_phrases=(0, 2), extra='bell', bells=True),
    # double battles against trainers: a bright F major duet of trumpet and strings
    'mus_tm_vs_double': dict(
        bpm=170, lead='trumpet', counter_prog='strings', drums='blast', b_drums='drive', bass='octave',
        arp_style='up', stabs='push', double='strings', double_transpose=-12, b_lead='horn',
        intro=['C', 'C7'],
        intro_mel=['C5:1 E5:1 G5:1 C6:1 E5:1 G5:1 C6:1 E6:1', 'G6:4 r:4'],
        chords=['F', 'C', 'Dm', 'Bb', 'F', 'C', 'Bb', 'C',
                'Dm', 'Am', 'Bb', 'F', 'Gm', 'Bb', 'C', 'C7'],
        mel=['F5:2 A5:1 C6:1 F6:2 E6:1 C6:1', 'E6:3 C6:1 G5:2 E5:2', 'F5:2 A5:1 D6:1 F6:2 E6:1 D6:1', 'D6:2 Bb5:2 F5:4',
             'A5:2 C6:1 F6:1 A6:2 G6:1 F6:1', 'G6:3 E6:1 C6:2 G5:2', 'Bb5:2 D6:2 F6:2 D6:2', 'E6:4 G6:2 C7:2',
             'A6:3 F6:1 D6:2 A5:2', 'C6:3 A5:1 E5:2 A5:2', 'D6:2 F6:2 Bb6:2 F6:2', 'A6:6 r:2',
             'G6:2 Bb6:2 D7:2 Bb6:2', 'F6:2 D6:2 Bb5:2 D6:2', 'C6:2 E6:2 G6:2 C7:2', 'Bb6:2 G6:2 E6:2 C6:2'],
        b_chords=['Bb', 'C', 'Am', 'Dm', 'Bb', 'C', 'Db', 'C7'],
        b_mel=['D6:2 F6:2 Bb6:2 A6:1 G6:1', 'E6:2 G6:2 C7:2 G6:2', 'A6:3 E6:1 C6:2 E6:2', 'F6:4 D6:2 A5:2',
               'Bb5:2 D6:2 F6:2 Bb6:2', 'C7:3 G6:1 E6:2 C6:2', 'Db6:2 F6:2 Ab6:2 F6:2', 'E6:2 G6:2 Bb6:2 C7:2'],
        lead_transpose=-12, double_phrases=(1, 2, 3), extra='glock', bells=True),
})
