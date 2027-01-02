@ Tourmaline: the animations of the new moves.
@ Made by dev_scripts/tourmaline/moves_fx/make_moves_fx.py from choreo.py and classic*.txt; do not edit.

gBattleAnimMove_TmBraceSlam::
	setalpha 12, 8
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 90, 67
	createvisualtask AnimTask_TmFx, 5, 0 @ ring NORMAL
	delay 68
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 88
	delay 56
	playsewithpan SE_M_STRENGTH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1 @ shock NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3 @ puffs NORMAL
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRapidJab::
	setalpha 12, 8
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4 @ fist NORMAL
	delay 24
	createvisualtask AnimTask_TmFx, 5, 5 @ impact NORMAL
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 6 @ fist NORMAL
	delay 24
	createvisualtask AnimTask_TmFx, 5, 7 @ impact NORMAL
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 8 @ fist NORMAL
	delay 24
	createvisualtask AnimTask_TmFx, 5, 9 @ impact NORMAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmComebackBlow::
	setalpha 12, 8
	playsewithpan SE_M_REVERSAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -14, 103
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 10 @ sparks RED
	delay 104
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 72
	delay 32
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 11 @ fist FIGHT
	delay 28
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 13 @ stars GOLD
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLuckySwipe::
	setalpha 12, 8
	playsewithpan SE_M_SCRATCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 14 @ claw GOLD
	delay 28
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 48
	playsewithpan SE_M_PAY_DAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 15 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 16 @ stars GOLD
	delay 48
	createvisualtask AnimTask_TmFx, 5, 17 @ cross GOLD
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeavyTackle::
	setalpha 12, 8
	playsewithpan SE_M_SWAGGER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 10, 68
	createvisualtask AnimTask_TmFx, 5, 18 @ puffs NORMAL
	delay 68
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 64, 80
	createvisualtask AnimTask_TmFx, 5, 19 @ puffs NORMAL
	delay 48
	playsewithpan SE_M_TAKE_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 21 @ rocks ROCK
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlashBeam::
	setalpha 12, 8
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 22 @ cross WHITE
	delay 40
	playsewithpan SE_M_HYPER_BEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 23 @ beam GOLD
	delay 44
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	createvisualtask AnimTask_TmFx, 5, 24 @ sun GOLD
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHitAndRun::
	setalpha 12, 8
	playsewithpan SE_M_TAKE_DOWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 25 @ puffs NORMAL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 132
	delay 52
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 27 @ puffs NORMAL
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTailLash::
	setalpha 12, 8
	playsewithpan SE_M_TAIL_WHIP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 72
	delay 48
	playsewithpan SE_M_VITAL_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 28 @ slash NORMAL
	delay 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 8
	createvisualtask AnimTask_TmFx, 5, 29 @ slash NORMAL
	playsewithpan SE_M_VITAL_THROW2, SOUND_PAN_TARGET
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNerveStrike::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(11, 1, 2)
	playsewithpan SE_M_DETECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 30 @ cross GOLD
	delay 36
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 31 @ dots RED
	delay 14
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 32 @ dots RED
	delay 14
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 33 @ dots RED
	delay 14
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 34 @ dots RED
	delay 14
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 35 @ hand FIGHT
	delay 24
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 36 @ sparks GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 60
	delay 36
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGuardBreaker::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 37 @ shield STEEL
	playsewithpan SE_M_REFLECT, SOUND_PAN_TARGET
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 68
	delay 28
	createvisualtask AnimTask_TmFx, 5, 38 @ fist FIGHT
	delay 20
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 39 @ shards STEEL
	createvisualtask AnimTask_TmFx, 5, 40 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 12, 60
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpinningHeel::
	setalpha 12, 8
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 88
	createvisualtask AnimTask_TmFx, 5, 41 @ ring FIGHT
	delay 68
	playsewithpan SE_M_JUMP_KICK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 42 @ foot FIGHT
	delay 40
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 43 @ slash GOLD
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKiBurst::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(11, 1, 2)
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 44 @ dots GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 107
	createvisualtask AnimTask_TmFx, 5, 45 @ orb GOLD
	delay 108
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -10, 48
	createvisualtask AnimTask_TmFx, 5, 46 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 47 @ ring FIGHT
	delay 48
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	createvisualtask AnimTask_TmFx, 5, 48 @ shock FIGHT
	createvisualtask AnimTask_TmFx, 5, 49 @ flames FIRE
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSweepKick::
	setalpha 12, 8
	playsewithpan SE_M_VITAL_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 50, 60
	delay 24
	createvisualtask AnimTask_TmFx, 5, 51 @ foot FIGHT
	createvisualtask AnimTask_TmFx, 5, 52 @ puffs FIGHT
	delay 28
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 24, 68
	createvisualtask AnimTask_TmFx, 5, 53 @ slash FIGHT
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCounterJab::
	setalpha 12, 8
	playsewithpan SE_M_DETECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 54 @ eye GOLD
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 52
	delay 24
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 55 @ fist FIGHT
	delay 16
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 56 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 57 @ dots FIGHT
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrappleLock::
	setalpha 12, 8
	playsewithpan SE_M_BIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 160
	delay 44
	createvisualtask AnimTask_TmFx, 5, 58 @ hand FIGHT
	createvisualtask AnimTask_TmFx, 5, 59 @ hand FIGHT
	delay 36
	playsewithpan SE_M_VICEGRIP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 80
	createvisualtask AnimTask_TmFx, 5, 60 @ ring FIGHT
	delay 60
	playsewithpan SE_M_VITAL_THROW2, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 14
	createvisualtask AnimTask_TmFx, 5, 3 @ puffs NORMAL
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFootwork::
	setalpha 12, 8
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 120
	createvisualtask AnimTask_TmFx, 5, 61 @ puffs NORMAL
	createvisualtask AnimTask_TmFx, 5, 62 @ foot FIGHT
	delay 40
	createvisualtask AnimTask_TmFx, 5, 63 @ foot FIGHT
	delay 40
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 64 @ ring FIGHT
	createvisualtask AnimTask_TmFx, 5, 65 @ bars GOLD
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTalonDive::
	setalpha 12, 8
	playsewithpan SE_M_FLY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 180
	createvisualtask AnimTask_TmFx, 5, 66 @ feathers FLYING
	delay 88
	playsewithpan SE_M_WING_ATTACK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 67 @ claw FLYING
	delay 36
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 68 @ claw RED
	createvisualtask AnimTask_TmFx, 5, 69 @ feathers FLYING
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGaleLash::
	setalpha 12, 8
	playsewithpan SE_M_GUST2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 80
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 70 @ slash FLYING
	delay 18
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 71 @ slash FLYING
	delay 18
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 72 @ slash FLYING
	delay 18
	createvisualtask AnimTask_TmFx, 5, 73 @ feathers FLYING
	delay 32
	playsewithpan SE_M_GUST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 12, 72
	createvisualtask AnimTask_TmFx, 5, 74 @ slash FLYING
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSwoop::
	setalpha 12, 8
	playsewithpan SE_M_FLY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 75 @ wing FLYING
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 120
	delay 48
	createvisualtask AnimTask_TmFx, 5, 76 @ ring FLYING
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 78 @ feathers FLYING
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBeakSpear::
	setalpha 12, 8
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 79 @ feathers FLYING
	delay 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 72
	delay 16
	createvisualtask AnimTask_TmFx, 5, 80 @ drill GOLD
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	delay 36
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 81 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 82 @ dots FLYING
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFeatherVolley::
	setalpha 12, 8
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 83 @ wing FLYING
	delay 16
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 84 @ feathers FLYING
	delay 48
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	createvisualtask AnimTask_TmFx, 5, 85 @ feathers WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDownburst::
	setalpha 12, 8
	playsewithpan SE_M_GUST, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 86 @ cloud WHITE
	delay 40
	playsewithpan SE_M_GUST2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 87 @ dots FLYING
	createvisualtask AnimTask_TmFx, 5, 88 @ pillar FLYING
	delay 28
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 68
	createvisualtask AnimTask_TmFx, 5, 89 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 90 @ puffs FLYING
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoar::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(2, 7, 12)
	playsewithpan SE_M_FLY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 91 @ wing FLYING
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 34, 152
	createvisualtask AnimTask_TmFx, 5, 92 @ ring FLYING
	delay 32
	createvisualtask AnimTask_TmFx, 5, 93 @ feathers WHITE
	delay 60
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 94 @ stars FLYING
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVenomLance::
	setalpha 12, 8
	playsewithpan SE_M_TOXIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 95 @ drops POISON
	createvisualtask AnimTask_TmFx, 5, 96 @ lance POISON
	delay 56
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 97 @ lance POISON
	delay 36
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 99 @ bubbles ACID
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCorrode::
	setalpha 12, 8
	playsewithpan SE_M_BUBBLE2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 100 @ drops ACID
	delay 56
	playsewithpan SE_M_HAZE, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=5, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(17, 26, 4)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 100
	createvisualtask AnimTask_TmFx, 5, 101 @ bubbles ACID
	createvisualtask AnimTask_TmFx, 5, 102 @ drops ACID
	delay 80
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMiasma::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(8, 3, 10)
	playsewithpan SE_M_HAZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 103 @ cloud POISON
	delay 16
	createvisualtask AnimTask_TmFx, 5, 104 @ cloud POISON
	delay 16
	createvisualtask AnimTask_TmFx, 5, 105 @ cloud POISON
	delay 16
	delay 20
	createvisualtask AnimTask_TmFx, 5, 106 @ skull POISON
	createvisualtask AnimTask_TmFx, 5, 107 @ bubbles POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	delay 88
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(8, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVenomDrain::
	setalpha 12, 8
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 108 @ jaw POISON
	createvisualtask AnimTask_TmFx, 5, 109 @ jaw POISON
	delay 36
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	playsewithpan SE_M_ABSORB, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 110 @ drops POISON
	createvisualtask AnimTask_TmFx, 5, 111 @ bubbles ACID
	delay 80
	playsewithpan SE_M_GIGA_DRAIN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 112 @ ring POISON
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(17, 26, 4)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSludgeSlam::
	setalpha 12, 8
	playsewithpan SE_M_STRENGTH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 26, 100
	delay 36
	createvisualtask AnimTask_TmFx, 5, 113 @ orb POISON
	createvisualtask AnimTask_TmFx, 5, 114 @ cloud POISON
	delay 40
	playsewithpan SE_M_TOXIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 20
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 160, 68
	createvisualtask AnimTask_TmFx, 5, 115 @ puffs POISON
	createvisualtask AnimTask_TmFx, 5, 116 @ drops ACID
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStingBarrage::
	setalpha 12, 8
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 117 @ lance POISON
	delay 36
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 118 @ impact POISON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 16
	delay 18
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 119 @ impact POISON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 16
	delay 18
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 120 @ impact POISON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 16
	delay 18
	createvisualtask AnimTask_TmFx, 5, 121 @ drops POISON
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmToxicFumes::
	setalpha 12, 8
	playsewithpan SE_M_POISON_POWDER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 122 @ puffs ACID
	delay 60
	createvisualtask AnimTask_TmFx, 5, 123 @ cloud ACID
	playsewithpan SE_M_HAZE, SOUND_PAN_TARGET
	delay 32
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(17, 26, 4)
	createvisualtask AnimTask_TmFx, 5, 124 @ skull ACID
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPlagueBite::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(4, 3, 4)
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 125 @ jaw POISON
	createvisualtask AnimTask_TmFx, 5, 126 @ jaw POISON
	delay 40
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	playsewithpan SE_M_TOXIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 127 @ glyphs ACID
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	delay 16
	createvisualtask AnimTask_TmFx, 5, 128 @ jaw POISON
	createvisualtask AnimTask_TmFx, 5, 129 @ jaw POISON
	delay 44
	createvisualtask AnimTask_TmFx, 5, 130 @ bubbles POISON
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTremorStomp::
	setalpha 12, 8
	playsewithpan SE_M_STRENGTH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 30, 92
	delay 52
	playsewithpan SE_M_EARTHQUAKE, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 131 @ foot GROUND
	createvisualtask AnimTask_TmFx, 5, 132 @ ring GROUND
	delay 24
	createvisualtask AnimTask_TmFx, 5, 133 @ quake GROUND
	createvisualtask AnimTask_TmFx, 5, 134 @ rocks GROUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 14, 48
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDustDevil::
	setalpha 12, 8
	playsewithpan SE_M_SAND_TOMB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 135 @ vortex GROUND
	createvisualtask AnimTask_TmFx, 5, 136 @ puffs GROUND
	delay 96
	createvisualtask AnimTask_TmFx, 5, 137 @ vortex GROUND
	createvisualtask AnimTask_TmFx, 5, 138 @ rocks GROUND
	playsewithpan SE_M_SANDSTORM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 88
	delay 88
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuicksand::
	setalpha 12, 8
	playsewithpan SE_M_SAND_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 139 @ ring GROUND
	createvisualtask AnimTask_TmFx, 5, 140 @ puffs GROUND
	delay 20
	playsewithpan SE_M_DIG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 34, 128
	delay 60
	createvisualtask AnimTask_TmFx, 5, 141 @ dots GROUND
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTunnelStrike::
	setalpha 12, 8
	playsewithpan SE_M_DIG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 90, 192
	createvisualtask AnimTask_TmFx, 5, 142 @ rocks GROUND
	delay 36
	createvisualtask AnimTask_TmFx, 5, 143 @ quake GROUND
	delay 52
	playsewithpan SE_M_EARTHQUAKE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 144 @ drill GROUND
	delay 32
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 145 @ rocks GROUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 20, 44
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBedrockPress::
	setalpha 12, 8
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 146 @ boulder GROUND
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(20, 17, 12)
	delay 64
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 80
	delay 44
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 147 @ boulder GROUND
	delay 28
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 255, 80
	createvisualtask AnimTask_TmFx, 5, 148 @ ring GROUND
	createvisualtask AnimTask_TmFx, 5, 149 @ puffs GROUND
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEarthSpike::
	setalpha 12, 8
	playsewithpan SE_M_DIG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 14, 52
	delay 40
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 150 @ spike GROUND
	delay 18
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 151 @ spike GROUND
	delay 18
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 152 @ spike GROUND
	delay 18
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 153 @ rocks GROUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 24, 52
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGeoPulse::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(10, 7, 3)
	playsewithpan SE_M_EARTHQUAKE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 154 @ sigil GROUND
	delay 52
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 155 @ sigil GROUND
	delay 24
	createvisualtask AnimTask_TmFx, 5, 156 @ pillar GOLD
	createvisualtask AnimTask_TmFx, 5, 157 @ rocks GROUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 88
	delay 92
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(10, 7, 3)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMudArmor::
	setalpha 12, 8
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 158 @ puffs GROUND
	delay 72
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(26, 19, 9)
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 48
	createvisualtask AnimTask_TmFx, 5, 159 @ shield GROUND
	delay 48
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 160 @ drops GROUND
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBoulderToss::
	setalpha 12, 8
	playsewithpan SE_M_STRENGTH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 161 @ boulder ROCK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 60
	delay 60
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 162 @ boulder ROCK
	delay 68
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 18
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 163 @ rocks ROCK
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrystalLance::
	setalpha 12, 8
	playsewithpan SE_M_TRI_ATTACK2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 164 @ crystal PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 165 @ shards PSYCHIC
	delay 60
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 166 @ lance ICE
	createvisualtask AnimTask_TmFx, 5, 167 @ shards PSYCHIC
	delay 36
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 169 @ shards ICE
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGemFlash::
	setalpha 12, 8
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 170 @ shards RED
	delay 16
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 171 @ shards TEAL
	delay 16
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 172 @ shards GOLD
	delay 16
	delay 32
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 173 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 174 @ beam WHITE
	delay 44
	createvisualtask AnimTask_TmFx, 5, 175 @ shards TEAL
	createvisualtask AnimTask_TmFx, 5, 176 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCliffCharge::
	setalpha 12, 8
	playsewithpan SE_M_SWAGGER2, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(20, 17, 12)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 20, 60
	createvisualtask AnimTask_TmFx, 5, 177 @ rocks ROCK
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 72, 76
	createvisualtask AnimTask_TmFx, 5, 178 @ rocks ROCK
	delay 48
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 179 @ boulder ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 34
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 181 @ rocks ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFossilFang::
	setalpha 12, 8
	playsewithpan SE_M_BONEMERANG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 182 @ skull NORMAL
	delay 36
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 183 @ jaw NORMAL
	createvisualtask AnimTask_TmFx, 5, 184 @ jaw NORMAL
	delay 32
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 185 @ rocks ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGeodeBurst::
	setalpha 12, 8
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 186 @ boulder ROCK
	delay 68
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 35
	createvisualtask AnimTask_TmFx, 5, 187 @ boulder ROCK
	delay 36
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	createvisualtask AnimTask_TmFx, 5, 188 @ crystal PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 189 @ shards PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 185 @ rocks ROCK
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCornerstone::
	setalpha 12, 8
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 191 @ boulder ROCK
	delay 16
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 192 @ boulder ROCK
	delay 16
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 193 @ boulder ROCK
	delay 16
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=11, color=RGB(20, 17, 12)
	createvisualtask AnimTask_TmFx, 5, 194 @ shield GOLD
	createvisualtask AnimTask_TmFx, 5, 195 @ ring ROCK
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRollingBoulder::
	setalpha 12, 8
	playsewithpan SE_M_SAND_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 120
	createvisualtask AnimTask_TmFx, 5, 196 @ puffs GROUND
	delay 40
	createvisualtask AnimTask_TmFx, 5, 197 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 198 @ puffs GROUND
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	delay 52
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 200 @ rocks ROCK
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStingerLance::
	setalpha 12, 8
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 12, 48
	delay 24
	createvisualtask AnimTask_TmFx, 5, 201 @ lance GOLD
	delay 28
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 203 @ dots BUG
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(20, 24, 5)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSilkSnare::
	setalpha 12, 8
	playsewithpan SE_M_STRING_SHOT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 204 @ dots WHITE
	delay 48
	playsewithpan SE_M_STRING_SHOT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 205 @ web WHITE
	delay 28
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 60, 80
	createvisualtask AnimTask_TmFx, 5, 206 @ web WHITE
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMandibleCrush::
	setalpha 12, 8
	playsewithpan SE_M_VICEGRIP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 207 @ slash BUG
	createvisualtask AnimTask_TmFx, 5, 208 @ slash BUG
	delay 40
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 60
	createvisualtask AnimTask_TmFx, 5, 209 @ shards BUG
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPollenBurst::
	setalpha 12, 8
	playsewithpan SE_M_POISON_POWDER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 210 @ flower FAIRY
	delay 48
	playsewithpan SE_M_SWEET_SCENT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 211 @ dots GOLD
	delay 56
	createvisualtask AnimTask_TmFx, 5, 212 @ orb GOLD
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 213 @ puffs GOLD
	createvisualtask AnimTask_TmFx, 5, 214 @ dots BUG
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChitinBash::
	setalpha 12, 8
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 215 @ cocoon BUG
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(20, 24, 5)
	delay 56
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 72
	delay 36
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 216 @ shield BUG
	delay 20
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 160, 60
	createvisualtask AnimTask_TmFx, 5, 217 @ leaves BUG
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMoltingStrike::
	setalpha 12, 8
	playsewithpan SE_M_SCRATCH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 218 @ cocoon BUG
	createvisualtask AnimTask_TmFx, 5, 219 @ shards NORMAL
	delay 40
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 220 @ slash BUG
	delay 18
	createvisualtask AnimTask_TmFx, 5, 221 @ slash TEAL
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	delay 16
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(26, 27, 29)
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpiderDrop::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 160
	playsewithpan SE_M_STRING_SHOT, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmFx, 5, 223 @ dots WHITE
	delay 32
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 224 @ hand BUG
	delay 28
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 225 @ web WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCocoon::
	setalpha 12, 8
	playsewithpan SE_M_STRING_SHOT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 226 @ dots WHITE
	delay 88
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 227 @ cocoon WHITE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 30, 60
	delay 72
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 228 @ stars WHITE
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpiritLance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 3, 10)
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 229 @ flames GHOST
	delay 64
	createvisualtask AnimTask_TmFx, 5, 230 @ lance GHOST
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	delay 40
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 231 @ impact GHOST
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 232 @ skull GHOST
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGraveChill::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(5, 10, 12)
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 233 @ hand ICE
	createvisualtask AnimTask_TmFx, 5, 234 @ flakes GHOST
	delay 72
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 14, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 235 @ cloud ICE
	delay 84
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(5, 10, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoulSiphon::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 3, 4)
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 236 @ skull GHOST
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 80
	createvisualtask AnimTask_TmFx, 5, 237 @ flames TEAL
	delay 112
	playsewithpan SE_M_GIGA_DRAIN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 238 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 239 @ stars TEAL
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFadeStrike::
	setalpha 12, 8
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 152
	createvisualtask AnimTask_TmFx, 5, 240 @ puffs GHOST
	delay 52
	createvisualtask AnimTask_TmFx, 5, 241 @ slash GHOST
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 242 @ impact GHOST
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 48
	createvisualtask AnimTask_TmFx, 5, 243 @ puffs GHOST
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDeathGrip::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 244 @ hand GHOST
	delay 72
	playsewithpan SE_M_VICEGRIP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 245 @ ring GHOST
	delay 68
	createvisualtask AnimTask_TmFx, 5, 246 @ flames GHOST
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEctoplasm::
	setalpha 12, 8
	playsewithpan SE_M_TOXIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 247 @ puffs TEAL
	createvisualtask AnimTask_TmFx, 5, 248 @ orb TEAL
	delay 68
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 249 @ orb TEAL
	createvisualtask AnimTask_TmFx, 5, 250 @ puffs TEAL
	delay 64
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 251 @ orb TEAL
	createvisualtask AnimTask_TmFx, 5, 252 @ drops TEAL
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(4, 23, 23)
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHollowRush::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(5, 3, 10)
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 148
	createvisualtask AnimTask_TmFx, 5, 253 @ skull GHOST
	createvisualtask AnimTask_TmFx, 5, 254 @ flames GHOST
	delay 76
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 255 @ impact GHOST
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 256 @ shock GHOST
	delay 56
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSeance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(5, 3, 10)
	playsewithpan SE_M_PERISH_SONG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 257 @ sigil GHOST
	delay 40
	createvisualtask AnimTask_TmFx, 5, 258 @ flames TEAL
	delay 40
	createvisualtask AnimTask_TmFx, 5, 259 @ skull GHOST
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 260 @ glyphs GHOST
	delay 100
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRapierThrust::
	setalpha 12, 8
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 261 @ sword STEEL
	createvisualtask AnimTask_TmFx, 5, 262 @ cross WHITE
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 36, 60
	delay 16
	createvisualtask AnimTask_TmFx, 5, 263 @ sword STEEL
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	delay 24
	createvisualtask AnimTask_TmFx, 5, 264 @ cross WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 52
	createvisualtask AnimTask_TmFx, 5, 265 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGearSpin::
	setalpha 12, 8
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 100
	createvisualtask AnimTask_TmFx, 5, 266 @ gear STEEL
	delay 60
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 267 @ gear STEEL
	createvisualtask AnimTask_TmFx, 5, 268 @ gear GOLD
	delay 56
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmFx, 5, 269 @ sparks GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 52
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagnetRay::
	setalpha 12, 8
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 270 @ ring ELECTRIC
	delay 52
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 271 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 272 @ sparks ELECTRIC
	delay 68
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	createvisualtask AnimTask_TmFx, 5, 273 @ ring ELECTRIC
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(18, 20, 23)
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAnvilDrop::
	setalpha 12, 8
	playsewithpan SE_M_STRENGTH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 20, 60
	delay 32
	createvisualtask AnimTask_TmFx, 5, 274 @ ring DARK
	delay 20
	createvisualtask AnimTask_TmFx, 5, 275 @ anvil STEEL
	delay 48
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 7, 34
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 255, 88
	createvisualtask AnimTask_TmFx, 5, 276 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 277 @ stars GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChromeFlash::
	setalpha 12, 8
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 278 @ shield WHITE
	delay 36
	createvisualtask AnimTask_TmFx, 5, 279 @ cross WHITE
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_LEER, SOUND_PAN_TARGET
	delay 16
	createvisualtask AnimTask_TmFx, 5, 280 @ beam WHITE
	delay 36
	createvisualtask AnimTask_TmFx, 5, 281 @ shock WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=0, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 52
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBladeWaltz::
	setalpha 12, 8
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 282 @ sword STEEL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 80
	delay 72
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 283 @ sword STEEL
	createvisualtask AnimTask_TmFx, 5, 284 @ slash WHITE
	delay 26
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 285 @ sword STEEL
	createvisualtask AnimTask_TmFx, 5, 286 @ slash WHITE
	delay 26
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 48
	createvisualtask AnimTask_TmFx, 5, 287 @ sparks WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBulwarkSlam::
	setalpha 12, 8
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 288 @ shield STEEL
	delay 56
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 72
	createvisualtask AnimTask_TmFx, 5, 289 @ shield STEEL
	delay 36
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 20
	createvisualtask AnimTask_TmFx, 5, 290 @ shock WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 20, 68
	createvisualtask AnimTask_TmFx, 5, 291 @ sparks GOLD
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPlating::
	setalpha 12, 8
	playsewithpan SE_M_HARDEN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 292 @ shards STEEL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 293 @ shards STEEL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 294 @ shards STEEL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 295 @ shards STEEL
	delay 12
	delay 28
	playsewithpan SE_M_VICEGRIP, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(18, 20, 23)
	createvisualtask AnimTask_TmFx, 5, 296 @ gear STEEL
	delay 32
	createvisualtask AnimTask_TmFx, 5, 297 @ cross WHITE
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlameLance::
	setalpha 12, 8
	playsewithpan SE_M_FLAME_WHEEL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 298 @ flames FIRE
	delay 56
	createvisualtask AnimTask_TmFx, 5, 299 @ lance FIRE
	createvisualtask AnimTask_TmFx, 5, 300 @ flames FIRE
	playsewithpan SE_M_FLAMETHROWER, SOUND_PAN_TARGET
	delay 40
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 301 @ impact FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 302 @ pillar FIRE
	createvisualtask AnimTask_TmFx, 5, 303 @ flames FIRE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAshCloud::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(11, 1, 2)
	playsewithpan SE_M_HEAT_WAVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 304 @ cloud DARK
	createvisualtask AnimTask_TmFx, 5, 305 @ dots FIRE
	delay 92
	playsewithpan SE_M_FIRE_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 306 @ puffs DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 80
	delay 80
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSearingGrip::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 120
	delay 28
	createvisualtask AnimTask_TmFx, 5, 307 @ hand FIRE
	delay 32
	playsewithpan SE_M_FIRE_PUNCH, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 80
	createvisualtask AnimTask_TmFx, 5, 308 @ flames FIRE
	delay 64
	playsewithpan SE_M_FLAME_WHEEL2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 309 @ dots GOLD
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlareDash::
	setalpha 12, 8
	playsewithpan SE_M_FLAME_WHEEL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 128
	createvisualtask AnimTask_TmFx, 5, 310 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 311 @ flames FIRE
	delay 56
	playsewithpan SE_M_FIRE_PUNCH, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 312 @ impact FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 313 @ flames FIRE
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKindle::
	setalpha 12, 8
	playsewithpan SE_M_EMBER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 314 @ dots FIRE
	delay 72
	createvisualtask AnimTask_TmFx, 5, 315 @ flames FIRE
	delay 44
	playsewithpan SE_M_FLAMETHROWER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 316 @ pillar FIRE
	createvisualtask AnimTask_TmFx, 5, 317 @ flames FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 68
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSteamBlast::
	setalpha 12, 8
	playsewithpan SE_M_BUBBLE_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 318 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 319 @ drops WATER
	delay 44
	playsewithpan SE_M_SURF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 320 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 321 @ beam WHITE
	delay 68
	createvisualtask AnimTask_TmFx, 5, 322 @ cloud WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 68
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStoke::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(11, 1, 2)
	playsewithpan SE_M_SACRED_FIRE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 323 @ flames FIRE
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 50, 100
	createvisualtask AnimTask_TmFx, 5, 324 @ sun FIRE
	delay 36
	createvisualtask AnimTask_TmFx, 5, 325 @ flames FIRE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	delay 76
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRiptide::
	setalpha 12, 8
	playsewithpan SE_M_WHIRLPOOL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 326 @ surge WATER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 327 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 328 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 80
	delay 52
	playsewithpan SE_M_WATERFALL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 329 @ drops WATER
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTidalLance::
	setalpha 12, 8
	playsewithpan SE_M_DIVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 330 @ drops WATER
	delay 56
	createvisualtask AnimTask_TmFx, 5, 331 @ lance TEAL
	createvisualtask AnimTask_TmFx, 5, 332 @ surge WATER
	playsewithpan SE_M_CRABHAMMER, SOUND_PAN_TARGET
	delay 44
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 333 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGeyser::
	setalpha 12, 8
	playsewithpan SE_M_DIG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 12, 52
	delay 32
	createvisualtask AnimTask_TmFx, 5, 334 @ bubbles WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 40
	delay 40
	playsewithpan SE_M_HYDRO_PUMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 335 @ pillar WATER
	createvisualtask AnimTask_TmFx, 5, 336 @ pillar WHITE
	createvisualtask AnimTask_TmFx, 5, 337 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 44, 112
	delay 112
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmUndertow::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(2, 7, 12)
	playsewithpan SE_M_SURF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 338 @ surge WATER
	delay 68
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 40, 120
	createvisualtask AnimTask_TmFx, 5, 339 @ bubbles WATER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 340 @ drops WATER
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSharkRush::
	setalpha 12, 8
	playsewithpan SE_M_DIVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 341 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 136
	delay 16
	createvisualtask AnimTask_TmFx, 5, 342 @ shark WATER
	createvisualtask AnimTask_TmFx, 5, 343 @ drops WATER
	delay 60
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 344 @ drops WATER
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBubbleBurst::
	setalpha 12, 8
	playsewithpan SE_M_BUBBLE_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 345 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 346 @ orb WATER
	delay 100
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 347 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 348 @ ring WATER
	delay 14
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 349 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 350 @ ring WATER
	delay 14
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 351 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 352 @ ring WATER
	delay 14
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 44
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTidepool::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(2, 7, 12)
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 353 @ ring WATER
	delay 32
	createvisualtask AnimTask_TmFx, 5, 354 @ flower FAIRY
	createvisualtask AnimTask_TmFx, 5, 355 @ bubbles WATER
	delay 72
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(4, 23, 23)
	createvisualtask AnimTask_TmFx, 5, 356 @ stars TEAL
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThornLance::
	setalpha 12, 8
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 357 @ leaves GRASS
	delay 56
	createvisualtask AnimTask_TmFx, 5, 358 @ lance GRASS
	createvisualtask AnimTask_TmFx, 5, 359 @ spike GRASS
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_TARGET
	delay 36
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 360 @ leaves GRASS
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVineSnare::
	setalpha 12, 8
	playsewithpan SE_M_BIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 361 @ leaves GRASS
	delay 48
	createvisualtask AnimTask_TmFx, 5, 362 @ ring GRASS
	delay 12
	createvisualtask AnimTask_TmFx, 5, 363 @ ring GRASS
	delay 12
	createvisualtask AnimTask_TmFx, 5, 364 @ ring GRASS
	playsewithpan SE_M_VICEGRIP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 110, 76
	delay 72
	createvisualtask AnimTask_TmFx, 5, 365 @ leaves GRASS
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSporeCloud::
	setalpha 12, 8
	playsewithpan SE_M_POISON_POWDER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 80, 60
	createvisualtask AnimTask_TmFx, 5, 366 @ puffs GRASS
	delay 36
	createvisualtask AnimTask_TmFx, 5, 367 @ cloud BUG
	delay 60
	createvisualtask AnimTask_TmFx, 5, 368 @ dots GOLD
	playsewithpan SE_M_SWEET_SCENT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 6, 88
	delay 92
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRootCrush::
	setalpha 12, 8
	playsewithpan SE_M_DIG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 20, 68
	delay 44
	playsewithpan SE_M_EARTHQUAKE, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 30
	createvisualtask AnimTask_TmFx, 5, 369 @ spike GROUND
	delay 12
	createvisualtask AnimTask_TmFx, 5, 370 @ spike GROUND
	delay 12
	createvisualtask AnimTask_TmFx, 5, 371 @ spike GROUND
	delay 12
	createvisualtask AnimTask_TmFx, 5, 372 @ spike GROUND
	delay 12
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 1
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 373 @ impact GRASS
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 374 @ leaves GRASS
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPetalGale::
	setalpha 12, 8
	playsewithpan SE_M_PETAL_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 375 @ petals FAIRY
	delay 52
	playsewithpan SE_M_GUST2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 376 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 377 @ leaves GRASS
	delay 72
	createvisualtask AnimTask_TmFx, 5, 378 @ vortex FAIRY
	createvisualtask AnimTask_TmFx, 5, 379 @ petals FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 72
	delay 80
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBriarWhip::
	setalpha 12, 8
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 14, 56
	delay 28
	createvisualtask AnimTask_TmFx, 5, 380 @ slash GRASS
	delay 40
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 15
	createvisualtask AnimTask_TmFx, 5, 381 @ shards GRASS
	delay 16
	createvisualtask AnimTask_TmFx, 5, 382 @ slash GRASS
	playsewithpan SE_M_VITAL_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 40
	createvisualtask AnimTask_TmFx, 5, 383 @ petals RED
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeafDash::
	setalpha 12, 8
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 124
	createvisualtask AnimTask_TmFx, 5, 384 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 385 @ leaves GRASS
	delay 52
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 386 @ slash GRASS
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 52
	createvisualtask AnimTask_TmFx, 5, 387 @ leaves GRASS
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpringBloom::
	setalpha 12, 8
	playsewithpan SE_M_SWEET_SCENT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 388 @ flower GOLD
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 389 @ flower RED
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 390 @ flower FAIRY
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 391 @ petals FAIRY
	delay 40
	createvisualtask AnimTask_TmFx, 5, 392 @ sun GOLD
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 36, 80
	delay 84
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmArcLance::
	setalpha 12, 8
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 393 @ sparks ELECTRIC
	delay 56
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 394 @ lance ELECTRIC
	delay 36
	createvisualtask AnimTask_TmFx, 5, 395 @ bolt WHITE
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 396 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStaticField::
	setalpha 12, 8
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 397 @ ring ELECTRIC
	delay 40
	createvisualtask AnimTask_TmFx, 5, 398 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 399 @ sparks ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 88
	delay 96
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShortCircuit::
	setalpha 12, 8
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 400 @ sparks ELECTRIC
	delay 56
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 28)
	createvisualtask AnimTask_TmFx, 5, 401 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 402 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 403 @ puffs DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(10, 8, 11)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 52
	delay 84
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOverload::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 120
	createvisualtask AnimTask_TmFx, 5, 404 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 405 @ orb ELECTRIC
	delay 112
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 406 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 16
	createvisualtask AnimTask_TmFx, 5, 407 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 16
	createvisualtask AnimTask_TmFx, 5, 408 @ bolt WHITE
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 16
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 34
	createvisualtask AnimTask_TmFx, 5, 409 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 410 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 68
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIonBeam::
	setalpha 12, 8
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 411 @ ring TEAL
	delay 44
	createvisualtask AnimTask_TmFx, 5, 412 @ orb TEAL
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 413 @ beam TEAL
	createvisualtask AnimTask_TmFx, 5, 414 @ dots ELECTRIC
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 72
	createvisualtask AnimTask_TmFx, 5, 415 @ dots ELECTRIC
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderKick::
	setalpha 12, 8
	playsewithpan SE_M_JUMP_KICK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 40, 80
	delay 44
	createvisualtask AnimTask_TmFx, 5, 416 @ foot ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 417 @ sparks ELECTRIC
	delay 28
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 418 @ bolt ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 419 @ bolt ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 420 @ sparks ELECTRIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChainLightning::
	setalpha 12, 8
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 421 @ cloud DARK
	delay 28
	createvisualtask AnimTask_TmFx, 5, 422 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 423 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 424 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 425 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 426 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 56
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOvercharge::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(4, 3, 4)
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 427 @ bolt WHITE
	delay 24
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 428 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 429 @ sparks ELECTRIC
	delay 60
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 44, 68
	createvisualtask AnimTask_TmFx, 5, 430 @ bars ELECTRIC
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMindSpear::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(13, 4, 7)
	playsewithpan SE_M_PSYBEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 431 @ eye PSYCHIC
	delay 48
	createvisualtask AnimTask_TmFx, 5, 432 @ lance PSYCHIC
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	delay 56
	createvisualtask AnimTask_TmFx, 5, 433 @ ring PSYCHIC
	playsewithpan SE_M_PSYBEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 14, 60
	delay 52
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThoughtWave::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 434 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 435 @ ring PSYCHIC
	delay 92
	playsewithpan SE_M_PSYBEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 14, 88
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 436 @ stars GOLD
	delay 88
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsiFist::
	setalpha 12, 8
	playsewithpan SE_M_PSYBEAM2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 437 @ dots PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 438 @ fist PSYCHIC
	delay 64
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 64
	createvisualtask AnimTask_TmFx, 5, 439 @ fist PSYCHIC
	delay 28
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 440 @ ring PSYCHIC
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 441 @ impact FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlinkStrike::
	setalpha 12, 8
	playsewithpan SE_M_TELEPORT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 160
	createvisualtask AnimTask_TmFx, 5, 442 @ ring WHITE
	delay 36
	playsewithpan SE_M_TELEPORT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 443 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 444 @ slash PSYCHIC
	delay 18
	playsewithpan SE_M_TELEPORT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 445 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 446 @ slash PSYCHIC
	delay 18
	playsewithpan SE_M_TELEPORT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 447 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 448 @ slash PSYCHIC
	delay 18
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 449 @ impact FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 16
	createvisualtask AnimTask_TmFx, 5, 450 @ ring WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMindShatter::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 3, 4)
	playsewithpan SE_M_PSYBEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 451 @ eye PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 75
	delay 76
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	createvisualtask AnimTask_TmFx, 5, 452 @ shards PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 453 @ shock PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 24, 72
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsiSlam::
	setalpha 12, 8
	playsewithpan SE_M_PSYBEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 454 @ ring PSYCHIC
	blend_color_cycle selector=F_PAL_TARGET, delay=5, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 50, 67
	delay 68
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 26
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 68
	createvisualtask AnimTask_TmFx, 5, 455 @ hand PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 456 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 457 @ rocks PSYCHIC
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPrismRay::
	setalpha 12, 8
	playsewithpan SE_M_TRI_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 458 @ shards WHITE
	createvisualtask AnimTask_TmFx, 5, 459 @ crystal WHITE
	delay 44
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 460 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 461 @ beam GOLD
	delay 6
	createvisualtask AnimTask_TmFx, 5, 462 @ beam GRASS
	delay 6
	createvisualtask AnimTask_TmFx, 5, 463 @ beam WATER
	delay 6
	delay 44
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	createvisualtask AnimTask_TmFx, 5, 464 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 465 @ stars WHITE
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmClairvoyance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(13, 4, 7)
	playsewithpan SE_M_DETECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 466 @ sigil PSYCHIC
	delay 32
	createvisualtask AnimTask_TmFx, 5, 467 @ eye GOLD
	delay 48
	playsewithpan SE_M_COSMIC_POWER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 468 @ stars GOLD
	delay 24
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 469 @ glyphs PSYCHIC
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrostLance::
	setalpha 12, 8
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 470 @ flakes ICE
	delay 56
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 471 @ lance ICE
	createvisualtask AnimTask_TmFx, 5, 472 @ flakes ICE
	delay 36
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 473 @ crystal ICE
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	playsewithpan SE_M_TRI_ATTACK2, SOUND_PAN_TARGET
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnowSquall::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(5, 10, 12)
	playsewithpan SE_M_BLIZZARD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 474 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 475 @ cloud WHITE
	delay 88
	playsewithpan SE_M_BLIZZARD2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 12, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(5, 10, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmColdSnap::
	setalpha 12, 8
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 476 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 477 @ flakes ICE
	delay 68
	playsewithpan SE_M_TRI_ATTACK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 478 @ crystal ICE
	delay 48
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 479 @ shards ICE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 40
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlacierSlam::
	setalpha 12, 8
	playsewithpan SE_M_HAIL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 36, 92
	delay 40
	createvisualtask AnimTask_TmFx, 5, 480 @ crystal ICE
	delay 44
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 34
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 240, 1
	createvisualtask AnimTask_TmFx, 5, 481 @ spike ICE
	createvisualtask AnimTask_TmFx, 5, 482 @ spike ICE
	createvisualtask AnimTask_TmFx, 5, 483 @ shards ICE
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIceSkate::
	setalpha 12, 8
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 140
	createvisualtask AnimTask_TmFx, 5, 485 @ dots WHITE
	delay 56
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 486 @ slash ICE
	createvisualtask AnimTask_TmFx, 5, 487 @ flakes ICE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 52
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnowball::
	setalpha 12, 8
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 488 @ orb WHITE
	createvisualtask AnimTask_TmFx, 5, 489 @ puffs WHITE
	delay 84
	playsewithpan SE_M_ROCK_THROW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 490 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 491 @ flakes ICE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 14, 56
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(26, 27, 29)
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlacialPulse::
	setalpha 12, 8
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 492 @ orb WHITE
	delay 44
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 493 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 494 @ flakes ICE
	delay 76
	createvisualtask AnimTask_TmFx, 5, 495 @ ring ICE
	playsewithpan SE_M_ICY_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 496 @ crystal ICE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 64
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHibernate::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 4, 13)
	playsewithpan SE_M_SNORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 497 @ flakes WHITE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 140
	delay 40
	createvisualtask AnimTask_TmFx, 5, 498 @ moon GOLD
	delay 40
	playsewithpan SE_M_YAWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 499 @ orb WHITE
	delay 32
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 356 @ stars TEAL
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonLance::
	setalpha 12, 8
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 500 @ dragon DRAGON
	delay 56
	createvisualtask AnimTask_TmFx, 5, 501 @ lance PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 502 @ flames DRAGON
	delay 40
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 503 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWyvernGale::
	setalpha 12, 8
	playsewithpan SE_M_TWISTER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 504 @ wing DRAGON
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 16, 80
	delay 32
	createvisualtask AnimTask_TmFx, 5, 505 @ vortex DRAGON
	createvisualtask AnimTask_TmFx, 5, 506 @ flames DRAGON
	delay 92
	playsewithpan SE_M_GUST2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 72
	createvisualtask AnimTask_TmFx, 5, 507 @ flames DRAGON
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWyrmBite::
	setalpha 12, 8
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 508 @ dragon DRAGON
	delay 40
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 509 @ jaw WHITE
	createvisualtask AnimTask_TmFx, 5, 510 @ jaw WHITE
	delay 28
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 511 @ impact DRAGON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 503 @ flames DRAGON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 48
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrakeDive::
	setalpha 12, 8
	playsewithpan SE_M_FLY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 192
	createvisualtask AnimTask_TmFx, 5, 512 @ flames DRAGON
	delay 92
	createvisualtask AnimTask_TmFx, 5, 513 @ dragon DRAGON
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_TARGET
	delay 36
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 30
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 514 @ shock DRAGON
	createvisualtask AnimTask_TmFx, 5, 515 @ flames DRAGON
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRiftPulse::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	playsewithpan SE_M_TELEPORT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 516 @ orb DARK
	createvisualtask AnimTask_TmFx, 5, 517 @ ring DRAGON
	delay 52
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 518 @ shards DRAGON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 60, 75
	delay 76
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(26, 28, 31)
	createvisualtask AnimTask_TmFx, 5, 519 @ shock DRAGON
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 48
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonDash::
	setalpha 12, 8
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 128
	createvisualtask AnimTask_TmFx, 5, 520 @ dragon DRAGON
	createvisualtask AnimTask_TmFx, 5, 521 @ flames DRAGON
	delay 56
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 522 @ ring DRAGON
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPrimalBreath::
	setalpha 12, 8
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 50, 88
	createvisualtask AnimTask_TmFx, 5, 523 @ glyphs GOLD
	delay 64
	playsewithpan SE_M_FLAMETHROWER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 524 @ flames DRAGON
	createvisualtask AnimTask_TmFx, 5, 525 @ orb PSYCHIC
	delay 72
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 68
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	createvisualtask AnimTask_TmFx, 5, 526 @ glyphs GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonPride::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 4, 13)
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 527 @ dragon DRAGON
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 70, 128
	delay 48
	createvisualtask AnimTask_TmFx, 5, 528 @ ring GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 40
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 529 @ flames DRAGON
	delay 80
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShiv::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 3, 4)
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 30, 52
	delay 12
	createvisualtask AnimTask_TmFx, 5, 530 @ sword STEEL
	delay 16
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 531 @ cross RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 40
	createvisualtask AnimTask_TmFx, 5, 532 @ drops RED
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBackStab::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 160
	delay 52
	createvisualtask AnimTask_TmFx, 5, 533 @ eye RED
	delay 36
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 534 @ sword STEEL
	delay 24
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 536 @ slash RED
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmExtortion::
	setalpha 12, 8
	playsewithpan SE_M_SWAGGER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 537 @ hand DARK
	delay 40
	playsewithpan SE_M_BIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	delay 40
	playsewithpan SE_M_PAY_DAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 538 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 539 @ stars GOLD
	delay 96
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmokeBomb::
	setalpha 12, 8
	playsewithpan SE_M_VITAL_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 540 @ orb DARK
	delay 56
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 541 @ cross GOLD
	createvisualtask AnimTask_TmFx, 5, 542 @ cloud DARK
	createvisualtask AnimTask_TmFx, 5, 543 @ puffs DARK
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 120
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 60
	delay 88
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRend::
	setalpha 12, 8
	playsewithpan SE_M_SCRATCH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 72
	delay 36
	createvisualtask AnimTask_TmFx, 5, 544 @ claw RED
	delay 18
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 545 @ claw DARK
	delay 16
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 546 @ shards DARK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNightfall::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 14, RGB(4, 3, 4)
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 547 @ moon RED
	delay 68
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 548 @ orb DARK
	createvisualtask AnimTask_TmFx, 5, 549 @ stars GHOST
	delay 88
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 550 @ shock DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 68
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(10, 8, 11)
	delay 64
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 14, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLurk::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 3, 4)
	playsewithpan SE_M_FAINT_ATTACK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 551 @ cloud DARK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 22, 160
	delay 60
	createvisualtask AnimTask_TmFx, 5, 552 @ eye RED
	createvisualtask AnimTask_TmFx, 5, 553 @ eye RED
	playsewithpan SE_M_LEER, SOUND_PAN_ATTACKER
	delay 52
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 554 @ flames DARK
	delay 56
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPixiePierce::
	setalpha 12, 8
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 555 @ stars GOLD
	delay 44
	playsewithpan SE_M_RAZOR_WIND2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 556 @ sword FAIRY
	createvisualtask AnimTask_TmFx, 5, 557 @ stars GOLD
	delay 36
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 558 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 559 @ stars GOLD
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlimmer::
	setalpha 12, 8
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 560 @ cross WHITE
	delay 10
	createvisualtask AnimTask_TmFx, 5, 561 @ cross WHITE
	delay 10
	createvisualtask AnimTask_TmFx, 5, 562 @ cross WHITE
	delay 10
	createvisualtask AnimTask_TmFx, 5, 563 @ cross WHITE
	delay 10
	playsewithpan SE_M_SWIFT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 564 @ stars GOLD
	delay 72
	createvisualtask AnimTask_TmFx, 5, 565 @ cross WHITE
	delay 12
	createvisualtask AnimTask_TmFx, 5, 566 @ cross WHITE
	delay 12
	createvisualtask AnimTask_TmFx, 5, 567 @ cross WHITE
	delay 12
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 52
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCharmStrike::
	setalpha 12, 8
	playsewithpan SE_M_CHARM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 10, 63
	createvisualtask AnimTask_TmFx, 5, 568 @ hearts FAIRY
	delay 64
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 60
	delay 28
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 569 @ hand FAIRY
	delay 16
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 570 @ hearts FAIRY
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStarfall::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 4, 13)
	playsewithpan SE_M_SWIFT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 571 @ bigstar GOLD
	createvisualtask AnimTask_TmFx, 5, 572 @ stars FAIRY
	delay 60
	playsewithpan SE_M_PAY_DAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 573 @ cross WHITE
	delay 18
	playsewithpan SE_M_PAY_DAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 574 @ cross WHITE
	delay 18
	playsewithpan SE_M_PAY_DAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 575 @ cross WHITE
	delay 18
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 52
	createvisualtask AnimTask_TmFx, 5, 576 @ stars GOLD
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSugarRush::
	setalpha 12, 8
	playsewithpan SE_M_CHARM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 31
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 112
	createvisualtask AnimTask_TmFx, 5, 577 @ dots WHITE
	createvisualtask AnimTask_TmFx, 5, 578 @ petals FAIRY
	delay 48
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 579 @ hearts RED
	createvisualtask AnimTask_TmFx, 5, 580 @ dots GOLD
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPurifyPulse::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 581 @ orb WHITE
	createvisualtask AnimTask_TmFx, 5, 582 @ feathers WHITE
	delay 56
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 583 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 584 @ orb FAIRY
	delay 76
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 585 @ pillar WHITE
	createvisualtask AnimTask_TmFx, 5, 586 @ stars FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFaeFang::
	setalpha 12, 8
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 587 @ petals FAIRY
	delay 32
	createvisualtask AnimTask_TmFx, 5, 588 @ jaw FAIRY
	createvisualtask AnimTask_TmFx, 5, 589 @ jaw FAIRY
	delay 32
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_M_SWIFT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 590 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 591 @ petals FAIRY
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlessing::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(12, 9, 2)
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 592 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 593 @ pillar GOLD
	delay 40
	createvisualtask AnimTask_TmFx, 5, 594 @ feathers WHITE
	delay 60
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 595 @ hearts FAIRY
	delay 92
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBeatDrop::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 3, 4)
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 596 @ disc SOUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 8, 80
	delay 72
	createvisualtask AnimTask_TmFx, 5, 597 @ disc SOUND
	delay 32
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 24
	createvisualtask AnimTask_TmFx, 5, 598 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 599 @ bars SOUND
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 52
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrumRoll::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 600 @ drum RED
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 601 @ baton GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 602 @ ring SOUND
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 603 @ baton GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 604 @ ring SOUND
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 605 @ baton GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 606 @ ring SOUND
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 607 @ baton GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 608 @ ring SOUND
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 609 @ baton GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 610 @ ring SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 44
	createvisualtask AnimTask_TmFx, 5, 611 @ notes SOUND
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBassSlam::
	setalpha 12, 8
	playsewithpan SE_M_STRENGTH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 612 @ guitar SOUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 24, 100
	delay 64
	createvisualtask AnimTask_TmFx, 5, 613 @ guitar SOUND
	delay 28
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 30
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 72
	createvisualtask AnimTask_TmFx, 5, 614 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 615 @ notes SOUND
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRhythmStrike::
	setalpha 12, 8
	playsewithpan SE_M_DIZZY_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 616 @ fist TEAL
	delay 18
	createvisualtask AnimTask_TmFx, 5, 617 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 618 @ notes TEAL
	delay 14
	playsewithpan SE_M_DIZZY_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 619 @ fist SOUND
	delay 18
	createvisualtask AnimTask_TmFx, 5, 620 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 621 @ notes SOUND
	delay 14
	playsewithpan SE_M_DIZZY_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 622 @ fist GOLD
	delay 18
	createvisualtask AnimTask_TmFx, 5, 623 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 624 @ notes GOLD
	delay 14
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 40
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTempoDash::
	setalpha 12, 8
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 625 @ baton SOUND
	delay 24
	createvisualtask AnimTask_TmFx, 5, 626 @ baton SOUND
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 112
	createvisualtask AnimTask_TmFx, 5, 627 @ notes SOUND
	createvisualtask AnimTask_TmFx, 5, 628 @ staff SOUND
	delay 48
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCymbalCrash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 36, 80
	delay 20
	createvisualtask AnimTask_TmFx, 5, 629 @ cymbal GOLD
	createvisualtask AnimTask_TmFx, 5, 630 @ cymbal GOLD
	delay 36
	playsewithpan SE_TM_TOTEM_SHATTER, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 631 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 632 @ sparks GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 68
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnareHit::
	setalpha 12, 8
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 633 @ baton GROUND
	delay 32
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 634 @ impact WHITE
	createvisualtask AnimTask_TmFx, 5, 635 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 636 @ dots WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 44
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStompBeat::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 14, 44
	delay 28
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 10
	createvisualtask AnimTask_TmFx, 5, 637 @ ring TEAL
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 20, 44
	delay 28
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 10
	createvisualtask AnimTask_TmFx, 5, 638 @ ring GOLD
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 26, 44
	delay 28
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 10
	createvisualtask AnimTask_TmFx, 5, 639 @ ring SOUND
	delay 16
	createvisualtask AnimTask_TmFx, 5, 640 @ foot SOUND
	delay 16
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 641 @ notes SOUND
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEncoreKick::
	setalpha 12, 8
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 18, 48
	delay 24
	playsewithpan SE_M_JUMP_KICK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 642 @ foot TEAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 643 @ impact GOLD
	createvisualtask AnimTask_TmFx, 5, 644 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 28
	delay 32
	playsewithpan SE_M_JUMP_KICK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 645 @ foot SOUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 646 @ impact GOLD
	createvisualtask AnimTask_TmFx, 5, 647 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 28
	delay 32
	createvisualtask AnimTask_TmFx, 5, 648 @ cross WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSonicPunch::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 649 @ ring SOUND
	delay 44
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 60
	createvisualtask AnimTask_TmFx, 5, 650 @ fist SOUND
	createvisualtask AnimTask_TmFx, 5, 651 @ wave SOUND
	delay 28
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 652 @ ring SOUND
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 653 @ impact TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFeedback::
	setalpha 12, 8
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 654 @ speaker RED
	createvisualtask AnimTask_TmFx, 5, 655 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 72
	delay 68
	playsewithpan SE_M_HYPER_BEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 656 @ wave RED
	delay 44
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 1
	createvisualtask AnimTask_TmFx, 5, 657 @ sparks ELECTRIC
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMoshPit::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 3, 4)
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 6, 27
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 36
	delay 18
	playsewithpan SE_M_MEGA_KICK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 658 @ impact RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 18
	delay 20
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 36
	delay 18
	playsewithpan SE_M_STRENGTH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 659 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 18
	delay 20
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 36
	delay 18
	playsewithpan SE_M_MEGA_KICK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 660 @ impact SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 18
	delay 20
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 36
	delay 18
	playsewithpan SE_M_STRENGTH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 661 @ impact TEAL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 8
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 18
	delay 20
	createvisualtask AnimTask_TmFx, 5, 662 @ notes SOUND
	createvisualtask AnimTask_TmFx, 5, 663 @ puffs NORMAL
	delay 52
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAmpSmash::
	setalpha 12, 8
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 664 @ speaker DARK
	createvisualtask AnimTask_TmFx, 5, 665 @ sparks ELECTRIC
	delay 68
	createvisualtask AnimTask_TmFx, 5, 666 @ speaker DARK
	delay 54
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 22
	createvisualtask AnimTask_TmFx, 5, 667 @ shards DARK
	createvisualtask AnimTask_TmFx, 5, 668 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 669 @ wave SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 160, 68
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFortissimo::
	setalpha 12, 8
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 60, 53
	createvisualtask AnimTask_TmFx, 5, 670 @ shock TEAL
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 671 @ shock SOUND
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 672 @ shock RED
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 64
	delay 28
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(23, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 673 @ impact RED
	createvisualtask AnimTask_TmFx, 5, 674 @ shock TEAL
	createvisualtask AnimTask_TmFx, 5, 675 @ notes SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 24, 72
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 24
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTuningFork::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 676 @ fork STEEL
	createvisualtask AnimTask_TmFx, 5, 677 @ ring TEAL
	delay 48
	createvisualtask AnimTask_TmFx, 5, 678 @ fork STEEL
	playsewithpan SE_M_HORN_ATTACK, SOUND_PAN_TARGET
	delay 30
	createvisualtask AnimTask_TmFx, 5, 679 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 1
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBatonStrike::
	setalpha 12, 8
	playsewithpan SE_M_BATON_PASS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 680 @ baton WHITE
	delay 20
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 681 @ slash GOLD
	createvisualtask AnimTask_TmFx, 5, 682 @ notes SOUND
	createvisualtask AnimTask_TmFx, 5, 683 @ baton WHITE
	delay 20
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 684 @ slash GOLD
	createvisualtask AnimTask_TmFx, 5, 685 @ notes SOUND
	createvisualtask AnimTask_TmFx, 5, 686 @ baton WHITE
	delay 20
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 687 @ slash GOLD
	createvisualtask AnimTask_TmFx, 5, 688 @ notes SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 48
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMetalRiff::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(11, 1, 2)
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 689 @ guitar STEEL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 12, 96
	createvisualtask AnimTask_TmFx, 5, 690 @ bolt ELECTRIC
	delay 32
	createvisualtask AnimTask_TmFx, 5, 691 @ bolt ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 692 @ slash STEEL
	playsewithpan SE_M_METRONOME, SOUND_PAN_TARGET
	delay 68
	playsewithpan SE_M_CUT, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 693 @ sparks GOLD
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeadbang::
	setalpha 12, 8
	playsewithpan SE_M_SWAGGER2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 30, 52
	createvisualtask AnimTask_TmFx, 5, 694 @ notes SOUND
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 40, 31
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 56
	delay 30
	playsewithpan SE_M_HEADBUTT, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 18
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 695 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 696 @ stars GOLD
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBreakdance::
	setalpha 12, 8
	playsewithpan SE_M_TEETER_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 697 @ disc SOUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 112
	createvisualtask AnimTask_TmFx, 5, 698 @ notes TEAL
	delay 92
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 699 @ foot GOLD
	delay 36
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 700 @ impact SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 48
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStageDive::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 701 @ pillar GOLD
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 180
	delay 96
	createvisualtask AnimTask_TmFx, 5, 702 @ shock DARK
	delay 36
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 240, 72
	createvisualtask AnimTask_TmFx, 5, 703 @ hand TEAL
	createvisualtask AnimTask_TmFx, 5, 704 @ notes SOUND
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSlapBass::
	setalpha 12, 8
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 705 @ hand NORMAL
	delay 18
	createvisualtask AnimTask_TmFx, 5, 706 @ staff TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 18
	delay 14
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 707 @ hand NORMAL
	delay 18
	createvisualtask AnimTask_TmFx, 5, 708 @ staff GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, -8, 18
	delay 14
	playsewithpan SE_M_DOUBLE_SLAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 709 @ hand NORMAL
	delay 18
	createvisualtask AnimTask_TmFx, 5, 710 @ staff SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 18
	delay 14
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 711 @ shock SOUND
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEchoFang::
	setalpha 12, 8
	playsewithpan SE_M_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 712 @ jaw SOUND
	createvisualtask AnimTask_TmFx, 5, 713 @ jaw SOUND
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 714 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 20
	delay 12
	createvisualtask AnimTask_TmFx, 5, 715 @ jaw TEAL
	createvisualtask AnimTask_TmFx, 5, 716 @ jaw TEAL
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 717 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 20
	delay 12
	createvisualtask AnimTask_TmFx, 5, 718 @ jaw WHITE
	createvisualtask AnimTask_TmFx, 5, 719 @ jaw WHITE
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 720 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 20
	delay 12
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKettleDrum::
	setalpha 12, 8
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 721 @ drum GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 26, 60
	delay 52
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 8, 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 255, 92
	createvisualtask AnimTask_TmFx, 5, 722 @ ring RED
	delay 20
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 723 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 724 @ puffs GROUND
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTapDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 14, 112
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 725 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 726 @ stars GOLD
	delay 6
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 727 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 728 @ stars GOLD
	delay 6
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 729 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 730 @ stars GOLD
	delay 6
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 731 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 732 @ stars GOLD
	delay 6
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 733 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 734 @ stars GOLD
	delay 6
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 735 @ foot GOLD
	delay 12
	createvisualtask AnimTask_TmFx, 5, 736 @ stars GOLD
	delay 6
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 737 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 40
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGongBash::
	setalpha 12, 8
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 738 @ gong GOLD
	delay 72
	createvisualtask AnimTask_TmFx, 5, 739 @ baton RED
	delay 22
	playsewithpan SE_TM_TOTEM_SHATTER, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 30
	createvisualtask AnimTask_TmFx, 5, 740 @ ring GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 88
	delay 92
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEchoKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 741 @ foot SOUND
	delay 12
	createvisualtask AnimTask_TmFx, 5, 742 @ foot TEAL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 743 @ foot WHITE
	delay 12
	playsewithpan SE_M_JUMP_KICK, SOUND_PAN_TARGET
	delay 4
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 744 @ ring SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 10, 16
	delay 18
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 745 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 7, 16
	delay 18
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 746 @ ring WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 4, 16
	delay 18
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockOut::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 747 @ guitar RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 20, 132
	createvisualtask AnimTask_TmFx, 5, 748 @ flames FIRE
	delay 40
	createvisualtask AnimTask_TmFx, 5, 749 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 18
	delay 22
	createvisualtask AnimTask_TmFx, 5, 750 @ bolt ELECTRIC
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 18
	delay 22
	createvisualtask AnimTask_TmFx, 5, 751 @ bolt ELECTRIC
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 18
	delay 22
	createvisualtask AnimTask_TmFx, 5, 752 @ bolt ELECTRIC
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 18
	delay 22
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 7, 34
	createvisualtask AnimTask_TmFx, 5, 753 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 754 @ notes SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 26, 72
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDownbeat::
	setalpha 12, 8
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 755 @ baton WHITE
	delay 40
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 756 @ notes SOUND
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 170, 1
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 16
	createvisualtask AnimTask_TmFx, 5, 757 @ ring TEAL
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBellStrike::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 758 @ bell GOLD
	playsewithpan SE_M_STRENGTH, SOUND_PAN_TARGET
	delay 40
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 759 @ bell GOLD
	createvisualtask AnimTask_TmFx, 5, 760 @ ring WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 20
	delay 22
	createvisualtask AnimTask_TmFx, 5, 761 @ bell GOLD
	createvisualtask AnimTask_TmFx, 5, 762 @ ring WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 20
	delay 22
	createvisualtask AnimTask_TmFx, 5, 763 @ bell GOLD
	createvisualtask AnimTask_TmFx, 5, 764 @ ring WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 20
	delay 22
	createvisualtask AnimTask_TmFx, 5, 765 @ notes SOUND
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMicDrop::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 766 @ pillar WHITE
	createvisualtask AnimTask_TmFx, 5, 767 @ mic SOUND
	delay 68
	playsewithpan SE_M_VITAL_THROW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 768 @ mic SOUND
	delay 44
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 7, 36
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 240, 80
	createvisualtask AnimTask_TmFx, 5, 769 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 770 @ stars GOLD
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoundWave::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 30, 60
	createvisualtask AnimTask_TmFx, 5, 771 @ wave SOUND
	delay 76
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 72
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 772 @ ring SOUND
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShriekBeam::
	setalpha 12, 8
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 773 @ wave RED
	delay 36
	createvisualtask AnimTask_TmFx, 5, 774 @ beam SOUND
	createvisualtask AnimTask_TmFx, 5, 775 @ wave RED
	playsewithpan SE_M_HYPER_BEAM2, SOUND_PAN_TARGET
	delay 48
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 68
	createvisualtask AnimTask_TmFx, 5, 776 @ impact RED
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerChord::
	setalpha 12, 8
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 777 @ guitar RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 14, 80
	delay 20
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 778 @ bolt ELECTRIC
	delay 16
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 779 @ bolt SOUND
	delay 16
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 780 @ bolt RED
	delay 16
	delay 20
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 781 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 782 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 783 @ notes SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 56
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEchoHex::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 3, 10)
	playsewithpan SE_M_PERISH_SONG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 784 @ sigil GHOST
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmFx, 5, 785 @ sigil SOUND
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmFx, 5, 786 @ sigil TEAL
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmFx, 5, 787 @ notes GHOST
	delay 56
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 56
	createvisualtask AnimTask_TmFx, 5, 788 @ skull GHOST
	delay 56
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmResonance::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 789 @ ring TEAL
	delay 36
	createvisualtask AnimTask_TmFx, 5, 790 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 1, 39
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 31
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	delay 32
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 36
	playsewithpan SE_TM_TOTEM_SHATTER, SOUND_PAN_TARGET
	delay 24
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(28, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 791 @ shards TEAL
	createvisualtask AnimTask_TmFx, 5, 792 @ cross WHITE
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStaticHum::
	setalpha 12, 8
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 793 @ speaker DARK
	createvisualtask AnimTask_TmFx, 5, 794 @ staff SOUND
	createvisualtask AnimTask_TmFx, 5, 795 @ sparks ELECTRIC
	delay 88
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 80
	createvisualtask AnimTask_TmFx, 5, 796 @ sparks ELECTRIC
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_TARGET
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSirenSong::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(2, 7, 12)
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 797 @ notes FAIRY
	createvisualtask AnimTask_TmFx, 5, 798 @ staff TEAL
	delay 80
	createvisualtask AnimTask_TmFx, 5, 799 @ bubbles WATER
	playsewithpan SE_M_WHIRLPOOL, SOUND_PAN_TARGET
	delay 40
	createvisualtask AnimTask_TmFx, 5, 800 @ surge WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 12, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	delay 76
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSonicBurst::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -4, 18
	createvisualtask AnimTask_TmFx, 5, 801 @ wave TEAL
	delay 22
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -4, 18
	createvisualtask AnimTask_TmFx, 5, 802 @ wave SOUND
	delay 22
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -4, 18
	createvisualtask AnimTask_TmFx, 5, 803 @ wave GOLD
	delay 22
	delay 16
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 804 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 805 @ dots TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 18
	delay 20
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 806 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 807 @ dots TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 18
	delay 20
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 808 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 809 @ dots TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 18
	delay 20
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBassBoost::
	setalpha 12, 8
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 810 @ speaker DARK
	createvisualtask AnimTask_TmFx, 5, 811 @ speaker DARK
	delay 28
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 812 @ shock SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 10
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 40, 24
	delay 26
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 813 @ shock SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 10
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 40, 24
	delay 26
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 814 @ shock SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 10
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 40, 24
	delay 26
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 140, 56
	createvisualtask AnimTask_TmFx, 5, 815 @ bars SOUND
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrescendo::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 816 @ staff SOUND
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 817 @ ring TEAL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 14, 24
	delay 26
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 818 @ ring GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 30, 24
	delay 26
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 819 @ ring GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 46, 24
	delay 26
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 820 @ ring RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 62, 24
	delay 26
	delay 32
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 34
	createvisualtask AnimTask_TmFx, 5, 821 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 822 @ notes GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 24, 80
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDeathMetal::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(11, 1, 2)
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 823 @ skull RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 22, 88
	createvisualtask AnimTask_TmFx, 5, 824 @ flames FIRE
	delay 68
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 825 @ skull DARK
	createvisualtask AnimTask_TmFx, 5, 826 @ slash RED
	delay 76
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 827 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 828 @ shock DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 52
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlueNote::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 4, 13)
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 829 @ notes WATER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 830 @ orb WATER
	createvisualtask AnimTask_TmFx, 5, 831 @ notes WATER
	delay 84
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 832 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 833 @ drops WATER
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 10, 68
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmUltrasound::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 834 @ ring WHITE
	delay 68
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 80
	createvisualtask AnimTask_TmFx, 5, 835 @ ring TEAL
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(26, 27, 29)
	delay 40
	createvisualtask AnimTask_TmFx, 5, 836 @ cross WHITE
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoundSpear::
	setalpha 12, 8
	playsewithpan SE_M_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 837 @ notes SOUND
	delay 52
	createvisualtask AnimTask_TmFx, 5, 838 @ lance TEAL
	delay 36
	playsewithpan SE_M_RAZOR_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 839 @ lance TEAL
	createvisualtask AnimTask_TmFx, 5, 840 @ ring SOUND
	delay 30
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 841 @ ring SOUND
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChorus::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 842 @ staff FAIRY
	createvisualtask AnimTask_TmFx, 5, 843 @ notes FAIRY
	delay 14
	createvisualtask AnimTask_TmFx, 5, 844 @ staff GOLD
	createvisualtask AnimTask_TmFx, 5, 845 @ notes GOLD
	delay 14
	createvisualtask AnimTask_TmFx, 5, 846 @ staff TEAL
	createvisualtask AnimTask_TmFx, 5, 847 @ notes TEAL
	delay 14
	delay 68
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 72
	createvisualtask AnimTask_TmFx, 5, 848 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 849 @ notes TEAL
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEchoChamber::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(4, 3, 4)
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 850 @ wave TEAL
	delay 44
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 851 @ wave TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, -8, 20
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 852 @ wave SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 20
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 853 @ wave TEAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, -8, 20
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 854 @ wave SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 8, 20
	delay 24
	createvisualtask AnimTask_TmFx, 5, 855 @ ring TEAL
	delay 44
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWhiteNoise::
	setalpha 12, 8
	playsewithpan SE_M_SANDSTORM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 856 @ shards WHITE
	createvisualtask AnimTask_TmFx, 5, 857 @ dots WHITE
	delay 28
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 32
	createvisualtask AnimTask_TmFx, 5, 858 @ bars DARK
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAirHorn::
	setalpha 12, 8
	playsewithpan SE_M_SWAGGER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 859 @ horn RED
	delay 44
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -10, 68
	createvisualtask AnimTask_TmFx, 5, 860 @ wave GOLD
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 40, 88
	createvisualtask AnimTask_TmFx, 5, 861 @ puffs WHITE
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFadeOut::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 862 @ ring SOUND
	delay 16
	createvisualtask AnimTask_TmFx, 5, 863 @ ring TEAL
	delay 16
	createvisualtask AnimTask_TmFx, 5, 864 @ ring WHITE
	delay 16
	createvisualtask AnimTask_TmFx, 5, 865 @ ring DARK
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 140
	createvisualtask AnimTask_TmFx, 5, 866 @ notes SOUND
	delay 20
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 1
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 867 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 88
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDistortion::
	setalpha 12, 8
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 868 @ staff SOUND
	createvisualtask AnimTask_TmFx, 5, 869 @ sparks RED
	delay 76
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 22
	createvisualtask AnimTask_TmFx, 5, 870 @ ring RED
	delay 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 22
	createvisualtask AnimTask_TmFx, 5, 871 @ ring TEAL
	delay 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 22
	createvisualtask AnimTask_TmFx, 5, 872 @ ring SOUND
	delay 24
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBallad::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(4, 4, 13)
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 873 @ moon GOLD
	createvisualtask AnimTask_TmFx, 5, 874 @ staff WHITE
	delay 28
	createvisualtask AnimTask_TmFx, 5, 875 @ notes FAIRY
	createvisualtask AnimTask_TmFx, 5, 876 @ petals WHITE
	delay 108
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 80
	createvisualtask AnimTask_TmFx, 5, 877 @ hearts FAIRY
	delay 80
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRequiem::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 3, 4)
	playsewithpan SE_M_PERISH_SONG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 878 @ bell DARK
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_TARGET
	delay 40
	createvisualtask AnimTask_TmFx, 5, 879 @ bell DARK
	createvisualtask AnimTask_TmFx, 5, 880 @ notes GHOST
	delay 60
	createvisualtask AnimTask_TmFx, 5, 881 @ cloud GHOST
	createvisualtask AnimTask_TmFx, 5, 882 @ hand GHOST
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_TARGET
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 18, 80
	createvisualtask AnimTask_TmFx, 5, 883 @ skull WHITE
	delay 80
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAria::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 884 @ pillar WHITE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 30, 100
	delay 40
	createvisualtask AnimTask_TmFx, 5, 885 @ bubbles TEAL
	createvisualtask AnimTask_TmFx, 5, 886 @ notes FAIRY
	delay 92
	playsewithpan SE_M_BUBBLE3, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 887 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 888 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 889 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSubwoofer::
	setalpha 12, 8
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 890 @ speaker DARK
	delay 52
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 12, 28
	createvisualtask AnimTask_TmFx, 5, 891 @ ring TEAL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 12
	delay 30
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 22, 28
	createvisualtask AnimTask_TmFx, 5, 892 @ ring SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 12
	delay 30
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 32, 28
	createvisualtask AnimTask_TmFx, 5, 893 @ ring RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 12
	delay 30
	createvisualtask AnimTask_TmFx, 5, 894 @ rocks ROCK
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTreble::
	setalpha 12, 8
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 895 @ notes TEAL
	delay 32
	playsewithpan SE_M_METRONOME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 896 @ cross WHITE
	delay 10
	playsewithpan SE_M_METRONOME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 897 @ cross WHITE
	delay 10
	playsewithpan SE_M_METRONOME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 898 @ cross WHITE
	delay 10
	playsewithpan SE_M_METRONOME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 899 @ cross WHITE
	delay 10
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 36
	createvisualtask AnimTask_TmFx, 5, 900 @ ring TEAL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHymn::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(12, 9, 2)
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 901 @ sun GOLD
	createvisualtask AnimTask_TmFx, 5, 902 @ feathers WHITE
	delay 68
	playsewithpan SE_M_MORNING_SUN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 903 @ notes GOLD
	createvisualtask AnimTask_TmFx, 5, 904 @ orb GOLD
	delay 72
	createvisualtask AnimTask_TmFx, 5, 905 @ pillar GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 68
	delay 76
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBansheeWail::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(5, 3, 10)
	playsewithpan SE_M_PERISH_SONG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 906 @ skull WHITE
	delay 56
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 907 @ wave GHOST
	createvisualtask AnimTask_TmFx, 5, 908 @ flames TEAL
	delay 76
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 68
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 909 @ skull WHITE
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJamming::
	setalpha 12, 8
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 910 @ phones RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 10, 92
	createvisualtask AnimTask_TmFx, 5, 911 @ disc DARK
	createvisualtask AnimTask_TmFx, 5, 912 @ notes GOLD
	delay 76
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 913 @ mute RED
	createvisualtask AnimTask_TmFx, 5, 914 @ sparks SOUND
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLament::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 3, 4)
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 915 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 916 @ notes GHOST
	delay 96
	createvisualtask AnimTask_TmFx, 5, 917 @ cloud DARK
	createvisualtask AnimTask_TmFx, 5, 918 @ drops WATER
	playsewithpan SE_M_RAIN_DANCE, SOUND_PAN_TARGET
	delay 32
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 12, 80
	delay 76
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBigFinale::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 3, 4)
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 919 @ pillar RED
	createvisualtask AnimTask_TmFx, 5, 920 @ pillar WATER
	createvisualtask AnimTask_TmFx, 5, 921 @ notes SOUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 60, 100
	delay 92
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 922 @ orb GOLD
	delay 54
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 9, 46
	createvisualtask AnimTask_TmFx, 5, 923 @ stars RED
	createvisualtask AnimTask_TmFx, 5, 924 @ shock RED
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 925 @ stars TEAL
	createvisualtask AnimTask_TmFx, 5, 926 @ shock TEAL
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmFx, 5, 927 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 928 @ shock GOLD
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 18
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 28, 80
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEarworm::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 929 @ notes SOUND
	delay 96
	playsewithpan SE_M_CONFUSE_RAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 930 @ notes ACID
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 12, 100
	delay 100
	createvisualtask AnimTask_TmFx, 5, 931 @ phones ACID
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTinnitus::
	setalpha 12, 8
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 932 @ ring WHITE
	delay 40
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 933 @ beam RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=11, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 1, 100
	delay 60
	createvisualtask AnimTask_TmFx, 5, 934 @ sparks RED
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStaticNoise::
	setalpha 12, 8
	playsewithpan SE_M_THUNDER_WAVE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 935 @ bars TEAL
	createvisualtask AnimTask_TmFx, 5, 936 @ sparks ELECTRIC
	delay 80
	createvisualtask AnimTask_TmFx, 5, 937 @ shards WHITE
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 68
	delay 68
	playsewithpan SE_M_STAT_DECREASE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 938 @ bars RED
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTuneUp::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 939 @ fork STEEL
	createvisualtask AnimTask_TmFx, 5, 940 @ ring TEAL
	delay 60
	createvisualtask AnimTask_TmFx, 5, 941 @ staff SOUND
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	delay 36
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 942 @ notes GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoundcheck::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 943 @ speaker DARK
	createvisualtask AnimTask_TmFx, 5, 944 @ speaker DARK
	delay 72
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 945 @ wave TEAL
	delay 28
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 946 @ wave TEAL
	delay 28
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 947 @ bars GRASS
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHypeUp::
	setalpha 12, 8
	playsewithpan SE_M_ENCORE2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 18, 36
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 26, 35
	createvisualtask AnimTask_TmFx, 5, 948 @ stars GOLD
	delay 36
	createvisualtask AnimTask_TmFx, 5, 949 @ hand NORMAL
	playsewithpan SE_M_SWAGGER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 60, 88
	createvisualtask AnimTask_TmFx, 5, 950 @ shock RED
	delay 32
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 951 @ flames FIRE
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLullaby::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 4, 13)
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 952 @ moon GOLD
	createvisualtask AnimTask_TmFx, 5, 953 @ notes WHITE
	delay 112
	createvisualtask AnimTask_TmFx, 5, 954 @ stars GOLD
	playsewithpan SE_M_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 60, 100
	blend_color_cycle selector=F_PAL_TARGET, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	delay 100
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHush::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	playsewithpan SE_M_LEER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 955 @ hand WHITE
	delay 48
	playsewithpan SE_M_BIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 956 @ mute WHITE
	createvisualtask AnimTask_TmFx, 5, 957 @ notes SOUND
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	delay 88
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHarmony::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 958 @ notes FAIRY
	createvisualtask AnimTask_TmFx, 5, 959 @ notes GOLD
	delay 80
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 960 @ orb TEAL
	delay 24
	createvisualtask AnimTask_TmFx, 5, 961 @ stars TEAL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(4, 23, 23)
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDuet::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 962 @ notes WATER
	createvisualtask AnimTask_TmFx, 5, 963 @ notes FAIRY
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 120
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 120
	delay 80
	playsewithpan SE_M_ATTRACT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 964 @ bigstar GOLD
	createvisualtask AnimTask_TmFx, 5, 965 @ hearts RED
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMute::
	setalpha 12, 8
	playsewithpan SE_M_LOCK_ON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 966 @ ring RED
	delay 40
	playsewithpan SE_M_SWAGGER2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 967 @ mute RED
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 80, 48
	createvisualtask AnimTask_TmFx, 5, 968 @ notes DARK
	playsewithpan SE_M_STAT_DECREASE, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDeafen::
	setalpha 12, 8
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 969 @ horn STEEL
	delay 40
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 970 @ wave RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 16
	delay 18
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 971 @ wave GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 16
	delay 18
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 972 @ wave RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 16
	delay 18
	playsewithpan SE_M_SCREECH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 973 @ wave GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 16
	delay 18
	playsewithpan SE_M_STAT_DECREASE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 974 @ stars GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBattleCry::
	setalpha 12, 8
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 60, 100
	createvisualtask AnimTask_TmFx, 5, 975 @ shock RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 30
	delay 40
	createvisualtask AnimTask_TmFx, 5, 976 @ sword STEEL
	createvisualtask AnimTask_TmFx, 5, 977 @ sword STEEL
	delay 36
	playsewithpan SE_M_SWORDS_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 978 @ cross WHITE
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 979 @ flames RED
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrone::
	setalpha 12, 8
	playsewithpan SE_M_SNORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 980 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 981 @ dots DARK
	delay 112
	playsewithpan SE_M_SNORE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 10, 100
	createvisualtask AnimTask_TmFx, 5, 982 @ cloud DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(10, 8, 11)
	delay 96
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCacophony::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(4, 3, 4)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 112
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 983 @ wave RED
	createvisualtask AnimTask_TmFx, 5, 984 @ notes RED
	delay 24
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 985 @ wave ACID
	createvisualtask AnimTask_TmFx, 5, 986 @ notes ACID
	delay 24
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 987 @ wave GOLD
	createvisualtask AnimTask_TmFx, 5, 988 @ notes GOLD
	delay 24
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 989 @ wave TEAL
	createvisualtask AnimTask_TmFx, 5, 990 @ notes TEAL
	delay 24
	delay 20
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 14, 72
	createvisualtask AnimTask_TmFx, 5, 991 @ stars GOLD
	delay 76
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMicCheck::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 992 @ mic STEEL
	delay 76
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 993 @ ring RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 6, 20
	delay 24
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 994 @ ring GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 6, 20
	delay 24
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 995 @ ring GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 6, 20
	delay 24
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 996 @ wave TEAL
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSilentNight::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 4, 13)
	playsewithpan SE_M_HAZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 997 @ moon GOLD
	createvisualtask AnimTask_TmFx, 5, 998 @ flakes WHITE
	delay 60
	createvisualtask AnimTask_TmFx, 5, 999 @ cloud WHITE
	delay 48
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1000 @ stars GOLD
	delay 100
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOverture::
	setalpha 12, 8
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1001 @ pillar RED
	createvisualtask AnimTask_TmFx, 5, 1002 @ pillar WATER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1003 @ baton WHITE
	playsewithpan SE_M_METRONOME, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1004 @ staff GOLD
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1005 @ notes SOUND
	delay 40
	playsewithpan SE_M_STAT_INCREASE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1006 @ stars GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoundShield::
	setalpha 12, 8
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1007 @ phones SOUND
	delay 68
	playsewithpan SE_M_BARRIER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1008 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 1009 @ orb TEAL
	delay 32
	createvisualtask AnimTask_TmFx, 5, 1010 @ notes GOLD
	createvisualtask AnimTask_TmFx, 5, 1011 @ cross WHITE
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWallOfSound::
	setalpha 12, 8
	playsewithpan SE_M_BARRIER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1012 @ speaker DARK
	delay 20
	playsewithpan SE_M_BARRIER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1013 @ speaker SOUND
	delay 20
	playsewithpan SE_M_BARRIER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1014 @ speaker TEAL
	delay 20
	delay 40
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1015 @ pillar WHITE
	createvisualtask AnimTask_TmFx, 5, 1016 @ wave SOUND
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmReverb::
	setalpha 12, 8
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1017 @ wave RED
	delay 56
	createvisualtask AnimTask_TmFx, 5, 1018 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 1019 @ cross WHITE
	playsewithpan SE_M_SUPERSONIC, SOUND_PAN_TARGET
	delay 16
	createvisualtask AnimTask_TmFx, 5, 1020 @ wave TEAL
	delay 64
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 6, 68
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1021 @ shock TEAL
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDissonance::
	setalpha 12, 8
	playsewithpan SE_M_SCREECH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1022 @ staff ACID
	createvisualtask AnimTask_TmFx, 5, 1023 @ staff SOUND
	delay 88
	playsewithpan SE_M_UPROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1024 @ notes RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 16, 80
	delay 56
	playsewithpan SE_M_STAT_DECREASE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1025 @ shards ACID
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSerenade::
	setalpha 12, 8
	playsewithpan SE_M_SING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1026 @ guitar GROUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 7, 132
	createvisualtask AnimTask_TmFx, 5, 1027 @ notes GOLD
	createvisualtask AnimTask_TmFx, 5, 1028 @ hearts RED
	delay 112
	playsewithpan SE_M_ATTRACT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1029 @ flower RED
	createvisualtask AnimTask_TmFx, 5, 1030 @ hearts FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 10, 48
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 80
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoothingTone::
	setalpha 12, 8
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1031 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 1032 @ leaves GRASS
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1033 @ bell GOLD
	createvisualtask AnimTask_TmFx, 5, 1034 @ notes FAIRY
	delay 48
	playsewithpan SE_M_MOONLIGHT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1035 @ stars TEAL
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStormStrike::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	playsewithpan SE_M_THUNDERBOLT2, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1036 @ cloud DARK
	createvisualtask AnimTask_TmFx, 5, 1037 @ drops WATER
	delay 52
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_THUNDERBOLT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1038 @ bolt ELECTRIC
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1039 @ bolt WHITE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 24
	createvisualtask AnimTask_TmFx, 5, 1040 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 60
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAuroraRay::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 4, 13)
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1041 @ pillar GRASS
	delay 12
	createvisualtask AnimTask_TmFx, 5, 1042 @ pillar TEAL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 1043 @ pillar PSYCHIC
	delay 12
	delay 36
	playsewithpan SE_M_HYPER_BEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1044 @ beam GRASS
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1045 @ beam WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1046 @ beam PSYCHIC
	delay 4
	delay 56
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 68
	createvisualtask AnimTask_TmFx, 5, 1047 @ stars WHITE
	createvisualtask AnimTask_TmFx, 5, 1048 @ ring TEAL
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(4, 4, 13)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShadowCorona::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 14, RGB(4, 3, 4)
	playsewithpan SE_M_NIGHTMARE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1049 @ sun GOLD
	createvisualtask AnimTask_TmFx, 5, 1050 @ orb DARK
	delay 80
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1051 @ sun GOLD
	createvisualtask AnimTask_TmFx, 5, 1052 @ orb DARK
	delay 58
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(28, 26, 31)
	createvisualtask AnimTask_TmFx, 5, 1053 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1054 @ flames GHOST
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 60
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcidFlood::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(7, 10, 1)
	playsewithpan SE_M_SURF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1055 @ surge ACID
	createvisualtask AnimTask_TmFx, 5, 1056 @ bubbles ACID
	delay 88
	playsewithpan SE_M_TOXIC, SOUND_PAN_TARGET
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(17, 26, 4)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 14, 88
	createvisualtask AnimTask_TmFx, 5, 1057 @ drops ACID
	createvisualtask AnimTask_TmFx, 5, 1058 @ bubbles POISON
	delay 88
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(7, 10, 1)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcidStrike::
	setalpha 12, 8
	playsewithpan SE_M_TOXIC, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(17, 26, 4)
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 68
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1059 @ claw ACID
	playsewithpan SE_M_SCRATCH, SOUND_PAN_TARGET
	delay 16
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1060 @ impact ACID
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1061 @ drops ACID
	playsewithpan SE_M_HAZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1062 @ puffs ACID
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagmaWave::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(11, 1, 2)
	playsewithpan SE_M_EARTHQUAKE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 60
	createvisualtask AnimTask_TmFx, 5, 1063 @ surge FIRE
	createvisualtask AnimTask_TmFx, 5, 1064 @ rocks ROCK
	createvisualtask AnimTask_TmFx, 5, 1065 @ flames FIRE
	delay 84
	playsewithpan SE_M_SACRED_FIRE2, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 301 @ impact FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 1066 @ pillar FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 68
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEmberRush::
	setalpha 12, 8
	playsewithpan SE_M_EMBER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1067 @ dots FIRE
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 68
	createvisualtask AnimTask_TmFx, 5, 1068 @ dots FIRE
	delay 34
	playsewithpan SE_M_FIRE_PUNCH, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1069 @ impact FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1070 @ dots GOLD
	createvisualtask AnimTask_TmFx, 5, 1071 @ flames FIRE
	blend_color_cycle selector=F_PAL_TARGET, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFatebloom::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(3, 9, 3)
	playsewithpan SE_M_PETAL_DANCE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1072 @ flower FAIRY
	createvisualtask AnimTask_TmFx, 5, 1073 @ petals FAIRY
	delay 84
	playsewithpan SE_M_SOLAR_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1074 @ beam FAIRY
	createvisualtask AnimTask_TmFx, 5, 1075 @ petals GRASS
	delay 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1076 @ flower PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1077 @ petals FAIRY
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 64
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmElixirSurge::
	setalpha 12, 8
	playsewithpan SE_M_BUBBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1078 @ bubbles PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1079 @ orb PSYCHIC
	delay 60
	playsewithpan SE_M_BUBBLE_BEAM2, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1080 @ orb PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1081 @ bubbles TEAL
	delay 66
	playsewithpan SE_M_SURF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1082 @ surge TEAL
	createvisualtask AnimTask_TmFx, 5, 1083 @ drops PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 14, 60
	delay 32
	playsewithpan SE_M_ABSORB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1084 @ bubbles GRASS
	delay 68
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 1085 @ stars GRASS
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrandFinale::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 14, RGB(4, 3, 4)
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1086 @ pillar RED
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 10, 18
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1087 @ pillar WATER
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 10, 18
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1088 @ pillar GOLD
	playsewithpan SE_TM_TOTEM_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 10, 18
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1089 @ dragon DRAGON
	playsewithpan SE_M_DRAGON_RAGE, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1090 @ wave TEAL
	createvisualtask AnimTask_TmFx, 5, 1091 @ notes GOLD
	playsewithpan SE_M_HYPER_BEAM, SOUND_PAN_TARGET
	delay 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_M_EXPLOSION, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 9, 50
	createvisualtask AnimTask_TmFx, 5, 1092 @ stars RED
	createvisualtask AnimTask_TmFx, 5, 1093 @ shock RED
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1094 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1095 @ shock GOLD
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1096 @ stars SOUND
	createvisualtask AnimTask_TmFx, 5, 1097 @ shock SOUND
	playsewithpan SE_M_SELF_DESTRUCT, SOUND_PAN_TARGET
	delay 20
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 28, 80
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPound::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1098 @ hand NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1099 @ puffs NORMAL
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoubleSlap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1100 @ hand NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 33
	delay 12
	createvisualtask AnimTask_TmFx, 5, 1102 @ hand NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1104 @ puffs NORMAL
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMegaPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1105 @ sparks GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1106 @ fist GOLD
	createvisualtask AnimTask_TmFx, 5, 1107 @ stars GOLD
	delay 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1108 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1109 @ shock GOLD
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPayDay::
	setalpha 12, 8
	playsewithpan SE_TM_A_COIN, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1110 @ dots GOLD
	delay 56
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1111 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1112 @ stars GOLD
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1113 @ dots GOLD
	delay 44
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmScratch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1114 @ claw NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1115 @ dots NORMAL
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmViseGrip::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1116 @ jaw STEEL
	createvisualtask AnimTask_TmFx, 5, 1117 @ jaw STEEL
	delay 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 35
	delay 12
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1118 @ jaw STEEL
	createvisualtask AnimTask_TmFx, 5, 1119 @ jaw STEEL
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 867 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1120 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGuillotine::
	setalpha 12, 8
	fadetobgfromset BG_GUILLOTINE_OPPONENT, BG_GUILLOTINE_PLAYER, BG_GUILLOTINE_OPPONENT
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1121 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1122 @ cross RED
	delay 40
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1123 @ jaw STEEL
	createvisualtask AnimTask_TmFx, 5, 1124 @ jaw STEEL
	delay 34
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1125 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1126 @ slash RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	createvisualtask AnimTask_TmFx, 5, 1127 @ shards STEEL
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBind::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 140
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 56
	createvisualtask AnimTask_TmFx, 5, 1128 @ puffs NORMAL
	createvisualtask AnimTask_TmFx, 5, 1129 @ ring NORMAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 100, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 27
	delay 28
	createvisualtask AnimTask_TmFx, 5, 1131 @ ring NORMAL
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSlam::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 40, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1132 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1133 @ ring NORMAL
	createvisualtask AnimTask_TmFx, 5, 1134 @ puffs NORMAL
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStomp::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 54, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1135 @ foot NORMAL
	delay 26
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 60
	createvisualtask AnimTask_TmFx, 5, 1133 @ ring NORMAL
	createvisualtask AnimTask_TmFx, 5, 1137 @ rocks ROCK
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMegaKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1138 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1139 @ foot RED
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1140 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1141 @ stars GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHeadbutt::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 20, 31
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1142 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1143 @ impact GOLD
	createvisualtask AnimTask_TmFx, 5, 1144 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHornAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1145 @ lance WHITE
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1146 @ dots WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFuryAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1147 @ lance WHITE
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 31
	delay 10
	createvisualtask AnimTask_TmFx, 5, 1148 @ lance WHITE
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1149 @ dots NORMAL
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHornDrill::
	setalpha 12, 8
	fadetobg BG_DRILL
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 768, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 120
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1150 @ drill NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 15
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 15
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 1151 @ rocks ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 24
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmTackle::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1152 @ puffs NORMAL
	delay 32
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1153 @ puffs NORMAL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBodySlam::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 70, 100
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 56
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 240, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1154 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1155 @ ring NORMAL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 20
	createvisualtask AnimTask_TmFx, 5, 1156 @ puffs NORMAL
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWrap::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1157 @ puffs NORMAL
	createvisualtask AnimTask_TmFx, 5, 1158 @ ring NORMAL
	delay 32
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 90, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1159 @ ring NORMAL
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTakeDown::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 70, 37
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1160 @ puffs NORMAL
	delay 38
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	createvisualtask AnimTask_TmFx, 5, 1161 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -12, 48
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThrash::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 30, 27
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1162 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1163 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 33
	delay 12
	createvisualtask AnimTask_TmFx, 5, 1164 @ foot NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 1166 @ rocks ROCK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoubleEdge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1167 @ sparks WHITE
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 76, 39
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1168 @ stars WHITE
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1169 @ shock WHITE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -16, 52
	createvisualtask AnimTask_TmFx, 5, 1170 @ sparks RED
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTailWhip::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 72
	delay 40
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1171 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1172 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1173 @ bars FLYING
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeer::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1174 @ eye RED
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 1
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1175 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1176 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1177 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockClimb::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1178 @ spike ROCK
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1179 @ claw ROCK
	delay 22
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1180 @ rocks ROCK
	delay 44
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStrength::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 110, 59
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	createvisualtask AnimTask_TmFx, 5, 1181 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 26, 60
	createvisualtask AnimTask_TmFx, 5, 1133 @ ring NORMAL
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCut::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1182 @ slash STEEL
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1183 @ slash STEEL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1184 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSlash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1185 @ slash RED
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1186 @ slash WHITE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1187 @ dots RED
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFalseSwipe::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1188 @ slash WHITE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	delay 16
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1189 @ slash STEEL
	createvisualtask AnimTask_TmFx, 5, 1190 @ cross GOLD
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFurySwipes::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1191 @ claw NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 11
	delay 12
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1192 @ claw NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1193 @ dots NORMAL
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrushClaw::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1194 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1195 @ claw RED
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1196 @ claw WHITE
	createvisualtask AnimTask_TmFx, 5, 1197 @ shards ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDizzyPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1198 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 21
	createvisualtask AnimTask_TmFx, 5, 1199 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1200 @ stars GOLD
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSkullBash::
	choosetwoturnanim TmSkullBash_Turn1, TmSkullBash_Turn2
	end
TmSkullBash_Turn1:
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1201 @ shield STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1203 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1204 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	waitforvisualfinish
	blendoff
	end
TmSkullBash_Turn2:
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 78, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1205 @ puffs STEEL
	delay 38
	createvisualtask AnimTask_TmFx, 5, 1206 @ skull WHITE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1207 @ shock STEEL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 1208 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpikeCannon::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1209 @ spike STEEL
	delay 42
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1210 @ shards STEEL
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConstrict::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1211 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1212 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 1
	createvisualtask AnimTask_TmFx, 5, 1213 @ ring NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBarrage::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1214 @ orb GOLD
	delay 36
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1215 @ puffs NORMAL
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEggBomb::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1216 @ orb WHITE
	createvisualtask AnimTask_TmFx, 5, 1217 @ puffs NORMAL
	delay 52
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1218 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1219 @ impact FIRE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1220 @ shards WHITE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHyperFang::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1221 @ jaw WHITE
	createvisualtask AnimTask_TmFx, 5, 1222 @ jaw WHITE
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1223 @ slash RED
	createvisualtask AnimTask_TmFx, 5, 1224 @ shards WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSuperFang::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1225 @ jaw RED
	createvisualtask AnimTask_TmFx, 5, 1226 @ jaw RED
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(11, 1, 2)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 160, 60
	createvisualtask AnimTask_TmFx, 5, 1227 @ dots RED
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStruggle::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 35
	createvisualtask AnimTask_TmFx, 5, 1228 @ drops WATER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 31
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1229 @ puffs NORMAL
	delay 32
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -10, 48
	createvisualtask AnimTask_TmFx, 5, 1230 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlail::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 34, 39
	createvisualtask AnimTask_TmFx, 5, 1231 @ puffs NORMAL
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1232 @ hand NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1234 @ hand NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1236 @ hand NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1237 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 48
	createvisualtask AnimTask_TmFx, 5, 1238 @ stars GOLD
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmReturn::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1239 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 66, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1240 @ hearts FAIRY
	delay 34
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1241 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 1242 @ shock GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrustration::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1243 @ puffs DARK
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1244 @ fist NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1245 @ fist NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 1
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1246 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1247 @ sparks RED
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRage::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1248 @ puffs RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 35
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1249 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1250 @ sparks RED
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuickAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 38
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1251 @ slash WHITE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1252 @ dots WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmExtremeSpeed::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1253 @ slash WHITE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 7
	delay 8
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1254 @ slash GOLD
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1255 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1256 @ shock WHITE
	createvisualtask AnimTask_TmFx, 5, 1257 @ sparks GOLD
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRapidSpin::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 39
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1258 @ ring NORMAL
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1259 @ puffs NORMAL
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1260 @ vortex WHITE
	delay 22
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCovet::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1261 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 27
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1262 @ hand NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1263 @ stars GOLD
	delay 60
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFacade::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 31
	createvisualtask AnimTask_TmFx, 5, 1228 @ drops WATER
	delay 32
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1264 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1265 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1266 @ sparks RED
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmellingSalts::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1267 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1268 @ hand NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmFx, 5, 1269 @ puffs WHITE
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 52
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEndeavor::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1270 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 47
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 64, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1271 @ puffs NORMAL
	delay 34
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1272 @ ring NORMAL
	createvisualtask AnimTask_TmFx, 5, 1273 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLastResort::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1274 @ stars GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1275 @ stars GOLD
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 80, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1276 @ stars GOLD
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1277 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1278 @ bigstar GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	createvisualtask AnimTask_TmFx, 5, 1279 @ stars GOLD
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFeint::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 52
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmFx, 5, 1280 @ shield STEEL
	delay 12
	createvisualtask AnimTask_TmFx, 5, 1281 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1282 @ shards STEEL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFakeOut::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1283 @ hand NORMAL
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 1284 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmFx, 5, 1285 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 60
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTripleKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1286 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1287 @ sparks FIGHT
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoubleHit::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1288 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 11
	delay 12
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1289 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1290 @ puffs NORMAL
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrushGrip::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(11, 1, 2)
	createvisualtask AnimTask_TmFx, 5, 1291 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1292 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 1
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 23
	createvisualtask AnimTask_TmFx, 5, 1293 @ ring RED
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1125 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1294 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 1295 @ sparks RED
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWringOut::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1296 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1297 @ hand NORMAL
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 31
	playsewithpan SE_TM_A_WEB, SOUND_PAN_TARGET
	delay 32
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 48
	createvisualtask AnimTask_TmFx, 5, 1298 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGigaImpact::
	setalpha 12, 8
	fadetobgfromset BG_GIGA_IMPACT_OPPONENT, BG_GIGA_IMPACT_PLAYER, BG_GIGA_IMPACT_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1299 @ sparks GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 88, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1300 @ flames GOLD
	delay 44
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1301 @ shock GOLD
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1302 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1303 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 1304 @ rocks ROCK
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmChipAway::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1305 @ fist NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1306 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1307 @ fist NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1308 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1309 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 867 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1310 @ shards ROCK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRetaliate::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1311 @ eye GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 66, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1312 @ sparks RED
	delay 32
	createvisualtask AnimTask_TmFx, 5, 1313 @ fist RED
	createvisualtask AnimTask_TmFx, 5, 1314 @ sparks RED
	delay 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1315 @ sparks RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 20
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTailSlap::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1316 @ slash NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1317 @ puffs NORMAL
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeadCharge::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 12, 39
	createvisualtask AnimTask_TmFx, 5, 1231 @ puffs NORMAL
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 82, 39
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1318 @ puffs NORMAL
	delay 40
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	fadetobgfromset BG_GIGA_IMPACT_OPPONENT, BG_GIGA_IMPACT_PLAYER, BG_GIGA_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1319 @ shock NORMAL
	createvisualtask AnimTask_TmFx, 5, 1320 @ puffs NORMAL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -14, 48
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpitUp::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 130, 60
	delay 40
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1321 @ bubbles ACID
	delay 60
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1322 @ bubbles ACID
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHoldBack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 36, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1323 @ fist NORMAL
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1324 @ dots GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMultiAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1325 @ glyphs WHITE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 64, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1326 @ stars WHITE
	delay 32
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1327 @ claw STEEL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1328 @ claw GOLD
	createvisualtask AnimTask_TmFx, 5, 1329 @ shock WHITE
	createvisualtask AnimTask_TmFx, 5, 1330 @ glyphs GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVeeveeVolley::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1331 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1332 @ stars GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 74, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1276 @ stars GOLD
	delay 36
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1333 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 11
	createvisualtask AnimTask_TmFx, 5, 1334 @ stars GOLD
	delay 12
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1336 @ hearts FAIRY
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPopulationBomb::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1337 @ claw NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 5
	delay 6
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1338 @ claw NORMAL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1104 @ puffs NORMAL
	delay 18
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHyperDrill::
	setalpha 12, 8
	fadetobg BG_DRILL
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 768, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 62, 120
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1339 @ drill NORMAL
	delay 16
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 13
	delay 14
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 13
	delay 14
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1340 @ shards STEEL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSelfDestruct::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 100
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1138 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	delay 48
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1341 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1342 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1343 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 1344 @ rocks ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1345 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1346 @ impact FIRE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmExplosion::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 120
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1348 @ flames FIRE
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	delay 68
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1349 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1350 @ ring FIRE
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1351 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1352 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 1353 @ puffs DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 54
	delay 28
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1354 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1355 @ impact FIRE
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1356 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDecorate::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1357 @ petals FAIRY
	delay 44
	createvisualtask AnimTask_TmFx, 5, 1358 @ ring GOLD
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1359 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1360 @ stars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHyperBeam::
	setalpha 12, 8
	fadetobg BG_HYPER_BEAM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1361 @ sparks GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1362 @ orb GOLD
	delay 52
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1363 @ beam GOLD
	delay 6
	createvisualtask AnimTask_TmFx, 5, 1364 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1365 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1366 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 36
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSwift::
	setalpha 12, 8
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1367 @ stars GOLD
	delay 70
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1111 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1368 @ stars GOLD
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTriAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1369 @ sigil GOLD
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1370 @ flames FIRE
	delay 0
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1371 @ sparks ELECTRIC
	delay 0
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1372 @ flakes ICE
	delay 56
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1373 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1374 @ stars WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHiddenPower::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1375 @ orb TEAL
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1376 @ orb TEAL
	delay 60
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1377 @ glyphs TEAL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJudgment::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1378 @ sigil GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1379 @ bigstar GOLD
	delay 44
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1380 @ pillar GOLD
	delay 22
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1302 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1303 @ impact GOLD
	createvisualtask AnimTask_TmFx, 5, 1381 @ stars GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRevelationDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 80
	createvisualtask AnimTask_TmFx, 5, 1382 @ feathers GOLD
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 56
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1383 @ orb GOLD
	delay 60
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1384 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1385 @ feathers GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBloodMoon::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(11, 1, 2)
	createvisualtask AnimTask_TmFx, 5, 1386 @ moon RED
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 68
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1387 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 1388 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1389 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1390 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 1391 @ impact RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	createvisualtask AnimTask_TmFx, 5, 1392 @ sparks RED
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSwordsDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1393 @ sword STEEL
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1394 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1395 @ sparks RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1396 @ cross RED
	delay 40
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWhirlwind::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 6, 60
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1397 @ vortex FLYING
	delay 52
	createvisualtask AnimTask_TmFx, 5, 1398 @ leaves GRASS
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1399 @ vortex FLYING
	delay 26
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 60, 80
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDisable::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1400 @ eye RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 1401 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1402 @ mute RED
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMimic::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1403 @ eye TEAL
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1404 @ orb WHITE
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1405 @ ring WHITE
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoubleTeam::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 120
	createvisualtask AnimTask_TmFx, 5, 1406 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 1407 @ puffs WHITE
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1408 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1409 @ dots FLYING
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRecover::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1410 @ dots GOLD
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	delay 32
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1411 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1412 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoftBoiled::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1413 @ cocoon WHITE
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1414 @ shards WHITE
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1415 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMilkDrink::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1417 @ bubbles WHITE
	delay 24
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1418 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 1419 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSlackOff::
	setalpha 12, 8
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1420 @ bubbles PSYCHIC
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 100
	createvisualtask AnimTask_TmFx, 5, 1421 @ puffs NORMAL
	delay 28
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1415 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHarden::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 1, 40
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1422 @ cocoon STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1424 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1425 @ shards STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMinimize::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, -120, 100
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1426 @ ring WHITE
	delay 60
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1427 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1428 @ dots FLYING
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmokescreen::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1429 @ cloud DARK
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1430 @ puffs DARK
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1431 @ cloud DARK
	delay 60
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1432 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 1433 @ puffs DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(10, 8, 11)
	delay 40
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDefenseCurl::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1434 @ ring NORMAL
	delay 60
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1435 @ shield NORMAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1436 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1424 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1437 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFocusEnergy::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(11, 1, 2)
	createvisualtask AnimTask_TmFx, 5, 1438 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1439 @ eye GOLD
	delay 36
	createvisualtask AnimTask_TmFx, 5, 1440 @ ring GOLD
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1441 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1442 @ flames RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 20
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMetronome::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1443 @ hand WHITE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 6, 100
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmFx, 5, 1444 @ stars GOLD
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAmnesia::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1445 @ cloud PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1446 @ glyphs PSYCHIC
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 16, 80
	delay 60
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1447 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1448 @ bars PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLovelyKiss::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1449 @ hearts DARK
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1450 @ flower FAIRY
	createvisualtask AnimTask_TmFx, 5, 1451 @ hearts DARK
	delay 56
	createvisualtask AnimTask_TmFx, 5, 1452 @ hearts FAIRY
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1453 @ bubbles PSYCHIC
	delay 40
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlash::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1454 @ cross GOLD
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 1455 @ stars WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 48
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1456 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 1457 @ dots WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConversion::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1458 @ glyphs TEAL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1459 @ sigil TEAL
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(28, 31, 31)
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1460 @ ring TEAL
	createvisualtask AnimTask_TmFx, 5, 1461 @ glyphs TEAL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(4, 23, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConversion2::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1462 @ glyphs TEAL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1463 @ glyphs TEAL
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1464 @ sigil TEAL
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSketch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1465 @ baton GOLD
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1466 @ slash RED
	delay 16
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1467 @ slash GOLD
	delay 16
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1468 @ slash TEAL
	delay 20
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1469 @ glyphs WHITE
	delay 60
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMindReader::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1470 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1471 @ ring PSYCHIC
	delay 52
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1472 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1473 @ cross PSYCHIC
	delay 40
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLockOn::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1400 @ eye RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1474 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1475 @ cross RED
	delay 40
	delay 20
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1476 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1477 @ cross RED
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpite::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 1478 @ skull GHOST
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1479 @ flames GHOST
	delay 70
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1480 @ ring GHOST
	createvisualtask AnimTask_TmFx, 5, 1481 @ glyphs GHOST
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 9, 24)
	delay 40
	delay 24
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmProtect::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1482 @ shield GRASS
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1483 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 1484 @ stars GOLD
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDetect::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1485 @ eye WHITE
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1486 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 1487 @ cross WHITE
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmScaryFace::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 1488 @ skull GHOST
	createvisualtask AnimTask_TmFx, 5, 1489 @ eye RED
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 72
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1480 @ ring GHOST
	createvisualtask AnimTask_TmFx, 5, 1490 @ dots GHOST
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 9, 24)
	delay 40
	delay 16
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBellyDrum::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1491 @ drum GOLD
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 32
	delay 32
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 32
	delay 32
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1492 @ shock RED
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1493 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1494 @ sparks RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEndure::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 100
	createvisualtask AnimTask_TmFx, 5, 1495 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1496 @ ring RED
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSwagger::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 90, 100
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1497 @ puffs RED
	delay 48
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 24, 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1498 @ dots GOLD
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1499 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1500 @ bars GOLD
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 32
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeanLook::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 11, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 1501 @ eye RED
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	delay 68
	createvisualtask AnimTask_TmFx, 5, 1502 @ ring DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 48
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 11, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAttract::
	setalpha 12, 8
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1261 @ hearts FAIRY
	delay 24
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1503 @ hearts FAIRY
	delay 80
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmFx, 5, 1504 @ hearts FAIRY
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSleepTalk::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1505 @ bubbles PSYCHIC
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1506 @ notes SOUND
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSafeguard::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1507 @ shield WHITE
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1508 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1509 @ ring WHITE
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPainSplit::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1510 @ impact RED
	createvisualtask AnimTask_TmFx, 5, 1511 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 60
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	delay 32
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1512 @ dots RED
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1513 @ dots GOLD
	delay 58
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBatonPass::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1514 @ baton GOLD
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1515 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 20, 48
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEncore::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1516 @ hand GOLD
	createvisualtask AnimTask_TmFx, 5, 1517 @ hand GOLD
	playsewithpan SE_M_ENCORE, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1518 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1519 @ notes SOUND
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSweetScent::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1520 @ petals FAIRY
	delay 96
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1521 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 1522 @ petals FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMorningSun::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 5, RGB(12, 9, 2)
	createvisualtask AnimTask_TmFx, 5, 1523 @ sun GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1524 @ stars GOLD
	delay 20
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1415 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 24
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 5, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1525 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1526 @ glyphs GOLD
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 80
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1447 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1527 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStockpile::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1528 @ puffs NORMAL
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(25, 22, 17)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 50, 80
	delay 48
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1529 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1530 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFollowMe::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1531 @ hand WHITE
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 1532 @ ring RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHelpingHand::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1533 @ hand GOLD
	createvisualtask AnimTask_TmFx, 5, 1534 @ hand GOLD
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1359 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1360 @ stars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWish::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(13, 4, 7)
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1535 @ bigstar GOLD
	createvisualtask AnimTask_TmFx, 5, 1536 @ stars GOLD
	delay 64
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1537 @ stars GOLD
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAssist::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1538 @ sigil FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1539 @ puffs WHITE
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1540 @ hand FAIRY
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRecycle::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1541 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 1542 @ leaves GRASS
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 52
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1543 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmYawn::
	setalpha 12, 8
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 80
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1544 @ cloud FAIRY
	delay 76
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1545 @ bubbles PSYCHIC
	delay 40
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRefresh::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1546 @ glyphs TEAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1547 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1548 @ stars TEAL
	createvisualtask AnimTask_TmFx, 5, 1549 @ ring TEAL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(4, 23, 23)
	delay 44
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCamouflage::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 100
	createvisualtask AnimTask_TmFx, 5, 1550 @ leaves GRASS
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(29, 31, 22)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTeeterDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 20, 120
	createvisualtask AnimTask_TmFx, 5, 1551 @ notes SOUND
	playsewithpan SE_M_TEETER_DANCE, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1552 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 20, 80
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOdorSleuth::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1400 @ eye RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 8, 27
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1553 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1554 @ cross RED
	delay 40
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTickle::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1555 @ feathers FAIRY
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 14, 80
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_TARGET
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1556 @ hand FAIRY
	delay 22
	delay 20
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1172 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1557 @ feathers FLYING
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlock::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1558 @ hand RED
	createvisualtask AnimTask_TmFx, 5, 1559 @ cross RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 40
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcupressure::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1560 @ dots RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 1561 @ dots RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 1562 @ dots RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1563 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1564 @ sparks GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLuckyChant::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1565 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 1566 @ bigstar GOLD
	createvisualtask AnimTask_TmFx, 5, 1567 @ ring GOLD
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeFirst::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1568 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 1569 @ cross RED
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCopycat::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 20, 60
	createvisualtask AnimTask_TmFx, 5, 1403 @ eye TEAL
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1570 @ orb TEAL
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1571 @ glyphs WHITE
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAfterYou::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 60
	createvisualtask AnimTask_TmFx, 5, 1572 @ hand WHITE
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1573 @ stars GOLD
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSimpleBeam::
	setalpha 12, 8
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1574 @ ring PSYCHIC
	delay 52
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1575 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1576 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEntrainment::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 14, 100
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1577 @ notes FAIRY
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 14, 100
	createvisualtask AnimTask_TmFx, 5, 1578 @ notes FAIRY
	createvisualtask AnimTask_TmFx, 5, 1579 @ hearts FAIRY
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShellSmash::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1580 @ cocoon NORMAL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 48
	delay 40
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1581 @ shards NORMAL
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1493 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1582 @ flames RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmReflectType::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1583 @ mirror TEAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1584 @ orb PSYCHIC
	delay 60
	createvisualtask AnimTask_TmFx, 5, 1585 @ sigil TEAL
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBestow::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1586 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1587 @ stars FAIRY
	delay 56
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1588 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWorkUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 10, 23
	createvisualtask AnimTask_TmFx, 5, 1589 @ puffs RED
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 10, 48
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1394 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1395 @ sparks RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1396 @ cross RED
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTeatime::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1590 @ cup WHITE
	createvisualtask AnimTask_TmFx, 5, 1591 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 1592 @ puffs WHITE
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	delay 80
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCourtChange::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1593 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1594 @ orb TEAL
	delay 40
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	delay 48
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHappyHour::
	setalpha 12, 8
	playsewithpan SE_TM_A_COIN, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1595 @ stars GOLD
	delay 44
	createvisualtask AnimTask_TmFx, 5, 1524 @ stars GOLD
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1596 @ stars GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTearfulLook::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1597 @ eye WATER
	createvisualtask AnimTask_TmFx, 5, 1598 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 1599 @ drops WATER
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1600 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 1601 @ drops WATER
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(7, 17, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpotlight::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1602 @ pillar GOLD
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1603 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1604 @ dots GOLD
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLaserFocus::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1605 @ eye RED
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1606 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1607 @ cross RED
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1608 @ ring RED
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerShift::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1609 @ orb RED
	createvisualtask AnimTask_TmFx, 5, 1610 @ orb WATER
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 68
	createvisualtask AnimTask_TmFx, 5, 1611 @ ring WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRevivalBlessing::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(12, 9, 2)
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1612 @ pillar GOLD
	createvisualtask AnimTask_TmFx, 5, 1613 @ feathers WHITE
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1614 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 28
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoodle::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1615 @ baton RED
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1616 @ slash TEAL
	delay 16
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1617 @ slash RED
	delay 16
	createvisualtask AnimTask_TmFx, 5, 1618 @ glyphs GOLD
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFilletAway::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1619 @ slash RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 31
	delay 16
	delay 16
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1620 @ slash RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 36
	delay 16
	createvisualtask AnimTask_TmFx, 5, 1621 @ dots RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 20
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1441 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1622 @ sparks RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTidyUp::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 80
	createvisualtask AnimTask_TmFx, 5, 1623 @ puffs WHITE
	delay 48
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1624 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 1625 @ stars WHITE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKarateChop::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1626 @ hand FIGHT
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1627 @ slash GOLD
	createvisualtask AnimTask_TmFx, 5, 1628 @ dots GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoubleKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1629 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 27
	delay 8
	createvisualtask AnimTask_TmFx, 5, 1630 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1631 @ sparks FIGHT
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJumpKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 1632 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1633 @ sparks FIGHT
	createvisualtask AnimTask_TmFx, 5, 1634 @ shock FIGHT
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRollingKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 72
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1635 @ slash FIGHT
	createvisualtask AnimTask_TmFx, 5, 1636 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1637 @ puffs FIGHT
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSubmission::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 100
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1638 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1639 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 35
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	delay 36
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1640 @ ring FIGHT
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -10, 40
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLowKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1641 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 26, 68
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1642 @ slash FIGHT
	createvisualtask AnimTask_TmFx, 5, 1643 @ puffs FIGHT
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCounter::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1644 @ shield RED
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1264 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1645 @ slash FIGHT
	createvisualtask AnimTask_TmFx, 5, 1646 @ sparks FIGHT
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSeismicToss::
	setalpha 12, 8
	fadetobg BG_IN_AIR
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 90, 87
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	delay 88
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1154 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 230, 60
	createvisualtask AnimTask_TmFx, 5, 1647 @ ring FIGHT
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	createvisualtask AnimTask_TmFx, 5, 1648 @ rocks ROCK
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHighJumpKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 100, 100
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 56
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1649 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1650 @ shock FIGHT
	createvisualtask AnimTask_TmFx, 5, 1651 @ sparks GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmReversal::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 47
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1652 @ sparks FIGHT
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1653 @ fist RED
	delay 16
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1654 @ fist RED
	delay 16
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1655 @ fist RED
	delay 16
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1237 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1656 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1657 @ sparks RED
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMachPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 1658 @ fist FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1659 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 1660 @ dots WHITE
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDynamicPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1661 @ sparks GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1662 @ fist FIGHT
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1663 @ fist RED
	createvisualtask AnimTask_TmFx, 5, 1664 @ flames RED
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1665 @ flames RED
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1666 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1667 @ impact FIRE
	createvisualtask AnimTask_TmFx, 5, 1668 @ stars GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrossChop::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1669 @ slash GOLD
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1670 @ slash GOLD
	delay 8
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1671 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 1672 @ sparks FIGHT
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVitalThrow::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1673 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1674 @ hand FIGHT
	delay 22
	delay 12
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 60, 47
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	delay 48
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1640 @ ring FIGHT
	createvisualtask AnimTask_TmFx, 5, 1675 @ puffs FIGHT
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockSmash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1658 @ fist FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1676 @ rocks ROCK
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFocusPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1311 @ eye GOLD
	createvisualtask AnimTask_TmFx, 5, 1677 @ dots GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1678 @ orb GOLD
	delay 92
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1679 @ fist GOLD
	createvisualtask AnimTask_TmFx, 5, 1680 @ sparks GOLD
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1681 @ sparks GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 1682 @ shock GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSuperpower::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 60, 59
	createvisualtask AnimTask_TmFx, 5, 1683 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 62, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1684 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1265 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1685 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 1686 @ impact RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	createvisualtask AnimTask_TmFx, 5, 1687 @ rocks ROCK
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRevenge::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1688 @ sparks RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1689 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1690 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 21
	createvisualtask AnimTask_TmFx, 5, 1691 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 827 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1692 @ sparks RED
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBrickBreak::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1693 @ hand FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1694 @ slash GOLD
	createvisualtask AnimTask_TmFx, 5, 1695 @ shards STEEL
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 14
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmArmThrust::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1696 @ hand FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1697 @ ring FIGHT
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSkyUppercut::
	setalpha 12, 8
	fadetobg BG_IN_AIR
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 0, 2048, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1698 @ fist FIGHT
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 80, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1699 @ pillar GOLD
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1700 @ stars GOLD
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBulkUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 70, 88
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1701 @ sparks RED
	delay 48
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1394 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1702 @ bars RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1703 @ fist RED
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWakeUpSlap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1704 @ hand FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1705 @ bubbles PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1706 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHammerArm::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 1707 @ fist FIGHT
	delay 26
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 60
	createvisualtask AnimTask_TmFx, 5, 1708 @ ring FIGHT
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 1709 @ rocks ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCloseCombat::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 120
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1710 @ fist FIGHT
	delay 12
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1306 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1711 @ fist FIGHT
	delay 12
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1308 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1712 @ fist FIGHT
	delay 12
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1713 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1714 @ fist FIGHT
	delay 12
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1715 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 1716 @ fist FIGHT
	delay 12
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1717 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 21
	createvisualtask AnimTask_TmFx, 5, 1718 @ foot FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1719 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1720 @ shock GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	createvisualtask AnimTask_TmFx, 5, 1721 @ sparks RED
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmForcePalm::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1722 @ hand GOLD
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1723 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1724 @ sparks ELECTRIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAuraSphere::
	setalpha 12, 8
	fadetobg BG_AURA_SPHERE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1725 @ dots TEAL
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(4, 23, 23)
	createvisualtask AnimTask_TmFx, 5, 1726 @ orb TEAL
	delay 56
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1727 @ orb TEAL
	createvisualtask AnimTask_TmFx, 5, 1728 @ dots TEAL
	delay 44
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1729 @ shock TEAL
	createvisualtask AnimTask_TmFx, 5, 1730 @ impact TEAL
	createvisualtask AnimTask_TmFx, 5, 1731 @ glyphs TEAL
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDrainPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1732 @ fist GRASS
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1733 @ dots GRASS
	delay 16
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1734 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1735 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVacuumWave::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1737 @ fist WHITE
	delay 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1738 @ wave WHITE
	delay 40
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1660 @ dots WHITE
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFocusBlast::
	setalpha 12, 8
	fadetobg BG_FOCUS_BLAST
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1739 @ sparks GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1740 @ orb GOLD
	delay 60
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1741 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1742 @ sparks FIGHT
	delay 48
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1390 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 1391 @ impact RED
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1743 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	createvisualtask AnimTask_TmFx, 5, 1744 @ sparks FIGHT
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStormThrow::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 2, 51
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1745 @ vortex WHITE
	delay 24
	delay 28
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1746 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1708 @ ring FIGHT
	createvisualtask AnimTask_TmFx, 5, 1747 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLowSweep::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 80, 48
	createvisualtask AnimTask_TmFx, 5, 1748 @ foot FIGHT
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1749 @ slash FIGHT
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 30, 68
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuickGuard::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1750 @ shield FIGHT
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1751 @ slash WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCircleThrow::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1673 @ hand FIGHT
	delay 22
	delay 8
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 2, 47
	createvisualtask AnimTask_TmFx, 5, 1752 @ ring FIGHT
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	delay 48
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 70, 60
	createvisualtask AnimTask_TmFx, 5, 1753 @ puffs FIGHT
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFinalGambit::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(11, 1, 2)
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1754 @ flames GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1300 @ flames GOLD
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1755 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1756 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	createvisualtask AnimTask_TmFx, 5, 1757 @ stars GOLD
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSecretSword::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1758 @ sigil TEAL
	createvisualtask AnimTask_TmFx, 5, 1759 @ sword TEAL
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1760 @ sword FIGHT
	delay 36
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1761 @ slash TEAL
	createvisualtask AnimTask_TmFx, 5, 1762 @ glyphs TEAL
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSacredSword::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1763 @ sword GOLD
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1764 @ slash GOLD
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1765 @ slash WHITE
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1333 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1766 @ cross GOLD
	createvisualtask AnimTask_TmFx, 5, 1767 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlyingPress::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 110, 112
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 62
	createvisualtask AnimTask_TmFx, 5, 1768 @ wing WHITE
	delay 26
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 230, 64
	createvisualtask AnimTask_TmFx, 5, 1769 @ ring FIGHT
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 1770 @ feathers FLYING
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMatBlock::
	setalpha 12, 8
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1771 @ crystal NORMAL
	delay 16
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1772 @ panel NORMAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1436 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1773 @ puffs NORMAL
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerUpPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1774 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1775 @ sparks FIGHT
	delay 16
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1441 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1776 @ bars RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNoRetreat::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1777 @ sigil RED
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1394 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1778 @ flames RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1779 @ ring FIGHT
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOctolock::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1780 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1781 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1782 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1783 @ hand FIGHT
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 72
	createvisualtask AnimTask_TmFx, 5, 1784 @ ring FIGHT
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBodyPress::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1785 @ cocoon STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	delay 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 80, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 240, 60
	createvisualtask AnimTask_TmFx, 5, 1786 @ ring FIGHT
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 1787 @ shards STEEL
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCoaching::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1788 @ hand FIGHT
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1789 @ notes WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1790 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1791 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 32
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeteorAssault::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1792 @ stars GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1793 @ lance GOLD
	delay 56
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 90, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1794 @ flames FIGHT
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1795 @ lance GOLD
	delay 22
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1796 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1797 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1798 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmThunderousKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 90, 92
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 50
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1799 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 1800 @ foot ELECTRIC
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1801 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 1802 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVictoryDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 100
	createvisualtask AnimTask_TmFx, 5, 1803 @ flames FIRE
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 68
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1805 @ stars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1806 @ bigstar GOLD
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTripleArrows::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1807 @ foot FIGHT
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 37
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1808 @ lance GRASS
	delay 38
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1809 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAxeKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 1810 @ foot FIGHT
	delay 26
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1811 @ slash RED
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 52
	createvisualtask AnimTask_TmFx, 5, 1640 @ ring FIGHT
	createvisualtask AnimTask_TmFx, 5, 1672 @ sparks FIGHT
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCollisionCourse::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 96, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1812 @ flames FIRE
	delay 44
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 695 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1813 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1814 @ impact FIRE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	createvisualtask AnimTask_TmFx, 5, 1815 @ rocks ROCK
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmCombatTorque::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 31
	createvisualtask AnimTask_TmFx, 5, 1243 @ puffs DARK
	delay 32
	fadetobg BG_IN_AIR
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1816 @ sparks FIGHT
	delay 38
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1817 @ gear RED
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1818 @ sparks GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmUpperHand::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 40
	delay 20
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1698 @ fist FIGHT
	delay 20
	playsewithpan SE_TM_HIT_FIGHTING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 30, 48
	createvisualtask AnimTask_TmFx, 5, 1819 @ dots GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGust::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 48
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1820 @ vortex FLYING
	delay 40
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1821 @ vortex FLYING
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1822 @ leaves GRASS
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRazorWind::
	choosetwoturnanim TmRazorWind_Turn1, TmRazorWind_Turn2
	end
TmRazorWind_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 10, 100
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1823 @ slash FLYING
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1427 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1428 @ dots FLYING
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	waitforvisualfinish
	blendoff
	end
TmRazorWind_Turn2:
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1824 @ slash FLYING
	delay 36
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1825 @ slash FLYING
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1826 @ slash FLYING
	createvisualtask AnimTask_TmFx, 5, 1827 @ dots FLYING
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWingAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1828 @ wing FLYING
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1829 @ wing FLYING
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1830 @ feathers FLYING
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPeck::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 18
	createvisualtask AnimTask_TmFx, 5, 1831 @ drill GOLD
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1832 @ feathers FLYING
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrillPeck::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 92
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmFx, 5, 1833 @ drill GOLD
	delay 16
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 13
	delay 14
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 13
	delay 14
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1834 @ feathers FLYING
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMirrorMove::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1835 @ mirror WHITE
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1836 @ eye TEAL
	delay 20
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1837 @ feathers FLYING
	delay 60
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAeroblast::
	setalpha 12, 8
	fadetobg BG_AEROBLAST
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1838 @ feathers FLYING
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(16, 22, 30)
	createvisualtask AnimTask_TmFx, 5, 1839 @ orb WHITE
	delay 48
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1840 @ beam FLYING
	delay 6
	createvisualtask AnimTask_TmFx, 5, 1841 @ beam WHITE
	delay 38
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1842 @ vortex WHITE
	delay 30
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1843 @ feathers FLYING
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFeatherDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 80
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1844 @ feathers WHITE
	delay 44
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1845 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 1846 @ feathers WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAirCutter::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1824 @ slash FLYING
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1847 @ slash FLYING
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1848 @ slash FLYING
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1849 @ dots WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAerialAce::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 38
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1850 @ slash WHITE
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1851 @ slash FLYING
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1852 @ feathers WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRoost::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1853 @ wing FLYING
	createvisualtask AnimTask_TmFx, 5, 1854 @ wing FLYING
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 1855 @ feathers WHITE
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1856 @ feathers GOLD
	createvisualtask AnimTask_TmFx, 5, 1857 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPluck::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1858 @ drill GOLD
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 29
	delay 8
	createvisualtask AnimTask_TmFx, 5, 1859 @ drill GOLD
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1860 @ dots RED
	delay 60
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTailwind::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1861 @ feathers WHITE
	delay 70
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1862 @ wave WHITE
	delay 52
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1863 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1864 @ bars FLYING
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 32
	delay 20
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmAirSlash::
	setalpha 12, 8
	fadetobg BG_SKY
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1824 @ slash FLYING
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1865 @ slash FLYING
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1866 @ slash WHITE
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1867 @ dots WHITE
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBraveBird::
	setalpha 12, 8
	fadetobg BG_SKY
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 0, 1, -1
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 40, 39
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 96, 39
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1868 @ flames FLYING
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1869 @ shock FLYING
	createvisualtask AnimTask_TmFx, 5, 1870 @ feathers FLYING
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -14, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDefog::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1871 @ wing WHITE
	createvisualtask AnimTask_TmFx, 5, 1872 @ wing WHITE
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1873 @ cloud WHITE
	delay 52
	createvisualtask AnimTask_TmFx, 5, 1874 @ puffs WHITE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1875 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 1876 @ puffs FLYING
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(16, 22, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChatter::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1877 @ notes SOUND
	delay 68
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1878 @ wave SOUND
	delay 52
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1879 @ stars GOLD
	delay 40
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcrobatics::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 50, 23
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1880 @ slash WHITE
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 9
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1881 @ slash FLYING
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1882 @ feathers FLYING
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHurricane::
	setalpha 12, 8
	fadetobg BG_HURRICANE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1883 @ vortex FLYING
	delay 44
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1884 @ vortex FLYING
	delay 46
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 37
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1885 @ bolt ELECTRIC
	delay 14
	delay 24
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1886 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 30
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmOblivionWing::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(11, 1, 2)
	createvisualtask AnimTask_TmFx, 5, 1887 @ feathers RED
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1888 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 1889 @ beam DARK
	delay 38
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1890 @ dots RED
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1891 @ feathers RED
	createvisualtask AnimTask_TmFx, 5, 1892 @ ring RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 44
	delay 12
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonAscent::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 0, 2048, 1, -1
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 160
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 92
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1893 @ lance FLYING
	delay 32
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(29, 31, 22)
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 695 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1894 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 1895 @ impact GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 34
	createvisualtask AnimTask_TmFx, 5, 1896 @ sparks GOLD
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBeakBlast::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1897 @ drill FIRE
	createvisualtask AnimTask_TmFx, 5, 1898 @ flames FIRE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 1899 @ drill FIRE
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1900 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1901 @ impact FIRE
	createvisualtask AnimTask_TmFx, 5, 1902 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 1903 @ feathers FLYING
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFloatyFall::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 90, 67
	createvisualtask AnimTask_TmFx, 5, 1904 @ puffs WHITE
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 68
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 180, 56
	createvisualtask AnimTask_TmFx, 5, 1905 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 1906 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDualWingbeat::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1907 @ wing FLYING
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1908 @ feathers FLYING
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEsperWing::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 1909 @ wing PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1910 @ wing PSYCHIC
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1911 @ slash PSYCHIC
	delay 36
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1912 @ wing PSYCHIC
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1913 @ feathers PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1914 @ sigil PSYCHIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBleakwindStorm::
	setalpha 12, 8
	fadetobg BG_HURRICANE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1915 @ vortex ICE
	delay 40
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1916 @ flakes ICE
	delay 44
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1917 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 1918 @ feathers FLYING
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPoisonSting::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1919 @ spike POISON
	delay 28
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1920 @ bubbles POISON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcid::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1921 @ bubbles ACID
	delay 52
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1922 @ bubbles ACID
	createvisualtask AnimTask_TmFx, 5, 1923 @ bubbles ACID
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPoisonPowder::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1924 @ dots POISON
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1925 @ cloud POISON
	delay 60
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmToxic::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(8, 3, 10)
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GOO, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1926 @ drops POISON
	delay 44
	createvisualtask AnimTask_TmFx, 5, 1927 @ bubbles POISON
	createvisualtask AnimTask_TmFx, 5, 1928 @ skull POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(21, 8, 25)
	delay 64
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(8, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmog::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1429 @ cloud DARK
	delay 60
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1929 @ cloud POISON
	delay 60
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1930 @ bubbles POISON
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSludge::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1931 @ boulder POISON
	createvisualtask AnimTask_TmFx, 5, 1932 @ bubbles POISON
	delay 44
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1933 @ bubbles POISON
	createvisualtask AnimTask_TmFx, 5, 1934 @ drops POISON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPoisonGas::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1935 @ cloud POISON
	delay 60
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	createvisualtask AnimTask_TmFx, 5, 1936 @ bubbles POISON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcidArmor::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 200, 100
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1937 @ bubbles ACID
	delay 60
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1938 @ cocoon ACID
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1939 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1940 @ ring ACID
	createvisualtask AnimTask_TmFx, 5, 1941 @ drops ACID
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(17, 26, 4)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSludgeBomb::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 40, 48
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1942 @ boulder POISON
	createvisualtask AnimTask_TmFx, 5, 1943 @ bubbles POISON
	delay 48
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1944 @ shock POISON
	createvisualtask AnimTask_TmFx, 5, 1945 @ impact POISON
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1946 @ bubbles POISON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPoisonFang::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1947 @ jaw POISON
	createvisualtask AnimTask_TmFx, 5, 1948 @ jaw POISON
	delay 24
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1949 @ bubbles POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPoisonTail::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 68
	delay 40
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1950 @ slash POISON
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1951 @ drops POISON
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1952 @ slash POISON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGastroAcid::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1953 @ drops ACID
	delay 44
	playsewithpan SE_TM_A_GOO, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1954 @ pillar ACID
	delay 22
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1955 @ ring ACID
	createvisualtask AnimTask_TmFx, 5, 1956 @ bubbles ACID
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(17, 26, 4)
	delay 40
	createvisualtask AnimTask_TmFx, 5, 1957 @ mute ACID
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmToxicSpikes::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1958 @ spike POISON
	delay 68
	createvisualtask AnimTask_TmFx, 5, 1959 @ ring POISON
	createvisualtask AnimTask_TmFx, 5, 1960 @ bubbles POISON
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1961 @ spike POISON
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1962 @ spike POISON
	delay 16
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPoisonJab::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1963 @ hand POISON
	delay 22
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1964 @ spike POISON
	delay 22
	createvisualtask AnimTask_TmFx, 5, 1965 @ bubbles POISON
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrossPoison::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1966 @ slash POISON
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1967 @ slash POISON
	delay 6
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1968 @ bubbles POISON
	createvisualtask AnimTask_TmFx, 5, 1969 @ cross POISON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGunkShot::
	setalpha 12, 8
	fadetobg BG_GUNK_SHOT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1970 @ bubbles POISON
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(21, 8, 25)
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1971 @ boulder POISON
	createvisualtask AnimTask_TmFx, 5, 1972 @ bubbles POISON
	delay 48
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1973 @ shock POISON
	createvisualtask AnimTask_TmFx, 5, 1974 @ impact POISON
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 1975 @ rocks POISON
	createvisualtask AnimTask_TmFx, 5, 1976 @ bubbles POISON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmVenoshock::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1977 @ drops POISON
	delay 60
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1978 @ bolt POISON
	delay 14
	createvisualtask AnimTask_TmFx, 5, 1965 @ bubbles POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSludgeWave::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1979 @ surge POISON
	delay 52
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1980 @ surge POISON
	delay 44
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1981 @ bubbles POISON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmCoil::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 80
	createvisualtask AnimTask_TmFx, 5, 1982 @ ring POISON
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1983 @ ring POISON
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1984 @ ring POISON
	createvisualtask AnimTask_TmFx, 5, 1985 @ bars POISON
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(21, 8, 25)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAcidSpray::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1986 @ drops ACID
	delay 52
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1987 @ bubbles ACID
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1988 @ ring ACID
	createvisualtask AnimTask_TmFx, 5, 1989 @ drops ACID
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(17, 26, 4)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmClearSmog::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1990 @ cloud WHITE
	delay 60
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 1991 @ dots WHITE
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBelch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 180, 72
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1992 @ wave POISON
	delay 52
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1993 @ bubbles POISON
	delay 64
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1994 @ cloud POISON
	delay 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVenomDrench::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1995 @ drops POISON
	delay 44
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1996 @ surge POISON
	delay 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1997 @ ring POISON
	createvisualtask AnimTask_TmFx, 5, 1998 @ bubbles POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(21, 8, 25)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBanefulBunker::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1999 @ spike POISON
	delay 16
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2000 @ cocoon POISON
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1939 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2001 @ spike POISON
	createvisualtask AnimTask_TmFx, 5, 2002 @ bubbles POISON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmToxicThread::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2003 @ dots POISON
	delay 52
	createvisualtask AnimTask_TmFx, 5, 2004 @ web POISON
	createvisualtask AnimTask_TmFx, 5, 2005 @ bubbles POISON
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2006 @ ring POISON
	createvisualtask AnimTask_TmFx, 5, 2007 @ drops POISON
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(21, 8, 25)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPurify::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmFx, 5, 2008 @ bubbles POISON
	createvisualtask AnimTask_TmFx, 5, 2009 @ stars WHITE
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2010 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 2011 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCorrosiveGas::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2012 @ cloud ACID
	delay 60
	createvisualtask AnimTask_TmFx, 5, 2013 @ drops ACID
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2014 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2015 @ shards STEEL
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDireClaw::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2016 @ claw POISON
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2017 @ claw DARK
	createvisualtask AnimTask_TmFx, 5, 1968 @ bubbles POISON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBarbBarrage::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2018 @ spike POISON
	delay 44
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2019 @ spike POISON
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2020 @ spike POISON
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2021 @ bubbles POISON
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMortalSpin::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 43
	createvisualtask AnimTask_TmFx, 5, 2022 @ bubbles POISON
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2023 @ vortex POISON
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2024 @ bubbles POISON
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNoxiousTorque::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2025 @ bubbles POISON
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 31
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2026 @ bubbles POISON
	delay 38
	createvisualtask AnimTask_TmFx, 5, 2027 @ gear POISON
	delay 22
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2028 @ cloud POISON
	delay 60
	createvisualtask AnimTask_TmFx, 5, 2029 @ bubbles POISON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMalignantChain::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(8, 3, 10)
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2030 @ ring POISON
	delay 44
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 130, 68
	createvisualtask AnimTask_TmFx, 5, 2031 @ ring POISON
	createvisualtask AnimTask_TmFx, 5, 2032 @ skull POISON
	createvisualtask AnimTask_TmFx, 5, 2033 @ bubbles POISON
	delay 44
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(8, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSandAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -10, 40
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2034 @ dots GROUND
	delay 48
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2035 @ cloud GROUND
	delay 60
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2036 @ ring GROUND
	createvisualtask AnimTask_TmFx, 5, 2037 @ dots GROUND
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 19, 9)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEarthquake::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 40, 68
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 38
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 54
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2038 @ shock GROUND
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2039 @ quake GROUND
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2040 @ spike ROCK
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2041 @ spike ROCK
	delay 16
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2042 @ rocks ROCK
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFissure::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 64
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2043 @ quake GROUND
	delay 16
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2044 @ slash DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 80, 47
	delay 48
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2045 @ rocks ROCK
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2046 @ pillar RED
	delay 22
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBoneClub::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2047 @ baton WHITE
	delay 22
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2048 @ dots WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBonemerang::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2049 @ baton WHITE
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2050 @ dots WHITE
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBoneRush::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2051 @ baton WHITE
	delay 22
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2052 @ dots WHITE
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMudSlap::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2053 @ rocks GROUND
	delay 48
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2054 @ drops GROUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpikes::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2055 @ spike STEEL
	delay 72
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2056 @ spike STEEL
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2057 @ spike STEEL
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2058 @ spike STEEL
	delay 16
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagnitude::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 44
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2059 @ ring GROUND
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2039 @ quake GROUND
	delay 16
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2060 @ rocks ROCK
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMudSport::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 16, 48
	createvisualtask AnimTask_TmFx, 5, 2061 @ drops GROUND
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 2062 @ drops GROUND
	delay 20
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSandTomb::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2063 @ vortex GROUND
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 20, 43
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2064 @ dots GROUND
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2065 @ rocks GROUND
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMudShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2066 @ drops GROUND
	delay 56
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2067 @ drops GROUND
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2036 @ ring GROUND
	createvisualtask AnimTask_TmFx, 5, 2037 @ dots GROUND
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 19, 9)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEarthPower::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 40
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2068 @ quake GROUND
	delay 16
	delay 16
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2069 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2070 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2071 @ rocks GROUND
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMudBomb::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2072 @ boulder GROUND
	createvisualtask AnimTask_TmFx, 5, 2073 @ drops GROUND
	delay 48
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2074 @ shock GROUND
	createvisualtask AnimTask_TmFx, 5, 2075 @ impact GROUND
	createvisualtask AnimTask_TmFx, 5, 2076 @ drops GROUND
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBulldoze::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 34, 68
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 38
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2077 @ ring GROUND
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2078 @ quake GROUND
	delay 40
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 30
	createvisualtask AnimTask_TmFx, 5, 2079 @ rocks GROUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrillRun::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 84, 84
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2080 @ rocks GROUND
	delay 42
	createvisualtask AnimTask_TmFx, 5, 2081 @ drill GROUND
	delay 16
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 15
	delay 16
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2082 @ rocks GROUND
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRototiller::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2083 @ quake GROUND
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2084 @ rocks GROUND
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2085 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 2086 @ bars GRASS
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(9, 23, 8)
	delay 32
	createvisualtask AnimTask_TmFx, 5, 2087 @ leaves GRASS
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThousandArrows::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2088 @ lance GRASS
	delay 60
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2089 @ spike GRASS
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	createvisualtask AnimTask_TmFx, 5, 2090 @ shards GROUND
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmThousandWaves::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2091 @ surge GRASS
	delay 52
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2092 @ surge GRASS
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2093 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 2094 @ shards GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmLandsWrath::
	setalpha 12, 8
	fadetobg BG_FISSURE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2095 @ sigil GRASS
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2096 @ quake GROUND
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2097 @ pillar GRASS
	delay 22
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2098 @ rocks GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 34
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPrecipiceBlades::
	setalpha 12, 8
	fadetobg BG_MAGMA_STORM
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 50
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2099 @ spike FIRE
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2100 @ spike FIRE
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2101 @ spike FIRE
	delay 16
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2102 @ pillar RED
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2103 @ rocks GROUND
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmShoreUp::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2104 @ quake GROUND
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2105 @ dots GROUND
	delay 28
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2106 @ dots GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHighHorsepower::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 86, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2107 @ rocks GROUND
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2108 @ foot GROUND
	delay 26
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	createvisualtask AnimTask_TmFx, 5, 2109 @ ring GROUND
	createvisualtask AnimTask_TmFx, 5, 2110 @ rocks GROUND
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStompingTantrum::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 30, 27
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 30, 27
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 68
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 38
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1142 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 200, 52
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	createvisualtask AnimTask_TmFx, 5, 2111 @ rocks GROUND
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShadowBone::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2112 @ baton GHOST
	createvisualtask AnimTask_TmFx, 5, 2113 @ flames GHOST
	delay 36
	createvisualtask AnimTask_TmFx, 5, 2114 @ baton GHOST
	delay 22
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2115 @ flames GHOST
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmScorchingSands::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2116 @ cloud GROUND
	delay 44
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2117 @ dots GROUND
	delay 62
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2118 @ flames FIRE
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2119 @ cloud GROUND
	delay 60
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeadlongRush::
	setalpha 12, 8
	fadetobg BG_ROCK_WRECKER
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 96, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2120 @ rocks GROUND
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2121 @ shock GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	createvisualtask AnimTask_TmFx, 5, 2122 @ rocks GROUND
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSandsearStorm::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2123 @ vortex GROUND
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2124 @ flames FIRE
	delay 44
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2125 @ rocks GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRockThrow::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2126 @ boulder ROCK
	delay 40
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2127 @ rocks ROCK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockSlide::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2128 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2129 @ puffs ROCK
	delay 18
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2130 @ boulder ROCK
	delay 44
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 30
	createvisualtask AnimTask_TmFx, 5, 2131 @ rocks ROCK
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAncientPower::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1378 @ sigil GOLD
	createvisualtask AnimTask_TmFx, 5, 2132 @ rocks ROCK
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2133 @ boulder ROCK
	delay 58
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2134 @ rocks ROCK
	createvisualtask AnimTask_TmFx, 5, 2135 @ glyphs GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRollout::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 1
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 70, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2136 @ puffs ROCK
	delay 30
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2137 @ rocks ROCK
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockTomb::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2138 @ boulder ROCK
	delay 26
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 31
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2139 @ spike ROCK
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2140 @ spike ROCK
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 14, 72
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	createvisualtask AnimTask_TmFx, 5, 2141 @ rocks ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockBlast::
	setalpha 12, 8
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2142 @ boulder ROCK
	delay 32
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2143 @ rocks ROCK
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockPolish::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 40
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2146 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 2147 @ stars WHITE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerGem::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2148 @ crystal FAIRY
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2149 @ shards FAIRY
	delay 0
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2150 @ beam GOLD
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2151 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2152 @ shards FAIRY
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRockWrecker::
	setalpha 12, 8
	fadetobg BG_ROCK_WRECKER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2153 @ rocks ROCK
	createvisualtask AnimTask_TmFx, 5, 2154 @ boulder ROCK
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2155 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2156 @ rocks ROCK
	delay 48
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2157 @ shock ROCK
	createvisualtask AnimTask_TmFx, 5, 2158 @ impact ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	createvisualtask AnimTask_TmFx, 5, 2159 @ rocks ROCK
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStoneEdge::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 30
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2160 @ spike ROCK
	delay 16
	delay 4
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2161 @ spike ROCK
	delay 16
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2162 @ spike ROCK
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2163 @ shards ROCK
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStealthRock::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2164 @ rocks ROCK
	delay 76
	createvisualtask AnimTask_TmFx, 5, 2165 @ rocks ROCK
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2166 @ spike ROCK
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2167 @ spike ROCK
	delay 16
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeadSmash::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2168 @ rocks ROCK
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(20, 17, 12)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 41
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2169 @ rocks ROCK
	delay 42
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2170 @ shock ROCK
	createvisualtask AnimTask_TmFx, 5, 2171 @ impact ROCK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -20, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	createvisualtask AnimTask_TmFx, 5, 2172 @ rocks ROCK
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmWideGuard::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2173 @ shield ROCK
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2174 @ ring GOLD
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2175 @ spike ROCK
	delay 16
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmackDown::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2176 @ boulder ROCK
	delay 50
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 180, 52
	createvisualtask AnimTask_TmFx, 5, 2177 @ ring ROCK
	createvisualtask AnimTask_TmFx, 5, 1709 @ rocks ROCK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDiamondStorm::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2178 @ crystal WHITE
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2179 @ vortex WHITE
	delay 32
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2180 @ shards WHITE
	delay 54
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2181 @ shards FAIRY
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmAccelerock::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(20, 17, 12)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 30
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2182 @ slash GOLD
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2183 @ rocks ROCK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTarShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2184 @ drops DARK
	delay 52
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2185 @ cloud DARK
	delay 60
	createvisualtask AnimTask_TmFx, 5, 2186 @ drops DARK
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1432 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 2187 @ drops DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(10, 8, 11)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeteorBeam::
	choosetwoturnanim TmMeteorBeam_Turn1, TmMeteorBeam_Turn2
	end
TmMeteorBeam_Turn1:
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2188 @ rocks GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2189 @ stars GOLD
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1359 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2190 @ bars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmMeteorBeam_Turn2:
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2191 @ beam ROCK
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2192 @ beam GOLD
	delay 38
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2193 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2194 @ flames FIRE
	delay 18
	createvisualtask AnimTask_TmFx, 5, 2195 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2196 @ flames FIRE
	delay 18
	createvisualtask AnimTask_TmFx, 5, 2197 @ rocks ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSaltCure::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2198 @ shards WHITE
	delay 44
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2199 @ shards WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmFx, 5, 2200 @ ring WHITE
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMightyCleave::
	setalpha 12, 8
	fadetobg BG_ROCK_WRECKER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2201 @ sword ROCK
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2202 @ slash GOLD
	delay 6
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2203 @ spike ROCK
	delay 16
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2131 @ rocks ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmTwineedle::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2204 @ spike BUG
	delay 24
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2205 @ dots BUG
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPinMissile::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2206 @ spike BUG
	delay 32
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2205 @ dots BUG
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStringShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2207 @ dots WHITE
	delay 58
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2208 @ web WHITE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2209 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 2210 @ dots WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpiderWeb::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2211 @ web WHITE
	delay 48
	createvisualtask AnimTask_TmFx, 5, 2212 @ web WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 48
	createvisualtask AnimTask_TmFx, 5, 2213 @ ring WHITE
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeechLife::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2214 @ jaw BUG
	createvisualtask AnimTask_TmFx, 5, 2215 @ jaw BUG
	delay 24
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1690 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2216 @ dots RED
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1735 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFuryCutter::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 18
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2217 @ slash BUG
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2218 @ slash BUG
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2219 @ dots BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMegahorn::
	setalpha 12, 8
	fadetobg BG_DRILL
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 768, 1, -1
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2220 @ dots BUG
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2221 @ lance GOLD
	delay 22
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2222 @ shock BUG
	createvisualtask AnimTask_TmFx, 5, 2223 @ shards BUG
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmTailGlow::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 2224 @ orb GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2225 @ dots GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2226 @ cross GOLD
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSilverWind::
	setalpha 12, 8
	fadetobgfromset BG_BUG_OPPONENT, BG_BUG_PLAYER, BG_BUG_OPPONENT
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2227 @ dots WHITE
	delay 64
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2228 @ vortex WHITE
	delay 40
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2229 @ stars WHITE
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSignalBeam::
	setalpha 12, 8
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2230 @ beam BUG
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2231 @ beam FAIRY
	delay 38
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2232 @ ring PSYCHIC
	delay 52
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2233 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 2234 @ dots BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmUTurn::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 96
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 42
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2235 @ slash BUG
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2236 @ dots BUG
	delay 8
	createvisualtask AnimTask_TmFx, 5, 2237 @ leaves BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmXScissor::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2238 @ slash BUG
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2239 @ slash BUG
	delay 6
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2240 @ cross GOLD
	createvisualtask AnimTask_TmFx, 5, 2241 @ dots BUG
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBugBuzz::
	setalpha 12, 8
	fadetobgfromset BG_BUG_OPPONENT, BG_BUG_PLAYER, BG_BUG_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2242 @ wave BUG
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2243 @ dots BUG
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 44
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBugBite::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2244 @ jaw BUG
	createvisualtask AnimTask_TmFx, 5, 2245 @ jaw BUG
	delay 24
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 33
	delay 10
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2246 @ jaw BUG
	createvisualtask AnimTask_TmFx, 5, 2247 @ jaw BUG
	delay 24
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2248 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2249 @ dots GOLD
	delay 60
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAttackOrder::
	setalpha 12, 8
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2250 @ dots BUG
	delay 60
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2251 @ dots GOLD
	createvisualtask AnimTask_TmFx, 5, 2252 @ spike BUG
	delay 16
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2253 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 2254 @ spike BUG
	delay 16
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2255 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 2256 @ spike BUG
	delay 16
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2257 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 48
	createvisualtask AnimTask_TmFx, 5, 2258 @ dots BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDefendOrder::
	setalpha 12, 8
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2259 @ dots GOLD
	delay 48
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2260 @ cocoon BUG
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1939 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2261 @ ring BUG
	createvisualtask AnimTask_TmFx, 5, 2262 @ dots BUG
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(20, 24, 5)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHealOrder::
	setalpha 12, 8
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2263 @ dots GOLD
	delay 52
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2264 @ dots GRASS
	createvisualtask AnimTask_TmFx, 5, 2265 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRagePowder::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 10, 68
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2266 @ cloud RED
	delay 60
	createvisualtask AnimTask_TmFx, 5, 2267 @ dots RED
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 2268 @ ring RED
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuiverDance::
	setalpha 12, 8
	fadetobgfromset BG_BUG_OPPONENT, BG_BUG_PLAYER, BG_BUG_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 100
	createvisualtask AnimTask_TmFx, 5, 2269 @ petals FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2225 @ dots GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2270 @ wing GOLD
	delay 40
	delay 16
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStruggleBug::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 30, 68
	createvisualtask AnimTask_TmFx, 5, 2271 @ dots BUG
	delay 24
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2272 @ dots BUG
	delay 60
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2273 @ dots BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSteamroller::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 1
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 82, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2274 @ puffs BUG
	delay 44
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 230, 72
	createvisualtask AnimTask_TmFx, 5, 2275 @ dots BUG
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStickyWeb::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2276 @ web WHITE
	delay 68
	createvisualtask AnimTask_TmFx, 5, 2277 @ web WHITE
	createvisualtask AnimTask_TmFx, 5, 2278 @ ring WHITE
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFellStinger::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 46, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 2279 @ lance BUG
	delay 22
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2280 @ dots BUG
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowder::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2281 @ cloud RED
	delay 60
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2282 @ dots FIRE
	delay 44
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmInfestation::
	setalpha 12, 8
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2283 @ dots BUG
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 39
	delay 40
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2284 @ dots BUG
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLunge::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 84
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 46
	createvisualtask AnimTask_TmFx, 5, 2285 @ claw BUG
	delay 22
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2286 @ dots BUG
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2287 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 2288 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFirstImpression::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2289 @ slash BUG
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2290 @ slash GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 2291 @ dots BUG
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSkitterSmack::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 14, 27
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 2292 @ claw BUG
	delay 22
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2293 @ dots BUG
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2294 @ ring BUG
	createvisualtask AnimTask_TmFx, 5, 2295 @ dots BUG
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(20, 24, 5)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPounce::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 76
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 42
	playsewithpan SE_TM_HIT_BUG, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2296 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 150, 48
	createvisualtask AnimTask_TmFx, 5, 2297 @ leaves BUG
	createvisualtask AnimTask_TmFx, 5, 2298 @ cross BUG
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSilkTrap::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2299 @ web WHITE
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2300 @ ring WHITE
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNightShade::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 2301 @ eye RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 90, 100
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2302 @ beam GHOST
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2303 @ beam DARK
	delay 38
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2304 @ flames GHOST
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConfuseRay::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 3, 10)
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2305 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 2306 @ dots GHOST
	delay 76
	createvisualtask AnimTask_TmFx, 5, 2307 @ orb GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 80
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 42, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2308 @ hand FAIRY
	delay 22
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 1
	createvisualtask AnimTask_TmFx, 5, 2309 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNightmare::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2310 @ skull GHOST
	createvisualtask AnimTask_TmFx, 5, 2311 @ eye RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 100
	createvisualtask AnimTask_TmFx, 5, 2312 @ flames GHOST
	delay 80
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDestinyBond::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 2313 @ sigil GHOST
	createvisualtask AnimTask_TmFx, 5, 2314 @ sigil GHOST
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2315 @ ring GHOST
	delay 44
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2316 @ flames GHOST
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAstonish::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2317 @ hand GHOST
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 24, 40
	createvisualtask AnimTask_TmFx, 5, 2318 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrudge::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 2319 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 1489 @ eye RED
	createvisualtask AnimTask_TmFx, 5, 2320 @ flames RED
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShadowBall::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 2321 @ dots GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 2322 @ orb GHOST
	delay 52
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2323 @ orb GHOST
	createvisualtask AnimTask_TmFx, 5, 2324 @ flames GHOST
	delay 48
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2325 @ shock GHOST
	createvisualtask AnimTask_TmFx, 5, 2326 @ impact GHOST
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2327 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2328 @ flames GHOST
	delay 44
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShadowPunch::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(5, 3, 10)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	delay 28
	createvisualtask AnimTask_TmFx, 5, 2329 @ fist GHOST
	createvisualtask AnimTask_TmFx, 5, 2330 @ flames GHOST
	delay 20
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2331 @ flames GHOST
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShadowClaw::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2332 @ claw GHOST
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2017 @ claw DARK
	createvisualtask AnimTask_TmFx, 5, 2333 @ flames GHOST
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmShadowSneak::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 60, 100
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2334 @ puffs DARK
	delay 36
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2335 @ hand DARK
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2336 @ flames GHOST
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOminousWind::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2337 @ flames GHOST
	delay 74
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2338 @ vortex GHOST
	delay 44
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2339 @ flames GHOST
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHex::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2340 @ sigil GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2341 @ eye RED
	delay 28
	createvisualtask AnimTask_TmFx, 5, 2342 @ flames GHOST
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2343 @ glyphs GHOST
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTrickOrTreat::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2344 @ skull FIRE
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2345 @ glyphs GHOST
	delay 74
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 2346 @ flames GHOST
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpiritShackle::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2347 @ lance GHOST
	delay 22
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2315 @ ring GHOST
	delay 44
	createvisualtask AnimTask_TmFx, 5, 2348 @ ring GHOST
	createvisualtask AnimTask_TmFx, 5, 2349 @ flames GHOST
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMoongeistBeam::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2350 @ moon WHITE
	createvisualtask AnimTask_TmFx, 5, 2351 @ dots GHOST
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 9, 24)
	delay 48
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2352 @ beam GHOST
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2353 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2354 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 2355 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 2356 @ glyphs GHOST
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 28
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPoltergeist::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2357 @ anvil STEEL
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 60
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2358 @ orb GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 2359 @ orb GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 2360 @ orb GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1237 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2361 @ shards STEEL
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmAstralBarrage::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2362 @ sigil GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2363 @ flames GHOST
	delay 58
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2364 @ skull GHOST
	delay 58
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2365 @ shock GHOST
	createvisualtask AnimTask_TmFx, 5, 2366 @ impact GHOST
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBitterMalice::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2367 @ flakes ICE
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2368 @ flames GHOST
	delay 60
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2369 @ flakes ICE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2370 @ ring GHOST
	createvisualtask AnimTask_TmFx, 5, 2371 @ flames GHOST
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 9, 24)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmInfernalParade::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2372 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2373 @ flames GHOST
	delay 68
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2374 @ flames FIRE
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmLastRespects::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2375 @ flames GHOST
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 36
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2376 @ skull GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2377 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2378 @ flower WHITE
	delay 44
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRageFist::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 2379 @ flames RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2380 @ fist GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 2381 @ fist GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 19
	createvisualtask AnimTask_TmFx, 5, 2382 @ fist RED
	createvisualtask AnimTask_TmFx, 5, 2383 @ flames RED
	delay 20
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2384 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2385 @ flames RED
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmCometPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	createvisualtask AnimTask_TmFx, 5, 2386 @ fist STEEL
	createvisualtask AnimTask_TmFx, 5, 2387 @ stars STEEL
	delay 20
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2388 @ stars STEEL
	createvisualtask AnimTask_TmFx, 5, 2389 @ stars GOLD
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSteelWing::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2390 @ wing STEEL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2391 @ wing STEEL
	delay 22
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2392 @ feathers STEEL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIronTail::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 60
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2393 @ slash STEEL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 160, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	createvisualtask AnimTask_TmFx, 5, 2394 @ shards STEEL
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMetalClaw::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2395 @ claw STEEL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2396 @ claw WHITE
	createvisualtask AnimTask_TmFx, 5, 2397 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeteorMash::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2398 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2399 @ fist STEEL
	createvisualtask AnimTask_TmFx, 5, 2400 @ stars STEEL
	delay 20
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2401 @ stars STEEL
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2402 @ bigstar STEEL
	createvisualtask AnimTask_TmFx, 5, 2403 @ stars GOLD
	delay 18
	createvisualtask AnimTask_TmFx, 5, 2404 @ shock GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 2405 @ stars GOLD
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMetalSound::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2406 @ wave STEEL
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 80
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2407 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 2408 @ notes SOUND
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 7, 27)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIronDefense::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2409 @ shield STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2410 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2411 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2412 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2413 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGyroBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 5, 59
	createvisualtask AnimTask_TmFx, 5, 2414 @ ring STEEL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2415 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2416 @ sparks GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMetalBurst::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1201 @ shield STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2417 @ shards STEEL
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2418 @ shards STEEL
	delay 48
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1365 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1366 @ impact GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMirrorShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2419 @ mirror STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2420 @ beam WHITE
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2151 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2421 @ shards STEEL
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2422 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 2423 @ dots WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlashCannon::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2424 @ orb WHITE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 56
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2425 @ beam STEEL
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2426 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2427 @ sparks WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBulletPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2428 @ fist STEEL
	delay 10
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 9
	createvisualtask AnimTask_TmFx, 5, 2429 @ fist STEEL
	delay 10
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2430 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2431 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIronHead::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 70, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2432 @ shards STEEL
	delay 34
	createvisualtask AnimTask_TmFx, 5, 2433 @ skull STEEL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2434 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2435 @ sparks GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagnetBomb::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2436 @ orb STEEL
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2437 @ orb STEEL
	delay 58
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2438 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 2439 @ impact ELECTRIC
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2440 @ sparks ELECTRIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAutotomize::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 48
	createvisualtask AnimTask_TmFx, 5, 2441 @ shards STEEL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 36
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2442 @ sparks GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeavySlam::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 100, 112
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 62
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 245, 68
	createvisualtask AnimTask_TmFx, 5, 2443 @ ring STEEL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	createvisualtask AnimTask_TmFx, 5, 2444 @ rocks ROCK
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShiftGear::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2445 @ gear STEEL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2446 @ bars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGearGrind::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2447 @ gear STEEL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2448 @ gear STEEL
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2397 @ sparks GOLD
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKingsShield::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2449 @ shield STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2450 @ sigil GOLD
	createvisualtask AnimTask_TmFx, 5, 2451 @ ring GOLD
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGearUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2452 @ gear STEEL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2453 @ gear STEEL
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1203 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1204 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAnchorShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2454 @ anvil STEEL
	delay 50
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 43
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2455 @ ring STEEL
	delay 44
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SINK, 12, 60
	createvisualtask AnimTask_TmFx, 5, 2456 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2457 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSmartStrike::
	setalpha 12, 8
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2458 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 2459 @ cross GOLD
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 2460 @ lance STEEL
	delay 22
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2461 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2462 @ sparks GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSunsteelStrike::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2463 @ sun GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 84
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2464 @ flames FIRE
	delay 42
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2465 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2466 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 1757 @ stars GOLD
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDoubleIronBash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 19
	delay 20
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 2467 @ gear STEEL
	delay 16
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 21
	createvisualtask AnimTask_TmFx, 5, 2468 @ fist STEEL
	delay 22
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2469 @ sparks ELECTRIC
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnapTrap::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2470 @ quake GROUND
	delay 16
	delay 12
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2471 @ jaw STEEL
	createvisualtask AnimTask_TmFx, 5, 2472 @ jaw STEEL
	delay 24
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 60
	createvisualtask AnimTask_TmFx, 5, 2473 @ ring STEEL
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2474 @ leaves GRASS
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBehemothBlade::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2475 @ sword GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 56
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 68
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 38
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2476 @ slash GOLD
	delay 6
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2477 @ slash WHITE
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2478 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1302 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1303 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	createvisualtask AnimTask_TmFx, 5, 2479 @ stars GOLD
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBehemothBash::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2480 @ shield GOLD
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 20
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2481 @ sparks GOLD
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2482 @ shield GOLD
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1796 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2483 @ shock STEEL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	createvisualtask AnimTask_TmFx, 5, 2484 @ shards GOLD
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSteelBeam::
	setalpha 12, 8
	fadetobgfromset BG_STEEL_BEAM_OPPONENT, BG_STEEL_BEAM_PLAYER, BG_STEEL_BEAM_OPPONENT
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2485 @ shards STEEL
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(18, 20, 23)
	createvisualtask AnimTask_TmFx, 5, 2486 @ orb WHITE
	delay 60
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2487 @ beam STEEL
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2488 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -16, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 2489 @ shards STEEL
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSteelRoller::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2490 @ gear STEEL
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 1
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2491 @ shards STEEL
	createvisualtask AnimTask_TmFx, 5, 2492 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 30
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShelter::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2493 @ cocoon STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 80, 80
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1203 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2494 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpinOut::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 5, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 90, 88
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2495 @ puffs STEEL
	delay 44
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2496 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2497 @ sparks GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMakeItRain::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_COIN, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2498 @ dots GOLD
	delay 44
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2499 @ stars GOLD
	delay 44
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2500 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2501 @ stars GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmGigatonHammer::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 88
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 2502 @ anvil STEEL
	delay 26
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 250, 72
	createvisualtask AnimTask_TmFx, 5, 2503 @ ring STEEL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2504 @ rocks ROCK
	createvisualtask AnimTask_TmFx, 5, 2505 @ stars GOLD
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTachyonCutter::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2506 @ slash TEAL
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2507 @ slash TEAL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 45
	delay 10
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2508 @ slash TEAL
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2509 @ slash TEAL
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 867 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2510 @ glyphs TEAL
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHardPress::
	setalpha 12, 8
	fadetobgfromset BG_STEEL_BEAM_OPPONENT, BG_STEEL_BEAM_PLAYER, BG_STEEL_BEAM_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2511 @ panel STEEL
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2512 @ panel STEEL
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, -120, 1
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2513 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1818 @ sparks GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFirePunch::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmFx, 5, 2514 @ flames FIRE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2515 @ fist FIRE
	createvisualtask AnimTask_TmFx, 5, 2516 @ flames FIRE
	delay 20
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2517 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2518 @ pillar FIRE
	delay 22
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEmber::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2519 @ flames FIRE
	delay 58
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2520 @ flames FIRE
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlamethrower::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 6, RGB(13, 5, 0)
	createvisualtask AnimTask_TmFx, 5, 2521 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2522 @ flames FIRE
	delay 20
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2523 @ beam FIRE
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2524 @ beam GOLD
	delay 38
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2525 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2526 @ flames FIRE
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 6, 0, RGB(13, 5, 0)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFireSpin::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2527 @ flames FIRE
	delay 32
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2528 @ vortex FIRE
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2529 @ flames FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFireBlast::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(13, 5, 0)
	createvisualtask AnimTask_TmFx, 5, 2530 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmFx, 5, 2531 @ orb FIRE
	delay 48
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2532 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2533 @ flames FIRE
	delay 44
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 2534 @ bigstar GOLD
	createvisualtask AnimTask_TmFx, 5, 2535 @ flames FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2536 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2537 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlameWheel::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 43
	createvisualtask AnimTask_TmFx, 5, 2538 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 76, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2539 @ flames FIRE
	delay 34
	createvisualtask AnimTask_TmFx, 5, 2540 @ ring FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2541 @ flames FIRE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSacredFire::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2542 @ sigil GOLD
	createvisualtask AnimTask_TmFx, 5, 2543 @ flames GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	delay 36
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2544 @ flames FIRE
	delay 64
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2545 @ pillar GOLD
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2546 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2547 @ feathers GOLD
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHeatWave::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2548 @ wave FIRE
	delay 48
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2549 @ flames FIRE
	delay 62
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 68
	createvisualtask AnimTask_TmFx, 5, 2550 @ flames FIRE
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmWillOWisp::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2551 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2552 @ flames GHOST
	delay 80
	createvisualtask AnimTask_TmFx, 5, 2553 @ flames GHOST
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(31, 13, 0)
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEruption::
	setalpha 12, 8
	fadetobg BG_MAGMA_STORM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 120, 72
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 50
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2554 @ pillar FIRE
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2555 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2556 @ flames FIRE
	delay 18
	createvisualtask AnimTask_TmFx, 5, 2557 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2558 @ flames FIRE
	delay 18
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2559 @ boulder ROCK
	createvisualtask AnimTask_TmFx, 5, 2560 @ flames FIRE
	delay 18
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2561 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2562 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	createvisualtask AnimTask_TmFx, 5, 2563 @ flames FIRE
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBlazeKick::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 72
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2564 @ foot FIRE
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2565 @ flames FIRE
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2566 @ slash FIRE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlastBurn::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2567 @ flames FIRE
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2568 @ surge FIRE
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2569 @ pillar GOLD
	delay 22
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2570 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2571 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	createvisualtask AnimTask_TmFx, 5, 2572 @ flames FIRE
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmOverheat::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(11, 1, 2)
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 2573 @ flames FIRE
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmFx, 5, 2574 @ flames FIRE
	delay 56
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2575 @ beam FIRE
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2353 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2576 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1666 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1667 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	createvisualtask AnimTask_TmFx, 5, 2577 @ flames FIRE
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(11, 1, 2)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlareBlitz::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmFx, 5, 2578 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 63
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2579 @ flames FIRE
	delay 42
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2580 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2466 @ impact FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2581 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -14, 52
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	createvisualtask AnimTask_TmFx, 5, 2582 @ flames FIRE
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFireFang::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2583 @ jaw FIRE
	createvisualtask AnimTask_TmFx, 5, 2584 @ jaw FIRE
	delay 24
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2585 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2586 @ pillar FIRE
	delay 22
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLavaPlume::
	setalpha 12, 8
	fadetobg BG_MAGMA_STORM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 24, 60
	createvisualtask AnimTask_TmFx, 5, 2587 @ flames FIRE
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2588 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2589 @ rocks ROCK
	createvisualtask AnimTask_TmFx, 5, 2590 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMagmaStorm::
	setalpha 12, 8
	fadetobg BG_MAGMA_STORM
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2591 @ vortex FIRE
	delay 46
	createvisualtask AnimTask_TmFx, 5, 2592 @ flames FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2593 @ rocks ROCK
	delay 44
	createvisualtask AnimTask_TmFx, 5, 2594 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 40
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFlameBurst::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2595 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2596 @ flames FIRE
	delay 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2597 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2598 @ impact FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2599 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2600 @ ring GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlameCharge::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 16, 31
	createvisualtask AnimTask_TmFx, 5, 2601 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 74, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2539 @ flames FIRE
	delay 32
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2602 @ flames FIRE
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2603 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 2604 @ sparks RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIncinerate::
	setalpha 12, 8
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2605 @ flames FIRE
	delay 56
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2606 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2607 @ puffs DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmInferno::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2608 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2596 @ flames FIRE
	delay 48
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2569 @ pillar GOLD
	delay 22
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2609 @ vortex FIRE
	delay 28
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 2610 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFirePledge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2611 @ sigil FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2069 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2612 @ flames FIRE
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeatCrash::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 90, 108
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1154 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 235, 64
	createvisualtask AnimTask_TmFx, 5, 2613 @ ring FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2614 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2615 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 26
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSearingShot::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2616 @ flames GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2617 @ orb FIRE
	delay 56
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2618 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2533 @ flames FIRE
	delay 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2619 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 2620 @ impact GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2621 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBlueFlare::
	setalpha 12, 8
	fadetobg BG_FIRE_2
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2622 @ flames WATER
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmFx, 5, 2623 @ orb WATER
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2624 @ pillar WATER
	delay 22
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2625 @ pillar WHITE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2626 @ shock WATER
	createvisualtask AnimTask_TmFx, 5, 2627 @ impact WATER
	createvisualtask AnimTask_TmFx, 5, 2628 @ flames WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFieryDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 100
	createvisualtask AnimTask_TmFx, 5, 2629 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2630 @ flames FIRE
	delay 64
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2631 @ flames FIRE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVCreate::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2632 @ bigstar GOLD
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 100, 84
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2579 @ flames FIRE
	delay 42
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2633 @ slash GOLD
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2634 @ slash GOLD
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1796 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1797 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1798 @ impact FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2635 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2636 @ flames FIRE
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFusionFlare::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2637 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2638 @ flames FIRE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 13, 0)
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2639 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2640 @ flames FIRE
	delay 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2619 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 2620 @ impact GOLD
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2641 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2642 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMysticalFire::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2643 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 2644 @ flames PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2645 @ flames FIRE
	delay 28
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2646 @ vortex PSYCHIC
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2647 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 2648 @ flames PSYCHIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFireLash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2649 @ slash FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 11
	delay 12
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2650 @ slash FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2541 @ flames FIRE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2651 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 2652 @ shards STEEL
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBurnUp::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2587 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 2653 @ flames GOLD
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2654 @ surge FIRE
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2655 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1797 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1798 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmShellTrap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2656 @ cocoon ROCK
	createvisualtask AnimTask_TmFx, 5, 2657 @ flames FIRE
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2658 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1900 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1901 @ impact FIRE
	createvisualtask AnimTask_TmFx, 5, 2659 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMindBlown::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 60
	createvisualtask AnimTask_TmFx, 5, 2660 @ skull WHITE
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmFx, 5, 2661 @ stars GOLD
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	delay 16
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1813 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1814 @ impact FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2662 @ stars PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 2582 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSizzlySlide::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 84, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2663 @ flames FIRE
	delay 38
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2664 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2374 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2541 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPyroBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2665 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2666 @ flames FIRE
	delay 28
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2667 @ foot FIRE
	delay 16
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2668 @ boulder FIRE
	createvisualtask AnimTask_TmFx, 5, 2669 @ flames FIRE
	delay 40
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1345 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 1346 @ impact FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2577 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2670 @ rocks ROCK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBurningJealousy::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2671 @ eye GHOST
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 9, 24)
	createvisualtask AnimTask_TmFx, 5, 2113 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2672 @ surge FIRE
	delay 40
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2673 @ flames GHOST
	createvisualtask AnimTask_TmFx, 5, 2674 @ flames FIRE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRagingFury::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 60
	createvisualtask AnimTask_TmFx, 5, 2675 @ flames FIRE
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2676 @ flames FIRE
	delay 52
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2677 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2678 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTorchSong::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 2679 @ staff FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2680 @ flames FIRE
	delay 72
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2681 @ wave GOLD
	delay 52
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2682 @ flames FIRE
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2683 @ ring FIRE
	createvisualtask AnimTask_TmFx, 5, 2684 @ notes FIRE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 13, 0)
	delay 40
	delay 4
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmArmorCannon::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2685 @ shield STEEL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 2686 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2687 @ shards STEEL
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2688 @ orb FIRE
	createvisualtask AnimTask_TmFx, 5, 2669 @ flames FIRE
	delay 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2689 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 2690 @ impact GOLD
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2691 @ flames FIRE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -12, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBitterBlade::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2692 @ sword GHOST
	createvisualtask AnimTask_TmFx, 5, 2693 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2694 @ slash FIRE
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2695 @ slash GHOST
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2696 @ flames FIRE
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2697 @ dots FIRE
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2698 @ stars FIRE
	createvisualtask AnimTask_TmFx, 5, 2699 @ ring FIRE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlazingTorque::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2700 @ flames FIRE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 31
	delay 32
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2464 @ flames FIRE
	delay 38
	createvisualtask AnimTask_TmFx, 5, 2701 @ gear FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2702 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2703 @ flames FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBurningBulwark::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2704 @ cocoon FIRE
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2705 @ flames FIRE
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2706 @ ring FIRE
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTemperFlare::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 30, 39
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2707 @ flames FIRE
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2708 @ fist FIRE
	delay 22
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2709 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2710 @ flames FIRE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRagnarokFang::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(11, 1, 2)
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1311 @ eye GOLD
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 84, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2711 @ flames DRAGON
	delay 36
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2712 @ jaw FIRE
	createvisualtask AnimTask_TmFx, 5, 2713 @ jaw FIRE
	delay 30
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1125 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2714 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	createvisualtask AnimTask_TmFx, 5, 2715 @ flames FIRE
	createvisualtask AnimTask_TmFx, 5, 2716 @ flames DRAGON
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaterGun::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2717 @ drops WATER
	delay 48
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2718 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHydroPump::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(2, 7, 12)
	createvisualtask AnimTask_TmFx, 5, 2719 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	delay 20
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2720 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 1388 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2721 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2722 @ ring WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 44
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBubbleBeam::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2723 @ bubbles WATER
	delay 78
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2724 @ bubbles WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmClamp::
	setalpha 12, 8
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2725 @ jaw FAIRY
	createvisualtask AnimTask_TmFx, 5, 2726 @ jaw FAIRY
	delay 34
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 60
	createvisualtask AnimTask_TmFx, 5, 2727 @ bubbles WATER
	delay 16
	createvisualtask AnimTask_TmFx, 5, 2728 @ ring WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBubble::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2729 @ bubbles WATER
	delay 82
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2730 @ bubbles WATER
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWithdraw::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 120, 80
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2731 @ cocoon NORMAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1423 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2732 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2733 @ drops WATER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(7, 17, 30)
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaterfall::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 66, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2734 @ drops WATER
	delay 34
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2735 @ pillar WATER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2736 @ pillar WATER
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 30, 60
	createvisualtask AnimTask_TmFx, 5, 2737 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSplash::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 34, 31
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2738 @ drops WATER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 34, 40
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2739 @ surge WATER
	delay 34
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2740 @ drops WATER
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrabhammer::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 54, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 2741 @ claw WATER
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2742 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2743 @ drops WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOctazooka::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2744 @ boulder DARK
	createvisualtask AnimTask_TmFx, 5, 2745 @ drops DARK
	delay 40
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2746 @ drops DARK
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2747 @ cloud DARK
	delay 60
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWhirlpool::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2748 @ vortex WATER
	delay 46
	createvisualtask AnimTask_TmFx, 5, 2749 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 1
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2750 @ drops WATER
	delay 72
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaterSpout::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 120, 72
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmFx, 5, 2751 @ pillar WATER
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2752 @ drops WATER
	delay 44
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2753 @ pillar WATER
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2754 @ drops WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 34
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMuddyWater::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2755 @ surge GROUND
	delay 50
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2756 @ surge WATER
	delay 44
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2757 @ drops GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmWaterSport::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 16, 48
	createvisualtask AnimTask_TmFx, 5, 2758 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 2759 @ drops WATER
	delay 20
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaterPulse::
	setalpha 12, 8
	fadetobg BG_WATER_PULSE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2760 @ orb WATER
	delay 36
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2761 @ ring WATER
	delay 52
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2762 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2763 @ drops WATER
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHydroCannon::
	setalpha 12, 8
	fadetobg BG_HYDRO_CANNON
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2764 @ drops WATER
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmFx, 5, 2765 @ orb WATER
	delay 60
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2766 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2767 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2626 @ shock WATER
	createvisualtask AnimTask_TmFx, 5, 2627 @ impact WATER
	createvisualtask AnimTask_TmFx, 5, 2768 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -12, 52
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBrine::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2769 @ orb WATER
	createvisualtask AnimTask_TmFx, 5, 2770 @ bubbles WATER
	delay 44
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2771 @ surge WATER
	delay 34
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2772 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2773 @ stars WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAquaRing::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2774 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2775 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2776 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2777 @ ring WATER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAquaTail::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 64
	delay 36
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2778 @ surge WATER
	delay 16
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2779 @ slash WATER
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2780 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAquaJet::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 80
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2781 @ slash WATER
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2782 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoak::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2783 @ drops WATER
	delay 44
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2784 @ pillar WATER
	delay 22
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmFx, 5, 2785 @ drops WATER
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmScald::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2786 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2787 @ beam FIRE
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2788 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 2789 @ drops WATER
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaterPledge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2790 @ sigil WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2791 @ pillar WATER
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2792 @ drops WATER
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRazorShell::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2793 @ claw WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2794 @ slash WATER
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2795 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2796 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSteamEruption::
	setalpha 12, 8
	fadetobg BG_FIRE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2797 @ puffs WHITE
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	delay 24
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2798 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2799 @ beam FIRE
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2800 @ pillar WHITE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2801 @ puffs WHITE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmWaterShuriken::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2802 @ flower WATER
	delay 20
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2803 @ drops WATER
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOriginPulse::
	setalpha 12, 8
	fadetobg BG_WATER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2804 @ sigil WATER
	createvisualtask AnimTask_TmFx, 5, 2805 @ drops WATER
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	delay 48
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2806 @ orb WATER
	delay 20
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2807 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2808 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2809 @ shock WATER
	createvisualtask AnimTask_TmFx, 5, 2810 @ impact WATER
	createvisualtask AnimTask_TmFx, 5, 2811 @ drops WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 36
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSparklingAria::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 2812 @ staff WATER
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2813 @ bubbles WATER
	delay 84
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2814 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 2815 @ stars WHITE
	delay 44
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLiquidation::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 78, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2816 @ drops WATER
	delay 34
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 7
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2817 @ surge WATER
	delay 8
	createvisualtask AnimTask_TmFx, 5, 2818 @ shock WATER
	createvisualtask AnimTask_TmFx, 5, 2819 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 52
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSplishySplash::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2820 @ surge WATER
	delay 48
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2821 @ surge TEAL
	delay 40
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2822 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 2823 @ drops WATER
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBouncyBubble::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2824 @ orb WATER
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2825 @ orb WATER
	createvisualtask AnimTask_TmFx, 5, 2826 @ drops WATER
	delay 56
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2827 @ bubbles WATER
	delay 12
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2828 @ bubbles WATER
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2829 @ bubbles WATER
	createvisualtask AnimTask_TmFx, 5, 2830 @ ring WATER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnipeShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2831 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2832 @ cross WATER
	delay 40
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2833 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2834 @ beam WHITE
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2835 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2836 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFishiousRend::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 80, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2816 @ drops WATER
	delay 34
	createvisualtask AnimTask_TmFx, 5, 2837 @ shark WATER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2838 @ jaw WATER
	createvisualtask AnimTask_TmFx, 5, 2839 @ jaw WATER
	delay 24
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2840 @ drops WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmLifeDew::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2841 @ drops WATER
	delay 36
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2842 @ ring WATER
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2776 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2777 @ ring WATER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlipTurn::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 92
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2843 @ slash WATER
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2844 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2845 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSurgingStrikes::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2846 @ fist WATER
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2847 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2848 @ slash WATER
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWaveCrash::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 51
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2849 @ drops WATER
	delay 40
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2850 @ surge WATER
	delay 12
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2851 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -14, 52
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmTripleDive::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 50, 44
	delay 24
	createvisualtask AnimTask_TmFx, 5, 2852 @ orb WATER
	delay 26
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2853 @ drops WATER
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJetPunch::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 68
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 26
	createvisualtask AnimTask_TmFx, 5, 2854 @ fist WATER
	createvisualtask AnimTask_TmFx, 5, 2855 @ drops WATER
	delay 20
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2856 @ drops WATER
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2857 @ slash WATER
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAquaStep::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 68
	createvisualtask AnimTask_TmFx, 5, 2858 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 2859 @ foot WATER
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 27
	delay 8
	createvisualtask AnimTask_TmFx, 5, 2860 @ foot WATER
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2861 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChillingWater::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2862 @ drops WATER
	delay 52
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2863 @ flakes ICE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1600 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 1601 @ drops WATER
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(7, 17, 30)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAquaCutter::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2864 @ slash WATER
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2865 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2866 @ beam WHITE
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2867 @ slash WATER
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2868 @ drops WATER
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHydroSteam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2869 @ sun GOLD
	createvisualtask AnimTask_TmFx, 5, 2870 @ drops WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	delay 24
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2871 @ beam WATER
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2872 @ beam GOLD
	delay 38
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2801 @ puffs WHITE
	createvisualtask AnimTask_TmFx, 5, 2836 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTidalDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 18, 120
	createvisualtask AnimTask_TmFx, 5, 2873 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 2874 @ surge WATER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	delay 72
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2732 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 2875 @ drops WATER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmFx, 5, 2876 @ surge WATER
	delay 40
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVineWhip::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 14, 48
	delay 20
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2877 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 9
	delay 10
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2878 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2879 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAbsorb::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2880 @ ring GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2881 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2882 @ dots GRASS
	createvisualtask AnimTask_TmFx, 5, 2883 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMegaDrain::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2884 @ ring GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2885 @ dots GRASS
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2886 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1735 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeechSeed::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2887 @ dots GOLD
	delay 68
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2888 @ flower GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2889 @ flower GRASS
	delay 16
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2890 @ dots GRASS
	delay 60
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrowth::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2891 @ sun GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_GROW, 70, 88
	createvisualtask AnimTask_TmFx, 5, 2892 @ leaves GRASS
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2893 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 2894 @ leaves GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(9, 23, 8)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRazorLeaf::
	setalpha 12, 8
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2895 @ leaves GRASS
	delay 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2896 @ slash GRASS
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2897 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2898 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSolarBeam::
	choosetwoturnanim TmSolarBeam_Turn1, TmSolarBeam_Turn2
	end
TmSolarBeam_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(12, 9, 2)
	createvisualtask AnimTask_TmFx, 5, 2899 @ sun GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2900 @ dots GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 2901 @ orb GOLD
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end
TmSolarBeam_Turn2:
	setalpha 12, 8
	fadetobgfromset BG_SOLAR_BEAM_OPPONENT, BG_SOLAR_BEAM_PLAYER, BG_SOLAR_BEAM_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2902 @ orb GOLD
	delay 20
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2903 @ beam GRASS
	delay 6
	createvisualtask AnimTask_TmFx, 5, 2904 @ beam GOLD
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2905 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2906 @ impact GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 34
	createvisualtask AnimTask_TmFx, 5, 2907 @ leaves GRASS
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStunSpore::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2908 @ dots ELECTRIC
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2909 @ cloud ELECTRIC
	delay 60
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2910 @ bolt ELECTRIC
	delay 14
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSleepPowder::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2911 @ dots GRASS
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2912 @ cloud GRASS
	delay 60
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2913 @ bubbles PSYCHIC
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPetalDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 100
	createvisualtask AnimTask_TmFx, 5, 2914 @ petals FAIRY
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	delay 52
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2915 @ petals FAIRY
	delay 64
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2916 @ vortex FAIRY
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2917 @ petals FAIRY
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpore::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2918 @ flower RED
	delay 16
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2919 @ dots GRASS
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2920 @ cloud GRASS
	delay 60
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2921 @ bubbles GRASS
	delay 40
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCottonSpore::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2922 @ puffs WHITE
	delay 90
	createvisualtask AnimTask_TmFx, 5, 2923 @ puffs WHITE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1456 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 2924 @ puffs WHITE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGigaDrain::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(3, 9, 3)
	createvisualtask AnimTask_TmFx, 5, 2925 @ ring GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 90, 68
	createvisualtask AnimTask_TmFx, 5, 2926 @ dots GRASS
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2927 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2928 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 8
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(3, 9, 3)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSynthesis::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2899 @ sun GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2892 @ leaves GRASS
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	delay 36
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2929 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 2011 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIngrain::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2930 @ web GROUND
	delay 24
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2931 @ dots GRASS
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2932 @ dots GRASS
	createvisualtask AnimTask_TmFx, 5, 2011 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNeedleArm::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2933 @ fist GRASS
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2934 @ spike GRASS
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2935 @ spike GRASS
	delay 22
	createvisualtask AnimTask_TmFx, 5, 2936 @ leaves GRASS
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAromatherapy::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2937 @ petals FAIRY
	delay 20
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2938 @ cloud FAIRY
	delay 60
	delay 20
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2939 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 2940 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrassWhistle::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2941 @ notes GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 5, 80
	delay 64
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2942 @ leaves GRASS
	delay 84
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2943 @ bubbles GRASS
	delay 40
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBulletSeed::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2944 @ drill GOLD
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2945 @ leaves GRASS
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrenzyPlant::
	setalpha 12, 8
	fadetobg BG_LEAF_STORM
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 50
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2946 @ spike GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2947 @ spike GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2948 @ spike GRASS
	delay 16
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 30, 60
	createvisualtask AnimTask_TmFx, 5, 2949 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 2950 @ rocks GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 36
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMagicalLeaf::
	setalpha 12, 8
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2951 @ leaves PSYCHIC
	delay 68
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2952 @ leaves GRASS
	delay 8
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2953 @ leaves PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeafBlade::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2954 @ sword GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2955 @ slash GRASS
	delay 6
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2290 @ slash GOLD
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2956 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWorrySeed::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2957 @ dots GOLD
	delay 68
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2958 @ flower GRASS
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 72
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2959 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 2960 @ leaves GRASS
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(9, 23, 8)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSeedBomb::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2961 @ cocoon GRASS
	createvisualtask AnimTask_TmFx, 5, 2962 @ leaves GRASS
	delay 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2963 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2964 @ impact GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2965 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 2966 @ dots GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 16
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEnergyBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2967 @ leaves GRASS
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 2968 @ orb GRASS
	delay 48
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2969 @ orb GRASS
	createvisualtask AnimTask_TmFx, 5, 2970 @ leaves GRASS
	delay 44
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2905 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2906 @ impact GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2327 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 2971 @ dots GRASS
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeafStorm::
	setalpha 12, 8
	fadetobg BG_LEAF_STORM
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2972 @ leaves GRASS
	delay 24
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2973 @ vortex GRASS
	delay 32
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2974 @ slash GRASS
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2975 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2976 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPowerWhip::
	setalpha 12, 8
	fadetobgfromset BG_IMPACT_OPPONENT, BG_IMPACT_PLAYER, BG_IMPACT_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 20, 52
	delay 28
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2977 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 2978 @ shock GRASS
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2979 @ slash GRASS
	createvisualtask AnimTask_TmFx, 5, 2980 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmGrassKnot::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2981 @ web GRASS
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 30, 1
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2982 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 2983 @ leaves GRASS
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWoodHammer::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 60, 71
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 46
	createvisualtask AnimTask_TmFx, 5, 2984 @ drum GRASS
	delay 26
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 220, 60
	createvisualtask AnimTask_TmFx, 5, 2978 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2985 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 2986 @ shards GROUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -12, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSeedFlare::
	setalpha 12, 8
	fadetobg BG_GRASSY_TERRAIN
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 2987 @ dots GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	delay 52
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(29, 31, 22)
	createvisualtask AnimTask_TmFx, 5, 2988 @ shock GRASS
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2989 @ wave GRASS
	delay 36
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2990 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2991 @ impact GRASS
	createvisualtask AnimTask_TmFx, 5, 2992 @ petals FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmGrassPledge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 2993 @ sigil GRASS
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2994 @ pillar GRASS
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 2995 @ leaves GRASS
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHornLeech::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 64, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2996 @ leaves GRASS
	delay 30
	createvisualtask AnimTask_TmFx, 5, 2997 @ lance GRASS
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2998 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1735 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLeafTornado::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2999 @ vortex GRASS
	delay 24
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3000 @ vortex GRASS
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3001 @ leaves GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 1809 @ leaves GRASS
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCottonGuard::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3002 @ puffs WHITE
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3003 @ cloud WHITE
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1939 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3004 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 3005 @ puffs WHITE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 27, 29)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmForestsCurse::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(3, 9, 3)
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3006 @ spike GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3007 @ spike GRASS
	delay 16
	createvisualtask AnimTask_TmFx, 5, 3008 @ sigil GRASS
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3009 @ leaves GRASS
	delay 52
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(3, 9, 3)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPetalBlizzard::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3010 @ vortex FAIRY
	delay 40
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3011 @ petals FAIRY
	delay 74
	createvisualtask AnimTask_TmFx, 5, 3012 @ petals FAIRY
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3013 @ petals FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpikyShield::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3014 @ shield GRASS
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3015 @ spike GRASS
	createvisualtask AnimTask_TmFx, 5, 3016 @ ring GRASS
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSappySeed::
	setalpha 12, 8
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3017 @ cocoon GRASS
	createvisualtask AnimTask_TmFx, 5, 3018 @ leaves GRASS
	delay 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2963 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 2964 @ impact GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3019 @ flower GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3020 @ flower GRASS
	delay 16
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3021 @ dots GRASS
	delay 60
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSolarBlade::
	choosetwoturnanim TmSolarBlade_Turn1, TmSolarBlade_Turn2
	end
TmSolarBlade_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(12, 9, 2)
	createvisualtask AnimTask_TmFx, 5, 2899 @ sun GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2900 @ dots GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 3022 @ sword GOLD
	delay 68
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(12, 9, 2)
	waitforvisualfinish
	blendoff
	end
TmSolarBlade_Turn2:
	setalpha 12, 8
	fadetobgfromset BG_SOLAR_BEAM_OPPONENT, BG_SOLAR_BEAM_PLAYER, BG_SOLAR_BEAM_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 56, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3023 @ slash GOLD
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3024 @ slash WHITE
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3025 @ pillar GOLD
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3026 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmLeafage::
	setalpha 12, 8
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3027 @ leaves GRASS
	delay 56
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3028 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStrengthSap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3029 @ ring RED
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3030 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3031 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3032 @ dots GOLD
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1735 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 1736 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTropKick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 60
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3033 @ foot GRASS
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3034 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 3035 @ stars GOLD
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3036 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3037 @ petals RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrumBeating::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3038 @ drum GRASS
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_M_BELLY_DRUM, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3039 @ spike GRASS
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3040 @ spike GRASS
	delay 16
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 1809 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBranchPoke::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 42, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3041 @ lance GRASS
	delay 22
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3042 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAppleAcid::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3043 @ boulder RED
	delay 50
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3044 @ drops ACID
	playsewithpan SE_TM_A_GOO, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3045 @ bubbles ACID
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3046 @ ring ACID
	createvisualtask AnimTask_TmFx, 5, 3047 @ drops ACID
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(17, 26, 4)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGravApple::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3048 @ boulder RED
	delay 26
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 180, 52
	createvisualtask AnimTask_TmFx, 5, 3049 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3050 @ leaves GRASS
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3051 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 3052 @ shards STEEL
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrassyGlide::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3053 @ ring GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 84
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	delay 34
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3054 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3055 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJungleHealing::
	setalpha 12, 8
	fadetobg BG_GRASSY_TERRAIN
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3056 @ leaves GRASS
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3057 @ leaves GRASS
	delay 40
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3058 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 2011 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 16
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmChloroblast::
	setalpha 12, 8
	fadetobg BG_CHLOROBLAST
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 3059 @ leaves GRASS
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 3060 @ orb GRASS
	delay 56
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3061 @ beam GRASS
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3062 @ beam GOLD
	delay 38
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3063 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 3064 @ impact GRASS
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -16, 56
	createvisualtask AnimTask_TmFx, 5, 3065 @ leaves GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpicyExtract::
	setalpha 12, 8
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3066 @ drops RED
	delay 56
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=12, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3067 @ flames FIRE
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1790 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1791 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 32
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlowerTrick::
	setalpha 12, 8
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3068 @ flower FAIRY
	createvisualtask AnimTask_TmFx, 5, 3069 @ petals FAIRY
	delay 48
	delay 4
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3070 @ shock FAIRY
	createvisualtask AnimTask_TmFx, 5, 3071 @ impact FAIRY
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3072 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 3073 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTrailblaze::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 74, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3074 @ leaves GRASS
	delay 32
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3075 @ leaves GRASS
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3076 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 3077 @ leaves GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(9, 23, 8)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMatchaGotcha::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3078 @ orb GRASS
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3079 @ bubbles GRASS
	delay 56
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3080 @ puffs WHITE
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3081 @ dots GRASS
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3082 @ stars GRASS
	createvisualtask AnimTask_TmFx, 5, 3083 @ ring GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderPunch::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3084 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3085 @ fist ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3086 @ sparks ELECTRIC
	delay 20
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3087 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3088 @ bolt ELECTRIC
	delay 14
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderShock::
	setalpha 12, 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3089 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3090 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 1
	createvisualtask AnimTask_TmFx, 5, 3091 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 52
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderbolt::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(13, 10, 1)
	createvisualtask AnimTask_TmFx, 5, 3092 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	delay 24
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3093 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3094 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3095 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 28)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmFx, 5, 3096 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3097 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderWave::
	setalpha 12, 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3098 @ ring ELECTRIC
	delay 52
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3099 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 68
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunder::
	setalpha 12, 8
	fadetobg BG_THUNDER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3100 @ cloud DARK
	delay 24
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3101 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3102 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3103 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3104 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3105 @ pillar GOLD
	delay 22
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3106 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3107 @ impact ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3108 @ sparks ELECTRIC
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpark::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3109 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 66, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3110 @ sparks ELECTRIC
	delay 32
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3111 @ sparks ELECTRIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmZapCannon::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(13, 10, 1)
	createvisualtask AnimTask_TmFx, 5, 3112 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3113 @ orb ELECTRIC
	delay 56
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3114 @ orb ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3115 @ sparks ELECTRIC
	delay 56
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3116 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3117 @ impact ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3118 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3119 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 28
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCharge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3120 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3121 @ bolt ELECTRIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(31, 25, 3)
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3122 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3123 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmShockWave::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3124 @ orb ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3125 @ shock ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3126 @ wave ELECTRIC
	delay 36
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3127 @ sparks ELECTRIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVoltTackle::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(13, 10, 1)
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 3128 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 100, 65
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3129 @ sparks ELECTRIC
	delay 42
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3130 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3131 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3132 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3133 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3134 @ impact ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -16, 56
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3135 @ sparks ELECTRIC
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagnetRise::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 20, 120
	createvisualtask AnimTask_TmFx, 5, 3136 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3137 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 80
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3122 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3138 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderFang::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3139 @ jaw ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3140 @ jaw ELECTRIC
	delay 24
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2822 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 3141 @ sparks ELECTRIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDischarge::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3142 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3143 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3144 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 3145 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 3146 @ sparks ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChargeBeam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3147 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	delay 24
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3148 @ beam ELECTRIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3149 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3150 @ sparks ELECTRIC
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3151 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3152 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmElectroBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3153 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3154 @ orb ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3155 @ sparks ELECTRIC
	delay 44
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3156 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3157 @ ring ELECTRIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmVoltSwitch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 92
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3158 @ slash ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3159 @ bolt ELECTRIC
	delay 14
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3111 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3160 @ sparks ELECTRIC
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmElectroweb::
	setalpha 12, 8
	playsewithpan SE_TM_A_WEB, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3161 @ web ELECTRIC
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3162 @ web ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3163 @ sparks ELECTRIC
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3164 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3165 @ dots ELECTRIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWildCharge::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 16, 27
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 86, 53
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3166 @ sparks ELECTRIC
	delay 38
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3144 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3145 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3167 @ sparks ELECTRIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -12, 44
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBoltStrike::
	setalpha 12, 8
	fadetobg BG_BOLT_STRIKE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(7, 17, 30)
	createvisualtask AnimTask_TmFx, 5, 3168 @ sparks WATER
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(7, 17, 30)
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 100, 84
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3169 @ sparks WATER
	delay 42
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3170 @ bolt WATER
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3171 @ bolt WATER
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3172 @ bolt WATER
	delay 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2809 @ shock WATER
	createvisualtask AnimTask_TmFx, 5, 2810 @ impact WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	createvisualtask AnimTask_TmFx, 5, 3173 @ sparks ELECTRIC
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFusionBolt::
	setalpha 12, 8
	fadetobg BG_THUNDER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3174 @ bolt ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 96, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3175 @ sparks TEAL
	delay 40
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3176 @ bolt TEAL
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3177 @ bolt TEAL
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3178 @ bolt TEAL
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3179 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIonDeluge::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(13, 10, 1)
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3180 @ sparks ELECTRIC
	delay 44
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3181 @ dots WHITE
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3182 @ ring ELECTRIC
	delay 60
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(13, 10, 1)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmParabolicCharge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3183 @ shock ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3184 @ wave ELECTRIC
	delay 34
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3185 @ sparks ELECTRIC
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3186 @ sparks ELECTRIC
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3187 @ sparks GOLD
	createvisualtask AnimTask_TmFx, 5, 3188 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmElectrify::
	setalpha 12, 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3189 @ bolt ELECTRIC
	delay 14
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3190 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3191 @ sparks ELECTRIC
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEerieImpulse::
	setalpha 12, 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3192 @ ring ELECTRIC
	delay 52
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3193 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3194 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagneticFlux::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3195 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3196 @ dots STEEL
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1203 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 1204 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNuzzle::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3197 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 3, 1
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3198 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3199 @ hearts FAIRY
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmZingZap::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 31
	createvisualtask AnimTask_TmFx, 5, 3200 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 68, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3110 @ sparks ELECTRIC
	delay 30
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 24, 40
	createvisualtask AnimTask_TmFx, 5, 3201 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3202 @ bolt ELECTRIC
	delay 14
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPlasmaFists::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3203 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3204 @ fist ELECTRIC
	delay 22
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 21
	createvisualtask AnimTask_TmFx, 5, 3205 @ fist ELECTRIC
	delay 22
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3206 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3207 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3208 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3209 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3210 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmZippyZap::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 68
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3211 @ slash GOLD
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3212 @ slash ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3201 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3213 @ cross WHITE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPikaPapow::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3214 @ hearts FAIRY
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 3215 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	delay 32
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3216 @ bolt GOLD
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3217 @ bolt GOLD
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3218 @ bolt GOLD
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3219 @ bolt GOLD
	delay 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3220 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 3221 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 40
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBuzzyBuzz::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3222 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	delay 24
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3223 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3224 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3225 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3226 @ sparks ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 25, 3)
	createvisualtask AnimTask_TmFx, 5, 3227 @ sparks ELECTRIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBoltBeak::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 82, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3228 @ sparks ELECTRIC
	delay 34
	createvisualtask AnimTask_TmFx, 5, 3229 @ drill ELECTRIC
	delay 22
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3230 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3231 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3232 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3233 @ feathers FLYING
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAuraWheel::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 5, 47
	createvisualtask AnimTask_TmFx, 5, 3234 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 88, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3235 @ sparks ELECTRIC
	delay 36
	createvisualtask AnimTask_TmFx, 5, 3236 @ ring ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3167 @ sparks ELECTRIC
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3237 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 3238 @ dots GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOverdrive::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3239 @ guitar ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3240 @ staff SOUND
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3241 @ wave ELECTRIC
	delay 52
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3242 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_TmFx, 5, 3243 @ bolt ELECTRIC
	delay 14
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3244 @ notes SOUND
	createvisualtask AnimTask_TmFx, 5, 3245 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRisingVoltage::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3246 @ ring ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3247 @ pillar ELECTRIC
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3248 @ bolt ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3249 @ bolt ELECTRIC
	delay 12
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3232 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderCage::
	setalpha 12, 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1799 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3250 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3251 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3252 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3253 @ bolt ELECTRIC
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 100
	createvisualtask AnimTask_TmFx, 5, 3254 @ sparks ELECTRIC
	delay 60
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWildboltStorm::
	setalpha 12, 8
	fadetobg BG_HURRICANE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3255 @ vortex ELECTRIC
	delay 36
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3256 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3257 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3258 @ bolt ELECTRIC
	delay 10
	createvisualtask AnimTask_TmFx, 5, 3259 @ bolt ELECTRIC
	delay 10
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 80
	createvisualtask AnimTask_TmFx, 5, 3260 @ sparks ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 26
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmElectroDrift::
	setalpha 12, 8
	fadetobg BG_THUNDER
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 100, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3261 @ sparks ELECTRIC
	delay 40
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3262 @ slash TEAL
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 12 @ impact GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3263 @ shock TEAL
	createvisualtask AnimTask_TmFx, 5, 3264 @ impact TEAL
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3265 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3266 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3267 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3268 @ sparks TEAL
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDoubleShock::
	setalpha 12, 8
	fadetobg BG_MAX_LIGHTNING
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 3269 @ sparks ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3270 @ sparks ELECTRIC
	delay 36
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3271 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3272 @ bolt ELECTRIC
	delay 8
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3273 @ bolt WHITE
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3274 @ bolt WHITE
	delay 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	createvisualtask AnimTask_TmFx, 5, 3275 @ sparks ELECTRIC
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmElectroShot::
	choosetwoturnanim TmElectroShot_Turn1, TmElectroShot_Turn2
	end
TmElectroShot_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(13, 10, 1)
	createvisualtask AnimTask_TmFx, 5, 3276 @ sparks ELECTRIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 25, 3)
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3277 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3278 @ cross RED
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3279 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3280 @ sparks ELECTRIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 25, 3)
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(13, 10, 1)
	waitforvisualfinish
	blendoff
	end
TmElectroShot_Turn2:
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3281 @ orb ELECTRIC
	delay 16
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3282 @ beam ELECTRIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3283 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3284 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3285 @ impact ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3286 @ sparks ELECTRIC
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThunderclap::
	setalpha 12, 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3287 @ bolt ELECTRIC
	delay 14
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3288 @ shock ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3289 @ sparks ELECTRIC
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSupercellSlam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3290 @ cloud DARK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 110, 108
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3101 @ bolt ELECTRIC
	delay 2
	playsewithpan SE_TM_HIT_ELECTRIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 230, 60
	createvisualtask AnimTask_TmFx, 5, 3291 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3292 @ shock ELECTRIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	createvisualtask AnimTask_TmFx, 5, 3293 @ sparks ELECTRIC
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsybeam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3294 @ dots PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 10, 19)
	delay 16
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3295 @ ring PSYCHIC
	delay 44
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3296 @ glyphs PSYCHIC
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConfusion::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1525 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3297 @ ring PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 1
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3298 @ glyphs PSYCHIC
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychic::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3299 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 14, 39
	createvisualtask AnimTask_TmFx, 5, 3300 @ ring PSYCHIC
	delay 40
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, -90, 60
	createvisualtask AnimTask_TmFx, 5, 3301 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3302 @ glyphs PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHypnosis::
	setalpha 12, 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3303 @ ring PSYCHIC
	delay 68
	createvisualtask AnimTask_TmFx, 5, 3304 @ eye PSYCHIC
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2913 @ bubbles PSYCHIC
	delay 40
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMeditate::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 14, 120
	createvisualtask AnimTask_TmFx, 5, 3305 @ sigil PSYCHIC
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3306 @ dots GOLD
	delay 68
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1447 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3307 @ bars PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAgility::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 80
	createvisualtask AnimTask_TmFx, 5, 3308 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 3309 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 3310 @ slash WHITE
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3311 @ puffs WHITE
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3312 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 3313 @ dots GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBarrier::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3314 @ panel PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3315 @ ring PSYCHIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLightScreen::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3316 @ panel GOLD
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3317 @ stars GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmReflect::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3318 @ panel WATER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2410 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2411 @ cross WHITE
	delay 24
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKinesis::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3319 @ baton STEEL
	createvisualtask AnimTask_TmFx, 5, 3320 @ cross WHITE
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 72
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3321 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3322 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDreamEater::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1420 @ bubbles PSYCHIC
	delay 40
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3323 @ cloud DARK
	delay 60
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3324 @ jaw GHOST
	createvisualtask AnimTask_TmFx, 5, 3325 @ jaw GHOST
	delay 24
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3326 @ orb PSYCHIC
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3327 @ stars PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3328 @ ring PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	delay 44
	delay 8
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPsywave::
	setalpha 12, 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3329 @ wave PSYCHIC
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 10, 1
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3330 @ glyphs PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRest::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 60, 120
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3331 @ bubbles PSYCHIC
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1411 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1412 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMirrorCoat::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3332 @ mirror PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2410 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2411 @ cross WHITE
	delay 24
	delay 12
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3333 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3334 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2327 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3335 @ shards PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagicCoat::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3336 @ shield PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3337 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3338 @ stars PSYCHIC
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTrick::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 68
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1593 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1594 @ orb TEAL
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3339 @ glyphs PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3298 @ glyphs PSYCHIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRolePlay::
	setalpha 12, 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3340 @ glyphs PSYCHIC
	delay 60
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	createvisualtask AnimTask_TmFx, 5, 3341 @ ring PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSkillSwap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3342 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3343 @ sigil PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3344 @ orb GOLD
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3345 @ orb TEAL
	delay 60
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmImprison::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3346 @ sigil RED
	createvisualtask AnimTask_TmFx, 5, 3347 @ ring RED
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3348 @ mute RED
	delay 64
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLusterPurge::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3349 @ dots WHITE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmFx, 5, 3350 @ orb WHITE
	delay 56
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3351 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3352 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3353 @ stars WHITE
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMistBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3354 @ puffs WHITE
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmFx, 5, 3355 @ orb PSYCHIC
	delay 48
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3356 @ orb WHITE
	createvisualtask AnimTask_TmFx, 5, 3357 @ puffs PSYCHIC
	delay 52
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3358 @ puffs PSYCHIC
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3359 @ cloud PSYCHIC
	delay 60
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCosmicPower::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3360 @ stars GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 3361 @ stars GOLD
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1359 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1360 @ stars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 8
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmExtrasensory::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3362 @ eye PSYCHIC
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 19
	delay 20
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, -90, 1
	createvisualtask AnimTask_TmFx, 5, 3363 @ ring PSYCHIC
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3364 @ glyphs PSYCHIC
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCalmMind::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3365 @ ring PSYCHIC
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 8, 100
	delay 68
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3366 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3367 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 3368 @ orb PSYCHIC
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychoBoost::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3369 @ glyphs PSYCHIC
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 3370 @ orb PSYCHIC
	delay 64
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3371 @ orb PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3372 @ glyphs PSYCHIC
	delay 48
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3373 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3374 @ impact PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3375 @ glyphs PSYCHIC
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMiracleEye::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3376 @ eye PSYCHIC
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3377 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3378 @ cross PSYCHIC
	delay 40
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3379 @ sigil PSYCHIC
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHealingWish::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(13, 7, 10)
	createvisualtask AnimTask_TmFx, 5, 3380 @ stars GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3381 @ pillar GOLD
	delay 52
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	createvisualtask AnimTask_TmFx, 5, 3382 @ stars GOLD
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3383 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 3384 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 12
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(13, 7, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychoShift::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3385 @ bubbles POISON
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(21, 8, 25)
	delay 20
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3386 @ orb POISON
	createvisualtask AnimTask_TmFx, 5, 3387 @ glyphs PSYCHIC
	delay 52
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(21, 8, 25)
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHealBlock::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3388 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1559 @ cross RED
	createvisualtask AnimTask_TmFx, 5, 3389 @ mute RED
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3390 @ ring PSYCHIC
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerTrick::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3391 @ orb RED
	createvisualtask AnimTask_TmFx, 5, 3392 @ orb WATER
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 68
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1447 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 1527 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerSwap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3393 @ sigil RED
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3394 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 3395 @ orb TEAL
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3396 @ orb RED
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3397 @ orb RED
	delay 60
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGuardSwap::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3398 @ sigil WATER
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3394 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 3395 @ orb TEAL
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3399 @ orb WATER
	delay 8
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3400 @ orb WATER
	delay 60
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeartSwap::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1593 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1594 @ orb TEAL
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3401 @ hearts FAIRY
	delay 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3402 @ hearts FAIRY
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3403 @ hearts FAIRY
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmZenHeadbutt::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3404 @ sigil PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3405 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3406 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3407 @ glyphs PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychoCut::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3408 @ slash PSYCHIC
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3409 @ slash PSYCHIC
	delay 6
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3410 @ slash PSYCHIC
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3411 @ glyphs PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGravity::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3412 @ ring PSYCHIC
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 44
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 150, 80
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 150, 80
	createvisualtask AnimTask_TmFx, 5, 3413 @ dots PSYCHIC
	delay 80
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmLunarDance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(13, 4, 7)
	createvisualtask AnimTask_TmFx, 5, 3414 @ moon GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 16, 51
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 52
	createvisualtask AnimTask_TmFx, 5, 3415 @ stars GOLD
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3416 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 2940 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 12
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGuardSplit::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3417 @ shards WATER
	createvisualtask AnimTask_TmFx, 5, 3418 @ shards WATER
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	delay 52
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3419 @ shards WATER
	delay 4
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3420 @ shards WATER
	delay 60
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerSplit::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3421 @ flames RED
	createvisualtask AnimTask_TmFx, 5, 3422 @ flames RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	delay 52
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3423 @ flames RED
	delay 4
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3424 @ flames RED
	delay 60
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsyshock::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3425 @ crystal PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3426 @ crystal PSYCHIC
	delay 56
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3427 @ shards PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3428 @ ring PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTelekinesis::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1525 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 40, 140
	createvisualtask AnimTask_TmFx, 5, 3429 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3430 @ glyphs PSYCHIC
	delay 96
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSynchronoise::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3431 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3432 @ shock PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3433 @ ring PSYCHIC
	delay 52
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 48
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3407 @ glyphs PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStoredPower::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3434 @ orb GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3435 @ orb PSYCHIC
	delay 56
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3436 @ glyphs PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3428 @ ring PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHealPulse::
	setalpha 12, 8
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3437 @ ring FAIRY
	delay 52
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3438 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 3439 @ ring FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHeartStamp::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3440 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 3441 @ foot FAIRY
	delay 22
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 170, 48
	createvisualtask AnimTask_TmFx, 5, 3442 @ hearts FAIRY
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsystrike::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3443 @ glyphs PSYCHIC
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 3444 @ orb PSYCHIC
	delay 52
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3445 @ orb PSYCHIC
	delay 54
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 60
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3446 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3447 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3448 @ glyphs PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHyperspaceHole::
	setalpha 12, 8
	fadetobg BG_HYPERSPACE_FURY
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3449 @ ring GOLD
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3450 @ hand PSYCHIC
	delay 26
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3451 @ glyphs PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3452 @ ring PSYCHIC
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmInstruct::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3453 @ hand PSYCHIC
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3454 @ glyphs GOLD
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3455 @ ring PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychicFangs::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3456 @ jaw PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3457 @ jaw PSYCHIC
	delay 24
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3458 @ shards PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3459 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3460 @ ring PSYCHIC
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpeedSwap::
	setalpha 12, 8
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1593 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1594 @ orb TEAL
	createvisualtask AnimTask_TmFx, 5, 3461 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 3462 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 3463 @ slash WHITE
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3464 @ feathers FLYING
	delay 4
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3465 @ feathers FLYING
	delay 60
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPrismaticLaser::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3466 @ crystal WHITE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	createvisualtask AnimTask_TmFx, 5, 3467 @ crystal WHITE
	delay 60
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3468 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3469 @ beam WHITE
	delay 38
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3470 @ beam TEAL
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3471 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3472 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 3473 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	createvisualtask AnimTask_TmFx, 5, 3474 @ shards WHITE
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmNaturesMadness::
	setalpha 12, 8
	fadetobg BG_MISTY_TERRAIN
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3475 @ sigil FAIRY
	playsewithpan SE_TM_A_MOON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3476 @ leaves GRASS
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 120, 1
	createvisualtask AnimTask_TmFx, 5, 3477 @ ring FAIRY
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3478 @ petals FAIRY
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPhotonGeyser::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3479 @ dots WHITE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(26, 27, 29)
	delay 40
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3480 @ pillar WHITE
	delay 28
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3481 @ ring PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3482 @ pillar PSYCHIC
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3483 @ stars WHITE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 34
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmGlitzyGlow::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3484 @ stars GOLD
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3485 @ panel PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1436 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3486 @ stars PSYCHIC
	delay 28
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3487 @ stars PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMagicPowder::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3488 @ dots PSYCHIC
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3489 @ cloud PSYCHIC
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3490 @ sigil PSYCHIC
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmExpandingForce::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3491 @ orb PSYCHIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmFx, 5, 3492 @ ring PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3493 @ wave PSYCHIC
	delay 36
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3494 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3495 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3496 @ glyphs PSYCHIC
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFreezingGlare::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3497 @ eye PSYCHIC
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3498 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3499 @ beam ICE
	delay 38
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3500 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 3501 @ crystal ICE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEerieSpell::
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3502 @ sigil PSYCHIC
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3503 @ glyphs PSYCHIC
	delay 40
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3504 @ glyphs PSYCHIC
	delay 70
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3505 @ sigil GHOST
	createvisualtask AnimTask_TmFx, 5, 3506 @ glyphs PSYCHIC
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPsyshieldBash::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3336 @ shield PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	delay 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 74, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3507 @ glyphs PSYCHIC
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3508 @ shield PSYCHIC
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 222 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3509 @ shards PSYCHIC
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3510 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3511 @ bars PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMysticalPower::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3512 @ sigil TEAL
	createvisualtask AnimTask_TmFx, 5, 3513 @ orb PSYCHIC
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3514 @ orb PSYCHIC
	delay 54
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3515 @ glyphs PSYCHIC
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3516 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3517 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLunarBlessing::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(13, 4, 7)
	createvisualtask AnimTask_TmFx, 5, 3518 @ moon GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3519 @ stars GOLD
	delay 52
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1415 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 12
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTakeHeart::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3520 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 3521 @ stars GOLD
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3522 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3523 @ hearts FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLuminaCrash::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(4, 23, 23)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 40, 60
	createvisualtask AnimTask_TmFx, 5, 3524 @ sigil PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmFx, 5, 3525 @ orb TEAL
	delay 26
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3526 @ shock TEAL
	createvisualtask AnimTask_TmFx, 5, 3527 @ impact TEAL
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2647 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3528 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTwinBeam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1470 @ eye PSYCHIC
	delay 12
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3529 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3530 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3531 @ glyphs PSYCHIC
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsyblade::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3532 @ sword PSYCHIC
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3533 @ slash PSYCHIC
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3534 @ slash ELECTRIC
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3535 @ glyphs PSYCHIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3088 @ bolt ELECTRIC
	delay 14
	delay 32
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIcePunch::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 3536 @ flakes ICE
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3537 @ fist ICE
	createvisualtask AnimTask_TmFx, 5, 3538 @ flakes ICE
	delay 20
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3539 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 3540 @ crystal ICE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMist::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3541 @ cloud ICE
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3542 @ dots WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIceBeam::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(5, 10, 12)
	createvisualtask AnimTask_TmFx, 5, 3543 @ flakes ICE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	delay 28
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3544 @ beam ICE
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3545 @ beam WHITE
	delay 38
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3546 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmFx, 5, 3547 @ flakes ICE
	delay 48
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(5, 10, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBlizzard::
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3548 @ flakes ICE
	delay 16
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3549 @ flakes ICE
	delay 44
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3550 @ vortex WHITE
	delay 28
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3551 @ crystal ICE
	delay 16
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3552 @ crystal ICE
	delay 16
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 26
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHaze::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3553 @ cloud DARK
	delay 60
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3554 @ cloud DARK
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3555 @ puffs DARK
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowderSnow::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3556 @ flakes ICE
	delay 80
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 2863 @ flakes ICE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIcyWind::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3557 @ flakes ICE
	delay 60
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3558 @ wave WHITE
	delay 36
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3559 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 3560 @ flakes ICE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 26, 30)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSheerCold::
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3561 @ flakes ICE
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3562 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 1, 35
	delay 36
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3563 @ shards ICE
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3564 @ shock ICE
	createvisualtask AnimTask_TmFx, 5, 3565 @ impact ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIceBall::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 3, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 64, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3566 @ flakes ICE
	delay 28
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3567 @ boulder ICE
	delay 24
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3568 @ flakes ICE
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIcicleSpear::
	setalpha 12, 8
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3569 @ spike ICE
	delay 20
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3570 @ shards ICE
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAvalanche::
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 40
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3571 @ boulder ICE
	delay 44
	playsewithpan SE_TM_A_RAY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3572 @ puffs WHITE
	delay 44
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3573 @ cloud WHITE
	delay 16
	createvisualtask AnimTask_TmFx, 5, 3574 @ flakes ICE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIceShard::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3575 @ crystal ICE
	delay 28
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3576 @ shards ICE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIceFang::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3577 @ jaw ICE
	createvisualtask AnimTask_TmFx, 5, 3578 @ jaw ICE
	delay 24
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3579 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmFx, 5, 3580 @ flakes ICE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrostBreath::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3581 @ flakes ICE
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	delay 16
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3582 @ puffs WHITE
	delay 12
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3583 @ flakes ICE
	delay 36
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3584 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 3585 @ cross ICE
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlaciate::
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 3586 @ ring ICE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3587 @ crystal ICE
	delay 16
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3588 @ crystal ICE
	delay 16
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3589 @ crystal ICE
	delay 16
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3590 @ flakes ICE
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFreezeShock::
	choosetwoturnanim TmFreezeShock_Turn1, TmFreezeShock_Turn2
	end
TmFreezeShock_Turn1:
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3591 @ flakes ICE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 3592 @ crystal ICE
	createvisualtask AnimTask_TmFx, 5, 3593 @ sparks ELECTRIC
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmFreezeShock_Turn2:
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3594 @ crystal ICE
	createvisualtask AnimTask_TmFx, 5, 3595 @ flakes ICE
	delay 56
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3596 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_TmFx, 5, 3597 @ bolt ELECTRIC
	delay 8
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3598 @ bolt ELECTRIC
	delay 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3599 @ shock ICE
	createvisualtask AnimTask_TmFx, 5, 3600 @ impact ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3601 @ shards ICE
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIceBurn::
	choosetwoturnanim TmIceBurn_Turn1, TmIceBurn_Turn2
	end
TmIceBurn_Turn1:
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3591 @ flakes ICE
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmFx, 5, 3602 @ orb ICE
	createvisualtask AnimTask_TmFx, 5, 3603 @ flames FIRE
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmIceBurn_Turn2:
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3604 @ puffs WHITE
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3605 @ pillar FIRE
	delay 22
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2465 @ shock FIRE
	createvisualtask AnimTask_TmFx, 5, 2466 @ impact FIRE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3606 @ flakes ICE
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIcicleCrash::
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3607 @ spike ICE
	delay 44
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3608 @ crystal ICE
	delay 26
	createvisualtask AnimTask_TmFx, 5, 3609 @ shards ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFreezeDry::
	setalpha 12, 8
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3610 @ beam ICE
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3611 @ beam WATER
	delay 38
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3612 @ crystal WATER
	delay 16
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3613 @ drops WATER
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3614 @ flakes WHITE
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAuroraVeil::
	setalpha 12, 8
	fadetobg BG_AURORA
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3615 @ panel TEAL
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3616 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 3617 @ stars FAIRY
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIceHammer::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 56, 84
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 46
	createvisualtask AnimTask_TmFx, 5, 3618 @ fist ICE
	delay 26
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 15
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3619 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 210, 52
	createvisualtask AnimTask_TmFx, 5, 3620 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 3621 @ shards ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 24
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFreezyFrost::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 80
	createvisualtask AnimTask_TmFx, 5, 3622 @ flakes ICE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3623 @ crystal ICE
	delay 16
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3624 @ flakes ICE
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3625 @ cloud WHITE
	delay 60
	delay 28
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTripleAxel::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 48
	createvisualtask AnimTask_TmFx, 5, 3626 @ foot ICE
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	delay 20
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3627 @ slash ICE
	createvisualtask AnimTask_TmFx, 5, 3568 @ flakes ICE
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlacialLance::
	setalpha 12, 8
	fadetobg BG_ICE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3628 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 3629 @ lance WHITE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	delay 56
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3630 @ lance WHITE
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3631 @ lance ICE
	delay 22
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3632 @ crystal ICE
	delay 16
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3633 @ shards ICE
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMountainGale::
	setalpha 12, 8
	fadetobg BG_HURRICANE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ROCKS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3634 @ boulder ICE
	delay 58
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1136 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3635 @ shards ICE
	createvisualtask AnimTask_TmFx, 5, 3636 @ flakes ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmIceSpinner::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 5, 39
	createvisualtask AnimTask_TmFx, 5, 3637 @ flakes ICE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 72, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3638 @ flakes ICE
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3639 @ ring ICE
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3640 @ shards ICE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmChillyReception::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL
	delay 20
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3641 @ flakes ICE
	delay 44
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3642 @ cloud WHITE
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3643 @ ring ICE
	delay 48
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonRage::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3644 @ flames DRAGON
	delay 28
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3645 @ pillar DRAGON
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3646 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmOutrage::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 39
	createvisualtask AnimTask_TmFx, 5, 3647 @ flames DRAGON
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 60, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3648 @ claw DRAGON
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 33
	delay 12
	createvisualtask AnimTask_TmFx, 5, 3649 @ fist DRAGON
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 827 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3650 @ flames DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 28
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonBreath::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3651 @ flames DRAGON
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(11, 10, 31)
	delay 16
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3652 @ flames DRAGON
	delay 36
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3653 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 3654 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTwister::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3655 @ vortex DRAGON
	delay 36
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3656 @ vortex DRAGON
	delay 36
	createvisualtask AnimTask_TmFx, 5, 3657 @ leaves GRASS
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 1
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonClaw::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3658 @ claw DRAGON
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 10
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3659 @ claw GOLD
	createvisualtask AnimTask_TmFx, 5, 3660 @ flames DRAGON
	createvisualtask AnimTask_TmFx, 5, 3661 @ ring DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonDance::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 18, 112
	createvisualtask AnimTask_TmFx, 5, 3662 @ flames DRAGON
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 68
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1394 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3663 @ flames RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3664 @ dragon RED
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonPulse::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3665 @ dots DRAGON
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(11, 10, 31)
	createvisualtask AnimTask_TmFx, 5, 3666 @ orb DRAGON
	delay 44
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3667 @ orb DRAGON
	createvisualtask AnimTask_TmFx, 5, 3668 @ flames DRAGON
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3669 @ dragon DRAGON
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3670 @ shock DRAGON
	createvisualtask AnimTask_TmFx, 5, 3671 @ impact DRAGON
	createvisualtask AnimTask_TmFx, 5, 3672 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonRush::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(11, 10, 31)
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3673 @ dragon DRAGON
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3674 @ flames DRAGON
	delay 40
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3675 @ shock DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	createvisualtask AnimTask_TmFx, 5, 3676 @ flames DRAGON
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDracoMeteor::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	createvisualtask AnimTask_TmFx, 5, 3677 @ dragon DRAGON
	createvisualtask AnimTask_TmFx, 5, 3678 @ stars GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	delay 48
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3679 @ boulder DRAGON
	createvisualtask AnimTask_TmFx, 5, 3680 @ flames DRAGON
	delay 12
	createvisualtask AnimTask_TmFx, 5, 3681 @ boulder DRAGON
	createvisualtask AnimTask_TmFx, 5, 3682 @ flames DRAGON
	delay 12
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3683 @ boulder DRAGON
	createvisualtask AnimTask_TmFx, 5, 3684 @ flames DRAGON
	delay 12
	createvisualtask AnimTask_TmFx, 5, 3685 @ boulder DRAGON
	createvisualtask AnimTask_TmFx, 5, 3686 @ flames DRAGON
	delay 12
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3687 @ boulder DRAGON
	createvisualtask AnimTask_TmFx, 5, 3688 @ flames DRAGON
	delay 12
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3689 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3690 @ shock DRAGON
	createvisualtask AnimTask_TmFx, 5, 3691 @ impact DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 44
	createvisualtask AnimTask_TmFx, 5, 3692 @ rocks DRAGON
	delay 56
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmRoarOfTime::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	createvisualtask AnimTask_TmFx, 5, 3693 @ clock GOLD
	playsewithpan SE_TM_A_TIME, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3694 @ beam DRAGON
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3695 @ beam GOLD
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3696 @ ring GOLD
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3697 @ shock DRAGON
	createvisualtask AnimTask_TmFx, 5, 3698 @ impact DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 40
	createvisualtask AnimTask_TmFx, 5, 3699 @ glyphs GOLD
	delay 52
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpacialRend::
	setalpha 12, 8
	fadetobgfromset BG_SPACIAL_REND_OPPONENT, BG_SPACIAL_REND_PLAYER, BG_SPACIAL_REND_OPPONENT
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3700 @ slash PSYCHIC
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3701 @ slash WHITE
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3702 @ slash PSYCHIC
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3494 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3495 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3703 @ shards PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDragonTail::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 1, 60
	delay 36
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3704 @ slash DRAGON
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 60, 68
	createvisualtask AnimTask_TmFx, 5, 3705 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDualChop::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3706 @ hand DRAGON
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3707 @ slash DRAGON
	createvisualtask AnimTask_TmFx, 5, 3708 @ flames DRAGON
	delay 24
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCoreEnforcer::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3709 @ sigil GRASS
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(9, 23, 8)
	createvisualtask AnimTask_TmFx, 5, 3710 @ dots GRASS
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(9, 23, 8)
	delay 52
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3711 @ beam GRASS
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3712 @ beam WHITE
	delay 38
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3713 @ slash GRASS
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3714 @ slash GRASS
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3715 @ slash GRASS
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(29, 31, 22)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1347 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3716 @ shock GRASS
	createvisualtask AnimTask_TmFx, 5, 3717 @ impact GRASS
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 34
	createvisualtask AnimTask_TmFx, 5, 3718 @ glyphs GRASS
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmClangingScales::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 6, 80
	createvisualtask AnimTask_TmFx, 5, 3719 @ cymbal GOLD
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3720 @ wave DRAGON
	delay 52
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3721 @ shards DRAGON
	delay 60
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	createvisualtask AnimTask_TmFx, 5, 3722 @ shards DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonHammer::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 80, 92
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 50
	createvisualtask AnimTask_TmFx, 5, 3723 @ dragon DRAGON
	createvisualtask AnimTask_TmFx, 5, 3724 @ fist DRAGON
	delay 26
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 225, 60
	createvisualtask AnimTask_TmFx, 5, 3725 @ ring DRAGON
	createvisualtask AnimTask_TmFx, 5, 3726 @ flames DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmClangorousSoul::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 80
	createvisualtask AnimTask_TmFx, 5, 3727 @ cymbal GOLD
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 3728 @ shock DRAGON
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1359 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 3729 @ flames GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 3730 @ dragon GOLD
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDynamaxCannon::
	setalpha 12, 8
	fadetobg BG_DYNAMAX_CANNON
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3731 @ dots RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3732 @ orb RED
	delay 64
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3733 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3734 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3735 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 3736 @ impact RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 40
	createvisualtask AnimTask_TmFx, 5, 3737 @ sparks RED
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmBreakingSwipe::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(11, 10, 31)
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3738 @ slash DRAGON
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3739 @ quake DRAGON
	delay 32
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3740 @ flames DRAGON
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3036 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3741 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEternabeam::
	setalpha 12, 8
	fadetobgfromset BG_SPACIAL_REND_OPPONENT, BG_SPACIAL_REND_PLAYER, BG_SPACIAL_REND_OPPONENT
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3742 @ flames PSYCHIC
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 3743 @ orb RED
	delay 68
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3744 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3745 @ beam PSYCHIC
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1125 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3735 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 3736 @ impact RED
	playsewithpan SE_TM_A_POWER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3746 @ pillar RED
	delay 22
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 46
	createvisualtask AnimTask_TmFx, 5, 3747 @ shards RED
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmScaleShot::
	setalpha 12, 8
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3748 @ shards DRAGON
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3749 @ dots GOLD
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonEnergy::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3750 @ flames RED
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	delay 52
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3751 @ dragon DRAGON
	delay 44
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3752 @ flames DRAGON
	delay 56
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3753 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 3754 @ impact RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 36
	createvisualtask AnimTask_TmFx, 5, 3755 @ flames DRAGON
	delay 48
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmOrderUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3756 @ bell GOLD
	playsewithpan SE_TM_A_COIN, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 74, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3757 @ drops WATER
	delay 32
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3758 @ shock DRAGON
	createvisualtask AnimTask_TmFx, 5, 2796 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 3759 @ flames DRAGON
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGlaiveRush::
	setalpha 12, 8
	fadetobgfromset BG_HIGHSPEED_OPPONENT, BG_HIGHSPEED_PLAYER, BG_HIGHSPEED_OPPONENT
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, 2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3760 @ lance ICE
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3674 @ flames DRAGON
	delay 38
	createvisualtask AnimTask_TmFx, 5, 3761 @ lance ICE
	delay 22
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 3762 @ shards ICE
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFickleBeam::
	setalpha 12, 8
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3763 @ dots DRAGON
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(11, 10, 31)
	delay 24
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3764 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3765 @ beam GOLD
	delay 34
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3766 @ beam GRASS
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3767 @ beam GOLD
	delay 34
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3768 @ beam DRAGON
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3769 @ beam WHITE
	delay 34
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2384 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3672 @ flames DRAGON
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDragonCheer::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 3770 @ dragon DRAGON
	createvisualtask AnimTask_TmFx, 5, 3771 @ flames RED
	delay 28
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1790 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 1791 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 32
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	delay 32
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBite::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 44, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3772 @ jaw WHITE
	createvisualtask AnimTask_TmFx, 5, 3773 @ jaw WHITE
	delay 24
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3774 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThief::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3775 @ hand DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3776 @ stars GOLD
	delay 60
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFeintAttack::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3777 @ hearts FAIRY
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 72
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3778 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3779 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCrunch::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(4, 3, 4)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3780 @ jaw DARK
	createvisualtask AnimTask_TmFx, 5, 3781 @ jaw DARK
	delay 28
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 33
	delay 10
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3782 @ jaw WHITE
	createvisualtask AnimTask_TmFx, 5, 3783 @ jaw WHITE
	delay 24
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 867 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3784 @ shards DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 16
	delay 36
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBeatUp::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3785 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 27
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3786 @ foot DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1103 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 3787 @ puffs NORMAL
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTorment::
	setalpha 12, 8
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3788 @ skull DARK
	createvisualtask AnimTask_TmFx, 5, 3789 @ sparks RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 80
	delay 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1176 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3790 @ dots RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlatter::
	setalpha 12, 8
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3791 @ flower FAIRY
	delay 76
	playsewithpan SE_TM_A_UP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3792 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 3793 @ bars GOLD
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 32
	createvisualtask AnimTask_TmFx, 5, 3794 @ dots GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMemento::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 11, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 3795 @ skull GHOST
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3796 @ flames GHOST
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 72
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1480 @ ring GHOST
	createvisualtask AnimTask_TmFx, 5, 3797 @ flames GHOST
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 9, 24)
	delay 40
	delay 16
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 11, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTaunt::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3798 @ hand WHITE
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 14, 68
	delay 32
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3799 @ sparks RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKnockOff::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3800 @ slash DARK
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 40
	createvisualtask AnimTask_TmFx, 5, 3801 @ stars GOLD
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnatch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 80
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmFx, 5, 3802 @ hand DARK
	createvisualtask AnimTask_TmFx, 5, 3803 @ ring DARK
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3804 @ dots GOLD
	delay 60
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFakeTears::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 80
	createvisualtask AnimTask_TmFx, 5, 3805 @ drops WATER
	createvisualtask AnimTask_TmFx, 5, 3806 @ drops WATER
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3807 @ ring WATER
	createvisualtask AnimTask_TmFx, 5, 3808 @ drops WATER
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(7, 17, 30)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPayback::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1400 @ eye RED
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 52, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3809 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1690 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3810 @ slash RED
	createvisualtask AnimTask_TmFx, 5, 3811 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAssurance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 7, RGB(4, 3, 4)
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3812 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3813 @ cross RED
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3814 @ claw RED
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3815 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3811 @ shards DARK
	delay 36
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 7, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEmbargo::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3816 @ sigil DARK
	createvisualtask AnimTask_TmFx, 5, 3817 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 3818 @ mute DARK
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFling::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3819 @ rocks GOLD
	delay 50
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3820 @ stars GOLD
	playsewithpan SE_TM_A_COIN, SOUND_PAN_TARGET
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPunishment::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1605 @ eye RED
	delay 24
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3821 @ pillar RED
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3822 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3815 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	createvisualtask AnimTask_TmFx, 5, 3823 @ shards DARK
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSuckerPunch::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 44
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3824 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(27, 24, 28)
	createvisualtask AnimTask_TmFx, 5, 3825 @ cross RED
	createvisualtask AnimTask_TmFx, 5, 3826 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDarkPulse::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3827 @ shards DARK
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(10, 8, 11)
	delay 28
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3828 @ ring DARK
	delay 52
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3829 @ shards DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmNightSlash::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(4, 3, 4)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 52
	delay 28
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3830 @ slash RED
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3831 @ slash WHITE
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3832 @ shards DARK
	delay 40
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSwitcheroo::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1593 @ orb GOLD
	createvisualtask AnimTask_TmFx, 5, 1594 @ orb TEAL
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 60
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3833 @ dots GOLD
	createvisualtask AnimTask_TmFx, 5, 3834 @ dots GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNastyPlot::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 3835 @ skull PSYCHIC
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_TILT, 10, 88
	delay 60
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3366 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3836 @ glyphs PSYCHIC
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 10, 19)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDarkVoid::
	setalpha 12, 8
	fadetobg BG_DARK_VOID
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3837 @ orb DARK
	createvisualtask AnimTask_TmFx, 5, 3838 @ shards DARK
	delay 64
	createvisualtask AnimTask_TmFx, 5, 3839 @ ring DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, -120, 80
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3840 @ bubbles GHOST
	delay 40
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmHoneClaws::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3841 @ claw WHITE
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3842 @ claw WHITE
	delay 20
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2410 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2411 @ cross WHITE
	delay 24
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2603 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3843 @ bars RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3844 @ claw RED
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFoulPlay::
	setalpha 12, 8
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_TILT, 40, 21
	createvisualtask AnimTask_TmFx, 5, 3845 @ foot DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 30, 60
	createvisualtask AnimTask_TmFx, 5, 3846 @ skull DARK
	createvisualtask AnimTask_TmFx, 5, 3847 @ shards DARK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuash::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3848 @ hand DARK
	delay 22
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 180, 80
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	delay 28
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3849 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 3850 @ bars DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(10, 8, 11)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNightDaze::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 10, 19)
	createvisualtask AnimTask_TmFx, 5, 3851 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 3852 @ shards PSYCHIC
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 10, 19)
	delay 44
	createvisualtask AnimTask_TmFx, 5, 3853 @ shock PSYCHIC
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3854 @ wave PSYCHIC
	delay 34
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3855 @ shards DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSnarl::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3856 @ wave DARK
	delay 52
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3857 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 3858 @ shards DARK
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(10, 8, 11)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPartingShot::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3859 @ wave DARK
	delay 52
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3030 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 3031 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	createvisualtask AnimTask_TmFx, 5, 3860 @ puffs DARK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 100
	delay 60
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTopsyTurvy::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3861 @ sigil DARK
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SPIN, 1, 100
	playsewithpan SE_TM_A_MIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3862 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3863 @ glyphs DARK
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHyperspaceFury::
	setalpha 12, 8
	fadetobg BG_HYPERSPACE_FURY
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3864 @ ring GOLD
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3865 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3866 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3867 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1237 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3868 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3869 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3870 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3871 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3872 @ fist DARK
	delay 10
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3873 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 25
	createvisualtask AnimTask_TmFx, 5, 3874 @ hand DARK
	delay 26
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3875 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3876 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 3877 @ impact PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 36
	createvisualtask AnimTask_TmFx, 5, 3878 @ shards PSYCHIC
	delay 44
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDarkestLariat::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 4, 47
	createvisualtask AnimTask_TmFx, 5, 3879 @ flames RED
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 48
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 58, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3880 @ fist DARK
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3881 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3882 @ vortex RED
	delay 22
	createvisualtask AnimTask_TmFx, 5, 3883 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmThroatChop::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3884 @ hand DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3885 @ mute RED
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3886 @ slash RED
	createvisualtask AnimTask_TmFx, 5, 3811 @ shards DARK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPowerTrip::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3887 @ bars RED
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 36
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3888 @ fist DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1690 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3889 @ bars RED
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBrutalSwing::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 68
	createvisualtask AnimTask_TmFx, 5, 3890 @ shards DARK
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3891 @ slash DARK
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3892 @ slash DARK
	createvisualtask AnimTask_TmFx, 5, 3893 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmJawLock::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3894 @ jaw STEEL
	createvisualtask AnimTask_TmFx, 5, 3895 @ jaw STEEL
	delay 36
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 68
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3896 @ ring DARK
	createvisualtask AnimTask_TmFx, 5, 3897 @ shards DARK
	delay 36
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBaddyBad::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1400 @ eye RED
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3898 @ skull DARK
	delay 32
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3899 @ shards DARK
	delay 60
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3900 @ panel PSYCHIC
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3901 @ cross WHITE
	delay 24
	delay 20
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmObstruct::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3902 @ cross DARK
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3903 @ shield DARK
	delay 52
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFalseSurrender::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 110, 80
	createvisualtask AnimTask_TmFx, 5, 3904 @ drops WATER
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(27, 24, 28)
	createvisualtask AnimTask_TmFx, 5, 3905 @ lance DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3906 @ slash DARK
	createvisualtask AnimTask_TmFx, 5, 3823 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLashOut::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 31
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3907 @ claw RED
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3908 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2017 @ claw DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 18
	createvisualtask AnimTask_TmFx, 5, 3909 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWickedBlow::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 11, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 1311 @ eye GOLD
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 20
	createvisualtask AnimTask_TmFx, 5, 3910 @ fist DARK
	createvisualtask AnimTask_TmFx, 5, 3911 @ shards DARK
	delay 20
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3912 @ shards DARK
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 27, 26)
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3913 @ slash RED
	createvisualtask AnimTask_TmFx, 5, 3914 @ shock RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFieryWrath::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 3915 @ flames DARK
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3916 @ wave RED
	delay 34
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3917 @ pillar DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3918 @ flames RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 24
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmCeaselessEdge::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3919 @ sword DARK
	delay 20
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3920 @ slash DARK
	delay 6
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3921 @ slash DARK
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3922 @ spike DARK
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3923 @ spike DARK
	delay 16
	createvisualtask AnimTask_TmFx, 5, 3924 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmKowtowCleave::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 110, 68
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 3925 @ sword RED
	delay 12
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3926 @ slash RED
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3927 @ slash WHITE
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1165 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3928 @ shards DARK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRuination::
	setalpha 12, 8
	fadetobg BG_DARK_VOID
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3929 @ sigil RED
	playsewithpan SE_TM_A_MOON, SOUND_PAN_TARGET
	delay 40
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 140, 43
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3930 @ skull RED
	delay 44
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3931 @ ring RED
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmComeuppance::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 1605 @ eye RED
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3932 @ beam RED
	delay 6
	createvisualtask AnimTask_TmFx, 5, 3933 @ beam DARK
	delay 38
	createvisualtask AnimTask_TmFx, 5, 3934 @ fist RED
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 827 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3935 @ slash RED
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	createvisualtask AnimTask_TmFx, 5, 3784 @ shards DARK
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWickedTorque::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3936 @ puffs DARK
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 31
	delay 32
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 90, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3937 @ shards DARK
	delay 36
	createvisualtask AnimTask_TmFx, 5, 3938 @ gear DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3939 @ skull DARK
	createvisualtask AnimTask_TmFx, 5, 3940 @ shards DARK
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSweetKiss::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3941 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 16
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3942 @ hearts FAIRY
	delay 84
	createvisualtask AnimTask_TmFx, 5, 3943 @ stars GOLD
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCharm::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 8, 80
	createvisualtask AnimTask_TmFx, 5, 3214 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 36
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3944 @ hearts FAIRY
	delay 76
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3945 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3946 @ hearts FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMoonlight::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(13, 4, 7)
	createvisualtask AnimTask_TmFx, 5, 3518 @ moon GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3947 @ stars GOLD
	delay 52
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3416 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 2940 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 12
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(13, 4, 7)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDisarmingVoice::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3948 @ wave FAIRY
	delay 52
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3949 @ hearts FAIRY
	delay 44
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3950 @ hearts FAIRY
	delay 40
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDrainingKiss::
	setalpha 12, 8
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3951 @ flower FAIRY
	createvisualtask AnimTask_TmFx, 5, 3952 @ hearts FAIRY
	delay 52
	playsewithpan SE_TM_A_KISS, SOUND_PAN_TARGET
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3953 @ hearts FAIRY
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3954 @ hearts FAIRY
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3955 @ hearts FAIRY
	createvisualtask AnimTask_TmFx, 5, 3956 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmCraftyShield::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3957 @ shield FAIRY
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3958 @ sigil FAIRY
	createvisualtask AnimTask_TmFx, 5, 3959 @ glyphs FAIRY
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFlowerShield::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3960 @ flower FAIRY
	delay 20
	createvisualtask AnimTask_TmFx, 5, 1202 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmFx, 5, 3961 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 3962 @ ring FAIRY
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPlayRough::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 54, 108
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 42
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3963 @ cloud WHITE
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3964 @ hand FAIRY
	delay 14
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1233 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3965 @ hand FAIRY
	delay 14
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1235 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3966 @ hand FAIRY
	delay 14
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1237 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 31
	createvisualtask AnimTask_TmFx, 5, 3967 @ foot FAIRY
	delay 12
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3968 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmFx, 5, 3969 @ foot FAIRY
	delay 12
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3970 @ impact WHITE
	delay 4
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 1
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3971 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3972 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 3973 @ hearts FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 16
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFairyWind::
	setalpha 12, 8
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3974 @ stars FAIRY
	delay 66
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3975 @ vortex FAIRY
	delay 40
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3976 @ stars FAIRY
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMoonblast::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3977 @ moon GOLD
	createvisualtask AnimTask_TmFx, 5, 3978 @ stars FAIRY
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmFx, 5, 3979 @ orb FAIRY
	delay 64
	playsewithpan SE_TM_A_STAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3980 @ orb FAIRY
	createvisualtask AnimTask_TmFx, 5, 3981 @ stars FAIRY
	delay 48
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 190 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3982 @ shock FAIRY
	createvisualtask AnimTask_TmFx, 5, 3983 @ impact FAIRY
	createvisualtask AnimTask_TmFx, 5, 3984 @ stars FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 22
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFairyLock::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3985 @ sigil FAIRY
	playsewithpan SE_TM_A_CHAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3986 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3987 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3988 @ glyphs FAIRY
	createvisualtask AnimTask_TmFx, 5, 3989 @ glyphs FAIRY
	delay 76
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmAromaticMist::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3990 @ cloud FAIRY
	delay 60
	createvisualtask AnimTask_TmFx, 5, 3991 @ petals FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3522 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3992 @ petals FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGeomancy::
	choosetwoturnanim TmGeomancy_Turn1, TmGeomancy_Turn2
	end
TmGeomancy_Turn1:
	setalpha 12, 8
	fadetobg BG_GRASSY_TERRAIN
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 3993 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3415 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 3994 @ stars FAIRY
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 18, 25)
	delay 48
	createvisualtask AnimTask_TmFx, 5, 3995 @ ring FAIRY
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmGeomancy_Turn2:
	setalpha 12, 8
	fadetobg BG_GRASSY_TERRAIN
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1612 @ pillar GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1804 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 1614 @ stars GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 1806 @ bigstar GOLD
	delay 40
	delay 20
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmDazzlingGleam::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3996 @ cross WHITE
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	createvisualtask AnimTask_TmFx, 5, 3997 @ stars FAIRY
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3998 @ wave WHITE
	delay 28
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 3999 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 4000 @ stars FAIRY
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBabyDollEyes::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4001 @ eye FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4002 @ hearts FAIRY
	delay 40
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4003 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 4004 @ hearts FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmLightOfRuin::
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4005 @ flower RED
	createvisualtask AnimTask_TmFx, 5, 4006 @ stars FAIRY
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmFx, 5, 4007 @ orb FAIRY
	delay 64
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4008 @ beam FAIRY
	delay 6
	createvisualtask AnimTask_TmFx, 5, 4009 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1335 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4010 @ shock RED
	createvisualtask AnimTask_TmFx, 5, 4011 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_KNOCK, -18, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	createvisualtask AnimTask_TmFx, 5, 4012 @ petals FAIRY
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFloralHealing::
	setalpha 12, 8
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4013 @ petals FAIRY
	delay 44
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4014 @ flower FAIRY
	delay 16
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4015 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 4016 @ ring FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 16
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFleurCannon::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4017 @ petals FAIRY
	playsewithpan SE_TM_A_POWER, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmFx, 5, 4018 @ flower FAIRY
	delay 60
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4019 @ beam FAIRY
	delay 6
	createvisualtask AnimTask_TmFx, 5, 4020 @ beam WHITE
	delay 38
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4021 @ shock FAIRY
	createvisualtask AnimTask_TmFx, 5, 4022 @ impact FAIRY
	createvisualtask AnimTask_TmFx, 5, 4023 @ petals FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 32
	delay 48
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSparklySwirl::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4024 @ stars FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4025 @ vortex FAIRY
	delay 32
	createvisualtask AnimTask_TmFx, 5, 4026 @ stars GOLD
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4027 @ stars FAIRY
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4028 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 3956 @ ring FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	delay 44
	delay 4
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpiritBreak::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 80, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4029 @ stars FAIRY
	delay 34
	createvisualtask AnimTask_TmFx, 5, 4030 @ fist FAIRY
	createvisualtask AnimTask_TmFx, 5, 4031 @ stars FAIRY
	delay 20
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4032 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 4033 @ shock FAIRY
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4034 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 4035 @ glyphs FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStrangeSteam::
	setalpha 12, 8
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4036 @ cloud FAIRY
	delay 60
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4037 @ puffs PSYCHIC
	delay 20
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4038 @ dots GOLD
	createvisualtask AnimTask_TmFx, 5, 4039 @ puffs FAIRY
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMistyExplosion::
	setalpha 12, 8
	fadetobg BG_MISTY_TERRAIN
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 4, 72
	createvisualtask AnimTask_TmFx, 5, 4040 @ stars FAIRY
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(31, 18, 25)
	delay 52
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4041 @ shock FAIRY
	createvisualtask AnimTask_TmFx, 5, 4042 @ puffs FAIRY
	createvisualtask AnimTask_TmFx, 5, 4043 @ stars FAIRY
	delay 20
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4044 @ shock FAIRY
	createvisualtask AnimTask_TmFx, 5, 4045 @ impact FAIRY
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 50 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 38
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSpringtideStorm::
	setalpha 12, 8
	fadetobg BG_HURRICANE
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4046 @ vortex FAIRY
	delay 40
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4047 @ petals FAIRY
	delay 64
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4048 @ hearts FAIRY
	delay 20
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4049 @ petals FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMagicalTorque::
	setalpha 12, 8
	playsewithpan SE_TM_A_GEAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4050 @ stars FAIRY
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 2, 31
	delay 32
	fadetobg BG_TWINKLE_TACKLE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 92, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4051 @ stars FAIRY
	delay 36
	createvisualtask AnimTask_TmFx, 5, 4052 @ gear FAIRY
	delay 22
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 4053 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 4054 @ stars FAIRY
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 22
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmAlluringVoice::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 4055 @ staff FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4056 @ notes FAIRY
	delay 80
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4057 @ hearts FAIRY
	delay 20
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4058 @ hearts FAIRY
	delay 36
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrowl::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 20, 48
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 18
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4059 @ wave SOUND
	delay 52
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1176 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 4060 @ bars RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRoar::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4061 @ wave SOUND
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 70, 68
	createvisualtask AnimTask_TmFx, 5, 4062 @ puffs NORMAL
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 48
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSing::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 4055 @ staff FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4063 @ notes PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 5, 80
	delay 64
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2913 @ bubbles PSYCHIC
	delay 40
	delay 20
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSupersonic::
	setalpha 12, 8
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4064 @ ring SOUND
	delay 52
	createvisualtask AnimTask_TmFx, 5, 4065 @ dots GOLD
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 8, 68
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSonicBoom::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4066 @ slash SOUND
	delay 36
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4067 @ wave SOUND
	delay 36
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4068 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 4069 @ notes SOUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmScreech::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	playsewithpan SE_TM_A_BUZZ, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4070 @ wave SOUND
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 5, 80
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4071 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 4072 @ bars STEEL
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSnore::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4073 @ bubbles PSYCHIC
	playsewithpan SE_TM_A_YAWN, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4074 @ wave SOUND
	delay 52
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4075 @ notes SOUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPerishSong::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 11, RGB(4, 3, 4)
	playsewithpan SE_M_PERISH_SONG, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4076 @ staff GHOST
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4077 @ notes GHOST
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 5, 80
	delay 64
	createvisualtask AnimTask_TmFx, 5, 4078 @ skull GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4079 @ notes GHOST
	delay 44
	delay 60
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 11, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHealBell::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4080 @ bell GOLD
	playsewithpan SE_M_HEAL_BELL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 6, 80
	delay 48
	createvisualtask AnimTask_TmFx, 5, 4081 @ ring GOLD
	delay 24
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4082 @ notes GOLD
	createvisualtask AnimTask_TmFx, 5, 1416 @ ring GOLD
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmUproar::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 80
	playsewithpan SE_M_UPROAR, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4083 @ wave SOUND
	delay 52
	createvisualtask AnimTask_TmFx, 5, 4084 @ notes SOUND
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 60
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	createvisualtask AnimTask_TmFx, 5, 4085 @ notes SOUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHyperVoice::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_GROWL
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4086 @ wave SOUND
	delay 52
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4087 @ shock SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	createvisualtask AnimTask_TmFx, 5, 4088 @ notes SOUND
	delay 40
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRound::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	createvisualtask AnimTask_TmFx, 5, 4089 @ staff SOUND
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4090 @ notes SOUND
	delay 72
	createvisualtask AnimTask_TmFx, 5, 4091 @ ring SOUND
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4092 @ notes SOUND
	delay 36
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEchoedVoice::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryWithEcho, 2, FALSE
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4093 @ wave SOUND
	delay 52
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4094 @ wave TEAL
	delay 52
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4095 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 4096 @ notes SOUND
	delay 36
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRelicSong::
	setalpha 12, 8
	createvisualtask SoundTask_PlayCryHighPitch, 2, ANIM_ATTACKER, 2
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4097 @ staff GOLD
	createvisualtask AnimTask_TmFx, 5, 4098 @ sigil GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4099 @ notes GOLD
	delay 80
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4100 @ glyphs GOLD
	createvisualtask AnimTask_TmFx, 5, 4101 @ notes SOUND
	delay 40
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmNobleRoar::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 4102 @ sun GOLD
	playsewithpan SE_TM_A_ROAR, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4103 @ wave GOLD
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 4, 68
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4104 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 4105 @ bars GOLD
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(30, 22, 5)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBoomburst::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	createvisualtask AnimTask_TmFx, 5, 4106 @ speaker SOUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 5, 60
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	delay 32
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4107 @ wave SOUND
	delay 52
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 4108 @ shock SOUND
	createvisualtask AnimTask_TmFx, 5, 4109 @ ring SOUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 6, 44
	createvisualtask AnimTask_TmFx, 5, 4110 @ notes SOUND
	delay 48
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmConfide::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4111 @ hand WHITE
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4112 @ notes SOUND
	delay 64
	playsewithpan SE_TM_HIT_SOUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4113 @ ring SOUND
	createvisualtask AnimTask_TmFx, 5, 4114 @ notes SOUND
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(26, 7, 27)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPsychicNoise::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4115 @ speaker PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4116 @ wave PSYCHIC
	delay 52
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SWAY, 10, 1
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4117 @ mute RED
	createvisualtask AnimTask_TmFx, 5, 4118 @ notes PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmHowl::
	setalpha 12, 8
	createvisualtask SoundTask_PlayDoubleCry, 2, ANIM_ATTACKER, DOUBLE_CRY_ROAR
	createvisualtask AnimTask_TmFx, 5, 4119 @ moon GOLD
	createvisualtask AnimTask_TmFx, 5, 4120 @ shock RED
	delay 32
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1493 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 4121 @ flames RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	createvisualtask SoundTask_WaitForCry, 5
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrostWisp::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(5, 10, 12)
	createvisualtask AnimTask_TmFx, 5, 4122 @ flames ICE
	createvisualtask AnimTask_TmFx, 5, 4123 @ flakes ICE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	delay 48
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4124 @ flames ICE
	delay 80
	createvisualtask AnimTask_TmFx, 5, 4125 @ flames ICE
	blend_color_cycle selector=F_PAL_TARGET, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=13, color=RGB(13, 26, 30)
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4126 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmFx, 5, 4127 @ flakes ICE
	delay 56
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(5, 10, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmIceShatter::
	setalpha 12, 8
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4128 @ crystal ICE
	delay 16
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 50, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	createvisualtask AnimTask_TmFx, 5, 4129 @ fist WHITE
	delay 22
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4130 @ shards ICE
	createvisualtask AnimTask_TmFx, 5, 4131 @ impact ICE
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFrostDrain::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4132 @ ring ICE
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4133 @ crystal ICE
	delay 16
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4134 @ flakes ICE
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4135 @ flakes ICE
	createvisualtask AnimTask_TmFx, 5, 4136 @ ring ICE
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(13, 26, 30)
	delay 44
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFairyDash::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 76
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 30
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4137 @ slash FAIRY
	playsewithpan SE_TM_HIT_FAIRY, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4138 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 4139 @ hearts FAIRY
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmWyrmSnap::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4140 @ jaw DRAGON
	createvisualtask AnimTask_TmFx, 5, 4141 @ jaw DRAGON
	delay 24
	playsewithpan SE_TM_HIT_DRAGON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4142 @ flames DRAGON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuickSting::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 68
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 26
	createvisualtask AnimTask_TmFx, 5, 4143 @ lance POISON
	delay 22
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1101 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	createvisualtask AnimTask_TmFx, 5, 4144 @ bubbles POISON
	playsewithpan SE_TM_A_DASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4145 @ slash POISON
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMindFlash::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3299 @ eye PSYCHIC
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 28, 30)
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4146 @ beam PSYCHIC
	delay 6
	createvisualtask AnimTask_TmFx, 5, 4147 @ beam WHITE
	delay 22
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3428 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4148 @ glyphs PSYCHIC
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmMudDash::
	setalpha 12, 8
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4149 @ surge GROUND
	delay 12
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 64
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 18
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4150 @ drops GROUND
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmQuickVine::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4151 @ drill GRASS
	delay 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4152 @ slash GRASS
	playsewithpan SE_TM_HIT_GRASS, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	delay 6
	playsewithpan SE_TM_A_SWING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4153 @ slash GRASS
	createvisualtask AnimTask_TmFx, 5, 4154 @ leaves GRASS
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmEmberDash::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=1, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 13, 0)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4155 @ slash FIRE
	playsewithpan SE_TM_HIT_FIRE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4156 @ pillar FIRE
	delay 22
	createvisualtask AnimTask_TmFx, 5, 4157 @ flames FIRE
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRicochet::
	setalpha 12, 8
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2144 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2145 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 1
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 70, 27
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4158 @ sparks GOLD
	delay 28
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4159 @ cross WHITE
	createvisualtask AnimTask_TmFx, 5, 4160 @ sparks GOLD
	createvisualtask AnimTask_TmFx, 5, 4161 @ sparks STEEL
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 92
	delay 52
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmToxicSlip::
	setalpha 12, 8
	playsewithpan SE_TM_A_GOO, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4162 @ surge POISON
	delay 24
	playsewithpan SE_TM_HIT_POISON, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4163 @ bubbles POISON
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4164 @ cloud POISON
	delay 60
	createvisualtask AnimTask_TmFx, 5, 4165 @ bubbles POISON
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 92
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSoulfire::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 2671 @ eye GHOST
	createvisualtask AnimTask_TmFx, 5, 4166 @ flames GHOST
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 44
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4167 @ flames GHOST
	delay 60
	playsewithpan SE_TM_A_FLAME, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4168 @ pillar GHOST
	delay 22
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4169 @ skull GHOST
	createvisualtask AnimTask_TmFx, 5, 4170 @ flames GHOST
	delay 44
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNightDrain::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 11, RGB(4, 3, 4)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 48, 56
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 22
	playsewithpan SE_TM_A_BITE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4171 @ jaw RED
	createvisualtask AnimTask_TmFx, 5, 4172 @ jaw RED
	delay 24
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 535 @ impact RED
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4173 @ shards RED
	delay 60
	playsewithpan SE_TM_A_HEAL, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4174 @ dots RED
	createvisualtask AnimTask_TmFx, 5, 4175 @ ring RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(28, 4, 6)
	delay 44
	delay 8
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 11, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFaeWaltz::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SPIN, 2, 112
	createvisualtask AnimTask_TmFx, 5, 4176 @ petals FAIRY
	createvisualtask AnimTask_TmFx, 5, 4177 @ stars GOLD
	createvisualtask AnimTask_TmFx, 5, 4178 @ staff FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 76
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4179 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 4180 @ hearts FAIRY
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	createvisualtask AnimTask_TmFx, 5, 4181 @ flower FAIRY
	delay 40
	delay 12
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmFly::
	choosetwoturnanim TmFly_Turn1, TmFly_Turn2
	end
TmFly_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1853 @ wing FLYING
	createvisualtask AnimTask_TmFx, 5, 1854 @ wing FLYING
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 0x1000 + 240
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4182 @ feathers FLYING
	delay 68
	waitforvisualfinish
	invisible ANIM_ATTACKER
	blendoff
	end
TmFly_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 100
	delay 52
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 1893 @ lance FLYING
	delay 32
	createvisualtask AnimTask_TmFx, 5, 4183 @ wing FLYING
	delay 22
	createvisualtask AnimTask_TmFx, 5, 4184 @ wing FLYING
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4185 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 4186 @ feathers FLYING
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 16
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBounce::
	choosetwoturnanim TmBounce_Turn1, TmBounce_Turn2
	end
TmBounce_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 110, 39
	delay 40
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 0x1000 + 220
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4187 @ ring FLYING
	delay 68
	waitforvisualfinish
	invisible ANIM_ATTACKER
	blendoff
	end
TmBounce_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DIVE, 0, 100
	delay 60
	createvisualtask AnimTask_TmFx, 5, 4188 @ foot FLYING
	delay 26
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SQUASH, 210, 56
	createvisualtask AnimTask_TmFx, 5, 4189 @ ring FLYING
	createvisualtask AnimTask_TmFx, 5, 4190 @ puffs NORMAL
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDig::
	choosetwoturnanim TmDig_Turn1, TmDig_Turn2
	end
TmDig_Turn1:
	setalpha 12, 8
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4191 @ rocks GROUND
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 90, 0x1000 + 220
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4192 @ quake GROUND
	delay 16
	delay 76
	waitforvisualfinish
	invisible ANIM_ATTACKER
	blendoff
	end
TmDig_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4193 @ quake GROUND
	delay 16
	delay 12
	playsewithpan SE_TM_HIT_GROUND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 40, 64
	createvisualtask AnimTask_TmFx, 5, 4194 @ rocks GROUND
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 1, 20
	delay 44
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDive::
	choosetwoturnanim TmDive_Turn1, TmDive_Turn2
	end
TmDive_Turn1:
	setalpha 12, 8
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4195 @ drops WATER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 90, 0x1000 + 220
	createvisualtask AnimTask_TmFx, 5, 2874 @ surge WATER
	delay 76
	waitforvisualfinish
	invisible ANIM_ATTACKER
	blendoff
	end
TmDive_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4196 @ surge WATER
	delay 16
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2784 @ pillar WATER
	delay 22
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 30, 60
	createvisualtask AnimTask_TmFx, 5, 2743 @ drops WATER
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPhantomForce::
	choosetwoturnanim TmPhantomForce_Turn1, TmPhantomForce_Turn2
	end
TmPhantomForce_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 10, RGB(5, 3, 10)
	createvisualtask AnimTask_TmFx, 5, 4197 @ ring DARK
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 0x1000 + 160
	delay 68
	waitforvisualfinish
	invisible ANIM_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 10, 0, RGB(5, 3, 10)
	waitforvisualfinish
	blendoff
	end
TmPhantomForce_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4198 @ hand GHOST
	delay 16
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 202 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4199 @ claw GHOST
	createvisualtask AnimTask_TmFx, 5, 2377 @ flames GHOST
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmShadowForce::
	choosetwoturnanim TmShadowForce_Turn1, TmShadowForce_Turn2
	end
TmShadowForce_Turn1:
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 12, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 4200 @ cloud DARK
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 0x1000 + 160
	createvisualtask AnimTask_TmFx, 5, 1489 @ eye RED
	delay 72
	waitforvisualfinish
	invisible ANIM_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 12, 0, RGB(4, 3, 4)
	waitforvisualfinish
	blendoff
	end
TmShadowForce_Turn2:
	setalpha 12, 8
	visible ANIM_ATTACKER
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4201 @ eye RED
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	delay 28
	createvisualtask AnimTask_TmFx, 5, 4202 @ fist GHOST
	createvisualtask AnimTask_TmFx, 5, 4203 @ flames GHOST
	delay 20
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 180 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_TmFx, 5, 4204 @ flames GHOST
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4205 @ shock GHOST
	createvisualtask AnimTask_TmFx, 5, 4206 @ impact GHOST
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 3, 30
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmAuroraBeam::
	setalpha 12, 8
	fadetobg BG_AURORA
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_FREEZE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4207 @ ring ICE
	delay 52
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4208 @ ring FAIRY
	delay 52
	playsewithpan SE_TM_A_RAY, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4209 @ ring GOLD
	delay 52
	playsewithpan SE_TM_HIT_ICE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4210 @ flakes ICE
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4211 @ ring ICE
	createvisualtask AnimTask_TmFx, 5, 4212 @ flakes ICE
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(13, 26, 30)
	delay 40
	delay 8
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmGlare::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(4, 3, 4)
	createvisualtask AnimTask_TmFx, 5, 4213 @ eye GOLD
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_SHAKE, 2, 80
	createvisualtask AnimTask_TmFx, 5, 3099 @ sparks ELECTRIC
	delay 56
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSkyAttack::
	choosetwoturnanim TmSkyAttack_Turn1, TmSkyAttack_Turn2
	end
TmSkyAttack_Turn1:
	setalpha 12, 8
	fadetobg BG_SKY
	waitbgfadeout
	waitbgfadein
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 4214 @ feathers GOLD
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(30, 22, 5)
	createvisualtask AnimTask_TmFx, 5, 4215 @ ring GOLD
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmSkyAttack_Turn2:
	setalpha 12, 8
	fadetobg BG_SKY
	waitbgfadeout
	createvisualtask AnimTask_StartSlidingBg, 5, -2304, 0, 1, -1
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 1853 @ wing FLYING
	createvisualtask AnimTask_TmFx, 5, 1854 @ wing FLYING
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 98, 80
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4216 @ flames GOLD
	delay 40
	createvisualtask AnimTask_TmFx, 5, 4217 @ drill GOLD
	delay 22
	playsewithpan SE_TM_HIT_FLYING, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 484 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4218 @ shock FLYING
	createvisualtask AnimTask_TmFx, 5, 4219 @ impact FLYING
	createvisualtask AnimTask_TmFx, 5, 4220 @ feathers FLYING
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 4, 32
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSharpen::
	setalpha 12, 8
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3841 @ claw WHITE
	delay 24
	playsewithpan SE_TM_A_CUT, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3842 @ claw WHITE
	delay 16
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 2410 @ slash WHITE
	createvisualtask AnimTask_TmFx, 5, 2411 @ cross WHITE
	delay 24
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 40, 48
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 18
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4221 @ slash STEEL
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2248 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4222 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 4223 @ bars RED
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmForesight::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 3362 @ eye PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_LOCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4224 @ ring WHITE
	createvisualtask AnimTask_TmFx, 5, 4225 @ cross WHITE
	delay 40
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 199 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 4226 @ dots WHITE
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSandstorm::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 8, RGB(10, 7, 3)
	playsewithpan SE_TM_A_WIND, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_WIND, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4227 @ dots GROUND
	delay 44
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4228 @ vortex GROUND
	delay 58
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4229 @ dots GROUND
	delay 20
	createvisualtask AnimTask_TmFx, 5, 4230 @ rocks GROUND
	delay 60
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 8, 0, RGB(10, 7, 3)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmRainDance::
	setalpha 12, 8
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 0, 9, RGB(2, 7, 12)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 100
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4231 @ cloud DARK
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4232 @ drops WATER
	delay 44
	createvisualtask AnimTask_TmFx, 5, 4233 @ drops WATER
	delay 72
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 9, 0, RGB(2, 7, 12)
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSunnyDay::
	setalpha 12, 8
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4234 @ sun GOLD
	delay 32
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 4235 @ ring GOLD
	createvisualtask AnimTask_TmFx, 5, 3317 @ stars GOLD
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmNaturalGift::
	setalpha 12, 8
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 3043 @ boulder RED
	delay 50
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4236 @ flower FAIRY
	delay 50
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	createvisualtask AnimTask_TmFx, 5, 3050 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 4237 @ stars GOLD
	delay 36
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTrumpCard::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 4238 @ card GOLD
	playsewithpan SE_TM_A_FLASH, SOUND_PAN_ATTACKER
	delay 40
	playsewithpan SE_TM_A_SWING, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4239 @ card GOLD
	delay 54
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4240 @ bigstar GOLD
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 26)
	createvisualtask AnimTask_TmFx, 5, 4241 @ stars GOLD
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmTrickRoom::
	setalpha 12, 8
	fadetobg BG_TRICK_ROOM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4242 @ clock PSYCHIC
	playsewithpan SE_TM_A_TIME, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 60
	delay 40
	createvisualtask AnimTask_TmFx, 5, 4243 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4244 @ glyphs PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4245 @ glyphs PSYCHIC
	delay 60
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmWonderRoom::
	setalpha 12, 8
	fadetobg BG_WONDER_ROOM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4246 @ sigil TEAL
	playsewithpan SE_TM_A_SHIELD, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmFx, 5, 4247 @ shards TEAL
	createvisualtask AnimTask_TmFx, 5, 4248 @ shards TEAL
	createvisualtask AnimTask_TmFx, 5, 4249 @ ring TEAL
	delay 72
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMagicRoom::
	setalpha 12, 8
	fadetobg BG_MAGIC_ROOM
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4250 @ sigil FAIRY
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	delay 32
	createvisualtask AnimTask_TmFx, 5, 4251 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 4252 @ stars FAIRY
	createvisualtask AnimTask_TmFx, 5, 4253 @ mute GOLD
	delay 72
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmCaptivate::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SWAY, 12, 88
	createvisualtask AnimTask_TmFx, 5, 4254 @ eye FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4255 @ hearts FAIRY
	delay 82
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=9, color=RGB(31, 18, 25)
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 3945 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 3946 @ hearts FAIRY
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(31, 18, 25)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmGrassyTerrain::
	setalpha 12, 8
	fadetobg BG_GRASSY_TERRAIN
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_LEAF, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4256 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 4257 @ ring GRASS
	createvisualtask AnimTask_TmFx, 5, 4258 @ leaves GRASS
	createvisualtask AnimTask_TmFx, 5, 4259 @ leaves GRASS
	delay 80
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmMistyTerrain::
	setalpha 12, 8
	fadetobg BG_MISTY_TERRAIN
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SPARKLE, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_GAS, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4260 @ cloud FAIRY
	delay 60
	createvisualtask AnimTask_TmFx, 5, 4261 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 4262 @ ring FAIRY
	createvisualtask AnimTask_TmFx, 5, 4263 @ stars FAIRY
	delay 56
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmElectricTerrain::
	setalpha 12, 8
	fadetobg BG_ELECTRIC_TERRAIN
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4264 @ ring ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 4265 @ ring ELECTRIC
	playsewithpan SE_TM_A_ZAP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4266 @ bolt ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 4267 @ sparks ELECTRIC
	createvisualtask AnimTask_TmFx, 5, 4268 @ sparks ELECTRIC
	delay 80
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPsychicTerrain::
	setalpha 12, 8
	fadetobg BG_PSYCHIC_TERRAIN
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4269 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4270 @ ring PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4271 @ sigil PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4272 @ glyphs PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4273 @ glyphs PSYCHIC
	delay 80
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmPlayNice::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_HOP, 16, 27
	createvisualtask AnimTask_TmFx, 5, 1261 @ hearts FAIRY
	playsewithpan SE_TM_A_KISS, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_LUNGE, 36, 60
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 4274 @ hand FAIRY
	delay 22
	playsewithpan SE_TM_HIT_NORMAL, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1130 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 6, 40
	playsewithpan SE_TM_A_DOWN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 2287 @ ring RED
	createvisualtask AnimTask_TmFx, 5, 4275 @ hearts RED
	blend_color_cycle selector=F_PAL_TARGET, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(28, 4, 6)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmSpectralThief::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SINK, 60, 100
	playsewithpan SE_TM_A_LAUGH, SOUND_PAN_ATTACKER
	playsewithpan SE_TM_A_HEX, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4276 @ puffs DARK
	delay 34
	playsewithpan SE_TM_A_DRAIN, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4277 @ bars GOLD
	delay 60
	createvisualtask AnimTask_TmFx, 5, 4278 @ fist GHOST
	createvisualtask AnimTask_TmFx, 5, 4279 @ flames GHOST
	delay 20
	playsewithpan SE_TM_HIT_GHOST, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 168 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 56
	createvisualtask AnimTask_TmFx, 5, 4280 @ flames GHOST
	delay 40
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmStuffCheeks::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 80, 27
	playsewithpan SE_TM_A_BITE, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SQUASH, 80, 40
	playsewithpan SE_TM_A_SWALLOW, SOUND_PAN_ATTACKER
	delay 28
	playsewithpan SE_TM_A_UP, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4281 @ ring STEEL
	createvisualtask AnimTask_TmFx, 5, 4282 @ bars STEEL
	blend_color_cycle selector=F_PAL_ATTACKER, delay=3, num_blends=2, initial_blend_y=0, target_blend_y=8, color=RGB(18, 20, 23)
	delay 40
	delay 8
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmStoneAxe::
	setalpha 12, 8
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_STOMP, 50, 76
	playsewithpan SE_TM_A_WHOOSH, SOUND_PAN_ATTACKER
	delay 42
	createvisualtask AnimTask_TmFx, 5, 4283 @ crystal ROCK
	delay 22
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4284 @ slash ROCK
	playsewithpan SE_TM_HIT_ROCK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 77 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4285 @ spike ROCK
	delay 16
	playsewithpan SE_TM_A_RUMBLE, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4286 @ spike ROCK
	delay 16
	createvisualtask AnimTask_TmFx, 5, 4287 @ rocks ROCK
	delay 40
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmDoomDesire::
	choosetwoturnanim TmDoomDesire_Turn1, TmDoomDesire_Turn2
	end
TmDoomDesire_Turn1:
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 2542 @ sigil GOLD
	createvisualtask AnimTask_TmFx, 5, 4288 @ stars GOLD
	playsewithpan SE_TM_A_MOON, SOUND_PAN_ATTACKER
	delay 68
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmDoomDesire_Turn2:
	setalpha 12, 8
	fadetobg BG_COSMIC
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4289 @ pillar WHITE
	delay 28
	playsewithpan SE_TM_A_STAR, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4290 @ bigstar GOLD
	delay 44
	createvisualtask AnimTask_BlendBattleAnimPal, 10, F_PAL_BG, 1, 13, 0, RGB(31, 31, 31)
	playsewithpan SE_TM_HIT_STEEL, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 1755 @ shock GOLD
	createvisualtask AnimTask_TmFx, 5, 1756 @ impact GOLD
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 5, 38
	createvisualtask AnimTask_TmFx, 5, 4291 @ stars GOLD
	delay 52
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmFutureSight::
	choosetwoturnanim TmFutureSight_Turn1, TmFutureSight_Turn2
	end
TmFutureSight_Turn1:
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4292 @ eye PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4293 @ sigil PSYCHIC
	playsewithpan SE_TM_A_TIME, SOUND_PAN_ATTACKER
	delay 68
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
TmFutureSight_Turn2:
	setalpha 12, 8
	fadetobg BG_PSYCHIC
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmFx, 5, 4294 @ clock PSYCHIC
	playsewithpan SE_TM_A_TIME, SOUND_PAN_TARGET
	delay 28
	playsewithpan SE_TM_A_BEAM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4295 @ pillar PSYCHIC
	delay 22
	playsewithpan SE_TM_HIT_PSYCHIC, SOUND_PAN_TARGET
	playsewithpan SE_TM_A_STOMP, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 20 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 21, 64
	playsewithpan SE_TM_A_BOOM, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4296 @ shock PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4297 @ impact PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4298 @ glyphs PSYCHIC
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 28
	delay 48
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmSurf::
	setalpha 12, 8
	fadetobg BG_WATER_2
	waitbgfadeout
	waitbgfadein
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4299 @ surge WATER
	delay 12
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4300 @ surge TEAL
	delay 12
	playsewithpan SE_TM_A_SPLASH, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_TmFx, 5, 4301 @ surge WATER
	delay 48
	playsewithpan SE_TM_HIT_WATER, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 98 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 16, 1
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_HOP, 26, 52
	createvisualtask AnimTask_TmFx, 5, 2754 @ drops WATER
	createvisualtask AnimTask_HorizontalShake, 5, ANIM_OPPONENT_LEFT, 2, 26
	delay 44
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end

gBattleAnimMove_TmTeleport::
	setalpha 12, 8
	createvisualtask AnimTask_TmFx, 5, 1525 @ eye PSYCHIC
	createvisualtask AnimTask_TmFx, 5, 4302 @ ring PSYCHIC
	playsewithpan SE_TM_A_MIND, SOUND_PAN_ATTACKER
	delay 28
	createvisualtask AnimTask_TmFx, 5, 4303 @ pillar PSYCHIC
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_VANISH, 0, 100
	createvisualtask AnimTask_TmFx, 5, 4304 @ glyphs PSYCHIC
	delay 80
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmBide::
	setalpha 12, 8
	blend_color_cycle selector=F_PAL_ATTACKER, delay=2, num_blends=2, initial_blend_y=0, target_blend_y=14, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_SHAKE, 3, 80
	createvisualtask AnimTask_TmFx, 5, 4305 @ sparks RED
	playsewithpan SE_TM_A_CHARGE, SOUND_PAN_ATTACKER
	blend_color_cycle selector=F_PAL_ATTACKER, delay=4, num_blends=2, initial_blend_y=0, target_blend_y=7, color=RGB(28, 4, 6)
	createvisualtask AnimTask_TmFx, 5, 4306 @ ring NORMAL
	delay 68
	waitforvisualfinish
	blendoff
	end

gBattleAnimMove_TmPursuit::
	setalpha 12, 8
	fadetobg BG_NIGHTMARE
	waitbgfadeout
	waitbgfadein
	createvisualtask AnimTask_TmMon, 5, 0, TM_MON_DASH, 0, 72
	playsewithpan SE_TM_A_DASH, SOUND_PAN_ATTACKER
	delay 24
	createvisualtask AnimTask_TmFx, 5, 4307 @ claw DARK
	delay 22
	playsewithpan SE_TM_HIT_DARK, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 26 @ impact WHITE
	createvisualtask AnimTask_TmMon, 5, 1, TM_MON_KNOCK, 11, 48
	playsewithpan SE_TM_A_CUT, SOUND_PAN_TARGET
	createvisualtask AnimTask_TmFx, 5, 4308 @ slash RED
	createvisualtask AnimTask_TmFx, 5, 3847 @ shards DARK
	delay 36
	waitforvisualfinish
	restorebg
	waitbgfadeout
	setarg 7, -1
	waitbgfadein
	blendoff
	end
