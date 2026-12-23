
@ Tourmaline: the totem calls a partner (src/tourmaline_totem.c)
BattleScript_TourmalineTotemCall::
	flushtextbox
	callnative BS_TourmalineTotemCallBegin
	printstring STRINGID_TOURMALINE_TOTEM
	waitmessage B_WAIT_TIME_MED
	playanimation BS_SCRIPTING, B_ANIM_TM_TOTEM_CALL
	waitanimation
	callnative BS_TourmalineTotemCallPartner
	getswitchedmondata BS_SCRIPTING
	switchindataupdate BS_SCRIPTING
	hpthresholds BS_SCRIPTING
	switchinanim BS_SCRIPTING, FALSE, FALSE
	waitstate
	callnative BS_TourmalineTotemArrived
	printstring STRINGID_TOURMALINE_TOTEM
	waitmessage B_WAIT_TIME_LONG
	callnative BS_TourmalineTotemPartnerAura
	.4byte BattleScript_TourmalineTotemCallEffects
	playanimation BS_SCRIPTING, B_ANIM_TOTEM_FLARE
	waitanimation
	printstring STRINGID_TOURMALINE_TOTEM
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineTotemCallEffects:
	switchineffects BS_SCRIPTING
	switchinevents
	callnative BS_TourmalineTotemCallEnd
	return

@ Tourmaline: a partner fainted, the totem gets stronger
BattleScript_TourmalineTotemAnger::
	callnative BS_TourmalineTotemAnger
	.4byte BattleScript_TourmalineTotemAngerEnd
	playanimation BS_SCRIPTING, B_ANIM_TOTEM_FLARE
	waitanimation
	printstring STRINGID_TOURMALINE_TOTEM
	waitmessage B_WAIT_TIME_LONG
BattleScript_TourmalineTotemAngerEnd:
	callnative BS_TourmalineTotemCallEnd
	return
