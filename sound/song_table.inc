	.equiv MUSIC_PLAYER_BGM,0
	.equiv MUSIC_PLAYER_SE1,1
	.equiv MUSIC_PLAYER_SE2,2
	.equiv MUSIC_PLAYER_SE3,3

	.align 2

@ Tourmaline: "not used" = no map and no code plays it, so it takes no space. To use one again, write
@ its name instead of mus_dummy (song mus_route101, MUSIC_PLAYER_BGM, 0).
gSongTable::
	song mus_dummy, MUSIC_PLAYER_BGM, 0
	song se_use_item, MUSIC_PLAYER_SE1, 1
	song se_pc_login, MUSIC_PLAYER_SE1, 1
	song se_pc_off, MUSIC_PLAYER_SE1, 1
	song se_pc_on, MUSIC_PLAYER_SE1, 1
	song se_select, MUSIC_PLAYER_SE2, 2
	song se_win_open, MUSIC_PLAYER_SE1, 1
	song se_wall_hit, MUSIC_PLAYER_SE2, 2
	song se_door, MUSIC_PLAYER_SE1, 1
	song se_exit, MUSIC_PLAYER_SE1, 1
	song se_ledge, MUSIC_PLAYER_SE1, 1
	song se_bike_bell, MUSIC_PLAYER_SE1, 1
	song se_not_effective, MUSIC_PLAYER_SE1, 1
	song se_effective, MUSIC_PLAYER_SE1, 1
	song se_super_effective, MUSIC_PLAYER_SE1, 1
	song se_ball_open, MUSIC_PLAYER_SE1, 1
	song se_faint, MUSIC_PLAYER_SE1, 1
	song se_flee, MUSIC_PLAYER_SE1, 1
	song se_sliding_door, MUSIC_PLAYER_SE1, 1
	song se_ship, MUSIC_PLAYER_SE1, 1
	song se_bang, MUSIC_PLAYER_SE1, 1
	song se_pin, MUSIC_PLAYER_SE1, 1
	song se_boo, MUSIC_PLAYER_SE1, 1
	song se_ball, MUSIC_PLAYER_SE1, 1
	song se_contest_place, MUSIC_PLAYER_SE2, 2
	song se_a, MUSIC_PLAYER_SE1, 1
	song se_i, MUSIC_PLAYER_SE1, 1
	song se_u, MUSIC_PLAYER_SE1, 1
	song se_e, MUSIC_PLAYER_SE1, 1
	song se_o, MUSIC_PLAYER_SE1, 1
	song se_n, MUSIC_PLAYER_SE1, 1
	song se_success, MUSIC_PLAYER_SE1, 1
	song se_failure, MUSIC_PLAYER_SE1, 1
	song se_exp, MUSIC_PLAYER_SE1, 1
	song se_bike_hop, MUSIC_PLAYER_SE1, 1
	song se_switch, MUSIC_PLAYER_SE1, 1
	song se_click, MUSIC_PLAYER_SE1, 1
	song se_fu_zaku, MUSIC_PLAYER_SE1, 1
	song se_contest_condition_lose, MUSIC_PLAYER_SE1, 1
	song se_lavaridge_fall_warp, MUSIC_PLAYER_SE1, 1
	song se_ice_stairs, MUSIC_PLAYER_SE1, 1
	song se_ice_break, MUSIC_PLAYER_SE1, 1
	song se_ice_crack, MUSIC_PLAYER_SE1, 1
	song se_fall, MUSIC_PLAYER_SE1, 1
	song se_unlock, MUSIC_PLAYER_SE2, 2
	song se_warp_in, MUSIC_PLAYER_SE1, 1
	song se_warp_out, MUSIC_PLAYER_SE1, 1
	song se_repel, MUSIC_PLAYER_SE1, 1
	song se_rotating_gate, MUSIC_PLAYER_SE1, 1
	song se_truck_move, MUSIC_PLAYER_SE1, 1
	song se_truck_stop, MUSIC_PLAYER_SE1, 1
	song se_truck_unload, MUSIC_PLAYER_SE2, 2
	song se_truck_door, MUSIC_PLAYER_SE1, 1
	song se_berry_blender, MUSIC_PLAYER_SE2, 2
	song se_card, MUSIC_PLAYER_SE1, 1
	song se_save, MUSIC_PLAYER_SE1, 1
	song se_ball_bounce_1, MUSIC_PLAYER_SE1, 1
	song se_ball_bounce_2, MUSIC_PLAYER_SE1, 1
	song se_ball_bounce_3, MUSIC_PLAYER_SE1, 1
	song se_ball_bounce_4, MUSIC_PLAYER_SE1, 1
	song se_ball_trade, MUSIC_PLAYER_SE2, 2
	song se_ball_throw, MUSIC_PLAYER_SE1, 1
	song se_note_c, MUSIC_PLAYER_SE2, 2
	song se_note_d, MUSIC_PLAYER_SE2, 2
	song se_note_e, MUSIC_PLAYER_SE2, 2
	song se_note_f, MUSIC_PLAYER_SE2, 2
	song se_note_g, MUSIC_PLAYER_SE2, 2
	song se_note_a, MUSIC_PLAYER_SE2, 2
	song se_note_b, MUSIC_PLAYER_SE2, 2
	song se_note_c_high, MUSIC_PLAYER_SE2, 2
	song se_puddle, MUSIC_PLAYER_SE2, 2
	song se_bridge_walk, MUSIC_PLAYER_SE2, 2
	song se_itemfinder, MUSIC_PLAYER_SE1, 1
	song se_ding_dong, MUSIC_PLAYER_SE1, 1
	song se_balloon_red, MUSIC_PLAYER_SE2, 2
	song se_balloon_blue, MUSIC_PLAYER_SE2, 2
	song se_balloon_yellow, MUSIC_PLAYER_SE2, 2
	song se_breakable_door, MUSIC_PLAYER_SE2, 2
	song se_mud_ball, MUSIC_PLAYER_SE2, 2
	song se_field_poison, MUSIC_PLAYER_SE1, 1
	song se_escalator, MUSIC_PLAYER_SE1, 1
	song se_thunderstorm, MUSIC_PLAYER_SE3, 3
	song se_thunderstorm_stop, MUSIC_PLAYER_SE3, 3
	song se_downpour, MUSIC_PLAYER_SE3, 3
	song se_downpour_stop, MUSIC_PLAYER_SE3, 3
	song se_rain, MUSIC_PLAYER_SE3, 3
	song se_rain_stop, MUSIC_PLAYER_SE3, 3
	song se_thunder, MUSIC_PLAYER_SE1, 1
	song se_thunder2, MUSIC_PLAYER_SE1, 1
	song se_elevator, MUSIC_PLAYER_SE1, 1
	song se_low_health, MUSIC_PLAYER_SE3, 3
	song se_exp_max, MUSIC_PLAYER_SE1, 1
	song se_roulette_ball, MUSIC_PLAYER_SE2, 2
	song se_roulette_ball2, MUSIC_PLAYER_SE2, 2
	song se_taillow_wing_flap, MUSIC_PLAYER_SE1, 1
	song se_shop, MUSIC_PLAYER_SE1, 1
	song se_contest_heart, MUSIC_PLAYER_SE1, 1
	song se_contest_curtain_rise, MUSIC_PLAYER_SE1, 1
	song se_contest_curtain_fall, MUSIC_PLAYER_SE1, 1
	song se_contest_icon_change, MUSIC_PLAYER_SE1, 1
	song se_contest_icon_clear, MUSIC_PLAYER_SE1, 1
	song se_contest_mons_turn, MUSIC_PLAYER_SE1, 1
	song se_shiny, MUSIC_PLAYER_SE1, 1
	song se_intro_blast, MUSIC_PLAYER_SE1, 1
	song se_mugshot, MUSIC_PLAYER_SE1, 1
	song se_applause, MUSIC_PLAYER_SE1, 1
	song se_vend, MUSIC_PLAYER_SE1, 1
	song se_orb, MUSIC_PLAYER_SE1, 1
	song se_dex_scroll, MUSIC_PLAYER_SE1, 1
	song se_dex_page, MUSIC_PLAYER_SE1, 1
	song se_pokenav_on, MUSIC_PLAYER_SE1, 1
	song se_pokenav_off, MUSIC_PLAYER_SE1, 1
	song se_dex_search, MUSIC_PLAYER_SE1, 1
	song se_egg_hatch, MUSIC_PLAYER_SE1, 1
	song se_ball_tray_enter, MUSIC_PLAYER_SE1, 1
	song se_ball_tray_ball, MUSIC_PLAYER_SE1, 1
	song se_ball_tray_exit, MUSIC_PLAYER_SE2, 2
	song se_glass_flute, MUSIC_PLAYER_SE1, 1
	song se_m_thunderbolt, MUSIC_PLAYER_SE2, 2
	song se_m_thunderbolt2, MUSIC_PLAYER_SE1, 1
	song se_m_harden, MUSIC_PLAYER_SE1, 1
	song se_m_nightmare, MUSIC_PLAYER_SE1, 1
	song se_m_vital_throw, MUSIC_PLAYER_SE1, 1
	song se_m_vital_throw2, MUSIC_PLAYER_SE1, 1
	song se_m_bubble, MUSIC_PLAYER_SE1, 1
	song se_m_bubble2, MUSIC_PLAYER_SE1, 1
	song se_m_bubble3, MUSIC_PLAYER_SE1, 1
	song se_m_rain_dance, MUSIC_PLAYER_SE1, 1
	song se_m_cut, MUSIC_PLAYER_SE1, 1
	song se_m_string_shot, MUSIC_PLAYER_SE1, 1
	song se_m_string_shot2, MUSIC_PLAYER_SE1, 1
	song se_m_rock_throw, MUSIC_PLAYER_SE1, 1
	song se_m_gust, MUSIC_PLAYER_SE2, 2
	song se_m_gust2, MUSIC_PLAYER_SE2, 2
	song se_m_double_slap, MUSIC_PLAYER_SE1, 1
	song se_m_double_team, MUSIC_PLAYER_SE1, 1
	song se_m_razor_wind, MUSIC_PLAYER_SE1, 1
	song se_m_icy_wind, MUSIC_PLAYER_SE1, 1
	song se_m_thunder_wave, MUSIC_PLAYER_SE1, 1
	song se_m_comet_punch, MUSIC_PLAYER_SE1, 1
	song se_m_mega_kick, MUSIC_PLAYER_SE1, 1
	song se_m_mega_kick2, MUSIC_PLAYER_SE1, 1
	song se_m_crabhammer, MUSIC_PLAYER_SE1, 1
	song se_m_jump_kick, MUSIC_PLAYER_SE1, 1
	song se_m_flame_wheel, MUSIC_PLAYER_SE1, 1
	song se_m_flame_wheel2, MUSIC_PLAYER_SE1, 1
	song se_m_flamethrower, MUSIC_PLAYER_SE1, 1
	song se_m_fire_punch, MUSIC_PLAYER_SE1, 1
	song se_m_toxic, MUSIC_PLAYER_SE1, 1
	song se_m_sacred_fire, MUSIC_PLAYER_SE1, 1
	song se_m_sacred_fire2, MUSIC_PLAYER_SE2, 2
	song se_m_ember, MUSIC_PLAYER_SE1, 1
	song se_m_take_down, MUSIC_PLAYER_SE2, 2
	song se_m_blizzard, MUSIC_PLAYER_SE1, 1
	song se_m_blizzard2, MUSIC_PLAYER_SE1, 1
	song se_m_scratch, MUSIC_PLAYER_SE1, 1
	song se_m_vicegrip, MUSIC_PLAYER_SE1, 1
	song se_m_wing_attack, MUSIC_PLAYER_SE1, 1
	song se_m_fly, MUSIC_PLAYER_SE1, 1
	song se_m_sand_attack, MUSIC_PLAYER_SE1, 1
	song se_m_razor_wind2, MUSIC_PLAYER_SE1, 1
	song se_m_bite, MUSIC_PLAYER_SE1, 1
	song se_m_headbutt, MUSIC_PLAYER_SE1, 1
	song se_m_surf, MUSIC_PLAYER_SE1, 1
	song se_m_hydro_pump, MUSIC_PLAYER_SE1, 1
	song se_m_whirlpool, MUSIC_PLAYER_SE1, 1
	song se_m_horn_attack, MUSIC_PLAYER_SE1, 1
	song se_m_tail_whip, MUSIC_PLAYER_SE2, 2
	song se_m_mist, MUSIC_PLAYER_SE1, 1
	song se_m_poison_powder, MUSIC_PLAYER_SE1, 1
	song se_m_bind, MUSIC_PLAYER_SE2, 2
	song se_m_dragon_rage, MUSIC_PLAYER_SE1, 1
	song se_m_sing, MUSIC_PLAYER_SE1, 1
	song se_m_perish_song, MUSIC_PLAYER_SE1, 1
	song se_m_pay_day, MUSIC_PLAYER_SE1, 1
	song se_m_dig, MUSIC_PLAYER_SE1, 1
	song se_m_dizzy_punch, MUSIC_PLAYER_SE1, 1
	song se_m_self_destruct, MUSIC_PLAYER_SE1, 1
	song se_m_explosion, MUSIC_PLAYER_SE1, 1
	song se_m_absorb_2, MUSIC_PLAYER_SE1, 1
	song se_m_absorb, MUSIC_PLAYER_SE1, 1
	song se_m_screech, MUSIC_PLAYER_SE1, 1
	song se_m_bubble_beam, MUSIC_PLAYER_SE1, 1
	song se_m_bubble_beam2, MUSIC_PLAYER_SE1, 1
	song se_m_supersonic, MUSIC_PLAYER_SE1, 1
	song se_m_belly_drum, MUSIC_PLAYER_SE1, 1
	song se_m_metronome, MUSIC_PLAYER_SE1, 1
	song se_m_bonemerang, MUSIC_PLAYER_SE1, 1
	song se_m_lick, MUSIC_PLAYER_SE1, 1
	song se_m_psybeam, MUSIC_PLAYER_SE1, 1
	song se_m_faint_attack, MUSIC_PLAYER_SE1, 1
	song se_m_swords_dance, MUSIC_PLAYER_SE1, 1
	song se_m_leer, MUSIC_PLAYER_SE1, 1
	song se_m_swagger, MUSIC_PLAYER_SE1, 1
	song se_m_swagger2, MUSIC_PLAYER_SE1, 1
	song se_m_heal_bell, MUSIC_PLAYER_SE1, 1
	song se_m_confuse_ray, MUSIC_PLAYER_SE1, 1
	song se_m_snore, MUSIC_PLAYER_SE1, 1
	song se_m_brick_break, MUSIC_PLAYER_SE1, 1
	song se_m_giga_drain, MUSIC_PLAYER_SE1, 1
	song se_m_psybeam2, MUSIC_PLAYER_SE1, 1
	song se_m_solar_beam, MUSIC_PLAYER_SE2, 2
	song se_m_petal_dance, MUSIC_PLAYER_SE1, 1
	song se_m_teleport, MUSIC_PLAYER_SE1, 1
	song se_m_minimize, MUSIC_PLAYER_SE1, 1
	song se_m_sketch, MUSIC_PLAYER_SE1, 1
	song se_m_swift, MUSIC_PLAYER_SE1, 1
	song se_m_reflect, MUSIC_PLAYER_SE1, 1
	song se_m_barrier, MUSIC_PLAYER_SE1, 1
	song se_m_detect, MUSIC_PLAYER_SE2, 2
	song se_m_lock_on, MUSIC_PLAYER_SE1, 1
	song se_m_moonlight, MUSIC_PLAYER_SE1, 1
	song se_m_charm, MUSIC_PLAYER_SE1, 1
	song se_m_charge, MUSIC_PLAYER_SE1, 1
	song se_m_strength, MUSIC_PLAYER_SE1, 1
	song se_m_hyper_beam, MUSIC_PLAYER_SE1, 1
	song se_m_waterfall, MUSIC_PLAYER_SE1, 1
	song se_m_reversal, MUSIC_PLAYER_SE1, 1
	song se_m_acid_armor, MUSIC_PLAYER_SE1, 1
	song se_m_sandstorm, MUSIC_PLAYER_SE1, 1
	song se_m_tri_attack, MUSIC_PLAYER_SE1, 1
	song se_m_tri_attack2, MUSIC_PLAYER_SE1, 1
	song se_m_encore, MUSIC_PLAYER_SE1, 1
	song se_m_encore2, MUSIC_PLAYER_SE2, 2
	song se_m_baton_pass, MUSIC_PLAYER_SE1, 1
	song se_m_milk_drink, MUSIC_PLAYER_SE1, 1
	song se_m_attract, MUSIC_PLAYER_SE1, 1
	song se_m_attract2, MUSIC_PLAYER_SE1, 1
	song se_m_morning_sun, MUSIC_PLAYER_SE1, 1
	song se_m_flatter, MUSIC_PLAYER_SE1, 1
	song se_m_sand_tomb, MUSIC_PLAYER_SE1, 1
	song se_m_grasswhistle, MUSIC_PLAYER_SE1, 1
	song se_m_spit_up, MUSIC_PLAYER_SE1, 1
	song se_m_dive, MUSIC_PLAYER_SE1, 1
	song se_m_earthquake, MUSIC_PLAYER_SE2, 2
	song se_m_twister, MUSIC_PLAYER_SE2, 2
	song se_m_sweet_scent, MUSIC_PLAYER_SE1, 1
	song se_m_yawn, MUSIC_PLAYER_SE1, 1
	song se_m_sky_uppercut, MUSIC_PLAYER_SE2, 2
	song se_m_stat_increase, MUSIC_PLAYER_SE1, 1
	song se_m_heat_wave, MUSIC_PLAYER_SE1, 1
	song se_m_uproar, MUSIC_PLAYER_SE1, 1
	song se_m_hail, MUSIC_PLAYER_SE1, 1
	song se_m_cosmic_power, MUSIC_PLAYER_SE2, 2
	song se_m_teeter_dance, MUSIC_PLAYER_SE1, 1
	song se_m_stat_decrease, MUSIC_PLAYER_SE1, 1
	song se_m_haze, MUSIC_PLAYER_SE1, 1
	song se_m_hyper_beam2, MUSIC_PLAYER_SE1, 1
	song se_rg_door, MUSIC_PLAYER_SE1, 1
	song se_rg_card_flip, MUSIC_PLAYER_SE1, 1
	song se_rg_card_flipping, MUSIC_PLAYER_SE1, 1
	song se_rg_card_open, MUSIC_PLAYER_SE1, 1
	song se_rg_bag_cursor, MUSIC_PLAYER_SE1, 1
	song se_rg_bag_pocket, MUSIC_PLAYER_SE1, 1
	song se_rg_ball_click, MUSIC_PLAYER_SE1, 1
	song se_rg_shop, MUSIC_PLAYER_SE1, 1
	song se_rg_ss_anne_horn, MUSIC_PLAYER_SE1, 1
	song se_rg_help_open, MUSIC_PLAYER_SE1, 1
	song se_rg_help_close, MUSIC_PLAYER_SE1, 1
	song se_rg_help_error, MUSIC_PLAYER_SE1, 1
	song se_rg_deoxys_move, MUSIC_PLAYER_SE1, 1
	song se_rg_poke_jump_success, MUSIC_PLAYER_SE1, 1
	song se_rg_poke_jump_failure, MUSIC_PLAYER_SE1, 1
	song se_pokenav_call, MUSIC_PLAYER_SE1, 1
	song se_pokenav_hang_up, MUSIC_PLAYER_SE1, 1
	song se_arena_timeup1, MUSIC_PLAYER_SE1, 1
	song se_arena_timeup2, MUSIC_PLAYER_SE1, 1
	song se_pike_curtain_close, MUSIC_PLAYER_SE1, 1
	song se_pike_curtain_open, MUSIC_PLAYER_SE1, 1
	song se_sudowoodo_shake, MUSIC_PLAYER_SE1, 1
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song dummy_song_header, MUSIC_PLAYER_BGM, 0
	song mus_tm_builder, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_gsc_route38
	song mus_caught, MUSIC_PLAYER_BGM, 0
	song mus_victory_wild, MUSIC_PLAYER_BGM, 0
	song mus_victory_gym_leader, MUSIC_PLAYER_BGM, 0
	song mus_victory_league, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_c_comm_center
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_gsc_pewter
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_c_vs_legend_beast
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route101
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route110
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route120
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_petalburg
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_oldale
	song mus_gym, MUSIC_PLAYER_BGM, 0
	song mus_surf, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_petalburg_woods
	song mus_level_up, MUSIC_PLAYER_SE2, 2
	song mus_heal, MUSIC_PLAYER_SE2, 2
	song mus_obtain_badge, MUSIC_PLAYER_SE2, 2
	song mus_obtain_item, MUSIC_PLAYER_SE2, 2
	song mus_evolved, MUSIC_PLAYER_SE2, 2
	song mus_obtain_tmhm, MUSIC_PLAYER_SE2, 2
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_lilycove_museum
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route122
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_oceanic_museum
	song mus_evolution_intro, MUSIC_PLAYER_SE2, 2
	song mus_evolution, MUSIC_PLAYER_BGM, 0
	song mus_move_deleted, MUSIC_PLAYER_SE2, 2
	song mus_encounter_girl, MUSIC_PLAYER_BGM, 0
	song mus_encounter_male, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_abandoned_ship
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_fortree
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_birch_lab
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_tower_rs
	song mus_encounter_swimmer, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_cave_of_origin
	song mus_obtain_berry, MUSIC_PLAYER_SE2, 2
	song mus_awaken_legend, MUSIC_PLAYER_SE2, 2
	song mus_slots_jackpot, MUSIC_PLAYER_SE2, 2
	song mus_slots_win, MUSIC_PLAYER_SE2, 2
	song mus_too_bad, MUSIC_PLAYER_SE2, 2
	song mus_roulette, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_link_contest_p1
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_link_contest_p2
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_link_contest_p3
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_link_contest_p4
	song mus_encounter_rich, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_verdanturf
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rustboro
	song mus_poke_center, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route104
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route119
	song mus_cycling, MUSIC_PLAYER_BGM, 0
	song mus_poke_mart, MUSIC_PLAYER_BGM, 0
	song mus_littleroot, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_mt_chimney
	song mus_encounter_female, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_lilycove
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route111
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_help
	song mus_underwater, MUSIC_PLAYER_BGM, 0
	song mus_victory_trainer, MUSIC_PLAYER_BGM, 0
	song mus_title, MUSIC_PLAYER_BGM, 0
	song mus_intro, MUSIC_PLAYER_BGM, 0
	song mus_encounter_may, MUSIC_PLAYER_BGM, 0
	song mus_encounter_intense, MUSIC_PLAYER_BGM, 0
	song mus_encounter_cool, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_route113
	song mus_encounter_aqua, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_follow_me
	song mus_encounter_brendan, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_ever_grande
	song mus_encounter_suspicious, MUSIC_PLAYER_BGM, 0
	song mus_victory_aqua_magma, MUSIC_PLAYER_BGM, 0
	song mus_cable_car, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_game_corner
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_dewford
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_safari_zone
	song mus_victory_road, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_aqua_magma_hideout
	song mus_sailing, MUSIC_PLAYER_BGM, 0
	song mus_mt_pyre, MUSIC_PLAYER_BGM, 0
	song mus_slateport, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_mt_pyre_exterior
	song mus_school, MUSIC_PLAYER_BGM, 0
	song mus_hall_of_fame, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_fallarbor
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_sealed_chamber
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_contest_winner
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_contest
	song mus_encounter_magma, MUSIC_PLAYER_BGM, 0
	song mus_intro_battle, MUSIC_PLAYER_BGM, 0
	song mus_abnormal_weather, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_weather_groudon
	song mus_sootopolis, MUSIC_PLAYER_BGM, 0
	song mus_contest_results, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_hall_of_fame_room
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_trick_house
	song mus_encounter_twins, MUSIC_PLAYER_BGM, 0
	song mus_encounter_elite_four, MUSIC_PLAYER_BGM, 0
	song mus_encounter_hiker, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_contest_lobby
	song mus_encounter_interviewer, MUSIC_PLAYER_BGM, 0
	song mus_encounter_champion, MUSIC_PLAYER_BGM, 0
	song mus_credits, MUSIC_PLAYER_BGM, 0
	song mus_end, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_frontier
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_arena
	song mus_obtain_b_points, MUSIC_PLAYER_SE2, 2
	song mus_register_match_call, MUSIC_PLAYER_SE2, 2
	song mus_b_pyramid, MUSIC_PLAYER_BGM, 0
	song mus_b_pyramid_top, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_palace
	song mus_rayquaza_appears, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_tower
	song mus_obtain_symbol, MUSIC_PLAYER_SE2, 2
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_dome
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_pike
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_b_factory
	song mus_vs_rayquaza, MUSIC_PLAYER_BGM, 0
	song mus_vs_frontier_brain, MUSIC_PLAYER_BGM, 0
	song mus_vs_mew, MUSIC_PLAYER_BGM, 0
	song mus_b_dome_lobby, MUSIC_PLAYER_BGM, 0
	song mus_vs_wild, MUSIC_PLAYER_BGM, 0
	song mus_vs_aqua_magma, MUSIC_PLAYER_BGM, 0
	song mus_vs_trainer, MUSIC_PLAYER_BGM, 0
	song mus_vs_gym_leader, MUSIC_PLAYER_BGM, 0
	song mus_vs_champion, MUSIC_PLAYER_BGM, 0
	song mus_vs_regi, MUSIC_PLAYER_BGM, 0
	song mus_vs_kyogre_groudon, MUSIC_PLAYER_BGM, 0
	song mus_vs_rival, MUSIC_PLAYER_BGM, 0
	song mus_vs_elite_four, MUSIC_PLAYER_BGM, 0
	song mus_vs_aqua_magma_leader, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_follow_me
	song mus_rg_game_corner, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_rocket_hideout
	song mus_rg_gym, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_jigglypuff
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_intro_fight
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_title
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_cinnabar
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_lavender
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_heal
	song mus_rg_cycling, MUSIC_PLAYER_BGM, 0
	song mus_rg_encounter_rocket, MUSIC_PLAYER_BGM, 0
	song mus_rg_encounter_girl, MUSIC_PLAYER_BGM, 0
	song mus_rg_encounter_boy, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_hall_of_fame
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_viridian_forest
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_mt_moon
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_poke_mansion
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_credits
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_route1
	song mus_rg_route24, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_route3
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_route11
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_victory_road
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vs_gym_leader
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vs_trainer
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vs_wild
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vs_champion
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_pallet
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_oak_lab
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_oak
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_poke_center
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_ss_anne
	song mus_rg_surf, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_poke_tower
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_silph
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_fuchsia
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_celadon
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_victory_trainer
	song mus_rg_victory_wild, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_victory_gym_leader
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vermillion
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_pewter
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_encounter_rival
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_rival_exit
	song mus_rg_dex_rating, MUSIC_PLAYER_SE2, 2
	song mus_rg_obtain_key_item, MUSIC_PLAYER_SE2, 2
	song mus_rg_caught_intro, MUSIC_PLAYER_SE2, 2
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_photo
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_game_freak
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_caught
	song mus_rg_new_game_instruct, MUSIC_PLAYER_BGM, 0
	song mus_rg_new_game_intro, MUSIC_PLAYER_BGM, 0
	song mus_rg_new_game_exit, MUSIC_PLAYER_BGM, 0
	song mus_rg_poke_jump, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_union_room
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_net_center
	song mus_rg_mystery_gift, MUSIC_PLAYER_BGM, 0
	song mus_rg_berry_pick, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_cave
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_teachy_tv_show
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_route
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_dungeon
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_123
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_45
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_sevii_67
	song mus_rg_poke_flute, MUSIC_PLAYER_SE2, 2
	song mus_rg_vs_deoxys, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_vs_mewtwo
	song mus_rg_vs_legend, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_encounter_gym_leader
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_encounter_deoxys
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_trainer_tower
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_slow_pallet
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_rg_teachy_tv_menu
	song mus_tourmaline_prof, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_trainer, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_ace, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_wild, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_gym_leader, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_elite_four, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_champion, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_legendary, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_mythical, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_eternatus, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_heroes, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_frontier_brain, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_shiny, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_double, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_rival, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_wally, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_barry, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_hop, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_gladion, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_marnie, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_hugh, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_n, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aqua, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aqua_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aqua_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_magma, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_magma_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_magma_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_rocket, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_rocket_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_rocket_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_galactic, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_galactic_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_galactic_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_plasma, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_plasma_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_plasma_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_colress, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_flare, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_flare_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_flare_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_skull, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_skull_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_skull_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_yell, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_yell_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_yell_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aether, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aether_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_aether_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_cosmos, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_cosmos_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_cosmos_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_licht, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_licht_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_licht_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_eternity, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_eternity_admin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_eternity_boss, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_cynthia, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_leon, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_diantha, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_alder, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_mustard, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_zinnia, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_flare, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_skull, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_aether, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_galactic, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_plasma, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_cosmos, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_rocket, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_gladion, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_marnie, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_hop, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_barry, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_cynthia, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_leon, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_diantha, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_alder, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_n, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_mustard, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_zinnia, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_lillie, MUSIC_PLAYER_BGM, 0
	song mus_tm_intro_cute, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_totem, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid_mega, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid_tera, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid_dynamax, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid_primal, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_raid_final, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_totem_wild, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_totem_deep, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_totem_storm, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_totem_final, MUSIC_PLAYER_BGM, 0
	song ph_trap_blend, MUSIC_PLAYER_SE2, 2
	song ph_trap_held, MUSIC_PLAYER_SE2, 2
	song ph_trap_solo, MUSIC_PLAYER_SE2, 2
	song ph_face_blend, MUSIC_PLAYER_SE2, 2
	song ph_face_held, MUSIC_PLAYER_SE2, 2
	song ph_face_solo, MUSIC_PLAYER_SE2, 2
	song ph_cloth_blend, MUSIC_PLAYER_SE2, 2
	song ph_cloth_held, MUSIC_PLAYER_SE2, 2
	song ph_cloth_solo, MUSIC_PLAYER_SE2, 2
	song ph_dress_blend, MUSIC_PLAYER_SE2, 2
	song ph_dress_held, MUSIC_PLAYER_SE2, 2
	song ph_dress_solo, MUSIC_PLAYER_SE2, 2
	song ph_fleece_blend, MUSIC_PLAYER_SE2, 2
	song ph_fleece_held, MUSIC_PLAYER_SE2, 2
	song ph_fleece_solo, MUSIC_PLAYER_SE2, 2
	song ph_kit_blend, MUSIC_PLAYER_SE2, 2
	song ph_kit_held, MUSIC_PLAYER_SE2, 2
	song ph_kit_solo, MUSIC_PLAYER_SE2, 2
	song ph_price_blend, MUSIC_PLAYER_SE2, 2
	song ph_price_held, MUSIC_PLAYER_SE2, 2
	song ph_price_solo, MUSIC_PLAYER_SE2, 2
	song ph_lot_blend, MUSIC_PLAYER_SE2, 2
	song ph_lot_held, MUSIC_PLAYER_SE2, 2
	song ph_lot_solo, MUSIC_PLAYER_SE2, 2
	song ph_goat_blend, MUSIC_PLAYER_SE2, 2
	song ph_goat_held, MUSIC_PLAYER_SE2, 2
	song ph_goat_solo, MUSIC_PLAYER_SE2, 2
	song ph_thought_blend, MUSIC_PLAYER_SE2, 2
	song ph_thought_held, MUSIC_PLAYER_SE2, 2
	song ph_thought_solo, MUSIC_PLAYER_SE2, 2
	song ph_choice_blend, MUSIC_PLAYER_SE2, 2
	song ph_choice_held, MUSIC_PLAYER_SE2, 2
	song ph_choice_solo, MUSIC_PLAYER_SE2, 2
	song ph_mouth_blend, MUSIC_PLAYER_SE2, 2
	song ph_mouth_held, MUSIC_PLAYER_SE2, 2
	song ph_mouth_solo, MUSIC_PLAYER_SE2, 2
	song ph_foot_blend, MUSIC_PLAYER_SE2, 2
	song ph_foot_held, MUSIC_PLAYER_SE2, 2
	song ph_foot_solo, MUSIC_PLAYER_SE2, 2
	song ph_goose_blend, MUSIC_PLAYER_SE2, 2
	song ph_goose_held, MUSIC_PLAYER_SE2, 2
	song ph_goose_solo, MUSIC_PLAYER_SE2, 2
	song ph_strut_blend, MUSIC_PLAYER_SE2, 2
	song ph_strut_held, MUSIC_PLAYER_SE2, 2
	song ph_strut_solo, MUSIC_PLAYER_SE2, 2
	song ph_cure_blend, MUSIC_PLAYER_SE2, 2
	song ph_cure_held, MUSIC_PLAYER_SE2, 2
	song ph_cure_solo, MUSIC_PLAYER_SE2, 2
	song ph_nurse_blend, MUSIC_PLAYER_SE2, 2
	song ph_nurse_held, MUSIC_PLAYER_SE2, 2
	song ph_nurse_solo, MUSIC_PLAYER_SE2, 2
	song se_tm_phoenix, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_drum, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_awaken, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_call, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_shield, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_shatter, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_rage, MUSIC_PLAYER_SE1, 1
	song se_tm_totem_stage, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_awaken, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_shield, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_break, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_charge, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_blast, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_cheer, MUSIC_PLAYER_SE1, 1
	song mus_tm_coralia, MUSIC_PLAYER_BGM, 0
	song mus_tm_coralia_home, MUSIC_PLAYER_BGM, 0
	song mus_tm_nightmare, MUSIC_PLAYER_BGM, 0
	song mus_tm_coralia_beach, MUSIC_PLAYER_BGM, 0
	song mus_tm_coralia_forest, MUSIC_PLAYER_BGM, 0
	song mus_tm_mossgrove, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_tm_grove_center
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_tm_grove_mart
	song mus_tm_lab, MUSIC_PLAYER_BGM, 0
	song mus_tm_blossom_woods, MUSIC_PLAYER_BGM, 0
	song mus_tm_lighthouse, MUSIC_PLAYER_BGM, 0
	song mus_tm_lighthouse_day, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_corvin, MUSIC_PLAYER_BGM, 0
	song mus_tm_vs_linnea, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_corvin, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_linnea, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_licht, MUSIC_PLAYER_BGM, 0
	song mus_tm_enc_eternity, MUSIC_PLAYER_BGM, 0
	song mus_tm_mossgrove_home, MUSIC_PLAYER_BGM, 0
	song mus_tm_palmera, MUSIC_PLAYER_BGM, 0
	song mus_tm_palmera_home, MUSIC_PLAYER_BGM, 0
	song mus_dummy, MUSIC_PLAYER_BGM, 0 @ not used: mus_tm_gym
	song mus_tm_raid_lobby, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_wild, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_trainer, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_gym, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_rival, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_licht, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_eternity, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_raid, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_totem, MUSIC_PLAYER_BGM, 0
	song mus_tm_victory_champion, MUSIC_PLAYER_BGM, 0
	song se_tm_text, MUSIC_PLAYER_SE2, 2
	song se_tm_cursor, MUSIC_PLAYER_SE2, 2
	song se_tm_tab, MUSIC_PLAYER_SE2, 2
	song se_tm_open, MUSIC_PLAYER_SE2, 2
	song se_tm_back, MUSIC_PLAYER_SE2, 2
	song se_tm_plus, MUSIC_PLAYER_SE2, 2
	song se_tm_minus, MUSIC_PLAYER_SE2, 2
	song se_tm_accept, MUSIC_PLAYER_SE2, 2
	song se_tm_hit_normal, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_fighting, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_flying, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_poison, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_ground, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_rock, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_bug, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_ghost, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_steel, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_fire, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_water, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_grass, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_electric, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_psychic, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_ice, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_dragon, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_dark, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_fairy, MUSIC_PLAYER_SE1, 1
	song se_tm_hit_sound, MUSIC_PLAYER_SE1, 1
	song se_tm_a_whoosh, MUSIC_PLAYER_SE2, 2
	song se_tm_a_swing, MUSIC_PLAYER_SE2, 2
	song se_tm_a_dash, MUSIC_PLAYER_SE2, 2
	song se_tm_a_cut, MUSIC_PLAYER_SE2, 2
	song se_tm_a_bite, MUSIC_PLAYER_SE2, 2
	song se_tm_a_charge, MUSIC_PLAYER_SE2, 2
	song se_tm_a_power, MUSIC_PLAYER_SE2, 2
	song se_tm_a_beam, MUSIC_PLAYER_SE2, 2
	song se_tm_a_ray, MUSIC_PLAYER_SE2, 2
	song se_tm_a_flame, MUSIC_PLAYER_SE2, 2
	song se_tm_a_splash, MUSIC_PLAYER_SE2, 2
	song se_tm_a_zap, MUSIC_PLAYER_SE2, 2
	song se_tm_a_freeze, MUSIC_PLAYER_SE2, 2
	song se_tm_a_wind, MUSIC_PLAYER_SE2, 2
	song se_tm_a_leaf, MUSIC_PLAYER_SE2, 2
	song se_tm_a_boom, MUSIC_PLAYER_SE2, 2
	song se_tm_a_rumble, MUSIC_PLAYER_SE2, 2
	song se_tm_a_stomp, MUSIC_PLAYER_SE2, 2
	song se_tm_a_rocks, MUSIC_PLAYER_SE2, 2
	song se_tm_a_goo, MUSIC_PLAYER_SE2, 2
	song se_tm_a_gas, MUSIC_PLAYER_SE2, 2
	song se_tm_a_hex, MUSIC_PLAYER_SE2, 2
	song se_tm_a_mind, MUSIC_PLAYER_SE2, 2
	song se_tm_a_drain, MUSIC_PLAYER_SE2, 2
	song se_tm_a_heal, MUSIC_PLAYER_SE2, 2
	song se_tm_a_up, MUSIC_PLAYER_SE2, 2
	song se_tm_a_down, MUSIC_PLAYER_SE2, 2
	song se_tm_a_shield, MUSIC_PLAYER_SE2, 2
	song se_tm_a_sparkle, MUSIC_PLAYER_SE2, 2
	song se_tm_a_kiss, MUSIC_PLAYER_SE2, 2
	song se_tm_a_lock, MUSIC_PLAYER_SE2, 2
	song se_tm_a_chain, MUSIC_PLAYER_SE2, 2
	song se_tm_a_gear, MUSIC_PLAYER_SE2, 2
	song se_tm_a_web, MUSIC_PLAYER_SE2, 2
	song se_tm_a_buzz, MUSIC_PLAYER_SE2, 2
	song se_tm_a_roar, MUSIC_PLAYER_SE2, 2
	song se_tm_a_time, MUSIC_PLAYER_SE2, 2
	song se_tm_a_star, MUSIC_PLAYER_SE2, 2
	song se_tm_a_moon, MUSIC_PLAYER_SE2, 2
	song se_tm_a_flash, MUSIC_PLAYER_SE2, 2
	song se_tm_a_coin, MUSIC_PLAYER_SE2, 2
	song se_tm_a_swallow, MUSIC_PLAYER_SE2, 2
	song se_tm_a_yawn, MUSIC_PLAYER_SE2, 2
	song se_tm_a_laugh, MUSIC_PLAYER_SE2, 2
	song se_tm_raid_crystal, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_stun, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_move, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_set, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_leave, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_card, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_rare, MUSIC_PLAYER_SE1, 1
	song se_tm_raid_rank, MUSIC_PLAYER_SE1, 1
	song mus_tm_coralia_night, MUSIC_PLAYER_BGM, 0
	song mus_tm_coralia_coast, MUSIC_PLAYER_BGM, 0
	song mus_tm_palmera_beach, MUSIC_PLAYER_BGM, 0
	song mus_tm_link, MUSIC_PLAYER_BGM, 0
	song se_tm_cast_normal, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_fighting, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_flying, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_poison, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_ground, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_rock, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_bug, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_ghost, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_steel, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_fire, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_water, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_grass, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_electric, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_psychic, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_ice, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_dragon, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_dark, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_fairy, MUSIC_PLAYER_SE1, 1
	song se_tm_cast_sound, MUSIC_PLAYER_SE1, 1
	song mus_tm_frosthorn, MUSIC_PLAYER_BGM, 0
	song mus_tm_frosthorn_snow, MUSIC_PLAYER_BGM, 0
	song mus_tm_firnheim, MUSIC_PLAYER_BGM, 0
	song mus_tm_frost_cave, MUSIC_PLAYER_BGM, 0

	.align 2
dummy_song_header:
	.byte 0, 0, 0, 0
