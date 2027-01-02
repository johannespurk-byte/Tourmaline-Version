CoraliaIsle_Lighthouse_Hall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Hall_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Hall_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Hall_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Hall_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_OLE
	call_if_lt VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Hall_EventScript_LinneaIsHere
	call_if_ge VAR_CORALIA_TOWER, 11, CoraliaIsle_Lighthouse_Hall_EventScript_OleIsHere
	end

CoraliaIsle_Lighthouse_Hall_EventScript_LinneaIsHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

CoraliaIsle_Lighthouse_Hall_EventScript_OleIsHere::
	clearflag FLAG_TEMP_HIDE_OLE
	return

CoraliaIsle_Lighthouse_Hall_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 10, CoraliaIsle_Lighthouse_Hall_EventScript_CloseCellar
	end

CoraliaIsle_Lighthouse_Hall_EventScript_CloseCellar::
	setmetatile 4, 2, 0x200, TRUE
	setmetatile 4, 3, 0x202, TRUE
	return

CoraliaIsle_Lighthouse_Hall_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 3, CoraliaIsle_Lighthouse_Hall_EventScript_NobodyHere
	.2byte 0

CoraliaIsle_Lighthouse_Hall_EventScript_NobodyHere::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M0
	waitmovement 0
	applymovement LOCALID_LIGHT_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M1
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_EmptyChair, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	applymovement LOCALID_LIGHT_VOLBEAT, CoraliaIsle_Lighthouse_Hall_Movement_M3
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M4
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Hall_Text_VolbeatWorried, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	delay 20
	playse SE_M_VITAL_THROW2
	delay 14
	playse SE_M_VITAL_THROW2
	delay 14
	playse SE_M_VITAL_THROW2
	delay 14
	applymovement LOCALID_LIGHT_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M5
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M6
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Knocking, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_CellarLocked, MSGBOX_DEFAULT
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LinneaPlan, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LinneaStays, MSGBOX_DEFAULT
	call CoraliaIsle_Lighthouse_EventScript_Bell
	closemessage
	setvar VAR_CORALIA_TOWER, 4
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Linnea::
	lock
	faceplayer
	call CoraliaIsle_Lighthouse_EventScript_Bell
	call_if_eq VAR_CORALIA_TOWER, 4, CoraliaIsle_Lighthouse_Hall_EventScript_Hint4
	call_if_eq VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Hall_EventScript_Hint5
	call_if_eq VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Hall_EventScript_Hint6
	call_if_eq VAR_CORALIA_TOWER, 7, CoraliaIsle_Lighthouse_Hall_EventScript_Hint7
	call_if_eq VAR_CORALIA_TOWER, 8, CoraliaIsle_Lighthouse_Hall_EventScript_Hint8
	closemessage
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M8
	waitmovement 0
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Hint4::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Hint4, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_Hint5::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Hint5, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_Hint6::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Hint6, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_Hint7::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Hint7, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_Hint8::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Hint8, MSGBOX_DEFAULT
	return

@ On the ground floor, VOLBEAT looks after everybody
CoraliaIsle_Lighthouse_Hall_EventScript_Volbeat::
	lock
	faceplayer
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Lighthouse_Hall_Text_VolbeatTea, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Rested, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Stove::
	lockall
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Stove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Hall_EventScript_NoTea
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Rested, MSGBOX_DEFAULT
CoraliaIsle_Lighthouse_Hall_EventScript_NoTea::
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Ole::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_OLE_LENS, CoraliaIsle_Lighthouse_Hall_EventScript_OleGives
	goto_if_ge VAR_CORALIA_TOWER, 14, CoraliaIsle_Lighthouse_Hall_EventScript_OleTea
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleGoToLab, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_OleTea::
	call_if_eq VAR_CORALIA_BOAT, 1, CoraliaIsle_Lighthouse_Hall_EventScript_OleAnchor
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleTea, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	call CoraliaIsle_Lighthouse_Hall_EventScript_OlePages
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_OleAnchor::
	goto_if_set FLAG_BOAT_ANCHOR, CoraliaIsle_Lighthouse_Hall_EventScript_OleAnchorFound
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleAnchor, MSGBOX_DEFAULT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleAnchorWalks, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_OleAnchorFound::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleAnchorFound, MSGBOX_DEFAULT
	return

@ the pages of the first keeper (see stories.py)
CoraliaIsle_Lighthouse_Hall_EventScript_OlePages::
	goto_if_set FLAG_RECEIVED_KEEPER_GIFT, Common_EventScript_NopReturn
	setvar VAR_0x8004, 0
	call_if_set FLAG_KEEPER_PAGE_1, CoraliaIsle_Lighthouse_Hall_EventScript_CountPage
	call_if_set FLAG_KEEPER_PAGE_2, CoraliaIsle_Lighthouse_Hall_EventScript_CountPage
	call_if_set FLAG_KEEPER_PAGE_3, CoraliaIsle_Lighthouse_Hall_EventScript_CountPage
	call_if_set FLAG_KEEPER_PAGE_4, CoraliaIsle_Lighthouse_Hall_EventScript_CountPage
	goto_if_eq VAR_0x8004, 0, CoraliaIsle_Lighthouse_Hall_EventScript_OleSearches
	goto_if_eq VAR_0x8004, 4, CoraliaIsle_Lighthouse_Hall_EventScript_OleHasAll
	buffernumberstring STR_VAR_1, VAR_0x8004
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleSomePages, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_OleSearches::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleNoPages, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_CountPage::
	addvar VAR_0x8004, 1
	return

CoraliaIsle_Lighthouse_Hall_EventScript_OleHasAll::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleAllPages, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_KEEPER_GIFT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OlePagesDone, MSGBOX_DEFAULT
	return


CoraliaIsle_Lighthouse_Hall_EventScript_OleGives::
	call CoraliaIsle_Lighthouse_Cellar_EventScript_OleLens
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 10, CoraliaIsle_Lighthouse_Hall_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Hall_Text_CellarClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_CellarOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Manual::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Manual, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Table::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Table, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Barrels::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Barrels, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Ship::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Ship, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_Movement_M0:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M1:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M2:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M3:
	jump_in_place_down
	jump_in_place_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M4:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M5:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M6:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M7:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M8:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Hall_Text_OleNoPages:
	tm_de 382
	.string "By the way, the first pages of my\n"
	.string "log book are missing. HEDDA wrote\l"
	.string "them, the very first keeper. She\l"
	.string "hid them all over the isle, four of\l"
	.string "them.\p"
	.string "One where the sea brings its wood,\n"
	.string "one where a tree once stood, one\l"
	.string "where it's deep and wet, and one in\l"
	.string "a boat that never sails. If you\l"
	.string "find them, I'd love to read them!$"

CoraliaIsle_Lighthouse_Hall_Text_OleSomePages:
	tm_de 384
	.string "Is that HEDDA's handwriting?!\n"
	.string "You've already found {STR_VAR_1} of\l"
	.string "the four pages!\p"
	.string "Bring me all of them, then we'll\n"
	.string "read them together with a cup of\l"
	.string "tea.$"

CoraliaIsle_Lighthouse_Hall_Text_OleAllPages:
	tm_de 377
	.string "All four! Let's see… A light that\n"
	.string "broke in two. Eighteen colours. And\l"
	.string "a shadow that was looking for it…\p"
	.string "So that's what has been sitting in\n"
	.string "my lamp all these years: a splinter\l"
	.string "of the TOURMALINE! And I dusted it\l"
	.string "off with a feather duster!\p"
	.string "{PLAYER}, HEDDA would have liked\n"
	.string "you. This belonged to her. It hung\l"
	.string "on her boat.$"

CoraliaIsle_Lighthouse_Hall_Text_OlePagesDone:
	tm_de 383
	.string "“Even a light has to dream.” I'm\n"
	.string "going to write that above the door!$"

CoraliaIsle_Lighthouse_Hall_Text_OleAnchor:
	tm_de 378
	.string "An anchor for your boat? There is\n"
	.string "one! It belonged to HEDDA, the\l"
	.string "first keeper. When SEA FOAM I went\l"
	.string "down, only the anchor was washed\l"
	.string "ashore.\p"
	.string "It lies in the TIDE POOL on the\n"
	.string "LIGHTHOUSE WAY, south of here.$"

CoraliaIsle_Lighthouse_Hall_Text_OleAnchorWalks:
	tm_de 380
	.string "Nobody has ever been able to lift\n"
	.string "it, though. And some nights, it\l"
	.string "lies in a different place than the\l"
	.string "evening before…\p"
	.string "HEDDA used to say: “An anchor only\n"
	.string "lets go if you're stronger than its\l"
	.string "memories.”$"

CoraliaIsle_Lighthouse_Hall_Text_OleAnchorFound:
	tm_de 379
	.string "You've got HEDDA's anchor?! Then it\n"
	.string "may finally go to sea again. She'd\l"
	.string "have liked you, {PLAYER}!$"

CoraliaIsle_Lighthouse_Hall_Text_EmptyChair:
	tm_de 367
	.string "Nobody here… His chair is empty.\n"
	.string "But look, the tea is still warm! He\l"
	.string "can't be far away.$"

CoraliaIsle_Lighthouse_Hall_Text_VolbeatWorried:
	tm_de 391
	.string "VOLBEAT: Volbee! Volbee!\p"
	.string "It flies from one staircase to the\n"
	.string "other and doesn't know where to go\l"
	.string "first.$"

CoraliaIsle_Lighthouse_Hall_Text_Knocking:
	tm_de 373
	.string "Knock. Knock. Knock.\p"
	.string "Somebody is knocking from below!$"

CoraliaIsle_Lighthouse_Hall_Text_CellarLocked:
	tm_de 365
	.string "OLE?! He's locked in the cellar!\n"
	.string "And this gate has a brand new lock\l"
	.string "on it…$"

CoraliaIsle_Lighthouse_Hall_Text_LinneaPlan:
	tm_de 374
	.string "Whoever did this is still up there\n"
	.string "with the lamp. And they have the\l"
	.string "key!\p"
	.string "Up to the roof, there are six\n"
	.string "floors. OLE always says: “My tower\l"
	.string "only lets those pass who use their\l"
	.string "heads.”$"

CoraliaIsle_Lighthouse_Hall_Text_LinneaStays:
	tm_de 375
	.string "I'll stay here and keep talking to\n"
	.string "OLE, so that he isn't afraid down\l"
	.string "there.\p"
	.string "If your POKéMON get tired, come\n"
	.string "back: VOLBEAT makes the best tea on\l"
	.string "the isle. And if you're stuck, ask\l"
	.string "me!$"

CoraliaIsle_Lighthouse_Hall_Text_Hint4:
	tm_de 368
	.string "OLE shouts through the floor:\n"
	.string "“First the water, then the fire,\l"
	.string "then the power!”\p"
	.string "I think he means the machines on\n"
	.string "the 1st floor.$"

CoraliaIsle_Lighthouse_Hall_Text_Hint5:
	tm_de 369
	.string "On the 2nd floor, oil has been\n"
	.string "spilled? Then slide from barrel to\l"
	.string "barrel. If you're lost, go back to\l"
	.string "the stairs and start again.\p"
	.string "And on the 3rd floor, OLE writes\n"
	.string "down in his log book how he hoists\l"
	.string "the flags.$"

CoraliaIsle_Lighthouse_Hall_Text_Hint6:
	tm_de 370
	.string "The mirrors on the 4th floor? OLE\n"
	.string "once showed me: follow the beam\l"
	.string "with your finger, then turn the\l"
	.string "mirror where it goes astray.\p"
	.string "The shutter only opens if light\n"
	.string "falls on it.$"

CoraliaIsle_Lighthouse_Hall_Text_Hint7:
	tm_de 371
	.string "On the 5th floor, OLE talks to the\n"
	.string "ships! The lamps light up one after\l"
	.string "the other, and you answer in the\l"
	.string "same order.\p"
	.string "I always say the colours out loud.\n"
	.string "That helps!$"

CoraliaIsle_Lighthouse_Hall_Text_Hint8:
	tm_de 372
	.string "Only the roof is left! Have some\n"
	.string "tea first, and then show them!\p"
	.string "I'll come up as soon as I can.$"

CoraliaIsle_Lighthouse_Hall_Text_VolbeatTea:
	tm_de 390
	.string "VOLBEAT: Volbee!\p"
	.string "It carries the tea pot over with\n"
	.string "both arms and fills a cup for\l"
	.string "everybody.$"

CoraliaIsle_Lighthouse_Hall_Text_Rested:
	tm_de 386
	.string "You and your POKéMON feel wonderful\n"
	.string "again!$"

CoraliaIsle_Lighthouse_Hall_Text_CellarClosed:
	tm_de 364
	.string "A gate with a brand new lock. A\n"
	.string "white sun is stamped on it.\p"
	.string "Knock. Knock. Somebody is down\n"
	.string "there!$"

CoraliaIsle_Lighthouse_Hall_Text_CellarOpen:
	tm_de 366
	.string "The gate to the cellar is open.$"

CoraliaIsle_Lighthouse_Hall_Text_OleGoToLab:
	tm_de 381
	.string "Now off to PROF. CEDAR, quickly!\n"
	.string "Those people in white asked about\l"
	.string "the old sea chart, and it's hanging\l"
	.string "in the LAB!$"

CoraliaIsle_Lighthouse_Hall_Text_OleTea:
	tm_de 385
	.string "Come in, come in! For you, there's\n"
	.string "always a cup of tea here. Drink it\l"
	.string "while it's hot!\p"
	.string "Your POKéMON get some, too.$"

CoraliaIsle_Lighthouse_Hall_Text_Manual:
	tm_de 376
	.string "“MY TOWER”\p"
	.string "“CELLAR: potatoes. GROUND FLOOR:\n"
	.string "tea. 1: machines. 2: oil. 3: me. 4:\l"
	.string "mirrors. 5: signals. 6: the roof.”\p"
	.string "“Whoever wants to go up uses their\n"
	.string "head. Whoever wants to go down uses\l"
	.string "the handrail!”$"

CoraliaIsle_Lighthouse_Hall_Text_Stove:
	tm_de 388
	.string "A tea pot is steaming on the stove.\n"
	.string "It smells of honey.\p"
	.string "Have a cup with your POKéMON?$"

CoraliaIsle_Lighthouse_Hall_Text_Table:
	tm_de 389
	.string "A half-written letter: “Dear\n"
	.string "granddaughter, two very polite\l"
	.string "people in white have just knocked\l"
	.string "at the door…”\p"
	.string "It breaks off in the middle of the\n"
	.string "page.$"

CoraliaIsle_Lighthouse_Hall_Text_Barrels:
	tm_de 363
	.string "Barrels full of lamp oil. They\n"
	.string "haven't been needed since there's\l"
	.string "been electricity.$"

CoraliaIsle_Lighthouse_Hall_Text_Ship:
	tm_de 387
	.string "A model of the SEA FOAM I. There's\n"
	.string "a little sign on it:\p"
	.string "“She found her way home.”$"
