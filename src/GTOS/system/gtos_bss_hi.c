/* Frontend shared state buffers. */
#include "gt_config.h"

#if GT_LOCALE_US
static unsigned char g_gtos_loc_strings_buf[0xa];
static unsigned char k_gtos_mc_title_save_replay_jp[0x2];
static unsigned char s_ext_a_1[0x4];
static unsigned char s_ext_a_2[0xe];
static unsigned char k_gtmain_mc_delete_replay_title[0x2];
static unsigned char s_ext_1e_1[0x10];
static unsigned char k_gtmain_mc_edit_replay_title[0x19];
static unsigned char k_gtos_mc_title_load_replay_jp;
static unsigned char s_ext_49_1[0x2];
static unsigned char s_ext_49_2[0x4];
static unsigned char s_ext_49_3[0x9];
static unsigned char k_gtos_mc_title_load_ghost_jp;
static unsigned char s_ext_59_1[0x2];
static unsigned char s_ext_59_2[0x4];
static unsigned char s_ext_59_3[0x13];
static unsigned char g_gtos_loc_str_mc_slot1_us;
static unsigned char s_ext_73_1[0x4];
static unsigned char s_ext_73_2[0x8];
static unsigned char g_gtos_loc_str_mc_slot2_us[0xd];
static unsigned char g_gtos_loc_str_mc_slot_change_us;
static unsigned char s_ext_8d_1[0x2];
static unsigned char s_ext_8d_2[0xb];
static unsigned char g_gtos_loc_str_mc_exit_us;
static unsigned char s_ext_9b_1[0x4];
static unsigned char s_ext_9b_2[0x3];
static unsigned char g_gtos_loc_str_mc_yes_us;
static unsigned char s_ext_a3_1[0x2];
static unsigned char s_ext_a3_2;
static unsigned char g_gtos_loc_str_mc_no_us;
static unsigned char s_ext_a7_1[0x4];
static unsigned char g_gtos_loc_str_autoload_base_us[0x4];
static unsigned char s_ext_ac_1[0x43];
static unsigned char g_gtos_loc_str_mc_slot1_help_us;
static unsigned char s_ext_f3_1[0x4];
static unsigned char s_ext_f3_2[0x10];
static unsigned char g_gtos_us_mc_slot2_desc_str[0x15];
static unsigned char g_gtos_us_mc_choose_other_slot_str;
static unsigned char s_ext_11d_1[0x2];
static unsigned char s_ext_11d_2[0xe4];
static unsigned char g_gtos_us_mc_format_choice_str[0x4];
static unsigned char s_ext_204_1[0xfe];
static unsigned char g_gtos_us_mc_save_again_choice_str[0x2];
static unsigned char s_ext_306_1[0x15];
static unsigned char g_gtos_us_mc_cancel_choice_str;
static unsigned char s_ext_31d_1[0x2];
static unsigned char s_ext_31d_2[0x1a];
static unsigned char g_gtos_us_mc_load_choice_str[0x2];
static unsigned char s_ext_33a_1[0x4];
static unsigned char s_ext_33a_2[0x129];
static unsigned char g_gtos_us_mc_load_again_choice_str;
static unsigned char s_ext_469_1[0x2];
static unsigned char s_ext_469_2[0x4];
static unsigned char s_ext_469_3[0xf2];
static unsigned char g_gtos_us_mc_try_again_choice_str[0x2];
static unsigned char s_ext_562_1[0x4];
static unsigned char s_ext_562_2[0x71];
static unsigned char g_gtos_us_mc_overwrite_choice_str;
static unsigned char s_ext_5d9_1[0x2];
static unsigned char s_ext_5d9_2[0x4];
static unsigned char s_ext_5d9_3[0x82];
static unsigned char k_osk_end_key_str[0x2];
static unsigned char s_ext_662_1[0x4];
static unsigned char s_ext_662_2[0x21];
static unsigned char k_gtos_str_2p_battle_jp;
static unsigned char s_ext_689_1[0x2];
static unsigned char s_ext_689_2[0x4];
static unsigned char s_ext_689_3[0x1a5];
static unsigned char k_gtos_str_exit_jp;
static unsigned char s_ext_835_1[0x2];
static unsigned char s_ext_835_2[0x3e6];
static unsigned char k_gtos_str_ps_unit_jp[0x2];
static unsigned char s_ext_c1e_1[0x5f];
static unsigned char k_gtmain_mc_files_free_fmt;
static unsigned char s_ext_c7f_1[0x121];
static unsigned char k_gt_tune_group_suspension;
static unsigned char s_ext_da1_1[0x2];
static unsigned char s_ext_da1_2[0x4];
static unsigned char s_ext_da1_3[0x5];
static unsigned char k_gt_tune_group_engine;
static unsigned char s_ext_dad_1[0x2];
static unsigned char s_ext_dad_2[0x12];
static unsigned char k_gt_tune_group_drivetrain[0x2];
static unsigned char s_ext_dc2_1[0x4];
static unsigned char s_ext_dc2_2[0xa];
static unsigned char k_gt_tune_group_aspiration[0x2];
static unsigned char s_ext_dd2_1[0x4];
static unsigned char s_ext_dd2_2[0x71];
static unsigned char g_gtos_us_ctrl_brakes_label;
static unsigned char s_ext_e49_1[0x2];
static unsigned char s_ext_e49_2[0x4];
static unsigned char s_ext_e49_3[0x40];
static unsigned char k_gt_tune_lbl_tires[0x19];
static unsigned char k_gt_tune_lbl_brake_type;
static unsigned char s_ext_ea9_1[0x2];
static unsigned char s_ext_ea9_2[0x4];
static unsigned char s_ext_ea9_3[0x9];
static unsigned char k_gt_tune_lbl_brake_controller;
static unsigned char s_ext_eb9_1[0x2];
static unsigned char s_ext_eb9_2[0x4];
static unsigned char s_ext_eb9_3[0xc];
static unsigned char k_gt_tune_lbl_suspension_type[0x4];
static unsigned char s_ext_ecc_1[0xe];
static unsigned char k_gt_tune_lbl_computer[0x2];
static unsigned char s_ext_ede_1[0x9];
static unsigned char k_gt_tune_lbl_turbine_type;
static unsigned char s_ext_ee9_1[0x2];
static unsigned char s_ext_ee9_2[0x4];
static unsigned char s_ext_ee9_3[0x8];
static unsigned char k_gt_tune_lbl_na_tuning[0x28];
static unsigned char k_gt_tune_lbl_gear_type[0xf];
static unsigned char k_gt_tune_lbl_flywheel;
static unsigned char s_ext_f2f_1[0xe];
static unsigned char k_gt_tune_lbl_clutch[0x2];
static unsigned char s_ext_f3e_1[0x8];
static unsigned char k_gt_tune_lbl_drive_shaft[0x10];
static unsigned char k_gt_tune_lbl_muffler_air_filter[0x14];
static unsigned char k_gt_tune_lbl_intercooler[0x4];
static unsigned char s_ext_f6c_1[0x3d];
static unsigned char k_gt_tune_lbl_front_stabilizer;
static unsigned char s_ext_fad_1[0x2];
static unsigned char s_ext_fad_2[0x11];
static unsigned char k_gt_tune_lbl_rear_stabilizer;
static unsigned char s_ext_fc1_1[0x2];
static unsigned char s_ext_fc1_2[0x4];
static unsigned char s_ext_fc1_3[0xd];
static unsigned char k_gt_tune_lbl_normal;
static unsigned char s_ext_fd5_1[0x2];
static unsigned char s_ext_fd5_2[0x11];
static unsigned char k_gt_tune_lbl_semi_r_hh;
static unsigned char s_ext_fe9_1[0x2];
static unsigned char s_ext_fe9_2[0x4];
static unsigned char s_ext_fe9_3[0xa];
static unsigned char k_gt_tune_lbl_semi_r_sh[0x2];
static unsigned char s_ext_ffa_1[0x4];
static unsigned char s_ext_ffa_2[0xb];
static unsigned char k_gt_tune_lbl_semi_r_hs;
static unsigned char s_ext_100b_1[0x4];
static unsigned char s_ext_100b_2[0xc];
static unsigned char k_gt_tune_lbl_semi_r_ss[0x4];
static unsigned char s_ext_101c_1[0xd];
static unsigned char k_gt_tune_lbl_racing_hh;
static unsigned char s_ext_102d_1[0x2];
static unsigned char s_ext_102d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_sh;
static unsigned char s_ext_103d_1[0x2];
static unsigned char s_ext_103d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_hs;
static unsigned char s_ext_104d_1[0x2];
static unsigned char s_ext_104d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_ss;
static unsigned char s_ext_105d_1[0x2];
static unsigned char s_ext_105d_2[0xd];
static unsigned char k_gt_tune_lbl_racing;
static unsigned char s_ext_106d_1[0x2];
static unsigned char s_ext_106d_2[0xa];
static unsigned char k_gt_tune_lbl_sports[0x2];
static unsigned char s_ext_107a_1[0x4];
static unsigned char s_ext_107a_2[0x4];
static unsigned char k_gt_tune_lbl_semi_racing[0x4];
static unsigned char s_ext_1084_1[0x9];
static unsigned char k_gt_tune_lbl_racing_support;
static unsigned char s_ext_1091_1[0x2];
static unsigned char s_ext_1091_2[0x4];
static unsigned char s_ext_1091_3[0x8];
static unsigned char k_gt_tune_lbl_soft[0x8];
static unsigned char k_gt_tune_lbl_medium[0x7];
static unsigned char k_gt_tune_lbl_hard;
static unsigned char s_ext_10af_1[0x4];
static unsigned char k_gt_tune_lbl_tuned_rom[0x4];
static unsigned char s_ext_10b4_1[0xe];
static unsigned char k_gt_tune_lbl_spec1[0x2];
static unsigned char s_ext_10c6_1[0x8];
static unsigned char k_gt_tune_lbl_spec2[0xa];
static unsigned char k_gt_tune_lbl_spec3[0x2];
static unsigned char s_ext_10da_1[0x4];
static unsigned char s_ext_10da_2[0x4];
static unsigned char k_gt_tune_lbl_spec4[0x4];
static unsigned char s_ext_10e4_1[0x6];
static unsigned char k_gt_tune_lbl_stage1[0x2];
static unsigned char s_ext_10ee_1[0x6];
static unsigned char k_gt_tune_lbl_stage2[0x2];
static unsigned char s_ext_10f6_1[0x6];
static unsigned char k_gt_tune_lbl_stage3[0x2];
static unsigned char s_ext_10fe_1[0x6];
static unsigned char k_gt_tune_lbl_close[0x2];
static unsigned char s_ext_1106_1[0xa];
static unsigned char k_gt_tune_lbl_super_close[0x2];
static unsigned char s_ext_1112_1[0x4];
static unsigned char s_ext_1112_2[0xc];
static unsigned char k_gt_tune_lbl_single[0x4];
static unsigned char s_ext_1124_1[0x4];
static unsigned char k_gt_tune_lbl_twin[0x4];
static unsigned char s_ext_112c_1[0x4];
static unsigned char k_gt_tune_lbl_triple[0x4];
static unsigned char s_ext_1134_1[0x5];
static unsigned char k_gt_tune_lbl_carbon;
static unsigned char s_ext_113d_1[0x2];
static unsigned char s_ext_113d_2[0x9];
static unsigned char k_gtmain_mc_save_game_label;
static unsigned char s_ext_1149_1[0x2];
static unsigned char s_ext_1149_2[0x4];
static unsigned char s_ext_1149_3[0xc];
static unsigned char k_gtmain_mc_load_game_label[0x4];
static unsigned char s_ext_115c_1[0xd];
static unsigned char k_gtmain_eu_mc_new_file_label;
static unsigned char s_ext_116d_1[0x2];
static unsigned char s_ext_116d_2[0x11];
static unsigned char k_gtmain_eu_mc_exit_label;
static unsigned char s_ext_1181_1[0x2];
static unsigned char s_ext_1181_2[0x4];
static unsigned char s_ext_1181_3[0x5];
static unsigned char g_gtos_us_replay_ok_entry_label;
static unsigned char s_ext_118d_1[0x2];
static unsigned char s_ext_118d_2[0x5];
static unsigned char g_gtos_us_replay_time_trial_label;
static unsigned char s_ext_1195_1[0x2];
static unsigned char s_ext_1195_2[0x11];
static unsigned char g_gtos_us_replay_accel_400m_label;
static unsigned char s_ext_11a9_1[0x2];
static unsigned char s_ext_11a9_2[0x2];
static unsigned char s_ext_11a9_3;
static unsigned char g_gtos_us_replay_accel_1000m_label;
static unsigned char s_ext_11af_1[0x6];
static unsigned char g_gtos_us_replay_max_speed_label[0x2];
static unsigned char s_ext_11b6_1[0x22];
static unsigned char g_gtos_us_replay_test_course_label[0x2];
static unsigned char s_ext_11da_1[0x4];
static unsigned char s_ext_11da_2[0xd];
static unsigned char g_gtos_us_replay_license_label;
static unsigned char s_ext_11ed_1[0x2];
static unsigned char s_ext_11ed_2[0x6];
static unsigned char g_gtos_us_replay_license_b_fmt[0x2];
static unsigned char s_ext_11f6_1[0xc];
static unsigned char k_gtos_mc_rename_complete_status_jp[0x4];
static unsigned char s_ext_1204_1[0xa];
static unsigned char g_gtos_us_replay_license_ia_fmt[0x2];
static unsigned char s_ext_1212_1[0x4];
static unsigned char s_ext_1212_2[0x9];
static unsigned char k_gtmain_mc_other_car_file_txt;
static unsigned char s_ext_1221_1[0x2];
static unsigned char s_ext_1221_2[0x4];
static unsigned char s_ext_1221_3[0x1e];
static unsigned char k_gtmain_mc_missing_parts_txt[0x2];
static unsigned char s_ext_1246_1[0x1a];
static unsigned char k_gtmain_mc_can_load_txt[0x2];
static unsigned char s_ext_1262_1[0x4];
static unsigned char s_ext_1262_2[0xe];
static unsigned char k_gtmain_eu_mc_overwrite_txt[0x2];
static unsigned char s_ext_1276_1[0xd];
static unsigned char k_gtmain_eu_mc_cancel_txt;
static unsigned char s_ext_1285_1[0x2];
static unsigned char s_ext_1285_2[0x5];
static unsigned char k_gtmain_eu_mc_new_file_txt;
static unsigned char s_ext_128d_1[0x2];
static unsigned char s_ext_128d_2[0x11];
static unsigned char g_rpl_mc_str_8;
static unsigned char s_ext_12a1_1[0x2];
static unsigned char s_ext_12a1_2[0x4];
static unsigned char s_ext_12a1_3[0x3];
static unsigned char g_rpl_mc_str_1;
static unsigned char s_ext_12ab_1[0x4];
static unsigned char s_ext_12ab_2[0x5];
static unsigned char g_rpl_mc_str_2;
static unsigned char s_ext_12b5_1[0x2];
static unsigned char s_ext_12b5_2[0xc];
static unsigned char g_rpl_mc_str_4[0x4];
static unsigned char s_ext_12c4_1[0x1e];
static unsigned char g_rpl_mc_str_3[0x2];
static unsigned char s_ext_12e6_1[0x10];
static unsigned char g_rpl_mc_str_5[0x27];
static unsigned char g_gtmain_eu_mc_replay_blocks_hdr;
static unsigned char s_ext_131f_1[0x3c];
static unsigned char k_gtos_replay_delete_prompt[0x4];
static unsigned char s_ext_135c_1[0x1b];
static unsigned char k_gtos_replay_delete_prompt_negcon;
static unsigned char s_ext_137b_1[0x4];
static unsigned char s_ext_137b_2[0x17];
static unsigned char k_gtos_jp_mc_need_sector_fmt;
static unsigned char s_ext_1397_1[0x19];
static unsigned char k_gtos_jp_mc_files_free_sector_fmt;
static unsigned char s_ext_13b1_1[0x2];
static unsigned char s_ext_13b1_2[0x4];
static unsigned char s_ext_13b1_3[0x20];
static unsigned char g_gtos_us_mc_sector_unit_str[0x8];
static unsigned char k_gtmain_mc_slot_number_fmt[0x7];
static unsigned char g_us_cup_bss_10;
static unsigned char s_ext_13e7_1[0x11];
static unsigned char g_us_cup_bss_0;
static unsigned char s_ext_13f9_1[0x2];
static unsigned char s_ext_13f9_2[0x4];
static unsigned char s_ext_13f9_3[0x5];
static unsigned char g_us_cup_bss_1;
static unsigned char s_ext_1405_1[0x2];
static unsigned char s_ext_1405_2[0xa];
static unsigned char g_us_cup_bss_2[0x2];
static unsigned char s_ext_1412_1[0x4];
static unsigned char s_ext_1412_2[0x2];
static unsigned char g_us_cup_bss_3[0x2];
static unsigned char s_ext_141a_1[0x4];
static unsigned char s_ext_141a_2[0x4];
static unsigned char g_us_cup_bss_4[0x4];
static unsigned char s_ext_1424_1[0xc];
static unsigned char g_us_cup_bss_5[0x4];
static unsigned char s_ext_1434_1[0x11];
static unsigned char g_us_cup_bss_6;
static unsigned char s_ext_1449_1[0x2];
static unsigned char s_ext_1449_2[0x4];
static unsigned char s_ext_1449_3[0x7];
static unsigned char g_us_cup_bss_7;
static unsigned char s_ext_1457_1[0x7];
static unsigned char g_us_cup_bss_8;
static unsigned char s_ext_145f_1[0x7];
static unsigned char g_us_cup_bss_9;
static unsigned char s_ext_1467_1[0x9];
static unsigned char g_us_cup_bss_11;
static unsigned char s_ext_1471_1[0x2];
static unsigned char s_ext_1471_2[0x4];
static unsigned char s_ext_1471_3[0x3];
static unsigned char g_us_cup_bss_12;
static unsigned char s_ext_147b_1[0x4];
static unsigned char s_ext_147b_2[0xf];
static unsigned char g_us_cup_bss_13;
static unsigned char s_ext_148f_1[0x12];
static unsigned char g_us_cup_bss_14[0x2];
static unsigned char s_ext_14a2_1[0x4];
static unsigned char s_ext_14a2_2[0x8];
static unsigned char g_us_cup_bss_15[0x10];
static unsigned char g_us_cup_bss_16[0xe];
static unsigned char g_us_cup_bss_17[0x2];
static unsigned char s_ext_14ce_1[0x20];
static unsigned char _que[0x180];
static unsigned char _spu_RQ[0x20];
static unsigned char g_gtos_arcade_car_color_cnt[0x28];
static unsigned char g_gtos_active_menu_ctx[0x8];
static unsigned char g_gtos_menu_ctx_storage[0x100];
static unsigned char g_gtos_menu_stack_depth[0xa];
static unsigned char g_gtos_menu_viewport_w[0x2];
static unsigned char g_gtos_menu_viewport_h[0x2];
static unsigned char g_gtos_menu_grid_cols[0x2];
static unsigned char g_gtos_menu_grid_rows[0x2];
static unsigned char g_gtos_menu_bg_scroll_flag[0x2];
static unsigned char s_ext_17d2_1[0x4];
static unsigned char s_ext_17d2_2[0x38];
static unsigned char g_gtos_carcade_p2_stage_buf[0x4];
static unsigned char g_gtos_carcade_p1_stage_buf[0x4];
static unsigned char s_ext_1814_1[0x8];
static unsigned char g_gtos_arcade_bonus_course_sprs[0x30];
static unsigned char g_gtos_arcade_mode_banner_sprs[0x30];
static unsigned char g_gtos_arcade_course_sprs[0x80];
static unsigned char g_gtos_menu_cmd;
static unsigned char g_gtos_main_menu_dest_id;
static unsigned char g_gtos_menu_cmd_selection;
static unsigned char g_gtos_menu_cmd_maker_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_a;
static unsigned char g_gtos_menu_cmd_model_p1;
static unsigned char g_gtos_menu_cmd_model_p2;
static unsigned char g_gtos_menu_cmd_color_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_b;
static unsigned char g_gtos_menu_cmd_setting_p1;
static unsigned char g_gtos_menu_cmd_setting_p2;
static unsigned char g_gtos_menu_cmd_gear_p1;
static unsigned char g_gtos_menu_cmd_gear_p2;
static unsigned char g_gtos_menu_cmd_course;
static unsigned char s_ext_190d_1[0x2];
static unsigned char g_gtos_arcade_file_archive[0x10];
static unsigned char g_gtos_carcade_slots[0xa0];
static unsigned char g_gtos_localized_course_str_buf[0x63];
static unsigned char g_demo_title_str;
static unsigned char s_ext_1a23_1[0x4];
static unsigned char s_ext_1a23_2[0xaa];
static unsigned char k_gtos_jp_replay_watch_help[0x2];
static unsigned char s_ext_1ad2_1[0x4];
static unsigned char s_ext_1ad2_2[0xe];
static unsigned char k_gtos_jp_replay_rename_help[0x2];
static unsigned char s_ext_1ae6_1[0x1c];
static unsigned char k_gtos_jp_replay_delete_help[0x4];
static unsigned char s_ext_1b04_1[0x1a];
static unsigned char k_gtos_jp_replay_exit_help[0x2];
static unsigned char s_ext_1b22_1[0x4];
static unsigned char s_ext_1b22_2;
static unsigned char k_gtos_jp_replay_demo_help;
static unsigned char s_ext_1b29_1[0x2];
static unsigned char s_ext_1b29_2[0x4];
static unsigned char s_ext_1b29_3[0x53];
static unsigned char g_opt_title_str;
static unsigned char s_ext_1b83_1[0x4];
static unsigned char s_ext_1b83_2[0x4c];
static unsigned char k_gtos_jp_car_class_label[0x4];
static unsigned char s_ext_1bd4_1[0x3];
static unsigned char g_gtos_us_car_stat_labels;
static unsigned char s_ext_1bdb_1[0x4];
static unsigned char s_ext_1bdb_2[0x9];
static unsigned char g_gtos_us_ctrl_accel_label;
static unsigned char s_ext_1be9_1[0x2];
static unsigned char s_ext_1be9_2[0x4];
static unsigned char s_ext_1be9_3[0x5b];
static unsigned char g_gtos_us_change_color_label;
static unsigned char s_ext_1c4b_1[0x4];
static unsigned char s_ext_1c4b_2[0xea];
static unsigned char k_gtos_jp_record_total_label[0x2];
static unsigned char s_ext_1d3a_1[0x4];
static unsigned char s_ext_1d3a_2[0x16];
static unsigned char g_gtos_us_versus_player_labels[0x2];
static unsigned char s_ext_1d56_1[0x1e];
static unsigned char g_gtos_us_no_records_label[0x2];
static unsigned char s_ext_1d76_1[0xbe];
static unsigned char k_gtos_jp_opt_sound_label[0x2];
static unsigned char s_ext_1e36_1[0x51];
static unsigned char g_gtos_view_status_heading_str;
static unsigned char s_ext_1e89_1[0x2];
static unsigned char s_ext_1e89_2[0x4];
static unsigned char s_ext_1e89_3[0xdf];
static unsigned char g_gtos_us_dpad_assign_hint;
static unsigned char s_ext_1f6f_1[0x31];
static unsigned char k_gtos_jp_opt_default_label;
static unsigned char s_ext_1fa1_1[0x2];
static unsigned char s_ext_1fa1_2[0x4];
static unsigned char s_ext_1fa1_3[0x12];
static unsigned char k_gtos_jp_ctrl_digital_label[0x2];
static unsigned char s_ext_1fba_1[0x4];
static unsigned char s_ext_1fba_2[0x22];
static unsigned char g_gtos_us_ctrl_gauge_sublabels[0x2];
static unsigned char s_ext_1fe2_1[0x4];
static unsigned char s_ext_1fe2_2[0x1a];
static unsigned char g_gtos_us_ctrl_steering_label[0x2];
static unsigned char s_ext_2002_1[0x4];
static unsigned char s_ext_2002_2[0x95];
static unsigned char g_gtos_us_ctrl_push_r_hint;
static unsigned char s_ext_209d_1[0x2];
static unsigned char s_ext_209d_2[0x3d];
static unsigned char k_gtos_jp_ctrl_steer_max_prompt;
static unsigned char s_ext_20dd_1[0x2];
static unsigned char s_ext_20dd_2[0x21];
static unsigned char k_gtos_jp_ctrl_steer_opp_max_prompt;
static unsigned char s_ext_2101_1[0x2];
static unsigned char s_ext_2101_2[0x4];
static unsigned char s_ext_2101_3[0x1f];
static unsigned char k_gtos_jp_calib_steer_center_help;
static unsigned char s_ext_2127_1[0x23];
static unsigned char k_gtos_jp_calib_steer_margin_help;
static unsigned char s_ext_214b_1[0x4];
static unsigned char s_ext_214b_2[0x28];
static unsigned char k_gtos_jp_calib_steer_lock_help[0x2f];
static unsigned char k_gtos_jp_calib_accel_margin_help;
static unsigned char s_ext_21a7_1[0x2c];
static unsigned char k_gtos_jp_calib_accel_lock_help[0x4];
static unsigned char s_ext_21d4_1[0x2c];
static unsigned char k_gtos_jp_calib_brake_margin_help[0x4];
static unsigned char s_ext_2204_1[0x23];
static unsigned char k_gtos_jp_calib_brake_lock_help;
static unsigned char s_ext_222b_1[0x4];
static unsigned char s_ext_222b_2[0x2d];
static unsigned char k_gtos_jp_calib_exit_help;
static unsigned char s_ext_225d_1[0x2];
static unsigned char s_ext_225d_2[0x7];
static unsigned char k_gtos_jp_bonus_locked_qmark_str;
static unsigned char s_ext_2267_1;
static unsigned char k_gtos_jp_bonus_ending_movie_label;
static unsigned char s_ext_2269_1[0x2];
static unsigned char s_ext_2269_2[0x4];
static unsigned char s_ext_2269_3[0x12];
static unsigned char k_gtos_jp_bonus_gt_hifi_label[0x2];
static unsigned char s_ext_2282_1[0x4];
static unsigned char s_ext_2282_2[0x98];
static unsigned char g_gtos_preview_movie_ctx[0x50];
static unsigned char g_gtos_preview_movie_ring_q[0x10];
static unsigned char g_gtos_preview_movie_active;
static unsigned char g_gtos_eu_vsync_tick_flag;
static unsigned char s_ext_2381_1[0x2];
static unsigned char g_gtos_preview_movie_dct_buf[0x4];
static unsigned char g_gtos_preview_movie_delay[0x4];
static unsigned char g_gtos_preview_movie_rl_buf[0x4];
static unsigned char g_gtos_preview_movie_frames[0x4];
static unsigned char g_gtos_preview_movie_skip[0x4];
static unsigned char s_ext_2394_1[0x8];
static unsigned char g_gtos_car_sel_color_idx[0x4];
static unsigned char g_gtos_car_sel_rot_angle[0x4];
static unsigned char g_gtos_car_sel_color_count[0x8];
static unsigned char g_gtos_car_sel_p2_stats[0x10];
static unsigned char g_gtos_car_sel_img_slot;
static unsigned char g_gtos_car_sel_p2_img_slot;
static unsigned char s_ext_23c1_1[0x2];
static unsigned char s_ext_23c1_2[0x4];
static unsigned char s_ext_23c1_3[0x8];
static unsigned char g_gtos_car_sel_p1_stats[0x10];
static unsigned char g_gtos_car_sel_step_p1;
static unsigned char g_gtos_car_sel_step_p2;
static unsigned char s_ext_23e1_1[0x2];
static unsigned char g_gtos_options_ptr[0x4];
static unsigned char g_gtos_launch_replay_flag[0x8];
static unsigned char g_gtos_replay_card_buf_ptr[0x4];
static unsigned char g_gtos_replay_header_ptr[0x4];
static unsigned char s_ext_23f4_1[0x8];
static unsigned char g_gtos_replay_title_buf[0x125];
static unsigned char k_gt_tune_title_stabilizer;
static unsigned char s_ext_2525_1[0x2];
static unsigned char s_ext_2525_2[0x19];
static unsigned char k_gt_tune_title_brake_balance;
static unsigned char s_ext_2541_1[0x2];
static unsigned char s_ext_2541_2[0x4];
static unsigned char s_ext_2541_3[0x6b];
static unsigned char k_gt_tune_title_tires;
static unsigned char s_ext_25b3_1[0x4];
static unsigned char s_ext_25b3_2[0x13];
static unsigned char k_gt_tune_title_brake_type;
static unsigned char s_ext_25cb_1[0x4];
static unsigned char s_ext_25cb_2[0x16];
static unsigned char k_gt_tune_title_suspension_type[0x2];
static unsigned char s_ext_25e6_1[0x1b];
static unsigned char k_gt_tune_title_computer;
static unsigned char s_ext_2603_1[0x4];
static unsigned char s_ext_2603_2[0xf];
static unsigned char k_gt_tune_title_turbine_type;
static unsigned char s_ext_2617_1[0x15];
static unsigned char k_gt_tune_title_na_tuning;
static unsigned char s_ext_262d_1[0x2];
static unsigned char s_ext_262d_2[0x1b];
static unsigned char k_gt_tune_title_gear_type;
static unsigned char s_ext_264b_1[0x4];
static unsigned char s_ext_264b_2[0x19];
static unsigned char k_gt_tune_title_flywheel;
static unsigned char s_ext_2669_1[0x2];
static unsigned char s_ext_2669_2[0x4];
static unsigned char s_ext_2669_3[0x18];
static unsigned char k_gt_tune_title_clutch[0x19];
static unsigned char k_gt_tune_title_drive_shaft;
static unsigned char s_ext_26a1_1[0x2];
static unsigned char s_ext_26a1_2[0x4];
static unsigned char s_ext_26a1_3[0x18];
static unsigned char k_gt_tune_title_muffler[0x21];
static unsigned char k_gt_tune_title_intercooler;
static unsigned char s_ext_26e1_1[0x2];
static unsigned char s_ext_26e1_2[0x4];
static unsigned char s_ext_26e1_3[0x19];
static unsigned char k_gtmain_mc_delete_setting_title;
static unsigned char s_ext_2701_1[0x2];
static unsigned char s_ext_2701_2[0x4];
static unsigned char s_ext_2701_3[0x10];
static unsigned char k_gtmain_mc_save_setting_title[0x18];
static unsigned char k_gtmain_mc_load_setting_title[0x2d];
static unsigned char k_gt_tune_desc_default_parts;
static unsigned char s_ext_275d_1[0x2];
static unsigned char s_ext_275d_2[0x255];
static unsigned char k_gt_tune_cur_tires;
static unsigned char s_ext_29b5_1[0x2];
static unsigned char s_ext_29b5_2[0x11];
static unsigned char k_gt_tune_cur_brake_type;
static unsigned char s_ext_29c9_1[0x2];
static unsigned char s_ext_29c9_2[0x4];
static unsigned char s_ext_29c9_3[0xc];
static unsigned char k_gt_tune_cur_brake_controller[0x4];
static unsigned char s_ext_29dc_1[0xf];
static unsigned char k_gt_tune_cur_suspension_type;
static unsigned char s_ext_29ef_1[0x18];
static unsigned char k_gt_tune_cur_stabilizers[0x1c];
static unsigned char k_gt_tune_cur_computer[0x4];
static unsigned char s_ext_2a24_1[0x11];
static unsigned char k_gt_tune_cur_turbine_type;
static unsigned char s_ext_2a39_1[0x2];
static unsigned char s_ext_2a39_2[0x4];
static unsigned char s_ext_2a39_3[0x10];
static unsigned char k_gt_tune_cur_na_tuning[0x21];
static unsigned char k_gt_tune_cur_gear_type;
static unsigned char s_ext_2a71_1[0x2];
static unsigned char s_ext_2a71_2[0x4];
static unsigned char s_ext_2a71_3[0x11];
static unsigned char k_gt_tune_cur_flywheel;
static unsigned char s_ext_2a89_1[0x2];
static unsigned char s_ext_2a89_2[0x4];
static unsigned char s_ext_2a89_3[0x13];
static unsigned char k_gt_tune_cur_clutch;
static unsigned char s_ext_2aa3_1[0x4];
static unsigned char s_ext_2aa3_2[0xf];
static unsigned char k_gt_tune_cur_drive_shaft;
static unsigned char s_ext_2ab7_1[0x1a];
static unsigned char k_gt_tune_cur_muffler[0x2];
static unsigned char s_ext_2ad2_1[0x4];
static unsigned char s_ext_2ad2_2[0x1e];
static unsigned char k_gt_tune_cur_intercooler[0x2];
static unsigned char s_ext_2af6_1[0x175];
static unsigned char k_gt_tune_desc_semi_racing_tires;
static unsigned char s_ext_2c6d_1[0x2];
static unsigned char s_ext_2c6d_2[0x20];
static unsigned char k_gt_tune_desc_racing_tires[0x17];
static unsigned char k_gt_tune_desc_carbon_brake_pads;
static unsigned char s_ext_2ca7_1[0x22];
static unsigned char k_gt_tune_desc_brake_balance[0x2];
static unsigned char s_ext_2cca_1[0x4];
static unsigned char s_ext_2cca_2[0x28];
static unsigned char k_gt_tune_desc_susp_street_spec[0x15];
static unsigned char k_gt_tune_desc_susp_circuit_spec;
static unsigned char s_ext_2d0d_1[0x2];
static unsigned char s_ext_2d0d_2[0x14];
static unsigned char k_gt_tune_desc_susp_full_custom[0x4];
static unsigned char s_ext_2d24_1[0x20];
static unsigned char k_gt_tune_desc_stabilizer_roll[0x1d];
static unsigned char k_gt_tune_desc_sports_computer;
static unsigned char s_ext_2d65_1[0x2];
static unsigned char s_ext_2d65_2[0x1a];
static unsigned char k_gt_tune_desc_lightly_modified[0x2];
static unsigned char s_ext_2d82_1[0x4];
static unsigned char s_ext_2d82_2[0x10];
static unsigned char k_gt_tune_desc_turbo_racing[0x29];
static unsigned char k_gt_tune_desc_turbo_0_400;
static unsigned char s_ext_2dc1_1[0x2];
static unsigned char s_ext_2dc1_2[0x4];
static unsigned char s_ext_2dc1_3[0x1d];
static unsigned char k_gt_tune_desc_turbo_max_speed;
static unsigned char s_ext_2de5_1[0x2];
static unsigned char s_ext_2de5_2[0x57];
static unsigned char k_gt_tune_desc_na_light_racing;
static unsigned char s_ext_2e3f_1[0x23];
static unsigned char k_gt_tune_desc_na_heavy_racing;
static unsigned char s_ext_2e63_1[0x4];
static unsigned char s_ext_2e63_2[0x23];
static unsigned char k_gt_tune_desc_gear_close_ratio;
static unsigned char s_ext_2e8b_1[0x4];
static unsigned char s_ext_2e8b_2[0x1d];
static unsigned char k_gt_tune_desc_gear_super_close;
static unsigned char s_ext_2ead_1[0x2];
static unsigned char s_ext_2ead_2[0x25];
static unsigned char k_gt_tune_desc_gear_full_custom;
static unsigned char s_ext_2ed5_1[0x2];
static unsigned char s_ext_2ed5_2[0x1d];
static unsigned char k_gt_tune_desc_flywheel_response;
static unsigned char s_ext_2ef5_1[0x2];
static unsigned char s_ext_2ef5_2[0x1e];
static unsigned char k_gt_tune_desc_clutch_power[0x2];
static unsigned char s_ext_2f16_1[0x12];
static unsigned char k_gt_tune_desc_clutch_twin_blade[0x2];
static unsigned char s_ext_2f2a_1[0x4];
static unsigned char s_ext_2f2a_2[0x1c];
static unsigned char k_gt_tune_desc_clutch_triple_blade[0x4];
static unsigned char s_ext_2f4c_1[0x20];
static unsigned char k_gt_tune_desc_carbon_prop_shaft[0x21];
static unsigned char k_gt_tune_desc_muffler_sports;
static unsigned char s_ext_2f91_1[0x2];
static unsigned char s_ext_2f91_2[0x4];
static unsigned char s_ext_2f91_3[0x13];
static unsigned char k_gt_tune_desc_muffler_competition;
static unsigned char s_ext_2fab_1[0x4];
static unsigned char s_ext_2fab_2[0x18];
static unsigned char k_gt_tune_desc_muffler_racing[0x24];
static unsigned char k_gt_tune_desc_intercooler_high_cap[0x4];
static unsigned char s_ext_2fec_1[0x24];
static unsigned char g_gtmain_us_current_car_ptr[0x4];
static unsigned char g_gtmain_jp_owned_parts_ptr[0x4];
static unsigned char g_gtos_default_part_mask_0;
static unsigned char g_gtos_default_part_mask_1;
static unsigned char g_gtos_default_part_mask_2;
static unsigned char g_gtos_default_part_mask_3;
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtos_eu_cd_last_status[0x8];
static unsigned char g_gtos_frame_vsync_cb[0x4];
static unsigned char g_gtos_frame_vsync_count[0x4];
static unsigned char g_gtos_frame_loop_desc[0x4];
static unsigned char g_gtos_frame_total_vsyncs[0x4];
static unsigned char g_gtos_mdec_work_ptr[0x10];
static unsigned char g_gtos_cd_toc_info[0xd0];
static unsigned char g_gtos_font_state[0x8];
static unsigned char g_gtos_font_base_clut[0x4];
static unsigned char g_gtos_font_color_code[0x2];
static unsigned char g_gtos_font_color_rgb_hi;
static unsigned char g_gtos_font_prim_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtos_font_ot_tail[0x4];
static unsigned char g_gtos_font_active_clut[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtos_us_font_glyph_spacing[0x2];
static unsigned char g_gtos_cd_read_rem_bytes[0x4];
static unsigned char g_gtos_cd_read_cur_lba[0x4];
static unsigned char g_gtos_cd_read_dst_ptr[0x8];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gpu_pkt_buf_idx[0x8];
static unsigned char g_disp_state[0xfc];
static unsigned char g_gtmain_active_draw_buf_idx[0x4];
static unsigned char s_ext_326c_1[0x10];
static unsigned char g_ot_pool_state[0x14];
static unsigned char g_gtos_xa_cur_lba[0x4];
static unsigned char g_gtos_xa_interleave_mask[0x4];
static unsigned char g_gtos_xa_start_lba[0x4];
static unsigned char g_gtos_xa_track_end_lba[0x4];
static unsigned char g_gtos_xa_filter_mode[0x4];
static unsigned char s_ext_32a4_1[0x8];
static unsigned char g_iso_sector_buf[0x800];
static unsigned char g_gtos_cd_cached_dir_path[0x80];
static unsigned char g_gtos_mc_event_handles[0x24];
static unsigned char g_gtos_session_vsync_ticks[0x4];
static unsigned char g_gtos_global_vsync_ticks[0x4];
static unsigned char g_gtos_mc_busy_vsync_cb[0x4];
static unsigned char g_gtos_pad_mgr_state[0x60];
static unsigned char g_gtos_pad_dma_bufs[0x80];
static unsigned char g_pad_snapshot_buf[0x80];
static unsigned char _startTime[0x4];
static unsigned char _waitTime[0x4];
static unsigned char s_ext_3cc4_1[0x8];
static unsigned char gtos_state[0x3d];
static unsigned char g_gtos_eu_selected_language;
static unsigned char s_ext_3d0d_1;
static unsigned char g_gtos_title_next_action;
static unsigned char g_gtos_save_game_ram[0x61fc];
static unsigned char g_gtmain_arcade_records_bss[0x4];
static unsigned char s_ext_9f0c_1[0x13c];
static unsigned char g_gtos_arcade_tt_records[0x4];
static unsigned char s_ext_a04c_1[0x59c];
static unsigned char g_gtos_arcade_hifi_records[0x4];
static unsigned char s_ext_a5ec_1[0x218];
static unsigned char g_gtos_arcade_clear_badges[0x20];
static unsigned char g_gtos_us_options_struct_buf[0xf];
static unsigned char g_gtos_bgm_volume_level;
static unsigned char g_gtos_sfx_volume_level[0x1a];
static unsigned char g_gtos_pad_cfg_profiles[0x2];
static unsigned char s_ext_a852_1[0x4];
static unsigned char s_ext_a852_2[0x5c];
static unsigned char g_gtos_save_game_edc[0x4];
static unsigned char s_ext_a8b4_1[0xc];
static unsigned char g_gtos_exec_launch_kind;
static unsigned char g_gtos_exec_arcade_mode;
static unsigned char s_ext_a8c5_1[0x2];
static unsigned char g_gtos_exec_course_id;
static unsigned char g_gtos_exec_difficulty;
static unsigned char g_gtos_exec_p1_car_id[0x2];
static unsigned char g_gtos_exec_p1_car_color[0x2];
static unsigned char g_gtos_exec_p1_gear_type;
static unsigned char g_gtos_exec_p1_drift_flag;
static unsigned char g_gtos_exec_p2_car_id[0x2];
static unsigned char g_gtos_exec_p2_car_color[0x2];
static unsigned char g_gtos_exec_p2_gear_type;
static unsigned char g_gtos_exec_p2_drift_flag;
static unsigned char s_ext_a8d5_1[0x2];
static unsigned char s_ext_a8d5_2[0xb4];
static unsigned char g_gtos_frame_lcg_rng_seed[0x4];
static unsigned char s_ext_a98c_1[0x20];
static unsigned char replays[0x194];
static unsigned char g_gtos_replay_hdr_course_id[0x4];
static unsigned char s_ext_ab44_1[0x8];
static unsigned char g_gtos_replay_hdr_car_id[0xc4];
static unsigned char g_gtos_replay_hdr_event_id;
static unsigned char g_gtos_replay_hdr_test_idx;
static unsigned char s_ext_ac15_1[0x2];
static unsigned char s_ext_ac15_2[0xc8];
static unsigned char g_gtos_replay_hdr_exec_mode;
static unsigned char g_gtos_replay_hdr_game_mode;
static unsigned char g_gtos_replay_hdr_special_id[0x2];
static unsigned char s_ext_ace2_1[0x4];
static unsigned char s_ext_ace2_2[0x201c];
static unsigned char ghost_replay[0x4];
static unsigned char s_ext_cd04_1[0x93a4];
static unsigned char g_gtos_eu_shared_scratch_buf[0x4];
static unsigned char s_eu_shared_scratch_buf_body[0x97fc];
static unsigned char g_gtos_carcade_hdr_buf[0x4];
static unsigned char s_carcade_hdr_buf_body[0xffc];
static unsigned char g_gtos_arcade_inst_bank_buf[0x4];
static unsigned char s_arcade_inst_bank_buf_body[0xffc];
static unsigned char g_gtos_arcade_seq_bank_buf[0x4];
static unsigned char s_arcade_seq_bank_buf_body[0x7fc];
static unsigned char g_gtos_intro_movie_buf1[0x4];
static unsigned char s_intro_movie_buf1_body[0x57fc];
static unsigned char g_gtos_arcade_archive_buf[0x4];
static unsigned char s_arcade_archive_buf_body[0x1fc];
static unsigned char g_gtos_demo_replay_dir[0x4];
static unsigned char s_demo_replay_dir_body[0x65fc];
static unsigned char g_gtos_intro_movie_ring_pool[0x4];
static unsigned char s_intro_movie_ring_pool_body[0x95ffc];
static unsigned char g_gtos_p1_car_model_buf[0x4];
static unsigned char s_p1_car_model_buf_body[0x5ffc];
static unsigned char g_gtos_p2_car_model_buf[0x4];
static unsigned char s_p2_car_model_buf_body[0x5ffc];
static unsigned char g_gtos_p1_car_tex_buf[0x4];
static unsigned char s_p1_car_tex_buf_body[0xbffc];
static unsigned char g_gtos_p2_car_tex_buf[0x4];
static unsigned char s_p2_car_tex_buf_body[0xbffc];
static unsigned char g_gtos_ot_double_buf[0x4];
static unsigned char s_ot_double_buf_body[0x9ffc];
static unsigned char g_gtos_gpu_pkt_pool0[0x4];
static unsigned char s_gpu_pkt_pool0_body[0x872c];
static unsigned char g_gtos_mdec_still_rl_buf[0x4];
static unsigned char s_mdec_still_rl_buf_body[0x78cc];
static unsigned char g_gtos_gpu_pkt_pool1[0x4];
static unsigned char s_gpu_pkt_pool1_body[0xfffc];
static unsigned char g_gtos_mc_save_area[0x4];
static unsigned char s_mc_save_area_body[0x1effc];
static unsigned char g_gtos_mc_op_ctx[0x4];
static unsigned char s_mc_op_ctx_body[0x4];
static unsigned char g_gtos_us_mc_op_mode;
static unsigned char g_gtos_us_mc_op_is_load;
static unsigned char s_us_mc_op_is_load_body[0x2];
static unsigned char s_us_mc_op_is_load_body_b[0x46];
static unsigned char g_gtos_mc_op_replay_size[0x2];
static unsigned char s_mc_op_replay_size_body[0x4];
static unsigned char g_gtmain_mc_replay_submode[0x4];
static unsigned char s_mc_replay_submode_body[0x9];
static unsigned char g_gtos_us_mc_op_allow_cancel;
static unsigned char s_us_mc_op_allow_cancel_body[0x2];
static unsigned char s_us_mc_op_allow_cancel_body_b[0x4];
static unsigned char s_us_mc_op_allow_cancel_body_c[0x440];
static unsigned char g_gtos_mc_draw_cb[0x1b54];
static unsigned char g_gtmain_shared_kanji_cache[0x4];
static unsigned char s_shared_kanji_cache_body[0x82c];
static unsigned char g_gtmain_shared_kanji_cache_end[0x4];
static unsigned char s_shared_kanji_cache_end_body[0x6f00];
static unsigned char __CTOR_LIST__[0xc];
static unsigned char __DTOR_LIST__[0x4];

asm(
    "\t.globl\tg_gtos_loc_strings_buf\n"
    "\t.globl\tg_gtos_localized_text_buf\ng_gtos_localized_text_buf = g_gtos_loc_strings_buf\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\n"
    "\t.globl\tg_gtos_loc_str_mc_slot1_us\n"
    "\t.globl\tg_gtos_loc_str_mc_slot2_us\n"
    "\t.globl\tg_gtos_loc_str_mc_slot_change_us\n"
    "\t.globl\tg_gtos_loc_str_mc_exit_us\n"
    "\t.globl\tg_gtos_loc_str_mc_yes_us\n"
    "\t.globl\tg_gtos_loc_str_mc_no_us\n"
    "\t.globl\tg_gtos_loc_str_autoload_base_us\n"
    "\t.globl\tg_gtos_loc_str_mc_slot1_help_us\n"
    "\t.globl\tg_gtos_us_mc_slot2_desc_str\n"
    "\t.globl\tg_gtos_us_mc_choose_other_slot_str\n"
    "\t.globl\tg_gtos_us_mc_format_choice_str\n"
    "\t.globl\tg_gtos_us_mc_save_again_choice_str\n"
    "\t.globl\tg_gtos_us_mc_cancel_choice_str\n"
    "\t.globl\tg_gtos_us_mc_load_choice_str\n"
    "\t.globl\tg_gtos_us_mc_load_again_choice_str\n"
    "\t.globl\tg_gtos_us_mc_try_again_choice_str\n"
    "\t.globl\tg_gtos_us_mc_overwrite_choice_str\n"
    "\t.globl\tk_osk_end_key_str\n"
    "\t.globl\tk_gtos_str_2p_battle_jp\n"
    "\t.globl\tk_gtos_str_exit_jp\n"
    "\t.globl\tg_gtos_us_ctrl_exit_label\ng_gtos_us_ctrl_exit_label = k_gtos_str_exit_jp\n"
    "\t.globl\tk_gtos_str_ps_unit_jp\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\n"
    "\t.globl\tk_gt_tune_group_suspension\n"
    "\t.globl\tk_gt_tune_group_engine\n"
    "\t.globl\tk_gt_tune_group_drivetrain\n"
    "\t.globl\tk_gt_tune_group_aspiration\n"
    "\t.globl\tg_gtos_us_ctrl_brakes_label\n"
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
    "\t.globl\tg_gtos_us_replay_new_file_label\ng_gtos_us_replay_new_file_label = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_us_replay_exit_entry_label\ng_gtos_us_replay_exit_entry_label = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_us_replay_ok_entry_label\n"
    "\t.globl\tg_gtos_us_replay_time_trial_label\n"
    "\t.globl\tg_gtos_us_replay_accel_400m_label\n"
    "\t.globl\tg_gtos_us_replay_accel_1000m_label\n"
    "\t.globl\tg_gtos_us_replay_max_speed_label\n"
    "\t.globl\tg_gtos_us_replay_test_course_label\n"
    "\t.globl\tg_gtos_us_replay_license_label\n"
    "\t.globl\tg_gtos_us_replay_license_b_fmt\n"
    "\t.globl\tk_gtos_mc_rename_complete_status_jp\n"
    "\t.globl\tg_gtos_us_replay_license_ia_fmt\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_rpl_mc_str_8\n"
    "\t.globl\tg_rpl_mc_str_1\n"
    "\t.globl\tg_rpl_mc_str_2\n"
    "\t.globl\tg_rpl_mc_str_4\n"
    "\t.globl\tg_rpl_mc_str_3\n"
    "\t.globl\tg_rpl_mc_str_5\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\n"
    "\t.globl\tk_gtos_replay_delete_prompt\n"
    "\t.globl\tk_gtos_replay_delete_prompt_negcon\n"
    "\t.globl\tk_gtos_jp_mc_need_sector_fmt\n"
    "\t.globl\tk_gtos_jp_mc_files_free_sector_fmt\n"
    "\t.globl\tg_gtos_us_mc_sector_unit_str\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\n"
    "\t.globl\tg_us_cup_bss_10\n"
    "\t.globl\tg_us_cup_bss_0\n"
    "\t.globl\tg_us_cup_bss_1\n"
    "\t.globl\tg_us_cup_bss_2\n"
    "\t.globl\tg_us_cup_bss_3\n"
    "\t.globl\tg_us_cup_bss_4\n"
    "\t.globl\tg_us_cup_bss_5\n"
    "\t.globl\tg_us_cup_bss_6\n"
    "\t.globl\tg_us_cup_bss_7\n"
    "\t.globl\tg_us_cup_bss_8\n"
    "\t.globl\tg_us_cup_bss_9\n"
    "\t.globl\tg_us_cup_bss_11\n"
    "\t.globl\tg_us_cup_bss_12\n"
    "\t.globl\tg_us_cup_bss_13\n"
    "\t.globl\tg_us_cup_bss_14\n"
    "\t.globl\tg_us_cup_bss_15\n"
    "\t.globl\tg_us_cup_bss_16\n"
    "\t.globl\tg_us_cup_bss_17\n"
    "\t.globl\t_que\n"
    "\t.globl\t_spu_RQ\n"
    "\t.globl\tg_gtos_arcade_car_color_cnt\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtos_us_active_input_state_ptr\ng_gtos_us_active_input_state_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtos_menu_ctx_storage\n"
    "\t.globl\tg_gtos_lang_select_menu_ctx_buf\ng_gtos_lang_select_menu_ctx_buf = g_gtos_menu_ctx_storage\n"
    "\t.globl\tg_gtos_menu_stack_depth\n"
    "\t.globl\tg_gtos_menu_viewport_w\n"
    "\t.globl\tg_gtos_menu_viewport_h\n"
    "\t.globl\tg_gtos_menu_grid_cols\n"
    "\t.globl\tg_gtos_menu_grid_rows\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\n"
    "\t.globl\tg_gtos_arcade_course_sprs\n"
    "\t.globl\tg_gtos_menu_cmd\n"
    "\t.globl\tg_gtos_main_menu_dest_id\n"
    "\t.globl\tg_gtos_menu_cmd_selection\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\n"
    "\t.globl\tg_gtos_menu_cmd_course\n"
    "\t.globl\tg_gtos_arcade_file_archive\n"
    "\t.globl\tg_gtos_carcade_slots\n"
    "\t.globl\tg_gtos_localized_course_str_buf\n"
    "\t.globl\tg_demo_title_str\n"
    "\t.globl\tk_gtos_jp_replay_watch_help\n"
    "\t.globl\tk_gtos_jp_replay_rename_help\n"
    "\t.globl\tk_gtos_jp_replay_delete_help\n"
    "\t.globl\tk_gtos_jp_replay_exit_help\n"
    "\t.globl\tk_gtos_jp_replay_demo_help\n"
    "\t.globl\tg_opt_title_str\n"
    "\t.globl\tk_gtos_jp_car_class_label\n"
    "\t.globl\tg_gtos_us_car_stat_labels\n"
    "\t.globl\tg_gtos_us_ctrl_accel_label\n"
    "\t.globl\tg_gtos_us_change_color_label\n"
    "\t.globl\tk_gtos_jp_record_total_label\n"
    "\t.globl\tg_gtos_us_versus_player_labels\n"
    "\t.globl\tg_gtos_us_no_records_label\n"
    "\t.globl\tk_gtos_jp_opt_sound_label\n"
    "\t.globl\tg_gtos_view_status_heading_str\n"
    "\t.globl\tg_gtos_us_dpad_assign_hint\n"
    "\t.globl\tk_gtos_jp_opt_default_label\n"
    "\t.globl\tk_gtos_jp_ctrl_digital_label\n"
    "\t.globl\tg_gtos_us_ctrl_gauge_sublabels\n"
    "\t.globl\tg_gtos_us_ctrl_steering_label\n"
    "\t.globl\tg_gtos_us_ctrl_push_r_hint\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_max_prompt\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_opp_max_prompt\n"
    "\t.globl\tk_gtos_jp_calib_steer_center_help\n"
    "\t.globl\tk_gtos_jp_calib_steer_margin_help\n"
    "\t.globl\tk_gtos_jp_calib_steer_lock_help\n"
    "\t.globl\tk_gtos_jp_calib_accel_margin_help\n"
    "\t.globl\tk_gtos_jp_calib_accel_lock_help\n"
    "\t.globl\tk_gtos_jp_calib_brake_margin_help\n"
    "\t.globl\tk_gtos_jp_calib_brake_lock_help\n"
    "\t.globl\tk_gtos_jp_calib_exit_help\n"
    "\t.globl\tk_gtos_jp_bonus_locked_qmark_str\n"
    "\t.globl\tk_gtos_jp_bonus_ending_movie_label\n"
    "\t.globl\tk_gtos_jp_bonus_gt_hifi_label\n"
    "\t.globl\tg_gtos_preview_movie_ctx\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\n"
    "\t.globl\tg_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = g_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_us_transition_active_flag\ng_gtos_us_transition_active_flag = g_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\n"
    "\t.globl\tg_gtos_preview_movie_delay\n"
    "\t.globl\tg_gtos_us_transition_countdown\ng_gtos_us_transition_countdown = g_gtos_preview_movie_delay\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\n"
    "\t.globl\tg_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = g_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = g_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_car_sel_color_idx\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\n"
    "\t.globl\tg_gtos_car_sel_color_count\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\n"
    "\t.globl\tg_gtos_car_sel_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\n"
    "\t.globl\tg_gtos_car_sel_step_p1\n"
    "\t.globl\tg_gtos_us_versus_p1_ready_flag\ng_gtos_us_versus_p1_ready_flag = g_gtos_car_sel_step_p1\n"
    "\t.globl\tg_gtos_car_sel_step_p2\n"
    "\t.globl\tg_gtos_us_versus_p2_ready_flag\ng_gtos_us_versus_p2_ready_flag = g_gtos_car_sel_step_p2\n"
    "\t.globl\tg_gtos_options_ptr\n"
    "\t.globl\tg_gtos_active_options_ptr\ng_gtos_active_options_ptr = g_gtos_options_ptr\n"
    "\t.globl\tg_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = g_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_us_replay_work_buf_ptr\ng_gtos_us_replay_work_buf_ptr = g_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_us_replay_header_ptr\ng_gtos_us_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_title_buf\n"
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
    "\t.globl\tg_gtmain_us_current_car_ptr\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = g_gtmain_us_current_car_ptr\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_us_owned_parts_ptr\ng_gtmain_us_owned_parts_ptr = g_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtmain_us_default_parts_buf\ng_gtmain_us_default_parts_buf = g_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtos_default_part_mask_1\n"
    "\t.globl\tg_gtos_default_part_mask_2\n"
    "\t.globl\tg_gtos_default_part_mask_3\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\n"
    "\t.globl\tg_gtos_frame_vsync_count\n"
    "\t.globl\tg_gtos_frame_loop_desc\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\n"
    "\t.globl\tg_gtos_mdec_work_ptr\n"
    "\t.globl\tg_gtos_cd_toc_info\n"
    "\t.globl\tg_gtos_font_state\n"
    "\t.globl\tg_gtos_font_base_clut\n"
    "\t.globl\tg_gtos_font_color_code\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\n"
    "\t.globl\tg_gtos_font_prim_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtos_font_ot_tail\n"
    "\t.globl\tg_gtos_font_active_clut\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtos_us_font_glyph_spacing\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_disp_state\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_gtos_xa_cur_lba\n"
    "\t.globl\tg_gtos_xa_interleave_mask\n"
    "\t.globl\tg_gtos_xa_start_lba\n"
    "\t.globl\tg_gtos_xa_track_end_lba\n"
    "\t.globl\tg_gtos_xa_filter_mode\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\n"
    "\t.globl\tg_gtos_mc_event_handles\n"
    "\t.globl\tg_gtos_session_vsync_ticks\n"
    "\t.globl\tg_gtos_global_vsync_ticks\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\n"
    "\t.globl\tg_gtos_pad_mgr_state\n"
    "\t.globl\tg_gtos_pad_dma_bufs\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\t_startTime\n"
    "\t.globl\t_waitTime\n"
    "\t.globl\tgtos_state\n"
    "\t.globl\tg_gtos_us_session_state_base\ng_gtos_us_session_state_base = gtos_state\n"
    "\t.globl\tg_gtos_eu_selected_language\n"
    "\t.globl\tg_gtos_us_selected_language\ng_gtos_us_selected_language = g_gtos_eu_selected_language\n"
    "\t.globl\tg_gtos_title_next_action\n"
    "\t.globl\tg_gtos_us_boot_resume_target\ng_gtos_us_boot_resume_target = g_gtos_title_next_action\n"
    "\t.globl\tg_gtos_save_game_ram\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtos_arcade_tt_records\n"
    "\t.globl\tg_gtos_arcade_hifi_records\n"
    "\t.globl\tg_gtos_arcade_clear_badges\n"
    "\t.globl\tg_gtos_us_options_struct_buf\n"
    "\t.globl\tg_gtos_bgm_volume_level\n"
    "\t.globl\tg_gtos_sfx_volume_level\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\n"
    "\t.globl\tg_gtos_us_ctrl_profiles_buf\ng_gtos_us_ctrl_profiles_buf = g_gtos_pad_cfg_profiles\n"
    "\t.globl\tg_gtos_save_game_edc\n"
    "\t.globl\tg_gtos_exec_launch_kind\n"
    "\t.globl\tg_gtos_us_menu_entered_flag\ng_gtos_us_menu_entered_flag = g_gtos_exec_launch_kind\n"
    "\t.globl\tg_gtos_exec_arcade_mode\n"
    "\t.globl\tg_gtos_exec_course_id\n"
    "\t.globl\tg_gtos_exec_difficulty\n"
    "\t.globl\tg_gtos_exec_p1_car_id\n"
    "\t.globl\tg_gtos_exec_p1_car_color\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\n"
    "\t.globl\tg_gtos_exec_p2_car_id\n"
    "\t.globl\tg_gtos_exec_p2_car_color\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\n"
    "\t.globl\tg_gtos_frame_lcg_rng_seed\n"
    "\t.globl\treplays\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\n"
    "\t.globl\tghost_replay\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\n"
    "\t.globl\tg_gtos_us_shared_scratch_buf\ng_gtos_us_shared_scratch_buf = g_gtos_eu_shared_scratch_buf\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\n"
    "\t.globl\tg_gtos_intro_movie_buf1\n"
    "\t.globl\tg_gtos_arcade_archive_buf\n"
    "\t.globl\tg_gtos_demo_replay_dir\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\n"
    "\t.globl\tg_gtos_p1_car_model_buf\n"
    "\t.globl\tg_gtos_p2_car_model_buf\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtos_eu_mc_save_area\ng_gtos_eu_mc_save_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tgtos_mc_op_state\ngtos_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtos_us_mc_op_mode\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = g_gtos_us_mc_op_mode\n"
    "\t.globl\tg_gtos_us_mc_op_is_load\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = g_gtos_us_mc_op_is_load\n"
    "\t.globl\tg_gtos_mc_op_replay_size\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtos_us_mc_op_allow_cancel\n"
    "\t.globl\tg_gtos_mc_draw_cb\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\t__DTOR_LIST__\n"
);
#elif GT_LOCALE_EU
static unsigned char g_gtos_loc_strings_buf[0xa];
static unsigned char k_gtos_mc_title_save_replay_jp[0x2];
static unsigned char s_ext_a_1[0x4];
static unsigned char s_ext_a_2[0xe];
static unsigned char k_gtmain_mc_delete_replay_title[0x2];
static unsigned char s_ext_1e_1[0x10];
static unsigned char k_gtmain_mc_edit_replay_title[0x19];
static unsigned char k_gtos_mc_title_load_replay_jp;
static unsigned char s_ext_49_1[0x2];
static unsigned char s_ext_49_2[0x4];
static unsigned char s_ext_49_3[0x9];
static unsigned char k_gtos_mc_title_load_ghost_jp;
static unsigned char s_ext_59_1[0x2];
static unsigned char s_ext_59_2[0x4];
static unsigned char s_ext_59_3[0x13];
static unsigned char g_gtos_eu_mc_slot1_choice_str;
static unsigned char s_ext_73_1[0x4];
static unsigned char s_ext_73_2[0x8];
static unsigned char g_gtos_eu_mc_slot2_choice_str[0xd];
static unsigned char g_gtos_eu_mc_change_slot_choice_str;
static unsigned char s_ext_8d_1[0x2];
static unsigned char s_ext_8d_2[0xb];
static unsigned char g_gtos_eu_mc_exit_choice_str;
static unsigned char s_ext_9b_1[0x4];
static unsigned char s_ext_9b_2[0x3];
static unsigned char g_gtos_eu_mc_yes_choice_str;
static unsigned char s_ext_a3_1[0x2];
static unsigned char s_ext_a3_2;
static unsigned char g_gtos_eu_mc_no_choice_str;
static unsigned char s_ext_a7_1[0x4];
static unsigned char g_gtos_loc_str_autoload_base_us[0x4];
static unsigned char s_ext_ac_1[0x43];
static unsigned char g_gtos_eu_mc_slot1_desc_str;
static unsigned char s_ext_f3_1[0x4];
static unsigned char s_ext_f3_2[0x10];
static unsigned char g_gtos_eu_mc_slot2_desc_str[0x15];
static unsigned char g_gtos_eu_mc_choose_other_slot_str;
static unsigned char s_ext_11d_1[0x2];
static unsigned char s_ext_11d_2[0xe4];
static unsigned char g_gtos_eu_mc_format_choice_str[0x4];
static unsigned char s_ext_204_1[0xfe];
static unsigned char g_gtos_eu_mc_save_again_choice_str[0x2];
static unsigned char s_ext_306_1[0x15];
static unsigned char g_gtos_eu_mc_cancel_choice_str;
static unsigned char s_ext_31d_1[0x2];
static unsigned char s_ext_31d_2[0x1a];
static unsigned char g_gtos_eu_mc_load_choice_str[0x2];
static unsigned char s_ext_33a_1[0x4];
static unsigned char s_ext_33a_2[0x129];
static unsigned char g_gtos_eu_mc_load_again_choice_str;
static unsigned char s_ext_469_1[0x2];
static unsigned char s_ext_469_2[0x4];
static unsigned char s_ext_469_3[0x58];
static unsigned char g_gtos_eu_mc_complete_choice_str[0x9a];
static unsigned char g_gtos_eu_mc_try_again_choice_str[0x2];
static unsigned char s_ext_562_1[0x4];
static unsigned char s_ext_562_2[0x71];
static unsigned char g_gtos_eu_mc_overwrite_choice_str;
static unsigned char s_ext_5d9_1[0x2];
static unsigned char s_ext_5d9_2[0x4];
static unsigned char s_ext_5d9_3[0x82];
static unsigned char k_osk_end_key_str[0x2];
static unsigned char s_ext_662_1[0x4];
static unsigned char s_ext_662_2[0x21];
static unsigned char k_gtos_str_2p_battle_jp;
static unsigned char s_ext_689_1[0x2];
static unsigned char s_ext_689_2[0x4];
static unsigned char s_ext_689_3[0x1a5];
static unsigned char k_gtos_str_exit_jp;
static unsigned char s_ext_835_1[0x2];
static unsigned char s_ext_835_2[0x3e6];
static unsigned char k_gtos_str_ps_unit_jp[0x2];
static unsigned char s_ext_c1e_1[0x5f];
static unsigned char k_gtmain_mc_files_free_fmt;
static unsigned char s_ext_c7f_1[0x121];
static unsigned char k_gt_tune_group_suspension;
static unsigned char s_ext_da1_1[0x2];
static unsigned char s_ext_da1_2[0x4];
static unsigned char s_ext_da1_3[0x5];
static unsigned char k_gt_tune_group_engine;
static unsigned char s_ext_dad_1[0x2];
static unsigned char s_ext_dad_2[0x12];
static unsigned char k_gt_tune_group_drivetrain[0x2];
static unsigned char s_ext_dc2_1[0x4];
static unsigned char s_ext_dc2_2[0xa];
static unsigned char k_gt_tune_group_aspiration[0x2];
static unsigned char s_ext_dd2_1[0x4];
static unsigned char s_ext_dd2_2[0x71];
static unsigned char g_gtos_eu_ctrl_brakes_label;
static unsigned char s_ext_e49_1[0x2];
static unsigned char s_ext_e49_2[0x4];
static unsigned char s_ext_e49_3[0x40];
static unsigned char k_gt_tune_lbl_tires[0x19];
static unsigned char k_gt_tune_lbl_brake_type;
static unsigned char s_ext_ea9_1[0x2];
static unsigned char s_ext_ea9_2[0x4];
static unsigned char s_ext_ea9_3[0x9];
static unsigned char k_gt_tune_lbl_brake_controller;
static unsigned char s_ext_eb9_1[0x2];
static unsigned char s_ext_eb9_2[0x4];
static unsigned char s_ext_eb9_3[0xc];
static unsigned char k_gt_tune_lbl_suspension_type[0x4];
static unsigned char s_ext_ecc_1[0xe];
static unsigned char k_gt_tune_lbl_computer[0x2];
static unsigned char s_ext_ede_1[0x9];
static unsigned char k_gt_tune_lbl_turbine_type;
static unsigned char s_ext_ee9_1[0x2];
static unsigned char s_ext_ee9_2[0x4];
static unsigned char s_ext_ee9_3[0x8];
static unsigned char k_gt_tune_lbl_na_tuning[0x28];
static unsigned char k_gt_tune_lbl_gear_type[0xf];
static unsigned char k_gt_tune_lbl_flywheel;
static unsigned char s_ext_f2f_1[0xe];
static unsigned char k_gt_tune_lbl_clutch[0x2];
static unsigned char s_ext_f3e_1[0x8];
static unsigned char k_gt_tune_lbl_drive_shaft[0x10];
static unsigned char k_gt_tune_lbl_muffler_air_filter[0x14];
static unsigned char k_gt_tune_lbl_intercooler[0x4];
static unsigned char s_ext_f6c_1[0x3d];
static unsigned char k_gt_tune_lbl_front_stabilizer;
static unsigned char s_ext_fad_1[0x2];
static unsigned char s_ext_fad_2[0x11];
static unsigned char k_gt_tune_lbl_rear_stabilizer;
static unsigned char s_ext_fc1_1[0x2];
static unsigned char s_ext_fc1_2[0x4];
static unsigned char s_ext_fc1_3[0xd];
static unsigned char k_gt_tune_lbl_normal;
static unsigned char s_ext_fd5_1[0x2];
static unsigned char s_ext_fd5_2[0x11];
static unsigned char k_gt_tune_lbl_semi_r_hh;
static unsigned char s_ext_fe9_1[0x2];
static unsigned char s_ext_fe9_2[0x4];
static unsigned char s_ext_fe9_3[0xa];
static unsigned char k_gt_tune_lbl_semi_r_sh[0x2];
static unsigned char s_ext_ffa_1[0x4];
static unsigned char s_ext_ffa_2[0xb];
static unsigned char k_gt_tune_lbl_semi_r_hs;
static unsigned char s_ext_100b_1[0x4];
static unsigned char s_ext_100b_2[0xc];
static unsigned char k_gt_tune_lbl_semi_r_ss[0x4];
static unsigned char s_ext_101c_1[0xd];
static unsigned char k_gt_tune_lbl_racing_hh;
static unsigned char s_ext_102d_1[0x2];
static unsigned char s_ext_102d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_sh;
static unsigned char s_ext_103d_1[0x2];
static unsigned char s_ext_103d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_hs;
static unsigned char s_ext_104d_1[0x2];
static unsigned char s_ext_104d_2[0xd];
static unsigned char k_gt_tune_lbl_racing_ss;
static unsigned char s_ext_105d_1[0x2];
static unsigned char s_ext_105d_2[0xd];
static unsigned char k_gt_tune_lbl_racing;
static unsigned char s_ext_106d_1[0x2];
static unsigned char s_ext_106d_2[0xa];
static unsigned char k_gt_tune_lbl_sports[0x2];
static unsigned char s_ext_107a_1[0x4];
static unsigned char s_ext_107a_2[0x4];
static unsigned char k_gt_tune_lbl_semi_racing[0x4];
static unsigned char s_ext_1084_1[0x9];
static unsigned char k_gt_tune_lbl_racing_support;
static unsigned char s_ext_1091_1[0x2];
static unsigned char s_ext_1091_2[0x4];
static unsigned char s_ext_1091_3[0x8];
static unsigned char k_gt_tune_lbl_soft[0x8];
static unsigned char k_gt_tune_lbl_medium[0x7];
static unsigned char k_gt_tune_lbl_hard;
static unsigned char s_ext_10af_1[0x4];
static unsigned char k_gt_tune_lbl_tuned_rom[0x4];
static unsigned char s_ext_10b4_1[0xe];
static unsigned char k_gt_tune_lbl_spec1[0x2];
static unsigned char s_ext_10c6_1[0x8];
static unsigned char k_gt_tune_lbl_spec2[0xa];
static unsigned char k_gt_tune_lbl_spec3[0x2];
static unsigned char s_ext_10da_1[0x4];
static unsigned char s_ext_10da_2[0x4];
static unsigned char k_gt_tune_lbl_spec4[0x4];
static unsigned char s_ext_10e4_1[0x6];
static unsigned char k_gt_tune_lbl_stage1[0x2];
static unsigned char s_ext_10ee_1[0x6];
static unsigned char k_gt_tune_lbl_stage2[0x2];
static unsigned char s_ext_10f6_1[0x6];
static unsigned char k_gt_tune_lbl_stage3[0x2];
static unsigned char s_ext_10fe_1[0x6];
static unsigned char k_gt_tune_lbl_close[0x2];
static unsigned char s_ext_1106_1[0xa];
static unsigned char k_gt_tune_lbl_super_close[0x2];
static unsigned char s_ext_1112_1[0x4];
static unsigned char s_ext_1112_2[0xc];
static unsigned char k_gt_tune_lbl_single[0x4];
static unsigned char s_ext_1124_1[0x4];
static unsigned char k_gt_tune_lbl_twin[0x4];
static unsigned char s_ext_112c_1[0x4];
static unsigned char k_gt_tune_lbl_triple[0x4];
static unsigned char s_ext_1134_1[0x5];
static unsigned char k_gt_tune_lbl_carbon;
static unsigned char s_ext_113d_1[0x2];
static unsigned char s_ext_113d_2[0x9];
static unsigned char k_gtmain_mc_save_game_label;
static unsigned char s_ext_1149_1[0x2];
static unsigned char s_ext_1149_2[0x4];
static unsigned char s_ext_1149_3[0xc];
static unsigned char k_gtmain_mc_load_game_label[0x4];
static unsigned char s_ext_115c_1[0xd];
static unsigned char k_gtmain_eu_mc_new_file_label;
static unsigned char s_ext_116d_1[0x2];
static unsigned char s_ext_116d_2[0x11];
static unsigned char k_gtmain_eu_mc_exit_label;
static unsigned char s_ext_1181_1[0x2];
static unsigned char s_ext_1181_2[0x4];
static unsigned char s_ext_1181_3[0x5];
static unsigned char g_gtos_eu_replay_ok_entry_label;
static unsigned char s_ext_118d_1[0x2];
static unsigned char s_ext_118d_2[0x5];
static unsigned char g_gtos_eu_replay_time_trial_label;
static unsigned char s_ext_1195_1[0x2];
static unsigned char s_ext_1195_2[0x11];
static unsigned char g_gtos_eu_replay_accel_400m_label;
static unsigned char s_ext_11a9_1[0x2];
static unsigned char s_ext_11a9_2[0x2];
static unsigned char s_ext_11a9_3;
static unsigned char g_gtos_eu_replay_accel_1000m_label;
static unsigned char s_ext_11af_1[0x6];
static unsigned char g_gtos_eu_replay_max_speed_label[0x2];
static unsigned char s_ext_11b6_1[0x22];
static unsigned char g_gtos_eu_replay_test_course_label[0x2];
static unsigned char s_ext_11da_1[0x4];
static unsigned char s_ext_11da_2[0xd];
static unsigned char g_gtos_eu_replay_license_label;
static unsigned char s_ext_11ed_1[0x2];
static unsigned char s_ext_11ed_2[0x6];
static unsigned char g_gtos_eu_replay_license_b_fmt[0x2];
static unsigned char s_ext_11f6_1[0xc];
static unsigned char g_gtos_eu_replay_license_a_fmt[0x4];
static unsigned char s_ext_1204_1[0xa];
static unsigned char g_gtos_eu_replay_license_ia_fmt[0x2];
static unsigned char s_ext_1212_1[0x4];
static unsigned char s_ext_1212_2[0x9];
static unsigned char k_gtmain_mc_other_car_file_txt;
static unsigned char s_ext_1221_1[0x2];
static unsigned char s_ext_1221_2[0x4];
static unsigned char s_ext_1221_3[0x1e];
static unsigned char k_gtmain_mc_missing_parts_txt[0x2];
static unsigned char s_ext_1246_1[0x1a];
static unsigned char k_gtmain_mc_can_load_txt[0x2];
static unsigned char s_ext_1262_1[0x4];
static unsigned char s_ext_1262_2[0xe];
static unsigned char k_gtmain_eu_mc_overwrite_txt[0x2];
static unsigned char s_ext_1276_1[0xd];
static unsigned char k_gtmain_eu_mc_cancel_txt;
static unsigned char s_ext_1285_1[0x2];
static unsigned char s_ext_1285_2[0x5];
static unsigned char k_gtmain_eu_mc_new_file_txt;
static unsigned char s_ext_128d_1[0x2];
static unsigned char s_ext_128d_2[0x11];
static unsigned char g_rpl_mc_str_8;
static unsigned char s_ext_12a1_1[0x2];
static unsigned char s_ext_12a1_2[0x4];
static unsigned char s_ext_12a1_3[0x3];
static unsigned char g_rpl_mc_str_1;
static unsigned char s_ext_12ab_1[0x4];
static unsigned char s_ext_12ab_2[0x5];
static unsigned char g_rpl_mc_str_2;
static unsigned char s_ext_12b5_1[0x2];
static unsigned char s_ext_12b5_2[0xc];
static unsigned char g_rpl_mc_str_4[0x4];
static unsigned char s_ext_12c4_1[0x1e];
static unsigned char g_rpl_mc_str_3[0x2];
static unsigned char s_ext_12e6_1[0x10];
static unsigned char g_rpl_mc_str_5[0x27];
static unsigned char g_gtmain_eu_mc_replay_blocks_hdr;
static unsigned char s_ext_131f_1[0x3c];
static unsigned char k_gtos_replay_delete_prompt[0x4];
static unsigned char s_ext_135c_1[0x1b];
static unsigned char k_gtos_replay_delete_prompt_negcon;
static unsigned char s_ext_137b_1[0x4];
static unsigned char s_ext_137b_2[0x17];
static unsigned char k_gtos_jp_mc_need_sector_fmt;
static unsigned char s_ext_1397_1[0x19];
static unsigned char k_gtos_jp_mc_files_free_sector_fmt;
static unsigned char s_ext_13b1_1[0x2];
static unsigned char s_ext_13b1_2[0x4];
static unsigned char s_ext_13b1_3[0x20];
static unsigned char g_gtos_eu_mc_sector_unit_str[0x8];
static unsigned char k_gtmain_mc_slot_number_fmt[0x7];
static unsigned char g_eu_cup_bss_10;
static unsigned char s_ext_13e7_1[0x11];
static unsigned char g_eu_cup_bss_0;
static unsigned char s_ext_13f9_1[0x2];
static unsigned char s_ext_13f9_2[0x4];
static unsigned char s_ext_13f9_3[0x5];
static unsigned char g_eu_cup_bss_1;
static unsigned char s_ext_1405_1[0x2];
static unsigned char s_ext_1405_2[0xa];
static unsigned char g_eu_cup_bss_2[0x2];
static unsigned char s_ext_1412_1[0x4];
static unsigned char s_ext_1412_2[0x2];
static unsigned char g_eu_cup_bss_3[0x2];
static unsigned char s_ext_141a_1[0x4];
static unsigned char s_ext_141a_2[0x4];
static unsigned char g_eu_cup_bss_4[0x4];
static unsigned char s_ext_1424_1[0xc];
static unsigned char g_eu_cup_bss_5[0x4];
static unsigned char s_ext_1434_1[0x11];
static unsigned char g_eu_cup_bss_6;
static unsigned char s_ext_1449_1[0x2];
static unsigned char s_ext_1449_2[0x4];
static unsigned char s_ext_1449_3[0x7];
static unsigned char g_eu_cup_bss_7;
static unsigned char s_ext_1457_1[0x7];
static unsigned char g_eu_cup_bss_8;
static unsigned char s_ext_145f_1[0x7];
static unsigned char g_eu_cup_bss_9;
static unsigned char s_ext_1467_1[0x9];
static unsigned char g_eu_cup_bss_11;
static unsigned char s_ext_1471_1[0x2];
static unsigned char s_ext_1471_2[0x4];
static unsigned char s_ext_1471_3[0x3];
static unsigned char g_eu_cup_bss_12;
static unsigned char s_ext_147b_1[0x4];
static unsigned char s_ext_147b_2[0xf];
static unsigned char g_eu_cup_bss_13;
static unsigned char s_ext_148f_1[0x12];
static unsigned char g_eu_cup_bss_14[0x2];
static unsigned char s_ext_14a2_1[0x4];
static unsigned char s_ext_14a2_2[0x8];
static unsigned char g_eu_cup_bss_15[0x10];
static unsigned char g_eu_cup_bss_16[0xe];
static unsigned char g_eu_cup_bss_17[0x2];
static unsigned char s_ext_14ce_1[0x20];
static unsigned char _que[0x172];
static unsigned char k_gtos_jp_replay_watch_help[0x2];
static unsigned char s_ext_1662_1[0x4];
static unsigned char s_ext_1662_2[0x8];
static unsigned char _spu_RQ[0x6];
static unsigned char k_gtos_jp_replay_rename_help[0x2];
static unsigned char s_ext_1676_1[0x18];
static unsigned char g_gtos_arcade_car_color_cnt[0x4];
static unsigned char k_gtos_jp_replay_delete_help[0x4];
static unsigned char s_ext_1694_1[0x1a];
static unsigned char k_gtos_jp_replay_exit_help[0x2];
static unsigned char s_ext_16b2_1[0x4];
static unsigned char g_gtos_active_menu_ctx;
static unsigned char k_gtos_jp_replay_demo_help;
static unsigned char s_ext_16b9_1[0x2];
static unsigned char s_ext_16b9_2[0x4];
static unsigned char g_gtos_menu_ctx_storage[0x100];
static unsigned char g_gtos_menu_stack_depth[0xa];
static unsigned char g_gtos_menu_viewport_w[0x2];
static unsigned char g_gtos_menu_viewport_h[0x2];
static unsigned char g_gtos_menu_grid_cols[0x2];
static unsigned char g_gtos_menu_grid_rows[0x2];
static unsigned char g_gtos_menu_bg_scroll_flag[0x2];
static unsigned char s_ext_17d2_1[0x4];
static unsigned char s_ext_17d2_2[0x38];
static unsigned char g_gtos_carcade_p2_stage_buf[0x4];
static unsigned char g_gtos_carcade_p1_stage_buf[0x4];
static unsigned char s_ext_1814_1[0x8];
static unsigned char g_gtos_arcade_bonus_course_sprs[0x30];
static unsigned char g_gtos_arcade_mode_banner_sprs[0x30];
static unsigned char g_gtos_arcade_course_sprs[0x80];
static unsigned char g_gtos_menu_cmd;
static unsigned char g_gtos_main_menu_dest_id;
static unsigned char g_gtos_menu_cmd_selection;
static unsigned char g_gtos_menu_cmd_maker_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_a;
static unsigned char g_gtos_menu_cmd_model_p1;
static unsigned char g_gtos_menu_cmd_model_p2;
static unsigned char g_gtos_menu_cmd_color_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_b;
static unsigned char g_gtos_menu_cmd_setting_p1;
static unsigned char g_gtos_menu_cmd_setting_p2;
static unsigned char g_gtos_menu_cmd_gear_p1;
static unsigned char g_gtos_menu_cmd_gear_p2;
static unsigned char g_gtos_menu_cmd_course;
static unsigned char s_ext_190d_1[0x2];
static unsigned char g_gtos_arcade_file_archive[0x10];
static unsigned char g_gtos_carcade_slots[0xa0];
static unsigned char g_gtos_localized_course_str_buf[0x63];
static unsigned char g_demo_title_str;
static unsigned char s_ext_1a23_1[0x4];
static unsigned char s_ext_1a23_2[0x15b];
static unsigned char g_opt_title_str;
static unsigned char s_ext_1b83_1[0x4];
static unsigned char s_ext_1b83_2[0x4c];
static unsigned char k_gtos_jp_car_class_label[0x4];
static unsigned char s_ext_1bd4_1[0x3];
static unsigned char g_gtos_eu_car_stat_labels;
static unsigned char s_ext_1bdb_1[0x4];
static unsigned char s_ext_1bdb_2[0x9];
static unsigned char g_gtos_eu_ctrl_accel_label;
static unsigned char s_ext_1be9_1[0x2];
static unsigned char s_ext_1be9_2[0x4];
static unsigned char s_ext_1be9_3[0x5b];
static unsigned char g_gtos_eu_change_color_label;
static unsigned char s_ext_1c4b_1[0x4];
static unsigned char s_ext_1c4b_2[0x67];
static unsigned char k_gtos_jp_calib_steer_center_help;
static unsigned char s_ext_1cb7_1[0x23];
static unsigned char k_gtos_jp_calib_steer_margin_help;
static unsigned char s_ext_1cdb_1[0x4];
static unsigned char s_ext_1cdb_2[0x28];
static unsigned char k_gtos_jp_calib_steer_lock_help[0x2f];
static unsigned char k_gtos_jp_calib_accel_margin_help;
static unsigned char s_ext_1d37_1[0x2];
static unsigned char k_gtos_jp_record_total_label[0x2];
static unsigned char s_ext_1d3a_1[0x4];
static unsigned char s_ext_1d3a_2[0x16];
static unsigned char g_gtos_us_versus_player_labels[0x2];
static unsigned char s_ext_1d56_1[0xc];
static unsigned char k_gtos_jp_calib_accel_lock_help[0x4];
static unsigned char s_ext_1d64_1[0xe];
static unsigned char g_gtos_eu_no_records_label[0x2];
static unsigned char s_ext_1d76_1[0x1c];
static unsigned char k_gtos_jp_calib_brake_margin_help[0x4];
static unsigned char s_ext_1d94_1[0x23];
static unsigned char k_gtos_jp_calib_brake_lock_help;
static unsigned char s_ext_1dbb_1[0x4];
static unsigned char s_ext_1dbb_2[0x2d];
static unsigned char k_gtos_jp_calib_exit_help;
static unsigned char s_ext_1ded_1[0x2];
static unsigned char s_ext_1ded_2[0x46];
static unsigned char k_gtos_jp_opt_sound_label[0x2];
static unsigned char s_ext_1e36_1[0x51];
static unsigned char g_gtos_view_status_heading_str;
static unsigned char s_ext_1e89_1[0x2];
static unsigned char s_ext_1e89_2[0x4];
static unsigned char s_ext_1e89_3[0xdf];
static unsigned char g_gtos_eu_dpad_assign_hint;
static unsigned char s_ext_1f6f_1[0x31];
static unsigned char k_gtos_jp_opt_default_label;
static unsigned char s_ext_1fa1_1[0x2];
static unsigned char s_ext_1fa1_2[0x4];
static unsigned char s_ext_1fa1_3[0x12];
static unsigned char k_gtos_jp_ctrl_digital_label[0x2];
static unsigned char s_ext_1fba_1[0x4];
static unsigned char s_ext_1fba_2[0x22];
static unsigned char g_gtos_eu_ctrl_gauge_sublabels[0x2];
static unsigned char s_ext_1fe2_1[0x4];
static unsigned char s_ext_1fe2_2[0x1a];
static unsigned char g_gtos_eu_ctrl_steering_label[0x2];
static unsigned char s_ext_2002_1[0x4];
static unsigned char s_ext_2002_2[0x95];
static unsigned char g_gtos_eu_ctrl_push_r_hint;
static unsigned char s_ext_209d_1[0x2];
static unsigned char s_ext_209d_2[0x3d];
static unsigned char k_gtos_jp_ctrl_steer_max_prompt;
static unsigned char s_ext_20dd_1[0x2];
static unsigned char s_ext_20dd_2[0x21];
static unsigned char k_gtos_jp_ctrl_steer_opp_max_prompt;
static unsigned char s_ext_2101_1[0x2];
static unsigned char s_ext_2101_2[0x4];
static unsigned char s_ext_2101_3[0x15f];
static unsigned char k_gtos_jp_bonus_locked_qmark_str;
static unsigned char s_ext_2267_1;
static unsigned char k_gtos_jp_bonus_ending_movie_label;
static unsigned char s_ext_2269_1[0x2];
static unsigned char s_ext_2269_2[0x4];
static unsigned char s_ext_2269_3[0x12];
static unsigned char k_gtos_jp_bonus_gt_hifi_label[0x2];
static unsigned char s_ext_2282_1[0x4];
static unsigned char s_ext_2282_2[0x98];
static unsigned char g_gtos_preview_movie_ctx[0x50];
static unsigned char g_gtos_preview_movie_ring_q[0x10];
static unsigned char g_gtos_preview_movie_active;
static unsigned char g_gtos_eu_vsync_tick_flag;
static unsigned char s_ext_2381_1[0x2];
static unsigned char g_gtos_preview_movie_dct_buf[0x4];
static unsigned char g_gtos_preview_movie_delay[0x4];
static unsigned char g_gtos_preview_movie_rl_buf[0x4];
static unsigned char g_gtos_preview_movie_frames[0x4];
static unsigned char g_gtos_preview_movie_skip[0x4];
static unsigned char s_ext_2394_1[0x8];
static unsigned char g_gtos_car_sel_color_idx[0x4];
static unsigned char g_gtos_car_sel_rot_angle[0x4];
static unsigned char g_gtos_car_sel_color_count[0x8];
static unsigned char g_gtos_car_sel_p2_stats[0x10];
static unsigned char g_gtos_car_sel_img_slot;
static unsigned char g_gtos_car_sel_p2_img_slot;
static unsigned char s_ext_23c1_1[0x2];
static unsigned char s_ext_23c1_2[0x4];
static unsigned char s_ext_23c1_3[0x8];
static unsigned char g_gtos_car_sel_p1_stats[0x10];
static unsigned char g_gtos_car_sel_step_p1;
static unsigned char g_gtos_car_sel_step_p2;
static unsigned char s_ext_23e1_1[0x2];
static unsigned char g_gtos_options_ptr[0x4];
static unsigned char g_gtos_launch_replay_flag[0x8];
static unsigned char g_gtos_replay_card_buf_ptr[0x4];
static unsigned char g_gtos_replay_header_ptr[0x4];
static unsigned char s_ext_23f4_1[0x8];
static unsigned char g_gtos_replay_title_buf[0x125];
static unsigned char k_gt_tune_title_stabilizer;
static unsigned char s_ext_2525_1[0x2];
static unsigned char s_ext_2525_2[0x19];
static unsigned char k_gt_tune_title_brake_balance;
static unsigned char s_ext_2541_1[0x2];
static unsigned char s_ext_2541_2[0x4];
static unsigned char s_ext_2541_3[0x6b];
static unsigned char k_gt_tune_title_tires;
static unsigned char s_ext_25b3_1[0x4];
static unsigned char s_ext_25b3_2[0x13];
static unsigned char k_gt_tune_title_brake_type;
static unsigned char s_ext_25cb_1[0x4];
static unsigned char s_ext_25cb_2[0x16];
static unsigned char k_gt_tune_title_suspension_type[0x2];
static unsigned char s_ext_25e6_1[0x1b];
static unsigned char k_gt_tune_title_computer;
static unsigned char s_ext_2603_1[0x4];
static unsigned char s_ext_2603_2[0xf];
static unsigned char k_gt_tune_title_turbine_type;
static unsigned char s_ext_2617_1[0x15];
static unsigned char k_gt_tune_title_na_tuning;
static unsigned char s_ext_262d_1[0x2];
static unsigned char s_ext_262d_2[0x1b];
static unsigned char k_gt_tune_title_gear_type;
static unsigned char s_ext_264b_1[0x4];
static unsigned char s_ext_264b_2[0x19];
static unsigned char k_gt_tune_title_flywheel;
static unsigned char s_ext_2669_1[0x2];
static unsigned char s_ext_2669_2[0x4];
static unsigned char s_ext_2669_3[0x18];
static unsigned char k_gt_tune_title_clutch[0x19];
static unsigned char k_gt_tune_title_drive_shaft;
static unsigned char s_ext_26a1_1[0x2];
static unsigned char s_ext_26a1_2[0x4];
static unsigned char s_ext_26a1_3[0x18];
static unsigned char k_gt_tune_title_muffler[0x21];
static unsigned char k_gt_tune_title_intercooler;
static unsigned char s_ext_26e1_1[0x2];
static unsigned char s_ext_26e1_2[0x4];
static unsigned char s_ext_26e1_3[0x19];
static unsigned char k_gtmain_mc_delete_setting_title;
static unsigned char s_ext_2701_1[0x2];
static unsigned char s_ext_2701_2[0x4];
static unsigned char s_ext_2701_3[0x10];
static unsigned char k_gtmain_mc_save_setting_title[0x18];
static unsigned char k_gtmain_mc_load_setting_title[0x2d];
static unsigned char k_gt_tune_desc_default_parts;
static unsigned char s_ext_275d_1[0x2];
static unsigned char s_ext_275d_2[0x255];
static unsigned char k_gt_tune_cur_tires;
static unsigned char s_ext_29b5_1[0x2];
static unsigned char s_ext_29b5_2[0x11];
static unsigned char k_gt_tune_cur_brake_type;
static unsigned char s_ext_29c9_1[0x2];
static unsigned char s_ext_29c9_2[0x4];
static unsigned char s_ext_29c9_3[0xc];
static unsigned char k_gt_tune_cur_brake_controller[0x4];
static unsigned char s_ext_29dc_1[0xf];
static unsigned char k_gt_tune_cur_suspension_type;
static unsigned char s_ext_29ef_1[0x18];
static unsigned char k_gt_tune_cur_stabilizers[0x1c];
static unsigned char k_gt_tune_cur_computer[0x4];
static unsigned char s_ext_2a24_1[0x11];
static unsigned char k_gt_tune_cur_turbine_type;
static unsigned char s_ext_2a39_1[0x2];
static unsigned char s_ext_2a39_2[0x4];
static unsigned char s_ext_2a39_3[0x10];
static unsigned char k_gt_tune_cur_na_tuning[0x21];
static unsigned char k_gt_tune_cur_gear_type;
static unsigned char s_ext_2a71_1[0x2];
static unsigned char s_ext_2a71_2[0x4];
static unsigned char s_ext_2a71_3[0x11];
static unsigned char k_gt_tune_cur_flywheel;
static unsigned char s_ext_2a89_1[0x2];
static unsigned char s_ext_2a89_2[0x4];
static unsigned char s_ext_2a89_3[0x13];
static unsigned char k_gt_tune_cur_clutch;
static unsigned char s_ext_2aa3_1[0x4];
static unsigned char s_ext_2aa3_2[0xf];
static unsigned char k_gt_tune_cur_drive_shaft;
static unsigned char s_ext_2ab7_1[0x1a];
static unsigned char k_gt_tune_cur_muffler[0x2];
static unsigned char s_ext_2ad2_1[0x4];
static unsigned char s_ext_2ad2_2[0x1e];
static unsigned char k_gt_tune_cur_intercooler[0x2];
static unsigned char s_ext_2af6_1[0x175];
static unsigned char k_gt_tune_desc_semi_racing_tires;
static unsigned char s_ext_2c6d_1[0x2];
static unsigned char s_ext_2c6d_2[0x20];
static unsigned char k_gt_tune_desc_racing_tires[0x17];
static unsigned char k_gt_tune_desc_carbon_brake_pads;
static unsigned char s_ext_2ca7_1[0x22];
static unsigned char k_gt_tune_desc_brake_balance[0x2];
static unsigned char s_ext_2cca_1[0x4];
static unsigned char s_ext_2cca_2[0x28];
static unsigned char k_gt_tune_desc_susp_street_spec[0x15];
static unsigned char k_gt_tune_desc_susp_circuit_spec;
static unsigned char s_ext_2d0d_1[0x2];
static unsigned char s_ext_2d0d_2[0x14];
static unsigned char k_gt_tune_desc_susp_full_custom[0x4];
static unsigned char s_ext_2d24_1[0x20];
static unsigned char k_gt_tune_desc_stabilizer_roll[0x1d];
static unsigned char k_gt_tune_desc_sports_computer;
static unsigned char s_ext_2d65_1[0x2];
static unsigned char s_ext_2d65_2[0x1a];
static unsigned char k_gt_tune_desc_lightly_modified[0x2];
static unsigned char s_ext_2d82_1[0x4];
static unsigned char s_ext_2d82_2[0x10];
static unsigned char k_gt_tune_desc_turbo_racing[0x29];
static unsigned char k_gt_tune_desc_turbo_0_400;
static unsigned char s_ext_2dc1_1[0x2];
static unsigned char s_ext_2dc1_2[0x4];
static unsigned char s_ext_2dc1_3[0x1d];
static unsigned char k_gt_tune_desc_turbo_max_speed;
static unsigned char s_ext_2de5_1[0x2];
static unsigned char s_ext_2de5_2[0x57];
static unsigned char k_gt_tune_desc_na_light_racing;
static unsigned char s_ext_2e3f_1[0x23];
static unsigned char k_gt_tune_desc_na_heavy_racing;
static unsigned char s_ext_2e63_1[0x4];
static unsigned char s_ext_2e63_2[0x23];
static unsigned char k_gt_tune_desc_gear_close_ratio;
static unsigned char s_ext_2e8b_1[0x4];
static unsigned char s_ext_2e8b_2[0x1d];
static unsigned char k_gt_tune_desc_gear_super_close;
static unsigned char s_ext_2ead_1[0x2];
static unsigned char s_ext_2ead_2[0x25];
static unsigned char k_gt_tune_desc_gear_full_custom;
static unsigned char s_ext_2ed5_1[0x2];
static unsigned char s_ext_2ed5_2[0x1d];
static unsigned char k_gt_tune_desc_flywheel_response;
static unsigned char s_ext_2ef5_1[0x2];
static unsigned char s_ext_2ef5_2[0x1e];
static unsigned char k_gt_tune_desc_clutch_power[0x2];
static unsigned char s_ext_2f16_1[0x12];
static unsigned char k_gt_tune_desc_clutch_twin_blade[0x2];
static unsigned char s_ext_2f2a_1[0x4];
static unsigned char s_ext_2f2a_2[0x1c];
static unsigned char k_gt_tune_desc_clutch_triple_blade[0x4];
static unsigned char s_ext_2f4c_1[0x20];
static unsigned char k_gt_tune_desc_carbon_prop_shaft[0x21];
static unsigned char k_gt_tune_desc_muffler_sports;
static unsigned char s_ext_2f91_1[0x2];
static unsigned char s_ext_2f91_2[0x4];
static unsigned char s_ext_2f91_3[0x13];
static unsigned char k_gt_tune_desc_muffler_competition;
static unsigned char s_ext_2fab_1[0x4];
static unsigned char s_ext_2fab_2[0x18];
static unsigned char k_gt_tune_desc_muffler_racing[0x24];
static unsigned char k_gt_tune_desc_intercooler_high_cap[0x4];
static unsigned char s_ext_2fec_1[0x24];
static unsigned char g_gtmain_eu_current_car_ptr[0x4];
static unsigned char g_gtmain_eu_owned_parts_ptr[0x4];
static unsigned char g_gtos_default_part_mask_0;
static unsigned char g_gtos_default_part_mask_1;
static unsigned char g_gtos_default_part_mask_2;
static unsigned char g_gtos_default_part_mask_3;
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtos_eu_cd_last_status[0x8];
static unsigned char g_gtos_frame_vsync_cb[0x4];
static unsigned char g_gtos_frame_vsync_count[0x4];
static unsigned char g_gtos_frame_loop_desc[0x4];
static unsigned char g_gtos_frame_total_vsyncs[0x4];
static unsigned char g_gtos_mdec_work_ptr[0x10];
static unsigned char g_gtos_cd_toc_info[0xd0];
static unsigned char g_gtos_font_state[0x8];
static unsigned char g_gtos_font_base_clut[0x4];
static unsigned char g_gtos_font_color_code[0x2];
static unsigned char g_gtos_font_color_rgb_hi;
static unsigned char g_gtos_font_prim_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtos_font_ot_tail[0x4];
static unsigned char g_gtos_font_active_clut[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtos_eu_font_glyph_spacing[0x2];
static unsigned char g_gtos_cd_read_rem_bytes[0x4];
static unsigned char g_gtos_cd_read_cur_lba[0x4];
static unsigned char g_gtos_cd_read_dst_ptr[0x8];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gpu_pkt_buf_idx[0x8];
static unsigned char g_disp_state[0xfc];
static unsigned char g_gtmain_active_draw_buf_idx[0x4];
static unsigned char s_ext_326c_1[0x10];
static unsigned char g_ot_pool_state[0x14];
static unsigned char g_gtos_xa_cur_lba[0x4];
static unsigned char g_gtos_xa_interleave_mask[0x4];
static unsigned char g_gtos_xa_start_lba[0x4];
static unsigned char g_gtos_xa_track_end_lba[0x4];
static unsigned char g_gtos_xa_filter_mode[0x4];
static unsigned char s_ext_32a4_1[0x8];
static unsigned char g_iso_sector_buf[0x800];
static unsigned char g_gtos_cd_cached_dir_path[0x80];
static unsigned char g_gtos_mc_event_handles[0x24];
static unsigned char g_gtos_session_vsync_ticks[0x4];
static unsigned char g_gtos_global_vsync_ticks[0x4];
static unsigned char g_gtos_mc_busy_vsync_cb[0x4];
static unsigned char g_gtos_pad_mgr_state[0x60];
static unsigned char g_gtos_pad_dma_bufs[0x80];
static unsigned char g_pad_snapshot_buf[0x80];
static unsigned char _startTime[0x4];
static unsigned char _waitTime[0x4];
static unsigned char s_ext_3cc4_1[0x8];
static unsigned char gtos_state[0x3d];
static unsigned char g_gtos_eu_selected_language;
static unsigned char s_ext_3d0d_1;
static unsigned char g_gtos_title_next_action;
static unsigned char g_gtos_save_game_ram[0x61fc];
static unsigned char g_gtmain_arcade_records_bss[0x4];
static unsigned char s_ext_9f0c_1[0x13c];
static unsigned char g_gtos_arcade_tt_records[0x4];
static unsigned char s_ext_a04c_1[0x59c];
static unsigned char g_gtos_arcade_hifi_records[0x4];
static unsigned char s_ext_a5ec_1[0x218];
static unsigned char g_gtos_arcade_clear_badges[0x2f];
static unsigned char g_gtos_bgm_volume_level;
static unsigned char g_gtos_sfx_volume_level[0x1a];
static unsigned char g_gtos_pad_cfg_profiles[0x2];
static unsigned char s_ext_a852_1[0x4];
static unsigned char s_ext_a852_2[0x5c];
static unsigned char g_gtos_save_game_edc[0x4];
static unsigned char s_ext_a8b4_1[0xc];
static unsigned char g_gtos_exec_launch_kind;
static unsigned char g_gtos_exec_arcade_mode;
static unsigned char s_ext_a8c5_1[0x2];
static unsigned char g_gtos_exec_course_id;
static unsigned char g_gtos_exec_difficulty;
static unsigned char g_gtos_exec_p1_car_id[0x2];
static unsigned char g_gtos_exec_p1_car_color[0x2];
static unsigned char g_gtos_exec_p1_gear_type;
static unsigned char g_gtos_exec_p1_drift_flag;
static unsigned char g_gtos_exec_p2_car_id[0x2];
static unsigned char g_gtos_exec_p2_car_color[0x2];
static unsigned char g_gtos_exec_p2_gear_type;
static unsigned char g_gtos_exec_p2_drift_flag;
static unsigned char s_ext_a8d5_1[0x2];
static unsigned char s_ext_a8d5_2[0xb4];
static unsigned char g_gtos_frame_lcg_rng_seed[0x4];
static unsigned char s_ext_a98c_1[0x20];
static unsigned char replays[0x194];
static unsigned char g_gtos_replay_hdr_course_id[0x4];
static unsigned char s_ext_ab44_1[0x8];
static unsigned char g_gtos_replay_hdr_car_id[0xc4];
static unsigned char g_gtos_replay_hdr_event_id;
static unsigned char g_gtos_replay_hdr_test_idx;
static unsigned char s_ext_ac15_1[0x2];
static unsigned char s_ext_ac15_2[0xc8];
static unsigned char g_gtos_replay_hdr_exec_mode;
static unsigned char g_gtos_replay_hdr_game_mode;
static unsigned char g_gtos_replay_hdr_special_id[0x2];
static unsigned char s_ext_ace2_1[0x4];
static unsigned char s_ext_ace2_2[0x201c];
static unsigned char ghost_replay[0x4];
static unsigned char s_ext_cd04_1[0x93a4];
static unsigned char g_gtos_eu_shared_scratch_buf[0x4];
static unsigned char s_eu_shared_scratch_buf_body[0x97fc];
static unsigned char g_gtos_carcade_hdr_buf[0x4];
static unsigned char s_carcade_hdr_buf_body[0xffc];
static unsigned char g_gtos_arcade_inst_bank_buf[0x4];
static unsigned char s_arcade_inst_bank_buf_body[0xffc];
static unsigned char g_gtos_arcade_seq_bank_buf[0x4];
static unsigned char s_arcade_seq_bank_buf_body[0x7fc];
static unsigned char g_gtos_intro_movie_buf1[0x4];
static unsigned char s_intro_movie_buf1_body[0x57fc];
static unsigned char g_gtos_arcade_archive_buf[0x4];
static unsigned char s_arcade_archive_buf_body[0x1fc];
static unsigned char g_gtos_demo_replay_dir[0x4];
static unsigned char s_demo_replay_dir_body[0x65fc];
static unsigned char g_gtos_intro_movie_ring_pool[0x4];
static unsigned char s_intro_movie_ring_pool_body[0x95ffc];
static unsigned char g_gtos_p1_car_model_buf[0x4];
static unsigned char s_p1_car_model_buf_body[0x5ffc];
static unsigned char g_gtos_p2_car_model_buf[0x4];
static unsigned char s_p2_car_model_buf_body[0x5ffc];
static unsigned char g_gtos_p1_car_tex_buf[0x4];
static unsigned char s_p1_car_tex_buf_body[0xbffc];
static unsigned char g_gtos_p2_car_tex_buf[0x4];
static unsigned char s_p2_car_tex_buf_body[0xbffc];
static unsigned char g_gtos_ot_double_buf[0x4];
static unsigned char s_ot_double_buf_body[0x9ffc];
static unsigned char g_gtos_gpu_pkt_pool0[0x4];
static unsigned char s_gpu_pkt_pool0_body[0x872c];
static unsigned char g_gtos_mdec_still_rl_buf[0x4];
static unsigned char s_mdec_still_rl_buf_body[0x78cc];
static unsigned char g_gtos_gpu_pkt_pool1[0x4];
static unsigned char s_gpu_pkt_pool1_body[0xfffc];
static unsigned char g_gtos_mc_save_area[0x4];
static unsigned char s_mc_save_area_body[0x1effc];
static unsigned char g_gtos_mc_op_ctx[0x4];
static unsigned char s_mc_op_ctx_body[0x4];
static unsigned char g_gtmain_mc_file_category;
static unsigned char g_gtmain_mc_load_mode_flag;
static unsigned char s_mc_load_mode_flag_body[0x2];
static unsigned char s_mc_load_mode_flag_body_b[0x46];
static unsigned char g_gtos_mc_op_replay_size[0x2];
static unsigned char s_mc_op_replay_size_body[0x4];
static unsigned char g_gtmain_mc_replay_submode[0x4];
static unsigned char s_mc_replay_submode_body[0x9];
static unsigned char g_gtos_eu_mc_op_allow_cancel;
static unsigned char s_eu_mc_op_allow_cancel_body[0x2];
static unsigned char s_eu_mc_op_allow_cancel_body_b[0x4];
static unsigned char s_eu_mc_op_allow_cancel_body_c[0x440];
static unsigned char g_gtos_mc_draw_cb[0x1b54];
static unsigned char g_gtmain_shared_kanji_cache[0x4];
static unsigned char s_shared_kanji_cache_body[0x82c];
static unsigned char g_gtmain_shared_kanji_cache_end[0x4];
static unsigned char s_shared_kanji_cache_end_body[0x6f00];
static unsigned char __CTOR_LIST__[0xc];
static unsigned char __DTOR_LIST__[0x4];

asm(
    "\t.globl\tg_gtos_loc_strings_buf\n"
    "\t.globl\tg_gtos_localized_text_buf\ng_gtos_localized_text_buf = g_gtos_loc_strings_buf\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\n"
    "\t.globl\tg_gtos_eu_mc_slot1_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_slot2_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_change_slot_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_exit_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_yes_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_no_choice_str\n"
    "\t.globl\tg_gtos_loc_str_autoload_base_us\n"
    "\t.globl\tg_gtos_eu_mc_slot1_desc_str\n"
    "\t.globl\tg_gtos_eu_mc_slot2_desc_str\n"
    "\t.globl\tg_gtos_eu_mc_choose_other_slot_str\n"
    "\t.globl\tg_gtos_eu_mc_format_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_save_again_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_cancel_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_load_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_load_again_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_complete_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_try_again_choice_str\n"
    "\t.globl\tg_gtos_eu_mc_overwrite_choice_str\n"
    "\t.globl\tk_osk_end_key_str\n"
    "\t.globl\tk_gtos_str_2p_battle_jp\n"
    "\t.globl\tk_gtos_str_exit_jp\n"
    "\t.globl\tg_gtos_eu_ctrl_exit_label\ng_gtos_eu_ctrl_exit_label = k_gtos_str_exit_jp\n"
    "\t.globl\tk_gtos_str_ps_unit_jp\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\n"
    "\t.globl\tk_gt_tune_group_suspension\n"
    "\t.globl\tk_gt_tune_group_engine\n"
    "\t.globl\tk_gt_tune_group_drivetrain\n"
    "\t.globl\tk_gt_tune_group_aspiration\n"
    "\t.globl\tg_gtos_eu_ctrl_brakes_label\n"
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
    "\t.globl\tg_gtos_eu_replay_new_file_label\ng_gtos_eu_replay_new_file_label = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_eu_replay_exit_entry_label\ng_gtos_eu_replay_exit_entry_label = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_eu_replay_ok_entry_label\n"
    "\t.globl\tg_gtos_eu_replay_time_trial_label\n"
    "\t.globl\tg_gtos_eu_replay_accel_400m_label\n"
    "\t.globl\tg_gtos_eu_replay_accel_1000m_label\n"
    "\t.globl\tg_gtos_eu_replay_max_speed_label\n"
    "\t.globl\tg_gtos_eu_replay_test_course_label\n"
    "\t.globl\tg_gtos_eu_replay_license_label\n"
    "\t.globl\tg_gtos_eu_replay_license_b_fmt\n"
    "\t.globl\tg_gtos_eu_replay_license_a_fmt\n"
    "\t.globl\tg_gtos_eu_replay_license_ia_fmt\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_rpl_mc_str_8\n"
    "\t.globl\tg_rpl_mc_str_1\n"
    "\t.globl\tg_rpl_mc_str_2\n"
    "\t.globl\tg_rpl_mc_str_4\n"
    "\t.globl\tg_rpl_mc_str_3\n"
    "\t.globl\tg_rpl_mc_str_5\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\n"
    "\t.globl\tk_gtos_replay_delete_prompt\n"
    "\t.globl\tk_gtos_replay_delete_prompt_negcon\n"
    "\t.globl\tk_gtos_jp_mc_need_sector_fmt\n"
    "\t.globl\tk_gtos_jp_mc_files_free_sector_fmt\n"
    "\t.globl\tg_gtos_eu_mc_sector_unit_str\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\n"
    "\t.globl\tg_eu_cup_bss_10\n"
    "\t.globl\tg_eu_cup_bss_0\n"
    "\t.globl\tg_eu_cup_bss_1\n"
    "\t.globl\tg_eu_cup_bss_2\n"
    "\t.globl\tg_eu_cup_bss_3\n"
    "\t.globl\tg_eu_cup_bss_4\n"
    "\t.globl\tg_eu_cup_bss_5\n"
    "\t.globl\tg_eu_cup_bss_6\n"
    "\t.globl\tg_eu_cup_bss_7\n"
    "\t.globl\tg_eu_cup_bss_8\n"
    "\t.globl\tg_eu_cup_bss_9\n"
    "\t.globl\tg_eu_cup_bss_11\n"
    "\t.globl\tg_eu_cup_bss_12\n"
    "\t.globl\tg_eu_cup_bss_13\n"
    "\t.globl\tg_eu_cup_bss_14\n"
    "\t.globl\tg_eu_cup_bss_15\n"
    "\t.globl\tg_eu_cup_bss_16\n"
    "\t.globl\tg_eu_cup_bss_17\n"
    "\t.globl\t_que\n"
    "\t.globl\tk_gtos_jp_replay_watch_help\n"
    "\t.globl\t_spu_RQ\n"
    "\t.globl\tk_gtos_jp_replay_rename_help\n"
    "\t.globl\tg_gtos_arcade_car_color_cnt\n"
    "\t.globl\tk_gtos_jp_replay_delete_help\n"
    "\t.globl\tk_gtos_jp_replay_exit_help\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtos_eu_active_input_state_ptr\ng_gtos_eu_active_input_state_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tk_gtos_jp_replay_demo_help\n"
    "\t.globl\tg_gtos_menu_ctx_storage\n"
    "\t.globl\tg_gtos_lang_select_menu_ctx_buf\ng_gtos_lang_select_menu_ctx_buf = g_gtos_menu_ctx_storage\n"
    "\t.globl\tg_gtos_menu_stack_depth\n"
    "\t.globl\tg_gtos_menu_viewport_w\n"
    "\t.globl\tg_gtos_menu_viewport_h\n"
    "\t.globl\tg_gtos_menu_grid_cols\n"
    "\t.globl\tg_gtos_menu_grid_rows\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\n"
    "\t.globl\tg_gtos_arcade_course_sprs\n"
    "\t.globl\tg_gtos_menu_cmd\n"
    "\t.globl\tg_gtos_main_menu_dest_id\n"
    "\t.globl\tg_gtos_menu_cmd_selection\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\n"
    "\t.globl\tg_gtos_menu_cmd_course\n"
    "\t.globl\tg_gtos_arcade_file_archive\n"
    "\t.globl\tg_gtos_carcade_slots\n"
    "\t.globl\tg_gtos_localized_course_str_buf\n"
    "\t.globl\tg_demo_title_str\n"
    "\t.globl\tg_opt_title_str\n"
    "\t.globl\tk_gtos_jp_car_class_label\n"
    "\t.globl\tg_gtos_eu_car_stat_labels\n"
    "\t.globl\tg_gtos_eu_ctrl_accel_label\n"
    "\t.globl\tg_gtos_eu_change_color_label\n"
    "\t.globl\tk_gtos_jp_calib_steer_center_help\n"
    "\t.globl\tk_gtos_jp_calib_steer_margin_help\n"
    "\t.globl\tk_gtos_jp_calib_steer_lock_help\n"
    "\t.globl\tk_gtos_jp_calib_accel_margin_help\n"
    "\t.globl\tk_gtos_jp_record_total_label\n"
    "\t.globl\tg_gtos_us_versus_player_labels\n"
    "\t.globl\tk_gtos_jp_calib_accel_lock_help\n"
    "\t.globl\tg_gtos_eu_no_records_label\n"
    "\t.globl\tk_gtos_jp_calib_brake_margin_help\n"
    "\t.globl\tk_gtos_jp_calib_brake_lock_help\n"
    "\t.globl\tk_gtos_jp_calib_exit_help\n"
    "\t.globl\tk_gtos_jp_opt_sound_label\n"
    "\t.globl\tg_gtos_view_status_heading_str\n"
    "\t.globl\tg_gtos_eu_dpad_assign_hint\n"
    "\t.globl\tk_gtos_jp_opt_default_label\n"
    "\t.globl\tk_gtos_jp_ctrl_digital_label\n"
    "\t.globl\tg_gtos_eu_ctrl_gauge_sublabels\n"
    "\t.globl\tg_gtos_eu_ctrl_steering_label\n"
    "\t.globl\tg_gtos_eu_ctrl_push_r_hint\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_max_prompt\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_opp_max_prompt\n"
    "\t.globl\tk_gtos_jp_bonus_locked_qmark_str\n"
    "\t.globl\tk_gtos_jp_bonus_ending_movie_label\n"
    "\t.globl\tk_gtos_jp_bonus_gt_hifi_label\n"
    "\t.globl\tg_gtos_preview_movie_ctx\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\n"
    "\t.globl\tg_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = g_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\n"
    "\t.globl\tg_gtos_preview_movie_delay\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\n"
    "\t.globl\tg_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = g_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = g_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_car_sel_color_idx\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\n"
    "\t.globl\tg_gtos_car_sel_color_count\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\n"
    "\t.globl\tg_gtos_car_sel_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\n"
    "\t.globl\tg_gtos_car_sel_step_p1\n"
    "\t.globl\tg_gtos_eu_versus_p1_ready_flag\ng_gtos_eu_versus_p1_ready_flag = g_gtos_car_sel_step_p1\n"
    "\t.globl\tg_gtos_car_sel_step_p2\n"
    "\t.globl\tg_gtos_us_versus_p2_ready_flag\ng_gtos_us_versus_p2_ready_flag = g_gtos_car_sel_step_p2\n"
    "\t.globl\tg_gtos_options_ptr\n"
    "\t.globl\tg_gtos_active_options_ptr\ng_gtos_active_options_ptr = g_gtos_options_ptr\n"
    "\t.globl\tg_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = g_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_eu_replay_work_buf_ptr\ng_gtos_eu_replay_work_buf_ptr = g_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_eu_replay_header_ptr\ng_gtos_eu_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_title_buf\n"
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
    "\t.globl\tg_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\ng_gtmain_jp_owned_parts_ptr = g_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtmain_eu_default_parts_buf\ng_gtmain_eu_default_parts_buf = g_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtos_default_part_mask_1\n"
    "\t.globl\tg_gtos_default_part_mask_2\n"
    "\t.globl\tg_gtos_default_part_mask_3\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\n"
    "\t.globl\tg_gtos_frame_vsync_count\n"
    "\t.globl\tg_gtos_frame_loop_desc\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\n"
    "\t.globl\tg_gtos_mdec_work_ptr\n"
    "\t.globl\tg_gtos_cd_toc_info\n"
    "\t.globl\tg_gtos_font_state\n"
    "\t.globl\tg_gtos_font_base_clut\n"
    "\t.globl\tg_gtos_font_color_code\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\n"
    "\t.globl\tg_gtos_font_prim_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtos_font_ot_tail\n"
    "\t.globl\tg_gtos_font_active_clut\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtos_eu_font_glyph_spacing\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_disp_state\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_gtos_xa_cur_lba\n"
    "\t.globl\tg_gtos_xa_interleave_mask\n"
    "\t.globl\tg_gtos_xa_start_lba\n"
    "\t.globl\tg_gtos_xa_track_end_lba\n"
    "\t.globl\tg_gtos_xa_filter_mode\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\n"
    "\t.globl\tg_gtos_mc_event_handles\n"
    "\t.globl\tg_gtos_session_vsync_ticks\n"
    "\t.globl\tg_gtos_global_vsync_ticks\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\n"
    "\t.globl\tg_gtos_eu_vsync_callback_ptr\ng_gtos_eu_vsync_callback_ptr = g_gtos_mc_busy_vsync_cb\n"
    "\t.globl\tg_gtos_pad_mgr_state\n"
    "\t.globl\tg_gtos_pad_dma_bufs\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\t_startTime\n"
    "\t.globl\t_waitTime\n"
    "\t.globl\tgtos_state\n"
    "\t.globl\tg_gtos_eu_session_state_base\ng_gtos_eu_session_state_base = gtos_state\n"
    "\t.globl\tg_gtos_eu_selected_language\n"
    "\t.globl\tg_gtos_us_selected_language\ng_gtos_us_selected_language = g_gtos_eu_selected_language\n"
    "\t.globl\tg_gtos_title_next_action\n"
    "\t.globl\tg_gtos_eu_boot_resume_target\ng_gtos_eu_boot_resume_target = g_gtos_title_next_action\n"
    "\t.globl\tg_gtos_save_game_ram\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtos_arcade_tt_records\n"
    "\t.globl\tg_gtos_arcade_hifi_records\n"
    "\t.globl\tg_gtos_arcade_clear_badges\n"
    "\t.globl\tg_gtos_bgm_volume_level\n"
    "\t.globl\tg_gtos_sfx_volume_level\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\n"
    "\t.globl\tg_gtos_eu_ctrl_profiles_buf\ng_gtos_eu_ctrl_profiles_buf = g_gtos_pad_cfg_profiles\n"
    "\t.globl\tg_gtos_save_game_edc\n"
    "\t.globl\tg_gtos_exec_launch_kind\n"
    "\t.globl\tg_gtos_eu_menu_entered_flag\ng_gtos_eu_menu_entered_flag = g_gtos_exec_launch_kind\n"
    "\t.globl\tg_gtos_exec_arcade_mode\n"
    "\t.globl\tg_gtos_exec_course_id\n"
    "\t.globl\tg_gtos_exec_difficulty\n"
    "\t.globl\tg_gtos_exec_p1_car_id\n"
    "\t.globl\tg_gtos_exec_p1_car_color\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\n"
    "\t.globl\tg_gtos_exec_p2_car_id\n"
    "\t.globl\tg_gtos_exec_p2_car_color\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\n"
    "\t.globl\tg_gtos_frame_lcg_rng_seed\n"
    "\t.globl\treplays\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\n"
    "\t.globl\tghost_replay\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\n"
    "\t.globl\tg_gtos_intro_movie_buf1\n"
    "\t.globl\tg_gtos_arcade_archive_buf\n"
    "\t.globl\tg_gtos_demo_replay_dir\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\n"
    "\t.globl\tg_gtos_p1_car_model_buf\n"
    "\t.globl\tg_gtos_p2_car_model_buf\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtos_eu_mc_save_area\ng_gtos_eu_mc_save_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tgtos_mc_op_state\ngtos_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\n"
    "\t.globl\tg_gtos_mc_op_replay_size\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtos_eu_mc_op_allow_cancel\n"
    "\t.globl\tg_gtos_mc_draw_cb\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\t__DTOR_LIST__\n"
);
#else
static unsigned char g_crt_main_argc[0x4];
static unsigned char g_crt_main_argv[0x4];
static unsigned char s_ext_4_1[0x8];
static unsigned char _padFuncNextPort[0x4];
static unsigned char _padFuncGetTxd[0x4];
static unsigned char _padFuncPort2Info[0x8];
static unsigned char _que[0x180];
static unsigned char _padFuncClrInfo[0x4];
static unsigned char _padFuncChkEng[0x4];
static unsigned char _padFuncPtr2Port[0x4];
static unsigned char _padFuncCurrLimit[0x4];
static unsigned char _spu_RQ[0x14];
static unsigned char _padFuncSendAuto[0x4];
static unsigned char s_ext_1c4_1[0x8];
static unsigned char g_gtos_arcade_car_color_cnt[0x30];
static unsigned char g_gtos_carcade_slots[0xa0];
static unsigned char g_gtos_arcade_jp_class_sprs[0x30];
static unsigned char g_gtos_carcade_p2_stage_buf[0x4];
static unsigned char g_gtos_carcade_p1_stage_buf[0x4];
static unsigned char s_ext_2d4_1[0x8];
static unsigned char g_gtos_arcade_bonus_course_sprs[0x30];
static unsigned char g_gtos_arcade_mode_banner_sprs[0x30];
static unsigned char g_gtos_arcade_course_sprs[0x80];
static unsigned char g_gtos_menu_cmd;
static unsigned char g_gtos_main_menu_dest_id;
static unsigned char g_gtos_menu_cmd_selection;
static unsigned char g_gtos_menu_cmd_maker_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_a;
static unsigned char g_gtos_menu_cmd_model_p1;
static unsigned char g_gtos_menu_cmd_model_p2;
static unsigned char g_gtos_menu_cmd_color_p1;
static unsigned char g_gtos_menu_cmd_pad_p1_b;
static unsigned char g_gtos_menu_cmd_setting_p1;
static unsigned char g_gtos_menu_cmd_setting_p2;
static unsigned char g_gtos_menu_cmd_gear_p1;
static unsigned char g_gtos_menu_cmd_gear_p2;
static unsigned char g_gtos_menu_cmd_course;
static unsigned char s_ext_3cd_1[0x2];
static unsigned char g_gtos_arcade_file_archive[0x10];
static unsigned char g_gtos_preview_movie_ctx[0x50];
static unsigned char g_gtos_preview_movie_ring_q[0x10];
static unsigned char g_gtos_preview_movie_active;
static unsigned char g_gtos_eu_vsync_tick_flag;
static unsigned char s_ext_441_1[0x2];
static unsigned char g_gtos_preview_movie_dct_buf[0x4];
static unsigned char g_gtos_preview_movie_delay[0x4];
static unsigned char g_gtos_preview_movie_rl_buf[0x4];
static unsigned char g_gtos_preview_movie_frames[0x4];
static unsigned char g_gtos_preview_movie_skip[0x4];
static unsigned char g_gtos_active_menu_ctx[0x8];
static unsigned char g_gtos_car_sel_color_idx[0x4];
static unsigned char g_gtos_car_sel_rot_angle[0x4];
static unsigned char g_gtos_car_sel_color_count[0x8];
static unsigned char g_gtos_car_sel_p2_stats[0x10];
static unsigned char g_gtos_car_sel_img_slot;
static unsigned char g_gtos_car_sel_p2_img_slot;
static unsigned char s_ext_481_1[0x2];
static unsigned char s_ext_481_2[0x4];
static unsigned char s_ext_481_3[0x8];
static unsigned char g_gtos_car_sel_p1_stats[0x10];
static unsigned char g_gtos_car_sel_step_p1;
static unsigned char g_gtos_car_sel_step_p2;
static unsigned char s_ext_4a1_1[0x2];
static unsigned char s_ext_4a1_2[0x4];
static unsigned char s_ext_4a1_3[0x8];
static unsigned char g_gtos_menu_ctx_storage[0x100];
static unsigned char g_gtos_menu_stack_depth[0xa];
static unsigned char g_gtos_menu_viewport_w[0x2];
static unsigned char g_gtos_menu_viewport_h[0x2];
static unsigned char g_gtos_menu_grid_cols[0x2];
static unsigned char g_gtos_menu_grid_rows[0x2];
static unsigned char g_gtos_menu_bg_scroll_flag[0x2];
static unsigned char g_gtos_options_ptr[0x4];
static unsigned char g_gtos_launch_replay_flag[0x4];
static unsigned char g_gtmain_ui_font_clut_id[0x4];
static unsigned char g_gtos_replay_header_ptr[0x4];
static unsigned char g_gtos_replay_card_buf_ptr[0x4];
static unsigned char s_ext_5d4_1[0x8];
static unsigned char g_gtos_replay_title_buf[0x24];
static unsigned char g_gtos_current_car_setting_ptr[0x4];
static unsigned char g_gtmain_jp_owned_parts_ptr[0x4];
static unsigned char g_gtos_default_part_mask_0;
static unsigned char g_gtos_default_part_mask_1;
static unsigned char g_gtos_default_part_mask_2;
static unsigned char g_gtos_default_part_mask_3;
static unsigned char g_cd_last_cmd_param[0x4];
static unsigned char g_cd_last_cmd_code[0x4];
static unsigned char g_gtos_eu_cd_last_status[0x8];
static unsigned char g_gtos_frame_vsync_cb[0x4];
static unsigned char g_gtos_frame_vsync_count[0x4];
static unsigned char g_gtos_frame_loop_desc[0x4];
static unsigned char g_gtos_frame_total_vsyncs[0x4];
static unsigned char g_gtos_mdec_work_ptr[0x10];
static unsigned char g_gtos_cd_toc_info[0xcc];
static unsigned char g_gtos_cd_read_rem_bytes[0x4];
static unsigned char g_gtos_cd_read_cur_lba[0x4];
static unsigned char g_gtos_cd_read_dst_ptr[0x4];
static unsigned char s_ext_714_1[0x8];
static unsigned char g_gtos_font_state[0x8];
static unsigned char g_gtos_font_base_clut[0x4];
static unsigned char g_gtos_font_color_code[0x2];
static unsigned char g_gtos_font_color_rgb_hi;
static unsigned char g_gtos_font_prim_code;
static unsigned char g_font_origin_x[0x2];
static unsigned char g_font_origin_y[0x2];
static unsigned char g_gtos_font_ot_tail[0x4];
static unsigned char g_gtos_font_active_clut[0x4];
static unsigned char g_font_cursor_x[0x2];
static unsigned char g_gtos_xa_track_loop_enable[0x2];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gpu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gpu_pkt_buf_idx[0x8];
static unsigned char g_disp_state[0xfc];
static unsigned char g_gtmain_active_draw_buf_idx[0x4];
static unsigned char s_ext_85c_1[0x10];
static unsigned char g_ot_pool_state[0x20];
static unsigned char g_iso_sector_buf[0x800];
static unsigned char g_gtos_cd_cached_dir_path[0x7c];
static unsigned char g_gtos_xa_cur_lba[0x4];
static unsigned char g_gtos_xa_interleave_mask[0x4];
static unsigned char g_gtos_xa_start_lba[0x4];
static unsigned char g_gtos_xa_track_end_lba[0x4];
static unsigned char g_gtos_xa_filter_mode[0x4];
static unsigned char g_gtos_mc_event_handles[0x24];
static unsigned char g_gtos_session_vsync_ticks[0x4];
static unsigned char g_gtos_global_vsync_ticks[0x4];
static unsigned char g_gtos_mc_busy_vsync_cb[0x4];
static unsigned char g_gtos_pad_mgr_state[0x60];
static unsigned char g_gtos_pad_dma_bufs[0x80];
static unsigned char g_pad_snapshot_buf[0x80];
static unsigned char _padFuncIntGun[0x4];
static unsigned char _padFuncSetGunPort[0x4];
static unsigned char _padFuncGetGunPos[0x8];
static unsigned char gtos_state[0x3d];
static unsigned char g_gtos_demo_replay_idx;
static unsigned char g_gtos_title_next_action[0x2];
static unsigned char g_gtos_save_game_ram[0x61fc];
static unsigned char g_gtmain_arcade_records_bss[0x4];
static unsigned char s_ext_74fc_1[0x13c];
static unsigned char g_gtos_arcade_tt_records[0x4];
static unsigned char s_ext_763c_1[0x59c];
static unsigned char g_gtos_arcade_hifi_records[0x4];
static unsigned char s_ext_7bdc_1[0x218];
static unsigned char g_gtos_arcade_clear_badges[0x48];
static unsigned char g_gtos_pad_cfg_profiles[0x64];
static unsigned char g_gtos_save_game_edc[0x4];
static unsigned char s_ext_7ea4_1[0xc];
static unsigned char g_gtos_exec_launch_kind;
static unsigned char g_gtos_exec_arcade_mode;
static unsigned char s_ext_7eb5_1[0x2];
static unsigned char g_gtos_exec_course_id;
static unsigned char g_gtos_exec_difficulty;
static unsigned char g_gtos_exec_p1_car_id[0x2];
static unsigned char g_gtos_exec_p1_car_color[0x2];
static unsigned char g_gtos_exec_p1_gear_type;
static unsigned char g_gtos_exec_p1_drift_flag;
static unsigned char g_gtos_exec_p2_car_id[0x2];
static unsigned char g_gtos_exec_p2_car_color[0x2];
static unsigned char g_gtos_exec_p2_gear_type;
static unsigned char g_gtos_exec_p2_drift_flag;
static unsigned char s_ext_7ec5_1[0x2];
static unsigned char s_ext_7ec5_2[0xd4];
static unsigned char replays[0x4];
static unsigned char s_ext_7f9c_1[0x190];
static unsigned char g_gtos_replay_hdr_course_id[0xc];
static unsigned char g_gtos_replay_hdr_car_id[0x4];
static unsigned char s_ext_813c_1[0xc0];
static unsigned char g_gtos_replay_hdr_event_id;
static unsigned char g_gtos_replay_hdr_test_idx;
static unsigned char s_ext_8201_1[0x2];
static unsigned char s_ext_8201_2[0x4];
static unsigned char s_ext_8201_3[0xc4];
static unsigned char g_gtos_replay_hdr_exec_mode;
static unsigned char g_gtos_replay_hdr_game_mode;
static unsigned char g_gtos_replay_hdr_special_id[0x2];
static unsigned char s_ext_82ce_1[0x2020];
static unsigned char ghost_replay[0x83a8];
static unsigned char g_gtos_jp_shared_scratch_buf[0x9800];
static unsigned char g_gtos_carcade_hdr_buf[0x1000];
static unsigned char g_gtos_arcade_inst_bank_buf[0x1000];
static unsigned char g_gtos_arcade_seq_bank_buf[0x800];
static unsigned char g_gtos_intro_movie_buf1[0x5800];
static unsigned char g_gtos_arcade_archive_buf[0x200];
static unsigned char g_gtos_demo_replay_dir[0x38];
static unsigned char g_gtos_arcade_archive_size[0x65c8];
static unsigned char g_gtos_intro_movie_ring_pool[0x99000];
static unsigned char g_gtos_p1_car_model_buf[0x6000];
static unsigned char g_gtos_p2_car_model_buf[0x6000];
static unsigned char g_gtos_p1_car_tex_buf[0xc000];
static unsigned char g_gtos_p2_car_tex_buf[0xc000];
static unsigned char g_gtos_ot_double_buf[0xa000];
static unsigned char g_gtos_gpu_pkt_pool0[0x8730];
static unsigned char g_gtos_mdec_still_rl_buf[0x78d0];
static unsigned char g_gtos_gpu_pkt_pool1[0x10000];
static unsigned char g_gtos_mc_save_area[0x1f000];
static unsigned char g_gtos_mc_op_ctx[0x8];
static unsigned char g_gtmain_mc_file_category;
static unsigned char g_gtmain_mc_load_mode_flag;
static unsigned char s_mc_load_mode_flag_body[0x2];
static unsigned char s_mc_load_mode_flag_body_b[0x4];
static unsigned char s_mc_load_mode_flag_body_c[0x42];
static unsigned char g_gtos_mc_op_replay_size[0x2];
static unsigned char s_mc_op_replay_size_body[0x4];
static unsigned char g_gtmain_mc_replay_submode;
static unsigned char g_gtos_mc_op_exec_mode;
static unsigned char g_gtos_mc_op_mode_detail;
static unsigned char g_gtos_mc_op_course_id;
static unsigned char g_gtos_mc_op_car_id[0x4];
static unsigned char g_gtos_mc_op_best_time[0x4];
static unsigned char g_gtos_mc_op_run_mode;
static unsigned char g_gtos_mc_op_allow_cancel;
static unsigned char s_mc_op_allow_cancel_body[0x2];
static unsigned char s_mc_op_allow_cancel_body_b[0x444];
static unsigned char g_gtos_mc_draw_cb[0x4];
static unsigned char s_mc_draw_cb_body[0x1b50];
static unsigned char g_gtmain_shared_kanji_cache[0x830];
static unsigned char g_gtmain_shared_kanji_cache_end[0x6f00];
static unsigned char __CTOR_LIST__[0xc];
static unsigned char __DTOR_LIST__[0x4];
static unsigned char s_DTOR_LIST___body[0x8];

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
    "\t.globl\tg_gtos_arcade_car_color_cnt\n"
    "\t.globl\tg_gtos_carcade_slots\n"
    "\t.globl\tg_gtos_arcade_jp_class_sprs\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\n"
    "\t.globl\tg_gtos_arcade_course_sprs\n"
    "\t.globl\tg_gtos_menu_cmd\n"
    "\t.globl\tg_gtos_main_menu_dest_id\n"
    "\t.globl\tg_gtos_menu_cmd_selection\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\n"
    "\t.globl\tg_gtos_menu_cmd_course\n"
    "\t.globl\tg_gtos_arcade_file_archive\n"
    "\t.globl\tg_gtos_preview_movie_ctx\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\n"
    "\t.globl\tg_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = g_gtos_preview_movie_active\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\n"
    "\t.globl\tg_gtos_preview_movie_delay\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\n"
    "\t.globl\tg_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = g_gtos_preview_movie_frames\n"
    "\t.globl\tg_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = g_gtos_preview_movie_skip\n"
    "\t.globl\tg_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtos_car_sel_color_idx\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\n"
    "\t.globl\tg_gtos_car_sel_color_count\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\n"
    "\t.globl\tg_gtos_car_sel_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\n"
    "\t.globl\tg_gtos_car_sel_step_p1\n"
    "\t.globl\tg_gtos_car_sel_step_p2\n"
    "\t.globl\tg_gtos_menu_ctx_storage\n"
    "\t.globl\tg_gtos_menu_stack_depth\n"
    "\t.globl\tg_gtos_menu_viewport_w\n"
    "\t.globl\tg_gtos_menu_viewport_h\n"
    "\t.globl\tg_gtos_menu_grid_cols\n"
    "\t.globl\tg_gtos_menu_grid_rows\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\n"
    "\t.globl\tg_gtos_options_ptr\n"
    "\t.globl\tg_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = g_gtos_launch_replay_flag\n"
    "\t.globl\tg_gtmain_ui_font_clut_id\n"
    "\t.globl\tg_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_replay_title_buf\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtos_default_part_mask_1\n"
    "\t.globl\tg_gtos_default_part_mask_2\n"
    "\t.globl\tg_gtos_default_part_mask_3\n"
    "\t.globl\tg_cd_last_cmd_param\n"
    "\t.globl\tg_cd_last_cmd_code\n"
    "\t.globl\tg_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\n"
    "\t.globl\tg_gtos_frame_vsync_count\n"
    "\t.globl\tg_gtos_frame_loop_desc\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\n"
    "\t.globl\tg_gtos_mdec_work_ptr\n"
    "\t.globl\tg_gtos_cd_toc_info\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\n"
    "\t.globl\tg_gtos_font_state\n"
    "\t.globl\tg_gtos_font_base_clut\n"
    "\t.globl\tg_gtos_font_color_code\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\n"
    "\t.globl\tg_gtos_font_prim_code\n"
    "\t.globl\tg_font_origin_x\n"
    "\t.globl\tg_font_origin_y\n"
    "\t.globl\tg_gtos_font_ot_tail\n"
    "\t.globl\tg_gtos_font_active_clut\n"
    "\t.globl\tg_font_cursor_x\n"
    "\t.globl\tg_gtos_xa_track_loop_enable\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gpu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gpu_pkt_buf_idx\n"
    "\t.globl\tg_disp_state\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_ot_pool_state\n"
    "\t.globl\tg_iso_sector_buf\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\n"
    "\t.globl\tg_gtos_xa_cur_lba\n"
    "\t.globl\tg_gtos_xa_interleave_mask\n"
    "\t.globl\tg_gtos_xa_start_lba\n"
    "\t.globl\tg_gtos_xa_track_end_lba\n"
    "\t.globl\tg_gtos_xa_filter_mode\n"
    "\t.globl\tg_gtos_mc_event_handles\n"
    "\t.globl\tg_gtos_session_vsync_ticks\n"
    "\t.globl\tg_gtos_global_vsync_ticks\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\n"
    "\t.globl\tg_gtos_pad_mgr_state\n"
    "\t.globl\tg_gtos_pad_dma_bufs\n"
    "\t.globl\tg_pad_snapshot_buf\n"
    "\t.globl\t_padFuncIntGun\n"
    "\t.globl\t_padFuncSetGunPort\n"
    "\t.globl\t_padFuncGetGunPos\n"
    "\t.globl\tgtos_state\n"
    "\t.globl\tg_gtos_demo_replay_idx\n"
    "\t.globl\tg_gtos_title_next_action\n"
    "\t.globl\tg_gtos_save_game_ram\n"
    "\t.globl\tg_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtos_arcade_tt_records\n"
    "\t.globl\tg_gtos_arcade_hifi_records\n"
    "\t.globl\tg_gtos_arcade_clear_badges\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\n"
    "\t.globl\tg_gtos_save_game_edc\n"
    "\t.globl\tg_gtos_exec_launch_kind\n"
    "\t.globl\tg_gtos_exec_arcade_mode\n"
    "\t.globl\tg_gtos_exec_course_id\n"
    "\t.globl\tg_gtos_exec_difficulty\n"
    "\t.globl\tg_gtos_exec_p1_car_id\n"
    "\t.globl\tg_gtos_exec_p1_car_color\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\n"
    "\t.globl\tg_gtos_exec_p2_car_id\n"
    "\t.globl\tg_gtos_exec_p2_car_color\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\n"
    "\t.globl\treplays\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\n"
    "\t.globl\tghost_replay\n"
    "\t.globl\tg_gtos_jp_shared_scratch_buf\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\n"
    "\t.globl\tg_gtos_intro_movie_buf1\n"
    "\t.globl\tg_gtos_arcade_archive_buf\n"
    "\t.globl\tg_gtos_demo_replay_dir\n"
    "\t.globl\tg_gtos_arcade_archive_size\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\n"
    "\t.globl\tg_gtos_p1_car_model_buf\n"
    "\t.globl\tg_gtos_p2_car_model_buf\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\n"
    "\t.globl\tg_gtos_ot_double_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\n"
    "\t.globl\tg_gtos_mc_save_area\n"
    "\t.globl\tg_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\n"
    "\t.globl\tg_gtos_mc_op_replay_size\n"
    "\t.globl\tg_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtos_mc_op_exec_mode\n"
    "\t.globl\tg_gtos_mc_op_mode_detail\n"
    "\t.globl\tg_gtos_mc_op_course_id\n"
    "\t.globl\tg_gtos_mc_op_car_id\n"
    "\t.globl\tg_gtos_mc_op_best_time\n"
    "\t.globl\tg_gtos_mc_op_run_mode\n"
    "\t.globl\tg_gtos_mc_op_allow_cancel\n"
    "\t.globl\tg_gtos_mc_draw_cb\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\t__DTOR_LIST__\n"
);
#endif
