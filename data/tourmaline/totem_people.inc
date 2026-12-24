@ Tourmaline: people who offer totem battles (texts and rules: src/tourmaline/totem_trial.c).

@ All trials in a list.
@     MyMap_EventScript_Totems::
@         goto Common_EventScript_TotemBoard
Common_EventScript_TotemBoard::
	lock
	faceplayer
	setvar VAR_0x8005, TOTEM_TEXT_WELCOME
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	special Tourmaline_PushTotemList
	dynmultistack 0, 0, FALSE, 6, 0, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, TOTEM_LIST_CANCEL, Common_EventScript_TotemEnd
	copyvar VAR_0x8004, VAR_RESULT
	goto Common_EventScript_TotemCheck

@ A person with one totem of their own.
@     MyMap_EventScript_Totem::
@         setvar VAR_0x8004, TOTEM_...
@         goto Common_EventScript_TotemGuide
Common_EventScript_TotemGuide::
	lock
	faceplayer
Common_EventScript_TotemCheck:
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, Tourmaline_IsTotemCleared
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_TotemCleared
	copyvar VAR_0x8004, VAR_0x8006
	setvar VAR_0x8005, TOTEM_TEXT_OFFER
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_YESNO
	copyvar VAR_0x8004, VAR_0x8006
	goto_if_eq VAR_RESULT, NO, Common_EventScript_TotemDecline
	setvar VAR_0x8005, TOTEM_TEXT_GO
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_TotemMessage
	setvar VAR_0x8005, TOTEM_TEXT_LOST
	goto Common_EventScript_TotemText

Common_EventScript_TotemDecline:
	setvar VAR_0x8005, TOTEM_TEXT_DECLINE
	goto Common_EventScript_TotemText

Common_EventScript_TotemCleared:
	setvar VAR_0x8005, TOTEM_TEXT_CLEARED
Common_EventScript_TotemText:
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_BufferTotemText
Common_EventScript_TotemMessage:
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_TotemEnd:
	closemessage
	release
	end
