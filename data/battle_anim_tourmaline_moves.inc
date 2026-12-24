@ Tourmaline: the animations of the new moves.
@ Made by dev_scripts/tourmaline/moves_fx/make_moves_fx.py from choreo.py; do not edit.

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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_COMET_PUNCH, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
	playsewithpan SE_M_MEGA_KICK2, SOUND_PAN_TARGET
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
