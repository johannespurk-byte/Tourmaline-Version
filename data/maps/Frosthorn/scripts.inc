Frosthorn_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Frosthorn_OnTransition
	.byte 0

Frosthorn_OnTransition:
	setflag FLAG_TEMP_HIDE_FROSLASS
	call_if_set FLAG_FROST_Q8_OPEN, Frosthorn_EventScript_ShowLady
	setflag FLAG_TEMP_HIDE_SPHEAL
	call_if_eq VAR_FROST_SPHEAL, 3, Frosthorn_EventScript_ShowSpheal
	end

@ adds one to what is still missing (for all quests up here)
Frosthorn_EventScript_OneMissing::
	addvar VAR_0x8009, 1
	return

Frosthorn_EventScript_ShowLady::
	goto_if_set FLAG_FROST_GIFT_6, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_FROSLASS
	return

@ quest 8: the white lady
Frosthorn_EventScript_Lady::
	lockall
	msgbox Frosthorn_Text_Lady, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_FROSLASS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_FROSTHORN_LADY, Frosthorn_Movement_M0
	waitmovement 0
	msgbox Frosthorn_Text_LadyTurns, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_FROSLASS, 23, ITEM_SPELL_TAG
	dowildbattle
	setflag FLAG_FROST_GIFT_6
	setflag FLAG_TEMP_HIDE_FROSLASS
	removeobject LOCALID_FROSTHORN_LADY
	msgbox Frosthorn_Text_LadyGone, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_EventScript_Spheal::
	lock
	faceplayer
	playmoncry SPECIES_SPHEAL_ETERNIA, CRY_MODE_NORMAL
	msgbox Frosthorn_Text_Spheal, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BIKE_HOP
	applymovement LOCALID_FROSTHORN_SPHEAL, Frosthorn_Movement_M1
	waitmovement 0
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Text_SphealCaught
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	removeobject LOCALID_FROSTHORN_SPHEAL
	setvar VAR_FROST_SPHEAL, 4
	setflag FLAG_TEMP_HIDE_SPHEAL
	release
	end

Frosthorn_EventScript_ShowSpheal::
	clearflag FLAG_TEMP_HIDE_SPHEAL
	return

Frosthorn_EventScript_Runner::
	lock
	faceplayer
	goto_if_set FLAG_FROST_SOUP_1, Frosthorn_EventScript_RunnerAfter
	msgbox Frosthorn_Text_Runner, MSGBOX_DEFAULT
	goto_if_unset FLAG_FROST_Q5_OPEN, Frosthorn_EventScript_RunnerEnd
	playse SE_RG_BAG_POCKET
	msgbox Frosthorn_Text_RunnerSoup, MSGBOX_DEFAULT
	setflag FLAG_FROST_SOUP_1
Frosthorn_EventScript_RunnerAfter::
	msgbox Frosthorn_Text_RunnerAfter, MSGBOX_DEFAULT
Frosthorn_EventScript_RunnerEnd::
	release
	end

Frosthorn_EventScript_Bell1::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Text_Bell1
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_FROST_BELL_1
	removeobject LOCALID_FROSTHORN_BELL
	releaseall
	end

Frosthorn_EventScript_Coal::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Text_Coal
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_FROST_SNOWMAN_2
	removeobject LOCALID_FROSTHORN_COAL
	releaseall
	end

Frosthorn_EventScript_Anton::
	trainerbattle_single TRAINER_ISLE_ANTON, Frosthorn_Text_AntonIntro, Frosthorn_Text_AntonDefeat
	msgbox Frosthorn_Text_AntonAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_EventScript_Berta::
	trainerbattle_single TRAINER_ISLE_BERTA, Frosthorn_Text_BertaIntro, Frosthorn_Text_BertaDefeat
	msgbox Frosthorn_Text_BertaAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_EventScript_Gernot::
	trainerbattle_single TRAINER_ISLE_GERNOT, Frosthorn_Text_GernotIntro, Frosthorn_Text_GernotDefeat
	msgbox Frosthorn_Text_GernotAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_EventScript_Milo::
	trainerbattle_single TRAINER_ISLE_MILO, Frosthorn_Text_MiloIntro, Frosthorn_Text_MiloDefeat
	msgbox Frosthorn_Text_MiloAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_EventScript_Jette::
	trainerbattle_single TRAINER_ISLE_JETTE, Frosthorn_Text_JetteIntro, Frosthorn_Text_JetteDefeat
	msgbox Frosthorn_Text_JetteAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_EventScript_Swinub::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SWINUB, CRY_MODE_NORMAL
	msgbox Frosthorn_Text_Swinub, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_EventScript_Stantler::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_STANTLER, CRY_MODE_NORMAL
	msgbox Frosthorn_Text_Stantler, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_EventScript_SignFoot::
	msgbox Frosthorn_Text_SignFoot, MSGBOX_SIGN
	end

Frosthorn_EventScript_SignHut::
	msgbox Frosthorn_Text_SignHut, MSGBOX_SIGN
	end

Frosthorn_EventScript_Logs::
	msgbox Frosthorn_Text_Logs, MSGBOX_SIGN
	end

Frosthorn_EventScript_Sled::
	msgbox Frosthorn_Text_Sled, MSGBOX_SIGN
	end

Frosthorn_Movement_M0:
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	step_end

Frosthorn_Movement_M1:
	jump_in_place_down
	jump_in_place_down
	step_end

Frosthorn_Text_Lady:
	tm_de 997
	.string "A figure in white stands between\n"
	.string "the trees. The snow around it makes\l"
	.string "no sound.\p"
	.string "It is humming a song.$"

Frosthorn_Text_LadyTurns:
	tm_de 999
	.string "It turns around. It isn't a lady.\n"
	.string "It's a FROSLASS, and it doesn't\l"
	.string "like being disturbed while singing!$"

Frosthorn_Text_LadyGone:
	tm_de 998
	.string "Only a few snow crystals are left\n"
	.string "in the air, and the last note of\l"
	.string "the song.\p"
	.string "The people of FIRNHEIM should hear\n"
	.string "about this!$"

Frosthorn_Text_Spheal:
	tm_de 1010
	.string "SPHEAL: Spheal, spheal!\p"
	.string "There it is, the runaway! It claps\n"
	.string "its flippers and looks at you\l"
	.string "expectantly.$"

Frosthorn_Text_SphealCaught:
	tm_de 1011
	.string "SPHEAL rolls right into your arms!\n"
	.string "Time to bring it home to FIRNHEIM.$"

Frosthorn_Text_Runner:
	tm_de 1004
	.string "B-b-brr! I run up the FROSTHORN\n"
	.string "every day. But t-t-today I can't\l"
	.string "feel my toes any more!$"

Frosthorn_Text_RunnerSoup:
	tm_de 1006
	.string "Soup? From the HUT? You're an\n"
	.string "angel!\p"
	.string "Sluuurp… Ahh! It goes right down\n"
	.string "into my toes!$"

Frosthorn_Text_RunnerAfter:
	tm_de 1005
	.string "Ten, nine, eight… all my toes are\n"
	.string "back! Off I go!$"

Frosthorn_Text_Bell1:
	tm_de 986
	.string "A little sleigh bell! It rings as\n"
	.string "clear as ice.\p"
	.string "It was hanging on a branch.$"

Frosthorn_Text_Coal:
	tm_de 990
	.string "Two round lumps of coal! They look\n"
	.string "just like a pair of eyes.$"

Frosthorn_Text_Swinub:
	tm_de 1013
	.string "SWINUB: Swiii!\p"
	.string "It sniffs at your pockets and\n"
	.string "sneezes.$"

Frosthorn_Text_Stantler:
	tm_de 1012
	.string "STANTLER: Rrruh!\p"
	.string "The longer you look at its antlers,\n"
	.string "the more the trees begin to dance…$"

Frosthorn_Text_SignFoot:
	tm_de 1007
	.string "FROSTHORN, 1204 metres\p"
	.string "NORTH: MOUNTAIN HUT, SNOWFIELD\p"
	.string "SOUTH: TUNNEL TO THE INLAND PATH$"

Frosthorn_Text_SignHut:
	tm_de 1008
	.string "MOUNTAIN HUT\p"
	.string "Hot soup, warm stove, mountain\n"
	.string "rescue. Come in!$"

Frosthorn_Text_Logs:
	tm_de 1000
	.string "Firewood for a whole winter.\n"
	.string "Somebody has carved a face into\l"
	.string "every log.$"

Frosthorn_Text_Sled:
	tm_de 1009
	.string "A rescue sled. “DO NOT RACE!”, it\n"
	.string "says. Somebody has crossed out the\l"
	.string "NOT.$"

Frosthorn_Text_AntonIntro:
	tm_de 985
	.string "Ho! Nobody climbs the FROSTHORN\n"
	.string "without warming up first!$"

Frosthorn_Text_AntonDefeat:
	tm_de 984
	.string "Now I'm warm. Very warm!$"

Frosthorn_Text_AntonAfter:
	tm_de 983
	.string "There's a HUT halfway up. EIRA\n"
	.string "makes sure that nobody has to sleep\l"
	.string "outside in this weather.$"

Frosthorn_Text_BertaIntro:
	tm_de 989
	.string "My thermos is empty, my hands are\n"
	.string "cold. What helps against that? A\l"
	.string "battle!$"

Frosthorn_Text_BertaDefeat:
	tm_de 988
	.string "And now my feet are cold, too!$"

Frosthorn_Text_BertaAfter:
	tm_de 987
	.string "You're going to the HUT? The soup\n"
	.string "there is famous. I've had three\l"
	.string "bowls, and that was only breakfast.$"

Frosthorn_Text_GernotIntro:
	tm_de 993
	.string "I've pitched my tent here. It flew\n"
	.string "away. So now I've got time for you!$"

Frosthorn_Text_GernotDefeat:
	tm_de 992
	.string "Blown away, just like my tent…$"

Frosthorn_Text_GernotAfter:
	tm_de 991
	.string "If you see a green tent flying\n"
	.string "past: it's mine!$"

Frosthorn_Text_MiloIntro:
	tm_de 1003
	.string "The stairs here have 88 steps. I\n"
	.string "counted them twice, because I lost\l"
	.string "count at 61!$"

Frosthorn_Text_MiloDefeat:
	tm_de 1002
	.string "I've lost count again!$"

Frosthorn_Text_MiloAfter:
	tm_de 1001
	.string "Up there it's snowing. Down there\n"
	.string "it isn't. I'm standing exactly in\l"
	.string "between, with one foot in the\l"
	.string "winter!$"

Frosthorn_Text_JetteIntro:
	tm_de 996
	.string "Snowball fight! Oh, you have\n"
	.string "POKéMON? Even better!$"

Frosthorn_Text_JetteDefeat:
	tm_de 995
	.string "Direct hit!$"

Frosthorn_Text_JetteAfter:
	tm_de 994
	.string "The snow starts right behind me.\n"
	.string "ICE POKéMON live up there. Bring\l"
	.string "something fiery!$"
