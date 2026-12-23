
@ Tourmaline: the totem calls for help (the attacker is the totem)
gBattleAnimGeneral_TourmalineTotemCall::
	monbg ANIM_ATTACKER
	setalpha 12, 8
	fadetobg BG_DARK
	waitbgfadein
	createvisualtask SoundTask_PlayDynamaxCry, 0
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_ATTACKER, 3, 40
	blend_color_cycle selector=F_PAL_ATTACKER, delay=0, num_blends=4, initial_blend_y=0, target_blend_y=12, color=RGB(31, 24, 4)
	call RainbowEndureEffect
	call RainbowEndureEffect
	delay 20
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 0, 16, RGB_WHITEALPHA
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 16, 0, RGB_WHITEALPHA
	call LightGeyser
	waitforvisualfinish
	call UnsetBackground
	clearmonbg ANIM_ATTACKER
	blendoff
	end
