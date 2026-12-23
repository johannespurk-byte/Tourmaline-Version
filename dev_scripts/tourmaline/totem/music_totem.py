import re
p='dev_scripts/tourmaline/battle_themes_v4.py'
s=open(p,encoding='utf-8').read()
if "'totem':" not in s:
    i=s.index('\n}\n')
    add='''
    # totem battles: a frantic minor-key ritual with taiko, choir and a strings lead in C harmonic minor
    'totem': dict(
        key='C', mode='harmonic', bpm=166, lead='strings', lead_b='horn', comp=('riff', 'power_sync'),
        bass=('synth', 'octave8'), drums='dnb', b_drums='tribal', d_drums='metal', perc=('taiko', 'taiko'),
        pad='choir', counter='trumpet', extra='bell', form=['A', 'B', 'D', 'C', 'A2'], c_comp='arp16',
        prog=['1', '6', '7', '5'], b_prog=['4', '5', '6', '5M'], d_prog=['6', '4', '5', '1'], d_lead='guitar',
        d_comp='arp16',
        motif=['1:1 2:1 3:2 5:2 3:2', '4:1 3:1 2:2 #7:4', '8:2 7:1 6:1 5:2 3:2', '5:4 r:4'],
        b_motif=['10:2 9:1 8:1 7:2 8:2', '6:6 r:2'],
        d_motif=['3:1 5:1 8:1 10:1 12:2 11:2', '10:2 8:2 7:4']),'''
    s=s[:i]+add+s[i:]
    open(p,'w',encoding='utf-8').write(s)
p='include/constants/songs.h'
s=open(p).read()
if 'MUS_TM_VS_TOTEM' not in s:
    s=s.replace('#define END_MUS                     644','#define MUS_TM_VS_TOTEM             645 // Tourmaline: battle theme, totem battles\n\n#define END_MUS                     645')
    s=s.replace('#define MUS_TM_INTRO_CUTE           644 // Tourmaline: the short intro once a save file exists\n\n#define MUS_TM_VS_TOTEM','#define MUS_TM_INTRO_CUTE           644 // Tourmaline: the short intro once a save file exists\n#define MUS_TM_VS_TOTEM')
    open(p,'w').write(s)
p='sound/song_table.inc'
s=open(p).read()
if 'mus_tm_vs_totem' not in s:
    s=s.replace('\tsong mus_tm_intro_cute, MUSIC_PLAYER_BGM, 0\n','\tsong mus_tm_intro_cute, MUSIC_PLAYER_BGM, 0\n\tsong mus_tm_vs_totem, MUSIC_PLAYER_BGM, 0\n')
    open(p,'w').write(s)
p='sound/songs/midi/midi.cfg'
s=open(p).read()
if 'mus_tm_vs_totem' not in s:
    s=s.rstrip('\n')+'\nmus_tm_vs_totem.mid:           -E -R50 -G_tourmaline_battle -V100\n'
    open(p,'w').write(s)
print('music ok')
