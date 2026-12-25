#!/usr/bin/env python3
"""Tourmaline: people, signs, warps and scripts of the starting island (map.json, scripts.inc and the
   German texts in dialogue_de/24_coralia.txt). Run from the repository root after make_island.py,
   then make_german_dialogue.py."""
import json
import os
import re
import struct
import textwrap

M = 'data/maps/'
ROOM, HALL, KITCHEN, PARENTS = 'CoraliaIsle_Home_Room', 'CoraliaIsle_Home_Hall', 'CoraliaIsle_Home_Kitchen', 'CoraliaIsle_Home_ParentsRoom'
ISLE, H1, H2, H3 = 'CoraliaIsle', 'CoraliaIsle_House1', 'CoraliaIsle_House2', 'CoraliaIsle_House3'
IDS = {ISLE: 'MAP_CORALIA_ISLE', ROOM: 'MAP_CORALIA_ISLE_HOME_ROOM', HALL: 'MAP_CORALIA_ISLE_HOME_HALL', KITCHEN: 'MAP_CORALIA_ISLE_HOME_KITCHEN',
       PARENTS: 'MAP_CORALIA_ISLE_HOME_PARENTS_ROOM', H1: 'MAP_CORALIA_ISLE_HOUSE1', H2: 'MAP_CORALIA_ISLE_HOUSE2', H3: 'MAP_CORALIA_ISLE_HOUSE3'}
MUSIC = 'MUS_TM_CORALIA'
HOME_MUSIC = 'MUS_TM_CORALIA_HOME'


def obj(gfx, x, y, move, script, flag='0', local=None, rx=0, ry=0, item='0', z=3):
    o = {'local_id': local} if local else {}
    o.update(graphics_id=gfx if '(' in gfx else 'OBJ_EVENT_GFX_' + gfx, x=x, y=y, elevation=z, movement_type='MOVEMENT_TYPE_' + move, movement_range_x=rx,
             movement_range_y=ry, trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id=item, script=script, flag=flag)
    return o


def ball(x, y, item, flag):
    return obj('ITEM_BALL', x, y, 'FACE_DOWN', 'Common_EventScript_FindItem', flag, item=item)


def warp(x, y, dest, n):
    return dict(x=x, y=y, elevation=0, dest_map=IDS[dest], dest_warp_id=str(n))


def sign(x, y, script, z=0):
    return dict(type='sign', x=x, y=y, elevation=z, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY', script=script)


def hidden(x, y, item, flag):
    return dict(type='hidden_item', x=x, y=y, elevation=3, item=item, flag=flag)


def write_map(name, layout, warps, objects=(), signs=(), outdoor=False, music=HOME_MUSIC):
    d = dict(id=IDS[name], name=name, layout=layout, music=music, region='REGION_HOENN', region_map_section='MAPSEC_CORALIA_ISLE', requires_flash=False,
             weather='WEATHER_SUNNY' if outdoor else 'WEATHER_NONE', map_type='MAP_TYPE_TOWN' if outdoor else 'MAP_TYPE_INDOOR', allow_cycling=outdoor,
             allow_escaping=False, allow_running=True, show_map_name=outdoor, battle_scene='MAP_BATTLE_SCENE_NORMAL', connections=None,
             object_events=list(objects), warp_events=list(warps), coord_events=[], bg_events=list(signs))
    os.makedirs(M + name, exist_ok=True)
    open(M + name + '/map.json', 'w').write(json.dumps(d, indent=2) + '\n')


DE = []


def write_scripts(name, code, texts):
    out = code.strip('\n').replace('@@', name) + '\n'
    for label, en, de in texts:
        label = name + '_Text_' + label
        out += '\n%s:\n' % label
        boxes = en.split('\\p')
        for i, b in enumerate(boxes):
            lines = textwrap.wrap(b, 35)
            for j, l in enumerate(lines):
                end = ('$' if i == len(boxes) - 1 else '\\p') if j == len(lines) - 1 else '\\n' if j == 0 else '\\l'
                out += '\t.string "%s%s"\n' % (l, end)
        DE.append('%s = %s' % (label, de))
    open(M + name + '/scripts.inc', 'w', encoding='utf-8').write(out)


# ------------------------------------------------------------------ the bedroom

write_map(ROOM, 'LAYOUT_TM_HOME_KIDS', [warp(5, 9, HALL, 0), warp(6, 9, HALL, 0)], signs=[
    sign(0, 3, '@Bed'), sign(1, 4, '@Bed'), sign(2, 3, '@Bed'), sign(2, 4, '@Bed'), sign(9, 2, '@Computer'), sign(5, 1, '@Window'), sign(6, 1, '@Window'),
    sign(1, 7, '@TV'), sign(1, 8, '@TV'), sign(0, 7, '@TV'), sign(2, 8, '@TV'), sign(11, 4, '@Shelf'), sign(11, 5, '@Shelf'), sign(11, 6, '@Shelf'),
    sign(3, 4, '@Pikachu'), sign(10, 7, '@Snorlax'), sign(10, 8, '@Snorlax'), sign(11, 7, '@Snorlax'), sign(9, 8, '@Swablu'), sign(3, 2, '@Lamp')])
write_scripts(ROOM, r'''
@ VAR_CORALIA_STATE  0: asleep, 1: awake, 2: had breakfast with the parents, 3: on the way to LITTLEROOT, 4: has been there

@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	call_if_eq VAR_CORALIA_STATE, 0, @@_EventScript_NewMorning
	end

@@_EventScript_NewMorning::
	setrespawn HEAL_LOCATION_CORALIA_ISLE_HOME
	initclock 10, 0
	setflag FLAG_SET_WALL_CLOCK
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_STATE, 0, @@_EventScript_WakeUp
	.2byte 0

@@_EventScript_WakeUp::
	lockall
	delay 60
	playse SE_PIN
	applymovement LOCALID_PLAYER, @@_Movement_Startle
	waitmovement 0
	msgbox @@_Text_OnlyADream, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, @@_Movement_JumpOutOfBed
	waitmovement 0
	msgbox @@_Text_SmellOfBreakfast, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_STATE, 1
	releaseall
	end

@@_Movement_Startle:
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	delay_8
	face_right
	delay_16
	delay_8
	face_down
	delay_16
	step_end

@@_Movement_JumpOutOfBed:
	jump_2_right
	delay_16
	face_down
	delay_16
	step_end

@@_EventScript_Bed::
	lockall
	msgbox @@_Text_RestABit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox @@_Text_WellRested, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_NoRest::
	releaseall
	end

@@_EventScript_Computer::
	lockall
	playse SE_PC_LOGIN
	msgbox @@_Text_MailFromProf, MSGBOX_DEFAULT
	playse SE_PC_OFF
	releaseall
	end

@@_EventScript_Window::
	msgbox @@_Text_Window, MSGBOX_SIGN
	end

@@_EventScript_TV::
	msgbox @@_Text_TV, MSGBOX_SIGN
	end

@@_EventScript_Shelf::
	msgbox @@_Text_Shelf, MSGBOX_SIGN
	end

@@_EventScript_Lamp::
	msgbox @@_Text_Lamp, MSGBOX_SIGN
	end

@@_EventScript_Pikachu::
	lockall
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox @@_Text_Pikachu, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

@@_EventScript_Snorlax::
	msgbox @@_Text_Snorlax, MSGBOX_SIGN
	end

@@_EventScript_Swablu::
	msgbox @@_Text_Swablu, MSGBOX_SIGN
	end
''', [
    ('OnlyADream', "…!\\p… … …\\pIt was only a dream…\\pBut that dark shadow… and the warm light that saved you… They felt so real!",
     "…!\\p… … …\\pEs war nur ein Traum…\\pAber dieser dunkle Schatten… und das warme Licht, das dich gerettet hat… Alles fühlte sich so echt an!"),
    ('SmellOfBreakfast', "Mmmh! It smells of pancakes. MOM and DAD must be in the kitchen already.",
     "Mmmh! Es duftet nach Pfannkuchen. MAMA und PAPA sind bestimmt schon in der Küche."),
    ('RestABit', "It's your soft, warm bed.\\pDo you want to rest a bit?", "Dein weiches, warmes Bett.\\pMöchtest du dich ein bisschen ausruhen?"),
    ('WellRested', "Only sweet dreams this time! You feel wonderful.", "Diesmal gab es nur schöne Träume! Du fühlst dich wunderbar."),
    ('MailFromProf', "{PLAYER} booted up the computer.\\pThere's a mail from PROF. BIRCH!\\p“Hello, {PLAYER}! I'm looking forward to seeing you in LITTLEROOT TOWN.\\p“The sailor at the pier knows the way!”",
     "{PLAYER} schaltet den Computer ein.\\pEine Mail von PROF. ZEDER!\\p“Hallo, {PLAYER}! Ich freue mich schon auf dich in WURZELHEIM.\\p“Der Matrose am Steg kennt den Weg!”"),
    ('Window', "The sea glitters in the morning sun. You can hear the WINGULL from here.", "Das Meer glitzert in der Morgensonne. Bis hierher hört man die WINGULL rufen."),
    ('TV', "A cartoon is on! A MUNCHLAX is looking for its lunch box.\\p…It's sitting on it!", "Es läuft ein Zeichentrickfilm! Ein MAMPFAXO sucht seine Brotdose.\\p…Es sitzt drauf!"),
    ('Shelf', "“The Little PIPLUP”, “A Star for CLEFFA”, “First Steps for TRAINERS”…\\pYou've read them all at least three times.",
     "“Das kleine PLINFA”, “Ein Stern für PII”, “Erste Schritte für TRAINER”…\\pDu hast sie alle mindestens dreimal gelesen."),
    ('Lamp', "The night-light is still on. It stayed on all night long.", "Das Nachtlicht brennt noch. Es hat die ganze Nacht auf dich aufgepasst."),
    ('Pikachu', "Your PIKACHU doll. It squeaks when you squeeze it!", "Deine PIKACHU-Puppe. Sie quietscht, wenn man sie drückt!"),
    ('Snorlax', "The big SNORLAX doll. Nothing is better to cuddle!", "Die große RELAXO-Puppe. Mit nichts lässt es sich besser kuscheln!"),
    ('Swablu', "Your SWABLU doll is as fluffy as a cloud.", "Deine WABLU-Puppe ist flauschig wie eine Wolke."),
])

# ------------------------------------------------------------------ the hallway

write_map(HALL, 'LAYOUT_TM_HOME_HALL', [warp(2, 1, ROOM, 0), warp(15, 1, PARENTS, 0), warp(8, 6, KITCHEN, 0), warp(9, 6, KITCHEN, 0)], signs=[
    sign(4, 1, '@PictureMareep'), sign(5, 1, '@PictureMareep'), sign(8, 1, '@PictureGastly'), sign(9, 1, '@PictureGastly'),
    sign(12, 1, '@PicturePidgey'), sign(13, 1, '@PicturePidgey'), sign(15, 1, '@ParentsDoor'), sign(0, 5, '@Flowers'), sign(1, 5, '@Flowers'),
    sign(16, 5, '@Shoes'), sign(17, 5, '@Shoes')])
write_scripts(HALL, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	call_if_lt VAR_CORALIA_STATE, 3, @@_EventScript_LockParentsDoor
	end

@@_EventScript_LockParentsDoor::
	setmetatile 15, 1, METATILE_CoraliaHall_Door, TRUE
	return

@@_EventScript_ParentsDoor::
	lockall
	goto_if_ge VAR_CORALIA_STATE, 3, @@_EventScript_ParentsDoorOpen
	playse SE_PIN
	msgbox @@_Text_DoorLocked, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_ParentsDoorOpen::
	msgbox @@_Text_DoorOpen, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_PictureMareep::
	msgbox @@_Text_PictureMareep, MSGBOX_SIGN
	end

@@_EventScript_PictureGastly::
	msgbox @@_Text_PictureGastly, MSGBOX_SIGN
	end

@@_EventScript_PicturePidgey::
	msgbox @@_Text_PicturePidgey, MSGBOX_SIGN
	end

@@_EventScript_Flowers::
	msgbox @@_Text_Flowers, MSGBOX_SIGN
	end

@@_EventScript_Shoes::
	msgbox @@_Text_Shoes, MSGBOX_SIGN
	end
''', [
    ('DoorLocked', "This is MOM and DAD's room.\\p…It's locked!", "Das ist das Zimmer von MAMA und PAPA.\\p…Es ist abgeschlossen!"),
    ('DoorOpen', "This is MOM and DAD's room.\\pThe key is in the door. It's open!", "Das ist das Zimmer von MAMA und PAPA.\\pDer Schlüssel steckt. Es ist offen!"),
    ('PictureMareep', "A picture of a MAREEP on a flower meadow.\\pIts wool looks so soft that you want to touch it.", "Ein Bild von einem VOLTILAMM auf einer Blumenwiese.\\pSeine Wolle sieht so weich aus, dass man sie streicheln möchte."),
    ('PictureGastly', "A picture of a GASTLY at the graveyard.\\p…Did it just wink at you?", "Ein Bild von einem NEBULAK auf dem Friedhof.\\p…Hat es dir gerade zugezwinkert?"),
    ('PicturePidgey', "A picture of a PIDGEY on the roof of a house.\\pIt's enjoying the last rays of the sun.", "Ein Bild von einem TAUBSI auf einem Hausdach.\\pEs genießt die letzten Sonnenstrahlen."),
    ('Flowers', "Fresh flowers from the garden. MOM picked them this morning.", "Frische Blumen aus dem Garten. MAMA hat sie heute Morgen gepflückt."),
    ('Shoes', "The shoes of the whole family, neatly in a row.\\p…Well, almost.", "Die Schuhe der ganzen Familie, ordentlich in einer Reihe.\\p…Na ja, fast."),
])

# ------------------------------------------------------------------ the living-kitchen

write_map(KITCHEN, 'LAYOUT_TM_HOME_LIVING', [warp(8, 1, HALL, 2), warp(7, 11, ISLE, 0), warp(8, 11, ISLE, 0)], [
    obj('MOM', 3, 6, 'FACE_RIGHT', '@Mom', 'FLAG_HIDE_CORALIA_ISLE_PARENTS', 'LOCALID_CORALIA_MOM'),
    obj('NORMAN', 7, 6, 'FACE_LEFT', '@Dad', 'FLAG_HIDE_CORALIA_ISLE_PARENTS', 'LOCALID_CORALIA_DAD')], [
    sign(4, 5, '@Table'), sign(5, 5, '@Table'), sign(6, 5, '@Table'), sign(4, 6, '@Table'), sign(6, 6, '@Table'), sign(4, 7, '@Table'), sign(5, 7, '@Table'), sign(6, 7, '@Table'),
    sign(0, 2, '@Fridge'), sign(0, 3, '@Fridge'), sign(3, 2, '@Stove'), sign(1, 2, '@Kitchen'), sign(2, 2, '@Kitchen'), sign(4, 2, '@Kitchen'), sign(5, 2, '@Kitchen'), sign(6, 2, '@Kitchen'),
    sign(7, 1, '@Clock'), sign(9, 2, '@Books'), sign(10, 2, '@Books'), sign(11, 2, '@Books'), sign(12, 2, '@TV'), sign(13, 2, '@TV'), sign(14, 2, '@TV'), sign(15, 2, '@TV'),
    sign(12, 6, '@Newspaper'), sign(13, 6, '@Newspaper'), sign(14, 6, '@Newspaper'), sign(15, 6, '@Newspaper'), sign(12, 5, '@Newspaper'), sign(13, 5, '@Newspaper'), sign(14, 5, '@Newspaper'), sign(15, 5, '@Newspaper')])
write_scripts(KITCHEN, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	call_if_eq VAR_CORALIA_STATE, 1, @@_EventScript_TenOClock
	end

@ It is always 10 o'clock when MOM and DAD say good morning
@@_EventScript_TenOClock::
	initclock 10, 0
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_STATE, 1, @@_EventScript_GoodMorning
	.2byte 0

@@_EventScript_GoodMorning::
	lockall
	playse SE_PIN
	applymovement LOCALID_CORALIA_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_MOM, Common_Movement_Delay48
	waitmovement 0
	msgbox @@_Text_GoodMorning, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, @@_Movement_PlayerToTable
	waitmovement 0
	applymovement LOCALID_CORALIA_DAD, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox @@_Text_DadAsksAboutDream, MSGBOX_DEFAULT
	msgbox @@_Text_MomBigDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, @@_Movement_MomToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox @@_Text_TakeTheseShoes, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_PutOnShoes
	waitfanfare
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	msgbox @@_Text_ExplainShoes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, @@_Movement_MomBackToSeat
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement LOCALID_CORALIA_DAD, @@_Movement_DadWhisper
	waitmovement 0
	msgbox @@_Text_DadWhispersCode, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, Common_Movement_QuestionMark
	waitmovement 0
	msgbox @@_Text_WhatAreYouWhispering, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_DAD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox @@_Text_NothingAtAll, MSGBOX_DEFAULT
	msgbox @@_Text_SailorAtThePier, MSGBOX_DEFAULT
	setvar VAR_CORALIA_STATE, 2
	releaseall
	end

@@_Movement_PlayerToTable:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

@@_Movement_MomToPlayer:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

@@_Movement_MomBackToSeat:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

@@_Movement_DadWhisper:
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	step_end

@@_EventScript_Mom::
	lock
	faceplayer
	msgbox @@_Text_MomTakeCare, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement LOCALID_CORALIA_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@@_EventScript_Dad::
	lock
	faceplayer
	msgbox @@_Text_DadRemindsCode, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_DAD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@@_EventScript_Table::
	lockall
	goto_if_ge VAR_CORALIA_STATE, 3, @@_EventScript_Note
	msgbox @@_Text_Breakfast, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Note::
	msgbox @@_Text_Note, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Fridge::
	msgbox @@_Text_Fridge, MSGBOX_SIGN
	end

@@_EventScript_Stove::
	msgbox @@_Text_Stove, MSGBOX_SIGN
	end

@@_EventScript_Kitchen::
	msgbox @@_Text_Kitchen, MSGBOX_SIGN
	end

@@_EventScript_Clock::
	lockall
	gettime
	buffernumberstring STR_VAR_1, VAR_0x8000
	msgbox @@_Text_Clock, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Books::
	msgbox @@_Text_Books, MSGBOX_SIGN
	end

@@_EventScript_TV::
	msgbox @@_Text_TV, MSGBOX_SIGN
	end

@@_EventScript_Newspaper::
	msgbox @@_Text_Newspaper, MSGBOX_SIGN
	end
''', [
    ('GoodMorning', "MOM: Good morning, {PLAYER}! It's ten o'clock already, sleepyhead!\\pCome and sit with us. There are pancakes!",
     "MAMA: Guten Morgen, {PLAYER}! Es ist schon zehn Uhr, du Schlafmütze!\\pKomm, setz dich zu uns. Es gibt Pfannkuchen!"),
    ('DadAsksAboutDream', "DAD: Good morning! You tossed and turned a lot last night.\\pA dark shadow in your dream? And a light that brought you back?\\pHm… They say on our isle that CRESSELIA watches over children's dreams.\\pLooks like somebody has taken good care of you!",
     "PAPA: Guten Morgen! Du hast heute Nacht ganz schön unruhig geschlafen.\\pEin dunkler Schatten im Traum? Und ein Licht, das dich zurückgeholt hat?\\pHm… Auf unserer Insel sagt man, dass CRESSELIA über die Träume der Kinder wacht.\\pDa hat wohl jemand gut auf dich aufgepasst!"),
    ('MomBigDay', "MOM: And that on your big day! PROF. BIRCH is waiting for you in LITTLEROOT TOWN.\\pOur new little house is there, too. It's not far from DAD's GYM.\\pBut wait, I have something for you!",
     "MAMA: Und das vor deinem großen Tag! PROF. ZEDER wartet in WURZELHEIM auf dich.\\pDort steht auch unser neues Häuschen. Es ist nicht weit weg von PAPAs ARENA.\\pAber warte, ich habe da noch etwas für dich!"),
    ('TakeTheseShoes', "MOM: Here, honey! These RUNNING SHOES are for you.", "MAMA: Hier, Schatz! Diese TURBOTRETER sind für dich."),
    ('PutOnShoes', "{PLAYER} put on the RUNNING SHOES!", "{PLAYER} zieht die TURBOTRETER an!"),
    ('ExplainShoes', "MOM: They fit perfectly! Hold down the B Button to run.\\pBut don't run in the house… Oh well, today you may!", "MAMA: Sie passen perfekt! Halte den B-Knopf gedrückt, um zu rennen.\\pAber nicht im Haus… Na gut, heute darfst du!"),
    ('DadWhispersCode', "DAD: Psst! {PLAYER}, come a bit closer…\\p…I know a secret code!\\pOpen the MENU, choose SECRET CODES and enter this word:\\p“BEGINNING”\\pIt gives you a little something for your journey. But that stays between us!",
     "PAPA: Pssst! {PLAYER}, komm mal näher…\\p…Ich kenne einen geheimen Code!\\pÖffne das MENÜ, wähle GEHEIMCODES und gib dieses Wort ein:\\p“BEGINNING”\\pDann bekommst du eine Kleinigkeit für deine Reise. Aber das bleibt unter uns!"),
    ('WhatAreYouWhispering', "MOM: What are you two whispering about?", "MAMA: Was flüstert ihr beiden denn da?"),
    ('NothingAtAll', "DAD: Oh, nothing! Nothing at all! These pancakes are really delicious!", "PAPA: Ach, nichts! Gar nichts! Die Pfannkuchen sind wirklich köstlich!"),
    ('SailorAtThePier', "MOM: …I see.\\pThe sailor at the pier in the south takes you to LITTLEROOT. Do have a look around our isle first!\\pWe'll take the fast ferry and will be there before you!",
     "MAMA: …Aha.\\pDer Matrose am Steg im Süden bringt dich nach WURZELHEIM. Schau dich vorher ruhig noch auf unserer Insel um!\\pWir nehmen die schnelle Fähre und sind bestimmt vor dir da!"),
    ('MomTakeCare', "MOM: Take good care of yourself, {PLAYER}. And rest whenever you're tired!", "MAMA: Pass gut auf dich auf, {PLAYER}. Und ruh dich aus, wenn du müde bist!"),
    ('DadRemindsCode', "DAD: Have you forgotten it? Psst…\\pMENU, then SECRET CODES, then “BEGINNING”.\\pNot a word to MOM!", "PAPA: Hast du ihn vergessen? Pssst…\\pMENÜ, dann GEHEIMCODES, dann “BEGINNING”.\\pKein Wort zu MAMA!"),
    ('Breakfast', "Pancakes, fried eggs and hot cocoa. The best breakfast on the isle!", "Pfannkuchen, Spiegeleier und heißer Kakao. Das beste Frühstück der ganzen Insel!"),
    ('Note', "There's a note on the table.\\p“Dear {PLAYER}, this house will always be your home. Come and rest here whenever you like.\\p“Our room is open. You may use the game console, but don't break my record!\\pMOM and DAD”",
     "Auf dem Tisch liegt ein Zettel.\\p“{PLAYER}, dieses Haus bleibt immer dein Zuhause. Ruh dich hier aus, wann immer du magst.\\p“Unser Zimmer ist offen. Du darfst an die Spielkonsole, aber wehe, du brichst meinen Rekord!\\pMAMA und PAPA”"),
    ('Fridge', "MOOMOO MILK, berries and a big pudding.\\pA note says: “DAD's! Hands off!”", "KUHMUH-MILCH, Beeren und ein großer Pudding.\\pDarauf klebt ein Zettel: “PAPAs! Finger weg!”"),
    ('Stove', "The pan is still warm.", "Die Pfanne ist noch warm."),
    ('Kitchen', "Everything is clean and shiny. It smells of fresh pancakes.", "Alles ist blitzblank. Es duftet nach frischen Pfannkuchen."),
    ('Clock', "The kitchen clock ticks calmly.\\pIt's past {STR_VAR_1} o'clock.", "Die Küchenuhr tickt gemütlich vor sich hin.\\pEs ist {STR_VAR_1} Uhr durch."),
    ('Books', "Cookbooks for MOM and books about battles for DAD.", "Kochbücher für MAMA und Bücher über Kämpfe für PAPA."),
    ('TV', "The weather for today: sunshine, a light breeze and soft waves.", "Das Wetter für heute: Sonnenschein, eine leichte Brise und sanfte Wellen."),
    ('Newspaper', "The ISLE NEWS: “Strange dreams on CORALIA ISLE! Was a dark shadow seen at the lighthouse?”", "Der INSELBOTE: “Seltsame Träume auf INSEL CORALIA! Wurde am Leuchtturm ein dunkler Schatten gesehen?”"),
])

# ------------------------------------------------------------------ the parents' room

write_map(PARENTS, 'LAYOUT_TM_HOME_PARENTS', [warp(6, 9, HALL, 1), warp(7, 9, HALL, 1)], signs=[
    sign(4, 4, '@Bed'), sign(5, 4, '@Bed'), sign(6, 4, '@Bed'), sign(7, 4, '@Bed'), sign(4, 3, '@Bed'), sign(7, 3, '@Bed')] +
    [sign(x, 5, '@Console') for x in range(9, 14)] + [sign(9, 2, '@Wardrobe'), sign(10, 2, '@Wardrobe'), sign(11, 2, '@Vanity'), sign(12, 2, '@Vanity'), sign(13, 2, '@Vanity'),
    sign(0, 7, '@Books'), sign(1, 7, '@Books'), sign(1, 6, '@Books'), sign(1, 5, '@Marill'), sign(3, 2, '@Photo'), sign(8, 2, '@Photo')])
write_scripts(PARENTS, r'''
@@_MapScripts::
	.byte 0

@@_EventScript_Bed::
	msgbox @@_Text_Bed, MSGBOX_SIGN
	end

@@_EventScript_Console::
	lockall
	msgbox @@_Text_PlayConsole, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_DontPlay
	playse SE_PC_ON
	random 4
	call_if_eq VAR_RESULT, 0, @@_EventScript_Record
	call_if_ne VAR_RESULT, 0, @@_EventScript_Close
	releaseall
	end

@@_EventScript_Record::
	playfanfare MUS_LEVEL_UP
	msgbox @@_Text_Record, MSGBOX_DEFAULT
	waitfanfare
	setvar VAR_RESULT, 0
	return

@@_EventScript_Close::
	msgbox @@_Text_Close, MSGBOX_DEFAULT
	return

@@_EventScript_DontPlay::
	releaseall
	end

@@_EventScript_Wardrobe::
	msgbox @@_Text_Wardrobe, MSGBOX_SIGN
	end

@@_EventScript_Vanity::
	msgbox @@_Text_Vanity, MSGBOX_SIGN
	end

@@_EventScript_Books::
	msgbox @@_Text_Books, MSGBOX_SIGN
	end

@@_EventScript_Marill::
	msgbox @@_Text_Marill, MSGBOX_SIGN
	end

@@_EventScript_Photo::
	msgbox @@_Text_Photo, MSGBOX_SIGN
	end
''', [
    ('Bed', "MOM and DAD's big bed. The blanket has little hearts on it.", "Das große Bett von MAMA und PAPA. Auf der Decke sind kleine Herzen."),
    ('PlayConsole', "DAD's game console! “VOLTORB JUMP” is in it.\\pDo you want to play a round?", "PAPAs Spielkonsole! “VOLTOBAL-HÜPFER” ist eingelegt.\\pMöchtest du eine Runde spielen?"),
    ('Record', "Jump, jump, jump…\\pNEW RECORD!\\pDAD will be so jealous!", "Hüpf, hüpf, hüpf…\\pNEUER REKORD!\\pDa wird PAPA aber neidisch sein!"),
    ('Close', "Jump, jump… BOOM!\\pSo close! Only a few points short of DAD's record.", "Hüpf, hüpf… BUMM!\\pSo knapp! Nur noch ein paar Punkte bis zu PAPAs Rekord."),
    ('Wardrobe', "Dozens of dresses, and four identical red jackets.", "Dutzende Kleider und vier genau gleiche rote Jacken."),
    ('Vanity', "MOM's dressing table. It smells of roses.", "MAMAs Schminktisch. Es duftet nach Rosen."),
    ('Books', "“Being a GYM LEADER for Beginners”\\pIt looks well-thumbed.", "“ARENALEITER für Anfänger”\\pEs sieht sehr zerlesen aus."),
    ('Marill', "A MARILL doll. DAD won it for MOM at the fair.", "Eine MARILL-Puppe. PAPA hat sie auf dem Jahrmarkt für MAMA gewonnen."),
    ('Photo', "A photo is next to the lamp. It's you as a baby, with a SLAKOTH in your arms!", "Neben der Lampe steht ein Foto. Das bist du als Baby, mit einem BUMMELZ im Arm!"),
])

# ------------------------------------------------------------------ the island

write_map(ISLE, 'LAYOUT_TM_ISLAND', [warp(24, 18, KITCHEN, 1), warp(38, 18, H1, 0), warp(19, 31, H2, 0), warp(43, 32, H3, 0)], [
    obj('SAILOR', 32, 51, 'FACE_UP', '@Sailor', local='LOCALID_CORALIA_SAILOR'),
    obj('MR_BRINEYS_BOAT', 35, 51, 'FACE_LEFT', '0x0', local='LOCALID_CORALIA_BOAT', z=1),
    obj('LITTLE_GIRL', 30, 30, 'WANDER_AROUND', '@Girl', rx=2, ry=1),
    obj('OBJ_EVENT_GFX_SPECIES(SKITTY)', 34, 29, 'WANDER_AROUND', '@Skitty', rx=2, ry=1),
    obj('TUBER_M', 45, 43, 'FACE_RIGHT', '@Tuber'),
    obj('EXPERT_M', 50, 22, 'LOOK_AROUND', '@OldMan'),
    obj('FISHERMAN', 5, 28, 'FACE_LEFT', '@Fisherman'),
    obj('WOMAN_1', 29, 22, 'WANDER_LEFT_AND_RIGHT', '@Woman', rx=3),
    obj('OBJ_EVENT_GFX_SPECIES(WINGULL)', 24, 48, 'WANDER_AROUND', '@Wingull', rx=2, ry=1),
    ball(31, 7, 'ITEM_POKE_BALL', 'FLAG_ITEM_CORALIA_ISLE_POKE_BALL'),
    ball(46, 19, 'ITEM_RARE_CANDY', 'FLAG_ITEM_CORALIA_ISLE_RARE_CANDY'),
    ball(10, 22, 'ITEM_PEARL', 'FLAG_ITEM_CORALIA_ISLE_PEARL')], [
    sign(29, 24, '@SignVillage'), sign(29, 44, '@SignPier'), sign(47, 21, '@SignMeadow'), sign(51, 20, '@SignLighthouse'), sign(26, 19, '@Mailbox'),
    sign(53, 20, '@LighthouseDoor')] + [sign(x, y, '@Fountain') for x in (31, 32, 33) for y in (27, 28, 29)], outdoor=True, music=MUSIC)
write_scripts(ISLE, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	end

@@_EventScript_Sailor::
	lock
	faceplayer
	call_if_lt VAR_CORALIA_STATE, 3, @@_EventScript_AskFirstTrip
	call_if_ge VAR_CORALIA_STATE, 3, @@_EventScript_AskTrip
	goto_if_eq VAR_RESULT, NO, @@_EventScript_StayHere
	msgbox @@_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call_if_lt VAR_CORALIA_STATE, 3, @@_EventScript_LeaveHome
	call CoraliaIsle_EventScript_ShipSounds
	warp MAP_LITTLEROOT_TOWN, 9, 11
	waitstate
	release
	end

@@_EventScript_AskFirstTrip::
	msgbox @@_Text_FirstTrip, MSGBOX_YESNO
	return

@@_EventScript_AskTrip::
	msgbox @@_Text_Trip, MSGBOX_YESNO
	return

@@_EventScript_StayHere::
	msgbox @@_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@ the waves carry the boat away; used by the sailor in LITTLEROOT, too
CoraliaIsle_EventScript_ShipSounds::
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	return

@ what the moving truck did before: the new house in LITTLEROOT is ready to live in
@@_EventScript_LeaveHome::
	setvar VAR_CORALIA_STATE, 3
	setflag FLAG_HIDE_CORALIA_ISLE_PARENTS
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setflag FLAG_SYS_TV_HOME
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, @@_EventScript_LeaveHomeFemale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 1
	return

@@_EventScript_LeaveHomeFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 1
	return

@@_EventScript_Girl::
	msgbox @@_Text_Girl, MSGBOX_NPC
	end

@@_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox @@_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox @@_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_Tuber::
	msgbox @@_Text_Tuber, MSGBOX_NPC
	end

@@_EventScript_OldMan::
	msgbox @@_Text_OldMan, MSGBOX_NPC
	end

@@_EventScript_Fisherman::
	msgbox @@_Text_Fisherman, MSGBOX_NPC
	end

@@_EventScript_Woman::
	msgbox @@_Text_Woman, MSGBOX_NPC
	end

@@_EventScript_SignVillage::
	msgbox @@_Text_SignVillage, MSGBOX_SIGN
	end

@@_EventScript_SignPier::
	msgbox @@_Text_SignPier, MSGBOX_SIGN
	end

@@_EventScript_SignMeadow::
	msgbox @@_Text_SignMeadow, MSGBOX_SIGN
	end

@@_EventScript_SignLighthouse::
	msgbox @@_Text_SignLighthouse, MSGBOX_SIGN
	end

@@_EventScript_LighthouseDoor::
	msgbox @@_Text_LighthouseDoor, MSGBOX_SIGN
	end

@@_EventScript_Mailbox::
	msgbox @@_Text_Mailbox, MSGBOX_SIGN
	end

@@_EventScript_Fountain::
	msgbox @@_Text_Fountain, MSGBOX_SIGN
	end
''', [
    ('FirstTrip', "Ahoy, {PLAYER}! Your parents told me you're going to LITTLEROOT TOWN today.\\pThe sea is calm and my boat is ready. Shall we set sail?",
     "Ahoi, {PLAYER}! Deine Eltern haben erzählt, dass du heute nach WURZELHEIM willst.\\pDie See ist ruhig und mein Boot liegt bereit. Wollen wir ablegen?"),
    ('Trip', "Ahoy, {PLAYER}! Shall I take you to LITTLEROOT TOWN?", "Ahoi, {PLAYER}! Soll ich dich nach WURZELHEIM bringen?"),
    ('AllAboard', "All aboard! Cast off!", "Alle Mann an Bord! Leinen los!"),
    ('StayHere', "Enjoy the sun a bit longer. I'm not going anywhere.", "Dann genieß noch ein bisschen die Sonne. Ich laufe dir nicht weg."),
    ('Girl', "SKITTY always chases its own tail! It has never caught it, though.", "ENECO jagt immer seinen eigenen Schwanz! Erwischt hat es ihn aber noch nie."),
    ('Skitty', "SKITTY: Meeow?", "ENECO: Miiiau?"),
    ('Wingull', "WINGULL: Pihyoh!", "WINGULL: Pihjoh!"),
    ('Tuber', "I'm building a castle! A KRABBY lives in it. It's the king!", "Ich baue eine Burg! Da wohnt ein KRABBY drin. Es ist der König!"),
    ('OldMan', "When I was young, I had a terrible dream here. A dark shadow didn't let me go…\\pThen a light like the moon came over the sea and took the fear away.\\pIt was CRESSELIA! It lost this feather, and I've kept it ever since.",
     "Als ich jung war, hatte ich hier einen schrecklichen Traum. Ein dunkler Schatten ließ mich nicht los…\\pDann kam ein Licht wie der Mond übers Meer und nahm mir die Angst.\\pDas war CRESSELIA! Diese Feder hat es verloren, und ich bewahre sie bis heute auf."),
    ('Fisherman', "Listen to the waves… Shhh…\\pThere's no better place for fishing in all of ETERNIA!", "Hör dir das Rauschen der Wellen an… Schhh…\\pIn ganz ETERNIA gibt es keinen schöneren Ort zum Angeln!"),
    ('Woman', "Every house here has flowers at its windows. The whole village smells of them in summer!", "Bei uns hat jedes Haus Blumen am Fenster. Im Sommer duftet das ganze Dorf danach!"),
    ('SignVillage', "CORALIA ISLE\\p“Where the waves sing you to sleep.”", "INSEL CORALIA\\p“Wo dich die Wellen in den Schlaf singen.”"),
    ('SignPier', "PIER\\pBoats to LITTLEROOT TOWN", "STEG\\pBoote nach WURZELHEIM"),
    ('SignMeadow', "Wild POKéMON live in the tall grass!\\pPlease take a POKéMON of your own with you.", "Im hohen Gras leben wilde POKéMON!\\pBitte nimm ein eigenes POKéMON mit."),
    ('SignLighthouse', "CORALIA LIGHTHOUSE\\pIt shows every sailor the way home.", "LEUCHTTURM VON CORALIA\\pEr zeigt jedem Seemann den Weg nach Hause."),
    ('LighthouseDoor', "It's locked. The lighthouse keeper sleeps during the day.", "Abgeschlossen. Der Leuchtturmwärter schläft am Tag."),
    ('Mailbox', "{PLAYER}'s family", "Hier wohnt Familie {PLAYER}."),
    ('Fountain', "The water is crystal clear. Coins glitter at the bottom.\\pPeople make a wish here.", "Das Wasser ist glasklar. Am Boden glitzern Münzen.\\pHier darf man sich etwas wünschen."),
])

# ------------------------------------------------------------------ the neighbours

GIFT = r'''
@@_MapScripts::
	.byte 0

@@_EventScript_Giver::
	lock
	faceplayer
	goto_if_set FLAGNAME, @@_EventScript_After
	msgbox @@_Text_Gift, MSGBOX_DEFAULT
	giveitem ITEMNAME, NUMBER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAGNAME
	msgbox @@_Text_After, MSGBOX_DEFAULT
	release
	end

@@_EventScript_After::
	msgbox @@_Text_After, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Other::
	msgbox @@_Text_Other, MSGBOX_NPC
	end
'''


def gift(flag, item, n):
    return GIFT.replace('FLAGNAME', flag).replace('ITEMNAME', item).replace('NUMBER', str(n))


CRY = r'''
@@_EventScript_Mon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NAME, CRY_MODE_NORMAL
	msgbox @@_Text_Mon, MSGBOX_DEFAULT
	waitmoncry
	release
	end
'''
write_map(H1, 'LAYOUT_HOUSE2', [warp(3, 7, ISLE, 1), warp(4, 7, ISLE, 1)], [
    obj('EXPERT_F', 3, 3, 'FACE_RIGHT', '@Giver'), obj('LITTLE_BOY', 7, 4, 'LOOK_AROUND', '@Other')])
write_scripts(H1, gift('FLAG_RECEIVED_CORALIA_ISLE_BERRIES', 'ITEM_ORAN_BERRY', 5), [
    ('Gift', "Oh, {PLAYER}! You're setting out today, aren't you? I picked these for you.", "Oh, {PLAYER}! Du ziehst doch heute los, nicht wahr? Die hier habe ich für dich gepflückt."),
    ('After', "If a POKéMON holds an ORAN BERRY, it eats it when it feels weak.", "Trägt ein POKéMON eine SINELBEERE, isst es sie, sobald es sich schwach fühlt."),
    ('Other', "Grandma says I may leave the isle when I'm as tall as the lighthouse!", "Oma sagt, ich darf von der Insel weg, wenn ich so groß wie der Leuchtturm bin!")])

write_map(H2, 'LAYOUT_HOUSE3', [warp(3, 7, ISLE, 2), warp(4, 7, ISLE, 2)], [
    obj('WOMAN_1', 6, 3, 'FACE_LEFT', '@Giver'), obj('OBJ_EVENT_GFX_SPECIES(MAREEP)', 4, 5, 'WANDER_AROUND', '@Mon', rx=1, ry=1)])
write_scripts(H2, gift('FLAG_RECEIVED_CORALIA_ISLE_POTIONS', 'ITEM_POTION', 3).split('@@_EventScript_Other::')[0] + CRY.replace('NAME', 'MAREEP').lstrip('\n'), [
    ('Gift', "I knit sweaters from my MAREEP's wool. They're wonderfully warm, but they crackle a bit!\\pTake these with you. You'll need them more than I do.",
     "Ich stricke Pullover aus der Wolle von meinem VOLTILAMM. Sie sind herrlich warm, knistern aber ein bisschen!\\pNimm die hier mit. Du brauchst sie dringender als ich."),
    ('After', "The picture in your hallway shows my MAREEP. Your MOM painted it herself!", "Das Bild bei euch im Flur zeigt mein VOLTILAMM. Deine MAMA hat es selbst gemalt!"),
    ('Mon', "MAREEP: Baaah!", "VOLTILAMM: Mäh-hähäh!")])

write_map(H3, 'LAYOUT_HOUSE4', [warp(3, 8, ISLE, 3), warp(4, 8, ISLE, 3)], [
    obj('OLD_MAN', 2, 3, 'FACE_DOWN', '@Giver'), obj('TWIN', 6, 5, 'LOOK_AROUND', '@Other')])
write_scripts(H3, gift('FLAG_RECEIVED_CORALIA_ISLE_CHARM', 'ITEM_SOOTHE_BELL', 1), [
    ('Gift', "A bad dream? Then take this little bell with you. Its sound calms people and POKéMON alike.", "Ein schlimmer Traum? Dann nimm dieses Glöckchen mit. Sein Klang beruhigt Menschen und POKéMON."),
    ('After', "Whoever is kind to POKéMON has nothing to fear in the dark.", "Wer gut zu POKéMON ist, muss sich auch im Dunkeln nicht fürchten."),
    ('Other', "Your DAD taught me how to throw a ball! I always hit the lamp.", "Dein PAPA hat mir das Werfen beigebracht! Ich treffe immer die Lampe.")])

# '@Name' in a map.json stands for the script Name of that map
for n in IDS:
    t = open(M + n + '/map.json').read()
    open(M + n + '/map.json', 'w').write(re.sub(r'"@(\w+)"', r'"%s_EventScript_\1"' % n, t))
open('dev_scripts/tourmaline/dialogue_de/24_coralia.txt', 'w', encoding='utf-8').write('# Insel Coralia: der neue Anfang des Spiels (von island/make_maps.py)\n' + '\n'.join(DE) + '''
LittlerootTown_Text_SailorWelcome = MATROSE: Land in Sicht! Das ist WURZELHEIM.\\pDort drüben steht euer neues Häuschen, und gleich nebenan wohnt PROF. ZEDER.\\pWenn du mal Heimweh hast, komm einfach zu mir. Ich bringe dich jederzeit zurück auf die INSEL CORALIA!
LittlerootTown_Text_SailorBackToIsle = MATROSE: Ahoi, {PLAYER}! Mein Boot liegt unten an der Bucht.\\pSoll ich dich zur INSEL CORALIA bringen?
LittlerootTown_Text_SailorAnotherTime = MATROSE: Alles klar. Ich warte hier.
''')

# ------------------------------------------------------------------ lists

raw = open(M + 'map_groups.json').read()
G = json.loads(raw)
G['gMapGroup_CoraliaIsle'] = [ISLE, ROOM, HALL, KITCHEN, PARENTS, H1, H2, H3]
if 'gMapGroup_CoraliaIsle' not in G['group_order']:
    G['group_order'].append('gMapGroup_CoraliaIsle')
new = json.dumps(G, indent=2) + '\n'
if new != raw:
    open(M + 'map_groups.json', 'w').write(new)
t = open('data/event_scripts.s').read()
if 'maps/CoraliaIsle/' not in t:
    i = t.index('\t.include "data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc"\n')
    t = t[:i] + ''.join('\t.include "data/maps/%s/scripts.inc"\n' % n for n in IDS) + t[i:]
    open('data/event_scripts.s', 'w').write(t)
b = open('data/layouts/TmHomeHall/map.bin', 'rb').read()
door = struct.unpack_from('<H', b, (18 + 15) * 2)[0] & 1023
t = open('include/constants/metatile_labels.h').read()
s = '#define METATILE_CoraliaHall_Door 0x%03X\n' % door
if 'METATILE_CoraliaHall_Door' in t:
    t = re.sub(r'#define METATILE_CoraliaHall_Door .*\n', s, t)
else:
    i = t.rindex('#endif')
    t = t[:i] + '// gTileset_TmHomeHall (written by dev_scripts/tourmaline/island/make_maps.py)\n' + s + '\n' + t[i:]
open('include/constants/metatile_labels.h', 'w').write(t)
