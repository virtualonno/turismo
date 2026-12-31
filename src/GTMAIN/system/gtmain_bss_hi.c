/* Race engine shared state buffers. */
#include "gt_config.h"

#if GT_LOCALE_US
static unsigned char s_gtmain_bss_hi_us_origin[0x4];
static unsigned char _que[0x4];
static unsigned char s_seg_0_1[0x17c];
static unsigned char _spu_RQ[0x4];
static unsigned char s_seg_1_1[0x1c];
static unsigned char g_gtmain_champ_session_flag[0x4];
static unsigned char s_seg_2_1[0xc];
static unsigned char g_gtmain_ot_node_prio1_overlay[0x4];
static unsigned char s_seg_3_1[0x14];
static unsigned char g_gtmain_ot_cur_prio1_overlay[0x4];
static unsigned char replay_mode[0x4];
static unsigned char g_gtmain_pit_menu_stage_flag[0x2];
static unsigned char start_countdown_frames[0x2];
static unsigned char g_gtmain_xa_play_loop_flag[0x4];
static unsigned char frame_rate_mode[0x4];
static unsigned char g_gtmain_arcade_class_idx[0x4];
static unsigned char g_gtmain_ot_node_prio5_world[0x4];
static unsigned char s_seg_11_1[0x14];
static unsigned char g_gtmain_ot_cur_prio5_world[0x4];
static unsigned char g_gtmain_split_screen_flag[0x8];
static unsigned char g_gtmain_p1_controller_port[0x4];
static unsigned char g_gtmain_saved_odometer_dist[0x4];
static unsigned char g_gtmain_race_lap_limit[0x2];
static unsigned char g_gtmain_champ_overall_place[0x2];
static unsigned char g_gtmain_ot_node_prio2_hud[0x4];
static unsigned char s_seg_18_1[0x14];
static unsigned char g_gtmain_ot_cur_prio2_hud[0x4];
static unsigned char s_seg_19_1[0x4];
static unsigned char g_gtmain_ot_node_prio4_mirror[0x4];
static unsigned char s_seg_20_1[0x14];
static unsigned char g_gtmain_ot_cur_prio4_mirror[0x4];
static unsigned char g_gtmain_pit_menu_variant[0x4];
static unsigned char next_exe[0x4];
static unsigned char g_gtmain_eu_cfg_car_count[0x28];
static unsigned char current_course;
static unsigned char g_gtmain_course_ranking_idx;
static unsigned char g_gtmain_default_grid_size;
static unsigned char g_gtmain_race_bgm_track_id;
static unsigned char g_gtmain_session_exit_code;
static unsigned char g_gtmain_active_xa_track_id;
static unsigned char g_gtmain_prestart_gear_select[0x2];
static unsigned char g_gtmain_player_car_ids[0x2];
static unsigned char g_gtmain_p2_car_id[0x2];
static unsigned char g_gtmain_mirror_render_enable;
static unsigned char g_gtmain_p2_controller_port;
static unsigned char g_gtmain_race_finished_flag[0x2];
static unsigned char s_seg_36_1[0x4];
static unsigned char g_gtmain_player_car_slot_meta[0x2];
static unsigned char g_gtmain_player_finish_rank[0x2];
static unsigned char s_seg_38_1[0x2];
static unsigned char g_gtmain_finish_phase[0x2];
static unsigned char g_gtmain_pause_active;
static unsigned char g_gtmain_xa_music_playing;
static unsigned char g_gtmain_finish_phase_timer[0x2];
static unsigned char demo_replay[0x2];
static unsigned char start_countdown_seconds[0x2];
static unsigned char g_gtmain_ot_node_prio6_bg[0x4];
static unsigned char s_seg_45_1[0x14];
static unsigned char g_gtmain_ot_cur_prio6_bg[0x4];
static unsigned char s_seg_46_1[0x4];
static unsigned char camera_event[0x4];
static unsigned char s_seg_47_1[0xc];
static unsigned char g_gtmain_p1_camera_state[0x4];
static unsigned char s_seg_48_1[0xf4];
static unsigned char g_gtmain_p1_camera_hud_hide[0x4];
static unsigned char s_seg_49_1[0x18];
static unsigned char g_gtmain_p2_camera_state[0x114];
static unsigned char g_gtmain_active_camera_ptr[0x4];
static unsigned char s_seg_51_1[0x4];
static unsigned char g_gtmain_race_rng_seed[0x4];
static unsigned char s_seg_52_1[0xa];
static unsigned char g_gtmain_ai_car_packed_base[0x2];
static unsigned char g_gtmain_ai_car_packed_ids[0x4];
static unsigned char s_seg_54_1[0xc];
static unsigned char g_gtmain_grid_order_map[0x4];
static unsigned char s_seg_55_1[0x2];
static unsigned char g_gtmain_total_entrant_slots[0x2];
static unsigned char s_seg_56_1[0x4];
static unsigned char s_seg_56_2[0x4];
static unsigned char g_gtmain_race_entries[0x2];
static unsigned char s_seg_57_1;
static unsigned char g_gtmain_p1_entry_grid_slot;
static unsigned char g_gtmain_car_image_entries[0x48];
static unsigned char g_gtmain_entry1_car_id[0x2];
static unsigned char g_gtmain_entry1_car_color;
static unsigned char g_gtmain_entry1_grid_slot;
static unsigned char s_seg_62_1[0x4];
static unsigned char g_gtmain_entry1_model_ptr[0x17c];
static unsigned char g_gtmain_champ_points[0x4];
static unsigned char s_seg_64_1[0xc];
static unsigned char g_gtmain_car_slots[0x4];
static unsigned char s_seg_65_1[0x18];
static unsigned char s_slot_66[0x4];
static unsigned char g_gtmain_car0_finish_time[0x4];
static unsigned char g_gtmain_car0_finish_place[0x4];
static unsigned char g_gtmain_car0_phys_state[0x4];
static unsigned char s_seg_69_1[0x34];
static unsigned char g_gtmain_car0_lap_count[0x4];
static unsigned char s_seg_70_1[0x774];
static unsigned char g_gtmain_car0_odometer[0x4];
static unsigned char s_seg_71_1[0xd8];
static unsigned char g_gtmain_car0_pose[0x68];
static unsigned char g_gtmain_car0_model_id[0x4];
static unsigned char g_gtmain_car0_model_ptr[0x4];
static unsigned char s_seg_74_1[0x42c];
static unsigned char g_gtmain_car_slots_tail_bss[0x4];
static unsigned char s_seg_75_1[0x41ec];
static unsigned char g_gtmain_player_car_records[0x4];
static unsigned char s_seg_76_1[0x56];
static unsigned char g_gtmain_car0_wear_factor[0x2];
static unsigned char s_seg_77_1;
static unsigned char g_gtmain_car0_trans_mode;
static unsigned char s_seg_78_1[0x2];
static unsigned char g_gtmain_p2_car_record[0x4];
static unsigned char s_seg_79_1[0x5c];
static unsigned char g_gtmain_car_specs[0x4];
static unsigned char s_seg_80_1[0x17e];
static unsigned char g_gtmain_car1_spec[0x2];
static unsigned char s_seg_81_1[0x78c];
static unsigned char g_gtmain_event_setup_backup[0x4];
static unsigned char s_seg_82_1[0x42];
static unsigned char g_gtmain_active_car_count[0x2];
static unsigned char g_gtmain_track_nodes_ptr[0x4];
static unsigned char g_gtmain_course_ai_lines_ptr[0x4];
static unsigned char g_gtmain_course_data_ptr[0x4];
static unsigned char g_gtmain_arcade_target_time[0xc];
static unsigned char g_gtmain_p1_pad_state[0x4];
static unsigned char s_seg_88_1[0x2];
static unsigned char g_gtmain_p1_pad_held[0x2];
static unsigned char g_gtmain_p1_pad_pressed[0x4];
static unsigned char s_seg_90_1[0x54];
static unsigned char g_gtmain_aux_pad_state[0x4];
static unsigned char s_seg_91_1[0x5c];
static unsigned char g_gtmain_p2_pad_state[0x4];
static unsigned char s_seg_92_1[0x5c];
static unsigned char g_gtmain_license_title_buf[0x4];
static unsigned char s_seg_93_1[0x1c];
static unsigned char g_gtmain_loc_string_block[0x4];
static unsigned char s_seg_94_1[0x6];
static unsigned char k_gtos_mc_title_save_replay_jp[0x2];
static unsigned char s_seg_95_1[0x12];
static unsigned char k_gtmain_mc_delete_replay_title[0x2];
static unsigned char s_seg_96_1[0x4];
static unsigned char s_seg_96_2[0xc];
static unsigned char k_gtmain_mc_edit_replay_title[0x4];
static unsigned char s_seg_97_1[0x15];
static unsigned char k_gtos_mc_title_load_replay_jp;
static unsigned char s_seg_98_1[0x2];
static unsigned char s_seg_98_2[0xd];
static unsigned char k_gtos_mc_title_load_ghost_jp;
static unsigned char s_seg_99_1[0x2];
static unsigned char s_seg_99_2[0x17];
static unsigned char g_gtmain_us_mc_opt_slot_1;
static unsigned char s_seg_100_1[0xc];
static unsigned char g_gtmain_us_mc_opt_slot_2[0x4];
static unsigned char s_seg_101_1[0x9];
static unsigned char g_gtmain_us_mc_opt_change_slot;
static unsigned char s_seg_102_1[0x2];
static unsigned char s_seg_102_2[0x4];
static unsigned char s_seg_102_3[0x7];
static unsigned char g_gtmain_us_mc_opt_exit;
static unsigned char s_seg_103_1[0x7];
static unsigned char g_gtmain_us_mc_opt_yes;
static unsigned char s_seg_104_1[0x3];
static unsigned char g_gtmain_us_mc_opt_no;
static unsigned char s_seg_105_1[0x4];
static unsigned char s_seg_105_2[0x47];
static unsigned char g_gtmain_us_mc_prompt_slot_1;
static unsigned char s_seg_106_1[0x14];
static unsigned char g_gtmain_us_mc_prompt_slot_2[0x4];
static unsigned char s_seg_107_1[0x11];
static unsigned char g_gtmain_us_mc_str_choose_other_slot;
static unsigned char s_seg_108_1[0x2];
static unsigned char s_seg_108_2[0x4];
static unsigned char s_seg_108_3[0xe0];
static unsigned char g_gtmain_us_mc_str_format[0x102];
static unsigned char g_gtmain_us_mc_str_save_again[0x2];
static unsigned char s_seg_110_1[0x4];
static unsigned char s_seg_110_2[0x11];
static unsigned char g_gtmain_us_mc_str_cancel;
static unsigned char s_seg_111_1[0x2];
static unsigned char s_seg_111_2[0x4];
static unsigned char s_seg_111_3[0x16];
static unsigned char g_gtmain_us_mc_str_load[0x2];
static unsigned char s_seg_112_1[0x12d];
static unsigned char g_gtmain_us_mc_str_load_again;
static unsigned char s_seg_113_1[0x2];
static unsigned char s_seg_113_2[0x5c];
static unsigned char g_gtmain_us_mc_str_complete[0x4];
static unsigned char s_seg_114_1[0x96];
static unsigned char g_gtmain_us_mc_str_try_again[0x2];
static unsigned char s_seg_115_1[0x75];
static unsigned char g_gtmain_us_mc_str_overwrite;
static unsigned char s_seg_116_1[0x2];
static unsigned char s_seg_116_2[0x86];
static unsigned char k_osk_end_key_str[0x2];
static unsigned char s_seg_117_1[0x3];
static unsigned char arcade_race_type_text;
static unsigned char s_seg_118_1[0x4];
static unsigned char s_seg_118_2[0x57];
static unsigned char g_gtmain_str_results_title;
static unsigned char s_seg_119_1[0x21];
static unsigned char g_gtmain_str_enter_your_name;
static unsigned char s_seg_120_1[0x2];
static unsigned char s_seg_120_2[0x4];
static unsigned char s_seg_120_3[0xf];
static unsigned char g_gtmain_str_total_time;
static unsigned char s_seg_121_1[0x1d];
static unsigned char g_gtmain_us_str_lap_caption;
static unsigned char s_seg_122_1[0x2];
static unsigned char s_seg_122_2[0xe];
static unsigned char g_gtmain_us_str_new_record_caption[0x2];
static unsigned char s_seg_123_1[0x68];
static unsigned char g_gtmain_str_menu_start[0x41];
static unsigned char g_gtmain_str_menu_records;
static unsigned char s_seg_125_1[0x2];
static unsigned char s_seg_125_2[0x4];
static unsigned char s_seg_125_3[0x59];
static unsigned char g_rpl_lbl_4;
static unsigned char s_seg_126_1[0x2];
static unsigned char s_seg_126_2[0x4];
static unsigned char s_seg_126_3[0x34];
static unsigned char g_gtmain_str_no_entry[0x4];
static unsigned char s_seg_127_1[0x98];
static unsigned char g_gtmain_str_press_any_button[0x19];
static unsigned char g_gtmain_str_congratulations;
static unsigned char s_seg_129_1[0x2];
static unsigned char s_seg_129_2[0x4];
static unsigned char s_seg_129_3[0xd5];
static unsigned char g_gtmain_str_total_credits;
static unsigned char s_seg_130_1[0x2];
static unsigned char s_seg_130_2[0xc];
static unsigned char g_gtmain_str_pole_position[0x4];
static unsigned char s_seg_131_1[0x41];
static unsigned char g_gtmain_us_str_challenge_400m;
static unsigned char s_seg_132_1[0x2];
static unsigned char s_seg_132_2[0x4];
static unsigned char s_seg_132_3[0xc];
static unsigned char g_gtmain_us_str_challenge_1000m[0x4];
static unsigned char s_seg_133_1[0x10];
static unsigned char g_gtmain_str_challenge_max_speed_or_eu_rpm[0xaa];
static unsigned char g_gtmain_fmt_speed_kmh[0x2];
static unsigned char s_seg_135_1[0x4];
static unsigned char s_seg_135_2[0x23];
static unsigned char g_gtmain_str_tune_transmission;
static unsigned char s_seg_136_1[0x4];
static unsigned char s_seg_136_2[0x8];
static unsigned char g_gtmain_str_tune_at[0x3];
static unsigned char g_gtmain_str_tune_mt;
static unsigned char s_seg_138_1[0x4];
static unsigned char s_seg_138_2[0x26];
static unsigned char g_gtmain_str_start_qualify_prompt[0x2];
static unsigned char s_seg_139_1[0x30];
static unsigned char g_gtmain_str_pit_choice_yes[0x4];
static unsigned char g_gtmain_str_pit_choice_no[0x4];
static unsigned char s_seg_141_1;
static unsigned char g_gtmain_str_skip_qualify_prompt;
static unsigned char s_seg_142_1[0x2];
static unsigned char s_seg_142_2[0x4];
static unsigned char s_seg_142_3[0x52];
static unsigned char g_gtmain_unit_power_ps[0x2];
static unsigned char s_seg_143_1[0x4];
static unsigned char s_seg_143_2[0x8];
static unsigned char g_gtmain_unit_rpm_upper[0x53];
static unsigned char k_gtmain_mc_files_free_fmt;
static unsigned char s_seg_145_1[0x4];
static unsigned char s_seg_145_2[0x11d];
static unsigned char k_gt_tune_group_suspension;
static unsigned char s_seg_146_1[0x2];
static unsigned char s_seg_146_2[0x9];
static unsigned char k_gt_tune_group_engine;
static unsigned char s_seg_147_1[0x2];
static unsigned char s_seg_147_2[0x4];
static unsigned char s_seg_147_3[0xe];
static unsigned char k_gt_tune_group_drivetrain[0x2];
static unsigned char s_seg_148_1[0xe];
static unsigned char k_gt_tune_group_aspiration[0x2];
static unsigned char s_seg_149_1[0xa];
static unsigned char g_gtmain_str_setup_front[0x2];
static unsigned char s_seg_150_1[0x4];
static unsigned char s_seg_150_2[0x4];
static unsigned char g_gtmain_str_setup_rear[0x4];
static unsigned char s_seg_151_1[0xa4];
static unsigned char k_gt_tune_lbl_tires[0x4];
static unsigned char s_seg_152_1[0x15];
static unsigned char k_gt_tune_lbl_brake_type;
static unsigned char s_seg_153_1[0x2];
static unsigned char s_seg_153_2[0xd];
static unsigned char k_gt_tune_lbl_brake_controller;
static unsigned char s_seg_154_1[0x2];
static unsigned char s_seg_154_2[0x10];
static unsigned char k_gt_tune_lbl_suspension_type[0x12];
static unsigned char k_gt_tune_lbl_computer[0x2];
static unsigned char s_seg_156_1[0x4];
static unsigned char s_seg_156_2[0x5];
static unsigned char k_gt_tune_lbl_turbine_type;
static unsigned char s_seg_157_1[0x2];
static unsigned char s_seg_157_2[0xc];
static unsigned char k_gt_tune_lbl_na_tuning[0x4];
static unsigned char s_seg_158_1[0x24];
static unsigned char k_gt_tune_lbl_gear_type[0x4];
static unsigned char s_seg_159_1[0xb];
static unsigned char k_gt_tune_lbl_flywheel;
static unsigned char s_seg_160_1[0x4];
static unsigned char s_seg_160_2[0xa];
static unsigned char k_gt_tune_lbl_clutch[0x2];
static unsigned char s_seg_161_1[0x4];
static unsigned char s_seg_161_2[0x4];
static unsigned char k_gt_tune_lbl_drive_shaft[0x4];
static unsigned char s_seg_162_1[0xc];
static unsigned char k_gt_tune_lbl_muffler_air_filter[0x4];
static unsigned char s_seg_163_1[0x10];
static unsigned char k_gt_tune_lbl_intercooler[0x14];
static unsigned char g_gtmain_str_ordinal_1st_base[0x4];
static unsigned char g_gear_label_1[0x4];
static unsigned char g_gear_label_2[0x4];
static unsigned char g_gear_label_3[0x4];
static unsigned char g_gear_label_4[0x4];
static unsigned char g_gear_label_5[0x4];
static unsigned char g_gear_label_6[0x4];
static unsigned char s_seg_171_1[0x7];
static unsigned char g_gtmain_str_setup_boost;
static unsigned char s_seg_172_1[0x9];
static unsigned char k_gt_tune_lbl_front_stabilizer;
static unsigned char s_seg_173_1[0x2];
static unsigned char s_seg_173_2[0x4];
static unsigned char s_seg_173_3[0xd];
static unsigned char k_gt_tune_lbl_rear_stabilizer;
static unsigned char s_seg_174_1[0x2];
static unsigned char s_seg_174_2[0x11];
static unsigned char k_gt_tune_lbl_normal;
static unsigned char s_seg_175_1[0x2];
static unsigned char s_seg_175_2[0x4];
static unsigned char s_seg_175_3[0xd];
static unsigned char k_gt_tune_lbl_semi_r_hh;
static unsigned char s_seg_176_1[0x2];
static unsigned char s_seg_176_2[0xe];
static unsigned char k_gt_tune_lbl_semi_r_sh[0x2];
static unsigned char s_seg_177_1[0xf];
static unsigned char k_gt_tune_lbl_semi_r_hs;
static unsigned char s_seg_178_1[0x10];
static unsigned char k_gt_tune_lbl_semi_r_ss[0x11];
static unsigned char k_gt_tune_lbl_racing_hh;
static unsigned char s_seg_180_1[0x2];
static unsigned char s_seg_180_2[0x4];
static unsigned char s_seg_180_3[0x9];
static unsigned char k_gt_tune_lbl_racing_sh;
static unsigned char s_seg_181_1[0x2];
static unsigned char s_seg_181_2[0x4];
static unsigned char s_seg_181_3[0x9];
static unsigned char k_gt_tune_lbl_racing_hs;
static unsigned char s_seg_182_1[0x2];
static unsigned char s_seg_182_2[0x4];
static unsigned char s_seg_182_3[0x9];
static unsigned char k_gt_tune_lbl_racing_ss;
static unsigned char s_seg_183_1[0x2];
static unsigned char s_seg_183_2[0x4];
static unsigned char s_seg_183_3[0x9];
static unsigned char k_gt_tune_lbl_racing;
static unsigned char s_seg_184_1[0x2];
static unsigned char s_seg_184_2[0x4];
static unsigned char s_seg_184_3[0x6];
static unsigned char k_gt_tune_lbl_sports[0x2];
static unsigned char s_seg_185_1[0x8];
static unsigned char k_gt_tune_lbl_semi_racing[0xd];
static unsigned char k_gt_tune_lbl_racing_support;
static unsigned char s_seg_187_1[0x2];
static unsigned char s_seg_187_2[0xc];
static unsigned char k_gt_tune_lbl_soft[0x4];
static unsigned char s_seg_188_1[0x4];
static unsigned char k_gt_tune_lbl_medium[0x4];
static unsigned char s_seg_189_1[0x3];
static unsigned char k_gt_tune_lbl_hard;
static unsigned char s_seg_190_1[0x4];
static unsigned char k_gt_tune_lbl_tuned_rom[0x12];
static unsigned char k_gt_tune_lbl_spec1[0x2];
static unsigned char s_seg_192_1[0x4];
static unsigned char s_seg_192_2[0x4];
static unsigned char k_gt_tune_lbl_spec2[0x4];
static unsigned char s_seg_193_1[0x6];
static unsigned char k_gt_tune_lbl_spec3[0x2];
static unsigned char s_seg_194_1[0x8];
static unsigned char k_gt_tune_lbl_spec4[0xa];
static unsigned char k_gt_tune_lbl_stage1[0x2];
static unsigned char s_seg_196_1[0x4];
static unsigned char s_seg_196_2[0x2];
static unsigned char k_gt_tune_lbl_stage2[0x2];
static unsigned char s_seg_197_1[0x4];
static unsigned char s_seg_197_2[0x2];
static unsigned char k_gt_tune_lbl_stage3[0x2];
static unsigned char s_seg_198_1[0x4];
static unsigned char s_seg_198_2[0x2];
static unsigned char k_gt_tune_lbl_close[0x2];
static unsigned char s_seg_199_1[0x4];
static unsigned char s_seg_199_2[0x6];
static unsigned char k_gt_tune_lbl_super_close[0x2];
static unsigned char s_seg_200_1[0x10];
static unsigned char k_gt_tune_lbl_single[0x8];
static unsigned char k_gt_tune_lbl_twin[0x8];
static unsigned char k_gt_tune_lbl_triple[0x9];
static unsigned char k_gt_tune_lbl_carbon;
static unsigned char s_seg_204_1[0x2];
static unsigned char s_seg_204_2[0x4];
static unsigned char s_seg_204_3[0x5];
static unsigned char k_gtmain_mc_save_game_label;
static unsigned char s_seg_205_1[0x2];
static unsigned char s_seg_205_2[0x10];
static unsigned char k_gtmain_mc_load_game_label[0x11];
static unsigned char k_gtmain_eu_mc_new_file_label;
static unsigned char s_seg_207_1[0x2];
static unsigned char s_seg_207_2[0x4];
static unsigned char s_seg_207_3[0xd];
static unsigned char k_gtmain_eu_mc_exit_label;
static unsigned char s_seg_208_1[0x2];
static unsigned char s_seg_208_2[0x9];
static unsigned char k_gtmain_replay_list_str_ok;
static unsigned char s_seg_209_1[0x2];
static unsigned char s_seg_209_2[0x4];
static unsigned char s_seg_209_3;
static unsigned char k_gtmain_replay_str_time_attack;
static unsigned char s_seg_210_1[0x2];
static unsigned char s_seg_210_2[0x4];
static unsigned char s_seg_210_3[0xd];
static unsigned char k_gtmain_replay_str_0_400m;
static unsigned char s_seg_211_1[0x2];
static unsigned char s_seg_211_2[0x3];
static unsigned char k_gtmain_replay_str_0_1000m;
static unsigned char s_seg_212_1[0x4];
static unsigned char s_seg_212_2[0x2];
static unsigned char k_gtmain_replay_str_max_speed[0x2];
static unsigned char s_seg_213_1[0x4];
static unsigned char s_seg_213_2[0x1e];
static unsigned char g_gtmain_str_test_course[0x2];
static unsigned char s_seg_214_1[0x11];
static unsigned char k_gtmain_replay_str_license;
static unsigned char s_seg_215_1[0x2];
static unsigned char s_seg_215_2[0x4];
static unsigned char s_seg_215_3[0x2];
static unsigned char k_gtmain_replay_fmt_license_b[0x2];
static unsigned char s_seg_216_1[0x4];
static unsigned char s_seg_216_2[0x8];
static unsigned char k_gtmain_replay_fmt_license_a[0xe];
static unsigned char k_gtmain_replay_fmt_license_ia[0x2];
static unsigned char s_seg_218_1[0xd];
static unsigned char k_gtmain_mc_other_car_file_txt;
static unsigned char s_seg_219_1[0x2];
static unsigned char s_seg_219_2[0x22];
static unsigned char k_gtmain_mc_missing_parts_txt[0x2];
static unsigned char s_seg_220_1[0x4];
static unsigned char s_seg_220_2[0x16];
static unsigned char k_gtmain_mc_can_load_txt[0x2];
static unsigned char s_seg_221_1[0x12];
static unsigned char k_gtmain_eu_mc_overwrite_txt[0x2];
static unsigned char s_seg_222_1[0x4];
static unsigned char s_seg_222_2[0x9];
static unsigned char k_gtmain_eu_mc_cancel_txt;
static unsigned char s_seg_223_1[0x2];
static unsigned char s_seg_223_2[0x4];
static unsigned char s_seg_223_3;
static unsigned char k_gtmain_eu_mc_new_file_txt;
static unsigned char s_seg_224_1[0x2];
static unsigned char s_seg_224_2[0x4];
static unsigned char s_seg_224_3[0xd];
static unsigned char g_mc_act_8;
static unsigned char s_seg_225_1[0x2];
static unsigned char s_seg_225_2[0x7];
static unsigned char g_mc_act_1;
static unsigned char s_seg_226_1[0x9];
static unsigned char g_mc_act_2;
static unsigned char s_seg_227_1[0x2];
static unsigned char s_seg_227_2[0x4];
static unsigned char s_seg_227_3[0x8];
static unsigned char g_mc_act_4[0x22];
static unsigned char g_mc_act_3[0x2];
static unsigned char s_seg_229_1[0x4];
static unsigned char s_seg_229_2[0xc];
static unsigned char g_mc_act_5[0x4];
static unsigned char s_seg_230_1[0x23];
static unsigned char g_gtmain_eu_mc_replay_blocks_hdr;
static unsigned char s_seg_231_1[0x4];
static unsigned char s_seg_231_2[0x38];
static unsigned char k_gtos_replay_delete_prompt[0x3b];
static unsigned char g_gtmain_str_mc_need_sector_fmt;
static unsigned char s_seg_233_1[0x4];
static unsigned char s_seg_233_2[0x15];
static unsigned char g_gtmain_str_mc_sector_free_fmt;
static unsigned char s_seg_234_1[0x2];
static unsigned char s_seg_234_2[0x24];
static unsigned char k_gtmain_replay_str_sector_unit[0x4];
static unsigned char s_seg_235_1[0x4];
static unsigned char k_gtmain_mc_slot_number_fmt[0x4];
static unsigned char s_seg_236_1[0x3];
static unsigned char g_gtmain_str_cup_spot_race;
static unsigned char s_seg_237_1[0x4];
static unsigned char s_seg_237_2[0xd];
static unsigned char g_gtmain_str_cup_sunday;
static unsigned char s_seg_238_1[0x2];
static unsigned char s_seg_238_2[0x9];
static unsigned char g_gtmain_str_cup_clubman;
static unsigned char s_seg_239_1[0x2];
static unsigned char s_seg_239_2[0x4];
static unsigned char s_seg_239_3[0x6];
static unsigned char g_gtmain_str_cup_gt[0x2];
static unsigned char s_seg_240_1[0x6];
static unsigned char g_gtmain_str_cup_gt_i[0x2];
static unsigned char s_seg_241_1[0x8];
static unsigned char g_gtmain_str_cup_normal_car[0x10];
static unsigned char g_gtmain_str_cup_tuned_car[0x15];
static unsigned char g_gtmain_str_cup_light_weight;
static unsigned char s_seg_244_1[0x2];
static unsigned char s_seg_244_2[0xb];
static unsigned char g_gtmain_str_cup_ff;
static unsigned char s_seg_245_1[0x4];
static unsigned char s_seg_245_2[0x3];
static unsigned char g_gtmain_str_cup_fr;
static unsigned char s_seg_246_1[0x4];
static unsigned char s_seg_246_2[0x3];
static unsigned char g_gtmain_str_cup_4wd;
static unsigned char s_seg_247_1[0x4];
static unsigned char s_seg_247_2[0x5];
static unsigned char g_gtmain_str_cup_mega;
static unsigned char s_seg_248_1[0x2];
static unsigned char s_seg_248_2[0x7];
static unsigned char g_gtmain_str_cup_jp_vs_us;
static unsigned char s_seg_249_1[0x13];
static unsigned char g_gtmain_str_cup_jp_vs_uk;
static unsigned char s_seg_250_1[0x4];
static unsigned char s_seg_250_2[0xe];
static unsigned char g_gtmain_str_cup_us_vs_uk[0x2];
static unsigned char s_seg_251_1[0xc];
static unsigned char g_gtmain_str_cup_g_valley_300[0x4];
static unsigned char s_seg_252_1[0xc];
static unsigned char g_gtmain_str_cup_all_night_1[0x4];
static unsigned char s_seg_253_1[0xa];
static unsigned char g_gtmain_str_cup_all_night_2[0x2];
static unsigned char s_seg_254_1[0x4];
static unsigned char s_seg_254_2[0x9];
static unsigned char g_gtmain_str_menu_ghost;
static unsigned char s_seg_255_1[0x2];
static unsigned char s_seg_255_2[0x4];
static unsigned char s_seg_255_3[0xc];
static unsigned char g_gtmain_eu_hud_locale_text_bank[0x4];
static unsigned char s_seg_256_1[0x37];
static unsigned char k_gtmain_hud_at_label;
static unsigned char s_seg_257_1[0x2f];
static unsigned char g_gtmain_str_pause_continue;
static unsigned char s_seg_258_1[0x9];
static unsigned char g_gtmain_str_hud_fastest_lap;
static unsigned char s_seg_259_1[0x2];
static unsigned char s_seg_259_2[0x4];
static unsigned char s_seg_259_3[0x49];
static unsigned char g_gtmain_str_pause_exit;
static unsigned char s_seg_260_1[0x2];
static unsigned char s_seg_260_2[0x4];
static unsigned char s_seg_260_3[0x9];
static unsigned char g_gtmain_str_pause_ghost;
static unsigned char s_seg_261_1[0x2];
static unsigned char s_seg_261_2[0x4];
static unsigned char s_seg_261_3[0x38];
static unsigned char g_gtmain_us_str_goal_time[0xa];
static unsigned char k_gtmain_hud_lap_label[0x2];
static unsigned char s_seg_263_1[0x4];
static unsigned char s_seg_263_2;
static unsigned char g_gtmain_str_hud_lap_time;
static unsigned char s_seg_264_1[0x2];
static unsigned char s_seg_264_2[0x4];
static unsigned char s_seg_264_3[0xa];
static unsigned char g_gtmain_str_license_prefix[0x2];
static unsigned char s_seg_265_1[0x4];
static unsigned char s_seg_265_2[0x3];
static unsigned char g_gtmain_us_str_license_test;
static unsigned char s_seg_266_1[0x4];
static unsigned char s_seg_266_2[0x10];
static unsigned char g_gtmain_eu_str_loading[0x15];
static unsigned char k_gtmain_hud_mt_label;
static unsigned char s_seg_268_1[0x2];
static unsigned char s_seg_268_2[0x2d];
static unsigned char s_slot_269;
static unsigned char s_seg_269_1[0x2];
static unsigned char s_seg_269_2[0x7];
static unsigned char g_gtmain_str_pause_pit_in;
static unsigned char s_seg_270_1[0x59];
static unsigned char g_gtmain_replay_label;
static unsigned char s_seg_271_1[0x2];
static unsigned char s_seg_271_2[0x4];
static unsigned char s_seg_271_3[0x26];
static unsigned char g_gtmain_str_pause_skip_qualify[0x2];
static unsigned char s_seg_272_1[0x22];
static unsigned char g_gtmain_str_pause_start_finals[0x2];
static unsigned char s_seg_273_1[0x4];
static unsigned char s_seg_273_2[0xb];
static unsigned char g_gtmain_str_pause_start_qualify;
static unsigned char s_seg_274_1[0x4];
static unsigned char s_seg_274_2[0x11];
static unsigned char session_text;
static unsigned char s_seg_275_1[0x2];
static unsigned char s_seg_275_2[0x4];
static unsigned char s_seg_275_3[0x51];
static unsigned char g_gtmain_str_hud_total_record;
static unsigned char s_seg_276_1[0x2];
static unsigned char s_seg_276_2[0x4];
static unsigned char s_seg_276_3[0x7];
static unsigned char total_time_label;
static unsigned char s_seg_277_1[0x74];
static unsigned char g_gtmain_session_max_speed[0x4];
static unsigned char g_gtmain_p1_battle_finish_time[0x4];
static unsigned char g_gtmain_best_lap_record_ms[0x4];
static unsigned char g_gtmain_best_total_record_ms[0x4];
static unsigned char g_gtmain_dist_checkpoint_times[0x4];
static unsigned char s_seg_282_1[0x10];
static unsigned char g_gtmain_p2_battle_finish_time[0xc];
static unsigned char g_gtmain_lap_times_ms[0x4];
static unsigned char s_seg_284_1[0x18c];
static unsigned char g_gtmain_new_best_lap_flag;
static unsigned char g_gtmain_new_total_record_flag;
static unsigned char s_seg_286_1[0x2];
static unsigned char total_time_ms[0x4];
static unsigned char g_gtos_active_menu_ctx[0x4];
static unsigned char s_seg_288_1[0x4];
static unsigned char g_gtmain_menu_root_ctx[0x4];
static unsigned char s_seg_289_1[0xfc];
static unsigned char g_gtmain_pit_dialog_open_flag[0x4];
static unsigned char s_seg_290_1[0x6];
static unsigned char g_gtmain_pit_dialog_width[0x2];
static unsigned char g_gtmain_pit_dialog_height[0x2];
static unsigned char g_gtmain_pit_dialog_margin_y[0x2];
static unsigned char g_gtmain_pit_dialog_row_step[0x2];
static unsigned char g_gtmain_pit_dialog_scroll_pos[0x2];
static unsigned char s_seg_295_1[0xc];
static unsigned char g_gtmain_pitmenu_locale_text_bank[0x4];
static unsigned char s_seg_296_1[0x56];
static unsigned char g_gtmain_str_tune_file_title[0x2];
static unsigned char s_seg_297_1[0xc];
static unsigned char g_gtmain_str_tune_setup_title[0x4];
static unsigned char s_seg_298_1[0xd];
static unsigned char g_gtmain_str_tune_change_parts_title;
static unsigned char s_seg_299_1[0x2];
static unsigned char s_seg_299_2[0x89];
static unsigned char k_gt_tune_title_stabilizer;
static unsigned char s_seg_300_1[0x2];
static unsigned char s_seg_300_2[0x4];
static unsigned char s_seg_300_3[0x15];
static unsigned char k_gt_tune_title_brake_balance;
static unsigned char s_seg_301_1[0x2];
static unsigned char s_seg_301_2[0x6f];
static unsigned char k_gt_tune_title_tires;
static unsigned char s_seg_302_1[0x17];
static unsigned char k_gt_tune_title_brake_type;
static unsigned char s_seg_303_1[0x1a];
static unsigned char k_gt_tune_title_suspension_type[0x2];
static unsigned char s_seg_304_1[0x4];
static unsigned char s_seg_304_2[0x17];
static unsigned char k_gt_tune_title_computer;
static unsigned char s_seg_305_1[0x13];
static unsigned char k_gt_tune_title_turbine_type;
static unsigned char s_seg_306_1[0x4];
static unsigned char s_seg_306_2[0x11];
static unsigned char k_gt_tune_title_na_tuning;
static unsigned char s_seg_307_1[0x2];
static unsigned char s_seg_307_2[0x4];
static unsigned char s_seg_307_3[0x17];
static unsigned char k_gt_tune_title_gear_type;
static unsigned char s_seg_308_1[0x1d];
static unsigned char k_gt_tune_title_flywheel;
static unsigned char s_seg_309_1[0x2];
static unsigned char s_seg_309_2[0x1c];
static unsigned char k_gt_tune_title_clutch[0x4];
static unsigned char s_seg_310_1[0x15];
static unsigned char k_gt_tune_title_drive_shaft;
static unsigned char s_seg_311_1[0x2];
static unsigned char s_seg_311_2[0x1c];
static unsigned char k_gt_tune_title_muffler[0x4];
static unsigned char s_seg_312_1[0x1d];
static unsigned char k_gt_tune_title_intercooler;
static unsigned char s_seg_313_1[0x2];
static unsigned char s_seg_313_2[0x1d];
static unsigned char k_gtmain_mc_delete_setting_title;
static unsigned char s_seg_314_1[0x2];
static unsigned char s_seg_314_2[0x14];
static unsigned char k_gtmain_mc_save_setting_title[0x4];
static unsigned char s_seg_315_1[0x14];
static unsigned char k_gtmain_mc_load_setting_title[0x4];
static unsigned char s_seg_316_1[0x29];
static unsigned char k_gt_tune_desc_default_parts;
static unsigned char s_seg_317_1[0x2];
static unsigned char s_seg_317_2[0x4];
static unsigned char s_seg_317_3[0x11d];
static unsigned char g_gtmain_us_str_change_parts_help;
static unsigned char s_seg_318_1[0x2];
static unsigned char s_seg_318_2[0x1c];
static unsigned char g_gtmain_us_str_tune_setup_help[0x4];
static unsigned char s_seg_319_1[0x111];
static unsigned char k_gt_tune_cur_tires;
static unsigned char s_seg_320_1[0x2];
static unsigned char s_seg_320_2[0x4];
static unsigned char s_seg_320_3[0xd];
static unsigned char k_gt_tune_cur_brake_type;
static unsigned char s_seg_321_1[0x2];
static unsigned char s_seg_321_2[0x10];
static unsigned char k_gt_tune_cur_brake_controller[0x13];
static unsigned char k_gt_tune_cur_suspension_type;
static unsigned char s_seg_323_1[0x4];
static unsigned char s_seg_323_2[0x14];
static unsigned char k_gt_tune_cur_stabilizers[0x4];
static unsigned char s_seg_324_1[0x18];
static unsigned char k_gt_tune_cur_computer[0x15];
static unsigned char k_gt_tune_cur_turbine_type;
static unsigned char s_seg_326_1[0x2];
static unsigned char s_seg_326_2[0x14];
static unsigned char k_gt_tune_cur_na_tuning[0x4];
static unsigned char s_seg_327_1[0x1d];
static unsigned char k_gt_tune_cur_gear_type;
static unsigned char s_seg_328_1[0x2];
static unsigned char s_seg_328_2[0x15];
static unsigned char k_gt_tune_cur_flywheel;
static unsigned char s_seg_329_1[0x2];
static unsigned char s_seg_329_2[0x17];
static unsigned char k_gt_tune_cur_clutch;
static unsigned char s_seg_330_1[0x13];
static unsigned char k_gt_tune_cur_drive_shaft;
static unsigned char s_seg_331_1[0x4];
static unsigned char s_seg_331_2[0x16];
static unsigned char k_gt_tune_cur_muffler[0x2];
static unsigned char s_seg_332_1[0x22];
static unsigned char k_gt_tune_cur_intercooler[0x2];
static unsigned char s_seg_333_1[0x4];
static unsigned char s_seg_333_2[0x171];
static unsigned char k_gt_tune_desc_semi_racing_tires;
static unsigned char s_seg_334_1[0x2];
static unsigned char s_seg_334_2[0x4];
static unsigned char s_seg_334_3[0x1c];
static unsigned char k_gt_tune_desc_racing_tires[0x4];
static unsigned char s_seg_335_1[0x13];
static unsigned char k_gt_tune_desc_carbon_brake_pads;
static unsigned char s_seg_336_1[0x4];
static unsigned char s_seg_336_2[0x1e];
static unsigned char k_gt_tune_desc_brake_balance[0x2];
static unsigned char s_seg_337_1[0x2c];
static unsigned char k_gt_tune_desc_susp_street_spec[0x4];
static unsigned char s_seg_338_1[0x11];
static unsigned char k_gt_tune_desc_susp_circuit_spec;
static unsigned char s_seg_339_1[0x2];
static unsigned char s_seg_339_2[0x4];
static unsigned char s_seg_339_3[0x10];
static unsigned char k_gt_tune_desc_susp_full_custom[0x24];
static unsigned char k_gt_tune_desc_stabilizer_roll[0x4];
static unsigned char s_seg_341_1[0x19];
static unsigned char k_gt_tune_desc_sports_computer;
static unsigned char s_seg_342_1[0x2];
static unsigned char s_seg_342_2[0x4];
static unsigned char s_seg_342_3[0x16];
static unsigned char k_gt_tune_desc_lightly_modified[0x2];
static unsigned char s_seg_343_1[0x14];
static unsigned char k_gt_tune_desc_turbo_racing[0x4];
static unsigned char s_seg_344_1[0x25];
static unsigned char k_gt_tune_desc_turbo_0_400;
static unsigned char s_seg_345_1[0x2];
static unsigned char s_seg_345_2[0x21];
static unsigned char k_gt_tune_desc_turbo_max_speed;
static unsigned char s_seg_346_1[0x2];
static unsigned char s_seg_346_2[0x4];
static unsigned char s_seg_346_3[0x53];
static unsigned char k_gt_tune_desc_na_light_racing;
static unsigned char s_seg_347_1[0x4];
static unsigned char s_seg_347_2[0x1f];
static unsigned char k_gt_tune_desc_na_heavy_racing;
static unsigned char s_seg_348_1[0x27];
static unsigned char k_gt_tune_desc_gear_close_ratio;
static unsigned char s_seg_349_1[0x21];
static unsigned char k_gt_tune_desc_gear_super_close;
static unsigned char s_seg_350_1[0x2];
static unsigned char s_seg_350_2[0x4];
static unsigned char s_seg_350_3[0x21];
static unsigned char k_gt_tune_desc_gear_full_custom;
static unsigned char s_seg_351_1[0x2];
static unsigned char s_seg_351_2[0x4];
static unsigned char s_seg_351_3[0x19];
static unsigned char k_gt_tune_desc_flywheel_response;
static unsigned char s_seg_352_1[0x2];
static unsigned char s_seg_352_2[0x4];
static unsigned char s_seg_352_3[0x1a];
static unsigned char k_gt_tune_desc_clutch_power[0x2];
static unsigned char s_seg_353_1[0x4];
static unsigned char s_seg_353_2[0xe];
static unsigned char k_gt_tune_desc_clutch_twin_blade[0x2];
static unsigned char s_seg_354_1[0x20];
static unsigned char k_gt_tune_desc_clutch_triple_blade[0x24];
static unsigned char k_gt_tune_desc_carbon_prop_shaft[0x4];
static unsigned char s_seg_356_1[0x1d];
static unsigned char k_gt_tune_desc_muffler_sports;
static unsigned char s_seg_357_1[0x2];
static unsigned char s_seg_357_2[0x17];
static unsigned char k_gt_tune_desc_muffler_competition;
static unsigned char s_seg_358_1[0x1c];
static unsigned char k_gt_tune_desc_muffler_racing[0x4];
static unsigned char s_seg_359_1[0x20];
static unsigned char k_gt_tune_desc_intercooler_high_cap[0x24];
static unsigned char g_gtmain_tune_active_part_id[0x4];
static unsigned char g_gtmain_pit_menu_status[0xc];
static unsigned char g_gtmain_mc_replay_buf_ptr[0x4];
static unsigned char g_gtos_replay_header_ptr[0xc];
static unsigned char g_gtmain_kb_text_buffer[0x4];
static unsigned char s_seg_365_1[0x1c];
static unsigned char g_gtmain_tune_car_spec_ptr[0x4];
static unsigned char g_gtmain_tune_car_parts_ptr[0x4];
static unsigned char g_gtmain_us_owned_parts_ptr[0x4];
static unsigned char g_gtmain_tune_group0_mask;
static unsigned char g_gtmain_tune_group1_mask;
static unsigned char g_gtmain_tune_group2_mask;
static unsigned char g_gtmain_tune_group3_mask;
static unsigned char g_gtmain_tuning_active_flag[0x4];
static unsigned char s_seg_373_1[0xc];
static unsigned char arcade_distance_text[0x4];
static unsigned char s_seg_374_1[0x5f];
static unsigned char g_rpl_title;
static unsigned char s_seg_375_1[0xd];
static unsigned char g_rpl_lbl_3;
static unsigned char s_seg_376_1[0x2];
static unsigned char s_seg_376_2[0x50];
static unsigned char g_rpl_lbl_0[0x16];
static unsigned char g_rpl_lbl_1[0x2];
static unsigned char s_seg_378_1[0x1e];
static unsigned char g_rpl_lbl_2[0x2];
static unsigned char s_seg_379_1[0x16];
static unsigned char g_rpl_desc_0[0x2];
static unsigned char s_seg_380_1[0x12];
static unsigned char g_rpl_desc_1[0x2];
static unsigned char s_seg_381_1[0x4];
static unsigned char s_seg_381_2[0x18];
static unsigned char g_rpl_desc_2[0x1e];
static unsigned char g_rpl_desc_4[0x2];
static unsigned char s_seg_383_1[0x5];
static unsigned char g_rpl_desc_3;
static unsigned char s_seg_384_1[0x2];
static unsigned char s_seg_384_2[0x81];
static unsigned char arcade_theater_title;
static unsigned char s_seg_385_1[0x2];
static unsigned char s_seg_385_2[0x4];
static unsigned char s_seg_385_3[0x11];
static unsigned char arcade_bonus_caption;
static unsigned char s_seg_386_1[0x2];
static unsigned char s_seg_386_2[0x4];
static unsigned char s_seg_386_3[0x95];
static unsigned char arcade_course_text;
static unsigned char s_seg_387_1[0x2];
static unsigned char s_seg_387_2[0x72c];
static unsigned char arcade_machine_cards[0x4];
static unsigned char s_seg_388_1[0xc0];
static unsigned char g_gtmain_phys_dt_fixed[0x4];
static unsigned char frame_rate[0x4];
static unsigned char g_gtmain_course_line_tbl_ptr[0x4];
static unsigned char g_gtmain_race_ctrl_state[0x4];
static unsigned char s_seg_392_1[0xc];
static unsigned char g_gtmain_aero_drag_curve[0x4];
static unsigned char s_seg_393_1[0xc];
static unsigned char g_gtmain_coll_buf_idx[0x4];
static unsigned char s_seg_394_1[0xc];
static unsigned char g_gtmain_coll_contact_edge[0x4];
static unsigned char s_seg_395_1[0x1c];
static unsigned char g_gtmain_coll_contact_face[0x4];
static unsigned char s_seg_396_1[0x1c];
static unsigned char g_gtmain_coll_local_corners[0x4];
static unsigned char s_seg_397_1[0x77c];
static unsigned char g_gtmain_coll_corner_valid[0x4];
static unsigned char s_seg_398_1[0xec];
static unsigned char g_gtmain_coll_toi_frac[0x4];
static unsigned char s_seg_399_1[0x3c];
static unsigned char g_gtmain_cars_by_rank[0x4];
static unsigned char s_seg_400_1[0x4];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x4];
static unsigned char s_seg_403_1[0x4];
static unsigned char g_gpu_pkt_bases[0x4];
static unsigned char s_seg_404_1[0x4];
static unsigned char g_gpu_pkt_buf_idx[0x4];
static unsigned char s_seg_405_1[0xc];
static unsigned char g_gtmain_disp_state[0x4];
static unsigned char s_seg_406_1[0xf4];
static unsigned char g_gtmain_back_buffer_idx[0x4];
static unsigned char g_gtmain_front_buffer_idx[0x4];
static unsigned char g_gtmain_disp_mask_state[0x4];
static unsigned char g_gtmain_video_rate_div[0xc];
static unsigned char g_gtmain_camera_view_basis[0x4];
static unsigned char s_seg_411_1[0xec];
static unsigned char g_gtmain_font_state[0x4];
static unsigned char s_seg_412_1[0x4];
static unsigned char g_gtmain_font_base_tpage[0x4];
static unsigned char g_gtmain_font_color_cmd[0x2];
static unsigned char g_gtmain_font_color_hi_bytes;
static unsigned char g_gtmain_font_gpu_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtmain_font_ot_ptr[0x4];
static unsigned char g_gtmain_font_active_tpage[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtmain_us_font_glyph_spacing[0x2];
static unsigned char g_gtmain_loop_vsync_cb[0x4];
static unsigned char g_gtmain_loop_total_ticks[0x4];
static unsigned char g_gtmain_active_loop_desc[0x4];
static unsigned char g_gtmain_loop_frame_ticks[0x4];
static unsigned char g_gtmain_xa_cur_sector[0x4];
static unsigned char g_gtmain_xa_sector_mask[0x4];
static unsigned char g_gtmain_xa_start_sector[0x4];
static unsigned char g_gtmain_xa_end_sector[0x4];
static unsigned char g_gtmain_xa_cd_mode[0x4];
static unsigned char s_seg_431_1[0x4];
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtmain_cd_last_status[0x4];
static unsigned char s_seg_434_1[0x4];
static unsigned char g_gtmain_car_loader_tex_limit[0x2];
static unsigned char g_gtmain_car_loader_pal_limit[0x2];
static unsigned char g_gtmain_car_loader_tex_slots[0x4];
static unsigned char g_gtmain_car_loader_entry_id[0x4];
static unsigned char g_gtmain_car_loader_file_id[0x4];
static unsigned char g_gtmain_car_loader_offset[0x4];
static unsigned char g_gtmain_car_loader_pal_slots[0x4];
static unsigned char g_ot_pool_state[0x4];
static unsigned char s_seg_442_1[0x1c];
static unsigned char g_gtmain_cd_toc_table[0x4];
static unsigned char s_seg_443_1[0xcc];
static unsigned char g_iso_sector_buf[0x4];
static unsigned char s_seg_444_1[0x7fc];
static unsigned char g_gtmain_iso_path_buf[0x4];
static unsigned char s_seg_445_1[0x78];
static unsigned char g_gtmain_cd_read_rem_bytes[0x4];
static unsigned char g_gtmain_cd_read_lba[0x4];
static unsigned char g_gtmain_cd_read_dst_ptr[0xc];
static unsigned char g_gtmain_mc_event_handles[0x4];
static unsigned char s_seg_449_1[0x1c];
static unsigned char g_gtmain_us_mc_vsync_cb[0x4];
static unsigned char s_seg_450_1[0x4];
static unsigned char g_gtmain_vsync_tick_count[0x4];
static unsigned char g_gtmain_vsync_aux_counter[0x4];
static unsigned char g_gtmain_pad_driver_state[0x4];
static unsigned char s_seg_453_1[0x5c];
static unsigned char g_gtmain_pad_dma_buf[0x4];
static unsigned char s_seg_454_1[0x7c];
static unsigned char g_pad_snapshot_buf[0x4];
static unsigned char s_seg_455_1[0x7c];
static unsigned char g_system_dat_buf[0x4];
static unsigned char s_seg_456_1[0x8];
static unsigned char g_gtmain_sysdat_course_count[0x2];
static unsigned char g_gtmain_sysdat_car_count[0x2];
static unsigned char s_seg_458_1[0x2];
static unsigned char g_gtmain_sysdat_xa_count[0x2];
static unsigned char s_seg_459_1[0x4];
static unsigned char g_gtmain_sysdat_course_keys[0x4];
static unsigned char g_gtmain_sysdat_course_info[0x4];
static unsigned char g_gtmain_sysdat_course_names[0x4];
static unsigned char g_gtmain_sysdat_car_codes[0x4];
static unsigned char g_gtmain_sysdat_car_colors[0x4];
static unsigned char g_gtmain_sysdat_car_names[0x8];
static unsigned char g_gtmain_sysdat_xa_names[0x4];
static unsigned char g_gtmain_sysdat_xa_tracks[0x4];
static unsigned char s_seg_467_1[0x3fc4];
static unsigned char _startTime[0x4];
static unsigned char _waitTime[0xc];
static unsigned char g_gtmain_runtime_lang_cfg[0x4];
static unsigned char s_seg_470_1[0x39];
static unsigned char g_gtmain_eu_language_index;
static unsigned char s_seg_471_1[0x2];
static unsigned char g_gtmain_save_data_buf[0x4];
static unsigned char g_gtmain_player_credits[0x4];
static unsigned char g_gtmain_game_day_counter[0x4];
static unsigned char g_gtmain_garage_header[0xc];
static unsigned char g_gtmain_garage_record_store[0x4];
static unsigned char s_seg_476_1[0x2710];
static unsigned char g_gtmain_owned_parts_table[0x428];
static unsigned char g_gtmain_license_progress[0x18];
static unsigned char g_gtmain_license_record_names[0x2a18];
static unsigned char g_gtmain_course_time_records_primary[0x498];
static unsigned char g_gtmain_course_time_records_secondary[0x150];
static unsigned char speed_test_400m_records[0x230];
static unsigned char speed_test_1000m_records[0x230];
static unsigned char speed_test_max_speed_records[0x230];
static unsigned char g_gtmain_arcade_records_bss[0x140];
static unsigned char g_gtmain_arcade_time_attack_rankings[0x5a0];
static unsigned char g_gtmain_sim_time_attack_rankings[0x23c];
static unsigned char g_gtmain_session_camera_setting[0x4];
static unsigned char g_gtmain_hud_minimap_hide_flag;
static unsigned char g_gtmain_west_camera_preset;
static unsigned char g_gtmain_driving_option_flag[0x2];
static unsigned char s_seg_491_1[0x2];
static unsigned char s_seg_491_2;
static unsigned char g_gtmain_us_speed_unit_flag;
static unsigned char g_gtmain_ghost_visibility_flag[0x2];
static unsigned char g_gtmain_vibration_disable_flag;
static unsigned char g_gtmain_west_bgm_volume;
static unsigned char g_gtmain_west_sfx_volume[0x2];
static unsigned char s_seg_496_1;
static unsigned char g_gtmain_arcade_2p_lap_index;
static unsigned char g_gtmain_arcade_replay_tag[0xa];
static unsigned char g_gtmain_sim_2p_lap_index[0x2];
static unsigned char g_gtmain_sim_replay_tag[0x4];
static unsigned char s_seg_500_1[0x6];
static unsigned char g_gtmain_p1_controller_config[0x2];
static unsigned char s_seg_501_1[0x27];
static unsigned char g_gtmain_p2_controller_config;
static unsigned char s_seg_502_1[0x38];
static unsigned char g_gtmain_save_data_checksum[0x10];
static unsigned char g_gtmain_session_settings;
static unsigned char g_gtmain_active_event_kind;
static unsigned char g_gtmain_active_stage_phase[0x2];
static unsigned char g_gtmain_active_series_or_license_class;
static unsigned char g_gtmain_active_round_or_license_test;
static unsigned char g_gtmain_player_car_entry[0x2];
static unsigned char g_gtmain_player_car_color;
static unsigned char g_gtmain_player_car_option_b3;
static unsigned char g_gtmain_player_car_option_b4;
static unsigned char g_gtmain_player_car_option_b5;
static unsigned char s_seg_513_1[0x4];
static unsigned char s_seg_513_2[0x56];
static unsigned char g_gtmain_p2_car_entry[0x2];
static unsigned char s_seg_514_1[0x64];
static unsigned char g_gtmain_race_bgm_shuffle_bag[0x4];
static unsigned char s_seg_515_1[0x1c];
static unsigned char g_gtmain_replay_primary_buf[0x4];
static unsigned char g_gtmain_replay_primary_lap_times[0x190];
static unsigned char g_gtmain_replay_primary_course_id[0xc];
static unsigned char g_gtmain_replay_primary_car_id[0x4];
static unsigned char s_seg_519_1[0x5d];
static unsigned char g_gtmain_replay_primary_physics_opt;
static unsigned char s_seg_520_1[0x2];
static unsigned char s_seg_520_2[0x60];
static unsigned char g_gtmain_replay_primary_series_class;
static unsigned char g_gtmain_replay_primary_test_subindex;
static unsigned char s_seg_522_1[0x2];
static unsigned char s_seg_522_2[0x4];
static unsigned char s_seg_522_3[0xc4];
static unsigned char g_gtmain_replay_primary_session_cat;
static unsigned char g_gtmain_replay_primary_event_kind;
static unsigned char g_gtmain_replay_primary_stage_subkind[0x2];
static unsigned char s_seg_525_1;
static unsigned char g_gtmain_replay_primary_spec_param;
static unsigned char s_seg_526_1[0x2];
static unsigned char s_seg_526_2[0x4];
static unsigned char g_gtmain_replay_primary_input_stream[0x2018];
static unsigned char g_gtmain_replay_ghost_buf[0x1a0];
static unsigned char g_gtmain_replay_ghost_car_flags[0x4];
static unsigned char g_gtmain_replay_ghost_car_spec[0x4];
static unsigned char s_seg_530_1[0x188];
static unsigned char g_gtmain_replay_ghost_header_tail[0x6];
static unsigned char g_gtmain_replay_ghost_valid_count[0x2];
static unsigned char s_seg_532_1[0x4];
static unsigned char g_gtmain_replay_ghost_input_stream[0x4];
static unsigned char s_seg_533_1[0x2014];
static unsigned char g_gtmain_player_name_entry_buf[0x4];
static unsigned char s_seg_534_1[0x50];
static unsigned char g_gtmain_us_sky_resource_buf[0x7000];
static unsigned char g_gtmain_car_param_db_buf[0xe];
static unsigned char g_gtmain_car_param_db_count_base[0x2];
static unsigned char g_gtmain_car_param_db_section_offsets[0x8];
static unsigned char g_gtmain_car_param_db_payload_base[0x117e8];
static unsigned char g_gtmain_mc_replay_block_map[0x200];
static unsigned char g_gtmain_mc_replay_contents_buf[0x9c600];
static unsigned char g_gtmain_car_staging_buf_0[0x6000];
static unsigned char g_gtmain_car_staging_buf_1[0x6000];
static unsigned char g_gtmain_car_staging_buf_2[0xc000];
static unsigned char g_gtmain_eu_license_desc_table;
static unsigned char g_gtmain_license_desc_text_base;
static unsigned char s_seg_546_1[0x2];
static unsigned char s_seg_546_2[0x4];
static unsigned char s_seg_546_3[0x8];
static unsigned char g_gtmain_license_desc_a_offsets[0x10];
static unsigned char g_gtmain_license_desc_ia_offsets[0xbfe0];
static unsigned char g_gtos_ot_double_buf[0x10];
static unsigned char g_gtmain_hud_total_record_str[0x10];
static unsigned char g_gtmain_hud_fastest_lap_str[0x10];
static unsigned char g_gtmain_course_fog_lut[0x20c0];
static unsigned char g_gtmain_race_ot_buf_0[0x7f10];
static unsigned char g_gtos_gpu_pkt_pool0[0x410];
static unsigned char g_gtmain_race_ot_buf_1[0x8320];
static unsigned char g_gtmain_race_prim_pool_0[0x78d0];
static unsigned char g_gtos_gpu_pkt_pool1[0x10000];
static unsigned char g_gtos_mc_save_area[0x4];
static unsigned char g_gtmain_time_records_table_ptr[0x4];
static unsigned char s_seg_559_1[0x6];
static unsigned char g_gtmain_us_result_lap_color_index[0x2];
static unsigned char s_seg_560_1[0x38];
static unsigned char g_gtmain_prize_credit_color_index[0x3fb8];
static unsigned char g_gtmain_license_result_tim_buf[0xe];
static unsigned char g_gtmain_prize_tim_frame_count[0x2];
static unsigned char s_seg_563_1[0x4720];
static unsigned char g_gtmain_race_prim_pool_1[0x168d0];
static unsigned char g_gtos_mc_op_ctx[0x8];
static unsigned char g_gtmain_mc_file_category;
static unsigned char g_gtmain_mc_load_mode_flag;
static unsigned char s_seg_567_1[0x2];
static unsigned char s_seg_567_2[0x4];
static unsigned char s_seg_567_3[0x42];
static unsigned char s_g_gtmain_mc_replay_size_field_work[0x2];
static unsigned char s_seg_568_1[0x4];
static unsigned char g_gtmain_mc_replay_submode;
static unsigned char g_gtmain_mc_replay_session_cat;
static unsigned char s_seg_570_1;
static unsigned char g_gtmain_mc_replay_course_id;
static unsigned char s_seg_571_1[0x4];
static unsigned char gt_g_gtmain_mc_replay_total_time[0x4];
static unsigned char g_gtmain_mc_replay_event_kind;
static unsigned char g_gtmain_mc_choice_allow_cancel;
static unsigned char s_seg_574_1[0x2];
static unsigned char s_seg_574_2[0x444];
static unsigned char g_gtmain_mc_screen_draw_cb[0x4];
static unsigned char s_seg_575_1[0xb50];
static unsigned char g_gtmain_quick_menu_state[0x2];
static unsigned char g_gtmain_quick_menu_car_yaw[0x2];
static unsigned char g_gtmain_license_award_status[0x2];
static unsigned char s_seg_578_1;
static unsigned char g_gtmain_license_current_test_idx;
static unsigned char s_seg_579_1[0x3];
static unsigned char g_gtmain_license_next_test_idx;
static unsigned char g_gtmain_license_unlocked_count;
static unsigned char g_gtmain_quick_menu_show_car_flag;
static unsigned char g_gtmain_quick_menu_next_session_flag;
static unsigned char g_gtmain_quick_menu_kind;
static unsigned char g_gtmain_records_selected_course[0x1c];
static unsigned char g_gtmain_title_anim_blink_parity[0x2];
static unsigned char g_gtmain_title_anim_countdown[0x2];
static unsigned char s_seg_587_1[0xc4];
static unsigned char g_gtmain_license_records_group_ptr[0x4];
static unsigned char s_seg_588_1[0xf08];
static unsigned char g_gtmain_kanji_glyph_cache[0x830];
static unsigned char g_gtmain_shared_kanji_cache_end[0x6f04];
static unsigned char __CTOR_LIST__[0x4];
static unsigned char s_seg_591_1[0x4];
static unsigned char g_crt_ctor_list_tail_slot[0x4];
static unsigned char __DTOR_LIST__[0x4];
static unsigned char StMode[0x4];

asm(
    "\t.globl\t_que\n"
    "\t.globl\t_spu_RQ\n"
    "\t.globl\tg_gtmain_champ_session_flag\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\n"
    "\t.globl\treplay_mode\n"
    "\t.globl\tg_gtmain_eu_replay_flag\ng_gtmain_eu_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_us_replay_flag\ng_gtmain_us_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\n"
    "\t.globl\tstart_countdown_frames\n"
    "\t.globl\tg_gtmain_us_countdown_frames\ng_gtmain_us_countdown_frames = start_countdown_frames\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\n"
    "\t.globl\tframe_rate_mode\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\n"
    "\t.globl\tg_gtmain_split_screen_flag\n"
    "\t.globl\tg_gtmain_p1_controller_port\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\n"
    "\t.globl\tg_gtmain_race_lap_limit\n"
    "\t.globl\tg_gtmain_champ_overall_place\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_us_ot_cur_prio2_hud\ng_gtmain_us_ot_cur_prio2_hud = g_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\n"
    "\t.globl\tg_gtmain_pit_menu_variant\n"
    "\t.globl\tnext_exe\n"
    "\t.globl\tg_gtmain_eu_cfg_car_count\n"
    "\t.globl\tg_gtmain_configured_car_count\ng_gtmain_configured_car_count = g_gtmain_eu_cfg_car_count\n"
    "\t.globl\tcurrent_course\n"
    "\t.globl\tg_gtmain_course_ranking_idx\n"
    "\t.globl\tg_gtmain_default_grid_size\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\n"
    "\t.globl\tg_gtmain_us_race_bgm_track\ng_gtmain_us_race_bgm_track = g_gtmain_race_bgm_track_id\n"
    "\t.globl\tg_gtmain_session_exit_code\n"
    "\t.globl\tg_gtmain_active_xa_track_id\n"
    "\t.globl\tg_gtmain_prestart_gear_select\n"
    "\t.globl\tg_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_us_player_car_id\ng_gtmain_us_player_car_id = g_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_p2_car_id\n"
    "\t.globl\tg_gtmain_mirror_render_enable\n"
    "\t.globl\tg_gtmain_p2_controller_port\n"
    "\t.globl\tg_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_us_race_finished_flag\ng_gtmain_us_race_finished_flag = g_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\n"
    "\t.globl\tg_gtmain_player_finish_rank\n"
    "\t.globl\tg_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_us_finish_phase\ng_gtmain_us_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_us_pause_active\ng_gtmain_us_pause_active = g_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_xa_music_playing\n"
    "\t.globl\tg_gtmain_finish_phase_timer\n"
    "\t.globl\tdemo_replay\n"
    "\t.globl\tstart_countdown_seconds\n"
    "\t.globl\tg_gtmain_us_countdown_secs\ng_gtmain_us_countdown_secs = start_countdown_seconds\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\n"
    "\t.globl\tcamera_event\n"
    "\t.globl\tg_gtmain_p1_camera_state\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\n"
    "\t.globl\tg_gtmain_p2_camera_state\n"
    "\t.globl\tg_gtmain_active_camera_ptr\n"
    "\t.globl\tg_gtmain_race_rng_seed\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\n"
    "\t.globl\tg_gtmain_grid_order_map\n"
    "\t.globl\tg_gtmain_total_entrant_slots\n"
    "\t.globl\tg_gtmain_race_entries\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\n"
    "\t.globl\tg_gtmain_car_image_entries\n"
    "\t.globl\tg_gtmain_entry1_car_id\n"
    "\t.globl\tg_gtmain_entry1_car_color\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\n"
    "\t.globl\tg_gtmain_champ_points\n"
    "\t.globl\tg_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_us_car_slots\ng_gtmain_us_car_slots = g_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_slot_66\n"
    "\t.globl\tg_gtmain_car0_finish_time\n"
    "\t.globl\tg_gtmain_car0_finish_place\n"
    "\t.globl\tg_gtmain_car0_phys_state\n"
    "\t.globl\tg_gtmain_car0_lap_count\n"
    "\t.globl\tg_gtmain_car0_odometer\n"
    "\t.globl\tg_gtmain_car0_pose\n"
    "\t.globl\tg_gtmain_car0_model_id\n"
    "\t.globl\tg_gtmain_car0_model_ptr\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\n"
    "\t.globl\tg_gtmain_player_car_records\n"
    "\t.globl\tg_gtmain_car0_wear_factor\n"
    "\t.globl\tg_gtmain_car0_trans_mode\n"
    "\t.globl\tg_gtmain_p2_car_record\n"
    "\t.globl\tg_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_us_car_specs\ng_gtmain_us_car_specs = g_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_car1_spec\n"
    "\t.globl\tg_gtmain_event_setup_backup\n"
    "\t.globl\tg_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_eu_active_car_count\ng_gtmain_eu_active_car_count = g_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\n"
    "\t.globl\tg_gtmain_course_data_ptr\n"
    "\t.globl\tg_gtmain_arcade_target_time\n"
    "\t.globl\tg_gtmain_p1_pad_state\n"
    "\t.globl\tg_gtmain_p1_pad_held\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\n"
    "\t.globl\tg_gtmain_aux_pad_state\n"
    "\t.globl\tg_gtmain_p2_pad_state\n"
    "\t.globl\tg_gtmain_license_title_buf\n"
    "\t.globl\tg_gtmain_loc_string_block\n"
    "\t.globl\tg_gtmain_locale_text_bank_off_on\ng_gtmain_locale_text_bank_off_on = g_gtmain_loc_string_block\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\n"
    "\t.globl\tg_gtmain_us_mc_opt_slot_1\n"
    "\t.globl\tg_gtmain_us_mc_opt_slot_2\n"
    "\t.globl\tg_gtmain_us_mc_opt_change_slot\n"
    "\t.globl\tg_gtmain_us_mc_opt_exit\n"
    "\t.globl\tg_gtmain_us_mc_opt_yes\n"
    "\t.globl\tg_gtmain_us_mc_opt_no\n"
    "\t.globl\tg_gtmain_us_mc_prompt_slot_1\n"
    "\t.globl\tg_gtmain_us_mc_prompt_slot_2\n"
    "\t.globl\tg_gtmain_us_mc_str_choose_other_slot\n"
    "\t.globl\tg_gtmain_us_mc_str_format\n"
    "\t.globl\tg_gtmain_us_mc_str_save_again\n"
    "\t.globl\tg_gtmain_us_mc_str_cancel\n"
    "\t.globl\tg_gtmain_us_mc_str_load\n"
    "\t.globl\tg_gtmain_us_mc_str_load_again\n"
    "\t.globl\tg_gtmain_us_mc_str_complete\n"
    "\t.globl\tg_gtmain_us_mc_str_try_again\n"
    "\t.globl\tg_gtmain_us_mc_str_overwrite\n"
    "\t.globl\tk_osk_end_key_str\n"
    "\t.globl\tarcade_race_type_text\n"
    "\t.globl\tg_gtmain_str_results_title\n"
    "\t.globl\tg_gtmain_str_enter_your_name\n"
    "\t.globl\tg_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_str_total_time_2\ng_gtmain_str_total_time_2 = g_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_us_str_lap_caption\n"
    "\t.globl\tg_gtmain_us_str_new_record_caption\n"
    "\t.globl\tg_gtmain_str_menu_start\n"
    "\t.globl\tg_gtmain_str_menu_records\n"
    "\t.globl\tg_rpl_lbl_4\n"
    "\t.globl\tg_gtmain_str_no_entry\n"
    "\t.globl\tg_gtmain_str_press_any_button\n"
    "\t.globl\tg_gtmain_str_congratulations\n"
    "\t.globl\tg_gtmain_str_total_credits\n"
    "\t.globl\tg_gtmain_str_pole_position\n"
    "\t.globl\tg_gtmain_us_str_challenge_400m\n"
    "\t.globl\tg_gtmain_us_str_challenge_1000m\n"
    "\t.globl\tg_gtmain_str_challenge_max_speed_or_eu_rpm\n"
    "\t.globl\tg_gtmain_fmt_speed_kmh\n"
    "\t.globl\tg_gtmain_str_tune_transmission\n"
    "\t.globl\tg_gtmain_str_tune_at\n"
    "\t.globl\tg_gtmain_str_tune_mt\n"
    "\t.globl\tg_gtmain_str_start_qualify_prompt\n"
    "\t.globl\tg_gtmain_str_pit_choice_yes\n"
    "\t.globl\tg_gtmain_str_pit_choice_no\n"
    "\t.globl\tg_gtmain_str_skip_qualify_prompt\n"
    "\t.globl\tg_gtmain_unit_power_ps\n"
    "\t.globl\tg_gtmain_unit_rpm_upper\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\n"
    "\t.globl\tk_gt_tune_group_suspension\n"
    "\t.globl\tk_gt_tune_group_engine\n"
    "\t.globl\tk_gt_tune_group_drivetrain\n"
    "\t.globl\tk_gt_tune_group_aspiration\n"
    "\t.globl\tg_gtmain_str_setup_front\n"
    "\t.globl\tg_gtmain_str_setup_rear\n"
    "\t.globl\tk_gt_tune_lbl_tires\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\n"
    "\t.globl\tk_gt_tune_lbl_computer\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\n"
    "\t.globl\tk_gt_tune_lbl_clutch\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\n"
    "\t.globl\tg_gtmain_str_ordinal_1st_base\n"
    "\t.globl\tg_gear_label_1\n"
    "\t.globl\tg_gear_label_2\n"
    "\t.globl\tg_gear_label_3\n"
    "\t.globl\tg_gear_label_4\n"
    "\t.globl\tg_gear_label_5\n"
    "\t.globl\tg_gear_label_6\n"
    "\t.globl\tg_gtmain_str_setup_boost\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\n"
    "\t.globl\tk_gt_tune_lbl_normal\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\n"
    "\t.globl\tk_gt_tune_lbl_racing\n"
    "\t.globl\tk_gt_tune_lbl_sports\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\n"
    "\t.globl\tk_gt_tune_lbl_soft\n"
    "\t.globl\tk_gt_tune_lbl_medium\n"
    "\t.globl\tk_gt_tune_lbl_hard\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\n"
    "\t.globl\tk_gt_tune_lbl_spec1\n"
    "\t.globl\tk_gt_tune_lbl_spec2\n"
    "\t.globl\tk_gt_tune_lbl_spec3\n"
    "\t.globl\tk_gt_tune_lbl_spec4\n"
    "\t.globl\tk_gt_tune_lbl_stage1\n"
    "\t.globl\tk_gt_tune_lbl_stage2\n"
    "\t.globl\tk_gt_tune_lbl_stage3\n"
    "\t.globl\tk_gt_tune_lbl_close\n"
    "\t.globl\tk_gt_tune_lbl_super_close\n"
    "\t.globl\tk_gt_tune_lbl_single\n"
    "\t.globl\tk_gt_tune_lbl_twin\n"
    "\t.globl\tk_gt_tune_lbl_triple\n"
    "\t.globl\tk_gt_tune_lbl_carbon\n"
    "\t.globl\tk_gtmain_mc_save_game_label\n"
    "\t.globl\tk_gtmain_mc_load_game_label\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\n"
    "\t.globl\tk_gtmain_replay_list_str_ok\n"
    "\t.globl\tk_gtmain_replay_str_time_attack\n"
    "\t.globl\tk_gtmain_replay_str_0_400m\n"
    "\t.globl\tk_gtmain_replay_str_0_1000m\n"
    "\t.globl\tk_gtmain_replay_str_max_speed\n"
    "\t.globl\tg_gtmain_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_test_course\nk_gtmain_replay_str_test_course = g_gtmain_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_license\n"
    "\t.globl\tk_gtmain_replay_fmt_license_b\n"
    "\t.globl\tk_gtmain_replay_fmt_license_a\n"
    "\t.globl\tk_gtmain_replay_fmt_license_ia\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_mc_act_8\n"
    "\t.globl\tg_mc_act_1\n"
    "\t.globl\tg_mc_act_2\n"
    "\t.globl\tg_mc_act_4\n"
    "\t.globl\tg_mc_act_3\n"
    "\t.globl\tg_mc_act_5\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\n"
    "\t.globl\tk_gtos_replay_delete_prompt\n"
    "\t.globl\tg_gtmain_str_mc_need_sector_fmt\n"
    "\t.globl\tg_gtmain_str_mc_sector_free_fmt\n"
    "\t.globl\tk_gtmain_replay_str_sector_unit\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\n"
    "\t.globl\tg_gtmain_str_cup_spot_race\n"
    "\t.globl\tg_gtmain_str_cup_sunday\n"
    "\t.globl\tg_gtmain_str_cup_clubman\n"
    "\t.globl\tg_gtmain_str_cup_gt\n"
    "\t.globl\tg_gtmain_str_cup_gt_i\n"
    "\t.globl\tg_gtmain_str_cup_normal_car\n"
    "\t.globl\tg_gtmain_str_cup_tuned_car\n"
    "\t.globl\tg_gtmain_str_cup_light_weight\n"
    "\t.globl\tg_gtmain_str_cup_ff\n"
    "\t.globl\tg_gtmain_str_cup_fr\n"
    "\t.globl\tg_gtmain_str_cup_4wd\n"
    "\t.globl\tg_gtmain_str_cup_mega\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_us\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_uk\n"
    "\t.globl\tg_gtmain_str_cup_us_vs_uk\n"
    "\t.globl\tg_gtmain_str_cup_g_valley_300\n"
    "\t.globl\tg_gtmain_str_cup_all_night_1\n"
    "\t.globl\tg_gtmain_str_cup_all_night_2\n"
    "\t.globl\tg_gtmain_str_menu_ghost\n"
    "\t.globl\tg_gtmain_eu_hud_locale_text_bank\n"
    "\t.globl\tk_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_us_str_license_at\ng_gtmain_us_str_license_at = k_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_str_pause_continue\n"
    "\t.globl\tg_gtmain_str_hud_fastest_lap\n"
    "\t.globl\tg_gtmain_str_pause_exit\n"
    "\t.globl\tg_gtmain_str_pause_ghost\n"
    "\t.globl\tg_gtmain_us_str_goal_time\n"
    "\t.globl\tk_gtmain_hud_lap_label\n"
    "\t.globl\tg_gtmain_str_hud_lap_time\n"
    "\t.globl\tg_gtmain_str_license_prefix\n"
    "\t.globl\tg_gtmain_us_str_license_test\n"
    "\t.globl\tg_gtmain_jp_license_exam_label\ng_gtmain_jp_license_exam_label = g_gtmain_us_str_license_test\n"
    "\t.globl\tg_gtmain_eu_str_loading\n"
    "\t.globl\tk_gtmain_hud_mt_label\n"
    "\t.globl\tg_gtmain_hud_pause_str_pad\ng_gtmain_hud_pause_str_pad = s_slot_269\n"
    "\t.globl\tg_gtmain_str_pause_pit_in\n"
    "\t.globl\tg_gtmain_replay_label\n"
    "\t.globl\tg_gtmain_str_pause_skip_qualify\n"
    "\t.globl\tg_gtmain_str_pause_start_finals\n"
    "\t.globl\tg_gtmain_str_pause_start_qualify\n"
    "\t.globl\tsession_text\n"
    "\t.globl\tg_gtmain_str_hud_total_record\n"
    "\t.globl\ttotal_time_label\n"
    "\t.globl\tg_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_us_speed_test_max_speed\ng_gtmain_us_speed_test_max_speed = g_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\n"
    "\t.globl\tg_gtmain_best_total_record_ms\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\n"
    "\t.globl\tg_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_us_speed_test_goal_time\ng_gtmain_us_speed_test_goal_time = g_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\n"
    "\t.globl\tg_gtmain_new_total_record_flag\n"
    "\t.globl\ttotal_time_ms\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_us_menu_command_input_ptr\ng_gtmain_us_menu_command_input_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\n"
    "\t.globl\tg_gtmain_pit_dialog_width\n"
    "\t.globl\tg_gtmain_pit_dialog_height\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\n"
    "\t.globl\tg_gtmain_pitmenu_locale_text_bank\n"
    "\t.globl\tg_gtmain_str_tune_file_title\n"
    "\t.globl\tg_gtmain_str_tune_setup_title\n"
    "\t.globl\tg_gtmain_str_tune_change_parts_title\n"
    "\t.globl\tk_gt_tune_title_stabilizer\n"
    "\t.globl\tk_gt_tune_title_brake_balance\n"
    "\t.globl\tk_gt_tune_title_tires\n"
    "\t.globl\tk_gt_tune_title_brake_type\n"
    "\t.globl\tk_gt_tune_title_suspension_type\n"
    "\t.globl\tk_gt_tune_title_computer\n"
    "\t.globl\tk_gt_tune_title_turbine_type\n"
    "\t.globl\tk_gt_tune_title_na_tuning\n"
    "\t.globl\tk_gt_tune_title_gear_type\n"
    "\t.globl\tk_gt_tune_title_flywheel\n"
    "\t.globl\tk_gt_tune_title_clutch\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\n"
    "\t.globl\tk_gt_tune_title_muffler\n"
    "\t.globl\tk_gt_tune_title_intercooler\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\n"
    "\t.globl\tk_gt_tune_desc_default_parts\n"
    "\t.globl\tg_gtmain_us_str_change_parts_help\n"
    "\t.globl\tg_gtmain_us_str_tune_setup_help\n"
    "\t.globl\tk_gt_tune_cur_tires\n"
    "\t.globl\tk_gt_tune_cur_brake_type\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\n"
    "\t.globl\tk_gt_tune_cur_computer\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\n"
    "\t.globl\tk_gt_tune_cur_gear_type\n"
    "\t.globl\tk_gt_tune_cur_flywheel\n"
    "\t.globl\tk_gt_tune_cur_clutch\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\n"
    "\t.globl\tk_gt_tune_cur_muffler\n"
    "\t.globl\tk_gt_tune_cur_intercooler\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\n"
    "\t.globl\tg_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_tune_active_slot_index\ng_gtmain_tune_active_slot_index = g_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_pit_menu_status\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = g_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_tune_car_setup_ptr\ng_gtmain_tune_car_setup_ptr = g_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_tune_car_parts_ptr\n"
    "\t.globl\tg_gtmain_us_current_car_ptr\ng_gtmain_us_current_car_ptr = g_gtmain_tune_car_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\ng_gtmain_tune_car_record_ptr = g_gtmain_tune_car_parts_ptr\n"
    "\t.globl\tg_gtmain_us_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_us_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtmain_us_default_parts_buf\ng_gtmain_us_default_parts_buf = g_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtmain_tune_group1_mask\n"
    "\t.globl\tg_gtmain_tune_group2_mask\n"
    "\t.globl\tg_gtmain_tune_group3_mask\n"
    "\t.globl\tg_gtmain_tuning_active_flag\n"
    "\t.globl\tarcade_distance_text\n"
    "\t.globl\tg_rpl_title\n"
    "\t.globl\tg_rpl_lbl_3\n"
    "\t.globl\tg_rpl_lbl_0\n"
    "\t.globl\tg_rpl_lbl_1\n"
    "\t.globl\tg_rpl_lbl_2\n"
    "\t.globl\tg_rpl_desc_0\n"
    "\t.globl\tg_rpl_desc_1\n"
    "\t.globl\tg_rpl_desc_2\n"
    "\t.globl\tg_rpl_desc_4\n"
    "\t.globl\tg_rpl_desc_3\n"
    "\t.globl\tarcade_theater_title\n"
    "\t.globl\tarcade_bonus_caption\n"
    "\t.globl\tarcade_course_text\n"
    "\t.globl\tarcade_machine_cards\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\n"
    "\t.globl\tframe_rate\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\n"
    "\t.globl\tg_gtmain_race_ctrl_state\n"
    "\t.globl\tg_gtmain_aero_drag_curve\n"
    "\t.globl\tg_gtmain_coll_buf_idx\n"
    "\t.globl\tg_gtmain_coll_contact_edge\n"
    "\t.globl\tg_gtmain_coll_contact_face\n"
    "\t.globl\tg_gtmain_coll_local_corners\n"
    "\t.globl\tg_gtmain_coll_corner_valid\n"
    "\t.globl\tg_gtmain_coll_toi_frac\n"
    "\t.globl\tg_gtmain_cars_by_rank\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_gtmain_disp_state\n"
    "\t.globl\tg_gtmain_back_buffer_idx\n"
    "\t.globl\tg_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = g_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\n"
    "\t.globl\tg_gtmain_video_rate_div\n"
    "\t.globl\tg_gtmain_camera_view_basis\n"
    "\t.globl\tg_gtmain_font_state\n"
    "\t.globl\tg_gtmain_font_base_tpage\n"
    "\t.globl\tg_gtmain_font_color_cmd\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\n"
    "\t.globl\tg_gtmain_font_gpu_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtmain_font_ot_ptr\n"
    "\t.globl\tg_gtmain_font_active_tpage\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtmain_us_font_glyph_spacing\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\n"
    "\t.globl\tg_gtmain_loop_total_ticks\n"
    "\t.globl\tg_gtmain_active_loop_desc\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\n"
    "\t.globl\tg_gtmain_xa_cur_sector\n"
    "\t.globl\tg_gtmain_xa_sector_mask\n"
    "\t.globl\tg_gtmain_xa_start_sector\n"
    "\t.globl\tg_gtmain_xa_end_sector\n"
    "\t.globl\tg_gtmain_xa_cd_mode\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtmain_cd_last_status\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\n"
    "\t.globl\tg_gtmain_car_loader_file_id\n"
    "\t.globl\tg_gtmain_car_loader_offset\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_gtmain_cd_toc_table\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtmain_iso_path_buf\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\n"
    "\t.globl\tg_gtmain_cd_read_lba\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\n"
    "\t.globl\tg_gtmain_mc_event_handles\n"
    "\t.globl\tg_gtmain_us_mc_vsync_cb\n"
    "\t.globl\tg_gtmain_mc_done_callback\ng_gtmain_mc_done_callback = g_gtmain_us_mc_vsync_cb\n"
    "\t.globl\tg_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_us_vsync_tick_count\ng_gtmain_us_vsync_tick_count = g_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\n"
    "\t.globl\tg_gtmain_pad_driver_state\n"
    "\t.globl\tg_gtmain_pad_dma_buf\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\tg_system_dat_buf\n"
    "\t.globl\tg_gtmain_sysdat_course_count\n"
    "\t.globl\tg_gtmain_sysdat_car_count\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\n"
    "\t.globl\tg_gtmain_sysdat_course_info\n"
    "\t.globl\tg_gtmain_sysdat_course_names\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\n"
    "\t.globl\tg_gtmain_sysdat_car_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\n"
    "\t.globl\t_startTime\n"
    "\t.globl\t_waitTime\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\n"
    "\t.globl\tg_gtmain_eu_language_index\n"
    "\t.globl\tg_gtmain_us_language_index\ng_gtmain_us_language_index = g_gtmain_eu_language_index\n"
    "\t.globl\tg_gtmain_save_data_buf\n"
    "\t.globl\tg_gtmain_player_credits\n"
    "\t.globl\tg_gtmain_game_day_counter\n"
    "\t.globl\tg_gtmain_garage_header\n"
    "\t.globl\tg_gtmain_garage_record_store\n"
    "\t.globl\tg_gtmain_owned_parts_table\n"
    "\t.globl\tg_gtmain_license_progress\n"
    "\t.globl\tg_gtmain_license_record_names\n"
    "\t.globl\tg_gtmain_course_time_records_primary\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\n"
    "\t.globl\tspeed_test_400m_records\n"
    "\t.globl\tspeed_test_1000m_records\n"
    "\t.globl\tspeed_test_max_speed_records\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\n"
    "\t.globl\tg_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_us_session_options_block\ng_gtmain_us_session_options_block = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\n"
    "\t.globl\tg_gtmain_west_camera_preset\n"
    "\t.globl\tg_gtmain_default_camera_preset\ng_gtmain_default_camera_preset = g_gtmain_west_camera_preset\n"
    "\t.globl\tg_gtmain_driving_option_flag\n"
    "\t.globl\tg_gtmain_us_speed_unit_flag\n"
    "\t.globl\tg_gtmain_ghost_visibility_flag\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\n"
    "\t.globl\tg_gtmain_west_bgm_volume\n"
    "\t.globl\tg_gtmain_bgm_music_setting\ng_gtmain_bgm_music_setting = g_gtmain_west_bgm_volume\n"
    "\t.globl\tg_gtmain_west_sfx_volume\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\ng_gtmain_sfx_volume_setting = g_gtmain_west_sfx_volume\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\n"
    "\t.globl\tg_gtmain_sim_replay_tag\n"
    "\t.globl\tg_gtmain_p1_controller_config\n"
    "\t.globl\tg_gtmain_p2_controller_config\n"
    "\t.globl\tg_gtmain_save_data_checksum\n"
    "\t.globl\tg_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_eu_session_settings\ng_gtmain_eu_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_us_session_settings\ng_gtmain_us_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_eu_active_event_kind\ng_gtmain_eu_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_us_active_event_kind\ng_gtmain_us_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_us_active_stage_phase\ng_gtmain_us_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\n"
    "\t.globl\tg_gtmain_player_car_entry\n"
    "\t.globl\tg_gtmain_player_car_color\n"
    "\t.globl\tg_gtmain_player_car_option_b3\n"
    "\t.globl\tg_gtmain_player_car_option_b4\n"
    "\t.globl\tg_gtmain_player_car_option_b5\n"
    "\t.globl\tg_gtmain_p2_car_entry\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\n"
    "\t.globl\tg_gtmain_replay_primary_buf\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\n"
    "\t.globl\tg_gtmain_us_sky_resource_buf\n"
    "\t.globl\tg_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtos_us_shared_scratch_buf\ng_gtos_us_shared_scratch_buf = g_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\n"
    "\t.globl\tg_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_b_offsets\ng_gtmain_license_desc_b_offsets = g_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_text_base\n"
    "\t.globl\tg_gtmain_license_desc_a_offsets\n"
    "\t.globl\tg_gtmain_license_desc_ia_offsets\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\n"
    "\t.globl\tg_gtmain_course_fog_lut\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtmain_us_load_scratch_buf\ng_gtmain_us_load_scratch_buf = g_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_us_menu_work_area\ng_gtmain_us_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\n"
    "\t.globl\tg_gtmain_us_result_lap_color_index\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_us_mc_screen_state\ng_gtmain_us_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_us_mc_screen_draw_cb\ng_gtmain_us_mc_screen_draw_cb = g_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_quick_menu_state\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\n"
    "\t.globl\tg_gtmain_license_award_status\n"
    "\t.globl\tg_gtmain_license_current_test_idx\n"
    "\t.globl\tg_gtmain_license_next_test_idx\n"
    "\t.globl\tg_gtmain_license_unlocked_count\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\n"
    "\t.globl\tg_gtmain_quick_menu_kind\n"
    "\t.globl\tg_gtmain_records_selected_course\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\n"
    "\t.globl\tg_gtmain_title_anim_countdown\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = g_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\tg_crt_ctor_list_tail_slot\n"
    "\t.globl\t__DTOR_LIST__\n"
    "\t.globl\tStMode\n"
);
#elif GT_LOCALE_EU
static unsigned char s_gtmain_bss_hi_eu_origin[0x4];
static unsigned char _que[0x4];
static unsigned char s_seg_0_1[0x17c];
static unsigned char _spu_RQ[0x4];
static unsigned char s_seg_1_1[0x1c];
static unsigned char g_gtmain_champ_session_flag[0x4];
static unsigned char s_seg_2_1[0xc];
static unsigned char g_gtmain_ot_node_prio1_overlay[0x4];
static unsigned char s_seg_3_1[0x14];
static unsigned char g_gtmain_ot_cur_prio1_overlay[0x4];
static unsigned char replay_mode[0x4];
static unsigned char g_gtmain_pit_menu_stage_flag[0x2];
static unsigned char start_countdown_frames[0x2];
static unsigned char g_gtmain_xa_play_loop_flag[0x4];
static unsigned char frame_rate_mode[0x4];
static unsigned char g_gtmain_arcade_class_idx[0x4];
static unsigned char g_gtmain_ot_node_prio5_world[0x4];
static unsigned char s_seg_11_1[0x14];
static unsigned char g_gtmain_ot_cur_prio5_world[0x4];
static unsigned char g_gtmain_split_screen_flag[0x8];
static unsigned char g_gtmain_p1_controller_port[0x4];
static unsigned char g_gtmain_saved_odometer_dist[0x4];
static unsigned char g_gtmain_race_lap_limit[0x2];
static unsigned char g_gtmain_champ_overall_place[0x2];
static unsigned char g_gtmain_ot_node_prio2_hud[0x4];
static unsigned char s_seg_18_1[0x14];
static unsigned char g_gtmain_ot_cur_prio2_hud[0x4];
static unsigned char s_seg_19_1[0x4];
static unsigned char g_gtmain_ot_node_prio4_mirror[0x4];
static unsigned char s_seg_20_1[0x14];
static unsigned char g_gtmain_ot_cur_prio4_mirror[0x4];
static unsigned char g_gtmain_pit_menu_variant[0x4];
static unsigned char next_exe[0x4];
static unsigned char g_gtmain_eu_cfg_car_count[0x28];
static unsigned char current_course;
static unsigned char g_gtmain_course_ranking_idx;
static unsigned char g_gtmain_default_grid_size;
static unsigned char g_gtmain_eu_race_bgm_track;
static unsigned char g_gtmain_session_exit_code;
static unsigned char g_gtmain_active_xa_track_id;
static unsigned char g_gtmain_prestart_gear_select[0x2];
static unsigned char g_gtmain_player_car_ids[0x2];
static unsigned char g_gtmain_p2_car_id[0x2];
static unsigned char g_gtmain_mirror_render_enable;
static unsigned char g_gtmain_p2_controller_port;
static unsigned char g_gtmain_race_finished_flag[0x2];
static unsigned char s_seg_36_1[0x4];
static unsigned char g_gtmain_player_car_slot_meta[0x2];
static unsigned char g_gtmain_player_finish_rank[0x2];
static unsigned char s_seg_38_1[0x2];
static unsigned char g_gtmain_finish_phase[0x2];
static unsigned char g_gtmain_pause_active;
static unsigned char g_gtmain_xa_music_playing;
static unsigned char g_gtmain_finish_phase_timer[0x2];
static unsigned char demo_replay[0x2];
static unsigned char start_countdown_seconds[0x2];
static unsigned char g_gtmain_ot_node_prio6_bg[0x4];
static unsigned char s_seg_45_1[0x14];
static unsigned char g_gtmain_ot_cur_prio6_bg[0x4];
static unsigned char s_seg_46_1[0x4];
static unsigned char camera_event[0x4];
static unsigned char s_seg_47_1[0xc];
static unsigned char g_gtmain_p1_camera_state[0x4];
static unsigned char s_seg_48_1[0xf4];
static unsigned char g_gtmain_p1_camera_hud_hide[0x4];
static unsigned char s_seg_49_1[0x18];
static unsigned char g_gtmain_p2_camera_state[0x114];
static unsigned char g_gtmain_active_camera_ptr[0x4];
static unsigned char s_seg_51_1[0x4];
static unsigned char g_gtmain_race_rng_seed[0x4];
static unsigned char s_seg_52_1[0xa];
static unsigned char g_gtmain_ai_car_packed_base[0x2];
static unsigned char g_gtmain_ai_car_packed_ids[0x4];
static unsigned char s_seg_54_1[0xc];
static unsigned char g_gtmain_grid_order_map[0x4];
static unsigned char s_seg_55_1[0x2];
static unsigned char g_gtmain_total_entrant_slots[0x2];
static unsigned char s_seg_56_1[0x4];
static unsigned char s_seg_56_2[0x4];
static unsigned char g_gtmain_race_entries[0x2];
static unsigned char s_seg_57_1;
static unsigned char g_gtmain_p1_entry_grid_slot;
static unsigned char g_gtmain_car_image_entries[0x48];
static unsigned char g_gtmain_entry1_car_id[0x2];
static unsigned char g_gtmain_entry1_car_color;
static unsigned char g_gtmain_entry1_grid_slot;
static unsigned char s_seg_62_1[0x4];
static unsigned char g_gtmain_entry1_model_ptr[0x17c];
static unsigned char g_gtmain_champ_points[0x4];
static unsigned char s_seg_64_1[0xc];
static unsigned char g_gtmain_car_slots[0x4];
static unsigned char s_seg_65_1[0x18];
static unsigned char s_slot_66[0x4];
static unsigned char g_gtmain_car0_finish_time[0x4];
static unsigned char g_gtmain_car0_finish_place[0x4];
static unsigned char g_gtmain_car0_phys_state[0x4];
static unsigned char s_seg_69_1[0x34];
static unsigned char g_gtmain_car0_lap_count[0x4];
static unsigned char s_seg_70_1[0x774];
static unsigned char g_gtmain_car0_odometer[0x4];
static unsigned char s_seg_71_1[0xd8];
static unsigned char g_gtmain_car0_pose[0x68];
static unsigned char g_gtmain_car0_model_id[0x4];
static unsigned char g_gtmain_car0_model_ptr[0x4];
static unsigned char s_seg_74_1[0x42c];
static unsigned char g_gtmain_car_slots_tail_bss[0x4];
static unsigned char s_seg_75_1[0x41ec];
static unsigned char g_gtmain_player_car_records[0x4];
static unsigned char s_seg_76_1[0x56];
static unsigned char g_gtmain_car0_wear_factor[0x2];
static unsigned char s_seg_77_1;
static unsigned char g_gtmain_car0_trans_mode;
static unsigned char s_seg_78_1[0x2];
static unsigned char g_gtmain_p2_car_record[0x4];
static unsigned char s_seg_79_1[0x5c];
static unsigned char g_gtmain_car_specs[0x4];
static unsigned char s_seg_80_1[0x17e];
static unsigned char g_gtmain_car1_spec[0x2];
static unsigned char s_seg_81_1[0x78c];
static unsigned char g_gtmain_event_setup_backup[0x4];
static unsigned char s_seg_82_1[0x42];
static unsigned char g_gtmain_active_car_count[0x2];
static unsigned char g_gtmain_track_nodes_ptr[0x4];
static unsigned char g_gtmain_course_ai_lines_ptr[0x4];
static unsigned char g_gtmain_course_data_ptr[0x4];
static unsigned char g_gtmain_arcade_target_time[0xc];
static unsigned char g_gtmain_p1_pad_state[0x4];
static unsigned char s_seg_88_1[0x2];
static unsigned char g_gtmain_p1_pad_held[0x2];
static unsigned char g_gtmain_p1_pad_pressed[0x4];
static unsigned char s_seg_90_1[0x54];
static unsigned char g_gtmain_aux_pad_state[0x4];
static unsigned char s_seg_91_1[0x5c];
static unsigned char g_gtmain_p2_pad_state[0x4];
static unsigned char s_seg_92_1[0x5c];
static unsigned char g_gtmain_license_title_buf[0x4];
static unsigned char s_seg_93_1[0x1c];
static unsigned char g_gtmain_loc_string_block[0x4];
static unsigned char s_seg_94_1[0x6];
static unsigned char k_gtos_mc_title_save_replay_jp[0x2];
static unsigned char s_seg_95_1[0x12];
static unsigned char k_gtmain_mc_delete_replay_title[0x2];
static unsigned char s_seg_96_1[0x4];
static unsigned char s_seg_96_2[0xc];
static unsigned char k_gtmain_mc_edit_replay_title[0x4];
static unsigned char s_seg_97_1[0x15];
static unsigned char k_gtos_mc_title_load_replay_jp;
static unsigned char s_seg_98_1[0x2];
static unsigned char s_seg_98_2[0xd];
static unsigned char k_gtos_mc_title_load_ghost_jp;
static unsigned char s_seg_99_1[0x2];
static unsigned char s_seg_99_2[0x17];
static unsigned char g_gtmain_eu_mc_opt0_choice_a;
static unsigned char s_seg_100_1[0xc];
static unsigned char g_gtmain_eu_mc_opt0_choice_b[0x4];
static unsigned char s_seg_101_1[0x9];
static unsigned char g_gtmain_eu_mc_opt1_choice_a;
static unsigned char s_seg_102_1[0x2];
static unsigned char s_seg_102_2[0x4];
static unsigned char s_seg_102_3[0x7];
static unsigned char g_gtmain_eu_mc_opt1_choice_b;
static unsigned char s_seg_103_1[0x7];
static unsigned char g_gtmain_eu_mc_opt2_choice_a;
static unsigned char s_seg_104_1[0x3];
static unsigned char g_gtmain_eu_mc_opt3_choice_b;
static unsigned char s_seg_105_1[0x4];
static unsigned char s_seg_105_2[0x47];
static unsigned char g_gtmain_eu_mc_prompt0_line_a;
static unsigned char s_seg_106_1[0x14];
static unsigned char g_gtmain_eu_mc_prompt0_line_b[0x4];
static unsigned char s_seg_107_1[0x11];
static unsigned char g_gtmain_eu_mc_str_choose_other_slot;
static unsigned char s_seg_108_1[0x2];
static unsigned char s_seg_108_2[0x4];
static unsigned char s_seg_108_3[0xe0];
static unsigned char g_gtmain_eu_mc_str_format[0x102];
static unsigned char g_gtmain_eu_mc_str_save_again[0x2];
static unsigned char s_seg_110_1[0x4];
static unsigned char s_seg_110_2[0x11];
static unsigned char g_gtmain_eu_mc_str_cancel;
static unsigned char s_seg_111_1[0x2];
static unsigned char s_seg_111_2[0x4];
static unsigned char s_seg_111_3[0x16];
static unsigned char g_gtmain_eu_mc_str_load[0x2];
static unsigned char s_seg_112_1[0x12d];
static unsigned char g_gtmain_eu_mc_str_load_again;
static unsigned char s_seg_113_1[0x2];
static unsigned char s_seg_113_2[0x5c];
static unsigned char g_gtmain_eu_mc_str_complete[0x4];
static unsigned char s_seg_114_1[0x96];
static unsigned char g_gtmain_eu_mc_str_try_again[0x2];
static unsigned char s_seg_115_1[0x75];
static unsigned char g_gtmain_eu_mc_str_overwrite;
static unsigned char s_seg_116_1[0x2];
static unsigned char s_seg_116_2[0x86];
static unsigned char k_osk_end_key_str[0x2];
static unsigned char s_seg_117_1[0x3];
static unsigned char arcade_race_type_text;
static unsigned char s_seg_118_1[0x4];
static unsigned char s_seg_118_2[0x57];
static unsigned char g_gtmain_str_results_title;
static unsigned char s_seg_119_1[0x21];
static unsigned char g_gtmain_str_enter_your_name;
static unsigned char s_seg_120_1[0x2];
static unsigned char s_seg_120_2[0x4];
static unsigned char s_seg_120_3[0xf];
static unsigned char g_gtmain_str_total_time;
static unsigned char s_seg_121_1[0x1d];
static unsigned char g_gtmain_eu_str_lap_caption;
static unsigned char s_seg_122_1[0x2];
static unsigned char s_seg_122_2[0xe];
static unsigned char g_gtmain_eu_str_new_record_caption[0x2];
static unsigned char s_seg_123_1[0x68];
static unsigned char g_gtmain_str_menu_start[0x41];
static unsigned char g_gtmain_str_menu_records;
static unsigned char s_seg_125_1[0x2];
static unsigned char s_seg_125_2[0x4];
static unsigned char s_seg_125_3[0x59];
static unsigned char g_rpl_lbl_4;
static unsigned char s_seg_126_1[0x2];
static unsigned char s_seg_126_2[0x4];
static unsigned char s_seg_126_3[0x34];
static unsigned char g_gtmain_str_no_entry[0x4];
static unsigned char s_seg_127_1[0x98];
static unsigned char g_gtmain_str_press_any_button[0x19];
static unsigned char g_gtmain_str_congratulations;
static unsigned char s_seg_129_1[0x2];
static unsigned char s_seg_129_2[0x4];
static unsigned char s_seg_129_3[0xd5];
static unsigned char g_gtmain_str_total_credits;
static unsigned char s_seg_130_1[0x2];
static unsigned char s_seg_130_2[0xc];
static unsigned char g_gtmain_str_pole_position[0x4];
static unsigned char s_seg_131_1[0x41];
static unsigned char g_gtmain_eu_str_challenge_400m;
static unsigned char s_seg_132_1[0x2];
static unsigned char s_seg_132_2[0x4];
static unsigned char s_seg_132_3[0xc];
static unsigned char g_gtmain_eu_str_challenge_1000m[0x4];
static unsigned char s_seg_133_1[0x10];
static unsigned char g_gtmain_eu_str_challenge_max_speed[0xaa];
static unsigned char g_gtmain_fmt_speed_kmh[0x2];
static unsigned char s_seg_135_1[0x4];
static unsigned char s_seg_135_2[0x23];
static unsigned char g_gtmain_str_tune_transmission;
static unsigned char s_seg_136_1[0x4];
static unsigned char s_seg_136_2[0x8];
static unsigned char g_gtmain_str_tune_at[0x3];
static unsigned char g_gtmain_str_tune_mt;
static unsigned char s_seg_138_1[0x4];
static unsigned char s_seg_138_2[0x26];
static unsigned char g_gtmain_str_start_qualify_prompt[0x2];
static unsigned char s_seg_139_1[0x30];
static unsigned char g_gtmain_str_pit_choice_yes[0x4];
static unsigned char g_gtmain_str_pit_choice_no[0x4];
static unsigned char s_seg_141_1;
static unsigned char g_gtmain_str_skip_qualify_prompt;
static unsigned char s_seg_142_1[0x2];
static unsigned char s_seg_142_2[0x4];
static unsigned char s_seg_142_3[0x52];
static unsigned char g_gtmain_unit_power_ps[0x2];
static unsigned char s_seg_143_1[0x4];
static unsigned char s_seg_143_2[0x8];
static unsigned char g_gtmain_unit_rpm_upper[0x53];
static unsigned char k_gtmain_mc_files_free_fmt;
static unsigned char s_seg_145_1[0x4];
static unsigned char s_seg_145_2[0x11d];
static unsigned char k_gt_tune_group_suspension;
static unsigned char s_seg_146_1[0x2];
static unsigned char s_seg_146_2[0x9];
static unsigned char k_gt_tune_group_engine;
static unsigned char s_seg_147_1[0x2];
static unsigned char s_seg_147_2[0x4];
static unsigned char s_seg_147_3[0xe];
static unsigned char k_gt_tune_group_drivetrain[0x2];
static unsigned char s_seg_148_1[0xe];
static unsigned char k_gt_tune_group_aspiration[0x2];
static unsigned char s_seg_149_1[0xa];
static unsigned char g_gtmain_str_setup_front[0x2];
static unsigned char s_seg_150_1[0x4];
static unsigned char s_seg_150_2[0x4];
static unsigned char g_gtmain_str_setup_rear[0x4];
static unsigned char s_seg_151_1[0xa4];
static unsigned char k_gt_tune_lbl_tires[0x4];
static unsigned char s_seg_152_1[0x15];
static unsigned char k_gt_tune_lbl_brake_type;
static unsigned char s_seg_153_1[0x2];
static unsigned char s_seg_153_2[0xd];
static unsigned char k_gt_tune_lbl_brake_controller;
static unsigned char s_seg_154_1[0x2];
static unsigned char s_seg_154_2[0x10];
static unsigned char k_gt_tune_lbl_suspension_type[0x12];
static unsigned char k_gt_tune_lbl_computer[0x2];
static unsigned char s_seg_156_1[0x4];
static unsigned char s_seg_156_2[0x5];
static unsigned char k_gt_tune_lbl_turbine_type;
static unsigned char s_seg_157_1[0x2];
static unsigned char s_seg_157_2[0xc];
static unsigned char k_gt_tune_lbl_na_tuning[0x4];
static unsigned char s_seg_158_1[0x24];
static unsigned char k_gt_tune_lbl_gear_type[0x4];
static unsigned char s_seg_159_1[0xb];
static unsigned char k_gt_tune_lbl_flywheel;
static unsigned char s_seg_160_1[0x4];
static unsigned char s_seg_160_2[0xa];
static unsigned char k_gt_tune_lbl_clutch[0x2];
static unsigned char s_seg_161_1[0x4];
static unsigned char s_seg_161_2[0x4];
static unsigned char k_gt_tune_lbl_drive_shaft[0x4];
static unsigned char s_seg_162_1[0xc];
static unsigned char k_gt_tune_lbl_muffler_air_filter[0x4];
static unsigned char s_seg_163_1[0x10];
static unsigned char k_gt_tune_lbl_intercooler[0x14];
static unsigned char g_gtmain_str_ordinal_1st_base[0x4];
static unsigned char g_gear_label_1[0x4];
static unsigned char g_gear_label_2[0x4];
static unsigned char g_gear_label_3[0x4];
static unsigned char g_gear_label_4[0x4];
static unsigned char g_gear_label_5[0x4];
static unsigned char g_gear_label_6[0x4];
static unsigned char s_seg_171_1[0x7];
static unsigned char g_gtmain_str_setup_boost;
static unsigned char s_seg_172_1[0x9];
static unsigned char k_gt_tune_lbl_front_stabilizer;
static unsigned char s_seg_173_1[0x2];
static unsigned char s_seg_173_2[0x4];
static unsigned char s_seg_173_3[0xd];
static unsigned char k_gt_tune_lbl_rear_stabilizer;
static unsigned char s_seg_174_1[0x2];
static unsigned char s_seg_174_2[0x11];
static unsigned char k_gt_tune_lbl_normal;
static unsigned char s_seg_175_1[0x2];
static unsigned char s_seg_175_2[0x4];
static unsigned char s_seg_175_3[0xd];
static unsigned char k_gt_tune_lbl_semi_r_hh;
static unsigned char s_seg_176_1[0x2];
static unsigned char s_seg_176_2[0xe];
static unsigned char k_gt_tune_lbl_semi_r_sh[0x2];
static unsigned char s_seg_177_1[0xf];
static unsigned char k_gt_tune_lbl_semi_r_hs;
static unsigned char s_seg_178_1[0x10];
static unsigned char k_gt_tune_lbl_semi_r_ss[0x11];
static unsigned char k_gt_tune_lbl_racing_hh;
static unsigned char s_seg_180_1[0x2];
static unsigned char s_seg_180_2[0x4];
static unsigned char s_seg_180_3[0x9];
static unsigned char k_gt_tune_lbl_racing_sh;
static unsigned char s_seg_181_1[0x2];
static unsigned char s_seg_181_2[0x4];
static unsigned char s_seg_181_3[0x9];
static unsigned char k_gt_tune_lbl_racing_hs;
static unsigned char s_seg_182_1[0x2];
static unsigned char s_seg_182_2[0x4];
static unsigned char s_seg_182_3[0x9];
static unsigned char k_gt_tune_lbl_racing_ss;
static unsigned char s_seg_183_1[0x2];
static unsigned char s_seg_183_2[0x4];
static unsigned char s_seg_183_3[0x9];
static unsigned char k_gt_tune_lbl_racing;
static unsigned char s_seg_184_1[0x2];
static unsigned char s_seg_184_2[0x4];
static unsigned char s_seg_184_3[0x6];
static unsigned char k_gt_tune_lbl_sports[0x2];
static unsigned char s_seg_185_1[0x8];
static unsigned char k_gt_tune_lbl_semi_racing[0xd];
static unsigned char k_gt_tune_lbl_racing_support;
static unsigned char s_seg_187_1[0x2];
static unsigned char s_seg_187_2[0xc];
static unsigned char k_gt_tune_lbl_soft[0x4];
static unsigned char s_seg_188_1[0x4];
static unsigned char k_gt_tune_lbl_medium[0x4];
static unsigned char s_seg_189_1[0x3];
static unsigned char k_gt_tune_lbl_hard;
static unsigned char s_seg_190_1[0x4];
static unsigned char k_gt_tune_lbl_tuned_rom[0x12];
static unsigned char k_gt_tune_lbl_spec1[0x2];
static unsigned char s_seg_192_1[0x4];
static unsigned char s_seg_192_2[0x4];
static unsigned char k_gt_tune_lbl_spec2[0x4];
static unsigned char s_seg_193_1[0x6];
static unsigned char k_gt_tune_lbl_spec3[0x2];
static unsigned char s_seg_194_1[0x8];
static unsigned char k_gt_tune_lbl_spec4[0xa];
static unsigned char k_gt_tune_lbl_stage1[0x2];
static unsigned char s_seg_196_1[0x4];
static unsigned char s_seg_196_2[0x2];
static unsigned char k_gt_tune_lbl_stage2[0x2];
static unsigned char s_seg_197_1[0x4];
static unsigned char s_seg_197_2[0x2];
static unsigned char k_gt_tune_lbl_stage3[0x2];
static unsigned char s_seg_198_1[0x4];
static unsigned char s_seg_198_2[0x2];
static unsigned char k_gt_tune_lbl_close[0x2];
static unsigned char s_seg_199_1[0x4];
static unsigned char s_seg_199_2[0x6];
static unsigned char k_gt_tune_lbl_super_close[0x2];
static unsigned char s_seg_200_1[0x10];
static unsigned char k_gt_tune_lbl_single[0x8];
static unsigned char k_gt_tune_lbl_twin[0x8];
static unsigned char k_gt_tune_lbl_triple[0x9];
static unsigned char k_gt_tune_lbl_carbon;
static unsigned char s_seg_204_1[0x2];
static unsigned char s_seg_204_2[0x4];
static unsigned char s_seg_204_3[0x5];
static unsigned char k_gtmain_mc_save_game_label;
static unsigned char s_seg_205_1[0x2];
static unsigned char s_seg_205_2[0x10];
static unsigned char k_gtmain_mc_load_game_label[0x11];
static unsigned char k_gtmain_eu_mc_new_file_label;
static unsigned char s_seg_207_1[0x2];
static unsigned char s_seg_207_2[0x4];
static unsigned char s_seg_207_3[0xd];
static unsigned char k_gtmain_eu_mc_exit_label;
static unsigned char s_seg_208_1[0x2];
static unsigned char s_seg_208_2[0x9];
static unsigned char k_gtmain_replay_list_str_ok;
static unsigned char s_seg_209_1[0x2];
static unsigned char s_seg_209_2[0x4];
static unsigned char s_seg_209_3;
static unsigned char k_gtmain_replay_str_time_attack;
static unsigned char s_seg_210_1[0x2];
static unsigned char s_seg_210_2[0x4];
static unsigned char s_seg_210_3[0xd];
static unsigned char k_gtmain_replay_str_0_400m;
static unsigned char s_seg_211_1[0x2];
static unsigned char s_seg_211_2[0x3];
static unsigned char k_gtmain_replay_str_0_1000m;
static unsigned char s_seg_212_1[0x4];
static unsigned char s_seg_212_2[0x2];
static unsigned char k_gtmain_replay_str_max_speed[0x2];
static unsigned char s_seg_213_1[0x4];
static unsigned char s_seg_213_2[0x1e];
static unsigned char g_gtmain_str_test_course[0x2];
static unsigned char s_seg_214_1[0x11];
static unsigned char k_gtmain_replay_str_license;
static unsigned char s_seg_215_1[0x2];
static unsigned char s_seg_215_2[0x4];
static unsigned char s_seg_215_3[0x2];
static unsigned char k_gtmain_replay_fmt_license_b[0x2];
static unsigned char s_seg_216_1[0x4];
static unsigned char s_seg_216_2[0x8];
static unsigned char k_gtmain_replay_fmt_license_a[0xe];
static unsigned char k_gtmain_replay_fmt_license_ia[0x2];
static unsigned char s_seg_218_1[0xd];
static unsigned char k_gtmain_mc_other_car_file_txt;
static unsigned char s_seg_219_1[0x2];
static unsigned char s_seg_219_2[0x22];
static unsigned char k_gtmain_mc_missing_parts_txt[0x2];
static unsigned char s_seg_220_1[0x4];
static unsigned char s_seg_220_2[0x16];
static unsigned char k_gtmain_mc_can_load_txt[0x2];
static unsigned char s_seg_221_1[0x12];
static unsigned char k_gtmain_eu_mc_overwrite_txt[0x2];
static unsigned char s_seg_222_1[0x4];
static unsigned char s_seg_222_2[0x9];
static unsigned char k_gtmain_eu_mc_cancel_txt;
static unsigned char s_seg_223_1[0x2];
static unsigned char s_seg_223_2[0x4];
static unsigned char s_seg_223_3;
static unsigned char k_gtmain_eu_mc_new_file_txt;
static unsigned char s_seg_224_1[0x2];
static unsigned char s_seg_224_2[0x4];
static unsigned char s_seg_224_3[0xd];
static unsigned char g_mc_act_8;
static unsigned char s_seg_225_1[0x2];
static unsigned char s_seg_225_2[0x7];
static unsigned char g_mc_act_1;
static unsigned char s_seg_226_1[0x9];
static unsigned char g_mc_act_2;
static unsigned char s_seg_227_1[0x2];
static unsigned char s_seg_227_2[0x4];
static unsigned char s_seg_227_3[0x8];
static unsigned char g_mc_act_4[0x22];
static unsigned char g_mc_act_3[0x2];
static unsigned char s_seg_229_1[0x4];
static unsigned char s_seg_229_2[0xc];
static unsigned char g_mc_act_5[0x4];
static unsigned char s_seg_230_1[0x23];
static unsigned char g_gtmain_eu_mc_replay_blocks_hdr;
static unsigned char s_seg_231_1[0x4];
static unsigned char s_seg_231_2[0x38];
static unsigned char k_gtos_replay_delete_prompt[0x3b];
static unsigned char g_gtmain_str_mc_need_sector_fmt;
static unsigned char s_seg_233_1[0x4];
static unsigned char s_seg_233_2[0x15];
static unsigned char g_gtmain_str_mc_sector_free_fmt;
static unsigned char s_seg_234_1[0x2];
static unsigned char s_seg_234_2[0x24];
static unsigned char k_gtmain_replay_str_sector_unit[0x4];
static unsigned char s_seg_235_1[0x4];
static unsigned char k_gtmain_mc_slot_number_fmt[0x4];
static unsigned char s_seg_236_1[0x3];
static unsigned char g_gtmain_str_cup_spot_race;
static unsigned char s_seg_237_1[0x4];
static unsigned char s_seg_237_2[0xd];
static unsigned char g_gtmain_str_cup_sunday;
static unsigned char s_seg_238_1[0x2];
static unsigned char s_seg_238_2[0x9];
static unsigned char g_gtmain_str_cup_clubman;
static unsigned char s_seg_239_1[0x2];
static unsigned char s_seg_239_2[0x4];
static unsigned char s_seg_239_3[0x6];
static unsigned char g_gtmain_str_cup_gt[0x2];
static unsigned char s_seg_240_1[0x6];
static unsigned char g_gtmain_str_cup_gt_i[0x2];
static unsigned char s_seg_241_1[0x8];
static unsigned char g_gtmain_str_cup_normal_car[0x10];
static unsigned char g_gtmain_str_cup_tuned_car[0x15];
static unsigned char g_gtmain_str_cup_light_weight;
static unsigned char s_seg_244_1[0x2];
static unsigned char s_seg_244_2[0xb];
static unsigned char g_gtmain_str_cup_ff;
static unsigned char s_seg_245_1[0x4];
static unsigned char s_seg_245_2[0x3];
static unsigned char g_gtmain_str_cup_fr;
static unsigned char s_seg_246_1[0x4];
static unsigned char s_seg_246_2[0x3];
static unsigned char g_gtmain_str_cup_4wd;
static unsigned char s_seg_247_1[0x4];
static unsigned char s_seg_247_2[0x5];
static unsigned char g_gtmain_str_cup_mega;
static unsigned char s_seg_248_1[0x2];
static unsigned char s_seg_248_2[0x7];
static unsigned char g_gtmain_str_cup_jp_vs_us;
static unsigned char s_seg_249_1[0x13];
static unsigned char g_gtmain_str_cup_jp_vs_uk;
static unsigned char s_seg_250_1[0x4];
static unsigned char s_seg_250_2[0xe];
static unsigned char g_gtmain_str_cup_us_vs_uk[0x2];
static unsigned char s_seg_251_1[0xc];
static unsigned char g_gtmain_str_cup_g_valley_300[0x4];
static unsigned char s_seg_252_1[0xc];
static unsigned char g_gtmain_str_cup_all_night_1[0x4];
static unsigned char s_seg_253_1[0xa];
static unsigned char g_gtmain_str_cup_all_night_2[0x2];
static unsigned char s_seg_254_1[0x4];
static unsigned char s_seg_254_2[0x9];
static unsigned char g_gtmain_str_menu_ghost;
static unsigned char s_seg_255_1[0x2];
static unsigned char s_seg_255_2[0x4];
static unsigned char s_seg_255_3[0xc];
static unsigned char g_gtmain_eu_hud_locale_text_bank[0x4];
static unsigned char s_seg_256_1[0x37];
static unsigned char k_gtmain_hud_at_label;
static unsigned char s_seg_257_1[0x2f];
static unsigned char g_gtmain_str_pause_continue;
static unsigned char s_seg_258_1[0x9];
static unsigned char g_gtmain_str_hud_fastest_lap;
static unsigned char s_seg_259_1[0x2];
static unsigned char s_seg_259_2[0x4];
static unsigned char s_seg_259_3[0x59];
static unsigned char g_gtmain_str_pause_ghost;
static unsigned char s_seg_260_1[0x2];
static unsigned char s_seg_260_2[0x4];
static unsigned char s_seg_260_3[0x38];
static unsigned char g_gtmain_eu_str_goal_time[0xa];
static unsigned char k_gtmain_hud_lap_label[0x2];
static unsigned char s_seg_262_1[0x4];
static unsigned char s_seg_262_2;
static unsigned char g_gtmain_str_hud_lap_time;
static unsigned char s_seg_263_1[0x2];
static unsigned char s_seg_263_2[0x4];
static unsigned char s_seg_263_3[0xa];
static unsigned char g_gtmain_str_license_prefix[0x2];
static unsigned char s_seg_264_1[0x4];
static unsigned char s_seg_264_2[0x3];
static unsigned char g_gtmain_eu_str_license_test;
static unsigned char s_seg_265_1[0x4];
static unsigned char s_seg_265_2[0x10];
static unsigned char g_gtmain_eu_str_loading[0x15];
static unsigned char k_gtmain_hud_mt_label;
static unsigned char s_seg_267_1[0x2];
static unsigned char s_seg_267_2[0x2d];
static unsigned char s_slot_268;
static unsigned char s_seg_268_1[0x2];
static unsigned char s_seg_268_2[0x7];
static unsigned char g_gtmain_str_pause_pit_in;
static unsigned char s_seg_269_1[0x59];
static unsigned char g_gtmain_replay_label;
static unsigned char s_seg_270_1[0x2];
static unsigned char s_seg_270_2[0x4];
static unsigned char s_seg_270_3[0x26];
static unsigned char g_gtmain_str_pause_skip_qualify[0x2];
static unsigned char s_seg_271_1[0x22];
static unsigned char g_gtmain_str_pause_start_finals[0x2];
static unsigned char s_seg_272_1[0x4];
static unsigned char s_seg_272_2[0xb];
static unsigned char g_gtmain_str_pause_start_qualify;
static unsigned char s_seg_273_1[0x4];
static unsigned char s_seg_273_2[0x11];
static unsigned char session_text;
static unsigned char s_seg_274_1[0x2];
static unsigned char s_seg_274_2[0x4];
static unsigned char s_seg_274_3[0x51];
static unsigned char g_gtmain_str_hud_total_record;
static unsigned char s_seg_275_1[0x2];
static unsigned char s_seg_275_2[0x4];
static unsigned char s_seg_275_3[0x7];
static unsigned char total_time_label;
static unsigned char s_seg_276_1[0x74];
static unsigned char g_gtmain_session_max_speed[0x4];
static unsigned char g_gtmain_p1_battle_finish_time[0x4];
static unsigned char g_gtmain_best_lap_record_ms[0x4];
static unsigned char g_gtmain_best_total_record_ms[0x4];
static unsigned char g_gtmain_dist_checkpoint_times[0x4];
static unsigned char s_seg_281_1[0x10];
static unsigned char g_gtmain_p2_battle_finish_time[0xc];
static unsigned char g_gtmain_lap_times_ms[0x4];
static unsigned char s_seg_283_1[0x18c];
static unsigned char g_gtmain_new_best_lap_flag;
static unsigned char g_gtmain_new_total_record_flag;
static unsigned char s_seg_285_1[0x2];
static unsigned char total_time_ms[0x4];
static unsigned char g_gtos_active_menu_ctx[0x4];
static unsigned char s_seg_287_1[0x4];
static unsigned char g_gtmain_menu_root_ctx[0x4];
static unsigned char s_seg_288_1[0xfc];
static unsigned char g_gtmain_pit_dialog_open_flag[0x4];
static unsigned char s_seg_289_1[0x6];
static unsigned char g_gtmain_pit_dialog_width[0x2];
static unsigned char g_gtmain_pit_dialog_height[0x2];
static unsigned char g_gtmain_pit_dialog_margin_y[0x2];
static unsigned char g_gtmain_pit_dialog_row_step[0x2];
static unsigned char g_gtmain_pit_dialog_scroll_pos[0x2];
static unsigned char s_seg_294_1[0xc];
static unsigned char g_gtmain_pitmenu_locale_text_bank[0x4];
static unsigned char s_seg_295_1[0x56];
static unsigned char g_gtmain_str_tune_file_title[0x2];
static unsigned char s_seg_296_1[0xc];
static unsigned char g_gtmain_str_tune_setup_title[0x4];
static unsigned char s_seg_297_1[0xd];
static unsigned char g_gtmain_str_tune_change_parts_title;
static unsigned char s_seg_298_1[0x2];
static unsigned char s_seg_298_2[0x89];
static unsigned char k_gt_tune_title_stabilizer;
static unsigned char s_seg_299_1[0x2];
static unsigned char s_seg_299_2[0x4];
static unsigned char s_seg_299_3[0x15];
static unsigned char k_gt_tune_title_brake_balance;
static unsigned char s_seg_300_1[0x2];
static unsigned char s_seg_300_2[0x6f];
static unsigned char k_gt_tune_title_tires;
static unsigned char s_seg_301_1[0x17];
static unsigned char k_gt_tune_title_brake_type;
static unsigned char s_seg_302_1[0x1a];
static unsigned char k_gt_tune_title_suspension_type[0x2];
static unsigned char s_seg_303_1[0x4];
static unsigned char s_seg_303_2[0x17];
static unsigned char k_gt_tune_title_computer;
static unsigned char s_seg_304_1[0x13];
static unsigned char k_gt_tune_title_turbine_type;
static unsigned char s_seg_305_1[0x4];
static unsigned char s_seg_305_2[0x11];
static unsigned char k_gt_tune_title_na_tuning;
static unsigned char s_seg_306_1[0x2];
static unsigned char s_seg_306_2[0x4];
static unsigned char s_seg_306_3[0x17];
static unsigned char k_gt_tune_title_gear_type;
static unsigned char s_seg_307_1[0x1d];
static unsigned char k_gt_tune_title_flywheel;
static unsigned char s_seg_308_1[0x2];
static unsigned char s_seg_308_2[0x1c];
static unsigned char k_gt_tune_title_clutch[0x4];
static unsigned char s_seg_309_1[0x15];
static unsigned char k_gt_tune_title_drive_shaft;
static unsigned char s_seg_310_1[0x2];
static unsigned char s_seg_310_2[0x1c];
static unsigned char k_gt_tune_title_muffler[0x4];
static unsigned char s_seg_311_1[0x1d];
static unsigned char k_gt_tune_title_intercooler;
static unsigned char s_seg_312_1[0x2];
static unsigned char s_seg_312_2[0x1d];
static unsigned char k_gtmain_mc_delete_setting_title;
static unsigned char s_seg_313_1[0x2];
static unsigned char s_seg_313_2[0x14];
static unsigned char k_gtmain_mc_save_setting_title[0x4];
static unsigned char s_seg_314_1[0x14];
static unsigned char k_gtmain_mc_load_setting_title[0x4];
static unsigned char s_seg_315_1[0x29];
static unsigned char k_gt_tune_desc_default_parts;
static unsigned char s_seg_316_1[0x2];
static unsigned char s_seg_316_2[0x4];
static unsigned char s_seg_316_3[0x11d];
static unsigned char g_gtmain_eu_str_change_parts_help;
static unsigned char s_seg_317_1[0x2];
static unsigned char s_seg_317_2[0x1c];
static unsigned char g_gtmain_eu_str_tune_setup_help[0x4];
static unsigned char s_seg_318_1[0x111];
static unsigned char k_gt_tune_cur_tires;
static unsigned char s_seg_319_1[0x2];
static unsigned char s_seg_319_2[0x4];
static unsigned char s_seg_319_3[0xd];
static unsigned char k_gt_tune_cur_brake_type;
static unsigned char s_seg_320_1[0x2];
static unsigned char s_seg_320_2[0x10];
static unsigned char k_gt_tune_cur_brake_controller[0x13];
static unsigned char k_gt_tune_cur_suspension_type;
static unsigned char s_seg_322_1[0x4];
static unsigned char s_seg_322_2[0x14];
static unsigned char k_gt_tune_cur_stabilizers[0x4];
static unsigned char s_seg_323_1[0x18];
static unsigned char k_gt_tune_cur_computer[0x15];
static unsigned char k_gt_tune_cur_turbine_type;
static unsigned char s_seg_325_1[0x2];
static unsigned char s_seg_325_2[0x14];
static unsigned char k_gt_tune_cur_na_tuning[0x4];
static unsigned char s_seg_326_1[0x1d];
static unsigned char k_gt_tune_cur_gear_type;
static unsigned char s_seg_327_1[0x2];
static unsigned char s_seg_327_2[0x15];
static unsigned char k_gt_tune_cur_flywheel;
static unsigned char s_seg_328_1[0x2];
static unsigned char s_seg_328_2[0x17];
static unsigned char k_gt_tune_cur_clutch;
static unsigned char s_seg_329_1[0x13];
static unsigned char k_gt_tune_cur_drive_shaft;
static unsigned char s_seg_330_1[0x4];
static unsigned char s_seg_330_2[0x16];
static unsigned char k_gt_tune_cur_muffler[0x2];
static unsigned char s_seg_331_1[0x22];
static unsigned char k_gt_tune_cur_intercooler[0x2];
static unsigned char s_seg_332_1[0x4];
static unsigned char s_seg_332_2[0x171];
static unsigned char k_gt_tune_desc_semi_racing_tires;
static unsigned char s_seg_333_1[0x2];
static unsigned char s_seg_333_2[0x4];
static unsigned char s_seg_333_3[0x1c];
static unsigned char k_gt_tune_desc_racing_tires[0x4];
static unsigned char s_seg_334_1[0x13];
static unsigned char k_gt_tune_desc_carbon_brake_pads;
static unsigned char s_seg_335_1[0x4];
static unsigned char s_seg_335_2[0x1e];
static unsigned char k_gt_tune_desc_brake_balance[0x2];
static unsigned char s_seg_336_1[0x2c];
static unsigned char k_gt_tune_desc_susp_street_spec[0x4];
static unsigned char s_seg_337_1[0x11];
static unsigned char k_gt_tune_desc_susp_circuit_spec;
static unsigned char s_seg_338_1[0x2];
static unsigned char s_seg_338_2[0x4];
static unsigned char s_seg_338_3[0x10];
static unsigned char k_gt_tune_desc_susp_full_custom[0x24];
static unsigned char k_gt_tune_desc_stabilizer_roll[0x4];
static unsigned char s_seg_340_1[0x19];
static unsigned char k_gt_tune_desc_sports_computer;
static unsigned char s_seg_341_1[0x2];
static unsigned char s_seg_341_2[0x4];
static unsigned char s_seg_341_3[0x16];
static unsigned char k_gt_tune_desc_lightly_modified[0x2];
static unsigned char s_seg_342_1[0x14];
static unsigned char k_gt_tune_desc_turbo_racing[0x4];
static unsigned char s_seg_343_1[0x25];
static unsigned char k_gt_tune_desc_turbo_0_400;
static unsigned char s_seg_344_1[0x2];
static unsigned char s_seg_344_2[0x21];
static unsigned char k_gt_tune_desc_turbo_max_speed;
static unsigned char s_seg_345_1[0x2];
static unsigned char s_seg_345_2[0x4];
static unsigned char s_seg_345_3[0x53];
static unsigned char k_gt_tune_desc_na_light_racing;
static unsigned char s_seg_346_1[0x4];
static unsigned char s_seg_346_2[0x1f];
static unsigned char k_gt_tune_desc_na_heavy_racing;
static unsigned char s_seg_347_1[0x27];
static unsigned char k_gt_tune_desc_gear_close_ratio;
static unsigned char s_seg_348_1[0x21];
static unsigned char k_gt_tune_desc_gear_super_close;
static unsigned char s_seg_349_1[0x2];
static unsigned char s_seg_349_2[0x4];
static unsigned char s_seg_349_3[0x21];
static unsigned char k_gt_tune_desc_gear_full_custom;
static unsigned char s_seg_350_1[0x2];
static unsigned char s_seg_350_2[0x4];
static unsigned char s_seg_350_3[0x19];
static unsigned char k_gt_tune_desc_flywheel_response;
static unsigned char s_seg_351_1[0x2];
static unsigned char s_seg_351_2[0x4];
static unsigned char s_seg_351_3[0x1a];
static unsigned char k_gt_tune_desc_clutch_power[0x2];
static unsigned char s_seg_352_1[0x4];
static unsigned char s_seg_352_2[0xe];
static unsigned char k_gt_tune_desc_clutch_twin_blade[0x2];
static unsigned char s_seg_353_1[0x20];
static unsigned char k_gt_tune_desc_clutch_triple_blade[0x24];
static unsigned char k_gt_tune_desc_carbon_prop_shaft[0x4];
static unsigned char s_seg_355_1[0x1d];
static unsigned char k_gt_tune_desc_muffler_sports;
static unsigned char s_seg_356_1[0x2];
static unsigned char s_seg_356_2[0x17];
static unsigned char k_gt_tune_desc_muffler_competition;
static unsigned char s_seg_357_1[0x1c];
static unsigned char k_gt_tune_desc_muffler_racing[0x4];
static unsigned char s_seg_358_1[0x20];
static unsigned char k_gt_tune_desc_intercooler_high_cap[0x24];
static unsigned char g_gtmain_tune_active_part_id[0x4];
static unsigned char g_gtmain_pit_menu_status[0xc];
static unsigned char g_gtmain_mc_replay_buf_ptr[0x4];
static unsigned char g_gtos_replay_header_ptr[0xc];
static unsigned char g_gtmain_kb_text_buffer[0x4];
static unsigned char s_seg_364_1[0x1c];
static unsigned char g_gtmain_tune_car_spec_ptr[0x4];
static unsigned char g_gtmain_eu_current_car_ptr[0x4];
static unsigned char g_gtmain_eu_owned_parts_ptr[0x4];
static unsigned char g_gtmain_tune_group0_mask;
static unsigned char g_gtmain_tune_group1_mask;
static unsigned char g_gtmain_tune_group2_mask;
static unsigned char g_gtmain_tune_group3_mask;
static unsigned char g_gtmain_tuning_active_flag[0x4];
static unsigned char s_seg_372_1[0xc];
static unsigned char arcade_distance_text[0x4];
static unsigned char s_seg_373_1[0x5f];
static unsigned char g_rpl_title;
static unsigned char s_seg_374_1[0xd];
static unsigned char g_rpl_lbl_3;
static unsigned char s_seg_375_1[0x2];
static unsigned char s_seg_375_2[0x50];
static unsigned char g_rpl_lbl_0[0x16];
static unsigned char g_rpl_lbl_1[0x2];
static unsigned char s_seg_377_1[0x1e];
static unsigned char g_rpl_lbl_2[0x2];
static unsigned char s_seg_378_1[0x16];
static unsigned char g_rpl_desc_0[0x2];
static unsigned char s_seg_379_1[0x12];
static unsigned char g_rpl_desc_1[0x2];
static unsigned char s_seg_380_1[0x4];
static unsigned char s_seg_380_2[0x18];
static unsigned char g_rpl_desc_2[0x1e];
static unsigned char g_rpl_desc_4[0x2];
static unsigned char s_seg_382_1[0x5];
static unsigned char g_rpl_desc_3;
static unsigned char s_seg_383_1[0x2];
static unsigned char s_seg_383_2[0x81];
static unsigned char arcade_theater_title;
static unsigned char s_seg_384_1[0x2];
static unsigned char s_seg_384_2[0x4];
static unsigned char s_seg_384_3[0x11];
static unsigned char arcade_bonus_caption;
static unsigned char s_seg_385_1[0x2];
static unsigned char s_seg_385_2[0x4];
static unsigned char s_seg_385_3[0x95];
static unsigned char arcade_course_text;
static unsigned char s_seg_386_1[0x2];
static unsigned char s_seg_386_2[0x72c];
static unsigned char arcade_machine_cards[0x4];
static unsigned char s_seg_387_1[0xc0];
static unsigned char g_gtmain_phys_dt_fixed[0x4];
static unsigned char frame_rate[0x4];
static unsigned char g_gtmain_course_line_tbl_ptr[0x4];
static unsigned char g_gtmain_race_ctrl_state[0x4];
static unsigned char s_seg_391_1[0xc];
static unsigned char g_gtmain_aero_drag_curve[0x4];
static unsigned char s_seg_392_1[0xc];
static unsigned char g_gtmain_coll_buf_idx[0x4];
static unsigned char s_seg_393_1[0xc];
static unsigned char g_gtmain_coll_contact_edge[0x4];
static unsigned char s_seg_394_1[0x1c];
static unsigned char g_gtmain_coll_contact_face[0x4];
static unsigned char s_seg_395_1[0x1c];
static unsigned char g_gtmain_coll_local_corners[0x4];
static unsigned char s_seg_396_1[0x77c];
static unsigned char g_gtmain_coll_corner_valid[0x4];
static unsigned char s_seg_397_1[0xec];
static unsigned char g_gtmain_coll_toi_frac[0x4];
static unsigned char s_seg_398_1[0x3c];
static unsigned char g_gtmain_cars_by_rank[0x4];
static unsigned char s_seg_399_1[0x4];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x4];
static unsigned char s_seg_402_1[0x4];
static unsigned char g_gpu_pkt_bases[0x4];
static unsigned char s_seg_403_1[0x4];
static unsigned char g_gpu_pkt_buf_idx[0x4];
static unsigned char s_seg_404_1[0xc];
static unsigned char g_gtmain_disp_state[0x4];
static unsigned char s_seg_405_1[0xf4];
static unsigned char g_gtmain_back_buffer_idx[0x4];
static unsigned char g_gtmain_front_buffer_idx[0x4];
static unsigned char g_gtmain_disp_mask_state[0x4];
static unsigned char g_gtmain_video_rate_div[0xc];
static unsigned char g_gtmain_camera_view_basis[0x4];
static unsigned char s_seg_410_1[0xec];
static unsigned char g_gtmain_font_state[0x4];
static unsigned char s_seg_411_1[0x4];
static unsigned char g_gtmain_font_base_tpage[0x4];
static unsigned char g_gtmain_font_color_cmd[0x2];
static unsigned char g_gtmain_font_color_hi_bytes;
static unsigned char g_gtmain_font_gpu_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtmain_font_ot_ptr[0x4];
static unsigned char g_gtmain_font_active_tpage[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtmain_eu_font_glyph_spacing[0x2];
static unsigned char g_gtmain_loop_vsync_cb[0x4];
static unsigned char g_gtmain_loop_total_ticks[0x4];
static unsigned char g_gtmain_active_loop_desc[0x4];
static unsigned char g_gtmain_loop_frame_ticks[0x4];
static unsigned char g_gtmain_xa_cur_sector[0x4];
static unsigned char g_gtmain_xa_sector_mask[0x4];
static unsigned char g_gtmain_xa_start_sector[0x4];
static unsigned char g_gtmain_xa_end_sector[0x4];
static unsigned char g_gtmain_xa_cd_mode[0x4];
static unsigned char s_seg_430_1[0x4];
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtmain_cd_last_status[0x4];
static unsigned char s_seg_433_1[0x4];
static unsigned char g_gtmain_car_loader_tex_limit[0x2];
static unsigned char g_gtmain_car_loader_pal_limit[0x2];
static unsigned char g_gtmain_car_loader_tex_slots[0x4];
static unsigned char g_gtmain_car_loader_entry_id[0x4];
static unsigned char g_gtmain_car_loader_file_id[0x4];
static unsigned char g_gtmain_car_loader_offset[0x4];
static unsigned char g_gtmain_car_loader_pal_slots[0x4];
static unsigned char g_ot_pool_state[0x4];
static unsigned char s_seg_441_1[0x1c];
static unsigned char g_gtmain_cd_toc_table[0x4];
static unsigned char s_seg_442_1[0xcc];
static unsigned char g_iso_sector_buf[0x4];
static unsigned char s_seg_443_1[0x7fc];
static unsigned char g_gtmain_iso_path_buf[0x4];
static unsigned char s_seg_444_1[0x78];
static unsigned char g_gtmain_cd_read_rem_bytes[0x4];
static unsigned char g_gtmain_cd_read_lba[0x4];
static unsigned char g_gtmain_cd_read_dst_ptr[0xc];
static unsigned char g_gtmain_mc_event_handles[0x4];
static unsigned char s_seg_448_1[0x1c];
static unsigned char g_gtmain_eu_mc_vsync_cb[0x4];
static unsigned char s_seg_449_1[0x4];
static unsigned char g_gtmain_vsync_tick_count[0x4];
static unsigned char g_gtmain_vsync_aux_counter[0x4];
static unsigned char g_gtmain_pad_driver_state[0x4];
static unsigned char s_seg_452_1[0x5c];
static unsigned char g_gtmain_pad_dma_buf[0x4];
static unsigned char s_seg_453_1[0x7c];
static unsigned char g_pad_snapshot_buf[0x4];
static unsigned char s_seg_454_1[0x7c];
static unsigned char g_system_dat_buf[0x4];
static unsigned char s_seg_455_1[0x8];
static unsigned char g_gtmain_sysdat_course_count[0x2];
static unsigned char g_gtmain_sysdat_car_count[0x2];
static unsigned char s_seg_457_1[0x2];
static unsigned char g_gtmain_sysdat_xa_count[0x2];
static unsigned char s_seg_458_1[0x4];
static unsigned char g_gtmain_sysdat_course_keys[0x4];
static unsigned char g_gtmain_sysdat_course_info[0x4];
static unsigned char g_gtmain_sysdat_course_names[0x4];
static unsigned char g_gtmain_sysdat_car_codes[0x4];
static unsigned char g_gtmain_sysdat_car_colors[0x4];
static unsigned char g_gtmain_sysdat_car_names[0x8];
static unsigned char g_gtmain_sysdat_xa_names[0x4];
static unsigned char g_gtmain_sysdat_xa_tracks[0x4];
static unsigned char s_seg_466_1[0x3fc4];
static unsigned char _startTime[0x4];
static unsigned char _waitTime[0xc];
static unsigned char g_gtmain_runtime_lang_cfg[0x4];
static unsigned char s_seg_469_1[0x39];
static unsigned char g_gtmain_eu_language_index;
static unsigned char s_seg_470_1[0x2];
static unsigned char g_gtmain_save_data_buf[0x4];
static unsigned char g_gtmain_player_credits[0x4];
static unsigned char g_gtmain_game_day_counter[0x4];
static unsigned char g_gtmain_garage_header[0xc];
static unsigned char g_gtmain_garage_record_store[0x4];
static unsigned char s_seg_475_1[0x2710];
static unsigned char g_gtmain_owned_parts_table[0x428];
static unsigned char g_gtmain_license_progress[0x18];
static unsigned char g_gtmain_license_record_names[0x2a18];
static unsigned char g_gtmain_course_time_records_primary[0x498];
static unsigned char g_gtmain_course_time_records_secondary[0x150];
static unsigned char speed_test_400m_records[0x230];
static unsigned char speed_test_1000m_records[0x230];
static unsigned char speed_test_max_speed_records[0x230];
static unsigned char g_gtmain_arcade_records_bss[0x140];
static unsigned char g_gtmain_arcade_time_attack_rankings[0x5a0];
static unsigned char g_gtmain_sim_time_attack_rankings[0x23c];
static unsigned char g_gtmain_session_camera_setting[0x4];
static unsigned char g_gtmain_hud_minimap_hide_flag;
static unsigned char g_gtmain_west_camera_preset;
static unsigned char g_gtmain_driving_option_flag[0x2];
static unsigned char s_seg_490_1[0x2];
static unsigned char s_seg_490_2;
static unsigned char g_gtmain_eu_speed_unit_flag;
static unsigned char g_gtmain_ghost_visibility_flag[0x2];
static unsigned char g_gtmain_vibration_disable_flag;
static unsigned char g_gtmain_west_bgm_volume;
static unsigned char g_gtmain_west_sfx_volume[0x2];
static unsigned char s_seg_495_1;
static unsigned char g_gtmain_arcade_2p_lap_index;
static unsigned char g_gtmain_arcade_replay_tag[0xa];
static unsigned char g_gtmain_sim_2p_lap_index[0x2];
static unsigned char g_gtmain_sim_replay_tag[0x4];
static unsigned char s_seg_499_1[0x6];
static unsigned char g_gtmain_p1_controller_config[0x2];
static unsigned char s_seg_500_1[0x27];
static unsigned char g_gtmain_p2_controller_config;
static unsigned char s_seg_501_1[0x38];
static unsigned char g_gtmain_save_data_checksum[0x10];
static unsigned char g_gtmain_session_settings;
static unsigned char g_gtmain_active_event_kind;
static unsigned char g_gtmain_active_stage_phase[0x2];
static unsigned char g_gtmain_active_series_or_license_class;
static unsigned char g_gtmain_active_round_or_license_test;
static unsigned char g_gtmain_player_car_entry[0x2];
static unsigned char g_gtmain_player_car_color;
static unsigned char g_gtmain_player_car_option_b3;
static unsigned char g_gtmain_player_car_option_b4;
static unsigned char g_gtmain_player_car_option_b5;
static unsigned char s_seg_512_1[0x4];
static unsigned char s_seg_512_2[0x56];
static unsigned char g_gtmain_p2_car_entry[0x2];
static unsigned char s_seg_513_1[0x64];
static unsigned char g_gtmain_race_bgm_shuffle_bag[0x4];
static unsigned char s_seg_514_1[0x1c];
static unsigned char g_gtmain_replay_primary_buf[0x4];
static unsigned char g_gtmain_replay_primary_lap_times[0x190];
static unsigned char g_gtmain_replay_primary_course_id[0xc];
static unsigned char g_gtmain_replay_primary_car_id[0x4];
static unsigned char s_seg_518_1[0x5d];
static unsigned char g_gtmain_replay_primary_physics_opt;
static unsigned char s_seg_519_1[0x2];
static unsigned char s_seg_519_2[0x60];
static unsigned char g_gtmain_replay_primary_series_class;
static unsigned char g_gtmain_replay_primary_test_subindex;
static unsigned char s_seg_521_1[0x2];
static unsigned char s_seg_521_2[0x4];
static unsigned char s_seg_521_3[0xc4];
static unsigned char g_gtmain_replay_primary_session_cat;
static unsigned char g_gtmain_replay_primary_event_kind;
static unsigned char g_gtmain_replay_primary_stage_subkind[0x2];
static unsigned char s_seg_524_1;
static unsigned char g_gtmain_replay_primary_spec_param;
static unsigned char s_seg_525_1[0x2];
static unsigned char s_seg_525_2[0x4];
static unsigned char g_gtmain_replay_primary_input_stream[0x2018];
static unsigned char g_gtmain_replay_ghost_buf[0x1a0];
static unsigned char g_gtmain_replay_ghost_car_flags[0x4];
static unsigned char g_gtmain_replay_ghost_car_spec[0x4];
static unsigned char s_seg_529_1[0x188];
static unsigned char g_gtmain_replay_ghost_header_tail[0x6];
static unsigned char g_gtmain_replay_ghost_valid_count[0x2];
static unsigned char s_seg_531_1[0x4];
static unsigned char g_gtmain_replay_ghost_input_stream[0x4];
static unsigned char s_seg_532_1[0x2014];
static unsigned char g_gtmain_player_name_entry_buf[0x4];
static unsigned char s_seg_533_1[0x50];
static unsigned char g_gtmain_eu_sky_resource_buf[0x7000];
static unsigned char g_gtmain_car_param_db_buf[0xe];
static unsigned char g_gtmain_car_param_db_count_base[0x2];
static unsigned char g_gtmain_car_param_db_section_offsets[0x8];
static unsigned char g_gtmain_car_param_db_payload_base[0x117e8];
static unsigned char g_gtmain_mc_replay_block_map[0x200];
static unsigned char g_gtmain_mc_replay_contents_buf[0x9c600];
static unsigned char g_gtmain_car_staging_buf_0[0x6000];
static unsigned char g_gtmain_car_staging_buf_1[0x6000];
static unsigned char g_gtmain_car_staging_buf_2[0xc000];
static unsigned char g_gtmain_eu_license_desc_table;
static unsigned char g_gtmain_license_desc_text_base;
static unsigned char s_seg_545_1[0x2];
static unsigned char s_seg_545_2[0x4];
static unsigned char s_seg_545_3[0x8];
static unsigned char g_gtmain_license_desc_a_offsets[0x10];
static unsigned char g_gtmain_license_desc_ia_offsets[0xbfe0];
static unsigned char g_gtos_ot_double_buf[0x10];
static unsigned char g_gtmain_hud_total_record_str[0x10];
static unsigned char g_gtmain_hud_fastest_lap_str[0x10];
static unsigned char g_gtmain_course_fog_lut[0x20c0];
static unsigned char g_gtmain_race_ot_buf_0[0x7f10];
static unsigned char g_gtos_gpu_pkt_pool0[0x410];
static unsigned char g_gtmain_race_ot_buf_1[0x8320];
static unsigned char g_gtmain_race_prim_pool_0[0x78d0];
static unsigned char g_gtos_gpu_pkt_pool1[0x10000];
static unsigned char g_gtos_mc_save_area[0x4];
static unsigned char g_gtmain_time_records_table_ptr[0x4];
static unsigned char s_seg_558_1[0x6];
static unsigned char g_gtmain_eu_result_lap_color_index[0x2];
static unsigned char s_seg_559_1[0x38];
static unsigned char g_gtmain_prize_credit_color_index[0x3fb8];
static unsigned char g_gtmain_license_result_tim_buf[0xe];
static unsigned char g_gtmain_prize_tim_frame_count[0x2];
static unsigned char s_seg_562_1[0x4720];
static unsigned char g_gtmain_race_prim_pool_1[0x168d0];
static unsigned char g_gtos_mc_op_ctx[0x8];
static unsigned char g_gtmain_mc_file_category;
static unsigned char g_gtmain_mc_load_mode_flag;
static unsigned char s_seg_566_1[0x2];
static unsigned char s_seg_566_2[0x4];
static unsigned char s_seg_566_3[0x42];
static unsigned char s_g_gtmain_mc_replay_size_field_work[0x2];
static unsigned char s_seg_567_1[0x4];
static unsigned char g_gtmain_mc_replay_submode;
static unsigned char g_gtmain_mc_replay_session_cat;
static unsigned char s_seg_569_1;
static unsigned char g_gtmain_mc_replay_course_id;
static unsigned char s_seg_570_1[0x4];
static unsigned char gt_g_gtmain_mc_replay_total_time[0x4];
static unsigned char g_gtmain_mc_replay_event_kind;
static unsigned char g_gtmain_mc_choice_allow_cancel;
static unsigned char s_seg_573_1[0x2];
static unsigned char s_seg_573_2[0x444];
static unsigned char g_gtmain_mc_screen_draw_cb[0x4];
static unsigned char s_seg_574_1[0xb50];
static unsigned char g_gtmain_quick_menu_state[0x2];
static unsigned char g_gtmain_quick_menu_car_yaw[0x2];
static unsigned char g_gtmain_license_award_status[0x2];
static unsigned char s_seg_577_1;
static unsigned char g_gtmain_license_current_test_idx;
static unsigned char s_seg_578_1[0x3];
static unsigned char g_gtmain_license_next_test_idx;
static unsigned char g_gtmain_license_unlocked_count;
static unsigned char g_gtmain_quick_menu_show_car_flag;
static unsigned char g_gtmain_quick_menu_next_session_flag;
static unsigned char g_gtmain_quick_menu_kind;
static unsigned char g_gtmain_records_selected_course[0x1c];
static unsigned char g_gtmain_title_anim_blink_parity[0x2];
static unsigned char g_gtmain_title_anim_countdown[0x2];
static unsigned char s_seg_586_1[0xc4];
static unsigned char g_gtmain_license_records_group_ptr[0x4];
static unsigned char s_seg_587_1[0xf08];
static unsigned char g_gtmain_kanji_glyph_cache[0x830];
static unsigned char g_gtmain_shared_kanji_cache_end[0x6f04];
static unsigned char __CTOR_LIST__[0x4];
static unsigned char s_seg_590_1[0x4];
static unsigned char g_crt_ctor_list_tail_slot[0x4];
static unsigned char __DTOR_LIST__[0x4];
static unsigned char StMode[0x4];

asm(
    "\t.globl\t_que\n"
    "\t.globl\t_spu_RQ\n"
    "\t.globl\tg_gtmain_champ_session_flag\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\n"
    "\t.globl\treplay_mode\n"
    "\t.globl\tg_gtmain_eu_replay_flag\ng_gtmain_eu_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_us_replay_flag\ng_gtmain_us_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\n"
    "\t.globl\tstart_countdown_frames\n"
    "\t.globl\tg_gtmain_eu_countdown_frames\ng_gtmain_eu_countdown_frames = start_countdown_frames\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\n"
    "\t.globl\tframe_rate_mode\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\n"
    "\t.globl\tg_gtmain_split_screen_flag\n"
    "\t.globl\tg_gtmain_p1_controller_port\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\n"
    "\t.globl\tg_gtmain_race_lap_limit\n"
    "\t.globl\tg_gtmain_champ_overall_place\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_eu_ot_cur_prio2_hud\ng_gtmain_eu_ot_cur_prio2_hud = g_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\n"
    "\t.globl\tg_gtmain_pit_menu_variant\n"
    "\t.globl\tnext_exe\n"
    "\t.globl\tg_gtmain_eu_cfg_car_count\n"
    "\t.globl\tg_gtmain_configured_car_count\ng_gtmain_configured_car_count = g_gtmain_eu_cfg_car_count\n"
    "\t.globl\tcurrent_course\n"
    "\t.globl\tg_gtmain_course_ranking_idx\n"
    "\t.globl\tg_gtmain_default_grid_size\n"
    "\t.globl\tg_gtmain_eu_race_bgm_track\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\ng_gtmain_race_bgm_track_id = g_gtmain_eu_race_bgm_track\n"
    "\t.globl\tg_gtmain_session_exit_code\n"
    "\t.globl\tg_gtmain_active_xa_track_id\n"
    "\t.globl\tg_gtmain_prestart_gear_select\n"
    "\t.globl\tg_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_eu_player_car_id\ng_gtmain_eu_player_car_id = g_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_p2_car_id\n"
    "\t.globl\tg_gtmain_mirror_render_enable\n"
    "\t.globl\tg_gtmain_p2_controller_port\n"
    "\t.globl\tg_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_us_race_finished_flag\ng_gtmain_us_race_finished_flag = g_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\n"
    "\t.globl\tg_gtmain_player_finish_rank\n"
    "\t.globl\tg_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_eu_finish_phase\ng_gtmain_eu_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_us_finish_phase\ng_gtmain_us_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_eu_pause_active\ng_gtmain_eu_pause_active = g_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_xa_music_playing\n"
    "\t.globl\tg_gtmain_finish_phase_timer\n"
    "\t.globl\tdemo_replay\n"
    "\t.globl\tstart_countdown_seconds\n"
    "\t.globl\tg_gtmain_eu_countdown_secs\ng_gtmain_eu_countdown_secs = start_countdown_seconds\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\n"
    "\t.globl\tcamera_event\n"
    "\t.globl\tg_gtmain_p1_camera_state\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\n"
    "\t.globl\tg_gtmain_p2_camera_state\n"
    "\t.globl\tg_gtmain_active_camera_ptr\n"
    "\t.globl\tg_gtmain_race_rng_seed\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\n"
    "\t.globl\tg_gtmain_grid_order_map\n"
    "\t.globl\tg_gtmain_total_entrant_slots\n"
    "\t.globl\tg_gtmain_race_entries\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\n"
    "\t.globl\tg_gtmain_car_image_entries\n"
    "\t.globl\tg_gtmain_entry1_car_id\n"
    "\t.globl\tg_gtmain_entry1_car_color\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\n"
    "\t.globl\tg_gtmain_champ_points\n"
    "\t.globl\tg_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_eu_car_slots\ng_gtmain_eu_car_slots = g_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_slot_66\n"
    "\t.globl\tg_gtmain_car0_finish_time\n"
    "\t.globl\tg_gtmain_car0_finish_place\n"
    "\t.globl\tg_gtmain_car0_phys_state\n"
    "\t.globl\tg_gtmain_car0_lap_count\n"
    "\t.globl\tg_gtmain_car0_odometer\n"
    "\t.globl\tg_gtmain_car0_pose\n"
    "\t.globl\tg_gtmain_car0_model_id\n"
    "\t.globl\tg_gtmain_car0_model_ptr\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\n"
    "\t.globl\tg_gtmain_player_car_records\n"
    "\t.globl\tg_gtmain_car0_wear_factor\n"
    "\t.globl\tg_gtmain_car0_trans_mode\n"
    "\t.globl\tg_gtmain_p2_car_record\n"
    "\t.globl\tg_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_eu_car_specs\ng_gtmain_eu_car_specs = g_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_car1_spec\n"
    "\t.globl\tg_gtmain_event_setup_backup\n"
    "\t.globl\tg_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_eu_active_car_count\ng_gtmain_eu_active_car_count = g_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\n"
    "\t.globl\tg_gtmain_course_data_ptr\n"
    "\t.globl\tg_gtmain_arcade_target_time\n"
    "\t.globl\tg_gtmain_p1_pad_state\n"
    "\t.globl\tg_gtmain_p1_pad_held\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\n"
    "\t.globl\tg_gtmain_aux_pad_state\n"
    "\t.globl\tg_gtmain_p2_pad_state\n"
    "\t.globl\tg_gtmain_license_title_buf\n"
    "\t.globl\tg_gtmain_loc_string_block\n"
    "\t.globl\tg_gtmain_locale_text_bank_off_on\ng_gtmain_locale_text_bank_off_on = g_gtmain_loc_string_block\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\n"
    "\t.globl\tg_gtmain_eu_mc_opt0_choice_a\n"
    "\t.globl\tg_gtmain_eu_mc_opt0_choice_b\n"
    "\t.globl\tg_gtmain_eu_mc_opt1_choice_a\n"
    "\t.globl\tg_gtmain_eu_mc_opt1_choice_b\n"
    "\t.globl\tg_gtmain_eu_mc_opt2_choice_a\n"
    "\t.globl\tg_gtmain_eu_mc_opt3_choice_b\n"
    "\t.globl\tg_gtmain_eu_mc_prompt0_line_a\n"
    "\t.globl\tg_gtmain_eu_mc_prompt0_line_b\n"
    "\t.globl\tg_gtmain_eu_mc_str_choose_other_slot\n"
    "\t.globl\tg_gtmain_eu_mc_str_format\n"
    "\t.globl\tg_gtmain_eu_mc_str_save_again\n"
    "\t.globl\tg_gtmain_eu_mc_str_cancel\n"
    "\t.globl\tg_gtmain_eu_mc_str_load\n"
    "\t.globl\tg_gtmain_eu_mc_str_load_again\n"
    "\t.globl\tg_gtmain_eu_mc_str_complete\n"
    "\t.globl\tg_gtmain_eu_mc_str_try_again\n"
    "\t.globl\tg_gtmain_eu_mc_str_overwrite\n"
    "\t.globl\tk_osk_end_key_str\n"
    "\t.globl\tarcade_race_type_text\n"
    "\t.globl\tg_gtmain_str_results_title\n"
    "\t.globl\tg_gtmain_str_enter_your_name\n"
    "\t.globl\tg_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_str_total_time_2\ng_gtmain_str_total_time_2 = g_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_eu_str_lap_caption\n"
    "\t.globl\tg_gtmain_eu_str_new_record_caption\n"
    "\t.globl\tg_gtmain_str_menu_start\n"
    "\t.globl\tg_gtmain_str_menu_records\n"
    "\t.globl\tg_rpl_lbl_4\n"
    "\t.globl\tg_gtmain_str_no_entry\n"
    "\t.globl\tg_gtmain_str_press_any_button\n"
    "\t.globl\tg_gtmain_eu_str_press_any_button\ng_gtmain_eu_str_press_any_button = g_gtmain_str_press_any_button\n"
    "\t.globl\tg_gtmain_str_congratulations\n"
    "\t.globl\tg_gtmain_str_total_credits\n"
    "\t.globl\tg_gtmain_str_pole_position\n"
    "\t.globl\tg_gtmain_eu_str_challenge_400m\n"
    "\t.globl\tg_gtmain_eu_str_challenge_1000m\n"
    "\t.globl\tg_gtmain_eu_str_challenge_max_speed\n"
    "\t.globl\tg_gtmain_fmt_speed_kmh\n"
    "\t.globl\tg_gtmain_str_tune_transmission\n"
    "\t.globl\tg_gtmain_str_tune_at\n"
    "\t.globl\tg_gtmain_str_tune_mt\n"
    "\t.globl\tg_gtmain_str_start_qualify_prompt\n"
    "\t.globl\tg_gtmain_str_pit_choice_yes\n"
    "\t.globl\tg_gtmain_str_pit_choice_no\n"
    "\t.globl\tg_gtmain_str_skip_qualify_prompt\n"
    "\t.globl\tg_gtmain_unit_power_ps\n"
    "\t.globl\tg_gtmain_unit_rpm_upper\n"
    "\t.globl\tg_gtmain_str_challenge_max_speed_or_eu_rpm\ng_gtmain_str_challenge_max_speed_or_eu_rpm = g_gtmain_unit_rpm_upper\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\n"
    "\t.globl\tk_gt_tune_group_suspension\n"
    "\t.globl\tk_gt_tune_group_engine\n"
    "\t.globl\tk_gt_tune_group_drivetrain\n"
    "\t.globl\tk_gt_tune_group_aspiration\n"
    "\t.globl\tg_gtmain_str_setup_front\n"
    "\t.globl\tg_gtmain_str_setup_rear\n"
    "\t.globl\tk_gt_tune_lbl_tires\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\n"
    "\t.globl\tk_gt_tune_lbl_computer\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\n"
    "\t.globl\tk_gt_tune_lbl_clutch\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\n"
    "\t.globl\tg_gtmain_str_ordinal_1st_base\n"
    "\t.globl\tg_gear_label_1\n"
    "\t.globl\tg_gear_label_2\n"
    "\t.globl\tg_gear_label_3\n"
    "\t.globl\tg_gear_label_4\n"
    "\t.globl\tg_gear_label_5\n"
    "\t.globl\tg_gear_label_6\n"
    "\t.globl\tg_gtmain_str_setup_boost\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\n"
    "\t.globl\tk_gt_tune_lbl_normal\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\n"
    "\t.globl\tk_gt_tune_lbl_racing\n"
    "\t.globl\tk_gt_tune_lbl_sports\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\n"
    "\t.globl\tk_gt_tune_lbl_soft\n"
    "\t.globl\tk_gt_tune_lbl_medium\n"
    "\t.globl\tk_gt_tune_lbl_hard\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\n"
    "\t.globl\tk_gt_tune_lbl_spec1\n"
    "\t.globl\tk_gt_tune_lbl_spec2\n"
    "\t.globl\tk_gt_tune_lbl_spec3\n"
    "\t.globl\tk_gt_tune_lbl_spec4\n"
    "\t.globl\tk_gt_tune_lbl_stage1\n"
    "\t.globl\tk_gt_tune_lbl_stage2\n"
    "\t.globl\tk_gt_tune_lbl_stage3\n"
    "\t.globl\tk_gt_tune_lbl_close\n"
    "\t.globl\tk_gt_tune_lbl_super_close\n"
    "\t.globl\tk_gt_tune_lbl_single\n"
    "\t.globl\tk_gt_tune_lbl_twin\n"
    "\t.globl\tk_gt_tune_lbl_triple\n"
    "\t.globl\tk_gt_tune_lbl_carbon\n"
    "\t.globl\tk_gtmain_mc_save_game_label\n"
    "\t.globl\tk_gtmain_mc_load_game_label\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\n"
    "\t.globl\tk_gtmain_replay_list_str_ok\n"
    "\t.globl\tk_gtmain_replay_str_time_attack\n"
    "\t.globl\tk_gtmain_replay_str_0_400m\n"
    "\t.globl\tk_gtmain_replay_str_0_1000m\n"
    "\t.globl\tk_gtmain_replay_str_max_speed\n"
    "\t.globl\tg_gtmain_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_test_course\nk_gtmain_replay_str_test_course = g_gtmain_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_license\n"
    "\t.globl\tk_gtmain_replay_fmt_license_b\n"
    "\t.globl\tk_gtmain_replay_fmt_license_a\n"
    "\t.globl\tk_gtmain_replay_fmt_license_ia\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_mc_act_8\n"
    "\t.globl\tg_mc_act_1\n"
    "\t.globl\tg_mc_act_2\n"
    "\t.globl\tg_mc_act_4\n"
    "\t.globl\tg_mc_act_3\n"
    "\t.globl\tg_mc_act_5\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\n"
    "\t.globl\tk_gtos_replay_delete_prompt\n"
    "\t.globl\tg_gtmain_str_mc_need_sector_fmt\n"
    "\t.globl\tg_gtmain_str_mc_sector_free_fmt\n"
    "\t.globl\tk_gtmain_replay_str_sector_unit\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\n"
    "\t.globl\tg_gtmain_str_cup_spot_race\n"
    "\t.globl\tg_gtmain_str_cup_sunday\n"
    "\t.globl\tg_gtmain_str_cup_clubman\n"
    "\t.globl\tg_gtmain_str_cup_gt\n"
    "\t.globl\tg_gtmain_str_cup_gt_i\n"
    "\t.globl\tg_gtmain_str_cup_normal_car\n"
    "\t.globl\tg_gtmain_str_cup_tuned_car\n"
    "\t.globl\tg_gtmain_str_cup_light_weight\n"
    "\t.globl\tg_gtmain_str_cup_ff\n"
    "\t.globl\tg_gtmain_str_cup_fr\n"
    "\t.globl\tg_gtmain_str_cup_4wd\n"
    "\t.globl\tg_gtmain_str_cup_mega\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_us\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_uk\n"
    "\t.globl\tg_gtmain_str_cup_us_vs_uk\n"
    "\t.globl\tg_gtmain_str_cup_g_valley_300\n"
    "\t.globl\tg_gtmain_str_cup_all_night_1\n"
    "\t.globl\tg_gtmain_str_cup_all_night_2\n"
    "\t.globl\tg_gtmain_str_menu_ghost\n"
    "\t.globl\tg_gtmain_eu_hud_locale_text_bank\n"
    "\t.globl\tk_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_eu_str_license_at\ng_gtmain_eu_str_license_at = k_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_str_pause_continue\n"
    "\t.globl\tg_gtmain_str_hud_fastest_lap\n"
    "\t.globl\tg_gtmain_str_pause_ghost\n"
    "\t.globl\tg_gtmain_eu_str_goal_time\n"
    "\t.globl\tk_gtmain_hud_lap_label\n"
    "\t.globl\tg_gtmain_str_hud_lap_time\n"
    "\t.globl\tg_gtmain_str_license_prefix\n"
    "\t.globl\tg_gtmain_eu_str_license_test\n"
    "\t.globl\tg_gtmain_jp_license_exam_label\ng_gtmain_jp_license_exam_label = g_gtmain_eu_str_license_test\n"
    "\t.globl\tg_gtmain_eu_str_loading\n"
    "\t.globl\tk_gtmain_hud_mt_label\n"
    "\t.globl\tg_gtmain_hud_pause_str_pad\ng_gtmain_hud_pause_str_pad = s_slot_268\n"
    "\t.globl\tg_gtmain_str_pause_pit_in\n"
    "\t.globl\tg_gtmain_replay_label\n"
    "\t.globl\tg_gtmain_str_pause_skip_qualify\n"
    "\t.globl\tg_gtmain_str_pause_start_finals\n"
    "\t.globl\tg_gtmain_str_pause_start_qualify\n"
    "\t.globl\tsession_text\n"
    "\t.globl\tg_gtmain_str_hud_total_record\n"
    "\t.globl\ttotal_time_label\n"
    "\t.globl\tg_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_eu_speed_test_max_speed\ng_gtmain_eu_speed_test_max_speed = g_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\n"
    "\t.globl\tg_gtmain_best_total_record_ms\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\n"
    "\t.globl\tg_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_eu_speed_test_goal_time\ng_gtmain_eu_speed_test_goal_time = g_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\n"
    "\t.globl\tg_gtmain_new_total_record_flag\n"
    "\t.globl\ttotal_time_ms\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\n"
    "\t.globl\tg_gtmain_eu_menu_root_state\ng_gtmain_eu_menu_root_state = g_gtmain_menu_root_ctx\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\n"
    "\t.globl\tg_gtmain_pit_dialog_width\n"
    "\t.globl\tg_gtmain_pit_dialog_height\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\n"
    "\t.globl\tg_gtmain_pitmenu_locale_text_bank\n"
    "\t.globl\tg_gtmain_str_tune_file_title\n"
    "\t.globl\tg_gtmain_str_tune_setup_title\n"
    "\t.globl\tg_gtmain_str_tune_change_parts_title\n"
    "\t.globl\tk_gt_tune_title_stabilizer\n"
    "\t.globl\tk_gt_tune_title_brake_balance\n"
    "\t.globl\tk_gt_tune_title_tires\n"
    "\t.globl\tk_gt_tune_title_brake_type\n"
    "\t.globl\tk_gt_tune_title_suspension_type\n"
    "\t.globl\tk_gt_tune_title_computer\n"
    "\t.globl\tk_gt_tune_title_turbine_type\n"
    "\t.globl\tk_gt_tune_title_na_tuning\n"
    "\t.globl\tk_gt_tune_title_gear_type\n"
    "\t.globl\tk_gt_tune_title_flywheel\n"
    "\t.globl\tk_gt_tune_title_clutch\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\n"
    "\t.globl\tk_gt_tune_title_muffler\n"
    "\t.globl\tk_gt_tune_title_intercooler\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\n"
    "\t.globl\tk_gt_tune_desc_default_parts\n"
    "\t.globl\tg_gtmain_eu_str_change_parts_help\n"
    "\t.globl\tg_gtmain_eu_str_tune_setup_help\n"
    "\t.globl\tk_gt_tune_cur_tires\n"
    "\t.globl\tk_gt_tune_cur_brake_type\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\n"
    "\t.globl\tk_gt_tune_cur_computer\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\n"
    "\t.globl\tk_gt_tune_cur_gear_type\n"
    "\t.globl\tk_gt_tune_cur_flywheel\n"
    "\t.globl\tk_gt_tune_cur_clutch\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\n"
    "\t.globl\tk_gt_tune_cur_muffler\n"
    "\t.globl\tk_gt_tune_cur_intercooler\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\n"
    "\t.globl\tg_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_tune_active_slot_index\ng_gtmain_tune_active_slot_index = g_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_pit_menu_status\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = g_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_tune_car_setup_ptr\ng_gtmain_tune_car_setup_ptr = g_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_tune_car_parts_ptr\ng_gtmain_tune_car_parts_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\ng_gtmain_tune_car_record_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtmain_eu_default_parts_buf\ng_gtmain_eu_default_parts_buf = g_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtmain_tune_group1_mask\n"
    "\t.globl\tg_gtmain_tune_group2_mask\n"
    "\t.globl\tg_gtmain_tune_group3_mask\n"
    "\t.globl\tg_gtmain_tuning_active_flag\n"
    "\t.globl\tarcade_distance_text\n"
    "\t.globl\tg_rpl_title\n"
    "\t.globl\tg_rpl_lbl_3\n"
    "\t.globl\tg_rpl_lbl_0\n"
    "\t.globl\tg_rpl_lbl_1\n"
    "\t.globl\tg_rpl_lbl_2\n"
    "\t.globl\tg_rpl_desc_0\n"
    "\t.globl\tg_rpl_desc_1\n"
    "\t.globl\tg_rpl_desc_2\n"
    "\t.globl\tg_rpl_desc_4\n"
    "\t.globl\tg_rpl_desc_3\n"
    "\t.globl\tarcade_theater_title\n"
    "\t.globl\tarcade_bonus_caption\n"
    "\t.globl\tarcade_course_text\n"
    "\t.globl\tarcade_machine_cards\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\n"
    "\t.globl\tframe_rate\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\n"
    "\t.globl\tg_gtmain_race_ctrl_state\n"
    "\t.globl\tg_gtmain_aero_drag_curve\n"
    "\t.globl\tg_gtmain_coll_buf_idx\n"
    "\t.globl\tg_gtmain_coll_contact_edge\n"
    "\t.globl\tg_gtmain_coll_contact_face\n"
    "\t.globl\tg_gtmain_coll_local_corners\n"
    "\t.globl\tg_gtmain_coll_corner_valid\n"
    "\t.globl\tg_gtmain_coll_toi_frac\n"
    "\t.globl\tg_gtmain_cars_by_rank\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_gtmain_disp_state\n"
    "\t.globl\tg_gtmain_back_buffer_idx\n"
    "\t.globl\tg_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = g_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\n"
    "\t.globl\tg_gtmain_video_rate_div\n"
    "\t.globl\tg_gtmain_camera_view_basis\n"
    "\t.globl\tg_gtmain_font_state\n"
    "\t.globl\tg_gtmain_font_base_tpage\n"
    "\t.globl\tg_gtmain_font_color_cmd\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\n"
    "\t.globl\tg_gtmain_font_gpu_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtmain_font_ot_ptr\n"
    "\t.globl\tg_gtmain_font_active_tpage\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtmain_eu_font_glyph_spacing\n"
    "\t.globl\tg_gtmain_us_font_glyph_spacing\ng_gtmain_us_font_glyph_spacing = g_gtmain_eu_font_glyph_spacing\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\n"
    "\t.globl\tg_gtmain_loop_total_ticks\n"
    "\t.globl\tg_gtmain_active_loop_desc\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\n"
    "\t.globl\tg_gtmain_xa_cur_sector\n"
    "\t.globl\tg_gtmain_xa_sector_mask\n"
    "\t.globl\tg_gtmain_xa_start_sector\n"
    "\t.globl\tg_gtmain_xa_end_sector\n"
    "\t.globl\tg_gtmain_xa_cd_mode\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtmain_cd_last_status\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\n"
    "\t.globl\tg_gtmain_car_loader_file_id\n"
    "\t.globl\tg_gtmain_car_loader_offset\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_gtmain_cd_toc_table\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtmain_iso_path_buf\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\n"
    "\t.globl\tg_gtmain_cd_read_lba\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\n"
    "\t.globl\tg_gtmain_mc_event_handles\n"
    "\t.globl\tg_gtmain_eu_mc_vsync_cb\n"
    "\t.globl\tg_gtmain_mc_done_callback\ng_gtmain_mc_done_callback = g_gtmain_eu_mc_vsync_cb\n"
    "\t.globl\tg_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_eu_vsync_tick_count\ng_gtmain_eu_vsync_tick_count = g_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\n"
    "\t.globl\tg_gtmain_pad_driver_state\n"
    "\t.globl\tg_gtmain_pad_dma_buf\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\tg_system_dat_buf\n"
    "\t.globl\tg_gtmain_sysdat_course_count\n"
    "\t.globl\tg_gtmain_sysdat_car_count\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\n"
    "\t.globl\tg_gtmain_sysdat_course_info\n"
    "\t.globl\tg_gtmain_sysdat_course_names\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\n"
    "\t.globl\tg_gtmain_sysdat_car_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\n"
    "\t.globl\t_startTime\n"
    "\t.globl\t_waitTime\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\n"
    "\t.globl\tg_gtmain_eu_language_index\n"
    "\t.globl\tg_gtmain_save_data_buf\n"
    "\t.globl\tg_gtmain_player_credits\n"
    "\t.globl\tg_gtmain_game_day_counter\n"
    "\t.globl\tg_gtmain_garage_header\n"
    "\t.globl\tg_gtmain_garage_record_store\n"
    "\t.globl\tg_gtmain_owned_parts_table\n"
    "\t.globl\tg_gtmain_license_progress\n"
    "\t.globl\tg_gtmain_license_record_names\n"
    "\t.globl\tg_gtmain_course_time_records_primary\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\n"
    "\t.globl\tspeed_test_400m_records\n"
    "\t.globl\tspeed_test_1000m_records\n"
    "\t.globl\tspeed_test_max_speed_records\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\n"
    "\t.globl\tg_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_us_session_options_block\ng_gtmain_us_session_options_block = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_eu_session_camera_setting\ng_gtmain_eu_session_camera_setting = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\n"
    "\t.globl\tg_gtmain_west_camera_preset\n"
    "\t.globl\tg_gtmain_default_camera_preset\ng_gtmain_default_camera_preset = g_gtmain_west_camera_preset\n"
    "\t.globl\tg_gtmain_driving_option_flag\n"
    "\t.globl\tg_gtmain_eu_speed_unit_flag\n"
    "\t.globl\tg_gtmain_ghost_visibility_flag\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\n"
    "\t.globl\tg_gtmain_west_bgm_volume\n"
    "\t.globl\tg_gtmain_bgm_music_setting\ng_gtmain_bgm_music_setting = g_gtmain_west_bgm_volume\n"
    "\t.globl\tg_gtmain_west_sfx_volume\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\ng_gtmain_sfx_volume_setting = g_gtmain_west_sfx_volume\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\n"
    "\t.globl\tg_gtmain_sim_replay_tag\n"
    "\t.globl\tg_gtmain_p1_controller_config\n"
    "\t.globl\tg_gtmain_p2_controller_config\n"
    "\t.globl\tg_gtmain_save_data_checksum\n"
    "\t.globl\tg_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_eu_session_settings\ng_gtmain_eu_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_eu_active_event_kind\ng_gtmain_eu_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_us_active_event_kind\ng_gtmain_us_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_eu_active_stage_phase\ng_gtmain_eu_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_us_active_stage_phase\ng_gtmain_us_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\n"
    "\t.globl\tg_gtmain_player_car_entry\n"
    "\t.globl\tg_gtmain_player_car_color\n"
    "\t.globl\tg_gtmain_player_car_option_b3\n"
    "\t.globl\tg_gtmain_player_car_option_b4\n"
    "\t.globl\tg_gtmain_player_car_option_b5\n"
    "\t.globl\tg_gtmain_p2_car_entry\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\n"
    "\t.globl\tg_gtmain_replay_primary_buf\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\n"
    "\t.globl\tg_gtmain_eu_sky_resource_buf\n"
    "\t.globl\tg_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\ng_gtos_eu_shared_scratch_buf = g_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\n"
    "\t.globl\tg_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_b_offsets\ng_gtmain_license_desc_b_offsets = g_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_text_base\n"
    "\t.globl\tg_gtmain_license_desc_a_offsets\n"
    "\t.globl\tg_gtmain_license_desc_ia_offsets\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\n"
    "\t.globl\tg_gtmain_course_fog_lut\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtmain_eu_load_scratch_buf\ng_gtmain_eu_load_scratch_buf = g_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_eu_menu_work_area\ng_gtmain_eu_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_us_menu_work_area\ng_gtmain_us_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\n"
    "\t.globl\tg_gtmain_eu_result_lap_color_index\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_eu_mc_screen_state\ng_gtmain_eu_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_eu_mc_screen_draw_cb\ng_gtmain_eu_mc_screen_draw_cb = g_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_quick_menu_state\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\n"
    "\t.globl\tg_gtmain_license_award_status\n"
    "\t.globl\tg_gtmain_license_current_test_idx\n"
    "\t.globl\tg_gtmain_license_next_test_idx\n"
    "\t.globl\tg_gtmain_license_unlocked_count\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\n"
    "\t.globl\tg_gtmain_quick_menu_kind\n"
    "\t.globl\tg_gtmain_records_selected_course\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\n"
    "\t.globl\tg_gtmain_title_anim_countdown\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = g_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\tg_crt_ctor_list_tail_slot\n"
    "\t.globl\t__DTOR_LIST__\n"
    "\t.globl\tStMode\n"
);
#else
static unsigned char g_crt_main_argc[0x4];
static unsigned char g_crt_main_argv[0x4];
static unsigned char s_seg_1_1[0xc];
static unsigned char _padFuncNextPort[0x4];
static unsigned char _padFuncGetTxd[0x4];
static unsigned char _padFuncPort2Info[0x4];
static unsigned char s_seg_4_1[0x4];
static unsigned char _que[0x4];
static unsigned char s_seg_5_1[0x17c];
static unsigned char _padFuncClrInfo[0x4];
static unsigned char _padFuncChkEng[0x4];
static unsigned char _padFuncPtr2Port[0x4];
static unsigned char _padFuncCurrLimit[0x4];
static unsigned char _spu_RQ[0x4];
static unsigned char s_seg_10_1[0x10];
static unsigned char _padFuncSendAuto[0xc];
static unsigned char g_gtmain_champ_session_flag[0x4];
static unsigned char s_seg_12_1[0xc];
static unsigned char g_gtmain_ot_node_prio1_overlay[0x4];
static unsigned char s_seg_13_1[0x14];
static unsigned char g_gtmain_ot_cur_prio1_overlay[0x4];
static unsigned char replay_mode[0x4];
static unsigned char g_gtmain_pit_menu_stage_flag[0x2];
static unsigned char start_countdown_frames[0x2];
static unsigned char g_gtmain_xa_play_loop_flag[0x4];
static unsigned char frame_rate_mode[0x4];
static unsigned char g_gtmain_arcade_class_idx[0x4];
static unsigned char g_gtmain_ot_node_prio5_world[0x4];
static unsigned char s_seg_21_1[0x14];
static unsigned char g_gtmain_ot_cur_prio5_world[0x4];
static unsigned char g_gtmain_split_screen_flag[0x8];
static unsigned char g_gtmain_p1_controller_port[0x4];
static unsigned char g_gtmain_saved_odometer_dist[0x4];
static unsigned char g_gtmain_race_lap_limit[0x2];
static unsigned char g_gtmain_champ_overall_place[0x2];
static unsigned char g_gtmain_ot_node_prio2_hud[0x4];
static unsigned char s_seg_28_1[0x14];
static unsigned char g_gtmain_ot_cur_prio2_hud[0x4];
static unsigned char s_seg_29_1[0x4];
static unsigned char g_gtmain_ot_node_prio4_mirror[0x4];
static unsigned char s_seg_30_1[0x14];
static unsigned char g_gtmain_ot_cur_prio4_mirror[0x4];
static unsigned char g_gtmain_pit_menu_variant[0x4];
static unsigned char next_exe[0x4];
static unsigned char g_gtmain_configured_car_count[0x28];
static unsigned char current_course;
static unsigned char g_gtmain_course_ranking_idx;
static unsigned char g_gtmain_default_grid_size;
static unsigned char g_gtmain_race_bgm_track_id;
static unsigned char g_gtmain_session_exit_code;
static unsigned char g_gtmain_active_xa_track_id;
static unsigned char g_gtmain_prestart_gear_select[0x2];
static unsigned char g_gtmain_player_car_ids[0x2];
static unsigned char g_gtmain_p2_car_id[0x2];
static unsigned char g_gtmain_mirror_render_enable;
static unsigned char g_gtmain_p2_controller_port;
static unsigned char s_seg_45_1[0x2];
static unsigned char s_seg_45_2[0x4];
static unsigned char g_gtmain_player_car_slot_meta[0x2];
static unsigned char g_gtmain_player_finish_rank[0x2];
static unsigned char s_seg_47_1[0x2];
static unsigned char g_gtmain_finish_phase[0x2];
static unsigned char g_gtmain_pause_active;
static unsigned char g_gtmain_xa_music_playing;
static unsigned char g_gtmain_finish_phase_timer[0x2];
static unsigned char s_seg_51_1[0x2];
static unsigned char start_countdown_seconds[0x2];
static unsigned char g_gtmain_ot_node_prio6_bg[0x4];
static unsigned char s_seg_53_1[0x14];
static unsigned char g_gtmain_ot_cur_prio6_bg[0x4];
static unsigned char s_seg_54_1[0x4];
static unsigned char camera_event[0x4];
static unsigned char s_seg_55_1[0xc];
static unsigned char g_gtmain_p1_camera_state[0x4];
static unsigned char s_seg_56_1[0xf4];
static unsigned char g_gtmain_p1_camera_hud_hide[0x4];
static unsigned char s_seg_57_1[0x18];
static unsigned char g_gtmain_p2_camera_state[0x114];
static unsigned char g_gtmain_active_camera_ptr[0x4];
static unsigned char s_seg_59_1[0x4];
static unsigned char g_gtmain_race_rng_seed[0x4];
static unsigned char s_seg_60_1[0xa];
static unsigned char g_gtmain_ai_car_packed_base[0x2];
static unsigned char g_gtmain_ai_car_packed_ids[0x4];
static unsigned char s_seg_62_1[0xc];
static unsigned char g_gtmain_grid_order_map[0x4];
static unsigned char s_seg_63_1[0x2];
static unsigned char g_gtmain_total_entrant_slots[0x2];
static unsigned char s_seg_64_1[0x4];
static unsigned char s_seg_64_2[0x4];
static unsigned char g_gtmain_race_entries[0x2];
static unsigned char s_seg_65_1;
static unsigned char g_gtmain_p1_entry_grid_slot;
static unsigned char g_gtmain_car_image_entries[0x48];
static unsigned char g_gtmain_entry1_car_id[0x2];
static unsigned char g_gtmain_entry1_car_color;
static unsigned char g_gtmain_entry1_grid_slot;
static unsigned char s_seg_70_1[0x4];
static unsigned char g_gtmain_entry1_model_ptr[0x17c];
static unsigned char g_gtmain_champ_points[0x4];
static unsigned char s_seg_72_1[0xc];
static unsigned char g_gtmain_car_slots[0x4];
static unsigned char s_seg_73_1[0x18];
static unsigned char s_slot_74[0x4];
static unsigned char g_gtmain_car0_finish_time[0x4];
static unsigned char g_gtmain_car0_finish_place[0x4];
static unsigned char g_gtmain_car0_phys_state[0x4];
static unsigned char s_seg_77_1[0x34];
static unsigned char g_gtmain_car0_lap_count[0x4];
static unsigned char s_seg_78_1[0x774];
static unsigned char g_gtmain_car0_odometer[0x4];
static unsigned char s_seg_79_1[0xd8];
static unsigned char g_gtmain_car0_pose[0x68];
static unsigned char g_gtmain_car0_model_id[0x4];
static unsigned char g_gtmain_car0_model_ptr[0x4];
static unsigned char s_seg_82_1[0x42c];
static unsigned char g_gtmain_car_slots_tail_bss[0x4];
static unsigned char s_seg_83_1[0x41ec];
static unsigned char g_gtmain_player_car_records[0x4];
static unsigned char s_seg_84_1[0x56];
static unsigned char g_gtmain_car0_wear_factor[0x2];
static unsigned char s_seg_85_1;
static unsigned char g_gtmain_car0_trans_mode;
static unsigned char s_seg_86_1[0x2];
static unsigned char g_gtmain_p2_car_record[0x4];
static unsigned char s_seg_87_1[0x5c];
static unsigned char g_gtmain_car_specs[0x4];
static unsigned char s_seg_88_1[0x17e];
static unsigned char g_gtmain_car1_spec[0x2];
static unsigned char s_seg_89_1[0x78c];
static unsigned char g_gtmain_event_setup_backup[0x4];
static unsigned char s_seg_90_1[0x42];
static unsigned char g_gtmain_active_car_count[0x2];
static unsigned char g_gtmain_track_nodes_ptr[0x4];
static unsigned char g_gtmain_course_ai_lines_ptr[0x4];
static unsigned char g_gtmain_course_data_ptr[0x4];
static unsigned char g_gtmain_arcade_target_time[0xc];
static unsigned char g_gtmain_p1_pad_state[0x4];
static unsigned char s_seg_96_1[0x2];
static unsigned char g_gtmain_p1_pad_held[0x2];
static unsigned char g_gtmain_p1_pad_pressed[0x4];
static unsigned char s_seg_98_1[0x54];
static unsigned char g_gtmain_aux_pad_state[0x4];
static unsigned char s_seg_99_1[0x5c];
static unsigned char g_gtmain_p2_pad_state[0x4];
static unsigned char s_seg_100_1[0x5c];
static unsigned char g_gtmain_session_max_speed[0x4];
static unsigned char g_gtmain_p1_battle_finish_time[0x4];
static unsigned char g_gtmain_best_lap_record_ms[0x4];
static unsigned char g_gtmain_best_total_record_ms[0x4];
static unsigned char g_gtmain_dist_checkpoint_times[0x4];
static unsigned char s_seg_105_1[0x10];
static unsigned char g_gtmain_p2_battle_finish_time[0xc];
static unsigned char g_gtmain_lap_times_ms[0x4];
static unsigned char s_seg_107_1[0x18c];
static unsigned char g_gtmain_new_best_lap_flag;
static unsigned char g_gtmain_new_total_record_flag;
static unsigned char s_seg_109_1[0x2];
static unsigned char total_time_ms[0x4];
static unsigned char g_gtos_active_menu_ctx[0x4];
static unsigned char s_seg_111_1[0x4];
static unsigned char g_gtmain_menu_root_ctx[0x4];
static unsigned char s_seg_112_1[0xfc];
static unsigned char g_gtmain_pit_dialog_open_flag[0x4];
static unsigned char s_seg_113_1[0x6];
static unsigned char g_gtmain_pit_dialog_width[0x2];
static unsigned char g_gtmain_pit_dialog_height[0x2];
static unsigned char g_gtmain_pit_dialog_margin_y[0x2];
static unsigned char g_gtmain_pit_dialog_row_step[0x2];
static unsigned char g_gtmain_pit_dialog_scroll_pos[0x2];
static unsigned char g_gtmain_pit_font_clut_a[0x2];
static unsigned char g_gtmain_pit_font_clut_b[0x2];
static unsigned char g_gtmain_tune_active_part_id[0x4];
static unsigned char g_gtmain_pit_menu_status[0x4];
static unsigned char g_gtos_replay_header_ptr[0x4];
static unsigned char g_gtmain_mc_replay_buf_ptr[0xc];
static unsigned char g_gtmain_kb_text_buffer[0x4];
static unsigned char s_seg_125_1[0x1c];
static unsigned char g_gtmain_tune_car_spec_ptr[0x4];
static unsigned char g_gtmain_tune_car_record_ptr[0x4];
static unsigned char g_gtmain_jp_owned_parts_ptr[0x4];
static unsigned char g_gtmain_tune_group0_mask;
static unsigned char g_gtmain_tune_group1_mask;
static unsigned char g_gtmain_tune_group2_mask;
static unsigned char g_gtmain_tune_group3_mask;
static unsigned char g_gtmain_tuning_active_flag[0x4];
static unsigned char s_seg_133_1[0x7c];
static unsigned char g_gtmain_jp_arcade_card_0[0x4];
static unsigned char s_seg_134_1[0xc];
static unsigned char g_gtmain_jp_arcade_card_1[0x4];
static unsigned char s_seg_135_1[0xc];
static unsigned char g_gtmain_jp_arcade_card_2[0x4];
static unsigned char s_seg_136_1[0xa0];
static unsigned char g_gtmain_phys_dt_fixed[0x4];
static unsigned char frame_rate[0x4];
static unsigned char g_gtmain_course_line_tbl_ptr[0x4];
static unsigned char g_gtmain_race_ctrl_state[0x4];
static unsigned char s_seg_140_1[0xc];
static unsigned char g_gtmain_aero_drag_curve[0x4];
static unsigned char s_seg_141_1[0xc];
static unsigned char g_gtmain_coll_buf_idx[0x4];
static unsigned char s_seg_142_1[0xc];
static unsigned char g_gtmain_coll_contact_edge[0x4];
static unsigned char s_seg_143_1[0x1c];
static unsigned char g_gtmain_coll_contact_face[0x4];
static unsigned char s_seg_144_1[0x1c];
static unsigned char g_gtmain_coll_local_corners[0x4];
static unsigned char s_seg_145_1[0x77c];
static unsigned char g_gtmain_coll_corner_valid[0x4];
static unsigned char s_seg_146_1[0xec];
static unsigned char g_gtmain_coll_toi_frac[0x4];
static unsigned char s_seg_147_1[0x3c];
static unsigned char g_gtmain_cars_by_rank[0x4];
static unsigned char s_seg_148_1[0x4];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x4];
static unsigned char s_seg_151_1[0x4];
static unsigned char g_gpu_pkt_bases[0x4];
static unsigned char s_seg_152_1[0x4];
static unsigned char g_gpu_pkt_buf_idx[0x4];
static unsigned char s_seg_153_1[0xc];
static unsigned char g_gtmain_disp_state[0x4];
static unsigned char s_seg_154_1[0xf4];
static unsigned char g_gtmain_back_buffer_idx[0x4];
static unsigned char g_gtmain_front_buffer_idx[0x4];
static unsigned char g_gtmain_disp_mask_state[0x4];
static unsigned char g_gtmain_video_rate_div[0xc];
static unsigned char g_gtmain_camera_view_basis[0x4];
static unsigned char s_seg_159_1[0xec];
static unsigned char g_gtmain_font_state[0x4];
static unsigned char s_seg_160_1[0x4];
static unsigned char g_gtmain_font_base_tpage[0x4];
static unsigned char g_gtmain_font_color_cmd[0x2];
static unsigned char g_gtmain_font_color_hi_bytes;
static unsigned char g_gtmain_font_gpu_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtmain_font_ot_ptr[0x4];
static unsigned char g_gtmain_font_active_tpage[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtmain_font_glyph_width[0x2];
static unsigned char g_gtmain_xa_cur_sector[0x4];
static unsigned char g_gtmain_xa_sector_mask[0x4];
static unsigned char g_gtmain_xa_start_sector[0x4];
static unsigned char g_gtmain_xa_end_sector[0x4];
static unsigned char g_gtmain_xa_cd_mode[0x4];
static unsigned char s_seg_175_1[0x4];
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtmain_cd_last_status[0x4];
static unsigned char s_seg_178_1[0x4];
static unsigned char g_gtmain_loop_vsync_cb[0x4];
static unsigned char g_gtmain_loop_total_ticks[0x4];
static unsigned char g_gtmain_active_loop_desc[0x4];
static unsigned char g_gtmain_loop_frame_ticks[0x4];
static unsigned char g_gtmain_car_loader_tex_limit[0x2];
static unsigned char g_gtmain_car_loader_pal_limit[0x2];
static unsigned char g_gtmain_car_loader_tex_slots[0x4];
static unsigned char g_gtmain_car_loader_entry_id[0x4];
static unsigned char g_gtmain_car_loader_file_id[0x4];
static unsigned char g_gtmain_car_loader_offset[0x4];
static unsigned char g_gtmain_car_loader_pal_slots[0x4];
static unsigned char g_ot_pool_state[0x4];
static unsigned char s_seg_190_1[0x1c];
static unsigned char g_gtmain_cd_toc_table[0x4];
static unsigned char s_seg_191_1[0xcc];
static unsigned char g_iso_sector_buf[0x4];
static unsigned char s_seg_192_1[0x7fc];
static unsigned char g_gtmain_iso_path_buf[0x4];
static unsigned char s_seg_193_1[0x78];
static unsigned char g_gtmain_cd_read_rem_bytes[0x4];
static unsigned char g_gtmain_cd_read_lba[0x4];
static unsigned char g_gtmain_cd_read_dst_ptr[0xc];
static unsigned char g_gtmain_mc_event_handles[0x4];
static unsigned char s_seg_197_1[0x1c];
static unsigned char g_gtmain_mc_done_callback[0x4];
static unsigned char s_seg_198_1[0x4];
static unsigned char g_gtmain_vsync_tick_count[0x4];
static unsigned char g_gtmain_vsync_aux_counter[0x4];
static unsigned char g_gtmain_pad_driver_state[0x4];
static unsigned char s_seg_201_1[0x5c];
static unsigned char g_gtmain_pad_dma_buf[0x4];
static unsigned char s_seg_202_1[0x7c];
static unsigned char g_pad_snapshot_buf[0x4];
static unsigned char s_seg_203_1[0x7c];
static unsigned char g_system_dat_buf[0x4];
static unsigned char s_seg_204_1[0x8];
static unsigned char g_gtmain_sysdat_course_count[0x2];
static unsigned char g_gtmain_sysdat_car_count[0x2];
static unsigned char s_seg_206_1[0x2];
static unsigned char g_gtmain_sysdat_xa_count[0x2];
static unsigned char s_seg_207_1[0x4];
static unsigned char g_gtmain_sysdat_course_keys[0x4];
static unsigned char g_gtmain_sysdat_course_info[0x4];
static unsigned char g_gtmain_sysdat_course_names[0x4];
static unsigned char g_gtmain_sysdat_car_codes[0x4];
static unsigned char g_gtmain_sysdat_car_colors[0x4];
static unsigned char g_gtmain_sysdat_car_names[0x8];
static unsigned char g_gtmain_sysdat_xa_names[0x4];
static unsigned char g_gtmain_sysdat_xa_tracks[0x4];
static unsigned char s_seg_215_1[0x3fc4];
static unsigned char _padFuncIntGun[0x4];
static unsigned char _padFuncSetGunPort[0x4];
static unsigned char _padFuncGetGunPos[0x4];
static unsigned char s_seg_218_1[0x4];
static unsigned char g_gtmain_runtime_lang_cfg[0x4];
static unsigned char s_seg_219_1[0x3c];
static unsigned char g_gtmain_save_data_buf[0x4];
static unsigned char g_gtmain_player_credits[0x4];
static unsigned char g_gtmain_game_day_counter[0x4];
static unsigned char g_gtmain_garage_header[0xc];
static unsigned char g_gtmain_garage_record_store[0x4];
static unsigned char s_seg_224_1[0x2710];
static unsigned char g_gtmain_owned_parts_table[0x428];
static unsigned char g_gtmain_license_progress[0x18];
static unsigned char g_gtmain_license_record_names[0x2a18];
static unsigned char g_gtmain_course_time_records_primary[0x498];
static unsigned char g_gtmain_course_time_records_secondary[0x150];
static unsigned char speed_test_400m_records[0x230];
static unsigned char speed_test_1000m_records[0x230];
static unsigned char speed_test_max_speed_records[0x230];
static unsigned char g_gtmain_arcade_records_bss[0x140];
static unsigned char g_gtmain_arcade_time_attack_rankings[0x5a0];
static unsigned char g_gtmain_sim_time_attack_rankings[0x23c];
static unsigned char g_gtmain_session_camera_setting[0x4];
static unsigned char g_gtmain_hud_minimap_hide_flag;
static unsigned char g_gtmain_default_camera_preset;
static unsigned char g_gtmain_driving_option_flag[0x2];
static unsigned char s_seg_239_1[0x4];
static unsigned char g_gtmain_vibration_disable_flag;
static unsigned char g_gtmain_bgm_music_setting;
static unsigned char g_gtmain_sfx_volume_setting[0x2];
static unsigned char s_seg_242_1;
static unsigned char g_gtmain_arcade_2p_lap_index;
static unsigned char g_gtmain_arcade_replay_tag[0x2];
static unsigned char s_seg_244_1[0x8];
static unsigned char g_gtmain_sim_2p_lap_index[0x2];
static unsigned char g_gtmain_sim_replay_tag[0x2];
static unsigned char s_seg_246_1[0x4];
static unsigned char s_seg_246_2[0x4];
static unsigned char g_gtmain_p1_controller_config[0x4];
static unsigned char s_seg_247_1[0x25];
static unsigned char g_gtmain_p2_controller_config;
static unsigned char s_seg_248_1[0x2];
static unsigned char s_seg_248_2[0x38];
static unsigned char g_gtmain_save_data_checksum[0x10];
static unsigned char g_gtmain_session_settings;
static unsigned char g_gtmain_active_event_kind;
static unsigned char g_gtmain_active_stage_phase[0x2];
static unsigned char g_gtmain_active_series_or_license_class;
static unsigned char g_gtmain_active_round_or_license_test;
static unsigned char g_gtmain_player_car_entry[0x2];
static unsigned char g_gtmain_player_car_color;
static unsigned char g_gtmain_player_car_option_b3;
static unsigned char g_gtmain_player_car_option_b4;
static unsigned char g_gtmain_player_car_option_b5;
static unsigned char s_seg_259_1[0x4];
static unsigned char s_seg_259_2[0x56];
static unsigned char g_gtmain_p2_car_entry[0x2];
static unsigned char s_seg_260_1[0x5e];
static unsigned char g_gtmain_race_bgm_shuffle_bag[0x2];
static unsigned char s_seg_261_1[0xe];
static unsigned char g_gtmain_replay_bgm_shuffle_bag[0x2];
static unsigned char s_seg_262_1[0x10];
static unsigned char g_gtmain_replay_primary_buf[0x4];
static unsigned char g_gtmain_replay_primary_lap_times[0x4];
static unsigned char s_seg_264_1[0x18c];
static unsigned char g_gtmain_replay_primary_course_id[0x4];
static unsigned char s_seg_265_1[0x8];
static unsigned char g_gtmain_replay_primary_car_id[0x61];
static unsigned char g_gtmain_replay_primary_physics_opt;
static unsigned char s_seg_267_1[0x2];
static unsigned char s_seg_267_2[0x4];
static unsigned char s_seg_267_3[0x5c];
static unsigned char g_gtmain_replay_primary_series_class;
static unsigned char g_gtmain_replay_primary_test_subindex;
static unsigned char s_seg_269_1[0x2];
static unsigned char s_seg_269_2[0xc8];
static unsigned char g_gtmain_replay_primary_session_cat;
static unsigned char g_gtmain_replay_primary_event_kind;
static unsigned char g_gtmain_replay_primary_stage_subkind[0x2];
static unsigned char s_seg_272_1;
static unsigned char g_gtmain_replay_primary_spec_param;
static unsigned char s_seg_273_1[0x2];
static unsigned char s_seg_273_2[0x4];
static unsigned char g_gtmain_replay_primary_input_stream[0x4];
static unsigned char s_seg_274_1[0x2014];
static unsigned char g_gtmain_replay_ghost_buf[0x4];
static unsigned char s_seg_275_1[0x19c];
static unsigned char g_gtmain_replay_ghost_car_flags[0x4];
static unsigned char g_gtmain_replay_ghost_car_spec[0x18c];
static unsigned char g_gtmain_replay_ghost_header_tail[0x4];
static unsigned char s_seg_278_1[0x2];
static unsigned char g_gtmain_replay_ghost_valid_count[0x2];
static unsigned char s_seg_279_1[0x4];
static unsigned char g_gtmain_replay_ghost_input_stream[0x2018];
static unsigned char g_gtmain_player_name_entry_buf[0x54];
static unsigned char g_gtmain_jp_sky_resource_buf[0x4];
static unsigned char s_seg_282_1[0x5ffc];
static unsigned char g_gtmain_car_param_db_buf[0x4];
static unsigned char s_seg_283_1[0xa];
static unsigned char g_gtmain_car_param_db_count_base[0x2];
static unsigned char g_gtmain_car_param_db_section_offsets[0x4];
static unsigned char s_seg_285_1[0x4];
static unsigned char g_gtmain_car_param_db_payload_base[0x4];
static unsigned char s_seg_286_1[0x117e4];
static unsigned char g_gtmain_mc_replay_block_map[0x4];
static unsigned char s_seg_287_1[0x1fc];
static unsigned char g_gtmain_mc_replay_contents_buf[0x4];
static unsigned char s_seg_288_1[0x9f5fc];
static unsigned char g_gtmain_car_staging_buf_0[0x4];
static unsigned char s_seg_289_1[0x5ffc];
static unsigned char g_gtmain_car_staging_buf_1[0x4];
static unsigned char s_seg_290_1[0x5ffc];
static unsigned char g_gtmain_car_staging_buf_2[0x4];
static unsigned char s_seg_291_1[0x11ffc];
static unsigned char g_gtmain_text_glyph_cache[0x4];
static unsigned char s_seg_292_1[0x5ffc];
static unsigned char g_gtos_ot_double_buf[0x4];
static unsigned char s_seg_293_1[0xc];
static unsigned char g_gtmain_hud_total_record_str[0x4];
static unsigned char s_seg_294_1[0xc];
static unsigned char g_gtmain_hud_fastest_lap_str[0x4];
static unsigned char s_seg_295_1[0xc];
static unsigned char g_gtmain_course_fog_lut[0x4];
static unsigned char s_seg_296_1[0x20bc];
static unsigned char g_gtmain_race_ot_buf_0[0x4];
static unsigned char s_seg_297_1[0x7f0c];
static unsigned char g_gtos_gpu_pkt_pool0[0x4];
static unsigned char s_seg_298_1[0x40c];
static unsigned char g_gtmain_race_ot_buf_1[0x4];
static unsigned char s_seg_299_1[0x831c];
static unsigned char g_gtmain_race_prim_pool_0[0x4];
static unsigned char s_seg_300_1[0x78cc];
static unsigned char g_gtos_gpu_pkt_pool1[0x4];
static unsigned char s_seg_301_1[0xfffc];
static unsigned char g_gtos_mc_save_area[0x4];
static unsigned char g_gtmain_time_records_table_ptr[0xa];
static unsigned char g_gtmain_result_lap_color_index[0x2];
static unsigned char s_seg_304_1[0x4];
static unsigned char s_seg_304_2[0x34];
static unsigned char g_gtmain_prize_credit_color_index[0x4];
static unsigned char s_seg_305_1[0x3fb4];
static unsigned char g_gtmain_license_result_tim_buf[0x4];
static unsigned char s_seg_306_1[0xa];
static unsigned char g_gtmain_prize_tim_frame_count[0x2];
static unsigned char s_seg_307_1[0x4];
static unsigned char s_seg_307_2[0x471c];
static unsigned char g_gtmain_race_prim_pool_1[0x4];
static unsigned char s_seg_308_1[0x168cc];
static unsigned char g_gtos_mc_op_ctx[0x4];
static unsigned char s_seg_309_1[0x4];
static unsigned char g_gtmain_mc_file_category;
static unsigned char g_gtmain_mc_load_mode_flag;
static unsigned char s_seg_311_1[0x2];
static unsigned char s_seg_311_2[0x46];
static unsigned char s_g_gtmain_mc_replay_size_field_work[0x2];
static unsigned char s_seg_312_1[0x4];
static unsigned char g_gtmain_mc_replay_submode;
static unsigned char g_gtmain_mc_replay_session_cat;
static unsigned char g_gtmain_mc_replay_subindex;
static unsigned char g_gtmain_mc_replay_course_id;
static unsigned char g_gtmain_mc_replay_car_id[0x4];
static unsigned char gt_g_gtmain_mc_replay_total_time[0x4];
static unsigned char g_gtmain_mc_replay_event_kind;
static unsigned char g_gtmain_mc_choice_allow_cancel;
static unsigned char s_seg_320_1[0x2];
static unsigned char s_seg_320_2[0x4];
static unsigned char s_seg_320_3[0x440];
static unsigned char g_gtmain_mc_screen_draw_cb[0xb54];
static unsigned char g_gtmain_quick_menu_state[0x2];
static unsigned char g_gtmain_quick_menu_car_yaw[0x2];
static unsigned char s_seg_323_1[0x3];
static unsigned char g_gtmain_license_current_test_idx;
static unsigned char s_seg_324_1[0x2];
static unsigned char s_seg_324_2;
static unsigned char g_gtmain_license_next_test_idx;
static unsigned char g_gtmain_license_unlocked_count;
static unsigned char g_gtmain_quick_menu_show_car_flag;
static unsigned char g_gtmain_quick_menu_next_session_flag;
static unsigned char g_gtmain_quick_menu_kind;
static unsigned char g_gtmain_records_selected_course[0x4];
static unsigned char s_seg_330_1[0x18];
static unsigned char g_gtmain_title_anim_blink_parity[0x2];
static unsigned char g_gtmain_title_anim_countdown[0x2];
static unsigned char s_seg_332_1[0x4];
static unsigned char s_seg_332_2[0xc0];
static unsigned char g_gtmain_license_records_group_ptr[0xf0c];
static unsigned char g_gtmain_kanji_glyph_cache[0x4];
static unsigned char s_seg_334_1[0x82c];
static unsigned char g_gtmain_shared_kanji_cache_end[0x4];
static unsigned char s_seg_335_1[0x6efc];
static unsigned char __CTOR_LIST__[0x4];
static unsigned char s_seg_336_1[0x4];
static unsigned char g_crt_ctor_list_tail_slot[0x4];

asm(
    "\t.globl\tg_crt_main_argc\n"
    "\t.globl\tg_crt_main_argv\n"
    "\t.globl\t_padFuncNextPort\n"
    "\t.globl\t_padFuncGetTxd\n"
    "\t.globl\t_padFuncPort2Info\n"
    "\t.globl\t_que\n"
    "\t.globl\t_padFuncClrInfo\n"
    "\t.globl\t_padFuncChkEng\n"
    "\t.globl\t_padFuncPtr2Port\n"
    "\t.globl\t_padFuncCurrLimit\n"
    "\t.globl\t_spu_RQ\n"
    "\t.globl\t_padFuncSendAuto\n"
    "\t.globl\tg_gtmain_champ_session_flag\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\n"
    "\t.globl\treplay_mode\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\n"
    "\t.globl\tstart_countdown_frames\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\n"
    "\t.globl\tframe_rate_mode\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\n"
    "\t.globl\tg_gtmain_split_screen_flag\n"
    "\t.globl\tg_gtmain_p1_controller_port\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\n"
    "\t.globl\tg_gtmain_race_lap_limit\n"
    "\t.globl\tg_gtmain_champ_overall_place\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\n"
    "\t.globl\tg_gtmain_pit_menu_variant\n"
    "\t.globl\tnext_exe\n"
    "\t.globl\tg_gtmain_configured_car_count\n"
    "\t.globl\tcurrent_course\n"
    "\t.globl\tg_gtmain_course_ranking_idx\n"
    "\t.globl\tg_gtmain_default_grid_size\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\n"
    "\t.globl\tg_gtmain_session_exit_code\n"
    "\t.globl\tg_gtmain_active_xa_track_id\n"
    "\t.globl\tg_gtmain_prestart_gear_select\n"
    "\t.globl\tg_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_p2_car_id\n"
    "\t.globl\tg_gtmain_mirror_render_enable\n"
    "\t.globl\tg_gtmain_p2_controller_port\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\n"
    "\t.globl\tg_gtmain_player_finish_rank\n"
    "\t.globl\tg_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_xa_music_playing\n"
    "\t.globl\tg_gtmain_finish_phase_timer\n"
    "\t.globl\tstart_countdown_seconds\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\n"
    "\t.globl\tcamera_event\n"
    "\t.globl\tg_gtmain_p1_camera_state\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\n"
    "\t.globl\tg_gtmain_p2_camera_state\n"
    "\t.globl\tg_gtmain_active_camera_ptr\n"
    "\t.globl\tg_gtmain_race_rng_seed\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\n"
    "\t.globl\tg_gtmain_grid_order_map\n"
    "\t.globl\tg_gtmain_total_entrant_slots\n"
    "\t.globl\tg_gtmain_race_entries\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\n"
    "\t.globl\tg_gtmain_car_image_entries\n"
    "\t.globl\tg_gtmain_entry1_car_id\n"
    "\t.globl\tg_gtmain_entry1_car_color\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\n"
    "\t.globl\tg_gtmain_champ_points\n"
    "\t.globl\tg_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_slot_74\n"
    "\t.globl\tg_gtmain_car0_finish_time\n"
    "\t.globl\tg_gtmain_car0_finish_place\n"
    "\t.globl\tg_gtmain_car0_phys_state\n"
    "\t.globl\tg_gtmain_car0_lap_count\n"
    "\t.globl\tg_gtmain_car0_odometer\n"
    "\t.globl\tg_gtmain_car0_pose\n"
    "\t.globl\tg_gtmain_car0_model_id\n"
    "\t.globl\tg_gtmain_car0_model_ptr\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\n"
    "\t.globl\tg_gtmain_player_car_records\n"
    "\t.globl\tg_gtmain_car0_wear_factor\n"
    "\t.globl\tg_gtmain_car0_trans_mode\n"
    "\t.globl\tg_gtmain_p2_car_record\n"
    "\t.globl\tg_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_car1_spec\n"
    "\t.globl\tg_gtmain_event_setup_backup\n"
    "\t.globl\tg_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\n"
    "\t.globl\tg_gtmain_course_data_ptr\n"
    "\t.globl\tg_gtmain_arcade_target_time\n"
    "\t.globl\tg_gtmain_p1_pad_state\n"
    "\t.globl\tg_gtmain_p1_pad_held\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\n"
    "\t.globl\tg_gtmain_aux_pad_state\n"
    "\t.globl\tg_gtmain_p2_pad_state\n"
    "\t.globl\tg_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\n"
    "\t.globl\tg_gtmain_best_total_record_ms\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\n"
    "\t.globl\tg_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\n"
    "\t.globl\tg_gtmain_new_total_record_flag\n"
    "\t.globl\ttotal_time_ms\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\n"
    "\t.globl\tg_gtmain_pit_dialog_width\n"
    "\t.globl\tg_gtmain_pit_dialog_height\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\n"
    "\t.globl\tg_gtmain_pit_font_clut_a\n"
    "\t.globl\tg_gtmain_ui_font_clut_id\ng_gtmain_ui_font_clut_id = g_gtmain_pit_font_clut_a\n"
    "\t.globl\tg_gtmain_pit_font_clut_b\n"
    "\t.globl\tg_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_pit_menu_status\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = g_gtmain_mc_replay_buf_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = g_gtmain_tune_car_record_ptr\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtos_default_part_mask_0\ng_gtos_default_part_mask_0 = g_gtmain_tune_group0_mask\n"
    "\t.globl\tg_gtmain_tune_group1_mask\n"
    "\t.globl\tg_gtmain_tune_group2_mask\n"
    "\t.globl\tg_gtmain_tune_group3_mask\n"
    "\t.globl\tg_gtmain_tuning_active_flag\n"
    "\t.globl\tg_gtmain_jp_arcade_card_0\n"
    "\t.globl\tg_gtmain_jp_arcade_card_1\n"
    "\t.globl\tg_gtmain_jp_arcade_card_2\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\n"
    "\t.globl\tframe_rate\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\n"
    "\t.globl\tg_gtmain_race_ctrl_state\n"
    "\t.globl\tg_gtmain_aero_drag_curve\n"
    "\t.globl\tg_gtmain_coll_buf_idx\n"
    "\t.globl\tg_gtmain_coll_contact_edge\n"
    "\t.globl\tg_gtmain_coll_contact_face\n"
    "\t.globl\tg_gtmain_coll_local_corners\n"
    "\t.globl\tg_gtmain_coll_corner_valid\n"
    "\t.globl\tg_gtmain_coll_toi_frac\n"
    "\t.globl\tg_gtmain_cars_by_rank\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_gtmain_disp_state\n"
    "\t.globl\tg_gtmain_back_buffer_idx\n"
    "\t.globl\tg_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = g_gtmain_front_buffer_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\n"
    "\t.globl\tg_gtmain_video_rate_div\n"
    "\t.globl\tg_gtmain_camera_view_basis\n"
    "\t.globl\tg_gtmain_font_state\n"
    "\t.globl\tg_gtmain_font_base_tpage\n"
    "\t.globl\tg_gtmain_font_color_cmd\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\n"
    "\t.globl\tg_gtmain_font_gpu_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtmain_font_ot_ptr\n"
    "\t.globl\tg_gtmain_font_active_tpage\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtmain_font_glyph_width\n"
    "\t.globl\tg_gtmain_xa_cur_sector\n"
    "\t.globl\tg_gtmain_xa_sector_mask\n"
    "\t.globl\tg_gtmain_xa_start_sector\n"
    "\t.globl\tg_gtmain_xa_end_sector\n"
    "\t.globl\tg_gtmain_xa_cd_mode\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtmain_cd_last_status\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\n"
    "\t.globl\tg_gtmain_loop_total_ticks\n"
    "\t.globl\tg_gtmain_active_loop_desc\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\n"
    "\t.globl\tg_gtmain_car_loader_file_id\n"
    "\t.globl\tg_gtmain_car_loader_offset\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_gtmain_cd_toc_table\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtmain_iso_path_buf\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\n"
    "\t.globl\tg_gtmain_cd_read_lba\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\n"
    "\t.globl\tg_gtmain_mc_event_handles\n"
    "\t.globl\tg_gtmain_mc_done_callback\n"
    "\t.globl\tg_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\n"
    "\t.globl\tg_gtmain_pad_driver_state\n"
    "\t.globl\tg_gtmain_pad_dma_buf\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\tg_system_dat_buf\n"
    "\t.globl\tg_gtmain_sysdat_course_count\n"
    "\t.globl\tg_gtmain_sysdat_car_count\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\n"
    "\t.globl\tg_gtmain_sysdat_course_info\n"
    "\t.globl\tg_gtmain_sysdat_course_names\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\n"
    "\t.globl\tg_gtmain_sysdat_car_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\n"
    "\t.globl\t_padFuncIntGun\n"
    "\t.globl\t_padFuncSetGunPort\n"
    "\t.globl\t_padFuncGetGunPos\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\n"
    "\t.globl\tg_gtmain_save_data_buf\n"
    "\t.globl\tg_gtmain_player_credits\n"
    "\t.globl\tg_gtmain_game_day_counter\n"
    "\t.globl\tg_gtmain_garage_header\n"
    "\t.globl\tg_gtmain_garage_record_store\n"
    "\t.globl\tg_gtmain_owned_parts_table\n"
    "\t.globl\tg_gtmain_license_progress\n"
    "\t.globl\tg_gtmain_license_record_names\n"
    "\t.globl\tg_gtmain_course_time_records_primary\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\n"
    "\t.globl\tspeed_test_400m_records\n"
    "\t.globl\tspeed_test_1000m_records\n"
    "\t.globl\tspeed_test_max_speed_records\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\n"
    "\t.globl\tg_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\n"
    "\t.globl\tg_gtmain_default_camera_preset\n"
    "\t.globl\tg_gtmain_driving_option_flag\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\n"
    "\t.globl\tg_gtmain_bgm_music_setting\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\n"
    "\t.globl\tg_gtmain_sim_replay_tag\n"
    "\t.globl\tg_gtmain_p1_controller_config\n"
    "\t.globl\tg_gtmain_p2_controller_config\n"
    "\t.globl\tg_gtmain_save_data_checksum\n"
    "\t.globl\tg_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\n"
    "\t.globl\tg_gtmain_player_car_entry\n"
    "\t.globl\tg_gtmain_player_car_color\n"
    "\t.globl\tg_gtmain_player_car_option_b3\n"
    "\t.globl\tg_gtmain_player_car_option_b4\n"
    "\t.globl\tg_gtmain_player_car_option_b5\n"
    "\t.globl\tg_gtmain_p2_car_entry\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\n"
    "\t.globl\tg_gtmain_replay_bgm_shuffle_bag\n"
    "\t.globl\tg_gtmain_replay_primary_buf\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\n"
    "\t.globl\tg_gtmain_jp_sky_resource_buf\n"
    "\t.globl\tg_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtos_jp_shared_scratch_buf\ng_gtos_jp_shared_scratch_buf = g_gtmain_car_param_db_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\n"
    "\t.globl\tg_gtmain_text_glyph_cache\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\n"
    "\t.globl\tg_gtmain_course_fog_lut\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\n"
    "\t.globl\tg_gtmain_result_lap_color_index\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\n"
    "\t.globl\tg_gtmain_mc_replay_subindex\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\n"
    "\t.globl\tg_gtmain_mc_replay_car_id\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_quick_menu_state\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\n"
    "\t.globl\tg_gtmain_license_current_test_idx\n"
    "\t.globl\tg_gtmain_license_next_test_idx\n"
    "\t.globl\tg_gtmain_license_unlocked_count\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\n"
    "\t.globl\tg_gtmain_quick_menu_kind\n"
    "\t.globl\tg_gtmain_records_selected_course\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\n"
    "\t.globl\tg_gtmain_title_anim_countdown\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = g_gtmain_kanji_glyph_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\tg_crt_ctor_list_tail_slot\n"
);
#endif
