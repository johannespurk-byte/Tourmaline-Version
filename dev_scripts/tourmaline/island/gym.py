"""Tourmaline: the GYM of MOSSGROVE, where SERICA leads. It opens after the first totem trial and the sleeping village (VAR_CORALIA_DREAM 5, see dream.py).
   Imported by routes.py; the plan of the puzzle and its proof: gym_plan.py, the pictures: gym_room.py.
   The state of the webs is only kept while the player is inside: VAR_TEMP_1 to VAR_TEMP_3, one for each colour (1: turned)."""
import json
import make_world as mw
import gym_plan as plan
import voyage
from mapkit import *

GYM = 'Mossgrove_Gym'
WEBS = json.load(open('dev_scripts/tourmaline/island/webs.json'))
DIRECTION = {(0, 1): 'FACE_DOWN', (0, -1): 'FACE_UP', (1, 0): 'FACE_RIGHT', (-1, 0): 'FACE_LEFT'}
GFX = dict(Luis='BUG_CATCHER', Anni='LASS', Kurt='MANIAC', Frieda='PICNICKER', Rosalie='WOMAN_2', Nadja='WOMAN_5')
ALL = [plan.FIGHTERS[r][0] for r in plan.FIGHTERS]
THREADS = [('Blue', 'blue', 'blauen', 'blauem'), ('Gold', 'golden', 'goldenen', 'goldenem'), ('Red', 'red', 'roten', 'rotem')]


def tiles(name, turned=None):
    """setmetatile for all webs of a colour; turned None: all open"""
    out = ''
    for x, y, closed, opened, shut in WEBS[name]:
        now = False if turned is None else shut != turned
        out += '\tsetmetatile %d, %d, 0x%X, %s\n' % (x, y, closed if now else opened, 'TRUE' if now else 'FALSE')
    return out


def scripts():
    s = r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	goto_if_defeated TRAINER_ISLE_SERICA, @@_OnLoadAllOpen
	call @@_EventScript_DrawWebs
	call @@_EventScript_CountThreads
	call_if_eq VAR_0x8005, 0, @@_EventScript_OpenCurtain
	end

@@_OnLoadAllOpen:
	call @@_EventScript_OpenAll
	end

@@_EventScript_DrawWebs::
'''
    for i, (c, *_) in enumerate(THREADS):
        s += '\tcall_if_eq VAR_TEMP_%d, 0, @@_EventScript_%sStart\n\tcall_if_eq VAR_TEMP_%d, 1, @@_EventScript_%sTurned\n' % (i + 1, c, i + 1, c)
    s += '\treturn\n'
    for c, *_ in THREADS:
        s += '\n@@_EventScript_%sStart::\n%s\treturn\n\n@@_EventScript_%sTurned::\n%s\treturn\n' % (c, tiles(c, False), c, tiles(c, True))
    s += '\n@@_EventScript_OpenAll::\n' + ''.join(tiles(c) for c, *_ in THREADS) + '@@_EventScript_OpenCurtain::\n' + tiles('Curtain') + '\treturn\n'
    s += '\n@ VAR_0x8005: how many threads still hold the curtain, one for each TRAINER\n@@_EventScript_CountThreads::\n\tsetvar VAR_0x8005, 0\n'
    s += ''.join('\tcall_if_not_defeated TRAINER_ISLE_%s, @@_EventScript_OneThread\n' % n.upper() for n in ALL)
    s += '''	return

@@_EventScript_OneThread::
	addvar VAR_0x8005, 1
	return
'''
    # ------------------------------------------------------------- the spindles and the webs
    for i, (c, *_) in enumerate(THREADS):
        s += '''
@@_EventScript_Spindle%(c)s::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_SpindleRests
	msgbox @@_Text_Spindle%(c)s, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_Release
	closemessage
	playse SE_M_STRING_SHOT
	delay 20
	call_if_eq VAR_TEMP_%(v)d, 0, @@_EventScript_%(c)sTurned
	call_if_eq VAR_TEMP_%(v)d, 1, @@_EventScript_%(c)sStart
	setvar VAR_0x8004, 1
	subvar VAR_0x8004, VAR_TEMP_%(v)d
	copyvar VAR_TEMP_%(v)d, VAR_0x8004
	special DrawWholeMapView
	playse SE_CLICK
	delay 20
	releaseall
	end

@@_EventScript_Web%(c)s0::
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_Nothing
	goto_if_eq VAR_TEMP_%(v)d, 1, @@_EventScript_Nothing
	msgbox @@_Text_Web%(c)s, MSGBOX_SIGN
	end

@@_EventScript_Web%(c)s1::
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_Nothing
	goto_if_eq VAR_TEMP_%(v)d, 0, @@_EventScript_Nothing
	msgbox @@_Text_Web%(c)s, MSGBOX_SIGN
	end
''' % dict(c=c, v=i + 1)
    s += r'''
@@_EventScript_SpindleRests::
	msgbox @@_Text_SpindleRests, MSGBOX_DEFAULT
@@_EventScript_Release::
	releaseall
@@_EventScript_Nothing::
	end

@@_EventScript_Curtain::
	lockall
	call @@_EventScript_CountThreads
	goto_if_eq VAR_0x8005, 0, @@_EventScript_Release
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox @@_Text_Curtain, MSGBOX_DEFAULT
	releaseall
	end

@ after every battle: one thread less
@@_EventScript_CutThread::
	closemessage
	playse SE_M_CUT
	delay 30
	call @@_EventScript_CountThreads
	buffernumberstring STR_VAR_1, VAR_0x8005
	goto_if_eq VAR_0x8005, 0, @@_EventScript_CutLastThread
	goto_if_eq VAR_0x8005, 1, @@_EventScript_OneLeft
	msgbox @@_Text_ThreadsLeft, MSGBOX_DEFAULT
	return

@@_EventScript_OneLeft::
	msgbox @@_Text_OneLeft, MSGBOX_DEFAULT
	return

@@_EventScript_CutLastThread::
	call @@_EventScript_OpenCurtain
	special DrawWholeMapView
	playse SE_UNLOCK
	delay 30
	msgbox @@_Text_CurtainOpens, MSGBOX_DEFAULT
	return
'''
    for n in ALL:
        s += '''
@@_EventScript_%(n)s::
	trainerbattle_single TRAINER_ISLE_%(u)s, @@_Text_%(n)sIntro, @@_Text_%(n)sDefeat, @@_EventScript_%(n)sBeaten
	msgbox @@_Text_%(n)sAfter, MSGBOX_AUTOCLOSE
	end

@@_EventScript_%(n)sBeaten::
	msgbox @@_Text_%(n)sAfter, MSGBOX_DEFAULT
	call @@_EventScript_CutThread
	release
	end
''' % dict(n=n, u=n.upper())
    # ------------------------------------------------------------- SERICA, the guide, the statues
    return s + r'''
@@_EventScript_Serica::
	setspeaker SP_NAME_SERICA
	trainerbattle_single TRAINER_ISLE_SERICA, @@_Text_SericaIntro, @@_Text_SericaDefeat, @@_EventScript_SericaBeaten, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_SILK_SNARE, @@_EventScript_GiveTM
''' + voyage.GYM_ASK + '''	setspeaker SP_NAME_SERICA
	msgbox @@_Text_SericaAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_SericaBeaten::
	setflag FLAG_BADGE01_GET
	message @@_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setspeaker SP_NAME_SERICA
	msgbox @@_Text_BadgeInfo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRING_SHOT2
	call @@_EventScript_OpenAll
	special DrawWholeMapView
	delay 30
@@_EventScript_GiveTM::
	setspeaker SP_NAME_SERICA
	msgbox @@_Text_TakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_SILK_SNARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SILK_SNARE
	setspeaker SP_NAME_SERICA
	msgbox @@_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Guide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_GuideAfter
	msgbox @@_Text_Guide, MSGBOX_DEFAULT
	release
	end

@@_EventScript_GuideAfter::
	msgbox @@_Text_GuideAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Statue::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_StatueBeaten
	msgbox @@_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_StatueBeaten::
	msgbox @@_Text_StatueBeaten, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Spinarak::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPINARAK, CRY_MODE_NORMAL
	msgbox @@_Text_Spinarak, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_Loom::
	msgbox @@_Text_Loom, MSGBOX_SIGN
	end

@@_EventScript_Wool::
	msgbox @@_Text_Wool, MSGBOX_SIGN
	end
'''


TEXTS = [t for c, en, de, dem in THREADS for t in (
    ('Spindle' + c, "A spindle with %s thread. It moves all the %s webs of the GYM.\\pTurn it?" % (en, en), "Eine Spindel mit %s Garn. Sie bewegt alle %s Netze der ARENA.\\pDaran drehen?" % (dem, de)),
    ('Web' + c, "A web of %s thread. It's far too sticky to get through." % en, "Ein Netz aus %s Garn. Es ist viel zu klebrig, um hindurchzukommen." % dem))] + [
    ('SpindleRests', "The spindle is empty. All the webs are open.", "Die Spindel ist leer. Alle Netze sind offen."),
    ('Curtain', "A heavy curtain of silk. Threads that still hold it: {STR_VAR_1}.\\pEach of the six TRAINERS of the GYM guards one of them.", "Ein schwerer Vorhang aus Seide. Fäden, die ihn noch halten: {STR_VAR_1}.\\pJeder der sechs TRAINER der ARENA hütet einen davon."),
    ('ThreadsLeft', "Snip! A thread of the silk curtain has been cut.\\p{STR_VAR_1} more are holding it.", "Schnipp! Ein Faden des Seidenvorhangs ist durchgeschnitten.\\p{STR_VAR_1} halten ihn noch."),
    ('OneLeft', "Snip! A thread of the silk curtain has been cut.\\pOnly one is left!", "Schnipp! Ein Faden des Seidenvorhangs ist durchgeschnitten.\\pNur noch einer ist übrig!"),
    ('CurtainOpens', "Snip! That was the last thread!\\pIn the north, the silk curtain glides open. The way to SERICA is clear!", "Schnipp! Das war der letzte Faden!\\pIm Norden gleitet der Seidenvorhang auf. Der Weg zu SERICA ist frei!"),
    ('Guide', "Hey, future CHAMPION! Welcome to the GYM of MOSSGROVE!\\pThe webs here are too sticky to walk through. But turn a spindle, and all the closed webs of its colour open. The open ones close, though!\\pA silk curtain hides SERICA. It hangs on six threads, and each of the six TRAINERS here guards one. You have to beat them all!\\pSERICA leads BUG POKéMON. FIRE, FLYING and ROCK moves work wonders. But watch out: a STICKY WEB covers your side from the start. Whoever comes in gets slower. FLYING POKéMON don't mind!\\pIf you get lost in the webs, just go out and come in again. Then they all hang as before.",
     "He, zukünftiger CHAMP! Willkommen in der ARENA von MOOSHAIN!\\pDie Netze hier sind zu klebrig, um durchzulaufen. Drehst du aber an einer Spindel, öffnen sich alle geschlossenen Netze ihrer Farbe. Die offenen gehen dafür zu!\\pSERICA sitzt hinter einem Seidenvorhang. Er hängt an sechs Fäden, und jeder der sechs TRAINER hier hütet einen. Du musst sie also alle besiegen!\\pSERICA setzt auf KÄFER-POKéMON. FEUER, FLUG und GESTEIN wirken Wunder. Aber Vorsicht: Auf deiner Seite liegt von Anfang an ein KLEBENETZ. Wer hereinkommt, wird langsamer. FLUG-POKéMON stört das nicht!\\pVerhedderst du dich in den Netzen, geh einfach hinaus und wieder hinein. Dann hängen alle wie am Anfang."),
    ('GuideAfter', "You untangled every thread! The SILK BADGE looks great on you, future CHAMPION!", "Du hast jeden Faden entwirrt! Der SEIDEN-ORDEN steht dir ausgezeichnet, zukünftiger CHAMP!"),
    ('Statue', "MOSSGROVE GYM\\pLEADER: SERICA\\p“She who holds the threads.”", "ARENA VON MOOSHAIN\\pLEITUNG: SERICA\\p“Die, bei der alle Fäden zusammenlaufen.”"),
    ('StatueBeaten', "MOSSGROVE GYM\\pLEADER: SERICA\\pSERICA'S WINNING TRAINERS:\\n{PLAYER}", "ARENA VON MOOSHAIN\\pLEITUNG: SERICA\\pSIEGREICHE TRAINER:\\n{PLAYER}"),
    ('Spinarak', "SPINARAK: Spiii!\\pIt winds up thread, round and round. It seems to be very proud of its work.", "WEBARAK: Weeeb!\\pEs wickelt Garn auf, Runde um Runde. Es scheint sehr stolz auf seine Arbeit zu sein."),
    ('Loom', "A half-finished cloth is stretched on the loom. The pattern shows a sleeping LEAVANNY.", "Auf dem Webstuhl ist ein halb fertiges Tuch gespannt. Das Muster zeigt ein schlafendes MATRIFOL."),
    ('Wool', "Balls of silk in all colours. They are still warm from the sun.", "Seidenknäuel in allen Farben. Sie sind noch warm von der Sonne."),
    ('LuisIntro', "Got you! You walked right into my web!", "Hab dich! Du bist mir direkt ins Netz gegangen!"),
    ('LuisDefeat', "Oh no, a hole in the net…", "Oje, ein Loch im Netz…"),
    ('LuisAfter', "I catch them with a net, but I let every second one go again. Fair's fair!", "Ich fange sie mit dem Netz, aber jedes zweite lasse ich wieder frei. Das ist nur gerecht!"),
    ('AnniIntro', "I counted all the threads in here. There are exactly 4218! And you're about to tear one?", "Ich habe hier alle Fäden gezählt. Es sind genau 4218! Und du willst einen davon zerreißen?"),
    ('AnniDefeat', "4217…", "4217…"),
    ('AnniAfter', "The blue spindle in the middle does more than you think. Always look at what closes!", "Die blaue Spindel in der Mitte bewirkt mehr, als man denkt. Schau immer auch, was sich schließt!"),
    ('RosalieIntro', "Shh! They're drying their wings. …Well, now they're awake. Then let's dance!", "Psst! Sie trocknen gerade ihre Flügel. …Na, jetzt sind sie wach. Dann lass uns tanzen!"),
    ('RosalieDefeat', "What a graceful defeat!", "Was für eine anmutige Niederlage!"),
    ('RosalieAfter', "First they're a WURMPLE, then a cocoon, and only then can they fly. Patience is worth it!", "Erst ein WAUMPEL, dann ein Kokon, und dann erst können sie fliegen. Geduld lohnt sich!"),
    ('KurtIntro', "Six legs are better than four! Do you want me to prove it?", "Sechs Beine sind besser als vier! Soll ich es dir beweisen?"),
    ('KurtDefeat', "Fine, it's not only about the legs.", "Na gut, es kommt nicht nur auf die Beine an."),
    ('KurtAfter', "SERICA once untangled my whole collection. In the dark! That woman has magic hands.", "SERICA hat einmal meine ganze Sammlung entwirrt. Im Dunkeln! Diese Frau hat Zauberhände."),
    ('FriedaIntro', "I actually only wanted to have a picnic. But the bugs were faster!", "Eigentlich wollte ich nur picknicken. Aber die Käfer waren schneller!"),
    ('FriedaDefeat', "There goes my cake.", "Da geht er hin, mein Kuchen."),
    ('FriedaAfter', "Since then, I always bring a second piece of cake. Now we're friends!", "Seitdem bringe ich immer ein zweites Stück Kuchen mit. Jetzt sind wir Freunde!"),
    ('NadjaIntro', "Nobody gets to SERICA before my thread is cut. And I'm the best TRAINER in this GYM!", "Zu SERICA kommt niemand, bevor mein Faden durchgeschnitten ist. Und ich bin die Beste in dieser ARENA!"),
    ('NadjaDefeat', "Cut clean through!", "Glatt durchgeschnitten!"),
    ('NadjaAfter', "Heal your POKéMON before you go to SERICA. Her web is waiting for you before the battle has even begun.", "Heil deine POKéMON, bevor du zu SERICA gehst. Ihr Netz wartet schon auf dich, bevor der Kampf überhaupt begonnen hat."),
    ('SericaIntro', "I felt every one of your steps. All the threads of this GYM run together in my hands.\\pOutside, you're the one who woke up my village. In here, you're a guest in my web like everybody else.\\pI weave, and I wait. My BUG POKéMON are patient, too.\\pYou're already standing in my web. Show me whether you can get free!",
     "Ich habe jeden deiner Schritte gespürt. Alle Fäden dieser ARENA laufen in meinen Händen zusammen.\\pDa draußen hast du mein Dorf geweckt. Hier drin bist du ein Gast in meinem Netz wie jeder andere.\\pIch webe, und ich warte. Auch meine KÄFER-POKéMON haben Geduld.\\pDu stehst schon mitten in meinem Netz. Zeig mir, ob du dich daraus befreien kannst!"),
    ('SericaDefeat', "My finest thread… You didn't tear it. You untangled it!", "Mein feinster Faden… Du hast ihn nicht zerrissen. Du hast ihn entwirrt!"),
    ('GotBadge', "{PLAYER} received the SILK BADGE from SERICA.", "{PLAYER} erhält von SERICA den SEIDEN-ORDEN."),
    ('BadgeInfo', "I've woven it into silver: the SILK BADGE. Whoever wears it never gets lost in a web again.\\pAnd you may use CUT outside of battle now. But please not on my curtain!",
     "Ich habe ihn in Silber gewebt: den SEIDEN-ORDEN. Wer ihn trägt, verirrt sich nie wieder in einem Netz.\\pUnd du darfst jetzt außerhalb von Kämpfen ZERSCHNEIDER einsetzen. Aber bitte nicht an meinem Vorhang!"),
    ('TakeThis', "And this one is for you, too. I wound it up myself.", "Und das hier ist auch für dich. Ich habe es selbst aufgewickelt."),
    ('ExplainTM', "TM51 contains SILK SNARE. Sticky silk that hurts and always lowers the target's Speed.\\pWhoever is slow has time to think. Remember that on your journey, {PLAYER}!",
     "TM51 enthält SEIDENFALLE. Klebrige Seide, die schadet und immer die Initiative des Zieles senkt.\\pWer langsam ist, hat Zeit zum Nachdenken. Denk auf deiner Reise daran, {PLAYER}!"),
    ('SericaAfter', "ETERNIA has eighteen GYMS. Mine is the only one out here in the sea, the other seventeen are waiting on the mainland.\\pEvery journey is a thread. Yours still has many knots in front of it, and I'm looking forward to hearing about each one.",
     "ETERNIA hat achtzehn ARENEN. Meine ist die einzige hier draußen im Meer, die anderen siebzehn warten auf dem Festland.\\pJede Reise ist ein Faden. Vor deinem liegen noch viele Knoten, und ich freue mich darauf, von jedem zu hören."),
]


def write(R):
    people = [obj('SERICA', *plan.LEADER, 'FACE_DOWN', '@Serica', local='LOCALID_MOSSGROVE_SERICA'), obj('MAN_2', 13, 25, 'FACE_LEFT', '@Guide'),
              R.mon('SPINARAK', 5, 24, 'LOOK_AROUND', '@Spinarak')]
    for r in plan.FIGHTERS:
        name, (x, y), d, n = plan.fighter(r)
        people.append(R.fighter(GFX[name], x, y, DIRECTION[d], '@' + name, n))
    signs = [sign(*plan.spindle(r), '@Spindle' + plan.COLORS[c]) for r, c in plan.SPINDLES.items()]
    for c in plan.COLORS:
        signs += [sign(x, y, '@Web%s%d' % (c, 0 if shut else 1)) for x, y, _, _, shut in WEBS[c]]
    signs += R.many(plan.CURTAIN, '@Curtain') + R.many([(8, 23), (13, 23)], '@Statue') + R.many([(1, 3), (2, 3), (18, 3), (19, 3), (1, 24), (2, 24), (19, 24), (20, 24)], '@Loom') + \
        R.many([(4, 23), (6, 23), (15, 23), (17, 23)], '@Wool')
    write_map(GYM, 'LAYOUT_TM_GROVE_GYM', [warp(10, 26, R.GROVE, 7), warp(11, 26, R.GROVE, 8)], people, signs, music='MUS_GYM', section='MAPSEC_MOSSGROVE')
    write_scripts(GYM, scripts() + voyage.gym_code(), TEXTS + voyage.GYM_TEXTS)


# ------------------------------------------------------------------ the door in MOSSGROVE

def door_script(world):
    x0, y0 = mw.MAPS['Mossgrove'][:2]
    return r'''
@ The GYM opens after the first totem trial and the mist (see dream.py): before, the two cells of its door cannot be entered
@@_OnLoad:
	call_if_lt VAR_CORALIA_DREAM, 5, @@_EventScript_LockArena
	end

@@_EventScript_LockArena::
''' + ''.join('\tsetmetatile %d, %d, 0x%X, TRUE\n' % (x - x0, y - y0, n) for (x, y), n in sorted(world.locked.items())) + r'''	return

@@_EventScript_ArenaDoor::
	lockall
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_ArenaDoorOpen
	playse SE_PIN
	msgbox @@_Text_ArenaDoor, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_ArenaDoorOpen::
	msgbox @@_Text_ArenaDoorOpen, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_SignArena::
	lockall
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_SignArenaOpen
	msgbox @@_Text_SignArena, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_SignArenaOpen::
	msgbox @@_Text_SignArenaOpen, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_ArenaGuide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_SERICA, @@_EventScript_ArenaGuideBeaten
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_ArenaGuideOpen
	msgbox @@_Text_ArenaGuide, MSGBOX_DEFAULT
	release
	end

@@_EventScript_ArenaGuideOpen::
	msgbox @@_Text_ArenaGuideOpen, MSGBOX_DEFAULT
	release
	end

@@_EventScript_ArenaGuideBeaten::
	msgbox @@_Text_ArenaGuideBeaten, MSGBOX_DEFAULT
	release
	end
'''


DOOR_TEXTS = [
    ('ArenaDoor', "The door is locked. Fine threads of silk hang across it.\\p“SERICA is on a journey. The GYM opens when LILLIGANT dances again!”", "Die Tür ist abgeschlossen. Feine Seidenfäden hängen davor.\\p“SERICA ist auf Reisen. Die ARENA öffnet, wenn DRESSELLA wieder tanzt!”"),
    ('ArenaDoorOpen', "The door is open!", "Die Tür ist offen!"),
    ('SignArena', "MOSSGROVE GYM\\pLEADER: SERICA\\p…There's a note on it:\\p“Closed until the TRIAL OF THE GRASS has been passed.”", "ARENA VON MOOSHAIN\\pLEITUNG: SERICA\\p…Darauf klebt ein Zettel:\\p“Geschlossen, bis jemand die PFLANZEN-PRÜFUNG besteht.”"),
    ('SignArenaOpen', "MOSSGROVE GYM\\pLEADER: SERICA\\p“She who holds the threads.”", "ARENA VON MOOSHAIN\\pLEITUNG: SERICA\\p“Die, bei der alle Fäden zusammenlaufen.”"),
    ('ArenaGuide', "A GYM in the middle of the woods, isn't it splendid?\\pUnfortunately, it's still closed. SERICA, the LEADER, will only be back when somebody has passed the trial in the BLOSSOM WOODS. SILVAN knows more about it, his house is in the south east.",
     "Eine ARENA mitten im Wald, ist das nicht prächtig?\\pLeider ist sie noch geschlossen. SERICA, die ARENALEITERIN, kommt erst zurück, wenn jemand die Prüfung im BLÜTENWALD bestanden hat. SILVAN weiß mehr darüber, er wohnt im Südosten."),
    ('ArenaGuideOpen', "She's back! And I must have nodded off for a moment, standing up. At my age! SERICA has already hung up new webs.\\pGo in, the GYM is open!", "Sie ist wieder da! Und ich muss kurz im Stehen eingenickt sein. In meinem Alter! SERICA hat schon neue Netze aufgehängt.\\pNur hinein, die ARENA ist offen!"),
    ('ArenaGuideBeaten', "You're wearing the SILK BADGE! You're the first one in years. MOSSGROVE is proud of you!", "Du trägst ja den SEIDEN-ORDEN! Den hat seit Jahren niemand bekommen. MOOSHAIN ist stolz auf dich!"),
]
