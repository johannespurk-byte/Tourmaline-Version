"""Tourmaline: everything outdoors on CORALIA ISLE and the houses of MOSSGROVE: people, wild guests, items,
   signs, trainers and what they say. All positions are cells of the world in make_world.py; the script stops
   if somebody would stand in the sea or could not be reached. Imported by make_maps.py."""
import sys
import make_world as mw
from mapkit import *
import lab
from lab import movements
import trial
import gym
import lighthouse
import finale
import mainland
import stories
import voyage
import dream
import quests
import frost
import tm_shops

world = mw.main()
walk, far = world.check()
WEST, SOUTH, COAST, TRAIL, GROVE = 'CoraliaIsle_WestBeach', 'CoraliaIsle_SouthBeach', 'CoraliaIsle_Coast', 'CoraliaIsle_Trail', 'Mossgrove'
PC1, PC2, MART, HERBS = 'Mossgrove_PokemonCenter_1F', 'Mossgrove_PokemonCenter_2F', 'Mossgrove_Mart', 'Mossgrove_HerbShop'
G1, G2, G3, G4 = ('Mossgrove_House%d' % i for i in (1, 2, 3, 4))
IDS.update({WEST: 'MAP_CORALIA_ISLE_WEST_BEACH', SOUTH: 'MAP_CORALIA_ISLE_SOUTH_BEACH', COAST: 'MAP_CORALIA_ISLE_COAST', TRAIL: 'MAP_CORALIA_ISLE_TRAIL', GROVE: 'MAP_MOSSGROVE',
            PC1: 'MAP_MOSSGROVE_POKEMON_CENTER_1F', PC2: 'MAP_MOSSGROVE_POKEMON_CENTER_2F', MART: 'MAP_MOSSGROVE_MART', HERBS: 'MAP_MOSSGROVE_HERB_SHOP',
            G1: 'MAP_MOSSGROVE_HOUSE1', G2: 'MAP_MOSSGROVE_HOUSE2', G3: 'MAP_MOSSGROVE_HOUSE3', G4: 'MAP_MOSSGROVE_HOUSE4'})
IDS[trial.WOODS] = 'MAP_MOSSGROVE_TRIAL_WOODS'
IDS[gym.GYM] = 'MAP_MOSSGROVE_GYM'
IDS.update({k: 'MAP_CORALIA_ISLE_LIGHTHOUSE_' + v for k, v in lighthouse.NAMES.items()})        # new maps at the end: saved games know the old ones by number
BEACH_MUSIC, FOREST_MUSIC = 'MUS_TM_CORALIA_BEACH', 'MUS_TM_CORALIA_FOREST'
problems, taken = [], {}


def outdoor(name, objects, signs, warps=(), coords=(), section='MAPSEC_CORALIA_ISLE', music=MUSIC, kind='ROUTE', on=None, weather='SUNNY'):
    """objects and signs come with positions in the world"""
    land, world_, far_, walk_ = on or (mw, world, far, walk)       # the isle or the mainland
    x0, y0, w, h, _, layout = land.MAPS[name]
    for o in objects:
        c = o['x'], o['y']
        free = o['script'] in ('0x0', '@Fire', '@Seat')          # lights, the fire and those who sit on the logs
        if land.map_of(*c) != name or not free and (c not in far_ or (land, c) in taken):
            problems.append('%s: %s at %s (solid %s)' % (name, o['graphics_id'], c, world_.solid[c[1]][c[0]]))
        taken[land, c] = o
    for o in signs:
        c = o['x'], o['y']
        if land.map_of(*c) != name or not {(c[0] + i, c[1] + j) for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0), (0, 0))} & walk_:
            problems.append('%s: sign %s at %s' % (name, o.get('script', o.get('item')), c))
    for o in list(objects) + list(signs) + list(warps) + list(coords):
        o['x'] -= x0
        o['y'] -= y0
    con = []
    for d, n in land.CONNECTIONS[name]:
        r = land.MAPS[n]
        con.append(dict(map=IDS[n], offset=r[1] - y0 if d in ('left', 'right') else r[0] - x0, direction=d))
    write_map(name, layout, warps, objects, signs, True, music, section, kind, con, coords, weather)


def many(cells, script):
    return [sign(x, y, script) for x, y in cells]


def mon(species, x, y, move, script, rx=0, ry=0, **k):
    return obj('OBJ_EVENT_GFX_SPECIES(%s)' % species, x, y, move, script, rx=rx, ry=ry, **k)


def light(x, y):
    return obj('LIGHT_SPRITE', x, y, 'NONE', '0x0')


def fighter(gfx, x, y, move, script, sight):
    o = obj(gfx, x, y, move, script, item=str(sight))
    o['trainer_type'] = 'TRAINER_TYPE_NORMAL'
    return o


def talk(*names):
    return ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_NPC\n\tend\n' % (n, n) for n in names)


def read(*names):
    return ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in names)


def cry(script, species, text=None):
    return '''
@@_EventScript_%s::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_%s, CRY_MODE_NORMAL
	msgbox @@_Text_%s, MSGBOX_DEFAULT
	waitmoncry
	release
	end
''' % (script, species, text or script)


def battle(name, trainer):
    return '''
@@_EventScript_%s::
	trainerbattle_single TRAINER_ISLE_%s, @@_Text_%sIntro, @@_Text_%sDefeat
	msgbox @@_Text_%sAfter, MSGBOX_AUTOCLOSE
	end
''' % (name, trainer, name, name, name)


def angler(name, trainer, rod):
    """a fisherman who gives one of his rods to whoever has beaten him"""
    return '''
@@_EventScript_%(n)s::
	trainerbattle_single TRAINER_ISLE_%(t)s, @@_Text_%(n)sIntro, @@_Text_%(n)sDefeat
	goto_if_set FLAG_RECEIVED_%(r)s_ROD, @@_EventScript_%(n)sAfter
	lock
	faceplayer
	msgbox @@_Text_%(n)sRod, MSGBOX_DEFAULT
	giveitem ITEM_%(r)s_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_%(r)s_ROD
@@_EventScript_%(n)sAfter::
	msgbox @@_Text_%(n)sAfter, MSGBOX_AUTOCLOSE
	release
	end
''' % dict(n=name, t=trainer, r=rod)


def present(script, flag, item, n):
    return '''
@@_EventScript_%(s)s::
	lock
	faceplayer
	goto_if_set %(f)s, @@_EventScript_%(s)sAfter
	msgbox @@_Text_%(s)s, MSGBOX_DEFAULT
	giveitem %(i)s, %(n)d
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag %(f)s
	msgbox @@_Text_%(s)sAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_%(s)sAfter::
	msgbox @@_Text_%(s)sAfter, MSGBOX_DEFAULT
	release
	end
''' % dict(s=script, f=flag, i=item, n=n)


def shop(script, items, face=True):
    return '''
@@_EventScript_%(s)s::
	%(l)s
	message %(t)s
	waitmessage
	pokemart @@_%(s)s_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	%(r)s
	end

	.align 2
@@_%(s)s_Items:
%(i)s	pokemartlistend
''' % dict(s=script, l='lock\n\tfaceplayer' if face else 'lockall', r='release' if face else 'releaseall', t='@@_Text_' + script, i=''.join('\t.2byte ITEM_%s\n' % i for i in items))


def gate(name, line, script, state=1):
    """nobody without a POKéMON gets past these cells"""
    x0, y0 = mw.MAPS[name][:2]
    return [dict(type='trigger', x=x, y=y, elevation=3, var='VAR_CORALIA_ROUTES', var_value=str(state), script=script) for x, y in line if (x, y) in walk]


BACK = '''
@@_EventScript_%s::
	lockall
	msgbox CoraliaIsle_Text_%s, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, %s
	waitmovement 0
	releaseall
	end
'''

NORTH = [(x, 50) for x in range(26, 66)]                 # the way to the INLAND PATH
if mw.GROVE_DOORS['center'] in world.reach((44, 61), True, True, closed=NORTH):
    raise SystemExit('there is a way to MOSSGROVE without a POKéMON')

# ------------------------------------------------------------------ the village on the shore

D = mw.DOORS
S = mw.SIGNS
fx, fy = 31 + mw.VX, 27 + mw.VY
outdoor(ISLE, [
    obj('LITTLE_GIRL', 41, 68, 'WANDER_AROUND', '@Girl', local='LOCALID_CORALIA_GIRL', rx=2, ry=1),
    mon('SKITTY', 47, 67, 'WANDER_AROUND', '@Skitty', 2, 1, flag='FLAG_TEMP_HIDE_SKITTY'),
    obj('WOMAN_1', 34, 62, 'WANDER_LEFT_AND_RIGHT', '@Woman', rx=2),
    obj('LINNEA', 45, 60, 'FACE_LEFT', '0x0', 'FLAG_TEMP_HIDE_LINNEA', 'LOCALID_CORALIA_LINNEA'),
    obj('OLD_WOMAN', 38, 75, 'WANDER_AROUND', '@Gardener', rx=2, ry=1),
    obj('BOY_3', 57, 61, 'LOOK_AROUND', '@Boy'),
    obj('MYSTERY_GIFT_MAN', *quests.POSTMAN, 'FACE_DOWN', '@Tristan'), mon('PELIPPER', quests.POSTMAN[0] + 1, quests.POSTMAN[1], 'FACE_DOWN', '@PostBird'),
    light(39, 64), light(50, 64),
    ball(31, 63, 'ITEM_POKE_BALL', 'FLAG_ITEM_CORALIA_ISLE_POKE_BALL')], [
    sign(*S['village'], '@SignVillage'), sign(*S['trail'], '@SignTrail'), sign(*S['coast'], '@SignCoast'), sign(*S['lab'], '@SignLab'), sign(26 + mw.VX, 19 + mw.VY, '@Mailbox')] +
    many([(fx + i, fy + j) for i in range(3) for j in range(3) if (i, j) != (1, 1)], '@Fountain'),
    [warp(*D['home'], KITCHEN, 1), warp(*D['blue'], H1, 0), warp(*D['mint'], H2, 0), warp(*D['gold'], H3, 0), warp(*D['lab'], lab.LAB, 0)],
    gate(ISLE, NORTH, '@NotNorth') + gate(ISLE, [(64, y) for y in range(51, 82)], '@NotEast'), kind='TOWN')
write_scripts(ISLE, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	call CoraliaIsle_Lab_EventScript_SetRivals
''' + stories.VILLAGE_TRANSITION + r'''	call_if_eq VAR_CORALIA_LAB, 0, @@_EventScript_GirlStands
	end

@ out of the way of LINNEA and the player
@@_EventScript_GirlStands::
	setobjectmovementtype LOCALID_CORALIA_GIRL, MOVEMENT_TYPE_LOOK_AROUND
	return
''' + lab.VILLAGE_FRAME + lab.village_scene() + r'''
@ VAR_CORALIA_ROUTES  0: saved on the old isle (see Tourmaline_LeaveOldIsland), 1: no POKéMON yet, 2: both routes are open
CoraliaIsle_EventScript_CheckRoutes::
	setvar VAR_CORALIA_ROUTES, 1
	call_if_set FLAG_SYS_POKEMON_GET, CoraliaIsle_EventScript_OpenRoutes
	return

CoraliaIsle_EventScript_OpenRoutes::
	setvar VAR_CORALIA_ROUTES, 2
	return
''' + BACK % ('NotNorth', 'NoPokemonYet', 'CoraliaIsle_Movement_Down') + BACK % ('NotEast', 'NoPokemonYet', 'CoraliaIsle_Movement_Left') + r'''
CoraliaIsle_Movement_Down:
	walk_down
	step_end

CoraliaIsle_Movement_Left:
	walk_left
	step_end
''' + dream.BAND_CODE + stories.VILLAGE_CODE + cry('Skitty', 'SKITTY') + read('SignVillage', 'SignTrail', 'SignCoast', 'SignLab', 'Mailbox') + quests.FOUNTAIN_CODE + quests.MAIL_CODE + quests.letter_code(1), quests.MAIL_TEXTS + quests.VILLAGE_LETTER + quests.FOUNTAIN_TEXTS + lab.VILLAGE_TEXTS + dream.BAND_TEXTS + stories.VILLAGE_TEXTS + [
    ('SignLab', "PROF. CEDAR's LAB\\p“Curious? Come in!”", "LABOR VON PROF. ZEDER\\p“Neugierig? Dann herein!”"),
    ('NoPokemonYet', "Something rustled in the tall grass ahead…\\pIt's too dangerous without a POKéMON! PROF. CEDAR has one for you.\\pThe LAB is the white house with the dome, south of the fountain.",
     "Da vorn hat es im hohen Gras geraschelt…\\pOhne eigenes POKéMON ist das zu gefährlich! PROF. ZEDER hat eins für dich.\\pDas LABOR ist das weiße Haus mit der Kuppel, südlich vom Brunnen."),
    ('Girl', "SKITTY always chases its own tail! It has never caught it, though.", "ENECO jagt immer seinen eigenen Schwanz! Erwischt hat es ihn aber noch nie."),
    ('Skitty', "SKITTY: Meeow?", "ENECO: Miiiau?"),
    ('Woman', "Every house here has flowers at its windows. The whole village smells of them in summer!", "Bei uns hat jedes Haus Blumen am Fenster. Im Sommer duftet das ganze Dorf danach!"),
    ('Gardener', "We have a beach to the west and one to the south. At the southern one, they light a camp fire every evening!",
     "Wir haben im Westen einen Strand und im Süden noch einen. Am Südstrand brennt jeden Abend ein Lagerfeuer!"),
    ('Boy', "To the east, the path follows the coast to the lighthouse. To the north, it leads through the woods to MOSSGROVE.\\pI've never made it that far. The TRAINERS on the way are too strong!",
     "Nach Osten führt der Weg an der Küste entlang zum Leuchtturm. Nach Norden geht es durch den Wald nach MOOSHAIN.\\pSo weit habe ich es noch nie geschafft. Die TRAINER unterwegs sind zu stark!"),
    ('SignVillage', "CORALIA ISLE\\p“Where the waves sing you to sleep.”", "INSEL CORALIA\\p“Wo dich die Wellen in den Schlaf singen.”"),
    ('SignTrail', "NORTH: INLAND PATH to MOSSGROVE\\pWild POKéMON! Please take one of your own with you.", "NORDEN: INSELPFAD nach MOOSHAIN\\pWilde POKéMON! Bitte nimm ein eigenes mit."),
    ('SignCoast', "EAST: LIGHTHOUSE WAY\\pWild POKéMON! Please take one of your own with you.", "OSTEN: LEUCHTTURMWEG\\pWilde POKéMON! Bitte nimm ein eigenes mit."),
    ('Mailbox', "{PLAYER}'s family", "Hier wohnt Familie {PLAYER}."),
    ('Fountain', "The water is crystal clear. Coins glitter at the bottom.\\pPeople make a wish here.", "Das Wasser ist glasklar. Am Boden glitzern Münzen.\\pHier darf man sich etwas wünschen."),
])

# ------------------------------------------------------------------ the western beach: castles of sand

px, py = mw.PALOSSAND
faces = {c: 'FACE_' + ('RIGHT' if c[0] < px - 1 else 'LEFT' if c[0] > px + 1 else 'DOWN') for c in mw.SANDYGAST}
outdoor(WEST, [mon('PALOSSAND', px, py, 'FACE_DOWN', '@Palossand', local='LOCALID_WEST_PALOSSAND')] + [mon('SANDYGAST', *c, faces[c], '@Sandygast%d' % (i % 3 + 1), local='LOCALID_WEST_SANDYGAST_%d' % (i + 1)) for i, c in enumerate(mw.SANDYGAST)] + finale.west_objects() + [
    obj('LITTLE_BOY', 13, 69, 'FACE_UP', '@Boy'),
    obj('CAMPER', 20, 66, 'LOOK_AROUND', '@Surfer'),
    obj('FISHERMAN', 7, 74, 'FACE_LEFT', '@Fisherman'),
    obj('BEAUTY', 17, 73, 'FACE_LEFT', '@Beauty'),
    obj('TUBER_F', 20, 76, 'FACE_LEFT', '@Tuber'),
    ball(8, 81, 'ITEM_PEARL', 'FLAG_ITEM_CORALIA_ISLE_PEARL')], [
    sign(*S['sands'], '@SignSands'), sign(7, 71, '@Bottle'), hidden(10, 57, 'ITEM_BIG_PEARL', 'FLAG_HIDDEN_ITEM_CORALIA_BEACH_BIG_PEARL')] +
    many([(x, y) for x in (15, 16, 17) for y in (57, 58)], '@Boat') + many([(21, 65), (22, 65)], '@Boards') + many([(13, 78), (14, 78)], '@Driftwood') + many([(9, 73), (10, 73)], '@DriftwoodPage') +
    many([(18, 75), (19, 75), (18, 76), (19, 76)], '@Castle'),
    section='MAPSEC_CORALIA_BEACH', music=BEACH_MUSIC)
write_scripts(WEST, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0
''' + finale.west_code() + quests.shovel_west() + movements() + quests.with_letter('Surfer', 2) + r'''

@ Nobody fights here: the POKéMON of the sand castle only want to be admired
''' + cry('Palossand', 'PALOSSAND') + ''.join(cry('Sandygast%d' % i, 'SANDYGAST') for i in (1, 2, 3)) + talk('Fisherman', 'Beauty', 'Tuber') +
    read('SignSands', 'Boat', 'Boards', 'Driftwood', 'Castle') + stories.page('DriftwoodPage', 1, 'Driftwood') + r'''
@@_EventScript_Bottle::
	lockall
	goto_if_set FLAG_RECEIVED_CORALIA_BOTTLE_POST, @@_EventScript_BottleRead
	msgbox @@_Text_BottleFound, MSGBOX_DEFAULT
	msgbox @@_Text_BottleLetter, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_BottleBagFull
	setflag FLAG_RECEIVED_CORALIA_BOTTLE_POST
	releaseall
	end

@@_EventScript_BottleBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_BottleRead::
	msgbox @@_Text_BottleLetter, MSGBOX_DEFAULT
	releaseall
	end
''', [
] + finale.WEST_TEXTS + stories.PAGE_1 + quests.WEST_TEXTS + quests.WEST_LETTER + [
    ('Palossand', "PALOSSAND: Saaaand…\\pThe big castle bows its tower. It seems to be proud of its little ones.", "COLOSSAND: Saaaaand…\\pDie große Burg neigt ihren Turm. Sie ist wohl stolz auf ihre Kleinen."),
    ('Sandygast1', "SANDYGAST: Gast?\\pThe little shovel on its head turns towards you.", "SANKABUH: Kabu?\\pDas Schäufelchen auf seinem Kopf dreht sich zu dir."),
    ('Sandygast2', "SANDYGAST: Sssandy!\\pDon't put your hand into its mouth…", "SANKABUH: Sssanka!\\pSteck lieber nicht die Hand in seinen Mund…"),
    ('Sandygast3', "SANDYGAST trickles a bit of sand onto your shoes. It seems to like you!", "SANKABUH rieselt dir etwas Sand auf die Schuhe. Es scheint dich zu mögen!"),
    ('Boy', "One, two, three… seven SANDYGAST around a huge PALOSSAND!\\pThey come every summer and play “King of the Beach”. They never fight anyone. They're guarding the castle!",
     "Eins, zwei, drei… sieben SANKABUH um ein riesiges COLOSSAND!\\pSie kommen jeden Sommer und spielen “König vom Strand”. Sie kämpfen mit niemandem. Sie bewachen die Burg!"),
    ('Surfer', "The perfect wave? I've been waiting for it for three years.\\pBut look at that sea. There are worse places to wait!", "Die perfekte Welle? Auf die warte ich seit drei Jahren.\\pAber schau dir das Meer an. Es gibt schlechtere Orte zum Warten!"),
    ('Fisherman', "Listen to the waves… Shhh…\\pThere's no better place for fishing in all of ETERNIA!", "Hör dir das Rauschen der Wellen an… Schhh…\\pIn ganz ETERNIA gibt es keinen schöneren Ort zum Angeln!"),
    ('Beauty', "When the sun goes down over this beach, the sea is on fire. You have to see that once!", "Wenn die Sonne hier untergeht, steht das ganze Meer in Flammen. Das musst du einmal gesehen haben!"),
    ('Tuber', "This castle is only made of sand. I asked it twice!", "Diese Burg ist nur aus Sand. Ich habe sie zweimal gefragt!"),
    ('SignSands', "CASTLE BEACH\\pPlease don't touch the sand castles. Some of them touch back.", "BURGENSTRAND\\pBitte die Sandburgen nicht anfassen. Manche fassen zurück."),
    ('Boat', "An old rowing boat. A family of KRABBY has moved in underneath.\\p“Do not disturb!”, somebody has carved into the wood.", "Ein altes Ruderboot. Darunter ist eine KRABBY-Familie eingezogen.\\p“Bitte nicht stören!”, hat jemand ins Holz geritzt."),
    ('Boards', "Two surfboards. They're still warm from the sun.", "Zwei Surfbretter. Sie sind noch ganz warm von der Sonne."),
    ('Driftwood', "Driftwood, polished smooth by the sea. It has come a long way.", "Treibholz, vom Meer glatt geschliffen. Es hat eine weite Reise hinter sich."),
    ('Castle', "A real sand castle. It doesn't move.\\p…Or does it?", "Eine echte Sandburg. Sie bewegt sich nicht.\\p…Oder doch?"),
    ('BottleFound', "A bottle lies in the sand. There's a letter inside!", "Im Sand liegt eine Flasche. Es steckt ein Brief darin!"),
    ('BottleLetter', "“To whoever finds this: I'm sailing around the world with my LAPRAS. A star fell into the sea, right next to us!\\p“I'm giving you a piece of it. Make a wish!”",
     "“An alle, die das finden: Ich segle mit meinem LAPRAS um die Welt. Direkt neben uns ist ein Stern ins Meer gefallen!\\p“Ein Stück davon schenke ich dir. Wünsch dir was!”"),
])

# ------------------------------------------------------------------ the southern beach: pier, camp fire and KRABBY

fx, fy = mw.FIRE
bx, by, bw, bh = mw.PIER
KRABBY = ((34, 96), (49, 95), (57, 94), (60, 96))
outdoor(SOUTH, [
    obj('SAILOR', bx + 2, by + 7, 'FACE_UP', '@Sailor', 'FLAG_TEMP_HIDE_BOAT', 'LOCALID_CORALIA_SAILOR'),
    obj('MR_BRINEYS_BOAT', bx + bw, by + 7, 'FACE_LEFT', '0x0', 'FLAG_TEMP_HIDE_BOAT', local='LOCALID_CORALIA_BOAT', z=1),
    obj('TM_CAMPFIRE', fx, fy, 'WALK_IN_PLACE_DOWN', '@Fire', 'FLAG_CORALIA_FIRE_OUT', 'LOCALID_CORALIA_CAMPFIRE'),
    obj('HIKER', fx - 3, fy, 'FACE_RIGHT', '@Seat', 'FLAG_CORALIA_FIRE_OUT', 'LOCALID_CORALIA_STORYTELLER'),
    obj('LITTLE_GIRL', fx + 3, fy, 'FACE_LEFT', '@Seat', 'FLAG_CORALIA_FIRE_OUT', 'LOCALID_CORALIA_LISTENER'),
    light(fx, fy)] + finale.pier_objects() + frost.floes() + stories.beach_objects() + stories.race_objects(sys.modules[__name__]) +
    [mon('KRABBY', x, y, 'WANDER_AROUND', '@Krabby%d' % (i % 3 + 1), 3, 1) for i, (x, y) in enumerate(KRABBY)] + [
    obj('TUBER_M', 26, 90, 'FACE_DOWN', '@PlayerOne'), obj('TUBER_F', 26, 94, 'FACE_UP', '@PlayerTwo'),
    obj('TUBER_M', 31, 93, 'FACE_RIGHT', '@Tuber'),
    obj('CAMPER', 40, 93, 'LOOK_AROUND', '@Lifeguard'),
    obj('EXPERT_F', 48, 90, 'WANDER_AROUND', '@Beachcomber', rx=1, ry=1),
    obj('GIRL_3', 37, 90, 'FACE_UP', '@Customer'),
    obj('GENTLEMAN', 12, 93, 'FACE_DOWN', '@Gentleman'),
    mon('WINGULL', 40, 95, 'WANDER_AROUND', '@Wingull', 1, 1, flag='FLAG_TEMP_HIDE_GULL', local='LOCALID_CORALIA_GULL'),
    ball(63, 92, 'ITEM_STARDUST', 'FLAG_ITEM_CORALIA_BEACH_STARDUST')], [
    sign(*S['pier'], '@SignPier')] +
    many([(x, y) for x in (fx - 1, fx, fx + 1) for y in (fy - 1, fy)], '@Firewood') + many([(x, 88) for x in range(35, 39)], '@Stand') +
    many([(16, 91), (17, 91), (52, 88), (53, 88), (26, 89), (27, 89)], '@Lounger') + many([(32, 92), (33, 92), (32, 93), (33, 93)], '@Castle'),
    coords=gate(SOUTH, [(64, y) for y in range(82, 110)], '@NotEast') + finale.pier_triggers(bx), section='MAPSEC_CORALIA_BEACH', music=BEACH_MUSIC)
write_scripts(SOUTH, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, @@_OnResume
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	setflag FLAG_TEMP_HIDE_PARTY
''' + frost.PIER_TRANSITION + quests.SOUTH_TRANSITION + r'''	special Tourmaline_SetCampfire
	call_if_lt VAR_CORALIA_STATE, 3, @@_EventScript_NoBoat
	call @@_EventScript_ShowFarewell
	end

@ The boat comes at the end of the story (see finale.py); games that left the isle with an older version always have it
@@_EventScript_NoBoat::
	setflag FLAG_TEMP_HIDE_BOAT
	return

@@_OnResume:
	end

@ The fire burns from the evening until the morning, see src/tourmaline_island.c
@@_EventScript_Fire::
@@_EventScript_Firewood::
	lockall
	goto_if_unset FLAG_CORALIA_FIRE_OUT, @@_EventScript_FireBurns
	msgbox @@_Text_FireOut, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_FireBurns::
	msgbox @@_Text_FireBurns, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Seat::
	lock
	goto_if_eq VAR_LAST_TALKED, LOCALID_CORALIA_LISTENER, @@_EventScript_Listener
	random 3
	goto_if_eq VAR_RESULT, 0, @@_EventScript_Story1
	goto_if_eq VAR_RESULT, 1, @@_EventScript_Story2
	msgbox @@_Text_Story3, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Story1::
	msgbox @@_Text_Story1, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Story2::
	msgbox @@_Text_Story2, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Listener::
	msgbox @@_Text_Listener, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Lounger::
	lockall
	msgbox @@_Text_LieDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox @@_Text_Rested, MSGBOX_DEFAULT
@@_EventScript_NoRest::
	releaseall
	end

@@_EventScript_Beachcomber::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_CORALIA_BEACHCOMBER, @@_EventScript_BeachcomberTomorrow
	msgbox @@_Text_Beachcomber, MSGBOX_DEFAULT
	random 5
	call_if_eq VAR_RESULT, 0, @@_EventScript_FindPearl
	call_if_eq VAR_RESULT, 1, @@_EventScript_FindStardust
	call_if_eq VAR_RESULT, 2, @@_EventScript_FindShell
	call_if_eq VAR_RESULT, 3, @@_EventScript_FindScale
	call_if_eq VAR_RESULT, 4, @@_EventScript_FindDiveBall
	giveitem VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_CORALIA_BEACHCOMBER
@@_EventScript_BeachcomberTomorrow::
	msgbox @@_Text_BeachcomberTomorrow, MSGBOX_DEFAULT
	release
	end

@@_EventScript_FindPearl::
	setvar VAR_0x8006, ITEM_PEARL
	return

@@_EventScript_FindStardust::
	setvar VAR_0x8006, ITEM_STARDUST
	return

@@_EventScript_FindShell::
	setvar VAR_0x8006, ITEM_SHOAL_SHELL
	return

@@_EventScript_FindScale::
	setvar VAR_0x8006, ITEM_HEART_SCALE
	return

@@_EventScript_FindDiveBall::
	setvar VAR_0x8006, ITEM_DIVE_BALL
	return

@@_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_TOWER, 14, @@_EventScript_SailorBoat
	call_if_ge VAR_CORALIA_TOWER, 15, @@_EventScript_AskPalmera
	goto @@_EventScript_StayHere

@@_EventScript_SailorBoat::
''' + frost.PIER_FIRST + r'''	call @@_EventScript_Boat
	goto @@_EventScript_StayHere

@@_EventScript_AskPalmera::
	msgbox @@_Text_Palmera, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	msgbox @@_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, ''' + '%d\n\tsetvar VAR_0x8006, %d' % mainland.LANDING + r'''
	special Tourmaline_StartCrossing
	waitstate
	end

@@_EventScript_StayHere::
	msgbox @@_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@ the waves carry the boat away
CoraliaIsle_EventScript_ShipSounds::
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	return

''' + (finale.pier_code(*mw.MAPS[SOUTH][:2]) + movements()).replace('@@_Movement_M', '@@_Movement_Pier') + voyage.pier_code(*mw.MAPS[SOUTH][:2], mw.PIER) + frost.PIER_CODE + stories.beach_code(mw.MAPS[SOUTH][1]) + stories.race_code() + movements() + shop('Stand', ('FRESH_WATER', 'SODA_POP', 'LEMONADE', 'MOOMOO_MILK', 'CASTELIACONE'), False) + BACK % ('NotEast', 'NoPokemonYet', 'CoraliaIsle_Movement_Left') +
    ''.join(cry('Krabby%d' % i, 'KRABBY') for i in (1, 2, 3)) + quests.SOUTH_CODE + talk('PlayerOne', 'PlayerTwo', 'Tuber', 'Lifeguard', 'Customer', 'Gentleman') + read('SignPier', 'Castle'), [
] + finale.PIER_TEXTS + frost.PIER_TEXTS + voyage.PIER_TEXTS + stories.BEACH_TEXTS + stories.RACE_TEXTS + quests.SOUTH_TEXTS + [
    ('Palmera', "Ahoy, {PLAYER}! The sea is calm, and the wind is blowing towards the mainland.\\pShall we sail to PALMERA?", "Ahoi, {PLAYER}! Die See ist ruhig, und der Wind weht zum Festland.\\pWollen wir nach PALMERA fahren?"),
    ('AllAboard', "All aboard! Cast off!", "Alle Mann an Bord! Leinen los!"),
    ('StayHere', "Enjoy the sun a bit longer. I'm not going anywhere.", "Dann genieß noch ein bisschen die Sonne. Ich laufe dir nicht weg."),
    ('FireOut', "A camp fire, neatly stacked. Only cold ashes are left from last night.\\pIt will be lit again in the evening.", "Eine Feuerstelle, ordentlich aufgeschichtet. Von gestern Nacht ist nur kalte Asche übrig.\\pAm Abend wird sie wieder angezündet."),
    ('FireBurns', "The camp fire crackles. It's cosy and warm here.\\pSparks rise up to the stars.", "Das Lagerfeuer knistert. Hier ist es warm und gemütlich.\\pFunken steigen zu den Sternen auf."),
    ('Story1', "…and then the GASTLY said: “I'm not scary at all. I'm only looking for my hat!”\\pHahaha! And since that night, a hat has been hanging in the lighthouse.",
     "…und da sagte das NEBULAK: “Ich bin gar nicht gruselig. Ich suche nur meinen Hut!”\\pHahaha! Und seit dieser Nacht hängt im Leuchtturm ein Hut."),
    ('Story2', "They say a mighty dragon of the sea sleeps in the lake in the woods.\\pIt left its stone high above the waterfall. Only those who climb the water will ever hold it.",
     "Im See im Wald, sagt man, schläft ein mächtiger Drache des Meeres.\\pSeinen Stein hat er hoch über dem Wasserfall gelassen. Nur wer das Wasser hinaufsteigt, wird ihn je in Händen halten."),
    ('Story3', "At night, the big PALOSSAND on the west beach tells the little ones a bedtime story.\\pYou don't believe me? Then listen to the wind!", "Nachts erzählt das große COLOSSAND am Weststrand den Kleinen eine Gutenachtgeschichte.\\pDu glaubst mir nicht? Dann hör mal auf den Wind!"),
    ('Listener', "My marshmallow is on fire!\\p…I like them best that way.", "Mein Marshmallow brennt!\\p…So mag ich sie am liebsten."),
    ('LieDown', "A sun lounger with a soft towel.\\pDo you want to lie down for a while?", "Eine Sonnenliege mit einem weichen Handtuch.\\pMöchtest du dich ein Weilchen hinlegen?"),
    ('Rested', "Sun, sea and the sound of the waves…\\pYou and your POKéMON feel wonderful!", "Sonne, Meer und das Rauschen der Wellen…\\pDu und deine POKéMON fühlt euch wunderbar!"),
    ('Beachcomber', "Every morning, the sea leaves something new on the beach. My eyes aren't what they used to be, but I still find everything!\\pLook what I have today. It's yours!",
     "Jeden Morgen legt das Meer etwas Neues an den Strand. Meine Augen sind nicht mehr die besten, aber ich finde immer noch alles!\\pSchau, was ich heute habe. Es gehört dir!"),
    ('BeachcomberTomorrow', "Come back tomorrow! The sea never sleeps.", "Komm morgen wieder! Das Meer schläft nie."),
    ('Stand', "Ice cream and cold drinks! What would you like?", "Eis und kalte Getränke! Was darf es denn sein?"),
    ('Krabby1', "KRABBY: Kookie, kook!\\pIt raises its claws and blows bubbles.", "KRABBY: Kuki, kuki!\\pEs hebt die Scheren und macht Blubberblasen."),
    ('Krabby2', "KRABBY pinches your shoelace… and runs away sideways!", "KRABBY zwickt dich in den Schnürsenkel… und rennt seitwärts davon!"),
    ('Krabby3', "KRABBY carries a shell. It looks very busy. Better not disturb it!", "KRABBY schleppt eine Muschel. Es sieht sehr beschäftigt aus. Besser nicht stören!"),
    ('Wingull', "WINGULL: Pihyoh!\\pIt's staring at your BAG. Does it smell the ice cream?", "WINGULL: Pihjoh!\\pEs starrt auf deinen BEUTEL. Ob es das Eis riecht?"),
    ('PlayerOne', "24 to 23 for me! One more point and she has to buy the ice cream!", "24 zu 23 für mich! Noch ein Punkt, und sie muss das Eis bezahlen!"),
    ('PlayerTwo', "He's been saying that for an hour. A KRABBY keeps running off with our ball!", "Das sagt er schon seit einer Stunde. Ständig rennt ein KRABBY mit unserem Ball weg!"),
    ('Tuber', "I'm building a castle! A KRABBY lives in it. It's the king!", "Ich baue eine Burg! Da wohnt ein KRABBY drin. Es ist der König!"),
    ('Lifeguard', "I keep an eye on the swimmers. The KRABBY keep an eye on me.\\pThey're harmless, by the way. Nobody battles them here. That's an old custom!",
     "Ich passe auf die Schwimmer auf. Und die KRABBY passen auf mich auf.\\pSie sind übrigens harmlos. Gegen sie kämpft hier niemand. Das ist alter Brauch!"),
    ('Customer', "Lemonade or ice cream? Lemonade or ice cream…\\pOh, I'll take both!", "Limonade oder Eis? Limonade oder Eis…\\pAch, ich nehme beides!"),
    ('Gentleman', "I came here for a week. That was eleven years ago.", "Ich wollte eine Woche hier bleiben. Das war vor elf Jahren."),
    ('SignPier', "PIER\\pFishing allowed. No running, the planks are wet!", "STEG\\pAngeln erlaubt. Nicht rennen, die Planken sind nass!"),
    ('Castle', "There's a tiny crown on the highest tower.", "Auf dem höchsten Turm steckt eine winzige Krone."),
])

# ------------------------------------------------------------------ the way to the lighthouse

outdoor(COAST, [
    fighter('TUBER_F', 82, 65, 'FACE_DOWN', '@Nele', 4),
    fighter('FISHERMAN', 85, 92, 'FACE_DOWN', '@Olaf', 4),
    fighter('SAILOR', 96, 77, 'FACE_LEFT', '@Kai', 5),
    obj('EXPERT_M', 104, 74, 'LOOK_AROUND', '@OldMan'),
    obj('WOMAN_3', 100, 73, 'FACE_RIGHT', '@Painter'),
    mon('WINGULL', *quests.GULL_COAST, 'LOOK_AROUND', '@Gull', flag='FLAG_TEMP_HIDE_GULL', local='LOCALID_COAST_GULL'),
    obj('LINNEA', 107, 72, 'FACE_DOWN', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA', 'LOCALID_COAST_LINNEA'),
    obj('LICHT_GRUNT_F', 103, 72, 'FACE_RIGHT', '@Licht', 'FLAG_TEMP_HIDE_LICHT'),
    ball(70, 86, 'ITEM_NET_BALL', 'FLAG_ITEM_CORALIA_COAST_NET_BALL'),
    ball(103, 64, 'ITEM_RARE_CANDY', 'FLAG_ITEM_CORALIA_ISLE_RARE_CANDY'),
    ball(104, 88, 'ITEM_MYSTIC_WATER', 'FLAG_ITEM_CORALIA_COAST_MYSTIC_WATER')], [
    sign(*mw.LIGHT_DOOR, '@Door'), sign(*S['dunes'], '@SignDunes'), sign(*S['lighthouse'], '@SignLighthouse'), hidden(94, 92, 'ITEM_HEART_SCALE', 'FLAG_HIDDEN_ITEM_CORALIA_COAST_HEART_SCALE')] +
    many([(x, y) for x in (88, 89, 90) for y in (91, 92)], '@TidePool') + many([(x, y) for x in (96, 97, 98) for y in (88, 89)], '@Boat'),
    [warp(*mw.LIGHT_DOOR, lighthouse.HALL_, 0)], section='MAPSEC_CORALIA_COAST', music='MUS_TM_CORALIA_COAST')
write_scripts(COAST, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LICHT
	call @@_EventScript_ShowRivals
''' + quests.COAST_TRANSITION + r'''	end
''' + quests.COAST_CODE + quests.letter_code(3) + voyage.pool(quests.trace('TidePool', 3)) + lighthouse.coast(world) + battle('Nele', 'NELE') + angler('Olaf', 'OLAF', 'OLD') + battle('Kai', 'KAI') + movements() + read('SignDunes', 'SignLighthouse') + stories.page('Boat', 4, 'Boat'), [
] + lighthouse.COAST_TEXTS + voyage.POOL_TEXTS + stories.PAGE_4 + quests.COAST_TEXTS + quests.COAST_LETTER + quests.POOL_TEXTS + [
    ('NeleIntro', "My swim ring gives me super powers!", "Mein Schwimmring gibt mir Superkräfte!"),
    ('NeleDefeat', "It's losing air…", "Da geht die Luft raus…"),
    ('NeleAfter', "AZURILL and I float everywhere. Even in the bath tub!", "AZURILL und ich treiben überall. Sogar in der Badewanne!"),
    ('OlafIntro', "Shhh! You're scaring the… Oh well, then we'll battle!", "Pssst! Du verscheuchst mir die… Na gut, dann kämpfen wir eben!"),
    ('OlafDefeat', "And that was my best catch!", "Und das war mein bester Fang!"),
    ('OlafRod', "You've got a calm hand! I still have my first ROD here. Take it, it needs somebody with patience.\\pJust hold it into the water. What bites here in the sea is different from what bites in a lake.",
     "Du hast eine ruhige Hand! Meine erste ANGEL habe ich noch. Nimm sie, sie braucht jemanden mit Geduld.\\pHalt sie einfach ins Wasser. Im Meer beißt etwas anderes an als in einem See."),
    ('OlafAfter', "There's a lake in the woods to the north, with quite different fish. Its waterfall is so loud that you can't hear your rod!",
     "Im Wald im Norden gibt es einen See mit ganz anderen Fischen. Der Wasserfall dort ist so laut, dass man die Angel nicht hört!"),
    ('KaiIntro', "I've crossed every sea of ETERNIA! Show me what a landlubber can do!", "Ich habe jedes Meer von ETERNIA befahren! Zeig mal, was eine Landratte so kann!"),
    ('KaiDefeat', "Man overboard!", "Mann über Bord!"),
    ('KaiAfter', "In a storm, this light brought me home three times. I bring it flowers every year.", "Bei Sturm hat mich dieses Licht dreimal nach Hause gebracht. Jedes Jahr bringe ich ihm Blumen."),
    ('OldMan', "When I was young, I had a terrible dream here. A giant shadow didn't let me go…\\pThen a king came over the sea on a white steed, and flowers bloomed all around him.\\pIt was CALYREX! He left me this blossom. It hasn't withered to this day.",
     "Als ich jung war, hatte ich hier einen schrecklichen Traum. Ein riesiger Schatten ließ mich nicht los…\\pDann kam ein König auf einem weißen Ross übers Meer, und um ihn herum blühten überall Blumen.\\pDas war CORONOSPA! Diese Blüte hat er mir dagelassen. Sie ist bis heute nicht verwelkt."),
    ('Painter', "I paint the lighthouse every day. It never keeps still!\\p…The clouds, I mean.", "Ich male jeden Tag den Leuchtturm. Er hält einfach nie still!\\p…Also, die Wolken."),
    ('SignDunes', "LIGHTHOUSE WAY\\pWEST: CORALIA ISLE\\nEAST: LIGHTHOUSE".replace('\\n', '\\p'), "LEUCHTTURMWEG\\pWESTEN: INSEL CORALIA\\pOSTEN: LEUCHTTURM"),
    ('SignLighthouse', "CORALIA LIGHTHOUSE\\pIt shows every sailor the way home.", "LEUCHTTURM VON CORALIA\\pEr zeigt jedem Seemann den Weg nach Hause."),
    ('TidePool', "The tide has left a pool between the rocks. A tiny STARYU waves at you!", "Die Ebbe hat zwischen den Felsen ein Becken hinterlassen. Ein winziges STERNDU winkt dir zu!"),
    ('Boat', "“SEA FOAM II”\\pWhatever happened to SEA FOAM I?", "“MEERSCHAUM II”\\pWas wohl aus MEERSCHAUM I geworden ist?"),
])

# ------------------------------------------------------------------ the way inland

def metatile(name, x, y):
    x0, y0, w, h, _, layout = mw.MAPS[name]
    path = next(l['blockdata_filepath'] for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l.get('id') == layout)
    return struct.unpack_from('<H', open(path, 'rb').read(), 2 * ((y - y0) * w + x - x0))[0] & 1023


BEDS = [next(metatile(TRAIL, x, y) for x, y, c in world.beds if c == colour and mw.map_of(x, y) == TRAIL) for colour in (0, 1, 3)]   # pink, gold, lilac

T = [t[0] + ('FACE_' + {(1, 0): 'RIGHT', (0, 1): 'DOWN', (0, -1): 'UP'}[t[1]], t[2]) for t in mw.TRAINERS]
I = {n: v[:2] for n, v in mw.ITEMS.items()}
outdoor(TRAIL, [fighter(g, x, y, f, '@' + n, s) for (x, y, f, s), g, n in zip(T, ('YOUNGSTER', 'LASS', 'BUG_CATCHER', 'PICNICKER', 'HIKER'), ('Jonas', 'Mira', 'Benno', 'Leonie', 'Hannes'))] + [
    obj('GIRL_3', 66, 31, 'FACE_UP', '@Girl'),
    obj('CORVIN', *dream.CORVIN_AT, 'FACE_LEFT', '0x0', 'FLAG_TEMP_HIDE_CORVIN', dream.TC),
    *voyage.trail_objects(), *frost.gate_objects(),
    mon('SKITTY', *stories.SKITTY_AT, 'FACE_DOWN', '@Skitty', flag='FLAG_TEMP_HIDE_SKITTY', local='LOCALID_TRAIL_SKITTY'),
    ball(*I['potion'], 'ITEM_SUPER_POTION', 'FLAG_ITEM_CORALIA_TRAIL_SUPER_POTION'),
    ball(*I['balls'], 'ITEM_NEST_BALL', 'FLAG_ITEM_CORALIA_TRAIL_NEST_BALL'),
    ball(*I['repel'], 'ITEM_MIRACLE_SEED', 'FLAG_ITEM_CORALIA_TRAIL_MIRACLE_SEED'),
    ball(*I['kingdranite'], 'ITEM_KINGDRANITE', 'FLAG_ITEM_CORALIA_TRAIL_KINGDRANITE')], [
    sign(*S['trail_end'], '@SignMossgrove'), hidden(*I['hidden'], 'ITEM_ETHER', 'FLAG_HIDDEN_ITEM_CORALIA_TRAIL_ETHER')] + many([(80, 24)], '@Stump') + many([(50, 20)], '@StumpPage') + many([(44, 17), (45, 17)], '@SignTunnel'), frost.gate_warps(),
    coords=dream.circle_triggers(), section='MAPSEC_CORALIA_TRAIL', music=FOREST_MUSIC)
write_scripts(TRAIL, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0
''' + stories.TRAIL_CODE + frost.GATE_CODE + dream.trail_code(world, BEDS) + voyage.trail_code() + stories.page('StumpPage', 2, 'Stump') + ''.join(battle(n, n.upper()) for n in ('Jonas', 'Mira', 'Benno', 'Leonie', 'Hannes')) + talk('Girl') + read('SignMossgrove') + quests.trace('Stump', 2), voyage.TRAIL_TEXTS + quests.STUMP_TEXTS + stories.TRAIL_TEXTS + dream.TRAIL_TEXTS + stories.PAGE_2 + [
    *frost.GATE_TEXTS,
    ('JonasIntro', "Stop! This is my forest!\\p…Well, at least up to that tree there.", "Halt! Das ist mein Wald!\\p…Also, wenigstens bis zu dem Baum da."),
    ('JonasDefeat', "Okay, okay. It's your forest, too.", "Schon gut. Es ist auch dein Wald."),
    ('JonasAfter', "You can see the wild POKéMON here! If you don't want to battle, just walk around them.", "Hier kann man die wilden POKéMON sehen! Wenn du nicht kämpfen willst, geh einfach um sie herum."),
    ('MiraIntro', "BUNEARY and I are the cutest team on the isle. Prove me wrong!", "HASPIROR und ich sind das süßeste Team der Insel. Beweis mir das Gegenteil!"),
    ('MiraDefeat', "Your team is pretty cute, too!", "Dein Team ist aber auch süß!"),
    ('MiraAfter', "BUNEARY rolls up one ear when it's sad. Oh no, it's rolling up both!", "HASPIROR rollt ein Ohr ein, wenn es traurig ist. Oje, jetzt rollt es beide ein!"),
    ('BennoIntro', "Don't move! There's a bug on your shoulder!\\pHa! Just kidding. Battle!", "Nicht bewegen! Du hast einen Käfer auf der Schulter!\\pHa! War nur Spaß. Kampf!"),
    ('BennoDefeat', "That really bugs me!", "Da ist wohl der Wurm drin!"),
    ('BennoAfter', "COMBEE love the flowers here. In the evening, you can hear them humming all the way to MOSSGROVE.", "WADRIBIE lieben die Blumen hier. Abends hört man ihr Summen bis nach MOOSHAIN."),
    ('LeonieIntro', "I've got sandwiches, a blanket and time for a battle!", "Ich habe Butterbrote, eine Decke und Zeit für einen Kampf!"),
    ('LeonieDefeat', "And now I'm hungry!", "Und jetzt habe ich Hunger!"),
    ('LeonieAfter', "Never eat mushrooms you don't know! Mine was a SHROOMISH. It was not amused.", "Iss nie Pilze, die du nicht kennst! Meiner war ein KNILZ. Es fand das gar nicht lustig."),
    ('HannesIntro', "Nobody gets to MOSSGROVE without passing me! Ho, ho!", "An mir kommt keiner vorbei, der nach MOOSHAIN will! Ho, ho!"),
    ('HannesDefeat', "You're solid as a rock!", "Du bist hart wie ein Fels!"),
    ('HannesAfter', "Follow the path, then you're there. Have a look at the herb shop. It works wonders for sore feet!", "Immer dem Weg nach, dann bist du da. Schau mal im Kräuterladen vorbei. Der wirkt Wunder bei müden Füßen!"),
    ('Girl', "Something glitters up there, above the waterfall!\\pYou'd have to swim across the lake and climb up the waterfall…", "Da oben über dem Wasserfall glitzert etwas!\\pMan müsste über den See schwimmen und die KASKADE hinauf…"),
    ('SignMossgrove', "INLAND PATH\\pEAST: MOSSGROVE\\pSOUTH: CORALIA ISLE", "INSELPFAD\\pOSTEN: MOOSHAIN\\pSÜDEN: INSEL CORALIA"),
    ('Stump', "A tree stump. You count the rings… 38, 39…\\pAnd you've lost count.", "Ein Baumstumpf. Du zählst die Ringe… 38, 39…\\pUnd schon hast du dich verzählt."),
])

# ------------------------------------------------------------------ MOSSGROVE

D = mw.GROVE_DOORS
outdoor(GROVE, [
    obj('LINNEA', 102, 26, 'FACE_LEFT', '@AskLinnea', 'FLAG_TEMP_HIDE_LINNEA', 'LOCALID_MOSSGROVE_LINNEA'),
    obj('CORVIN', 103, 27, 'FACE_LEFT', '@AskCorvin', 'FLAG_TEMP_HIDE_CORVIN', 'LOCALID_MOSSGROVE_CORVIN'),
    obj('CORVIN', 115, 22, 'FACE_UP', '@CorvinArena', 'FLAG_TEMP_HIDE_CORVIN_2', 'LOCALID_MOSSGROVE_CORVIN_2'),
    obj('GENTLEMAN', 118, 22, 'FACE_DOWN', '@SleepArenaGuide'),
    obj('SERICA', *dream.SERICA_AT, 'FACE_LEFT', '@Serica', 'FLAG_TEMP_HIDE_SERICA', dream.SE_),
    mon('MISDREAVUS', *dream.GHOST_AT, 'FACE_DOWN', '0x0', flag='FLAG_TEMP_HIDE_NIGHTMARE', local=dream.GH),
    obj('LITTLE_BOY', 116, 28, 'WANDER_AROUND', '@SleepBoy', rx=1, ry=1, local='LOCALID_MOSSGROVE_BOY'),
    obj('OLD_MAN', 106, 29, 'LOOK_AROUND', '@SleepOldMan', local='LOCALID_MOSSGROVE_OLDMAN'),
    obj('PICNICKER', 126, 20, 'FACE_LEFT', '@SleepBerries'),
    obj('WOMAN_2', 115, 37, 'WANDER_LEFT_AND_RIGHT', '@SleepWoman', rx=2, local='LOCALID_MOSSGROVE_WOMAN'),
    mon('SHROOMISH', 107, 32, 'WANDER_AROUND', '@SleepShroomish', 1, 1, local='LOCALID_MOSSGROVE_SHROOMISH'),
    mon('HOOTHOOT', 130, 37, 'FACE_DOWN', '@SleepHoothoot'),
    obj('GIRL_3', 127, 30, 'LOOK_AROUND', '@SleepSister', local='LOCALID_MOSSGROVE_GIRL'), obj('MAN_3', 111, 22, 'FACE_UP', '@SleepFather')] +
    [mon('TANGELA', *c, 'FACE_LEFT', '@Tangela', flag='FLAG_TEMP_HIDE_TANGELA') for c in mw.WOODS_GATE] + [
    light(109, 25), light(119, 25), light(109, 39), light(122, 39)], [
    sign(*S['grove'], '@SignVillage'), sign(*S['arena'], '@SignArena'), sign(*S['woods'], '@SignWoods')] + many(mw.ARENA_DOOR, '@ArenaDoor') + many([(116, 30), (117, 30)], '@DreamWell'),
    [warp(*D['center'], PC1, 0), warp(*D['mart'], MART, 0), warp(*D['herbs'], HERBS, 0), warp(*D['house1'], G1, 0), warp(*D['house2'], G2, 0), warp(*D['house3'], G3, 0), warp(*D['house4'], G4, 0)] +
    [warp(*c, gym.GYM, i) for i, c in enumerate(mw.ARENA_DOOR)],
    section='MAPSEC_MOSSGROVE', music='MUS_TM_MOSSGROVE', kind='TOWN',
    coords=[dict(type='trigger', x=97, y=24 + i, elevation=3, var='VAR_CORALIA_LAB', var_value='3', script='@RivalsTrigger%d' % i) for i in range(lab.GATE)])
write_scripts(GROVE, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_MOSSGROVE
	call @@_EventScript_ShowRivals
	call @@_EventScript_LinneaAfterGym
	call_if_ge VAR_CORALIA_TRIAL, 1, @@_EventScript_OpenWoods
''' + dream.TRANSITION + r'''	end
''' + lighthouse.grove() + lab.rivals_grove() + dream.grove_code() + trial.GATE_SCRIPT + r'''
''' + gym.door_script(world) + r'''
@@_EventScript_Berries::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_MOSSGROVE_BERRIES, @@_EventScript_BerriesTomorrow
	msgbox @@_Text_Berries, MSGBOX_DEFAULT
	random 3
	call_if_eq VAR_RESULT, 0, @@_EventScript_Oran
	call_if_eq VAR_RESULT, 1, @@_EventScript_Pecha
	call_if_eq VAR_RESULT, 2, @@_EventScript_Leppa
	giveitem VAR_0x8006, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_MOSSGROVE_BERRIES
@@_EventScript_BerriesTomorrow::
	msgbox @@_Text_BerriesTomorrow, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Oran::
	setvar VAR_0x8006, ITEM_ORAN_BERRY
	return

@@_EventScript_Pecha::
	setvar VAR_0x8006, ITEM_PECHA_BERRY
	return

@@_EventScript_Leppa::
	setvar VAR_0x8006, ITEM_LEPPA_BERRY
	return
''' + quests.hide_grove() + talk('OldMan', 'Woman', 'Sister', 'Father') + cry('Shroomish', 'SHROOMISH') + cry('Hoothoot', 'HOOTHOOT') + read('SignVillage') + stories.page('Well', 3, 'Well') + dream.grove_choices(), quests.HIDE_TEXTS + stories.PAGE_3 + [
] + lab.GROVE_TEXTS + lighthouse.GROVE_TEXTS + trial.GATE_TEXTS + gym.DOOR_TEXTS + dream.GROVE_TEXTS + [
    ('Boy', "If you call into the well, somebody answers!\\p…It always says the same as me, though.", "Wenn man in den Brunnen ruft, antwortet jemand!\\p…Er sagt aber immer dasselbe wie ich."),
    ('OldMan', "Our grandparents built MOSSGROVE without cutting down a single healthy tree.\\pThe forest has never forgotten that.", "Unsere Großeltern haben MOOSHAIN gebaut, ohne einen einzigen gesunden Baum zu fällen.\\pDer Wald hat uns das nie vergessen."),
    ('Woman', "Have you been to the herb shop? The tea there is bitter, but you'll be able to climb trees afterwards!", "Warst du schon im Kräuterladen? Der Tee dort ist bitter, aber danach kannst du Bäume ausreißen!"),
    ('Berries', "The forest gives us more berries than we can eat. Take some!", "Der Wald schenkt uns mehr Beeren, als wir essen können. Nimm dir welche!"),
    ('BerriesTomorrow', "New ones will be ripe tomorrow. Drop by again!", "Morgen sind wieder neue reif. Schau ruhig vorbei!"),
    ('Shroomish', "SHROOMISH: Shroo…\\pIt's hiding between the mushrooms. It thinks nobody can see it.", "KNILZ: Knillll…\\pEs versteckt sich zwischen den Pilzen. Es glaubt, dass es keiner sieht."),
    ('Hoothoot', "HOOTHOOT: Hoo-hoot.\\pIt stands on one leg. Is it asleep?", "HOOTHOOT: Huuu-hu.\\pEs steht auf einem Bein. Ob es schläft?"),
    ('SignVillage', "MOSSGROVE\\p“The village the trees keep watch over.”", "MOOSHAIN\\p“Das Dorf, über das die Bäume wachen.”"),
    ('Well', "Cool, clear water. The moss on the stones is soft as a pillow.", "Kühles, klares Wasser. Das Moos auf den Steinen ist weich wie ein Kissen."),
])
INSIDE = dict(section='MAPSEC_MOSSGROVE')
write_map(PC1, 'LAYOUT_TM_GROVE_CENTER', [warp(7, 9, GROVE, 0), warp(6, 9, GROVE, 0), warp(12, 1, PC2, 0)], [
    obj('NURSE', 7, 2, 'FACE_DOWN', '@Nurse', local='LOCALID_MOSSGROVE_NURSE'),
    obj('HIKER', 2, 3, 'FACE_UP', '@Hiker'), obj('TWIN', 10, 6, 'FACE_RIGHT', '@Twin')],
          [sign(10, 1, 'EventScript_PC')] + many([(1, 2), (2, 2)], '@Fireplace') + many([(11, 6), (12, 6), (13, 6), (11, 7)], '@Planter'), music='MUS_POKE_CENTER', **INSIDE)
write_scripts(PC1, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

@@_OnTransition:
	setrespawn HEAL_LOCATION_MOSSGROVE
	end

@@_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_MOSSGROVE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
''' + talk('Hiker', 'Twin') + read('Fireplace') + quests.found('Planter', 2), quests.CENTER_TEXTS + [
    ('Fireplace', "The fire crackles. It smells of resin and roasted chestnuts.", "Das Feuer knistert. Es duftet nach Harz und gerösteten Maronen."),
    ('Planter', "Berry bushes. A little sign says: “For hungry POKéMON”", "Beerensträucher. Auf einem Schildchen steht: “Für hungrige POKéMON”"),
    ('Hiker', "The smell of moss and fresh wood… I came for a night and I've been here for a week!", "Dieser Duft nach Moos und frischem Holz… Ich wollte eine Nacht bleiben, jetzt ist es schon eine Woche!"),
    ('Twin', "My sister lives on the coast. We wave at each other with lamps at night!", "Meine Schwester wohnt an der Küste. Nachts winken wir uns mit Lampen zu!")])
raw = open('dev_scripts/tourmaline/island/pokemon_center_2f.json').read().replace('@TOWN@', 'MOSSGROVE').replace('@Town@', 'Mossgrove')
os.makedirs(M + PC2, exist_ok=True)
open(M + PC2 + '/map.json', 'w').write(raw)
write_scripts(PC2, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CableClub_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CableClub_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, CableClub_OnTransition
	.byte 0
''', [])
write_map(MART, 'LAYOUT_TM_GROVE_MART', [warp(3, 8, GROVE, 1), warp(4, 8, GROVE, 1)], [
    obj('MART_EMPLOYEE', 1, 3, 'FACE_RIGHT', '@Clerk'), obj('CAMPER', 5, 5, 'FACE_RIGHT', '@Camper'), obj('WOMAN_5', 9, 4, 'WANDER_UP_AND_DOWN', '@Woman', ry=1), obj('SCIENTIST_1', 8, 7, 'FACE_UP', '@TmSeller')],
          many([(x, 2) for x in range(6, 12)] + [(6, 5), (7, 5), (8, 5)], '@Shelf') + many([(11, y) for y in (4, 5, 6)], '@Barrel'), music='MUS_POKE_MART', **INSIDE)
write_scripts(MART, '\n@@_MapScripts::\n\t.byte 0\n' + shop('Clerk', ('POKE_BALL', 'GREAT_BALL', 'NEST_BALL', 'POTION', 'SUPER_POTION', 'ANTIDOTE', 'PARALYZE_HEAL', 'AWAKENING', 'BURN_HEAL', 'REPEL', 'ESCAPE_ROPE', 'WISHING_PIECE'))
              .replace('@@_Text_Clerk', 'gText_HowMayIServeYou') + shop('TmSeller', tm_shops.items(tm_shops.MOSSGROVE)) + present('Camper', 'FLAG_RECEIVED_MOSSGROVE_REPEL', 'ITEM_REPEL', 2) + talk('Woman') + read('Shelf') + quests.found('Barrel', 1), quests.MART_TEXTS + [
    ('TmSeller', "TMs! One disc, and your whole team learns the trick. They never break, either!", "TMs! Eine Scheibe, und dein ganzes Team lernt den Trick. Kaputt gehen sie auch nie!"),
    ('Shelf', "POKé BALLS, medicine and berry jam. All the shelves are made of windfallen wood.", "POKéBÄLLE, Medizin und Beerenmarmelade. Alle Regale sind aus Windbruchholz gebaut."),
    ('Barrel', "A barrel full of fresh berries. Your stomach growls.", "Ein Fass voller frischer Beeren. Dir knurrt der Magen."),
    ('Camper', "I bought far too many of these. You can see the POKéMON on our isle anyway! Here, have some.", "Davon habe ich viel zu viele gekauft. Auf unserer Insel sieht man die POKéMON doch sowieso! Hier, nimm welche."),
    ('CamperAfter', "Off the isle, most POKéMON hide in the grass. That's where a REPEL is worth its money.", "Außerhalb der Insel verstecken sich die meisten POKéMON im Gras. Da lohnt sich ein SCHUTZ."),
    ('Woman', "NEST BALLS are made for young POKéMON. Just right for our woods!", "NESTBÄLLE sind wie gemacht für junge POKéMON. Genau richtig für unseren Wald!")])
write_map(HERBS, 'LAYOUT_LAVARIDGE_TOWN_HERB_SHOP', [warp(3, 7, GROVE, 2), warp(4, 7, GROVE, 2)], [
    obj('WOMAN_2', 3, 2, 'FACE_DOWN', '@Clerk'), obj('EXPERT_M', 8, 4, 'WANDER_LEFT_AND_RIGHT', '@Healer', rx=1), mon('ODDISH', 6, 6, 'LOOK_AROUND', '@Oddish')], **INSIDE, music='MUS_TM_MOSSGROVE_HOME')
write_scripts(HERBS, '\n@@_MapScripts::\n\t.byte 0\n' + shop('Clerk', ('ENERGY_POWDER', 'ENERGY_ROOT', 'HEAL_POWDER', 'REVIVAL_HERB', 'ORAN_BERRY', 'PECHA_BERRY', 'CHERI_BERRY', 'RAWST_BERRY', 'WHITE_HERB', 'MENTAL_HERB')) +
              present('Healer', 'FLAG_RECEIVED_MOSSGROVE_HERB', 'ITEM_HEAL_POWDER', 2).replace('\tfaceplayer\n', '\tfaceplayer\n' + quests.letter(4), 1) + quests.letter_code(4) + cry('Oddish', 'ODDISH'), quests.HERB_LETTER + [
    ('Clerk', "Welcome to the HERB SHOP. Everything here grows in our woods.\\pIt tastes bitter, but it works!", "Willkommen im KRÄUTERLADEN. Alles hier wächst in unserem Wald.\\pEs schmeckt bitter, aber es wirkt!"),
    ('Healer', "Herbal medicine is cheap and strong, but POKéMON hate the taste.\\pTry it. The first dose is on the house!", "Kräutermedizin ist günstig und stark, aber POKéMON hassen den Geschmack.\\pProbier sie aus. Die erste Portion geht aufs Haus!"),
    ('HealerAfter', "Use it too often and your POKéMON will like you less. Give them a treat afterwards!", "Gibst du sie zu oft, mag dich dein POKéMON weniger. Gib ihm danach etwas Leckeres!"),
    ('Oddish', "ODDISH: Oddish!\\pThere's a price tag on its leaves. That must be a mistake…", "MYRAPLA: Myra!\\pAn seinen Blättern hängt ein Preisschild. Das muss ein Versehen sein…")])
PLAIN = '\n@@_MapScripts::\n\t.byte 0\n'
write_map(G1, 'LAYOUT_HOUSE2', [warp(3, 7, GROVE, 3), warp(4, 7, GROVE, 3)], [obj('OLD_MAN', 3, 3, 'FACE_RIGHT', '@Carver'), obj('BOY_2', 8, 4, 'LOOK_AROUND', '@Boy')], **INSIDE, music='MUS_TM_MOSSGROVE_HOME')
write_scripts(G1, PLAIN + stories.raban_code() + talk('Boy'), stories.RABAN_TEXTS + dream.CARVER_TEXTS + [
    ('Carver', "I carve POKéMON out of fallen branches. The one over there was supposed to be a TORCHIC.\\pNow it's a chair.", "Ich schnitze POKéMON aus heruntergefallenen Ästen. Das da drüben sollte ein FLEMMLI werden.\\pJetzt ist es ein Stuhl."),
    ('Boy', "Our door always creaks. Grandpa says that's the wood telling stories.", "Unsere Tür knarrt immer. Opa sagt, dann erzählt das Holz Geschichten.")])
write_map(G2, 'LAYOUT_HOUSE3', [warp(3, 7, GROVE, 4), warp(4, 7, GROVE, 4)], [obj('WOMAN_4', 2, 3, 'FACE_RIGHT', '@Mother'), obj('LITTLE_GIRL', 6, 5, 'LOOK_AROUND', '@Child'), mon('SEEDOT', 7, 3, 'WANDER_AROUND', '@Seedot', 1, 1)], **INSIDE, music='MUS_TM_MOSSGROVE_HOME')
write_scripts(G2, PLAIN + talk('Mother', 'Child') + cry('Seedot', 'SEEDOT'), [
    ('Mother', "We have to count our nuts every evening. One of them is always a SEEDOT!", "Wir müssen jeden Abend unsere Nüsse zählen. Eine davon ist immer ein SAMURZEL!"),
    ('Child', "I nearly cracked it! It was not happy…", "Ich hätte es fast geknackt! Das fand es gar nicht gut…"),
    ('Seedot', "SEEDOT: Doot?", "SAMURZEL: Samu?")])
write_map(G3, 'LAYOUT_HOUSE4', [warp(3, 8, GROVE, 5), warp(4, 8, GROVE, 5)], [obj('OLD_WOMAN', 2, 4, 'FACE_RIGHT', '@Granny'), mon('MUNCHLAX', 6, 3, 'FACE_LEFT', '@Munchlax')], **INSIDE, music='MUS_TM_MOSSGROVE_HOME')
write_scripts(G3, PLAIN + present('Granny', 'FLAG_RECEIVED_MOSSGROVE_LEFTOVERS', 'ITEM_LEFTOVERS', 1) + cry('Munchlax', 'MUNCHLAX'), [
    ('Granny', "Have you walked all the way from the coast? Oh dear, you must be starving!\\pI've cooked for twelve, as always. Take the rest with you!", "Bist du den ganzen Weg von der Küste hergelaufen? Ach je, du musst ja völlig verhungert sein!\\pIch habe wie immer für zwölf gekocht. Nimm die Reste mit!"),
    ('GrannyAfter', "If a POKéMON holds the LEFTOVERS, it nibbles at them during the whole battle.", "Trägt ein POKéMON die ÜBERRESTE, knabbert es den ganzen Kampf über daran."),
    ('Munchlax', "MUNCHLAX: Munch, munch!\\pIt looks at the LEFTOVERS with sad eyes.", "MAMPFAXO: Mampf, mampf!\\pEs schaut den ÜBERRESTEN traurig nach.")])
trial.house(sys.modules[__name__])
trial.woods(sys.modules[__name__])
gym.write(sys.modules[__name__])
lighthouse.write(sys.modules[__name__])
lab.write_lab()
mainland.write(sys.modules[__name__])
IDS[stories.NIGHT] = stories.IDS_NIGHT                 # new maps at the end
stories.write_night(sys.modules[__name__])
frost.write(sys.modules[__name__])
if problems:
    raise SystemExit('\n'.join(problems))

# where flying and the boat put the player down
raw = json.load(open('src/data/heal_locations.json'))
for h in raw['heal_locations']:
    for i, n, c, m in (('CORALIA_ISLE', ISLE, mw.DOORS['home'], mw), ('MOSSGROVE', GROVE, mw.GROVE_DOORS['center'], mw), ('PALMERA', mainland.TOWN, mainland.DOORS['center'], mainland.land), ('FIRNHEIM', frost.TOWN, frost.fw.DOORS['center'], frost.fw)):
        if h['id'] == 'HEAL_LOCATION_' + i:
            h['x'], h['y'] = c[0] - m.MAPS[n][0], c[1] + 1 - m.MAPS[n][1]
open('src/data/heal_locations.json', 'w', encoding='utf-8').write(json.dumps(raw, indent=2, ensure_ascii=False) + '\n')
