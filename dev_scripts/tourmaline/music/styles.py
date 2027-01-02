"""Tourmaline: what makes every battle theme its own piece. One entry per theme: what it says here wins over themes.py.
   What the words mean: forms.py. The rule of this file: no two themes share tempo, form, groove, riff and band."""

STYLES = {
    # ======================================================= every day
    # surf rock: a twanging riff, skank chords, a cheeky trumpet
    'trainer': dict(key='A', mode='mixolydian', bpm=172, bar=8, intro='riff', turn='stop', form='rock', drums='surf', drums_b2='ska', bass_a='walk', riff_a='skank', riff_b='skank',
        lead='trumpet', lead_b='saw', second='brass', answer='organ', pad='organ', guitar='overdrive', solo='overdrive', ost='1:1 1:1 3:1 5:1 7:1 5:1 3:1 2:1', ost_v='overdrive', arp='pedal', fill='toms', c_shift=0,
        A=['8:1 8:1 r:1 7:1 8:2 5:2', '6:1 5:1 3:2 5:3 r:1', '8:1 8:1 r:1 9:1 10:2 8:2', '9:4 7:2 r:2', '8:1 8:1 r:1 7:1 8:2 10:2', '11:1 10:1 8:2 6:3 r:1', '5:2 6:1 7:1 8:1 7:1 6:2', '5:6 r:2'],
        B=['10:3 9:1 8:4', '6:3 7:1 8:4', '9:3 8:1 7:2 5:2', '6:6 r:2', '10:3 11:1 12:4', '11:2 10:2 8:2 6:2', '7:2 8:2 9:2 11:2', '9:6 r:2'], C=None),
    # a hunt through the jungle: a fast dance in twelve, flute, wood and tambourine
    'wild': dict(key='D', mode='dorian', bpm=168, bar=12, intro='call', turn='drums', form=['A dbgu', 'A dbg2a', 'B dbcqt drums=tribal', 'A dbg2axt key=3', '! dbg n=4'], drums='jig', bass_a='jig', riff_a='jig',
        lead='flute', lead_b='brass', second='pizz', answer='xylo', pad='strings', guitar='nylon', guitar_vol=100, solo='xylo', arp='up', kit=dict(h=54), timp='X.....x.....X.....x.x.x.', fill='toms',
        A=['5:1 6:1 7:1 8:2 5:1 7:2 5:1 4:1 3:1 4:1', '5:3 1:3 2:1 3:1 4:1 5:3', '5:1 6:1 7:1 8:2 5:1 9:2 8:1 7:1 6:1 5:1', '4:3 6:3 5:6', '8:1 9:1 10:1 9:2 8:1 7:2 8:1 9:1 8:1 7:1', '6:3 4:3 5:1 6:1 7:1 8:3', '9:2 8:1 7:2 5:1 6:2 5:1 4:2 2:1', '1:6 r:6'],
        B=['8:6 10:3 9:3', '8:6 5:6', '7:6 9:3 8:3', '7:9 r:3', '6:6 8:3 7:3', '6:3 5:3 4:6', '5:3 7:3 9:3 11:3', '9:9 r:3'], C=None),
    # a duel of two synthesisers over drum and bass
    'ace': dict(bpm=178, intro='riser', turn='riser', form='duel', drums='break', drums_b2='garage', bass_a='synco', riff_a='late', lead='saw', lead_b='sqs', second='sq25', answer='acid', pad='strings',
        guitar='saw', guitar_vol=46, arp='up', fill='burst', chip='sq12'),
    # the stadium: boom boom clap, a crowd, a slow giant riff
    'gym_leader': dict(key='E', mode='mixolydian', bpm=144, intro='fanfare', turn='stop', form=['A do2s', 'A dbg2at drums=drive', 'B dbgpct drums=stomp', '- dos n=4', '! dbg n=8 drums=drive', 'A dbg2apxt key=2 drums=drive'],
        drums='stomp', drums_b2='stomp', bass_a='stomp', riff_a='push', riff_b='stomp', lead='brass', lead_b='trumpet', second='trumpet', answer='horn', pad='choir', guitar='power', guitar_vol=84, solo='overdrive',
        ost='1:1.5 1:0.5 3:1 1:1 4:1 3:1 1:2', ost_v='power', hitpat='X...X.......X...', kit=dict(s=39), fill='stop',
        A=['5:2 8:2 8:1 9:1 10:2', '9:1 8:1 7:2 8:4', '5:2 8:2 8:1 9:1 10:2', '11:2 10:1 9:1 9:4', '12:3 11:1 10:2 8:2', '9:3 10:1 8:4', '6:2 8:2 11:2 10:1 8:1', '9:2 7:2 5:4'],
        B=['12:4 10:2 8:2', '11:4 9:4', '10:4 8:2 6:2', '7:6 r:2', '11:4 10:2 8:2', '10:4 12:4', '13:2 12:2 11:2 9:2', '9:6 r:2'], C=None),
    # a cathedral in a storm: organ runs, twelve eighths
    'elite_four': dict(key='G#', mode='harmonic', bpm=152, bar=12, intro='bells', turn='breath', form=['A bpgu', 'A dbg2at', 'B dbgcpq', 'H dbgut key=3', 'A dbg2aptx'], drums='gallop', drums_b2='doom', bass_a='gallop', riff_a='gallop', riff_b='long',
        lead='church', lead_b='choir', second='strings', answer='bell', pad='choir', guitar='power', arp='up', timp='X...........X...x.x.....', fill='roll',
        A=['8:1 7:1 8:1 5:1 8:1 9:1 10:3 8:3', '9:1 8:1 9:1 7:1 9:1 10:1 11:3 9:3', '10:1 9:1 10:1 8:1 10:1 11:1 12:3 10:3', '11:3 9:3 7:6', '8:1 7:1 8:1 5:1 8:1 9:1 10:3 12:3', '13:3 12:3 11:3 10:3', '9:1 8:1 7:1 8:1 7:1 6:1 5:1 6:1 7:1 8:1 9:1 10:1', '9:6 7:6'],
        B=['10:9 9:3', '8:6 6:6', '11:9 10:3', '9:12', '8:9 9:3', '10:6 13:6', '12:3 11:3 10:3 9:3', '7:12'], C=None),
    # the last battle: a whole orchestra, a piano in front, it grows from nothing
    'champion': dict(bpm=164, intro='solo', turn='run', form='build', drums='drive', drums_b2='march', bass_a='octave', riff_a='chop', riff_b='chop', lead='brass', lead_b='strings', second='trumpet', answer='horn', pad='strings', guitar='piano', guitar_vol=112, arp='wide', fill='roll'),
    # five beats, giant drums and a choir
    'legendary': dict(key='Eb', mode='phrygian', bpm=148, bar=10, intro='taiko', turn='drums', form=['A dotu', 'A dbg2at', 'B dbcp drums=taiko', 'B dbg2pt drums=metal key=2', '- dot n=4'], drums='taiko', bass_a='taiko', riff_a='taiko',
        lead='brass', lead_b='choir', second='horn', answer='tuba', pad='choir', guitar='power', ost='1:3 1:3 2:2 b2:0.5 1:1.5', ost_v='tuba', ost_move=False, timp='X.....X.....X...x...', fill='toms',
        A=['1:6 2:2 3:2', '5:6 4:2 2:2', '1:6 2:2 4:2', '5:10', '8:6 7:2 8:2', '9:6 8:2 6:2', '5:4 6:2 4:2 2:2', '1:10'],
        B=['8:6 9:4', '10:10', '9:6 8:4', '6:10', '8:6 10:4', '12:6 11:4', '10:4 9:2 8:2 6:2', '5:10'], C=None),
    # a music box that waltzes through the mist
    'mythical': dict(key='F#', mode='lydian', bpm=176, bar=6, intro='bells', turn='breath', form=['A bgq', 'A dbg2q', 'B dbgpcq', '? dbgp', 'A dbg2axq key=3', 'B pq'], drums='waltz', bass_a='waltz', riff_a='waltz', lead='glock', lead_b='voice', second='harp',
        answer='flute', pad='strings', guitar='harp', guitar_vol=104, arp='up', fill='roll', chip='wave',
        A=['5:2 8:2 9:2', '12:4 11:1 10:1', '9:2 8:2 5:2', '7:6', '5:2 8:2 9:2', '13:4 12:2', '11:2 10:2 9:2', '8:6', '6:2 9:2 10:2', '13:4 12:2', '11:2 10:2 8:2', '9:6', '10:2 9:2 8:2', '11:2 9:2 7:2', '8:3 7:1 6:2', '5:6'],
        B=['12:6', '10:4 8:2', '11:6', '9:6', '10:6', '8:4 6:2', '9:6', '7:6', '12:6', '13:4 12:2', '11:6', '9:4 8:2', '10:4 9:2', '8:4 6:2', '7:3 8:3', '9:6'], C=None),
    # a machine from space: seven beats, acid and steel
    'eternatus': dict(key='Bb', mode='locrian', bpm=190, bar=7, intro='riff', turn='riser', form=['A dox', 'A dbg2ps', 'B dobcp drums=broken', '- doq n=4', '! dbgs', 'A dog2xs key=1'], drums='motor', bass_a='motor', riff_a='motor', lead='saw', lead_b='church',
        second='sqs', answer='acid', pad='choir', guitar='chug', guitar_vol=80, solo='acid', ost='1:1 1:1 8:1 1:1 7:1 1:1 b2:1', ost_v='chug', ost_move=False, arp='down', hitpat='X.........X...', fill='burst',
        A=['8:2 7:1 8:2 9:2', '8:3 5:4', '6:2 5:1 6:2 8:2', '7:3 4:4', '8:2 7:1 8:2 11:2', '10:3 9:4', '8:1 7:1 6:1 5:2 4:2', '5:7'],
        B=['12:7', '11:3 9:4', '10:7', '8:7', '13:7', '12:3 10:4', '9:3 8:2 6:2', '5:7'], C=None),
    # two knights: a hymn in twelve with pipes and side drums
    'heroes': dict(key='C', mode='major', bpm=132, bar=12, intro='call', turn='run', form='song', drums='march', drums_b2='swing', drums_c='march', bass_a='long', riff_a='half', riff_b='half', lead='trumpet', lead_b='strings', lead_c='flute', second='horn', answer='trumpet', pad='strings',
        guitar='harp', guitar_vol=100, arp='up', timp='X...........X.....x.x.x.', fill='roll',
        A=['5:2 5:1 8:5 7:1 8:1 9:1 10:1', '9:3 8:3 5:6', '6:2 6:1 8:5 9:1 10:1 11:1 10:1', '9:9 r:3', '10:2 10:1 12:5 11:1 10:1 9:1 8:1', '9:3 10:3 6:6', '8:3 11:3 10:3 9:3', '8:9 r:3'],
        B=['12:6 10:3 8:3', '11:6 9:6', '10:6 8:3 6:3', '9:12', '13:6 12:3 10:3', '11:6 13:6', '12:3 10:3 9:3 7:3', '9:12'],
        C=['8:3 9:3 10:6', '11:3 10:3 9:6', '6:3 8:3 10:3 9:3', '7:12']),
    # a casino: piano, double bass, brushed swing
    'frontier_brain': dict(key='F', mode='dorian', bpm=138, bar=12, intro='count', turn='stop', form='jam', drums='swing', drums_b2='swing', bass_a='swing', riff_a='swing', riff_b='swing', lead='trumpet', lead_b='piano', second='brass', answer='piano', pad='organ', guitar='piano', guitar_vol=112, solo='piano',
        bass='finger', arp='pedal', fill='stop',
        A=['5:2 6:1 8:3 7:2 5:1 r:3', '4:2 5:1 7:3 6:2 4:1 r:3', '3:2 4:1 5:2 3:1 1:3 r:3', '2:3 4:3 5:3 r:3', '8:2 9:1 10:3 9:2 8:1 r:3', '7:2 8:1 9:3 8:2 5:1 r:3', '6:2 5:1 4:2 3:1 2:2 4:1 6:3', '5:6 r:6'],
        B=['10:6 9:2 8:1 7:3', '8:6 5:6', '9:6 8:2 7:1 6:3', '7:9 r:3', '11:6 10:2 9:1 8:3', '10:6 7:6', '8:2 7:1 6:2 5:1 4:2 3:1 2:3', '5:9 r:3'], C=None),
    # an old console in a good mood
    'shiny': dict(bpm=160, intro='chip', turn='none', form=['A dbhq', 'A dbg2aq', 'B dbgcq', '? dbq', 'A dbg2ahq key=2', 'B dbg2q key=2'], drums='samba', bass_a='jump', riff_a='clave', lead='sq25', lead_b='glock', second='sq50', answer='xylo', pad='epiano', guitar='epiano', guitar_vol=96, arp='wide', fill='burst', bass='synth'),
    # two against two: a tango with castanets
    'double': dict(key='G', mode='harmonic', bpm=132, intro='count', turn='stop', form=['A dbga', '? dbgc', 'B dbg2p', 'A dbg2at', 'H dbgu lead=LB', 'B dbg2apx key=2'], drums='latin', bass_a='tango', riff_a='chop', lead='accordion', lead_b='trumpet', second='strings', answer='nylon', pad='strings', guitar='nylon', guitar_vol=112,
        bass='finger', kit=dict(h=54), arp='down', fill='stop',
        A=['5:1.5 6:0.5 5:1 #4:1 5:2 8:2', '7:1.5 8:0.5 7:1 6:1 5:4', '4:1.5 5:0.5 4:1 3:1 4:2 6:2', '5:1 4:1 3:1 2:1 3:4', '5:1.5 6:0.5 5:1 #4:1 5:2 10:2', '9:1.5 10:0.5 9:1 8:1 7:4', '6:1 8:1 11:2 10:1 9:1 8:1 6:1', '7:2 9:2 8:4'],
        B=['10:3 9:1 8:2 5:2', '9:3 8:1 7:4', '8:3 7:1 6:2 4:2', '5:8', '11:3 10:1 9:2 8:2', '10:3 9:1 8:4', '9:1 8:1 7:1 6:1 5:1 6:1 7:1 9:1', '8:6 r:2'], C=None),
    # ======================================================= rivals
    # punk rock: three chords and a lot of heart
    'rival': dict(key='B', mode='aeolian', bpm=196, intro='count', turn='stop', form=['A dbg', 'A dbg2x', 'B dbg2p', '- do n=4', 'C dbg2', 'A dbg2axt key=2'], drums='punk', drums_b2='drive', drums_c='surf', bass_a='drive', riff_a='eighth', riff_b='long', lead='overdrive', lead_b='trumpet', second='overdrive', answer='brass',
        pad='organ', guitar='power', guitar_vol=86, ost='1:1 1:1 1:1 1:1 6:1 6:1 7:1 7:1', ost_v='chug', ost_move=False, fill='burst',
        A=['5:1 5:1 5:1 8:3 7:2', '5:1 5:1 5:1 7:3 6:2', '5:1 5:1 5:1 6:2 5:1 3:2', '4:3 3:1 2:4', '5:1 5:1 5:1 8:3 9:2', '10:1 10:1 9:1 8:3 7:2', '6:1 6:1 7:1 8:2 9:1 8:2', '7:6 r:2'],
        B=['10:2 10:2 9:2 8:2', '9:4 5:4', '8:2 8:2 7:2 6:2', '7:8', '10:2 10:2 11:2 12:2', '9:4 8:4', '8:2 9:2 8:2 6:2', '#7:8'], C=['8:1 8:1 8:2 7:1 7:1 7:2', '6:1 6:1 6:2 5:4', '8:1 8:1 8:2 9:1 9:1 9:2', '10:2 9:2 7:4']),
    # CORVIN: a fugue. A piano, strings that chase him, three beats like a fencing lesson
    'corvin': dict(key='C', mode='harmonic', bpm=184, bar=6, intro='solo', turn='breath', form=['A bg', 'A dbgu lead=LB', '? dbgp', 'B dbg2pt', 'A dbg2atx key=3', 'B dbcpq drums=tick', 'A dbg2aptx'], drums='drive', drums_b2='waltz', bass_a='drive', riff_a='waltz', riff_b='long',
        lead='piano', lead_b='strings', second='strings', answer='horn', pad='strings', guitar='piano', guitar_vol=100, arp='down', timp='X.......x...', fill='stop',
        A=['1:1 2:1 3:1 5:1 4:1 3:1', '2:2 7:2 5:2', '1:1 2:1 3:1 5:1 6:1 8:1', '7:3 6:1 5:2', '8:1 7:1 8:1 10:1 9:1 8:1', '7:2 9:2 5:2', '6:1 5:1 4:1 6:1 5:1 4:1', '3:4 2:2', '1:1 2:1 3:1 5:1 8:1 10:1', '9:2 7:2 5:2', '8:1 7:1 6:1 8:1 7:1 6:1', '5:3 4:1 3:2', '4:1 5:1 6:1 8:1 9:1 10:1', '11:2 10:2 8:2', '9:1 8:1 7:1 9:1 8:1 7:1', '8:6'],
        B=['10:4 9:2', '8:6', '9:4 8:2', '7:6', '8:4 7:2', '6:4 8:2', '5:6', '7:6', '10:4 11:2', '12:6', '11:4 10:2', '8:6', '6:4 8:2', '11:4 10:2', '9:3 8:1 7:2', '7:6'], C=None),
    # LINNEA: a summer song, handclaps and a whistle
    'linnea': dict(key='F', mode='major', bpm=156, intro='riser', turn='none', form='song', drums='house', drums_b2='house', drums_c='garage', bass_a='jump', bass_b='octave', riff_a='clave', riff_b='clave', lead='whistle', lead_b='saw', lead_c='flute', second='flute', answer='glock', pad='epiano', guitar='epiano', guitar_vol=108, arp='up', kit=dict(s=39), chip='sq25', fill='burst',
        A=['5:1 6:1 8:1 6:1 8:2 9:1 10:1', '-:1 9:1 8:1 6:1 5:4', '5:1 6:1 8:1 6:1 8:2 9:1 12:1', '-:1 10:1 9:4 r:2', '10:1 11:1 12:1 11:1 10:2 8:1 9:1', '-:1 8:1 6:1 5:1 6:4', '8:1 9:1 10:2 11:1 10:1 9:1 8:1', '9:6 r:2'],
        C=['12:2 10:2 9:2 8:2', '9:2 8:2 6:4', '8:2 6:2 8:2 10:2', '9:8']),
    # ======================================================= TEAM LICHT
    # a service in a dance hall: organ chords, claps, a choir that wants you
    'licht': dict(bpm=128, intro='choir', turn='riser', form='club', drums='house', bass_a='house', riff_a='off', lead='organ', lead_b='choir', second='choir', answer='bell', pad='organ', guitar='organ', guitar_vol=84, ost='1:1 r:0.5 1:0.5 3:1 r:1 5:1 r:0.5 4:0.5 3:1 2:1', ost_v='synth', arp='pedal', kit=dict(s=39), fill='roll', bass='synth',
        A=['5:3 4:1 5:2 8:2', '7:3 6:1 5:4', '4:3 3:1 4:2 6:2', '5:8', '5:3 4:1 5:2 9:2', '8:3 7:1 8:4', '6:2 5:2 4:2 2:2', '5:4 7:4']),
    # the admins: white light, a trance that never lets go
    'licht_admin': dict(bpm=160, intro='chip', turn='riser', form=['- doq n=4', 'A doq', 'A dog2eq', 'B cpq', '- dq n=2 drums=bolero key=2', 'A dog2hq key=2', 'C dbg2q key=2'], drums='break', drums_c='electro', bass_a='acid', riff_a='tresillo', lead='saw', lead_b='voice', lead_c='saw', second='church', answer='sqs', pad='choir', guitar='saw', guitar_vol=50,
        ost='1:0.5 8:0.5 1:0.5 8:0.5 1:0.5 8:0.5 7:0.5 8:0.5 1:0.5 8:0.5 1:0.5 8:0.5 5:0.5 8:0.5 7:0.5 5:0.5', ost_v='acid', arp='wide', fill='roll', bass='synth'),
    # the leader: a requiem. Slow, black, enormous
    'licht_boss': dict(bpm=116, bar=12, intro='choir', turn='breath', form=['B bpc', 'A dbgut', 'A dbg2apt', 'B dbg2pcqt', 'H dbg2sat key=3', 'A dbg2aptx key=1'], drums='doom', drums_b2='doom', bass_a='doom', riff_a='half', riff_b='long', lead='church', lead_b='choir', second='choir', answer='bell', pad='strings', guitar='power', guitar_vol=80, arp='up', timp='X...........x.....x.x...', fill='toms',
        A=['1:3 5:3 4:3 5:3', '8:9 7:3', '6:3 5:3 4:3 3:3', '2:9 r:3', '1:3 5:3 8:3 9:3', '10:9 9:3', '8:3 7:3 6:3 4:3', '5:6 7:6'],
        B=['8:12', '10:6 9:6', '8:12', '7:12', '6:12', '8:6 11:6', '10:6 8:6', '7:12'], C=None),
    # ======================================================= TEAM ETERNITY
    # clockwork in seven: ticking wood, cogs, a cold tune
    'eternity': dict(bpm=150, bar=7, intro='bells', turn='none', form=['- doq n=4', 'A dog', 'A dog2q', 'B dbcpq drums=drive', '? dog', 'A dbg2axq key=1'], drums='tick', bass_a='drive', riff_a='motor', lead='pizz', lead_b='strings', second='glock', answer='bell', pad='strings', guitar='pizz', guitar_vol=112, ost='1:1 5:1 8:1 5:1 2:1 5:1 8:1', ost_v='pizz', ost_move=False, arp='pedal', kit=dict(h=51), fill='stop',
        A=['8:2 7:2 8:1 5:2', '6:2 5:2 6:1 3:2', '4:2 3:2 4:1 2:2', '1:3 5:4', '8:2 7:2 8:1 10:2', '9:2 8:2 9:1 7:2', '6:2 7:2 8:1 6:2', '5:3 2:4'],
        B=['5:3 8:4', '7:3 9:4', '8:3 6:4', '5:7', '6:3 8:4', '10:3 8:4', '9:3 6:4', '5:3 2:4'], C=None),
    # the admins: a factory
    'eternity_admin': dict(bpm=124, intro='alarm', turn='drums', form=['- do n=4', 'A dox', 'A dbg2as drums=electro', 'B dbgcps', 'C do2', '- dos n=4 key=1', 'A dbg2axs key=1'], drums='stomp', drums_b2='broken', bass_a='acid', riff_a='sixt', riff_b='stomp', lead='sqs', lead_b='saw', second='saw', answer='hit', pad='strings', guitar='chug', guitar_vol=88,
        ost='1:0.5 1:0.5 8:0.5 1:0.5 2:0.5 1:0.5 7:0.5 1:0.5 1:0.5 1:0.5 6:0.5 1:0.5 5:0.5 4:0.5 2:1', ost_v='chug', ost_move=False, hitpat='X.....X...X.....', arp='down', fill='burst', bass='acid'),
    # the leader: time itself stands still. A choir in five
    'eternity_boss': dict(bpm=162, bar=10, intro='bells', turn='drums', form=['A ocp', 'A dog2t', 'B dbgpct', '- dq n=2', 'A dbg2apxt key=1', 'B dbg2pqt key=1'], drums='metal', drums_b2='drive', bass_a='pulse', riff_a='drive', riff_b='long', lead='choir', lead_b='brass', second='church', answer='bell', pad='church', guitar='power', ost='1:2 1:1 5:2 1:1 2:2 1:2', ost_v='chug', ost_move=False, arp='pedal', timp='X.....X.....X...X...', fill='roll',
        A=['8:3 7:3 8:4', '5:3 6:3 5:4', '4:3 3:3 2:4', '1:6 5:4', '8:3 7:3 10:4', '9:3 8:3 6:4', '5:3 6:3 9:4', '7:6 2:4'],
        B=['12:6 13:4', '12:6 10:4', '9:6 10:4', '8:10', '6:6 8:4', '9:6 6:4', '10:4 9:2 8:2 6:2', '5:6 2:4'], C=None),
    # ======================================================= raids
    # a siege: war drums and a low riff
    'raid': dict(key='D', mode='dorian', bpm=156, intro='taiko', turn='drums', form='siege', drums='broken', drums_b='tribal', drums_c='broken', bass_a='gallop', riff_a='push', riff_b='long', lead='horn', lead_b='brass', lead_c='brass', second='brass', answer='trumpet', pad='strings', guitar='power', guitar_vol=84, ost=['1:1.5 1:0.5 1:1 3:1 4:1 3:1 1:2', '1:1.5 1:0.5 1:1 3:1 7:1 5:1 4:2'], ost_v='power',
        hitpat='X..X..X...X.X...', timp='X..x..X..x..X.x.', fill='toms',
        C=['8:2 7:1 8:1 5:4', '8:2 7:1 8:1 10:4', '9:2 8:1 9:1 7:4', '5:2 6:2 7:4']),
    # Mega: thrash metal
    'raid_mega': dict(bpm=204, intro='crash', turn='drums', form=['- do n=4', 'A dbg', 'A dbg2xs', 'B dbg2ps drums=half', '! dbg drums=blast', 'A dbg2axst key=1'], drums='metal', drums_b2='half', bass_a='pulse', riff_a='gallop', riff_b='long', lead='overdrive', lead_b='brass', second='overdrive', answer='hit', pad='choir', guitar='chug', guitar_vol=96, solo='overdrive',
        ost=['1:0.5 1:0.5 1:1 2:0.5 1:0.5 1:1 5:1 4:1 2:1 1:1', '1:0.5 1:0.5 1:1 2:0.5 1:0.5 1:1 7:1 6:1 5:1 4:1'], ost_v='chug', ost_move=False, hitpat='X.....X.........', fill='burst'),
    # Tera: crystals under a strobe light
    'raid_tera': dict(bpm=136, intro='chip', turn='riser', form='club', drums='house', bass_a='house', riff_a='clave', lead='glock', lead_b='voice', second='saw', answer='bell', pad='voice', guitar='saw', guitar_vol=46, ost='1:0.5 5:0.5 8:0.5 5:0.5 9:0.5 5:0.5 8:0.5 5:0.5 1:0.5 5:0.5 8:0.5 5:0.5 11:0.5 9:0.5 8:0.5 5:0.5', ost_v='synth', arp='up', fill='roll', bass='synth'),
    # Dynamax: a football stadium with a big band
    'raid_dynamax': dict(bpm=150, intro='fanfare', turn='stop', form=['A dbga', 'A dbg2at', '? dbgp', 'B dbg2pt', 'H dO2 lead=LB', 'A dbg2aptx key=2'], drums='samba', drums_b2='samba', bass_a='jump', riff_a='chop', riff_b='clave', lead='brass', lead_b='trumpet', second='trumpet', answer='whistle', pad='brass', guitar='brass', guitar_vol=72, ost='1:1 r:0.5 1:0.5 5:1 4:1 3:1 1:1 2:1 3:1', ost_v='tuba',
        bass='slap', arp='pedal', fill='stop'),
    # primal: before there were tunes. Two notes, doom
    'raid_primal': dict(bpm=100, bar=12, intro='taiko', turn='drums', form=['- dot n=4', 'A dot', 'A dbgut', 'B dbgpct', 'A dbg2aptx key=1'], drums='doom', drums_b2='tribal', bass_a='doom', riff_a='half', riff_b='long', lead='tuba', lead_b='choir', second='horn', answer='tuba', pad='choir', guitar='power', guitar_vol=88, ost='1:4 1:2 2:3 1:3', ost_v='tuba', ost_move=False,
        timp='X.......X...X.....x.x.x.', fill='toms',
        A=['1:6 2:6', '1:3 5:3 4:6', '1:6 6:6', '5:3 4:3 2:6', '8:6 9:6', '8:3 12:3 11:6', '10:3 9:3 8:3 6:3', '5:6 2:6'],
        B=['8:12', '9:6 8:6', '10:12', '9:6 6:6', '8:12', '12:6 11:6', '10:3 9:3 8:3 6:3', '5:12'], C=None),
    # the last phase: everything at once, as fast as it goes
    'raid_final': dict(bpm=210, intro='rise', turn='run', form=['A dbg2xt', 'B dbg2pt', 'C dbg2h', 'A dbg2apxt key=2', '? dbgpq key=2', 'B dbg2apqt key=3'], drums='blast', drums_b2='metal', drums_c='break', bass_a='gallop', riff_a='tremolo', riff_b='long', lead='brass', lead_b='strings', lead_c='overdrive', second='choir', answer='trumpet', pad='church', guitar='power', arp='up', timp='X...X...X...X.x.', fill='roll'),
    # ======================================================= totems
    # the ancient one: wooden flute over a tribe
    'totem': dict(bpm=126, intro='taiko', turn='drums', form=['A dt', 'A dbgct', 'B dbg2pt', '- dot n=4', 'A dbg2apt key=3', '? dbt'], drums='tribal', drums_b2='tribal', bass_a='sub', riff_a='clave', lead='shaku', lead_b='horn', second='koto', answer='koto', pad='choir', guitar='koto', guitar_vol=112, ost='1:1.5 1:1.5 3:1 4:1.5 3:1.5 1:1', ost_v='koto', timp='X..x..X...x.X...', fill='toms', kit=dict(s=65, h=63)),
    # jungle and fire: dancing around the flames
    'totem_wild': dict(bpm=160, intro='taiko', turn='stop', form=['- dot n=4', 'A dbgu', 'A dbg2at', 'B dbgct', 'H do2t key=2', 'A dbg2axt key=2'], drums='tribal', drums_b2='jig', bass_a='jig', riff_a='gallop', lead='xylo', lead_b='shaku', second='brass', answer='shaku', pad='horn', guitar='nylon', guitar_vol=108, ost='1:2 1:1 3:2 1:1 4:2 3:1 1:3', ost_v='slap', kit=dict(s=65, h=54), timp='X...x...X.....x.X...x...', fill='toms'),
    # sea and ice: gongs in the deep
    'totem_deep': dict(bpm=92, intro='bells', turn='breath', form=['A bq', 'A dbcpq', 'B dbg2pt', 'A dbg2aqt key=1', 'B cpq'], drums='trap', drums_b2='half', bass_a='hold5', riff_a='long', lead='gamelan', lead_b='voice', second='choir', answer='bell', pad='choir', guitar='harp', guitar_vol=100, arp='down', fill='toms'),
    # the storm: a koto as fast as rain
    'totem_storm': dict(bpm=184, intro='riff', turn='drums', form=['A dox', 'A dbg2at', '! dbg', 'B dbg2pt drums=tribal', '- dot n=4 key=1', 'A dog2axt key=3'], drums='dnb', drums_b2='rush', bass_a='pulse', riff_a='tresillo', lead='koto', lead_b='brass', second='shaku', answer='koto', pad='strings', guitar='overdrive', guitar_vol=70, solo='koto',
        ost='1:0.5 1:0.5 5:0.5 1:0.5 7:0.5 1:0.5 5:0.5 1:0.5 8:0.5 1:0.5 7:0.5 1:0.5 5:0.5 4:0.5 3:0.5 1:0.5', ost_v='koto', timp='X..X..X..X..X.X.', fill='burst'),
    # its last stand
    'totem_final': dict(bpm=162, intro='choir', turn='run', form=['A dbgut', 'B dbg2pt drums=tribal', 'A dbg2axt', '- dot n=4', 'A dbg2apxt key=3', 'B dbg2apt key=3'], drums='gallop', drums_b2='gallop', bass_a='gallop', riff_a='stabs', riff_b='sync', lead='brass', lead_b='shaku', second='choir', answer='koto', pad='choir', guitar='power', ost='1:1 3:1 5:1 1:1 8:1 7:1 5:1 3:1', ost_v='koto', timp='X..x..X...x.X.x.', fill='toms'),

    # ======================================================= guests: the tunes are theirs, the band is new
    'wally':          dict(bpm=100, intro='solo', turn='breath', form='ballad', drums='soft', drums_b='tick', bass_a='hold5', riff_a='late', lead='oboe', lead_b='piano', second='flute', answer='horn', pad='strings', guitar='harp', guitar_vol=112, arp='up', fill='roll'),
    'barry':          dict(bpm=200, intro='count', turn='none', form=['A dbgx', 'B dbg2', 'A dbg2ah', '! dbg', 'H dbg2x key=2', 'B dbg2ax key=2'], drums='ska', drums_b2='punk', bass_a='walk', riff_a='skank', lead='sq50', lead_b='trumpet', second='brass', answer='trumpet', pad='organ', guitar='organ', guitar_vol=80, solo='accordion', bass='finger', fill='burst'),
    'hop':            dict(bpm=170, intro='call', turn='run', form='rondo', drums='march', drums_b2='drive', drums_c='dance', bass_a='jump', riff_a='stabs', lead='flute', lead_b='brass', lead_c='accordion', second='accordion', answer='trumpet', pad='strings', guitar='nylon', guitar_vol=110, fill='roll'),
    'gladion':        dict(bpm=174, intro='alarm', turn='stop', form=['- do n=4', 'A doh', 'A dbg2e', 'B dbgcp drums=half', '! dbgs', 'A dbg2axs key=2'], drums='electro', bass_a='synco', riff_a='sync', lead='saw', lead_b='overdrive', second='sqs', answer='hit', pad='choir', guitar='chug', guitar_vol=90, solo='saw', ost='1:1 r:0.5 1:0.5 1:0.5 3:0.5 1:1 7:1 1:1 5:1 4:1', ost_v='chug', fill='burst'),
    'marnie':         dict(bpm=134, intro='riff', turn='stop', form=['A doe', 'A dbg2', 'B dbg2p', '- do n=4', '? dbgc', 'A dog2ax key=2'], drums='garage', drums_b2='punk', bass_a='funk', riff_a='late', lead='overdrive', lead_b='sq25', second='strings', answer='slap', pad='organ', guitar='power', guitar_vol=76, ost='1:1.5 3:0.5 4:0.5 #4:0.5 5:1 r:1 7:1 5:2', ost_v='slap', bass='slap', kit=dict(s=39), fill='stop'),
    'hugh':           dict(bpm=202, intro='rise', turn='drums', form='duel', drums='broken', drums_b2='gallop', bass_a='run', riff_a='stabs', lead='sqs', lead_b='overdrive', second='brass', answer='horn', pad='strings', guitar='overdrive', guitar_vol=72, fill='toms'),
    'n':              dict(bpm=112, intro='solo', turn='breath', form='ballad', drums='trap', drums_b='trap', bass_a='hold5', riff_a='chop', riff_b='long', lead='voice', lead_b='piano', second='strings', answer='harp', pad='voice', guitar='piano', guitar_vol=116, arp='up', arp_rate=1, fill='roll'),
    'aqua':           dict(bpm=148, intro='riff', turn='stop', form='rock', drums='garage', bass_a='reggae', riff_a='skank', lead='brass', lead_b='accordion', second='trumpet', answer='tuba', pad='organ', guitar='accordion', guitar_vol=88, solo='accordion', ost='1:2 3:1 1:1 r:1 5:1 4:1 3:1', ost_v='tuba', fill='stop'),
    'aqua_admin':     dict(bpm=166, intro='call', turn='drums', form='rondo', drums='broken', drums_c='samba', bass_a='synco', riff_a='tresillo', lead='accordion', lead_b='brass', lead_c='tuba', second='tuba', answer='accordion', pad='strings', guitar='overdrive', guitar_vol=70, fill='toms'),
    'aqua_boss':      dict(bpm=140, intro='taiko', turn='drums', form='siege', drums='stomp', drums_b='half', drums_c='stomp', bass_a='stomp', riff_a='stomp', lead='tuba', lead_b='horn', lead_c='brass', second='brass', answer='accordion', pad='choir', guitar='power', guitar_vol=84, ost='1:2 1:1 3:1 5:2 4:1 2:1', ost_v='tuba', hitpat='X.......X...X...', fill='toms'),
    'magma':          dict(bpm=158, intro='riff', turn='drums', form=['- do n=4', 'A dog', 'B dbgc', 'A dbg2s', '- dos n=4 key=1', 'A dbg2axs key=1'], drums='latin', bass_a='latin', riff_a='clave', lead='trumpet', lead_b='overdrive', second='overdrive', answer='nylon', pad='horn', guitar='nylon', guitar_vol=112, ost='1:1 1:0.5 2:0.5 3:1 2:1 1:1 7:1 5:2', ost_v='power', fill='toms'),
    'magma_admin':    dict(bpm=186, intro='crash', turn='stop', form='duel', drums='metal', drums_b2='half', bass_a='pulse', riff_a='tremolo', lead='overdrive', lead_b='brass', second='brass', answer='hit', pad='choir', guitar='chug', guitar_vol=92, fill='burst'),
    'magma_boss':     dict(bpm=128, intro='choir', turn='drums', form=['- dot n=4', 'A dot', 'B dbgpct', 'A dbg2apt', 'C dbg2s', 'A dog2apxt key=3'], drums='bolero', drums_b2='half', drums_c='metal', bass_a='stomp', riff_a='stomp', lead='horn', lead_b='church', lead_c='overdrive', second='tuba', answer='trumpet', pad='choir', guitar='power', guitar_vol=86, ost='1:3 1:1 2:2 b3:1 2:1', ost_v='power', fill='toms'),
    'rocket':         dict(bpm=120, intro='riff', turn='stop', form='jam', drums='funk', bass_a='funk', riff_a='late', lead='brass', lead_b='slap', second='sqs', answer='brass', pad='organ', guitar='epiano', guitar_vol=100, solo='sqs', bass='slap', ost='1:1 r:0.5 1:0.5 7:0.5 1:0.5 r:1 b3:1 4:0.5 #4:0.5 5:1 1:1', ost_v='slap', fill='stop'),
    'rocket_admin':   dict(bpm=176, intro='alarm', turn='run', form=['A dbge', 'A dbg2s', 'C dbgc', 'B dbg2p', '! dbgs', 'A dbg2ahs key=3'], drums='rush', drums_c='funk', bass_a='acid', riff_a='stabs', lead='sqs', lead_b='trumpet', lead_c='acid', second='brass', answer='hit', pad='organ', guitar='chug', guitar_vol=84, solo='organ', fill='burst'),
    'rocket_boss':    dict(bpm=108, intro='bells', turn='stop', form=['- dos n=4', 'A dos', 'B dbgpc', 'A dbg2aps', '? dbgq', 'B dbg2pxs key=2'], drums='trap', drums_b2='electro', bass_a='sub', riff_a='sync', lead='piano', lead_b='brass', second='strings', answer='piano', pad='strings', guitar='piano', guitar_vol=110, ost='1:1.5 1:0.5 r:1 b3:1 2:1.5 1:0.5 #7:2', ost_v='piano', arp='pedal', hitpat='X...............', fill='roll'),
    'galactic':       dict(bpm=130, intro='chip', turn='none', form='club', drums='electro', bass_a='acid', riff_a='off', lead='sqs', lead_b='synth', second='sq12', answer='bell', pad='voice', guitar='saw', guitar_vol=44, ost='1:0.5 1:0.5 8:0.5 7:0.5 5:0.5 7:0.5 4:0.5 5:0.5 1:0.5 1:0.5 8:0.5 9:0.5 7:0.5 5:0.5 4:0.5 3:0.5', ost_v='acid', arp='down', bass='acid', fill='roll'),
    'galactic_admin': dict(bpm=168, intro='riser', turn='riser', form=['A dbgq', 'B dbgcq', 'A dbg2aq', '- doq n=4', 'C dbg2', 'A dbg2hq key=3'], drums='garage', drums_b2='break', drums_c='electro', bass_a='house', riff_a='clave', lead='synth', lead_b='saw', lead_c='sq25', second='saw', answer='sqs', pad='choir', guitar='saw', guitar_vol=48, ost='1:1 5:1 8:1 5:1 7:1 5:1 4:1 2:1', ost_v='synth', arp='wide', bass='synth', fill='burst'),
    'galactic_boss':  dict(bpm=138, intro='bells', turn='breath', form=['B pq', 'A dbgct', 'A dbg2apt', '- dq n=4', 'B dbg2pqt key=3', 'A dbg2aqxt key=3'], drums='half', drums_b2='electro', bass_a='pedal', riff_a='long', lead='voice', lead_b='bell', second='choir', answer='bell', pad='choir', guitar='power', arp='up', bass='synth', fill='roll'),
    'plasma':         dict(bpm=118, intro='fanfare', turn='run', form=['A dbga', 'A dbg2pt', 'B dbgpc', 'H dt n=4', 'A dbg2apt key=1'], drums='march', drums_b2='bolero', bass_a='hold5', riff_a='stomp', lead='horn', lead_b='church', second='trumpet', answer='trumpet', pad='strings', guitar='strings', guitar_vol=80, timp='X...x...X...x.x.', fill='roll'),
    'plasma_admin':   dict(bpm=154, intro='bells', turn='drums', form='epic', drums='metal', drums_b='bolero', bass_a='pulse', riff_a='sixt', lead='church', lead_b='oboe', second='strings', answer='bell', pad='choir', guitar='chug', guitar_vol=86, arp='down', fill='roll'),
    'plasma_boss':    dict(bpm=146, intro='choir', turn='breath', form=['A bp', 'A dbgut', 'C dbg2ps', 'B dbcpqt', 'A dbg2aptx key=1', '- dbgst n=4 key=1'], drums='rush', drums_b2='half', drums_c='blast', bass_a='gallop', riff_a='chug', lead='church', lead_b='voice', lead_c='brass', second='brass', answer='church', pad='choir', guitar='power', fill='toms'),
    'colress':        dict(bpm=164, intro='chip', turn='none', form=['- doq n=4', 'A dohq', 'B dbgq', '? dbgq', 'A dbg2aeq key=2', '! dbg key=2'], drums='break', drums_b2='electro', bass_a='acid', riff_a='clave', lead='sq12', lead_b='glock', second='sqs', answer='xylo', pad='epiano', guitar='epiano', guitar_vol=100, solo='sq50', ost='1:0.5 3:0.5 5:0.5 8:0.5 r:0.5 7:0.5 5:0.5 4:0.5 2:0.5 4:0.5 6:0.5 9:0.5 r:0.5 8:0.5 7:1', ost_v='sqs', arp='up', fill='burst'),
    'flare':          dict(bpm=126, intro='count', turn='riser', form='club', drums='dance', bass_a='octave', riff_a='chop', lead='saw', lead_b='strings', second='brass', answer='glock', pad='strings', guitar='piano', guitar_vol=104, ost='1:1 8:1 1:1 8:1 1:1 8:1 7:1 5:1', ost_v='synth', arp='wide', kit=dict(s=39), bass='synth', fill='roll'),
    'flare_admin':    dict(bpm=150, intro='alarm', turn='stop', form='rondo', drums='garage', drums_b2='house', drums_c='break', bass_a='jump', riff_a='off', lead='brass', lead_b='saw', lead_c='sq25', second='saw', answer='trumpet', pad='organ', guitar='saw', guitar_vol=50, fill='burst'),
    'flare_boss':     dict(bpm=134, intro='solo', turn='run', form=['B dbpc drums=bolero', 'A dbgut', 'A dbg2at', 'H pq lead=LB', 'B dbg2pqt key=2', 'A dbg2apxt key=2'], drums='broken', drums_b2='drive', bass_a='octave', riff_a='push', lead='trumpet', lead_b='strings', second='strings', answer='horn', pad='strings', guitar='piano', guitar_vol=110, arp='up', fill='toms'),
    'skull':          dict(bpm=96, intro='riff', turn='stop', form=['- do n=4', 'A do', 'A dog2s', 'B dbgc', '- dos n=4', 'A dbg2ax key=2'], drums='trap', bass_a='sub', riff_a='late', lead='sq25', lead_b='brass', second='brass', answer='hit', pad='organ', guitar='power', guitar_vol=70, ost='1:1.5 1:0.5 r:1 1:0.5 3:0.5 r:0.5 4:0.5 3:1 1:2', ost_v='slap', kit=dict(s=39), fill='stop', bass='slap'),
    'skull_admin':    dict(bpm=110, intro='count', turn='drums', form='jam', drums='broken', bass_a='synco', riff_a='tresillo', lead='trumpet', lead_b='overdrive', second='organ', answer='slap', pad='organ', guitar='organ', guitar_vol=90, solo='overdrive', bass='slap', fill='stop'),
    'skull_boss':     dict(bpm=104, intro='alarm', turn='stop', form='siege', drums='trap', drums_b='electro', drums_c='stomp', bass_a='sub', riff_a='stomp', lead='overdrive', lead_b='choir', lead_c='brass', second='brass', answer='hit', pad='choir', guitar='power', guitar_vol=92, ost='1:1 1:0.5 1:0.5 b2:1 1:1 r:1 5:0.5 4:0.5 b2:1 1:1', ost_v='power', fill='burst', bass='slap'),
    'yell':           dict(bpm=190, intro='count', turn='stop', form=['A dbg', '? dbgc', 'B dbg2', '- dos n=4', 'A dbg2xs key=2', 'H dbg2ah key=3'], drums='ska', drums_b2='surf', bass_a='octave', riff_a='skank', lead='sq50', lead_b='accordion', second='overdrive', answer='brass', pad='organ', guitar='overdrive', guitar_vol=90, ost='1:1 1:1 5:1 5:1 4:1 4:1 2:1 2:1', ost_v='power', kit=dict(h=54), fill='burst'),
    'yell_admin':     dict(bpm=192, intro='riff', turn='drums', form='rock', drums='blast', drums_b2='punk', bass_a='pulse', riff_a='eighth', lead='overdrive', lead_b='sq50', second='sq50', answer='hit', pad='organ', guitar='chug', guitar_vol=92, solo='overdrive', ost='1:0.5 1:0.5 3:1 1:0.5 1:0.5 4:1 1:0.5 1:0.5 5:1 4:1 3:1', ost_v='chug', fill='burst'),
    'yell_boss':      dict(bpm=126, intro='solo', turn='stop', form=['B bgp', 'A dbg', 'A dbg2a', '! dbgp', 'B dbg2pt key=2', 'A dbg2axt key=2'], drums='half', drums_b2='half', bass_a='walk', riff_a='long', lead='voice', lead_b='overdrive', second='organ', answer='overdrive', pad='organ', guitar='organ', guitar_vol=86, solo='overdrive', fill='toms'),
    'aether':         dict(bpm=122, intro='chip', turn='breath', form=['A dbgq', 'A dbgcpq', 'B pq', 'C dbg2q', 'A dbg2aeq key=2'], drums='garage', drums_c='house', bass_a='hold5', riff_a='off', lead='synth', lead_b='voice', lead_c='glock', second='strings', answer='glock', pad='voice', guitar='epiano', guitar_vol=100, arp='wide', bass='synth', fill='roll'),
    'aether_admin':   dict(bpm=152, intro='count', turn='none', form='duel', drums='electro', drums_b2='garage', bass_a='walk', riff_a='chop', lead='oboe', lead_b='sqs', second='pizz', answer='xylo', pad='strings', guitar='pizz', guitar_vol=112, fill='stop'),
    'aether_boss':    dict(bpm=158, intro='bells', turn='breath', form='epic', drums='break', drums_b='tick', bass_a='octave', riff_a='sync', lead='choir', lead_b='glock', second='voice', answer='harp', pad='voice', guitar='harp', guitar_vol=104, arp='up', fill='roll'),
    'cosmos':         dict(bpm=116, intro='count', turn='none', form='song', drums='dance', drums_c='tick', bass_a='walk', riff_a='chop', lead='xylo', lead_b='trumpet', lead_c='epiano', second='epiano', answer='trumpet', pad='organ', guitar='epiano', guitar_vol=104, arp='pedal', bass='synth', fill='stop'),
    'cosmos_admin':   dict(bpm=140, intro='riser', turn='riser', form=['A dbge', 'B dbgcq', 'A dbg2aq', 'H bpq', '? dbgq', 'A dbg2ax key=3'], drums='dance', drums_b2='electro', bass_a='acid', riff_a='tresillo', lead='saw', lead_b='epiano', second='voice', answer='sqs', pad='strings', guitar='epiano', guitar_vol=104, arp='down', bass='acid', fill='burst'),
    'cosmos_boss':    dict(bpm=148, intro='fanfare', turn='run', form=['- doq n=4', 'A dogq', 'B dbgcp', 'A dbg2aq', 'H dbqs', 'A dog2apx key=3'], drums='electro', drums_b2='dance', bass_a='acid', riff_a='stabs', lead='synth', lead_b='trumpet', second='saw', answer='brass', pad='choir', guitar='power', guitar_vol=70, arp='wide', fill='toms', ost='1:1 1:1 r:0.5 5:0.5 7:1 1:1 1:1 8:1 7:1', ost_v='synth'),
    'cynthia':        dict(bpm=180, intro='solo', turn='run', form=['A bgq', 'A dbgut', 'B dbg2pt', 'A dbg2aqt', 'C bpq', 'B dbg2ptx key=3', 'A dbg2aptx key=3'], drums='gallop', drums_b2='rush', bass_a='run', riff_a='chop', lead='piano', lead_b='strings', lead_c='piano', second='strings', answer='brass', pad='strings', guitar='piano', guitar_vol=114, arp='wide', fill='roll'),
    'leon':           dict(bpm=154, intro='fanfare', turn='stop', form=['A dbgat', 'B dbg2p', 'A dbg2axt', '- dos n=4', '! dbgp', 'A dbg2apxt key=3'], drums='rush', drums_b2='drive', bass_a='classic', riff_a='push', lead='brass', lead_b='saw', second='trumpet', answer='trumpet', pad='choir', guitar='overdrive', ost='1:1 1:1 5:1 1:1 6:1 5:1 3:1 5:1', ost_v='power', hitpat='X.....X.....X...', fill='burst'),
    'diantha':        dict(bpm=124, intro='solo', turn='breath', form='ballad', drums='house', drums_b='tick', bass_a='walk', riff_a='chop', lead='oboe', lead_b='harp', second='strings', answer='harp', pad='strings', guitar='harp', guitar_vol=108, arp='up', fill='roll'),
    'alder':          dict(bpm=130, intro='taiko', turn='drums', form=['A dbt', 'A dbg2at', 'B dbgpc', '- dt n=4', 'A dbg2aptx key=2', 'B dbg2pt key=2'], drums='tribal', drums_b2='samba', bass_a='tango', riff_a='push', lead='horn', lead_b='shaku', second='brass', answer='koto', pad='strings', guitar='nylon', guitar_vol=112, timp='X..x..X.X..x..X.', fill='toms', kit=dict(h=63)),
    'mustard':        dict(bpm=136, intro='call', turn='stop', form='jam', drums='broken', bass_a='hold5', riff_a='late', lead='koto', lead_b='shaku', second='pizz', answer='shaku', pad='strings', guitar='koto', guitar_vol=112, solo='koto', fill='stop', kit=dict(s=40, h=63)),
    'zinnia':         dict(bpm=182, intro='choir', turn='drums', form='epic', drums='samba', drums_b='tribal', bass_a='jump', riff_a='stabs', lead='voice', lead_b='koto', second='brass', answer='koto', pad='choir', guitar='overdrive', guitar_vol=70, arp='down', fill='toms'),
    'lillie':         dict(),
}

# a smaller, slower form for the moment in which somebody spots you. Each has its own beginning and its own gait
ENC = {
    'corvin':   dict(bpm=132, enc_intro='count', enc_form=['H bg', 'H dbgc drums=tick', 'B dbgp drums=waltz'], lead='piano'),
    'linnea':   dict(bpm=124, enc_intro='chip', enc_form=['A dbgq', 'H dbg2a'], lead='whistle', drums='garage'),
    'licht':    dict(bpm=104, enc_intro='choir', enc_form=['- dbgp n=2', 'A dbgpe'], drums='dance', bass_a='pump', lead='choir'),
    'eternity': dict(bpm=118, enc_intro='bells', enc_form=['- doq n=2', 'A dox'], lead='glock'),
    'flare':    dict(bpm=112, enc_intro='count', enc_form=['- do n=2', 'H dog', 'H dog2'], drums='dance', lead='sq25'),
    'skull':    dict(bpm=88, enc_intro='riff', enc_form=['H do', 'H do2s'], lead='whistle'),
    'aether':   dict(bpm=106, enc_intro='chip', enc_form=['H bgq', 'H dbgcq', 'B pq'], lead='glock', drums='tick'),
    'galactic': dict(bpm=114, enc_intro='riser', enc_form=['- doq n=4', 'H dohq'], lead='sq12'),
    'plasma':   dict(bpm=96, enc_intro='fanfare', enc_form=['H dbgt', 'H dbg2at'], drums='bolero', lead='trumpet'),
    'cosmos':   dict(bpm=108, enc_intro='count', enc_form=['A dbg', 'H dbg2'], drums='tick', lead='pizz', guitar='epiano'),
    'rocket':   dict(bpm=100, enc_intro='riff', enc_form=['- do n=2', 'A dbge'], lead='brass', drums='funk'),
    'gladion':  dict(bpm=128, enc_intro='alarm', enc_form=['H do', 'H dbg2e'], lead='overdrive', drums='half'),
    'marnie':   dict(bpm=126, enc_intro='crash', enc_form=['- do n=2', 'H dbg', 'H dbg2p'], lead='sq25', drums='punk', guitar='chug'),
    'hop':      dict(bpm=134, enc_intro='call', enc_form=['A dbga', 'H dbg2'], drums='march', lead='flute'),
    'barry':    dict(bpm=170, enc_intro='count', enc_form=['H dbgx', 'H dbg2', 'B dbg2a'], drums='ska', lead='trumpet'),
    'cynthia':  dict(bpm=92, enc_intro='solo', enc_form=['H q', 'A bpq'], lead='piano'),
    'leon':     dict(bpm=120, enc_intro='fanfare', enc_form=['- dbgt n=2', 'A dbg2a'], drums='stomp', bass_a='stomp', riff_a='stomp', lead='trumpet'),
    'diantha':  dict(bpm=88, enc_intro='solo', enc_form=['A bpq'], lead='harp'),
    'alder':    dict(bpm=104, enc_intro='taiko', enc_form=['H dbt', 'H dbg2t'], lead='horn'),
    'n':        dict(bpm=80, enc_intro='solo', enc_form=['H pq', 'B bpq'], lead='piano', lead_b='voice'),
    'mustard':  dict(bpm=98, enc_intro='call', enc_form=['H dbg', 'H dbgc'], drums='tribal', bass_a='sub', lead='shaku'),
    'zinnia':   dict(bpm=110, enc_intro='choir', enc_form=['A dbgp', 'H dbg2'], drums='tribal', lead='koto'),
    'lillie':   dict(bpm=100, enc_intro='chip', enc_form=['A bgq', 'H dbg2p drums=soft'], lead='flute', guitar='epiano', guitar_vol=104, second='strings', bass_a='hold5', riff_a='off'),
}


def style(name, spec):
    """the theme as it is played: themes.py, then this file. A tune of another meter than the band's is not mixed up: the styles that
    change the meter bring their own tunes"""
    out = dict(spec)
    st = STYLES.get(name, {})
    if st.get('bar', 8) != spec.get('bar', 8) and 'A' not in st:
        st = dict(st, bar=spec.get('bar', 8))
    for k in ('drums_b', 'drums_b2', 'drums_c', 'bass_b', 'riff_b', 'second_b', 'lead_c', 'b_shift', 'c_shift', 'arp'):
        out.pop(k, None) if k not in st else None
    out.update(st)
    if name in ENC:
        out['enc'] = ENC[name]
    return out
