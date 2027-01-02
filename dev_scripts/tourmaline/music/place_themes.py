"""Tourmaline: the music of the world outside battles: title, towns, ways, houses, scenes, riding. All composed for this game.
Notation of the tunes: arranger.py. Sections: forms.py, and two more letters here:
  k  the accompaniment (comp=... who: comp_v)      r  hand percussion (perc=...)
make_place_music.py writes them; only some: make_place_music.py coralia title

THE TURMALIN MOTIF  sol la DO - mi re  (5:1 6:1 8:3 10:1 9:2)
It is the first thing one hears (title), it is home (coralia, as a music box in the houses), it looks back from the boat
(sailing), it goes wrong in the nightmare and shines from the lighthouse. Places without it belong to somebody else:
MOSSGROVE dances, PALMERA strolls, TEAM LICHT has its hymn."""

PLACES = {
    # the whole region in one look: drums like surf, horns, then everybody
    'title': dict(name='mus_title', key='D', mode='major', bpm=132, lead='horn', lead_b='strings', second='trumpet', answer='brass', pad='choir', guitar='strings', guitar_vol=60,
        comp='trem', comp_v='strings', drums='march', drums_b='half', bass_a='pulse', bass_b='long', riff_a='sync', vol=1.2, perc='none', intro='swell', turn='riser', arp='wide', loud=True,
        form=['A bpq lead=horn', 'A dbg2apqt lead=trumpet', 'B bk2pq perc=none', 'B dbg2apt drums=half lead=brass', 'H pq lead=glock', 'A dbg2aptq lead=trumpet key=2', 'B dbg2aptxq lead=brass key=2 drums=march'],
        A=['5:1 6:1 8:4 10:2', '9:6 8:2', '5:1 6:1 8:4 10:2', '12:6 r:2', '11:3 10:1 9:2 8:2', '10:3 9:1 6:4', '8:2 6:2 9:2 7:2', '8:6 r:2'],
        B=['10:3 11:1 12:4', '11:2 10:2 9:4', '8:3 9:1 10:4', '9:2 8:2 6:4', '6:3 8:1 11:4', '10:2 9:2 8:2 10:2', '9:8', '-:4 5:2 7:2'],
        chA='0M 7M/9m 2m 7M 2m/9m 2m 2m/7M 0M', chB='5M/0M 7M 0M/9m 5M 2m 9m 2m 7M'),
    # CORALIA ISLE: morning, laundry in the wind, the sea at the end of every lane
    'coralia': dict(key='F', mode='major', bpm=108, lead='flute', lead_b='nylon', second='strings', answer='glock', pad='strings', comp='arp', comp_v='harp', walk='latin', perc='island', sea=True, intro='comp', arp='up',
        form=['A kbr', 'A kbr2a lead=LB', 'B kbrcp lead=oboe', 'A kbr2ape', 'B kbr2pq lead=strings', 'H kp lead=epiano', 'A kbr2apq key=2'],
        A=['5:1 6:1 8:3 10:1 9:2', '8:1 6:1 5:6', '5:1 6:1 8:3 10:1 12:2', '11:1 10:1 9:6', '8:1 9:1 10:3 8:1 6:2', '9:3 8:1 6:2 5:2', '4:1 5:1 6:3 8:1 7:2', '8:6 r:2'],
        B=['10:4 9:2 8:2', '9:3 10:1 5:4', '6:2 8:2 11:3 10:1', '10:2 9:6', '12:4 11:2 10:2', '11:3 9:1 6:4', '8:2 9:2 10:2 11:2', '9:4 7:4'],
        chB='0M 7M 5M/2m 0M/7M 0M/7M 2m/5M 5M/2m 7M'),
    # the motif in three, wound up with a key and put on the shelf
    'coralia_home': dict(key='Bb', mode='major', bpm=100, bar=6, lead='glock', lead_b='epiano', second='flute', answer='harp', pad='strings', comp='waltz', comp_v='piano', walk='long', perc='none', intro='comp',
        form=['A k', 'A kb2 lead=epiano', 'B kbp lead=flute', 'A kb2e', 'B kbcp lead=epiano'],
        A=['5:1 6:1 8:3 r:1', '10:2 9:4', '8:1 6:1 5:4', '3:4 r:2', '4:1 5:1 6:3 r:1', '9:2 8:4', '7:2 6:2 2:2', '5:5 r:1', '5:1 6:1 8:3 r:1', '10:2 12:4', '11:1 10:1 8:4', '6:4 r:2', '4:1 5:1 6:2 8:2', '10:2 9:2 7:2', '8:6', '-:4 r:2'],
        B=['6:3 7:1 8:2', '10:4 8:2', '9:3 8:1 6:2', '5:6', '4:3 5:1 6:2', '8:4 6:2', '5:2 3:2 6:2', '5:6', '6:3 7:1 8:2', '10:4 11:2', '12:3 10:1 8:2', '9:6', '11:2 10:2 9:2', '8:2 6:2 4:2', '5:6', '7:6']),
    # the two beaches: a steel band, a parasol, nobody wears shoes
    'coralia_beach': dict(key='E', mode='major', bpm=126, lead='xylo', lead_b='whistle', second='xylo', answer='trumpet', pad='accordion', comp='strum', comp_v='nylon', walk='latin', perc='calypso', sea=True, intro='comp', turn='stop',
        form=['A kbr', 'A kbr2a', 'B kbr2 lead=whistle', '? kbrp', '! kbr lead=trumpet n=4', 'B kbr2a lead=accordion', 'A kbr2ah key=2'],
        A=['8:1 8:1 r:1 6:1 5:1 3:1 5:2', '6:1 6:1 r:1 8:1 6:1 5:3', '8:1 8:1 r:1 10:1 9:1 8:1 6:2', '5:1 6:1 r:1 9:3 r:2', '8:1 8:1 r:1 6:1 5:1 3:1 5:2', '4:1 4:1 r:1 6:1 8:1 11:1 10:2', '9:1 8:1 r:1 6:1 7:1 9:1 7:2', '8:3 r:5'],
        B=['12:3 10:3 8:2', '9:1 10:1 r:1 6:3 r:2', '11:3 9:3 6:2', '8:1 9:1 r:1 5:3 r:2', '12:3 10:3 13:2', '12:1 10:1 r:1 8:3 6:2', '4:1 6:1 8:1 9:2 11:1 9:2', '7:4 5:4']),
    # the last evening of the island: a guitar at the fire, stars, something nobody says
    'coralia_night': dict(key='A', mode='major', bpm=80, lead='nylon', lead_b='flute', second='voice', answer='glock', pad='strings', comp='arp', comp_v='harp', walk='half', perc='none', sea=True, intro='comp',
        form=['A k', 'A kb2', 'B kbpc', 'A kbpe lead=flute', 'B kb2pq lead=voice'],
        A=['5:1 6:1 8:4 10:2', '9:3 8:1 5:4', '6:1 8:1 9:3 8:1 6:2', '5:6 r:2', '5:1 6:1 8:4 12:2', '11:3 10:1 8:4', '6:2 9:2 8:2 7:2', '8:6 r:2'],
        B=['10:3 9:1 10:2 12:2', '11:2 9:2 6:4', '9:3 8:1 9:2 11:2', '10:6 r:2', '13:3 12:1 10:2 8:2', '9:2 11:2 10:4', '8:3 6:1 9:2 8:2', '7:4 5:4'],
        chA='0M 9m 2m 7M 0M 5M 2m/7M 0M', chB='5M 2m 7M 0M 9m 5M 2m 7M'),
    # the way to the lighthouse: wind from the left, twelve steps to a verse. A shanty
    'coralia_coast': dict(key='G', mode='mixolydian', bpm=126, bar=12, lead='whistle', lead_b='accordion', second='oboe', answer='horn', pad='accordion', comp='jig', comp_v='nylon', walk='jig', perc='jig', sea=True, intro='comp', turn='none',
        form=['A kbr', 'A kbr2', 'B kbrp lead=accordion', 'A kbr2ae', 'B kbr2p lead=horn', 'A kbr2ah key=2'],
        A=['8:2 9:1 10:2 8:1 9:2 7:1 5:3', '8:2 9:1 10:2 12:1 11:6', '10:2 11:1 10:2 8:1 7:2 8:1 9:3', '5:2 7:1 8:9', '8:2 9:1 10:2 8:1 9:2 7:1 5:3', '4:2 5:1 7:2 8:1 9:6', '12:2 11:1 10:2 8:1 9:2 8:1 7:3', '8:9 r:3'],
        B=['12:3 12:2 10:1 11:3 9:3', '10:3 10:2 8:1 7:6', '11:3 11:2 9:1 10:3 8:3', '9:2 10:1 9:2 7:1 5:6', '12:3 12:2 10:1 11:3 9:3', '10:3 8:3 7:6', '4:2 5:1 7:2 8:1 9:2 10:1 11:3', '9:6 7:6'],
        chA='0M 5M/7M 5M/10M 0M 0M 10M 5M/10M 0M', chB='0M/10M 5M/10M 5M/0M 10M 0M/10M 5M/10M 7m 10M/7m'),
    # the path inland: the first real adventure, one foot before the other, and a whistle on the lips
    'coralia_forest': dict(key='Bb', mode='major', bpm=138, lead='trumpet', lead_b='flute', second='oboe', answer='pizz', pad='strings', comp='rock', comp_v='pizz', walk='drive', perc='pop', intro='call', turn='stop', vol=.95,
        form=['A kbru', 'A kbr2a', 'B kbrp lead=flute', 'A kbr2ap', 'C kp2 lead=oboe', 'B kbr2pq lead=strings', 'A kbr2ahp key=2'],
        A=['5:2 5:1 6:1 8:2 5:2', '10:3 9:1 8:4', '6:2 6:1 8:1 9:2 6:2', '11:3 10:1 9:4', '10:2 10:1 11:1 12:2 10:2', '9:2 8:1 9:1 6:4', '4:1 5:1 6:1 8:1 7:2 9:2', '8:6 r:2'],
        B=['12:4 10:4', '11:2 10:1 9:1 8:4', '6:2 8:2 11:2 10:2', '9:6 r:2', '12:4 10:4', '13:2 12:1 10:1 8:4', '9:2 11:2 10:2 9:2', '9:4 7:4'],
        C=['3:2 5:2 8:4', '7:2 6:2 3:4', '4:2 6:2 9:4', '8:2 7:2 5:4']),
    # MOSSGROVE: the harvest dance, wooden shoes, the miller plays the accordion
    'mossgrove': dict(key='D', mode='major', bpm=152, lead='accordion', lead_b='oboe', second='flute', answer='xylo', pad='strings', comp='polka', comp_v='pizz', walk='polka', perc='polka', intro='comp', turn='stop',
        form=['A kbr', 'A kbr2 lead=flute', 'B kbrp lead=oboe', 'A kbr2a', 'B kbr2cp lead=nylon', '? kbrp', 'A kbr2ah key=2'],
        A=['1:1 2:1 3:1 5:1 6:2 5:2', '3:1 5:1 3:1 1:1 2:4', '1:1 2:1 3:1 5:1 8:2 6:2', '5:1 6:1 5:1 3:1 5:4', '10:1 9:1 8:1 6:1 8:2 9:2', '6:1 8:1 6:1 5:1 3:4', '2:1 3:1 4:1 6:1 5:2 7:2', '8:3 5:1 8:2 r:2'],
        B=['10:2 10:1 11:1 10:2 8:2', '9:2 9:1 10:1 9:2 7:2', '8:2 8:1 9:1 8:2 6:2', '5:2 6:2 7:4', '10:2 10:1 11:1 12:2 10:2', '11:2 9:1 8:1 6:4', '8:1 9:1 10:1 8:1 9:2 6:2', '7:2 6:2 5:4'],
        chA='0M 7M 0M/5M 7M 0M/7M 0M 2m/7M 0M', chB='0M 7M 9m/5M 7M 0M 5M 0M/2m 7M'),
    # in the houses: the same dance, tired and happy, feet in front of the stove
    'mossgrove_home': dict(key='G', mode='major', bpm=72, bar=6, lead='oboe', lead_b='nylon', second='strings', answer='glock', pad='strings', comp='arp', comp_v='nylon', walk='long', perc='none', intro='comp',
        form=['A kb', 'B kbc lead=nylon', 'A kb2p', 'B kb2p lead=flute'],
        A=['1:2 2:1 3:2 5:1', '6:2 5:1 3:3', '4:2 6:1 5:2 3:1', '2:6', '1:2 2:1 3:2 5:1', '8:2 7:1 6:3', '5:2 4:1 2:2 7:1', '8:5 r:1'],
        B=['10:3 9:1 8:2', '6:3 8:3', '9:3 8:1 7:2', '5:6', '4:3 5:1 6:2', '8:3 5:3', '6:2 5:1 4:2 2:1', '5:3 7:3']),
    # the laboratory: tubes, lamps, a professor who counts out loud and hums in between
    'lab': dict(key='C', mode='lydian', bpm=122, lead='sqs', lead_b='epiano', second='pizz', answer='bell', pad='epiano', comp='tick', comp_v='pizz', walk='sync', perc='electro', intro='chip', turn='none',
        form=['A kbr', 'A kbrax', 'B kbrp lead=epiano', 'H kr lead=xylo', 'A kbr2aq', 'B kbr2p lead=flute'],
        A=['1:1 3:1 5:1 8:1 7:1 5:1 4:2', '5:1 3:1 r:1 2:1 3:4', '1:1 3:1 5:1 8:1 9:1 8:1 6:2', '5:1 7:1 r:1 6:1 5:4', '6:1 8:1 6:1 4:1 5:1 3:1 2:2', '3:1 5:1 r:1 7:1 9:4', '8:1 7:1 5:1 3:1 4:1 2:1 7:2', '8:3 r:5'],
        B=['10:3 9:1 7:2 8:2', '9:3 7:1 5:4', '6:3 7:1 9:2 8:2', '7:6 r:2', '10:3 9:1 7:2 11:2', '10:2 9:2 6:4', '5:2 6:2 7:2 9:2', '8:4 7:4'],
        chA='0M 2M/4m 0M/9m 7M 9m/2M 4m/7M 2M/7M 0M', chB='9m/2M 7M 9m/2M 7M 9m/2M 9m/2M 7M 9m/7M'),
    # the BLOSSOM WOODS: five beats, petals that fall upwards
    'blossom_woods': dict(key='C#', mode='aeolian', bpm=112, bar=10, lead='shaku', lead_b='koto', second='choir', answer='glock', pad='choir', comp='arp', comp_v='harp', walk='taiko', perc='five', intro='bells', turn='none', arp='up',
        form=['A kb', 'A kbr2', 'B kbrp lead=koto', 'A kbr2aep', '! kbrp lead=koto n=4', 'B kbr2pq lead=choir'],
        A=['1:3 3:1 5:2 4:2 3:2', '5:6 7:4', '8:3 7:1 5:2 4:2 5:2', '3:8 r:2', '4:3 5:1 7:2 8:2 9:2', '8:3 7:3 5:4', '4:3 3:1 2:2 1:2 2:2', '1:8 r:2'],
        B=['8:3 9:3 10:4', '9:3 7:3 5:4', '6:3 8:3 10:4', '9:8 r:2', '8:3 9:3 12:4', '11:3 10:3 8:4', '7:2 8:2 7:2 5:2 4:2', '5:6 7:4']),
    # the lighthouse in the hands of TEAM LICHT: the clockwork grinds, far below something breathes
    'lighthouse': dict(key='C', mode='harmonic', bpm=96, lead='bell', lead_b='strings', second='choir', answer='horn', pad='strings', comp='tick', comp_v='pizz', walk='pulse8', perc='clock', sea=True, intro='bells', turn='none',
        form=['A kr', 'A kbrc', 'B kbrp lead=strings', 'A kbr2p lead=oboe', 'C kbrp lead=horn', 'B kbr2pq lead=choir'],
        A=['5:1 6:1 8:3 7:1 5:2', '6:1 5:1 3:6', '4:1 5:1 6:3 5:1 2:2', '3:6 r:2', '5:1 6:1 8:3 10:1 9:2', '8:1 7:1 5:6', '4:1 3:1 2:2 7:2 6:2', '5:6 r:2'],
        B=['8:6 7:2', '8:2 9:2 10:4', '9:6 8:2', '7:8', '6:6 5:2', '6:2 7:2 8:4', '5:3 4:1 3:2 2:2', '2:4 7:4'],
        C=['1:4 5:4', '4:3 3:1 2:4', '1:4 6:4', '5:8']),
    # its light is golden again: the motif looks out over the sea
    'lighthouse_day': dict(key='Eb', mode='major', bpm=104, lead='horn', lead_b='flute', second='strings', answer='glock', pad='strings', comp='arp', comp_v='harp', walk='half', perc='light', sea=True, intro='comp', turn='none',
        form=['A kbp', 'A kbr2ap lead=flute', 'B kbrcp lead=strings', 'A kbr2apq lead=trumpet', 'B kbr2pq lead=flute key=2'],
        A=['5:1 6:1 8:3 10:1 9:2', '8:1 9:1 10:6', '5:1 6:1 8:3 10:1 12:2', '11:1 10:1 9:6', '13:3 12:1 10:2 8:2', '9:1 10:1 11:3 9:1 6:2', '8:3 6:1 9:2 7:2', '8:6 r:2'],
        B=['12:4 10:2 8:2', '11:4 9:4', '10:4 8:2 6:2', '9:6 r:2', '11:4 9:2 6:2', '10:3 9:1 8:4', '6:2 8:2 9:2 10:2', '9:4 7:4']),
    # the nightmare: the lullaby of CORALIA on a broken music box. Every bar lacks its last beat, a heart beats below,
    # then it notices that one is listening, runs after one - and is suddenly quite near and quite soft
    'nightmare': dict(key='C#', mode='locrian', bpm=92, bar=7, lead='glock', lead_b='choir', second='voice', answer='bell', pad='strings', comp='arp', comp_v='harp', walk='long', perc='limp', intro='none', turn='none', arp='down',
        drums='broken', drums_b2='motor', riff_a='long', guitar='harp', guitar_vol=74, ost='1:1 1:1 b2:1 1:1 4:1 b2:1 1:1', ost_v='acid', ost_move=False,
        form=['A r', 'A kr2e', 'A kbrcp', 'B bprq lead=choir', 'H dobp lead=church', 'A dob2pe lead=saw key=1 drums=motor', 'B dbpcqt lead=voice', 'H r lead=voice up=-12', 'A kre key=-1'],
        A=['5:1 6:1 8:2 10:2 9:1', '8:1 6:1 5:5', '5:1 6:1 8:2 9:2 b8:1', '8:5 r:2', '4:1 5:1 7:2 8:2 6:1', '5:1 3:1 2:5', '4:1 5:1 6:2 5:2 2:1', '1:5 r:2'],
        B=['8:5 9:2', '8:3 5:4', '10:5 9:2', '5:7', '6:3 8:4', '5:3 2:4', '4:3 3:2 2:2', '5:7']),
    # FROSTHORN, the slopes: an alphorn over the valley, goats, loose stones, one foot before the other
    'frosthorn': dict(key='Eb', mode='mixolydian', bpm=132, lead='horn', lead_b='strings', second='trumpet', answer='flute', pad='strings', comp='rock', comp_v='nylon', walk='drive', perc='pop', intro='call', turn='run', arp='wide',
        drums='march', drums_b2='half', riff_a='sync', guitar='strings', guitar_vol=66,
        form=['A kbr', 'A kbr2a', 'B kbrp lead=trumpet', 'A dbk2apt lead=brass', 'C kp2 lead=oboe', 'B dbkpqt drums=half lead=strings', 'A dbk2aptq lead=trumpet key=2'],
        A=['1:2 5:2 8:3 7:1', '8:2 5:2 4:2 5:2', '1:2 5:2 8:3 9:1', '10:2 9:1 8:1 9:4', '12:3 11:1 10:2 8:2', '11:3 10:1 9:2 7:2', '8:2 7:1 5:1 4:2 7:2', '8:6 r:2'],
        B=['12:6 10:2', '11:4 9:4', '10:3 11:1 10:2 8:2', '7:6 r:2', '8:3 9:1 10:2 12:2', '13:4 11:4', '10:2 9:2 8:2 7:2', '9:4 5:4'],
        C=['3:2 5:2 8:4', '7:2 4:2 5:4', '4:2 6:2 9:4', '8:2 7:2 5:4']),
    # the snow above it: everything is far away. Glass, breath, steps; the alphorn of below, slow, under the ice
    'frosthorn_snow': dict(key='B', mode='lydian', bpm=84, lead='glock', lead_b='flute', second='harp', answer='horn', pad='choir', comp='arp', comp_v='harp', walk='half', perc='light', intro='bells', turn='none', arp='up',
        form=['A kp', 'A kbr2pa', 'B kbrcp lead=flute', 'A kbr2pqe lead=voice', 'H pq lead=horn up=-12', 'B kbr2pqa lead=strings'],
        A=['1:1 5:1 8:4 7:2', '9:2 8:1 7:1 5:4', '1:1 5:1 8:4 10:2', '11:2 10:1 8:1 9:4', '12:3 11:1 10:2 7:2', '8:2 5:2 6:4', '5:1 6:1 7:2 9:2 7:2', '8:6 r:2'],
        B=['10:6 9:1 8:1', '7:4 5:4', '8:3 9:1 10:2 12:2', '11:6 r:2', '13:4 12:2 10:2', '9:3 8:1 7:4', '6:2 8:2 9:2 7:2', '8:4 5:4']),
    # FIRNHEIM: smoke from the chimneys, wooden sledges, bells at the door; warm because it is cold outside
    'firnheim': dict(key='G', mode='major', bpm=116, bar=12, lead='oboe', lead_b='accordion', second='flute', answer='glock', pad='strings', comp='jig', comp_v='pizz', walk='jig', perc='clog', intro='comp', turn='none',
        form=['A kbr', 'A kbr2a', 'B kbrp lead=accordion', 'A kbr2ap lead=flute', 'B kbr2pq lead=strings', 'A kbr2apq key=2 lead=glock'],
        A=['5:2 6:1 5:2 3:1 5:3 8:3', '7:2 8:1 7:2 5:1 6:6', '4:2 5:1 6:2 8:1 7:3 5:3', '6:2 5:1 3:2 2:1 2:6', '5:2 6:1 5:2 3:1 5:3 10:3', '9:2 10:1 9:2 7:1 8:6', '6:2 7:1 8:2 9:1 8:3 7:3', '8:9 r:3'],
        B=['10:3 10:2 9:1 8:3 5:3', '9:3 9:2 8:1 7:6', '8:3 8:2 7:1 6:3 8:3', '7:9 r:3', '10:3 10:2 11:1 12:3 10:3', '11:3 10:3 9:6', '8:2 9:1 8:2 6:1 5:3 7:3', '9:6 7:6']),
    # the ice halls of the trial: drops, a choir inside the glacier, something walks above one's head
    'frost_cave': dict(key='D', mode='phrygian', bpm=76, lead='bell', lead_b='voice', second='choir', answer='glock', pad='choir', comp='arp', comp_v='harp', walk='pulse8', perc='heart', intro='bells', turn='none', arp='down',
        form=['A kp', 'A kbrc', 'B kbrp lead=voice', 'A kbr2pe lead=shaku', 'B kbr2pqt lead=horn'],
        A=['5:3 4:1 5:4', '8:3 7:1 5:4', '6:3 5:1 4:2 2:2', '1:6 r:2', '5:3 4:1 5:2 8:2', '9:3 8:1 7:4', '6:2 5:2 4:2 2:2', '1:6 r:2'],
        B=['8:6 9:2', '8:4 7:4', '6:4 8:4', '5:8', '9:6 8:2', '7:4 5:4', '4:2 5:2 4:2 2:2', '1:8']),
    # PALMERA: the harbour plays cards, the boats come home, a bossa for grown-ups
    'palmera': dict(key='D', mode='major', bpm=128, lead='nylon', lead_b='trumpet', second='flute', answer='epiano', pad='epiano', comp='bossa', comp_v='epiano', walk='latin', perc='bossa', sea=True, intro='comp', turn='none',
        form=['A kbr', 'A kbr2 lead=flute', 'B kbrp lead=trumpet', '! kbrp lead=epiano n=8', 'A kbr2ap', 'B kbr2p lead=accordion'],
        A=['7:3 8:1 10:3 9:1', '-:2 7:2 5:4', '6:3 8:1 9:3 8:1', '-:2 6:2 3:4', '4:3 6:1 8:3 7:1', '-:2 6:2 9:4', '8:3 7:1 6:2 2:2', '5:6 r:2'],
        B=['10:2 12:3 10:1 9:2', '8:3 6:5', '9:2 11:3 9:1 8:2', '7:3 5:5', '8:2 10:3 8:1 7:2', '6:3 4:5', '3:2 6:2 5:2 2:2', '5:4 7:4'],
        chA='0M 9m 2m 7M 5M 7M 2m 7M', chB='9m 5M 2m 7M 0M 5M 2m 7M'),
    'palmera_home': dict(key='A', mode='major', bpm=88, lead='epiano', lead_b='nylon', second='flute', answer='glock', pad='strings', comp='bossa', comp_v='nylon', walk='half', perc='light', intro='comp', turn='none',
        form=['A kb', 'A kbr2', 'B kbrp lead=flute', 'A kbrap lead=nylon'],
        A=['7:3 8:1 10:4', '9:2 7:2 5:4', '6:3 8:1 9:4', '8:2 6:2 3:4', '4:2 6:2 8:2 7:2', '6:2 5:2 2:4', '3:2 5:2 6:2 7:2', '5:6 r:2'],
        B=['10:3 9:1 8:4', '9:3 8:1 6:4', '8:3 7:1 5:4', '6:6 r:2', '4:2 5:2 6:2 8:2', '9:3 8:1 5:4', '6:2 8:2 7:2 2:2', '5:4 7:4'],
        chA='0M 7M 2m 9m 5M 2m 5M 7M', chB='9m 2m 0M 5M 5M 7M 2m 7M'),
    # PALMERA BEACH: the mainland at last. Reggae, sunset, the boat is on the sand and nobody hurries
    'palmera_beach': dict(key='G', mode='major', bpm=92, lead='accordion', lead_b='whistle', second='flute', answer='trumpet', pad='organ', comp='skank', comp_v='organ', walk='reggae', perc='reggae', sea=True, intro='comp', turn='stop', bass_low=31,
        form=['A kbr', 'A kbr2a lead=trumpet', 'B kbrp lead=whistle', 'A kbr2ae', 'C kr lead=nylon', 'B kbr2ap lead=brass'],
        A=['r:1 5:1 8:1 8:1 9:1 8:1 6:2', 'r:1 5:1 6:1 8:1 5:4', 'r:1 6:1 9:1 9:1 10:1 9:1 8:2', 'r:1 8:1 7:1 6:1 9:4', 'r:1 5:1 8:1 8:1 9:1 10:1 12:2', 'r:1 11:1 10:1 8:1 6:4', 'r:1 6:1 8:1 6:1 9:2 7:2', '8:5 r:3'],
        B=['10:3 9:3 8:2', '6:3 8:5', '11:3 10:3 9:2', '7:3 9:5', '12:3 11:3 10:2', '8:3 6:3 8:2', '9:2 8:2 6:2 4:2', '5:4 7:4'],
        C=['3:2 5:2 8:4', '6:2 5:2 3:4', '4:2 6:2 9:4', '8:2 7:2 5:4'],
        chB='0M/2m 5M 2m 7M 0M/5M 9m/5M 2m/5M 7M'),
    # before a raid: the floor glows, the giant turns in its sleep
    'raid_lobby': dict(key='E', mode='phrygian', bpm=130, lead='horn', lead_b='saw', second='choir', answer='brass', pad='choir', comp='tick', comp_v='chug', walk='pulse', perc='raid', intro='taiko', turn='drums', arp='wide', loud=True,
        ost=['1:1 1:1 8:1 1:1 1:1 7:1 1:1 5:1', '1:1 1:1 8:1 1:1 2:1 1:1 b7:1 5:1'], ost_v='chug',
        form=['- or n=4', 'A orp', 'B kbrp2 lead=saw', '- orq n=4', 'A or2pa lead=brass', 'B kbr2pqt lead=choir'],
        A=['1:3 2:1 5:4', '4:3 3:1 2:4', '1:3 2:1 7:4', '8:8', '8:3 7:1 5:4', '6:3 5:1 3:4', '4:2 3:2 2:2 3:2', '1:8'],
        B=['8:4 9:4', '10:3 9:1 8:4', '7:4 8:4', '9:8', '10:4 12:4', '11:3 10:1 9:4', '8:2 7:2 6:2 5:2', '4:4 2:4']),
    # on the back of a Pokémon over open water: a great swinging waltz, dolphins on both sides
    'surf': dict(name='mus_surf', key='A', mode='major', bpm=156, bar=6, lead='strings', lead_b='flute', second='horn', answer='glock', pad='strings', comp='waltz', comp_v='harp', walk='waltz', perc='waltz', sea=True, intro='comp', turn='none', arp='up',
        form=['A kbr', 'A kbr2a', 'B kbrp lead=flute', 'A kbr2apq key=2', 'B kbr2pq lead=trumpet key=2'],
        A=['5:3 6:1 8:2', '12:4 10:2', '9:3 10:1 9:2', '6:6', '8:3 9:1 10:2', '13:4 12:2', '11:3 10:1 8:2', '9:6', '5:3 6:1 8:2', '12:4 15:2', '13:3 12:1 11:2', '10:6', '11:2 10:2 9:2', '8:2 6:2 9:2', '8:6', '-:4 r:2'],
        B=['10:4 11:2', '12:6', '11:4 10:2', '9:6', '8:4 9:2', '10:4 6:2', '9:4 8:2', '5:6', '10:4 11:2', '12:4 13:2', '15:4 13:2', '12:6', '11:2 9:2 6:2', '8:2 10:2 12:2', '9:6', '7:6']),
    # wind in the hair, bell, downhill
    'cycling': dict(name='mus_cycling', key='G', mode='major', bpm=168, lead='whistle', lead_b='trumpet', second='sq25', answer='brass', pad='organ', guitar='overdrive', guitar_vol=56, comp='strum', comp_v='nylon', walk='drive', perc='none', drums='surf', drums_b2='ska', riff_a='eighth', riff_b='skank', bass_a='walk', bass_b='octave', intro='count', turn='run',
        form=['A dbg', 'A dbg2a', 'B dbg2p lead=trumpet', '! dbg lead=overdrive', 'A dbg2ah key=2', 'B dbg2apx lead=brass key=2'],
        A=['5:1 8:1 10:1 8:1 9:1 8:1 6:2', '5:1 8:1 r:1 9:1 10:4', '11:1 10:1 9:1 11:1 10:1 8:1 6:2', '9:1 8:1 r:1 7:1 9:4', '5:1 8:1 10:1 8:1 9:1 8:1 6:2', '5:1 8:1 r:1 10:1 12:4', '13:1 12:1 10:1 8:1 9:1 11:1 9:2', '8:4 r:4'],
        B=['12:3 10:1 12:2 13:2', '12:2 10:2 8:4', '11:3 9:1 11:2 12:2', '11:2 9:2 7:4', '10:3 8:1 10:2 12:2', '13:2 12:2 10:4', '9:2 10:2 11:2 10:2', '9:4 7:4']),
    # the boat leaves the island: the motif looks back, then forward
    'sailing': dict(name='mus_sailing', key='C', mode='major', bpm=112, lead='strings', lead_b='trumpet', second='horn', answer='flute', pad='strings', guitar='nylon', guitar_vol=96, comp='arp', comp_v='harp', walk='latin', perc='island', drums='half', riff_a='off', bass_a='drive', sea=True, intro='comp', turn='none', arp='up',
        form=['A kbrp', 'A kbr2ap', 'B dbg2p lead=trumpet', 'A dbg2apq key=2', 'B dbg2apqt lead=brass key=2'],
        A=['5:1 6:1 8:3 10:1 9:2', '8:1 9:1 12:6', '11:1 10:1 9:3 8:1 6:2', '9:6 r:2', '5:1 6:1 8:3 10:1 12:2', '13:1 12:1 10:6', '9:1 10:1 11:3 9:1 7:2', '8:6 r:2'],
        B=['12:3 13:1 15:4', '13:2 12:2 10:4', '11:3 12:1 13:4', '12:6 r:2', '10:3 11:1 12:4', '11:2 10:2 8:4', '9:3 10:1 11:2 9:2', '9:4 7:4']),
    # PROF. ZEDER says hello: curious, a little untidy, very kind
    'prof': dict(name='mus_tourmaline_prof', key='F', mode='major', bpm=116, lead='oboe', lead_b='epiano', second='flute', answer='pizz', pad='strings', comp='rock', comp_v='pizz', walk='classic', perc='light', intro='comp', turn='none',
        form=['A kbr', 'A kbr2a lead=flute', 'B kbrp lead=strings', 'A kbr2ap', 'B kbr2p lead=epiano'],
        A=['3:1 4:1 5:2 8:1 7:1 5:2', '6:1 5:1 r:1 4:1 3:4', '2:1 3:1 4:2 7:1 6:1 4:2', '5:1 4:1 r:1 2:1 5:4', '3:1 4:1 5:2 8:1 9:1 10:2', '11:1 10:1 r:1 8:1 6:4', '4:1 6:1 8:1 6:1 5:1 7:1 9:2', '8:5 r:3'],
        B=['10:4 8:2 10:2', '9:3 8:1 6:4', '8:4 6:2 8:2', '7:3 6:1 5:4', '6:4 4:2 6:2', '5:3 6:1 8:4', '9:2 8:2 7:2 6:2', '5:4 7:4']),
    # who do you want to be? A mirror, many hats
    'builder': dict(name='mus_tm_builder', key='Ab', mode='major', bpm=118, lead='epiano', lead_b='sqs', second='glock', answer='trumpet', pad='epiano', guitar='epiano', guitar_vol=84, comp='strum', comp_v='epiano', walk='funk', perc='dance', intro='comp', turn='none',
        form=['A kbr', 'A kbr2a', 'B kbrp lead=flute', 'A kbr2ax', 'B kbr2p lead=sqs'],
        A=['5:1 5:1 r:1 6:1 8:2 6:2', '5:1 3:1 r:1 5:3 r:2', '6:1 6:1 r:1 8:1 9:2 8:2', '6:1 5:1 r:1 9:3 r:2', '10:1 10:1 r:1 9:1 8:2 6:2', '8:1 9:1 r:1 6:3 r:2', '4:1 6:1 8:1 9:1 7:2 5:2', '8:4 r:4'],
        B=['8:3 9:1 10:4', '9:3 8:1 5:4', '6:3 8:1 11:4', '10:3 9:1 7:4', '8:3 9:1 12:4', '10:3 8:1 6:4', '4:2 6:2 9:2 8:2', '7:4 5:4']),
    # friends from far away: the rooms for two consoles
    'link': dict(name='mus_tm_link', key='E', mode='major', bpm=134, lead='sq25', lead_b='trumpet', second='sq12', answer='glock', pad='epiano', guitar='epiano', guitar_vol=84, comp='strum', comp_v='epiano', walk='octave', perc='dance', intro='chip', turn='none',
        form=['A kbr', 'A kbr2a', 'B kbrp lead=trumpet', 'A kbr2aq lead=saw', 'B kbr2p lead=brass'],
        A=['8:2 5:1 8:1 10:2 9:2', '8:1 9:1 6:2 8:4', '11:2 8:1 11:1 13:2 12:2', '11:1 10:1 8:2 9:4', '8:2 5:1 8:1 10:2 12:2', '13:1 12:1 10:2 8:4', '9:2 11:1 10:1 9:2 7:2', '8:6 r:2'],
        B=['10:3 11:1 12:4', '11:3 9:1 6:4', '9:3 10:1 11:4', '10:3 8:1 5:4', '6:3 8:1 10:4', '9:3 8:1 11:4', '10:2 9:2 8:2 6:2', '9:4 7:4']),
    # every name that helped: the walls of fame
    'hall_of_fame': dict(name='mus_hall_of_fame', key='Bb', mode='major', bpm=84, lead='trumpet', lead_b='strings', second='horn', answer='glock', pad='choir', guitar='harp', guitar_vol=90, comp='arp', comp_v='harp', walk='long', perc='none', drums='march', riff_a='long', bass_a='half', intro='swell', turn='none', arp='up',
        form=['A kbp', 'A kb2apq', 'B kb2p lead=strings', 'A dkb2aptq key=2'],
        A=['5:1 6:1 8:4 10:2', '9:6 8:2', '5:1 6:1 8:4 12:2', '11:3 10:1 9:4', '13:4 12:2 10:2', '11:2 10:2 8:4', '9:3 10:1 9:2 7:2', '8:6 r:2'],
        B=['10:4 12:4', '11:3 10:1 9:4', '8:4 10:4', '9:6 r:2', '13:4 12:4', '10:3 11:1 12:4', '11:2 10:2 9:2 8:2', '9:4 7:4']),
}
