Palmera_Mart_MapScripts::
	.byte 0

Palmera_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Palmera_Mart_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Palmera_Mart_Clerk_Items:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_WISHING_PIECE
	pokemartlistend

Palmera_Mart_EventScript_TmFists::
	lock
	faceplayer
	message Palmera_Mart_Text_TmFists
	waitmessage
	pokemart Palmera_Mart_TmFists_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Palmera_Mart_TmFists_Items:
	.2byte ITEM_TM_DRAIN_PUNCH
	.2byte ITEM_TM_DRAGON_CLAW
	.2byte ITEM_TM_PLAY_ROUGH
	.2byte ITEM_TM_IRON_HEAD
	.2byte ITEM_TM_EARTHQUAKE
	.2byte ITEM_TM_WILD_CHARGE
	.2byte ITEM_TM_FLARE_BLITZ
	.2byte ITEM_TM_KNOCK_OFF
	.2byte ITEM_TM_ROCK_SLIDE
	.2byte ITEM_TM_STONE_EDGE
	.2byte ITEM_TM_POISON_JAB
	.2byte ITEM_TM_X_SCISSOR
	.2byte ITEM_TM_GIGA_IMPACT
	.2byte ITEM_TM_CRUNCH
	.2byte ITEM_TM_GYRO_BALL
	.2byte ITEM_TM_ICE_PUNCH
	.2byte ITEM_TM_FIRE_PUNCH
	.2byte ITEM_TM_THUNDER_PUNCH
	.2byte ITEM_TM_LEECH_LIFE
	.2byte ITEM_TM_FOUL_PLAY
	.2byte ITEM_TM_ZEN_HEADBUTT
	.2byte ITEM_TM_SEED_BOMB
	.2byte ITEM_TM_SUPERPOWER
	pokemartlistend

Palmera_Mart_EventScript_TmMinds::
	lock
	faceplayer
	message Palmera_Mart_Text_TmMinds
	waitmessage
	pokemart Palmera_Mart_TmMinds_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Palmera_Mart_TmMinds_Items:
	.2byte ITEM_TM_CALM_MIND
	.2byte ITEM_TM_BULK_UP
	.2byte ITEM_TM_SWORDS_DANCE
	.2byte ITEM_TM_ICE_BEAM
	.2byte ITEM_TM_BLIZZARD
	.2byte ITEM_TM_HYPER_BEAM
	.2byte ITEM_TM_GIGA_DRAIN
	.2byte ITEM_TM_NASTY_PLOT
	.2byte ITEM_TM_SOLAR_BEAM
	.2byte ITEM_TM_THUNDERBOLT
	.2byte ITEM_TM_THUNDER
	.2byte ITEM_TM_PSYCHIC
	.2byte ITEM_TM_SHADOW_BALL
	.2byte ITEM_TM_FLAMETHROWER
	.2byte ITEM_TM_SLUDGE_BOMB
	.2byte ITEM_TM_FIRE_BLAST
	.2byte ITEM_TM_MOONBLAST
	.2byte ITEM_TM_DRAGON_PULSE
	.2byte ITEM_TM_FLASH_CANNON
	.2byte ITEM_TM_PSYSHOCK
	.2byte ITEM_TM_OVERHEAT
	.2byte ITEM_TM_FOCUS_BLAST
	.2byte ITEM_TM_ENERGY_BALL
	.2byte ITEM_TM_SCALD
	.2byte ITEM_TM_HYPER_VOICE
	.2byte ITEM_TM_BUG_BUZZ
	.2byte ITEM_TM_AURORA_VEIL
	.2byte ITEM_TM_DAZZLING_GLEAM
	.2byte ITEM_TM_DARK_PULSE
	.2byte ITEM_TM_EARTH_POWER
	.2byte ITEM_TM_STEALTH_ROCK
	.2byte ITEM_TM_SPIKES
	.2byte ITEM_TM_TOXIC_SPIKES
	.2byte ITEM_TM_DRAGON_DANCE
	.2byte ITEM_TM_TRICK_ROOM
	.2byte ITEM_TM_AIR_SLASH
	.2byte ITEM_TM_HURRICANE
	.2byte ITEM_TM_HYDRO_PUMP
	.2byte ITEM_TM_AURA_SPHERE
	.2byte ITEM_TM_DRACO_METEOR
	.2byte ITEM_TM_ELECTRIC_TERRAIN
	.2byte ITEM_TM_GRASSY_TERRAIN
	.2byte ITEM_TM_PSYCHIC_TERRAIN
	.2byte ITEM_TM_MISTY_TERRAIN
	pokemartlistend

Palmera_Mart_EventScript_Tuber::
	msgbox Palmera_Mart_Text_Tuber, MSGBOX_NPC
	end

Palmera_Mart_EventScript_Girl::
	msgbox Palmera_Mart_Text_Girl, MSGBOX_NPC
	end

Palmera_Mart_EventScript_Shelf::
	msgbox Palmera_Mart_Text_Shelf, MSGBOX_SIGN
	end

Palmera_Mart_EventScript_Barrel::
	msgbox Palmera_Mart_Text_Barrel, MSGBOX_SIGN
	end

Palmera_Mart_Text_TmFists:
	tm_de 1151
	.string "Claws, fists, teeth! I sell TMs for\n"
	.string "POKéMON that like to get close.$"

Palmera_Mart_Text_TmMinds:
	tm_de 1152
	.string "Beams, blasts and clever tricks: my\n"
	.string "TMs are for POKéMON with brains.$"

Palmera_Mart_Text_Shelf:
	tm_de 1150
	.string "Sun cream, NET BALLS, more sun\n"
	.string "cream.$"

Palmera_Mart_Text_Barrel:
	tm_de 1148
	.string "A barrel full of fruit. It smells\n"
	.string "of holidays.$"

Palmera_Mart_Text_Tuber:
	tm_de 1153
	.string "NET BALLS are best for WATER and\n"
	.string "BUG POKéMON. I tried it on my\l"
	.string "brother, too. It doesn't work.$"

Palmera_Mart_Text_Girl:
	tm_de 1149
	.string "Everybody is buying supplies for\n"
	.string "the big journey. And then the roads\l"
	.string "are closed!$"
