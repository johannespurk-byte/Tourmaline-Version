Firnheim_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Firnheim_OnTransition
	.byte 0

Firnheim_OnTransition:
	setflag FLAG_VISITED_FIRNHEIM
	setflag FLAG_TEMP_HIDE_FROST_RIVALS
	end

@ LINNEA has seen the GYM battle through the window
Firnheim_EventScript_LinneaComes0::
	lockall
	call Firnheim_EventScript_LinneaAppears
	applymovement LOCALID_FIRNHEIM_LINNEA, Firnheim_Movement_M0
	applymovement LOCALID_PLAYER, Firnheim_Movement_M1
	waitmovement 0
	goto Firnheim_EventScript_LinneaScene
	end

Firnheim_EventScript_LinneaComes1::
	lockall
	call Firnheim_EventScript_LinneaAppears
	applymovement LOCALID_FIRNHEIM_LINNEA, Firnheim_Movement_M2
	applymovement LOCALID_PLAYER, Firnheim_Movement_M3
	waitmovement 0
	goto Firnheim_EventScript_LinneaScene
	end

Firnheim_EventScript_LinneaAppears::
	clearflag FLAG_TEMP_HIDE_FROST_RIVALS
	addobject LOCALID_FIRNHEIM_LINNEA
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	return

Firnheim_EventScript_LinneaScene::
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaHey, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaCold, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaBattle, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_ENC_LINNEA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA_2, Firnheim_Text_LinneaDefeat
	lockall
	setvar VAR_FROST_STORY, 8
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaAfter, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaCorvin, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_MOOMOO_MILK
	closemessage
	setspeaker SP_NAME_LINNEA
	msgbox Firnheim_Text_LinneaBye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FIRNHEIM_LINNEA, Firnheim_Movement_M4
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FIRNHEIM_LINNEA
	setflag FLAG_TEMP_HIDE_FROST_RIVALS
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Firnheim_EventScript_Linnea::
	end

Firnheim_EventScript_Elder::
	lock
	faceplayer
	goto_if_set FLAG_FROST_INTRO_TOWN, Firnheim_EventScript_ElderAfter
	msgbox Firnheim_Text_Elder, MSGBOX_DEFAULT
	giveitem ITEM_LAVA_COOKIE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_INTRO_TOWN
Firnheim_EventScript_ElderAfter::
	msgbox Firnheim_Text_ElderAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_ArenaGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Firnheim_EventScript_ArenaGuideAfter
	msgbox Firnheim_Text_ArenaGuide, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_ArenaGuideAfter::
	msgbox Firnheim_Text_ArenaGuideAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_Snowman::
	lockall
	goto_if_set FLAG_FROST_Q2_DONE, Firnheim_EventScript_SnowmanDone
	msgbox Firnheim_Text_Snowman, MSGBOX_DEFAULT
	releaseall
	end

Firnheim_EventScript_SnowmanDone::
	msgbox Firnheim_Text_SnowmanDone, MSGBOX_DEFAULT
	releaseall
	end

Firnheim_EventScript_Spring::
	lockall
	msgbox Firnheim_Text_Spring, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_EventScript_SpringNo
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Firnheim_Text_SpringRested, MSGBOX_DEFAULT
Firnheim_EventScript_SpringNo::
	releaseall
	end

Firnheim_EventScript_SnowBoy::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q2_DONE, Firnheim_EventScript_SnowBoyAfter
	goto_if_set FLAG_FROST_Q2_OPEN, Firnheim_EventScript_SnowBoyCheck
	msgbox Firnheim_Text_SnowBoy, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_EventScript_SnowBoyNo
	setflag FLAG_FROST_Q2_OPEN
	playse SE_SUCCESS
	msgbox Firnheim_Text_SnowBoyThanks, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_SnowBoyNo::
	msgbox Firnheim_Text_SnowBoyNo, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_SnowBoyCheck::
	setvar VAR_0x8009, 0
	call_if_unset FLAG_FROST_SNOWMAN_1, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_SNOWMAN_2, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_SNOWMAN_3, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Firnheim_EventScript_SnowBoyWaits
	msgbox Firnheim_Text_SnowBoyDone, MSGBOX_DEFAULT
	giveitem ITEM_ICE_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q2_DONE
Firnheim_EventScript_SnowBoyAfter::
	msgbox Firnheim_Text_SnowBoyAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_SnowBoyWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Firnheim_Text_SnowBoyWaits, MSGBOX_DEFAULT
	release
	end

Firnheim_EventScript_Walker::
	msgbox Firnheim_Text_Walker, MSGBOX_NPC
	end

Firnheim_EventScript_Skater::
	msgbox Firnheim_Text_Skater, MSGBOX_NPC
	end

Firnheim_EventScript_Bather::
	msgbox Firnheim_Text_Bather, MSGBOX_NPC
	end

Firnheim_EventScript_Shoveler::
	msgbox Firnheim_Text_Shoveler, MSGBOX_NPC
	end

Firnheim_EventScript_Snover::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNOVER, CRY_MODE_NORMAL
	msgbox Firnheim_Text_Snover, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Firnheim_EventScript_Snom::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNOM, CRY_MODE_NORMAL
	msgbox Firnheim_Text_Snom, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Firnheim_EventScript_SignTown::
	msgbox Firnheim_Text_SignTown, MSGBOX_SIGN
	end

Firnheim_EventScript_SignArena::
	msgbox Firnheim_Text_SignArena, MSGBOX_SIGN
	end

Firnheim_EventScript_SignBath::
	msgbox Firnheim_Text_SignBath, MSGBOX_SIGN
	end

Firnheim_EventScript_Snowman2::
	msgbox Firnheim_Text_Snowman2, MSGBOX_SIGN
	end

Firnheim_Movement_M0:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	step_end

Firnheim_Movement_M1:
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

Firnheim_Movement_M2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Firnheim_Movement_M3:
	walk_in_place_faster_down
	step_end

Firnheim_Movement_M4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Firnheim_Text_LinneaHey:
	tm_de 823
	.string "HEY! {PLAYER}! Up here! No, down\n"
	.string "here! I've been standing in front\l"
	.string "of the window the whole time!$"

Firnheim_Text_LinneaCold:
	tm_de 820
	.string "I saw every single second of your\n"
	.string "battle against EINAR. And my nose\l"
	.string "is frozen to the glass. Ow.\p"
	.string "The sailor told me where you are.\n"
	.string "Ice in summer, a raging totem, and\l"
	.string "you don't say a word to me?! We\l"
	.string "promised to do everything together!\p"
	.string "But first, your team needs a rest.$"

Firnheim_Text_LinneaBattle:
	tm_de 818
	.string "And now I need to get warm. You\n"
	.string "know how that works best, don't\l"
	.string "you?\p"
	.string "Show me what you've learned up\n"
	.string "here!$"

Firnheim_Text_LinneaDefeat:
	tm_de 822
	.string "Now I'm warm! Too warm!$"

Firnheim_Text_LinneaAfter:
	tm_de 817
	.string "You've become so strong… On the way\n"
	.string "up here, I thought: if I run fast\l"
	.string "enough, I'll catch up with you. But\l"
	.string "you're always already one mountain\l"
	.string "ahead.\p"
	.string "That's okay, you know. Somebody has\n"
	.string "to show me where it goes.$"

Firnheim_Text_LinneaCorvin:
	tm_de 821
	.string "CORVIN wanted to come, too. He got\n"
	.string "as far as the tunnel, then he said\l"
	.string "his notes would get wet. I think\l"
	.string "he's simply afraid of slipping.\p"
	.string "Oh, I almost forgot! I brought you\n"
	.string "something from home. It was hot\l"
	.string "this morning.$"

Firnheim_Text_LinneaBye:
	tm_de 819
	.string "The ice at the pier is almost gone,\n"
	.string "by the way! The sailor wants to\l"
	.string "talk to you about your journey.\p"
	.string "Last one down has to carry the sled\n"
	.string "up again! Ready, steady…$"

Firnheim_Text_Elder:
	tm_de 815
	.string "A guest! A real guest! The first\n"
	.string "one since the storm began!\p"
	.string "For a whole week, nobody has come\n"
	.string "in and nobody has gone out. We've\l"
	.string "been living on cookies. Here,\l"
	.string "please take some. PLEASE.$"

Firnheim_Text_ElderAfter:
	tm_de 816
	.string "FIRNHEIM is older than the\n"
	.string "lighthouse. Our grandparents built\l"
	.string "it around the warm spring, and\l"
	.string "nobody ever wanted to leave again.\p"
	.string "You'll see why, once you've been in\n"
	.string "the bathhouse.$"

Firnheim_Text_ArenaGuide:
	tm_de 812
	.string "The second GYM of the isle! EINAR\n"
	.string "wins with lightning. In the snow!\l"
	.string "Nobody expects that.\p"
	.string "GROUND POKéMON would be a good\n"
	.string "idea. Or a very thick pair of\l"
	.string "rubber boots.$"

Firnheim_Text_ArenaGuideAfter:
	tm_de 813
	.string "The AURORA BADGE! It glows in the\n"
	.string "dark. Practical if you have to go\l"
	.string "to the toilet at night!$"

Firnheim_Text_SnowBoy:
	tm_de 831
	.string "I built the biggest snowman in the\n"
	.string "world! But he can't see anything.\l"
	.string "And he can't smell anything. And\l"
	.string "he's cold!\p"
	.string "He needs a nose, two eyes and a\n"
	.string "scarf. Will you help me?$"

Firnheim_Text_SnowBoyThanks:
	tm_de 835
	.string "Hooray! The cook in the HUT has\n"
	.string "carrots. I lost the coal on the\l"
	.string "SLOPE. And in the bathhouse,\l"
	.string "somebody always forgets a scarf!$"

Firnheim_Text_SnowBoyNo:
	tm_de 834
	.string "Then he'll just stay blind. Poor\n"
	.string "ROLF.$"

Firnheim_Text_SnowBoyWaits:
	tm_de 836
	.string "Things that ROLF still needs:\n"
	.string "{STR_VAR_1}!\p"
	.string "Nose: HUT. Eyes: SLOPE. Scarf:\n"
	.string "bathhouse!$"

Firnheim_Text_SnowBoyDone:
	tm_de 833
	.string "A nose! Eyes! And what a scarf!\n"
	.string "Look, ROLF, this is {PLAYER}! He's\l"
	.string "smiling!\p"
	.string "I found this in the snow while\n"
	.string "building. It's far too cold for\l"
	.string "ROLF. Do you want it?$"

Firnheim_Text_SnowBoyAfter:
	tm_de 832
	.string "At night, ROLF watches over the\n"
	.string "village. This morning, he was\l"
	.string "standing a bit further to the left.\l"
	.string "Honest!$"

Firnheim_Text_Snowman:
	tm_de 837
	.string "A huge snowman without a face. It\n"
	.string "looks a little lonely.$"

Firnheim_Text_SnowmanDone:
	tm_de 839
	.string "ROLF, the biggest snowman in the\n"
	.string "world! He has a carrot, coal eyes\l"
	.string "and a red scarf. And he's smiling\l"
	.string "at you.$"

Firnheim_Text_Snowman2:
	tm_de 838
	.string "A small snowman with a saucepan on\n"
	.string "its head. “DO NOT EAT”, a sign\l"
	.string "says.$"

Firnheim_Text_Walker:
	tm_de 842
	.string "The northern lights are at their\n"
	.string "brightest right above our roofs.\l"
	.string "Children who are born under them\l"
	.string "never get cold feet, they say.$"

Firnheim_Text_Skater:
	tm_de 828
	.string "I can do a triple spin! Not on\n"
	.string "purpose, but I can do it!$"

Firnheim_Text_Bather:
	tm_de 814
	.string "First the hot water, then the cold\n"
	.string "snow, then the hot water again. I'm\l"
	.string "94. Any questions?$"

Firnheim_Text_Shoveler:
	tm_de 824
	.string "I clear the snow from the left to\n"
	.string "the right. Then it snows, and I\l"
	.string "clear it from the right to the\l"
	.string "left. It never gets boring!$"

Firnheim_Text_Snover:
	tm_de 830
	.string "SNOVER: Snooo…\p"
	.string "Children have hung paper stars on\n"
	.string "it. It's trying very hard not to\l"
	.string "move.$"

Firnheim_Text_Snom:
	tm_de 829
	.string "SNOM: …\p"
	.string "It's eating snow. Very, very\n"
	.string "slowly.$"

Firnheim_Text_SignTown:
	tm_de 827
	.string "FIRNHEIM, the village under the\n"
	.string "northern lights\p"
	.string "“Cold outside, warm inside.”$"

Firnheim_Text_SignArena:
	tm_de 825
	.string "FIRNHEIM GYM\p"
	.string "LEADER: EINAR\p"
	.string "“The lightning in the snow.”$"

Firnheim_Text_SignBath:
	tm_de 826
	.string "BATHHOUSE “ZUM WARMEN FUSS”\p"
	.string "Master of the bath: BERTHOLD$"

Firnheim_Text_Spring:
	tm_de 840
	.string "A spring of hot water steams in the\n"
	.string "middle of the snow. Do you want to\l"
	.string "hold your feet into it for a\l"
	.string "moment?$"

Firnheim_Text_SpringRested:
	tm_de 841
	.string "Aaah… Your whole team feels\n"
	.string "wonderful again!$"
