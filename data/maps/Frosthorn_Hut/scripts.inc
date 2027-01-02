Frosthorn_Hut_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Frosthorn_Hut_OnTransition
	.byte 0

@ EIRA waits here until the machine is off; after the trial she lives in the village
Frosthorn_Hut_OnTransition:
	setrespawn HEAL_LOCATION_FROST_HUT
	call_if_ge VAR_FROST_STORY, 3, Frosthorn_Hut_EventScript_EiraAway
	end

Frosthorn_Hut_EventScript_EiraAway::
	setflag FLAG_TEMP_HIDE_EIRA
	return

Frosthorn_Hut_EventScript_Eira::
	lock
	faceplayer
	goto_if_ge VAR_FROST_STORY, 2, Frosthorn_Hut_EventScript_EiraWaits
	goto_if_set FLAG_FROST_MET_EIRA, Frosthorn_Hut_EventScript_EiraAsks
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraHello, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraTotem, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraWhy, MSGBOX_DEFAULT
	setflag FLAG_FROST_MET_EIRA
Frosthorn_Hut_EventScript_EiraAsks::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_Hut_EventScript_EiraNo
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraBegin, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_EIRA, Frosthorn_Hut_Text_EiraDefeat
	lock
	setvar VAR_FROST_STORY, 2
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraPassed, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_JOST
	msgbox Frosthorn_Hut_Text_JostLight, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraSummit, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_EiraNo::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraNo, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_EiraWaits::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Hut_Text_EiraWaits, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Frosthorn_Hut_EventScript_Jost::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q4_DONE, Frosthorn_Hut_EventScript_JostAfter
	goto_if_set FLAG_FROST_Q4_OPEN, Frosthorn_Hut_EventScript_JostCheck
	msgbox Frosthorn_Hut_Text_Jost, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_Hut_EventScript_JostNo
	setflag FLAG_FROST_Q4_OPEN
	playse SE_SUCCESS
	msgbox Frosthorn_Hut_Text_JostThanks, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_JostNo::
	msgbox Frosthorn_Hut_Text_JostNo, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_JostCheck::
	setvar VAR_0x8009, 0
	call_if_unset FLAG_FROST_POLE_1, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_POLE_2, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_POLE_3, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Frosthorn_Hut_EventScript_JostWaits
	msgbox Frosthorn_Hut_Text_JostDone, MSGBOX_DEFAULT
	giveitem ITEM_FOCUS_BAND, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q4_DONE
Frosthorn_Hut_EventScript_JostAfter::
	msgbox Frosthorn_Hut_Text_JostAfter, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_JostWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Frosthorn_Hut_Text_JostWaits, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_Soup::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q5_DONE, Frosthorn_Hut_EventScript_SoupAfter
	goto_if_set FLAG_FROST_Q5_OPEN, Frosthorn_Hut_EventScript_SoupCheck
	msgbox Frosthorn_Hut_Text_Soup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_Hut_EventScript_SoupNo
	setflag FLAG_FROST_Q5_OPEN
	playse SE_SUCCESS
	msgbox Frosthorn_Hut_Text_SoupThanks, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_SoupNo::
	msgbox Frosthorn_Hut_Text_SoupNo, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_SoupCheck::
	setvar VAR_0x8009, 0
	call_if_unset FLAG_FROST_SOUP_1, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_SOUP_2, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_SOUP_3, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Frosthorn_Hut_EventScript_SoupWaits
	msgbox Frosthorn_Hut_Text_SoupDone, MSGBOX_DEFAULT
	giveitem ITEM_DAMP_ROCK, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q5_DONE
Frosthorn_Hut_EventScript_SoupAfter::
	msgbox Frosthorn_Hut_Text_SoupAfter, MSGBOX_DEFAULT
	release
	end

Frosthorn_Hut_EventScript_SoupWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Frosthorn_Hut_Text_SoupWaits, MSGBOX_DEFAULT
	release
	end

@ the cook also has the nose of the snowman (quest 2)
Frosthorn_Hut_EventScript_Cook::
	goto_if_unset FLAG_FROST_Q2_OPEN, Frosthorn_Hut_EventScript_Soup
	goto_if_set FLAG_FROST_SNOWMAN_1, Frosthorn_Hut_EventScript_Soup
	lock
	faceplayer
	msgbox Frosthorn_Hut_Text_Carrot, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Hut_Text_GotCarrot
	waitmessage
	waitfanfare
	waitbuttonpress
	setflag FLAG_FROST_SNOWMAN_1
	release
	end

Frosthorn_Hut_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox Frosthorn_Hut_Text_Machop, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_Hut_EventScript_Fire::
	msgbox Frosthorn_Hut_Text_Fire, MSGBOX_SIGN
	end

Frosthorn_Hut_EventScript_Table::
	msgbox Frosthorn_Hut_Text_Table, MSGBOX_SIGN
	end

Frosthorn_Hut_Text_EiraHello:
	tm_de 847
	.string "Quick, close the door! …Oh, you're\n"
	.string "so small, and you've come all the\l"
	.string "way up here? Respect.\p"
	.string "I'm EIRA. JOST has told me about\n"
	.string "you and the lighthouse.$"

Frosthorn_Hut_Text_EiraTotem:
	tm_de 851
	.string "You've already passed SILVAN's\n"
	.string "trial in the BLOSSOM WOODS, haven't\l"
	.string "you? He and I, we do the same work.\l"
	.string "He keeps the totem of the GRASS,\l"
	.string "and I keep the totem of the ICE.\p"
	.string "SILVAN always says there's only one\n"
	.string "totem on the isle. He's still\l"
	.string "offended that mine is bigger.$"

Frosthorn_Hut_Text_EiraWhy:
	tm_de 853
	.string "My totem is GLALIE. It lives in the\n"
	.string "ICE HALL below the summit, and\l"
	.string "normally it's as calm as a glacier.\l"
	.string "But for a week now, it has been\l"
	.string "raging. Storm, drift ice, and the\l"
	.string "way to FIRNHEIM is blocked!\p"
	.string "Something up there is hurting it. I\n"
	.string "want to take a look, but not with\l"
	.string "somebody who falls over in the\l"
	.string "first gust of wind.$"

Frosthorn_Hut_Text_EiraAsk:
	tm_de 844
	.string "So show me how you stand in the\n"
	.string "storm! A battle against my ICE\l"
	.string "POKéMON. Are you ready?$"

Frosthorn_Hut_Text_EiraNo:
	tm_de 848
	.string "Warm up first. The soup is good.\n"
	.string "The fire is, too.$"

Frosthorn_Hut_Text_EiraBegin:
	tm_de 845
	.string "Then hold on to your hat!$"

Frosthorn_Hut_Text_EiraDefeat:
	tm_de 846
	.string "You didn't even sway!$"

Frosthorn_Hut_Text_EiraPassed:
	tm_de 849
	.string "That's settled, then. You don't\n"
	.string "fall over. Not even when I push.\p"
	.string "Come here, by the fire, all of you.$"

Frosthorn_Hut_Text_JostLight:
	tm_de 859
	.string "EIRA, one more thing. I've seen\n"
	.string "lights on the summit. Not northern\l"
	.string "lights. Lamps! And people in white\l"
	.string "coats.$"

Frosthorn_Hut_Text_EiraSummit:
	tm_de 850
	.string "White coats? Then you know them\n"
	.string "better than I do, {PLAYER}.\p"
	.string "Go up to the summit, across the\n"
	.string "SNOWFIELD and up the stairs in the\l"
	.string "north. I'll gather my gear and\l"
	.string "follow you!$"

Frosthorn_Hut_Text_EiraWaits:
	tm_de 852
	.string "Across the SNOWFIELD and up the\n"
	.string "stairs in the north, that's how you\l"
	.string "get to the summit.\p"
	.string "I'm still looking for my second\n"
	.string "glove. Warm up in the meantime!$"

Frosthorn_Hut_Text_Jost:
	tm_de 856
	.string "I've got a problem. Whoever gets\n"
	.string "caught in a storm up here follows\l"
	.string "the little flags. But the storm has\l"
	.string "torn them to shreds!\p"
	.string "Three poles need new ones: two on\n"
	.string "the SNOWFIELD and one on the\l"
	.string "SUMMIT. Would you do that for me?$"

Frosthorn_Hut_Text_JostThanks:
	tm_de 861
	.string "Great! Here are the flags. Just tie\n"
	.string "them on, double knot. Your mum will\l"
	.string "be proud of you.$"

Frosthorn_Hut_Text_JostNo:
	tm_de 860
	.string "No problem. But look where you're\n"
	.string "going!$"

Frosthorn_Hut_Text_JostWaits:
	tm_de 862
	.string "Poles that still need a flag:\n"
	.string "{STR_VAR_1}.\p"
	.string "Two are on the SNOWFIELD, one is on\n"
	.string "the SUMMIT.$"

Frosthorn_Hut_Text_JostDone:
	tm_de 858
	.string "All three? I can see the red of the\n"
	.string "first one from my window! You've\l"
	.string "just saved somebody's life, we only\l"
	.string "don't know whose yet.\p"
	.string "That's why you get this, the band\n"
	.string "of the mountain rescue.$"

Frosthorn_Hut_Text_JostAfter:
	tm_de 857
	.string "A POKéMON with the FOCUS BAND\n"
	.string "sometimes holds on when everybody\l"
	.string "else would fall. Just like us.$"

Frosthorn_Hut_Text_Soup:
	tm_de 864
	.string "Soup! Hot soup! And nobody is here\n"
	.string "to eat it, because they're all out\l"
	.string "there freezing.\p"
	.string "A runner on the SLOPE, a fisherman\n"
	.string "at the MIRROR LAKE and a\l"
	.string "photographer on the SUMMIT. Would\l"
	.string "you take a bowl to each of them?$"

Frosthorn_Hut_Text_SoupThanks:
	tm_de 868
	.string "Three bowls, well wrapped. Don't\n"
	.string "spill anything! And don't you dare\l"
	.string "to nibble at it.$"

Frosthorn_Hut_Text_SoupNo:
	tm_de 867
	.string "Then at least have a bowl yourself.\n"
	.string "…What do you mean, you're not\l"
	.string "hungry?!$"

Frosthorn_Hut_Text_SoupWaits:
	tm_de 869
	.string "Bowls that still have to be\n"
	.string "delivered: {STR_VAR_1}. Hurry,\l"
	.string "before it turns into ice cream!$"

Frosthorn_Hut_Text_SoupDone:
	tm_de 866
	.string "All empty, and licked clean! That's\n"
	.string "the nicest compliment for a cook.\p"
	.string "This stone has always been lying in\n"
	.string "my soup pot. I think you need it\l"
	.string "more than my soup does.$"

Frosthorn_Hut_Text_SoupAfter:
	tm_de 865
	.string "The secret of my soup? Three\n"
	.string "onions, two carrots and one story\l"
	.string "for every bowl.$"

Frosthorn_Hut_Text_Carrot:
	tm_de 843
	.string "A carrot? For a snowman? Listen,\n"
	.string "carrots are for SOUP!\p"
	.string "…He has no nose at all? Oh. Well,\n"
	.string "that's different, of course. Here.$"

Frosthorn_Hut_Text_GotCarrot:
	tm_de 855
	.string "{PLAYER} received the longest\n"
	.string "CARROT of the HUT!$"

Frosthorn_Hut_Text_Machop:
	tm_de 863
	.string "{TM_NAME}MACHOP: Ma-chop!\p"
	.string "It's drying its feet at the fire,\n"
	.string "one toe at a time.$"

Frosthorn_Hut_Text_Fire:
	tm_de 854
	.string "The fire crackles. It smells of\n"
	.string "resin and onion soup.$"

Frosthorn_Hut_Text_Table:
	tm_de 870
	.string "A map of the mountain. Somebody has\n"
	.string "drawn a big red question mark on\l"
	.string "the summit.$"
