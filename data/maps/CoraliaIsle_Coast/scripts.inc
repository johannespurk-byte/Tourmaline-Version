CoraliaIsle_Coast_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Coast_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Coast_OnLoad
	.byte 0

CoraliaIsle_Coast_OnTransition:
	setflag FLAG_TEMP_HIDE_LICHT
	call CoraliaIsle_Coast_EventScript_ShowRivals
	setflag FLAG_TEMP_HIDE_GULL
	call_if_eq VAR_QUEST_SHOVEL, 2, CoraliaIsle_Coast_EventScript_GullIsHere
	end

CoraliaIsle_Coast_EventScript_GullIsHere::
	clearflag FLAG_TEMP_HIDE_GULL
	return

CoraliaIsle_Coast_EventScript_Gull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_ENCOUNTER
	msgbox CoraliaIsle_Coast_Text_GullDefends, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_WINGULL, 9, ITEM_NONE
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, CoraliaIsle_Coast_EventScript_GullLaughs
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, CoraliaIsle_Coast_EventScript_GullLaughs
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, CoraliaIsle_Coast_EventScript_GullLaughs
	setvar VAR_QUEST_SHOVEL, 3
	removeobject LOCALID_COAST_GULL
	setflag FLAG_TEMP_HIDE_GULL
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Coast_Text_GotShovel
	waitmessage
	waitfanfare
	msgbox CoraliaIsle_Coast_Text_ShovelBack, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_GullLaughs::
	msgbox CoraliaIsle_Coast_Text_GullLaughs, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_Letter3::
	goto_if_set FLAG_QUEST_LETTER_3, Common_EventScript_NopReturn
	msgbox CoraliaIsle_Coast_Text_LetterHere, MSGBOX_DEFAULT
	playse SE_BALL_TRAY_ENTER
	msgbox CoraliaIsle_Coast_Text_Letter, MSGBOX_DEFAULT
	setflag FLAG_QUEST_LETTER_3
	msgbox CoraliaIsle_Coast_Text_LetterThanks, MSGBOX_DEFAULT
	return

CoraliaIsle_Coast_EventScript_TidePool::
	lockall
	call_if_eq VAR_CORALIA_BOAT, 1, CoraliaIsle_Coast_EventScript_Anchor
	goto_if_ne VAR_QUEST_TRACES, 1, CoraliaIsle_Coast_EventScript_TidePoolText
	goto_if_set FLAG_QUEST_TRACE_3, CoraliaIsle_Coast_EventScript_TidePoolText
	playse SE_PIN
	delay 20
	playse SE_PIN
	delay 20
	playse SE_PIN
	msgbox CoraliaIsle_Coast_Text_Trace, MSGBOX_DEFAULT
	setflag FLAG_QUEST_TRACE_3
	goto_if_unset FLAG_QUEST_TRACE_1, CoraliaIsle_Coast_EventScript_TidePoolMore
	goto_if_unset FLAG_QUEST_TRACE_2, CoraliaIsle_Coast_EventScript_TidePoolMore
	goto_if_unset FLAG_QUEST_TRACE_3, CoraliaIsle_Coast_EventScript_TidePoolMore
	setvar VAR_QUEST_TRACES, 2
	playse SE_NOT_EFFECTIVE
	msgbox CoraliaIsle_Text_TraceAll, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_EventScript_TidePoolMore::
	msgbox CoraliaIsle_Text_TraceMore, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_EventScript_TidePoolText::
	msgbox CoraliaIsle_Coast_Text_TidePool, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------ HEDDA's anchor (see voyage.py)
CoraliaIsle_Coast_EventScript_Anchor::
	goto_if_set FLAG_BOAT_ANCHOR, Common_EventScript_NopReturn
	msgbox CoraliaIsle_Coast_Text_AnchorSee, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Coast_EventScript_AnchorLater
	closemessage
	fadeoutbgm 1
	playse SE_M_ROCK_THROW
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playmoncry SPECIES_DHELMISE, CRY_MODE_ENCOUNTER
	message CoraliaIsle_Coast_Text_AnchorWakes
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_ANCHOR
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, CoraliaIsle_Coast_EventScript_AnchorHolds
	lockall
	playmoncry SPECIES_DHELMISE, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Coast_Text_AnchorCalm, MSGBOX_DEFAULT
	waitmoncry
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Coast_Text_GotAnchor
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_BOAT_ANCHOR
	fadedefaultbgm
	releaseall
	end

CoraliaIsle_Coast_EventScript_AnchorHolds::
	lockall
	fadedefaultbgm
	msgbox CoraliaIsle_Coast_Text_AnchorHolds, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
CoraliaIsle_Coast_EventScript_AnchorLater::
	releaseall
	end

CoraliaIsle_Coast_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_ge VAR_CORALIA_TOWER, 9, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	goto_if_ge VAR_CORALIA_TOWER, 3, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@ The door stays closed until LINNEA has been beaten
CoraliaIsle_Coast_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 3, CoraliaIsle_Coast_EventScript_CloseDoor
	end

CoraliaIsle_Coast_EventScript_CloseDoor::
	setmetatile 41, 23, 0x23D, TRUE
	return

CoraliaIsle_Coast_EventScript_Door::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 3, CoraliaIsle_Coast_EventScript_DoorOpen
	goto_if_unset FLAG_BADGE01_GET, CoraliaIsle_Coast_EventScript_DoorNote
	playse SE_PIN
	msgbox CoraliaIsle_Coast_Text_DoorClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_EventScript_DoorNote::
	msgbox CoraliaIsle_Coast_Text_DoorNote, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_EventScript_DoorOpen::
	msgbox CoraliaIsle_Coast_Text_DoorOpen, MSGBOX_DEFAULT
	releaseall
	end

@ the bell for the victory; whoever had no room for it gets it in the hall
CoraliaIsle_Lighthouse_EventScript_Bell::
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, Common_EventScript_NopReturn
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaThanks, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_LINNEA_BELL
	return

CoraliaIsle_Coast_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaWaits, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaKeeper, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M0
	waitmovement 0
	delay 30
	playse SE_DOOR
	delay 30
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M1
	waitmovement 0
	applymovement LOCALID_COAST_LINNEA, Common_Movement_FacePlayer
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaBattle, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaBegins, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_ENC_LINNEA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, CoraliaIsle_Coast_Text_LinneaDefeat
	lock
	setvar VAR_CORALIA_TOWER, 3
	call CoraliaIsle_Lighthouse_EventScript_Bell
	closemessage
	delay 20
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	delay 20
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	applymovement LOCALID_COAST_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaFlash, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	setmetatile 41, 23, 0x23D, FALSE
	special DrawWholeMapView
	delay 30
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaOpens, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M3
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_COAST_LINNEA
	setflag FLAG_TEMP_HIDE_LINNEA
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

CoraliaIsle_Coast_EventScript_Licht::
	msgbox CoraliaIsle_Coast_Text_Licht, MSGBOX_NPC
	end

CoraliaIsle_Coast_EventScript_OldMan::
	msgbox CoraliaIsle_Coast_Text_OldMan, MSGBOX_NPC
	end

CoraliaIsle_Coast_EventScript_Painter::
	lock
	faceplayer
	call_if_eq VAR_QUEST_MAIL, 1, CoraliaIsle_Coast_EventScript_Letter3
	goto_if_ge VAR_CORALIA_TOWER, 9, CoraliaIsle_Coast_EventScript_PainterAfter
	goto_if_set FLAG_BADGE01_GET, CoraliaIsle_Coast_EventScript_PainterBlind
	msgbox CoraliaIsle_Coast_Text_Painter, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_PainterBlind::
	msgbox CoraliaIsle_Coast_Text_PainterBlind, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_PainterAfter::
	msgbox CoraliaIsle_Coast_Text_PainterAfter, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_Nele::
	trainerbattle_single TRAINER_ISLE_NELE, CoraliaIsle_Coast_Text_NeleIntro, CoraliaIsle_Coast_Text_NeleDefeat
	msgbox CoraliaIsle_Coast_Text_NeleAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Coast_EventScript_Olaf::
	trainerbattle_single TRAINER_ISLE_OLAF, CoraliaIsle_Coast_Text_OlafIntro, CoraliaIsle_Coast_Text_OlafDefeat
	goto_if_set FLAG_RECEIVED_OLD_ROD, CoraliaIsle_Coast_EventScript_OlafAfter
	lock
	faceplayer
	msgbox CoraliaIsle_Coast_Text_OlafRod, MSGBOX_DEFAULT
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_OLD_ROD
CoraliaIsle_Coast_EventScript_OlafAfter::
	msgbox CoraliaIsle_Coast_Text_OlafAfter, MSGBOX_AUTOCLOSE
	release
	end

CoraliaIsle_Coast_EventScript_Kai::
	trainerbattle_single TRAINER_ISLE_KAI, CoraliaIsle_Coast_Text_KaiIntro, CoraliaIsle_Coast_Text_KaiDefeat
	msgbox CoraliaIsle_Coast_Text_KaiAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Coast_Movement_M0:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Coast_Movement_M1:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Coast_Movement_M2:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Coast_Movement_M3:
	walk_up
	step_end

CoraliaIsle_Coast_EventScript_SignDunes::
	msgbox CoraliaIsle_Coast_Text_SignDunes, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_SignLighthouse::
	msgbox CoraliaIsle_Coast_Text_SignLighthouse, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_Boat::
	lockall
	goto_if_set FLAG_KEEPER_PAGE_4, CoraliaIsle_Coast_EventScript_BoatEmpty
	msgbox CoraliaIsle_Coast_Text_Page4Here, MSGBOX_DEFAULT
	setflag FLAG_KEEPER_PAGE_4
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Coast_Text_Page4Found
	waitmessage
	waitfanfare
	msgbox CoraliaIsle_Coast_Text_Page4, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_EventScript_BoatEmpty::
	msgbox CoraliaIsle_Coast_Text_Boat, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Coast_Text_LinneaWaits:
	tm_de 158
	.string "{PLAYER}! There you are! Shield\n"
	.string "your eyes with your hand, or you'll\l"
	.string "see spots.\p"
	.string "I wanted to ask OLE, the keeper,\n"
	.string "what's going on. But he isn't here!$"

CoraliaIsle_Coast_Text_LinneaKeeper:
	tm_de 155
	.string "The door is locked, and his VOLBEAT\n"
	.string "is alone in there. OLE never goes\l"
	.string "anywhere without VOLBEAT. Never!\p"
	.string "And that person in white over there\n"
	.string "just keeps saying: “Everything is\l"
	.string "all right.” That's exactly what\l"
	.string "people say when nothing is all\l"
	.string "right!$"

CoraliaIsle_Coast_Text_LinneaBattle:
	tm_de 151
	.string "I've knocked seven times. I can't\n"
	.string "just stand around here and wait,\l"
	.string "I'll burst!\p"
	.string "So battle me, {PLAYER}! Right here,\n"
	.string "right now! After that, my head is\l"
	.string "clear again, and we'll find a way\l"
	.string "in.\p"
	.string "But first, your POKéMON get their\n"
	.string "strength back. I want you at your\l"
	.string "best!$"

CoraliaIsle_Coast_Text_LinneaBegins:
	tm_de 152
	.string "We've trained every single day\n"
	.string "since the LAB. Watch out!$"

CoraliaIsle_Coast_Text_LinneaDefeat:
	tm_de 153
	.string "Phew… Now I can think again!$"

CoraliaIsle_Coast_Text_LinneaThanks:
	tm_de 157
	.string "Did you see how my partner looked\n"
	.string "at you? It wants to become like\l"
	.string "yours!\p"
	.string "Here, this is for you. If a POKéMON\n"
	.string "wears it, it feels safe with you.$"

CoraliaIsle_Coast_Text_LinneaFlash:
	tm_de 154
	.string "Ouch, that was bright! And that was\n"
	.string "VOLBEAT, inside! It's calling for\l"
	.string "help!\p"
	.string "Wait… the lock! It has jumped open!$"

CoraliaIsle_Coast_Text_LinneaOpens:
	tm_de 156
	.string "OLE? VOLBEAT? We're coming in!$"

CoraliaIsle_Coast_Text_DoorClosed:
	tm_de 137
	.string "The door of the lighthouse is\n"
	.string "locked. Nobody answers.$"

CoraliaIsle_Coast_Text_DoorNote:
	tm_de 138
	.string "The door is locked. A note hangs on\n"
	.string "it:\p"
	.string "“I'm asleep! Whoever keeps the\n"
	.string "light at night has to sleep by day.\l"
	.string "Visitors are welcome once they have\l"
	.string "a BADGE. OLE”$"

CoraliaIsle_Coast_Text_DoorOpen:
	tm_de 139
	.string "The door is open. Warm light falls\n"
	.string "through the gap.$"

CoraliaIsle_Coast_Text_Licht:
	tm_de 150
	.string "Everything is all right. We're only\n"
	.string "doing a little maintenance.\p"
	.string "Isn't it wonderful how bright it\n"
	.string "is? No shadow, nowhere! Soon it\l"
	.string "will never get dark here again.\p"
	.string "…Did I say that out loud?$"

CoraliaIsle_Coast_Text_PainterBlind:
	tm_de 172
	.string "White. White. Everything is white!\n"
	.string "How am I supposed to paint that?\p"
	.string "I need a new pair of eyes. Or\n"
	.string "sunglasses.$"

CoraliaIsle_Coast_Text_PainterAfter:
	tm_de 171
	.string "Finally, a proper evening light\n"
	.string "again! Golden, not glaring.\p"
	.string "…It's the best picture I've ever\n"
	.string "painted.$"

CoraliaIsle_Coast_Text_AnchorSee:
	tm_de 134
	.string "A rusty anchor lies at the bottom\n"
	.string "of the tide pool. Thick seaweed is\l"
	.string "wrapped around it.\p"
	.string "The seaweed is moving, although the\n"
	.string "water is still.\p"
	.string "Pull out the anchor?$"

CoraliaIsle_Coast_Text_AnchorWakes:
	tm_de 135
	.string "The seaweed grabs the anchor and\n"
	.string "rises from the pool!$"

CoraliaIsle_Coast_Text_AnchorCalm:
	tm_de 132
	.string "DHELMISE: …Helm.\p"
	.string "The seaweed lets go, strand by\n"
	.string "strand. Something had been caught\l"
	.string "in it: an old captain's whistle\l"
	.string "with the letter H.\p"
	.string "DHELMISE takes the whistle, gives\n"
	.string "you the anchor and sinks back into\l"
	.string "the deep.$"

CoraliaIsle_Coast_Text_GotAnchor:
	tm_de 140
	.string "{PLAYER} received HEDDA's ANCHOR!$"

CoraliaIsle_Coast_Text_AnchorHolds:
	tm_de 133
	.string "The anchor crashes back into the\n"
	.string "pool. The seaweed closes over it\l"
	.string "again.\p"
	.string "But the water around your feet\n"
	.string "feels warm. It gives your team its\l"
	.string "strength back.$"

CoraliaIsle_Coast_Text_Page4Here:
	tm_de 169
	.string "Under the bench of the boat,\n"
	.string "somebody has nailed down a page!$"

CoraliaIsle_Coast_Text_Page4Found:
	tm_de 168
	.string "{PLAYER} found page 4 of an old LOG\n"
	.string "BOOK!$"

CoraliaIsle_Coast_Text_Page4:
	tm_de 167
	.string "“LOG BOOK, hundredth night. I've\n"
	.string "built a tower and set the splinter\l"
	.string "in glass. Now its light shines for\l"
	.string "everybody who is afraid at night.\p"
	.string "“People saw it and came. They bring\n"
	.string "children, seeds and SKITTY. I\l"
	.string "believe this is going to be a\l"
	.string "village.\p"
	.string "“Whoever looks after the light\n"
	.string "after me: never let it burn by day.\l"
	.string "Even a light has to dream.”$"

CoraliaIsle_Coast_Text_GullDefends:
	tm_de 142
	.string "{TM_NAME}WINGULL: Guuuull!\p"
	.string "It has built itself a nest out of\n"
	.string "driftwood, bottle tops and one red\l"
	.string "shovel. It isn't going to give it\l"
	.string "back without a fight!$"

CoraliaIsle_Coast_Text_GullLaughs:
	tm_de 143
	.string "{TM_NAME}WINGULL: Gull, gull, gull!\p"
	.string "It's laughing. It's definitely\n"
	.string "laughing.$"

CoraliaIsle_Coast_Text_GotShovel:
	tm_de 141
	.string "{PLAYER} got the little RED SHOVEL\n"
	.string "back!$"

CoraliaIsle_Coast_Text_ShovelBack:
	tm_de 173
	.string "Somebody on the beach in the WEST\n"
	.string "is waiting for it!$"

CoraliaIsle_Coast_Text_LetterHere:
	tm_de 148
	.string "A tower that never keeps still? Oh,\n"
	.string "that must be mine! A letter for me?$"

CoraliaIsle_Coast_Text_Letter:
	tm_de 147
	.string "“Dear painter! Your picture hangs\n"
	.string "in my cabin. When I can't see the\l"
	.string "light any more, I look at yours.\p"
	.string "“Lately, it flickers. Every night\n"
	.string "at three. Yes, the painted one!\l"
	.string "JONTE.”$"

CoraliaIsle_Coast_Text_LetterThanks:
	tm_de 149
	.string "A painted light that flickers? He's\n"
	.string "been at sea for too long.\p"
	.string "…Then again, I used blue paint with\n"
	.string "splinters of glass from the lamp in\l"
	.string "it. Hm.$"

CoraliaIsle_Coast_Text_Trace:
	tm_de 177
	.string "The METER beeps! The tiny STARYU is\n"
	.string "holding its arms protectively\l"
	.string "around something. Its core is\l"
	.string "flashing.\p"
	.string "A black crumb! As soon as the light\n"
	.string "of STARYU falls on it, it turns to\l"
	.string "dust.\p"
	.string "“Reading: light helps.”$"

CoraliaIsle_Coast_Text_NeleIntro:
	tm_de 161
	.string "My swim ring gives me super powers!$"

CoraliaIsle_Coast_Text_NeleDefeat:
	tm_de 160
	.string "It's losing air…$"

CoraliaIsle_Coast_Text_NeleAfter:
	tm_de 159
	.string "AZURILL and I float everywhere.\n"
	.string "Even in the bath tub!$"

CoraliaIsle_Coast_Text_OlafIntro:
	tm_de 164
	.string "Shhh! You're scaring the… Oh well,\n"
	.string "then we'll battle!$"

CoraliaIsle_Coast_Text_OlafDefeat:
	tm_de 163
	.string "And that was my best catch!$"

CoraliaIsle_Coast_Text_OlafRod:
	tm_de 165
	.string "You've got a calm hand! I still\n"
	.string "have my first ROD here. Take it, it\l"
	.string "needs somebody with patience.\p"
	.string "Just hold it into the water. What\n"
	.string "bites here in the sea is different\l"
	.string "from what bites in a lake.$"

CoraliaIsle_Coast_Text_OlafAfter:
	tm_de 162
	.string "There's a lake in the woods to the\n"
	.string "north, with quite different fish.\l"
	.string "Its waterfall is so loud that you\l"
	.string "can't hear your rod!$"

CoraliaIsle_Coast_Text_KaiIntro:
	tm_de 146
	.string "I've crossed every sea of ETERNIA!\n"
	.string "Show me what a landlubber can do!$"

CoraliaIsle_Coast_Text_KaiDefeat:
	tm_de 145
	.string "Man overboard!$"

CoraliaIsle_Coast_Text_KaiAfter:
	tm_de 144
	.string "In a storm, this light brought me\n"
	.string "home three times. I bring it\l"
	.string "flowers every year.$"

CoraliaIsle_Coast_Text_OldMan:
	tm_de 166
	.string "When I was young, I had a terrible\n"
	.string "dream here. A giant shadow didn't\l"
	.string "let me go…\p"
	.string "Then a king came over the sea on a\n"
	.string "white steed, and flowers bloomed\l"
	.string "all around him.\p"
	.string "It was CALYREX! He left me this\n"
	.string "blossom. It hasn't withered to this\l"
	.string "day.$"

CoraliaIsle_Coast_Text_Painter:
	tm_de 170
	.string "I paint the lighthouse every day.\n"
	.string "It never keeps still!\p"
	.string "…The clouds, I mean.$"

CoraliaIsle_Coast_Text_SignDunes:
	tm_de 174
	.string "LIGHTHOUSE WAY\p"
	.string "WEST: CORALIA ISLE\p"
	.string "EAST: LIGHTHOUSE$"

CoraliaIsle_Coast_Text_SignLighthouse:
	tm_de 175
	.string "CORALIA LIGHTHOUSE\p"
	.string "It shows every sailor the way home.$"

CoraliaIsle_Coast_Text_TidePool:
	tm_de 176
	.string "The tide has left a pool between\n"
	.string "the rocks. A tiny STARYU waves at\l"
	.string "you!$"

CoraliaIsle_Coast_Text_Boat:
	tm_de 136
	.string "“SEA FOAM II”\p"
	.string "Whatever happened to SEA FOAM I?$"
