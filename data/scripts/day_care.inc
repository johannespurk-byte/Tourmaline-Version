

EventScript_EggHatch::
	lockall
	msgbox Text_EggHatchHuh, MSGBOX_DEFAULT
	special EggHatch
	releaseall
	end

Text_EggHatchHuh:
	tm_de 1199
	.string "Huh?$"
