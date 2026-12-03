/* GTOS high .bss globals. */
#include "bss_layout.h"

union GtosPrimaryGpuPktPool {
    unsigned char gpu_pkt_pool0[0x10000];
    struct {
        unsigned char head[0x8730];
        unsigned char mdec_still_rl_buf[0x78d0];
    } split;
};

union GtosSystemDatSlot {
    unsigned char raw[0x3ffc];
    struct {
        unsigned char hdr_00[0x0c];
        short count_0c;
        short count_0e;
        short count_10;
        short bgm_count;
        unsigned char hdr_14[0x04];
        void *course_codes;
        unsigned char hdr_1c[0x04];
        void *table_20;
        void *car_codes;
        void *car_colors;
        void *car_names;
        unsigned char hdr_30[0x04];
        void *bgm_codes;
        void *xa_tracks;
        void *bgm_titles;
        void *stream_movies;
        unsigned char payload[0x3fb8];
    } fields;
};

BSS_ASSERT(sizeof(struct BssGpuQueueEntry[4]) == 0x180);
BSS_ASSERT(sizeof(struct BssSpuReqQueue) == 20);
BSS_ASSERT(sizeof(union GtosPrimaryGpuPktPool) == 0x10000);
BSS_ASSERT(sizeof(union GtosSystemDatSlot) == 0x3ffc);
BSS_ASSERT(BSS_OFFSETOF(union GtosSystemDatSlot, fields.stream_movies) == 0x40);

#if defined(VERSION_US) || defined(VERSION_EU)
struct GtosHiBssWest {
    char g_gtos_loc_strings_buf[0xa];
    char k_gtos_mc_title_save_replay_jp[0x14];
    char k_gtmain_mc_delete_replay_title[0x12];
    char k_gtmain_mc_edit_replay_title[0x19];
    char k_gtos_mc_title_load_replay_jp[0x10];
    char k_gtos_mc_title_load_ghost_jp[0x1a];
    char g_gtos_loc_str_mc_slot1_us[0xd];
    char g_gtos_loc_str_mc_slot2_us[0xd];
    char g_gtos_loc_str_mc_slot_change_us[0xe];
    char g_gtos_loc_str_mc_exit_us[0x8];
    char g_gtos_loc_str_mc_yes_us[0x4];
    char g_gtos_loc_str_mc_no_us[0x5];
    char g_gtos_loc_str_autoload_base_us[0x47];
    char g_gtos_loc_str_mc_slot1_help_us[0x15];
    char g_gtos_us_mc_slot2_desc_str[0x15];
    char g_gtos_us_mc_choose_other_slot_str[0xe7];
    char g_gtos_us_mc_format_choice_str[0x102];
    char g_gtos_us_mc_save_again_choice_str[0x17];
    char g_gtos_us_mc_cancel_choice_str[0x1d];
    char g_gtos_us_mc_load_choice_str[0x12f];
    char g_gtos_us_mc_load_again_choice_str[0xf9];
    char g_gtos_us_mc_try_again_choice_str[0x77];
    char g_gtos_us_mc_overwrite_choice_str[0x89];
    char gtos_west_osk_end_key_str[0x27];
    char k_gtos_str_2p_battle_jp[0x1ac];
    char k_gtos_str_exit_jp[0x3e9];
    char k_gtos_str_ps_unit_jp[0x61];
    char k_gtmain_mc_files_free_fmt[0x122];
    char k_gt_tune_group_suspension[0xc];
    char k_gt_tune_group_engine[0x15];
    char k_gt_tune_group_drivetrain[0x10];
    char k_gt_tune_group_aspiration[0x77];
    char gtos_west_ctrl_brakes_label[0x47];
    char k_gt_tune_lbl_tires[0x19];
    char k_gt_tune_lbl_brake_type[0x10];
    char k_gt_tune_lbl_brake_controller[0x13];
    char k_gt_tune_lbl_suspension_type[0x12];
    char k_gt_tune_lbl_computer[0xb];
    char k_gt_tune_lbl_turbine_type[0xf];
    char k_gt_tune_lbl_na_tuning[0x28];
    char k_gt_tune_lbl_gear_type[0xf];
    char k_gt_tune_lbl_flywheel[0xf];
    char k_gt_tune_lbl_clutch[0xa];
    char k_gt_tune_lbl_drive_shaft[0x10];
    char k_gt_tune_lbl_muffler_air_filter[0x14];
    char k_gt_tune_lbl_intercooler[0x41];
    char k_gt_tune_lbl_front_stabilizer[0x14];
    char k_gt_tune_lbl_rear_stabilizer[0x14];
    char k_gt_tune_lbl_normal[0x14];
    char k_gt_tune_lbl_semi_r_hh[0x11];
    char k_gt_tune_lbl_semi_r_sh[0x11];
    char k_gt_tune_lbl_semi_r_hs[0x11];
    char k_gt_tune_lbl_semi_r_ss[0x11];
    char k_gt_tune_lbl_racing_hh[0x10];
    char k_gt_tune_lbl_racing_sh[0x10];
    char k_gt_tune_lbl_racing_hs[0x10];
    char k_gt_tune_lbl_racing_ss[0x10];
    char k_gt_tune_lbl_racing[0xd];
    char k_gt_tune_lbl_sports[0xa];
    char k_gt_tune_lbl_semi_racing[0xd];
    char k_gt_tune_lbl_racing_support[0xf];
    char k_gt_tune_lbl_soft[0x8];
    char k_gt_tune_lbl_medium[0x7];
    char k_gt_tune_lbl_hard[0x5];
    char k_gt_tune_lbl_tuned_rom[0x12];
    char k_gt_tune_lbl_spec_a[0xa];
    char k_gt_tune_lbl_spec_b[0xa];
    char k_gt_tune_lbl_spec_c[0xa];
    char k_gt_tune_lbl_spec_d[0xa];
    char k_gt_tune_lbl_stage_a[0x8];
    char k_gt_tune_lbl_stage_b[0x8];
    char k_gt_tune_lbl_stage_c[0x8];
    char k_gt_tune_lbl_close[0xc];
    char k_gt_tune_lbl_super_close[0x12];
    char k_gt_tune_lbl_single[0x8];
    char k_gt_tune_lbl_twin[0x8];
    char k_gt_tune_lbl_triple[0x9];
    char k_gt_tune_lbl_carbon[0xc];
    char k_gtmain_mc_save_game_label[0x13];
    char k_gtmain_mc_load_game_label[0x11];
    char k_gtmain_eu_mc_new_file_label[0x14];
    char k_gtmain_eu_mc_exit_label[0xc];
    char gtos_west_replay_ok_entry_label[0x8];
    char gtos_west_replay_time_trial_label[0x14];
    char gtos_west_replay_accel_400m_label[0x6];
    char gtos_west_replay_accel_1000m_label[0x7];
    char gtos_west_replay_max_speed_label[0x24];
    char gtos_west_replay_test_course_label[0x13];
    char gtos_west_replay_license_label[0x9];
    char gtos_west_replay_license_b_fmt[0xe];
    char gtos_west_replay_license_a_fmt[0xe];
    char gtos_west_replay_license_ia_fmt[0xf];
    char k_gtmain_mc_other_car_file_txt[0x25];
    char k_gtmain_mc_missing_parts_txt[0x1c];
    char k_gtmain_mc_can_load_txt[0x14];
    char k_gtmain_eu_mc_overwrite_txt[0xf];
    char k_gtmain_eu_mc_cancel_txt[0x8];
    char k_gtmain_eu_mc_new_file_txt[0x14];
    char g_rpl_mc_str_8[0xa];
    unsigned char g_rpl_mc_str_1[0xa];
    unsigned char g_rpl_mc_str_2[0xf];
    unsigned char g_rpl_mc_str_4[0x22];
    unsigned char g_rpl_mc_str_3[0x12];
    unsigned char g_rpl_mc_str_5[0x27];
    char g_gtmain_eu_mc_replay_blocks_hdr[0x3d];
    char k_gtos_replay_delete_prompt[0x1f];
    char k_gtos_replay_delete_prompt_negcon[0x1c];
    char k_gtos_jp_mc_need_sector_fmt[0x1a];
    char k_gtos_jp_mc_files_free_sector_fmt[0x27];
    char gtos_west_mc_sector_unit_str[0x8];
    char k_gtmain_mc_slot_number_fmt[0x7];
    unsigned char west_cup_bss_10[0x12];
    unsigned char west_cup_bss_0[0xc];
    unsigned char west_cup_bss_1[0xd];
    unsigned char west_cup_bss_2[0x8];
    unsigned char west_cup_bss_3[0xa];
    unsigned char west_cup_bss_4[0x10];
    unsigned char west_cup_bss_5[0x15];
    unsigned char west_cup_bss_6[0xe];
    unsigned char west_cup_bss_7[0x8];
    unsigned char west_cup_bss_8[0x8];
    unsigned char west_cup_bss_9[0xa];
    unsigned char west_cup_bss_11[0xa];
    unsigned char west_cup_bss_12[0x14];
    unsigned char west_cup_bss_13[0x13];
    unsigned char west_cup_bss_14[0xe];
    unsigned char west_cup_bss_15[0x10];
    unsigned char west_cup_bss_16[0xe];
    char west_cup_bss_17[0x22];
    struct BssGpuQueueEntry gpu_queue[4];
    struct { struct BssSpuReqQueue rq; unsigned char pad_tail[12]; } spu_rq;
    char g_gtos_arcade_car_color_cnt[0x28];
    unsigned char g_gtos_us_active_input_state_ptr[0x8];
    char g_gtos_lang_select_menu_ctx_buf[0x100];
    char g_gtos_menu_stack_depth[0xa];
    unsigned char g_gtos_menu_viewport_w[0x2];
    unsigned char g_gtos_menu_viewport_h[0x2];
    unsigned char g_gtos_menu_grid_cols[0x2];
    unsigned char g_gtos_menu_grid_rows[0x2];
    char g_gtos_menu_bg_scroll_flag[0x3e];
    int g_gtos_carcade_p2_stage_buf;
    int g_gtos_carcade_p1_stage_buf;
    unsigned char bss_padding_1[0x8];
    char g_gtos_arcade_bonus_course_sprs[0x30];
    unsigned char g_gtos_arcade_mode_banner_sprs[0x30];
    char g_gtos_arcade_course_sprs[0x80];
    unsigned char g_gtos_menu_cmd[0x1];
    unsigned char g_gtos_main_menu_dest_id[0x1];
    signed char g_gtos_menu_cmd_selection;
    signed char g_gtos_menu_cmd_maker_p1;
    unsigned char g_gtos_menu_cmd_pad_p1_a[0x1];
    signed char g_gtos_menu_cmd_model_p1;
    signed char g_gtos_menu_cmd_model_p2;
    unsigned char g_gtos_menu_cmd_color_p1;
    unsigned char g_gtos_menu_cmd_pad_p1_b[0x1];
    signed char g_gtos_menu_cmd_setting_p1;
    signed char g_gtos_menu_cmd_setting_p2;
    signed char g_gtos_menu_cmd_gear_p1;
    signed char g_gtos_menu_cmd_gear_p2;
    unsigned char g_gtos_menu_cmd_course[0x3];
    int g_gtos_arcade_file_archive;
    unsigned char bss_padding_2[0xc];
    unsigned char g_gtos_carcade_slots[0xa0];
    char g_gtos_localized_course_str_buf[0x63];
    char g_demo_title_str[0xaf];
    char k_gtos_jp_replay_watch_help[0x14];
    char k_gtos_jp_replay_rename_help[0x1e];
    char k_gtos_jp_replay_delete_help[0x1e];
    char k_gtos_jp_replay_exit_help[0x7];
    char k_gtos_jp_replay_demo_help[0x5a];
    char g_opt_title_str[0x51];
    char k_gtos_jp_car_class_label[0x7];
    char g_gtos_us_car_stat_labels[0xe];
    char g_gtos_us_ctrl_accel_label[0x62];
    char g_gtos_us_change_color_label[0xef];
    char k_gtos_jp_record_total_label[0x1c];
    char g_gtos_us_versus_player_labels[0x20];
    char g_gtos_us_no_records_label[0xc0];
    char k_gtos_jp_opt_sound_label[0x53];
    char g_gtos_view_status_heading_str[0xe6];
    char g_gtos_us_dpad_assign_hint[0x32];
    char k_gtos_jp_opt_default_label[0x19];
    char k_gtos_jp_ctrl_digital_label[0x28];
    char g_gtos_us_ctrl_gauge_sublabels[0x20];
    char g_gtos_us_ctrl_steering_label[0x9b];
    char g_gtos_us_ctrl_push_r_hint[0x40];
    char k_gtos_jp_ctrl_steer_max_prompt[0x24];
    char k_gtos_jp_ctrl_steer_opp_max_prompt[0x26];
    char k_gtos_jp_calib_steer_center_help[0x24];
    char k_gtos_jp_calib_steer_margin_help[0x2d];
    char k_gtos_jp_calib_steer_lock_help[0x2f];
    char k_gtos_jp_calib_accel_margin_help[0x2d];
    char k_gtos_jp_calib_accel_lock_help[0x30];
    char k_gtos_jp_calib_brake_margin_help[0x27];
    char k_gtos_jp_calib_brake_lock_help[0x32];
    char k_gtos_jp_calib_exit_help[0xa];
    char k_gtos_jp_bonus_locked_qmark_str[0x2];
    char k_gtos_jp_bonus_ending_movie_label[0x19];
    char k_gtos_jp_bonus_gt_hifi_label[0x9e];
    unsigned char g_gtos_preview_movie_ctx[0x50];
    char g_gtos_preview_movie_ring_q[0x10];
    unsigned char g_gtos_us_transition_active_flag[0x1];
    unsigned char g_gtos_eu_vsync_tick_flag[0x3];
    int g_gtos_preview_movie_dct_buf;
    char g_gtos_us_transition_countdown[0x4];
    int g_gtos_preview_movie_rl_buf;
    int g_gtos_eu_movie_frame_counter;
    char g_gtos_eu_frame_wait_counter[0xc];
    char g_gtos_car_sel_color_idx[0x4];
    unsigned char g_gtos_car_sel_rot_angle[0x4];
    char g_gtos_car_sel_color_count[0x8];
    char g_gtos_car_sel_p2_stats[0x10];
    signed char g_gtos_car_sel_img_slot;
    signed char g_gtos_car_sel_p2_img_slot;
    unsigned char bss_padding_3[0xe];
    char g_gtos_car_sel_p1_stats[0x10];
    signed char g_gtos_us_versus_p1_ready_flag;
    signed char g_gtos_us_versus_p2_ready_flag;
    unsigned char bss_padding_4[0x2];
    char g_gtos_active_options_ptr[0x4];
    int g_gtos_eu_replay_launch_flag;
    unsigned char bss_padding_5[0x4];
    void *g_gtos_us_replay_work_buf_ptr;
    unsigned char g_gtos_us_replay_header_ptr[0xc];
    char g_gtos_replay_title_buf[0x125];
    char k_gt_tune_title_stabilizer[0x1c];
    char k_gt_tune_title_brake_balance[0x72];
    char k_gt_tune_title_tires[0x18];
    char k_gt_tune_title_brake_type[0x1b];
    char k_gt_tune_title_suspension_type[0x1d];
    char k_gt_tune_title_computer[0x14];
    char k_gt_tune_title_turbine_type[0x16];
    char k_gt_tune_title_na_tuning[0x1e];
    char k_gt_tune_title_gear_type[0x1e];
    char k_gt_tune_title_flywheel[0x1f];
    char k_gt_tune_title_clutch[0x19];
    char k_gt_tune_title_drive_shaft[0x1f];
    char k_gt_tune_title_muffler[0x21];
    char k_gt_tune_title_intercooler[0x20];
    char k_gtmain_mc_delete_setting_title[0x17];
    char k_gtmain_mc_save_setting_title[0x18];
    char k_gtmain_mc_load_setting_title[0x2d];
    char k_gt_tune_desc_default_parts[0x258];
    char k_gt_tune_cur_tires[0x14];
    char k_gt_tune_cur_brake_type[0x13];
    char k_gt_tune_cur_brake_controller[0x13];
    char k_gt_tune_cur_suspension_type[0x19];
    char k_gt_tune_cur_stabilizers[0x1c];
    char k_gt_tune_cur_computer[0x15];
    char k_gt_tune_cur_turbine_type[0x17];
    char k_gt_tune_cur_na_tuning[0x21];
    char k_gt_tune_cur_gear_type[0x18];
    char k_gt_tune_cur_flywheel[0x1a];
    char k_gt_tune_cur_clutch[0x14];
    char k_gt_tune_cur_drive_shaft[0x1b];
    char k_gt_tune_cur_muffler[0x24];
    char k_gt_tune_cur_intercooler[0x177];
    char k_gt_tune_desc_semi_racing_tires[0x23];
    char k_gt_tune_desc_racing_tires[0x17];
    char k_gt_tune_desc_carbon_brake_pads[0x23];
    char k_gt_tune_desc_brake_balance[0x2e];
    char k_gt_tune_desc_susp_street_spec[0x15];
    char k_gt_tune_desc_susp_circuit_spec[0x17];
    char k_gt_tune_desc_susp_full_custom[0x24];
    char k_gt_tune_desc_stabilizer_roll[0x1d];
    char k_gt_tune_desc_sports_computer[0x1d];
    char k_gt_tune_desc_lightly_modified[0x16];
    char k_gt_tune_desc_turbo_racing[0x29];
    char k_gt_tune_desc_turbo_0_400[0x24];
    char k_gt_tune_desc_turbo_max_speed[0x5a];
    char k_gt_tune_desc_na_light_racing[0x24];
    char k_gt_tune_desc_na_heavy_racing[0x28];
    char k_gt_tune_desc_gear_close_ratio[0x22];
    char k_gt_tune_desc_gear_super_close[0x28];
    char k_gt_tune_desc_gear_full_custom[0x20];
    char k_gt_tune_desc_flywheel_response[0x21];
    char k_gt_tune_desc_clutch_power[0x14];
    char k_gt_tune_desc_clutch_twin_blade[0x22];
    char k_gt_tune_desc_clutch_triple_blade[0x24];
    char k_gt_tune_desc_carbon_prop_shaft[0x21];
    char k_gt_tune_desc_muffler_sports[0x1a];
    char k_gt_tune_desc_muffler_competition[0x1d];
    char k_gt_tune_desc_muffler_racing[0x24];
    char k_gt_tune_desc_intercooler_high_cap[0x28];
    int g_gtmain_us_current_car_ptr;
    int g_gtmain_us_owned_parts_ptr;
    unsigned char g_gtmain_us_default_parts_buf;
    unsigned char g_gtos_default_part_mask_1;
    unsigned char g_gtos_default_part_mask_2;
    unsigned char g_gtos_default_part_mask_3;
    void *g_gtmain_arcade_class_b_cars;
    unsigned char g_gtos_cd_last_cmd_opcode;
    unsigned char bss_padding_6[0x3];
    int g_gtos_eu_cd_last_status;
    unsigned char bss_padding_7[0x4];
    int g_gtos_frame_vsync_cb;
    int g_gtos_frame_vsync_count;
    void *g_gtos_frame_loop_desc;
    int g_gtos_frame_total_vsyncs;
    int g_gtos_mdec_work_ptr;
    unsigned char bss_padding_8[0xc];
    unsigned char g_gtos_cd_toc_info[0xd0];
    char g_gtos_font_state[0x8];
    unsigned short g_gtos_font_base_clut;
    unsigned char bss_padding_9[0x2];
    unsigned char g_gtos_font_color_code[0x2];
    char g_gtos_font_color_rgb_hi[0x1];
    unsigned char g_gtos_font_prim_code[0x1];
    unsigned char g_gtos_font_origin_x[0x2];
    short g_gtos_font_origin_y;
    int g_gtos_font_ot_tail;
    unsigned char g_gtos_font_active_clut[0x4];
    short g_gtos_font_cursor_x;
    unsigned char g_gtos_us_font_glyph_spacing[0x2];
    unsigned int g_gtos_cd_read_rem_bytes;
    int g_gtos_cd_read_cur_lba;
    void *g_gtos_cd_read_dst_ptr;
    unsigned char bss_padding_10[0x4];
    int g_gtos_gpu_pkt_pool_size;
    void *g_gtos_gpu_pkt_ptr;
    void *g_gtos_gpu_pkt_end;
    unsigned char bss_padding_11[0x4];
    char g_gtos_gpu_pkt_bases[0x8];
    int g_gtos_gpu_pkt_buf_idx;
    unsigned char bss_padding_12[0x4];
    unsigned char g_gtos_disp_state[0xfc];
    int g_gtmain_active_draw_buf_idx;
    unsigned char g_gtos_draw_buf_pad_0[0x4];
    unsigned char g_gtos_draw_buf_pad_1[0xc];
    unsigned char g_gtos_ot_pool_state[0x14];
    int k_gtmain_footer_choice_right_rect;
    int g_gtos_xa_interleave_mask;
    int k_gtmain_footer_backdrop_rect;
    int g_gtos_xa_track_end_lba;
    int k_gtmain_transmission_left_rect;
    unsigned char bss_padding_13[0x8];
    char g_gtos_iso_sector_buf[0x800];
    char g_gtos_cd_cached_dir_path[0x80];
    unsigned char g_gtos_mc_event_handles[0x24];
    int g_gtos_session_vsync_ticks;
    int g_gtos_global_vsync_ticks;
    int g_gtos_mc_busy_vsync_cb;
    char g_gtos_pad_mgr_state[0x60];
    char g_gtos_pad_dma_bufs[0x80];
    char g_gtos_pad_latched_bufs[0x80];
    unsigned char sdk_startTime[0x4];
    unsigned char sdk_waitTime[0xc];
    char g_gtos_us_session_state_base[0x3d];
    unsigned char g_gtos_us_selected_language;
    unsigned char bss_padding_14[0x1];
    unsigned char g_gtos_us_boot_resume_target;
    char g_gtos_save_game_ram[0x61fc];
    char g_gtmain_arcade_records_bss[0x140];
    char g_gtos_arcade_tt_records[0x5a0];
    char g_gtos_arcade_hifi_records[0x21c];
    char g_gtos_arcade_clear_badges[0x20];
    char g_gtos_us_options_struct_buf[0xf];
    unsigned char g_gtos_bgm_volume_level;
    unsigned char g_gtos_sfx_volume_level;
    unsigned char bss_padding_15[0x19];
    char g_gtos_us_ctrl_profiles_buf[0x62];
    int g_gtos_save_game_edc;
    unsigned char bss_padding_16[0xc];
    char g_gtos_us_menu_entered_flag;
    signed char g_gtos_exec_arcade_mode;
    unsigned char bss_padding_17[0x2];
    signed char g_gtos_exec_course_id;
    signed char g_gtos_exec_difficulty;
    unsigned short g_gtos_exec_p1_car_id;
    signed char g_gtos_exec_p1_car_color;
    unsigned char bss_padding_18[0x1];
    signed char g_gtos_exec_p1_gear_type;
    signed char g_gtos_exec_p1_drift_flag;
    unsigned short g_gtos_exec_p2_car_id;
    signed char g_gtos_exec_p2_car_color;
    unsigned char bss_padding_19[0x1];
    signed char g_gtos_exec_p2_gear_type;
    signed char g_gtos_exec_p2_drift_flag;
    unsigned char bss_padding_20[0xb6];
    int g_gtos_frame_lcg_rng_seed;
    unsigned char bss_padding_21[0x20];
    unsigned char replays[0x194];
    unsigned short g_gtos_replay_hdr_course_id;
    unsigned char bss_padding_22[0xa];
    unsigned short g_gtos_replay_hdr_car_id;
    unsigned char bss_padding_23[0xc2];
    unsigned char g_gtos_replay_hdr_event_id;
    unsigned char g_gtos_replay_hdr_test_idx;
    unsigned char bss_padding_24[0xca];
    unsigned char g_gtos_replay_hdr_exec_mode;
    unsigned char g_gtos_replay_hdr_game_mode;
    unsigned char g_gtos_replay_hdr_special_id;
    unsigned char bss_padding_25[0x2021];
    unsigned char ghost_replay[0x93a8];
    char g_gtos_us_shared_scratch_buf[0x9800];
    char g_gtos_carcade_hdr_buf[0x1000];
    char g_gtos_arcade_inst_bank_buf[0x1000];
    char g_gtos_arcade_seq_bank_buf[0x800];
    char g_gtos_intro_movie_buf1[0x5800];
    char g_gtos_arcade_archive_buf[0x200];
    unsigned char g_gtos_demo_replay_dir[0x6600];
    char g_gtos_intro_movie_ring_pool[0x96000];
    char g_gtos_p1_car_model_buf[0x6000];
    char g_gtos_p2_car_model_buf[0x6000];
    unsigned char g_gtos_p1_car_tex_buf[0xc000];
    unsigned char g_gtos_p2_car_tex_buf[0xc000];
    char g_gtos_ot_double_buf[0xa000];
    union GtosPrimaryGpuPktPool gpu_pkt_pool0;
    char g_gtos_gpu_pkt_pool1[0x10000];
    char g_gtos_eu_mc_save_area[0x1f000];
    char g_gtos_mc_op_ctx[0x4];
    unsigned char g_gtos_mc_op_state_pad_0[0x4];
    char g_gtos_us_mc_op_mode;
    char g_gtos_us_mc_op_is_load;
    unsigned char bss_padding_26[0x2];
    unsigned char g_gtos_mc_op_state_pad_1[0x46];
    unsigned char g_gtos_mc_op_replay_size[0x6];
    int g_gtmain_mc_replay_submode;
    unsigned char bss_padding_27[0x9];
    char g_gtos_us_mc_op_allow_cancel;
    unsigned char bss_padding_28[0x446];
    int g_gtos_mc_draw_cb;
    unsigned char bss_padding_29[0x1b50];
    char g_gtmain_shared_kanji_cache[0x830];
    char g_gtmain_shared_kanji_cache_end[0x6f04];
    unsigned char crt_ctor_list__[0xc];
    unsigned char crt_dtor_list__[0x4];
    union GtosSystemDatSlot system_dat_buf;
};
BSS_ASSERT(sizeof(struct GtosHiBssWest) == 0x13e7ec);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_loc_strings_buf) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, gpu_queue) == 0x14f0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, spu_rq) == 0x1670);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_save_game_ram) == 0x3d10);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_replay_hdr_special_id) == 0xace2);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, ghost_replay) == 0xcd04);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_us_shared_scratch_buf) == 0x160ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_carcade_hdr_buf) == 0x1f8ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_arcade_inst_bank_buf) == 0x208ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_intro_movie_buf1) == 0x220ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_demo_replay_dir) == 0x27aac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_intro_movie_ring_pool) == 0x2e0ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_p1_car_model_buf) == 0xc40ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_p2_car_model_buf) == 0xca0ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_p1_car_tex_buf) == 0xd00ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_p2_car_tex_buf) == 0xdc0ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_ot_double_buf) == 0xe80ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, gpu_pkt_pool0) == 0xf20ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_gpu_pkt_pool1) == 0x1020ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_eu_mc_save_area) == 0x1120ac);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtos_mc_draw_cb) == 0x131558);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, g_gtmain_shared_kanji_cache_end) == 0x1338dc);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssWest, system_dat_buf) == 0x13a7f0);
static struct GtosHiBssWest s_gtos_hi_bss;
#else
struct GtosHiBssJp {
    unsigned char g_crt_main_argc[0x4];
    unsigned char g_crt_main_argv[0xc];
    unsigned char sdk_padFuncNextPort[0x4];
    unsigned char sdk_padFuncGetTxd[0x4];
    unsigned char sdk_padFuncPort2Info[0x8];
    struct BssGpuQueueEntry gpu_queue[4];
    unsigned char sdk_padFuncClrInfo[0x4];
    unsigned char sdk_padFuncChkEng[0x4];
    unsigned char sdk_padFuncPtr2Port[0x4];
    unsigned char sdk_padFuncCurrLimit[0x4];
    struct BssSpuReqQueue spu_rq;
    unsigned char sdk_padFuncSendAuto[0xc];
    char g_gtos_arcade_car_color_cnt[0x30];
    unsigned char g_gtos_carcade_slots[0xa0];
    unsigned char g_gtos_arcade_jp_class_sprs[0x30];
    int g_gtos_carcade_p2_stage_buf;
    int g_gtos_carcade_p1_stage_buf;
    unsigned char bss_padding_1[0x8];
    char g_gtos_arcade_bonus_course_sprs[0x30];
    unsigned char g_gtos_arcade_mode_banner_sprs[0x30];
    char g_gtos_arcade_course_sprs[0x80];
    unsigned char g_gtos_menu_cmd[0x1];
    signed char g_gtos_menu_cmd_mode;
    signed char g_gtos_menu_cmd_selection;
    signed char g_gtos_menu_cmd_maker_p1;
    unsigned char g_gtos_menu_cmd_pad_p1_a[0x1];
    signed char g_gtos_menu_cmd_model_p1;
    signed char g_gtos_menu_cmd_model_p2;
    unsigned char g_gtos_menu_cmd_color_p1;
    unsigned char g_gtos_menu_cmd_pad_p1_b[0x1];
    signed char g_gtos_menu_cmd_setting_p1;
    signed char g_gtos_menu_cmd_setting_p2;
    signed char g_gtos_menu_cmd_gear_p1;
    signed char g_gtos_menu_cmd_gear_p2;
    unsigned char g_gtos_menu_cmd_course[0x3];
    int g_gtos_arcade_file_archive;
    unsigned char bss_padding_2[0xc];
    unsigned char g_gtos_preview_movie_ctx[0x50];
    char g_gtos_preview_movie_ring_q[0x10];
    unsigned char g_gtos_eu_transition_active_flag[0x1];
    unsigned char g_gtos_eu_vsync_tick_flag[0x3];
    int g_gtos_preview_movie_dct_buf;
    int g_gtos_preview_movie_delay;
    int g_gtos_preview_movie_rl_buf;
    int g_gtos_eu_movie_frame_counter;
    char g_gtos_eu_frame_wait_counter[0x4];
    unsigned char g_gtos_active_menu_ctx[0x8];
    char g_gtos_car_sel_color_idx[0x4];
    unsigned char g_gtos_car_sel_rot_angle[0x4];
    char g_gtos_car_sel_color_count[0x8];
    char g_gtos_car_sel_p2_stats[0x10];
    signed char g_gtos_car_sel_img_slot;
    signed char g_gtos_car_sel_p2_img_slot;
    unsigned char bss_padding_3[0xe];
    char g_gtos_car_sel_p1_stats[0x10];
    signed char g_gtos_car_sel_step_p1;
    signed char g_gtos_car_sel_step_p2;
    unsigned char bss_padding_4[0xe];
    char g_gtos_menu_ctx_storage[0x100];
    char g_gtos_menu_stack_depth[0xa];
    unsigned char g_gtos_menu_viewport_w[0x2];
    unsigned char g_gtos_menu_viewport_h[0x2];
    unsigned char g_gtos_menu_grid_cols[0x2];
    unsigned char g_gtos_menu_grid_rows[0x2];
    char g_gtos_menu_bg_scroll_flag[0x2];
    char g_gtos_options_ptr[0x4];
    int g_gtos_eu_replay_launch_flag;
    unsigned short g_gtmain_ui_font_clut_id;
    unsigned char bss_padding_5[0x2];
    void *g_gtos_replay_header_ptr;
    void *g_gtos_replay_card_buf_ptr;
    unsigned char bss_padding_6[0x8];
    char g_gtos_replay_title_buf[0x24];
    int g_gtos_current_car_setting_ptr;
    int g_gtmain_jp_owned_parts_ptr;
    unsigned char g_gtos_default_part_mask_0;
    unsigned char g_gtos_default_part_mask_1;
    unsigned char g_gtos_default_part_mask_2;
    unsigned char g_gtos_default_part_mask_3;
    void *g_gtmain_arcade_class_b_cars;
    unsigned char g_gtos_cd_last_cmd_opcode;
    unsigned char bss_padding_7[0x3];
    int g_gtos_eu_cd_last_status;
    unsigned char bss_padding_8[0x4];
    int g_gtos_frame_vsync_cb;
    int g_gtos_frame_vsync_count;
    void *g_gtos_frame_loop_desc;
    int g_gtos_frame_total_vsyncs;
    int g_gtos_mdec_work_ptr;
    unsigned char bss_padding_9[0xc];
    unsigned char g_gtos_cd_toc_info[0xcc];
    unsigned int g_gtos_cd_read_rem_bytes;
    int g_gtos_cd_read_cur_lba;
    void *g_gtos_cd_read_dst_ptr;
    unsigned char bss_padding_10[0x8];
    char g_gtos_font_state[0x8];
    unsigned short g_gtos_font_base_clut;
    unsigned char bss_padding_11[0x2];
    unsigned char g_gtos_font_color_code[0x2];
    char g_gtos_font_color_rgb_hi[0x1];
    unsigned char g_gtos_font_prim_code[0x1];
    unsigned char g_gtos_font_origin_x[0x2];
    short g_gtos_font_origin_y;
    int g_gtos_font_ot_tail;
    unsigned char g_gtos_font_active_clut[0x4];
    short g_gtos_font_cursor_x;
    unsigned char g_gtos_xa_track_loop_enable[0x2];
    int g_gtos_gpu_pkt_pool_size;
    void *g_gtos_gpu_pkt_ptr;
    void *g_gtos_gpu_pkt_end;
    unsigned char bss_padding_12[0x4];
    char g_gtos_gpu_pkt_bases[0x8];
    int g_gtos_gpu_pkt_buf_idx;
    unsigned char bss_padding_13[0x4];
    unsigned char g_gtos_disp_state[0xfc];
    int g_gtmain_active_draw_buf_idx;
    unsigned char g_gtos_draw_buf_pad_0[0x4];
    unsigned char g_gtos_draw_buf_pad_1[0xc];
    unsigned char g_gtos_ot_pool_state[0x20];
    char g_gtos_iso_sector_buf[0x800];
    char g_gtos_cd_cached_dir_path[0x7c];
    int k_gtmain_footer_choice_right_rect;
    int g_gtos_xa_interleave_mask;
    int k_gtmain_footer_backdrop_rect;
    int g_gtos_xa_track_end_lba;
    int k_gtmain_transmission_left_rect;
    unsigned char g_gtos_mc_event_handles[0x24];
    int g_gtos_session_vsync_ticks;
    int g_gtos_global_vsync_ticks;
    int g_gtos_mc_busy_vsync_cb;
    char g_gtos_pad_mgr_state[0x60];
    char g_gtos_pad_dma_bufs[0x80];
    char g_gtos_pad_latched_bufs[0x80];
    unsigned char sdk_padFuncIntGun[0x4];
    unsigned char sdk_padFuncSetGunPort[0x4];
    unsigned char sdk_padFuncGetGunPos[0x8];
    unsigned char gtos_state[0x3d];
    unsigned char g_gtos_demo_replay_idx;
    char g_gtos_title_next_action;
    unsigned char bss_padding_14[0x1];
    char g_gtos_save_game_ram[0x61fc];
    char g_gtmain_arcade_records_bss[0x140];
    char g_gtos_arcade_tt_records[0x5a0];
    char g_gtos_arcade_hifi_records[0x21c];
    char g_gtos_arcade_clear_badges[0x48];
    char g_gtos_pad_cfg_profiles[0x64];
    int g_gtos_save_game_edc;
    unsigned char bss_padding_15[0xc];
    char g_gtos_exec_launch_kind;
    signed char g_gtos_exec_arcade_mode;
    unsigned char bss_padding_16[0x2];
    signed char g_gtos_exec_course_id;
    signed char g_gtos_exec_difficulty;
    unsigned short g_gtos_exec_p1_car_id;
    signed char g_gtos_exec_p1_car_color;
    unsigned char bss_padding_17[0x1];
    signed char g_gtos_exec_p1_gear_type;
    signed char g_gtos_exec_p1_drift_flag;
    unsigned short g_gtos_exec_p2_car_id;
    signed char g_gtos_exec_p2_car_color;
    unsigned char bss_padding_18[0x1];
    signed char g_gtos_exec_p2_gear_type;
    signed char g_gtos_exec_p2_drift_flag;
    unsigned char bss_padding_19[0xd6];
    unsigned char replays[0x194];
    unsigned short g_gtos_replay_hdr_course_id;
    unsigned char bss_padding_20[0xa];
    unsigned short g_gtos_replay_hdr_car_id;
    unsigned char bss_padding_21[0xc2];
    unsigned char g_gtos_replay_hdr_event_id;
    unsigned char g_gtos_replay_hdr_test_idx;
    unsigned char bss_padding_22[0xca];
    unsigned char g_gtos_replay_hdr_exec_mode;
    unsigned char g_gtos_replay_hdr_game_mode;
    unsigned char g_gtos_replay_hdr_special_id;
    unsigned char bss_padding_23[0x2021];
    unsigned char ghost_replay[0x83a8];
    char g_gtos_jp_shared_scratch_buf[0x9800];
    char g_gtos_carcade_hdr_buf[0x1000];
    char g_gtos_arcade_inst_bank_buf[0x1000];
    char g_gtos_arcade_seq_bank_buf[0x800];
    char g_gtos_intro_movie_buf1[0x5800];
    char g_gtos_arcade_archive_buf[0x200];
    unsigned char g_gtos_demo_replay_dir[0x38];
    int g_gtos_arcade_archive_size;
    unsigned char bss_padding_24[0x65c4];
    char g_gtos_intro_movie_ring_pool[0x99000];
    char g_gtos_p1_car_model_buf[0x6000];
    char g_gtos_p2_car_model_buf[0x6000];
    unsigned char g_gtos_p1_car_tex_buf[0xc000];
    unsigned char g_gtos_p2_car_tex_buf[0xc000];
    char g_gtos_ot_double_buf[0xa000];
    union GtosPrimaryGpuPktPool gpu_pkt_pool0;
    char g_gtos_gpu_pkt_pool1[0x10000];
    char g_gtos_mc_save_area[0x1f000];
    char g_gtos_mc_op_ctx[0x8];
    char g_gtmain_mc_file_category;
    char g_gtmain_mc_load_mode_flag;
    unsigned char bss_padding_25[0x48];
    unsigned char g_gtos_mc_op_replay_size[0x6];
    char g_gtmain_mc_replay_submode;
    unsigned char g_gtos_mc_op_exec_mode[0x1];
    unsigned char g_gtos_mc_op_mode_detail[0x1];
    unsigned char g_gtos_mc_op_course_id[0x1];
    int g_gtos_mc_op_car_id;
    int g_gtos_mc_op_best_time;
    unsigned char g_gtos_mc_op_run_mode[0x1];
    char g_gtos_mc_op_allow_cancel;
    unsigned char bss_padding_26[0x446];
    int g_gtos_mc_draw_cb;
    unsigned char bss_padding_27[0x1b50];
    char g_gtmain_shared_kanji_cache[0x830];
    char g_gtmain_shared_kanji_cache_end[0x6f00];
    unsigned char crt_ctor_list__[0xc];
    unsigned char crt_dtor_list__[0xc];
    union GtosSystemDatSlot system_dat_buf;
};
BSS_ASSERT(sizeof(struct GtosHiBssJp) == 0x13dddc);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_crt_main_argc) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, gpu_queue) == 0x20);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, spu_rq) == 0x1b0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_save_game_ram) == 0x1300);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_replay_hdr_special_id) == 0x82ce);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, ghost_replay) == 0xa2f0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_jp_shared_scratch_buf) == 0x12698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_carcade_hdr_buf) == 0x1be98);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_arcade_inst_bank_buf) == 0x1ce98);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_intro_movie_buf1) == 0x1e698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_arcade_archive_size) == 0x240d0);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_intro_movie_ring_pool) == 0x2a698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_p1_car_model_buf) == 0xc3698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_p2_car_model_buf) == 0xc9698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_p1_car_tex_buf) == 0xcf698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_p2_car_tex_buf) == 0xdb698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_ot_double_buf) == 0xe7698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, gpu_pkt_pool0) == 0xf1698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_gpu_pkt_pool1) == 0x101698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_mc_save_area) == 0x111698);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtos_mc_draw_cb) == 0x130b44);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, g_gtmain_shared_kanji_cache_end) == 0x132ec8);
BSS_ASSERT(BSS_OFFSETOF(struct GtosHiBssJp, system_dat_buf) == 0x139de0);
static struct GtosHiBssJp s_gtos_hi_bss;
#endif

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtos_loc_strings_buf\ng_gtos_loc_strings_buf = s_gtos_hi_bss\n"
    "\t.globl\tg_gtos_localized_text_buf\ng_gtos_localized_text_buf = g_gtos_loc_strings_buf\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\nk_gtos_mc_title_save_replay_jp = s_gtos_hi_bss + 0xa\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\nk_gtmain_mc_delete_replay_title = s_gtos_hi_bss + 0x1e\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\nk_gtmain_mc_edit_replay_title = s_gtos_hi_bss + 0x30\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\nk_gtos_mc_title_load_replay_jp = s_gtos_hi_bss + 0x49\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\nk_gtos_mc_title_load_ghost_jp = s_gtos_hi_bss + 0x59\n"
    "\t.globl\tg_gtos_loc_str_mc_slot1_us\ng_gtos_loc_str_mc_slot1_us = s_gtos_hi_bss + 0x73\n"
    "\t.globl\tg_gtos_loc_str_mc_slot2_us\ng_gtos_loc_str_mc_slot2_us = s_gtos_hi_bss + 0x80\n"
    "\t.globl\tg_gtos_loc_str_mc_slot_change_us\ng_gtos_loc_str_mc_slot_change_us = s_gtos_hi_bss + 0x8d\n"
    "\t.globl\tg_gtos_loc_str_mc_exit_us\ng_gtos_loc_str_mc_exit_us = s_gtos_hi_bss + 0x9b\n"
    "\t.globl\tg_gtos_loc_str_mc_yes_us\ng_gtos_loc_str_mc_yes_us = s_gtos_hi_bss + 0xa3\n"
    "\t.globl\tg_gtos_loc_str_mc_no_us\ng_gtos_loc_str_mc_no_us = s_gtos_hi_bss + 0xa7\n"
    "\t.globl\tg_gtos_loc_str_autoload_base_us\ng_gtos_loc_str_autoload_base_us = s_gtos_hi_bss + 0xac\n"
    "\t.globl\tg_gtos_loc_str_mc_slot1_help_us\ng_gtos_loc_str_mc_slot1_help_us = s_gtos_hi_bss + 0xf3\n"
    "\t.globl\tg_gtos_us_mc_slot2_desc_str\ng_gtos_us_mc_slot2_desc_str = s_gtos_hi_bss + 0x108\n"
    "\t.globl\tg_gtos_us_mc_choose_other_slot_str\ng_gtos_us_mc_choose_other_slot_str = s_gtos_hi_bss + 0x11d\n"
    "\t.globl\tg_gtos_us_mc_format_choice_str\ng_gtos_us_mc_format_choice_str = s_gtos_hi_bss + 0x204\n"
    "\t.globl\tg_gtos_us_mc_save_again_choice_str\ng_gtos_us_mc_save_again_choice_str = s_gtos_hi_bss + 0x306\n"
    "\t.globl\tg_gtos_us_mc_cancel_choice_str\ng_gtos_us_mc_cancel_choice_str = s_gtos_hi_bss + 0x31d\n"
    "\t.globl\tg_gtos_us_mc_load_choice_str\ng_gtos_us_mc_load_choice_str = s_gtos_hi_bss + 0x33a\n"
    "\t.globl\tg_gtos_us_mc_load_again_choice_str\ng_gtos_us_mc_load_again_choice_str = s_gtos_hi_bss + 0x469\n"
    "\t.globl\tg_gtos_us_mc_try_again_choice_str\ng_gtos_us_mc_try_again_choice_str = s_gtos_hi_bss + 0x562\n"
    "\t.globl\tg_gtos_us_mc_overwrite_choice_str\ng_gtos_us_mc_overwrite_choice_str = s_gtos_hi_bss + 0x5d9\n"
    "\t.globl\tg_gtos_us_osk_end_key_str\ng_gtos_us_osk_end_key_str = s_gtos_hi_bss + 0x662\n"
    "\t.globl\tk_gtos_str_2p_battle_jp\nk_gtos_str_2p_battle_jp = s_gtos_hi_bss + 0x689\n"
    "\t.globl\tk_gtos_str_exit_jp\nk_gtos_str_exit_jp = s_gtos_hi_bss + 0x835\n"
    "\t.globl\tg_gtos_us_ctrl_exit_label\ng_gtos_us_ctrl_exit_label = k_gtos_str_exit_jp\n"
    "\t.globl\tk_gtos_str_ps_unit_jp\nk_gtos_str_ps_unit_jp = s_gtos_hi_bss + 0xc1e\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\nk_gtmain_mc_files_free_fmt = s_gtos_hi_bss + 0xc7f\n"
    "\t.globl\tk_gt_tune_group_suspension\nk_gt_tune_group_suspension = s_gtos_hi_bss + 0xda1\n"
    "\t.globl\tk_gt_tune_group_engine\nk_gt_tune_group_engine = s_gtos_hi_bss + 0xdad\n"
    "\t.globl\tk_gt_tune_group_drivetrain\nk_gt_tune_group_drivetrain = s_gtos_hi_bss + 0xdc2\n"
    "\t.globl\tk_gt_tune_group_aspiration\nk_gt_tune_group_aspiration = s_gtos_hi_bss + 0xdd2\n"
    "\t.globl\tg_gtos_us_ctrl_brakes_label\ng_gtos_us_ctrl_brakes_label = s_gtos_hi_bss + 0xe49\n"
    "\t.globl\tk_gt_tune_lbl_tires\nk_gt_tune_lbl_tires = s_gtos_hi_bss + 0xe90\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\nk_gt_tune_lbl_brake_type = s_gtos_hi_bss + 0xea9\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\nk_gt_tune_lbl_brake_controller = s_gtos_hi_bss + 0xeb9\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\nk_gt_tune_lbl_suspension_type = s_gtos_hi_bss + 0xecc\n"
    "\t.globl\tk_gt_tune_lbl_computer\nk_gt_tune_lbl_computer = s_gtos_hi_bss + 0xede\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\nk_gt_tune_lbl_turbine_type = s_gtos_hi_bss + 0xee9\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\nk_gt_tune_lbl_na_tuning = s_gtos_hi_bss + 0xef8\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\nk_gt_tune_lbl_gear_type = s_gtos_hi_bss + 0xf20\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\nk_gt_tune_lbl_flywheel = s_gtos_hi_bss + 0xf2f\n"
    "\t.globl\tk_gt_tune_lbl_clutch\nk_gt_tune_lbl_clutch = s_gtos_hi_bss + 0xf3e\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\nk_gt_tune_lbl_drive_shaft = s_gtos_hi_bss + 0xf48\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\nk_gt_tune_lbl_muffler_air_filter = s_gtos_hi_bss + 0xf58\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\nk_gt_tune_lbl_intercooler = s_gtos_hi_bss + 0xf6c\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\nk_gt_tune_lbl_front_stabilizer = s_gtos_hi_bss + 0xfad\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\nk_gt_tune_lbl_rear_stabilizer = s_gtos_hi_bss + 0xfc1\n"
    "\t.globl\tk_gt_tune_lbl_normal\nk_gt_tune_lbl_normal = s_gtos_hi_bss + 0xfd5\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\nk_gt_tune_lbl_semi_r_hh = s_gtos_hi_bss + 0xfe9\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\nk_gt_tune_lbl_semi_r_sh = s_gtos_hi_bss + 0xffa\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\nk_gt_tune_lbl_semi_r_hs = s_gtos_hi_bss + 0x100b\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\nk_gt_tune_lbl_semi_r_ss = s_gtos_hi_bss + 0x101c\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\nk_gt_tune_lbl_racing_hh = s_gtos_hi_bss + 0x102d\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\nk_gt_tune_lbl_racing_sh = s_gtos_hi_bss + 0x103d\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\nk_gt_tune_lbl_racing_hs = s_gtos_hi_bss + 0x104d\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\nk_gt_tune_lbl_racing_ss = s_gtos_hi_bss + 0x105d\n"
    "\t.globl\tk_gt_tune_lbl_racing\nk_gt_tune_lbl_racing = s_gtos_hi_bss + 0x106d\n"
    "\t.globl\tk_gt_tune_lbl_sports\nk_gt_tune_lbl_sports = s_gtos_hi_bss + 0x107a\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\nk_gt_tune_lbl_semi_racing = s_gtos_hi_bss + 0x1084\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\nk_gt_tune_lbl_racing_support = s_gtos_hi_bss + 0x1091\n"
    "\t.globl\tk_gt_tune_lbl_soft\nk_gt_tune_lbl_soft = s_gtos_hi_bss + 0x10a0\n"
    "\t.globl\tk_gt_tune_lbl_medium\nk_gt_tune_lbl_medium = s_gtos_hi_bss + 0x10a8\n"
    "\t.globl\tk_gt_tune_lbl_hard\nk_gt_tune_lbl_hard = s_gtos_hi_bss + 0x10af\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\nk_gt_tune_lbl_tuned_rom = s_gtos_hi_bss + 0x10b4\n"
    "\t.globl\tk_gt_tune_lbl_spec1\nk_gt_tune_lbl_spec1 = s_gtos_hi_bss + 0x10c6\n"
    "\t.globl\tk_gt_tune_lbl_spec2\nk_gt_tune_lbl_spec2 = s_gtos_hi_bss + 0x10d0\n"
    "\t.globl\tk_gt_tune_lbl_spec3\nk_gt_tune_lbl_spec3 = s_gtos_hi_bss + 0x10da\n"
    "\t.globl\tk_gt_tune_lbl_spec4\nk_gt_tune_lbl_spec4 = s_gtos_hi_bss + 0x10e4\n"
    "\t.globl\tk_gt_tune_lbl_stage1\nk_gt_tune_lbl_stage1 = s_gtos_hi_bss + 0x10ee\n"
    "\t.globl\tk_gt_tune_lbl_stage2\nk_gt_tune_lbl_stage2 = s_gtos_hi_bss + 0x10f6\n"
    "\t.globl\tk_gt_tune_lbl_stage3\nk_gt_tune_lbl_stage3 = s_gtos_hi_bss + 0x10fe\n"
    "\t.globl\tk_gt_tune_lbl_close\nk_gt_tune_lbl_close = s_gtos_hi_bss + 0x1106\n"
    "\t.globl\tk_gt_tune_lbl_super_close\nk_gt_tune_lbl_super_close = s_gtos_hi_bss + 0x1112\n"
    "\t.globl\tk_gt_tune_lbl_single\nk_gt_tune_lbl_single = s_gtos_hi_bss + 0x1124\n"
    "\t.globl\tk_gt_tune_lbl_twin\nk_gt_tune_lbl_twin = s_gtos_hi_bss + 0x112c\n"
    "\t.globl\tk_gt_tune_lbl_triple\nk_gt_tune_lbl_triple = s_gtos_hi_bss + 0x1134\n"
    "\t.globl\tk_gt_tune_lbl_carbon\nk_gt_tune_lbl_carbon = s_gtos_hi_bss + 0x113d\n"
    "\t.globl\tk_gtmain_mc_save_game_label\nk_gtmain_mc_save_game_label = s_gtos_hi_bss + 0x1149\n"
    "\t.globl\tk_gtmain_mc_load_game_label\nk_gtmain_mc_load_game_label = s_gtos_hi_bss + 0x115c\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\nk_gtmain_eu_mc_new_file_label = s_gtos_hi_bss + 0x116d\n"
    "\t.globl\tg_gtos_us_replay_new_file_label\ng_gtos_us_replay_new_file_label = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\nk_gtmain_eu_mc_exit_label = s_gtos_hi_bss + 0x1181\n"
    "\t.globl\tg_gtos_us_replay_exit_entry_label\ng_gtos_us_replay_exit_entry_label = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_us_replay_ok_entry_label\ng_gtos_us_replay_ok_entry_label = s_gtos_hi_bss + 0x118d\n"
    "\t.globl\tg_gtos_us_replay_time_trial_label\ng_gtos_us_replay_time_trial_label = s_gtos_hi_bss + 0x1195\n"
    "\t.globl\tg_gtos_us_replay_accel_400m_label\ng_gtos_us_replay_accel_400m_label = s_gtos_hi_bss + 0x11a9\n"
    "\t.globl\tg_gtos_us_replay_accel_1000m_label\ng_gtos_us_replay_accel_1000m_label = s_gtos_hi_bss + 0x11af\n"
    "\t.globl\tg_gtos_us_replay_max_speed_label\ng_gtos_us_replay_max_speed_label = s_gtos_hi_bss + 0x11b6\n"
    "\t.globl\tg_gtos_us_replay_test_course_label\ng_gtos_us_replay_test_course_label = s_gtos_hi_bss + 0x11da\n"
    "\t.globl\tg_gtos_us_replay_license_label\ng_gtos_us_replay_license_label = s_gtos_hi_bss + 0x11ed\n"
    "\t.globl\tg_gtos_us_replay_license_b_fmt\ng_gtos_us_replay_license_b_fmt = s_gtos_hi_bss + 0x11f6\n"
    "\t.globl\tk_gtos_mc_rename_complete_status_jp\nk_gtos_mc_rename_complete_status_jp = s_gtos_hi_bss + 0x1204\n"
    "\t.globl\tg_gtos_us_replay_license_ia_fmt\ng_gtos_us_replay_license_ia_fmt = s_gtos_hi_bss + 0x1212\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\nk_gtmain_mc_other_car_file_txt = s_gtos_hi_bss + 0x1221\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\nk_gtmain_mc_missing_parts_txt = s_gtos_hi_bss + 0x1246\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\nk_gtmain_mc_can_load_txt = s_gtos_hi_bss + 0x1262\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\nk_gtmain_eu_mc_overwrite_txt = s_gtos_hi_bss + 0x1276\n"
    "\t.globl\tg_rpl_mc_str_0\ng_rpl_mc_str_0 = k_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\nk_gtmain_eu_mc_cancel_txt = s_gtos_hi_bss + 0x1285\n"
    "\t.globl\tg_rpl_mc_str_7\ng_rpl_mc_str_7 = k_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\nk_gtmain_eu_mc_new_file_txt = s_gtos_hi_bss + 0x128d\n"
    "\t.globl\tg_rpl_mc_str_6\ng_rpl_mc_str_6 = k_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_rpl_mc_str_8\ng_rpl_mc_str_8 = s_gtos_hi_bss + 0x12a1\n"
    "\t.globl\tg_rpl_mc_str_1\ng_rpl_mc_str_1 = s_gtos_hi_bss + 0x12ab\n"
    "\t.globl\tg_rpl_mc_str_2\ng_rpl_mc_str_2 = s_gtos_hi_bss + 0x12b5\n"
    "\t.globl\tg_rpl_mc_str_4\ng_rpl_mc_str_4 = s_gtos_hi_bss + 0x12c4\n"
    "\t.globl\tg_rpl_mc_str_3\ng_rpl_mc_str_3 = s_gtos_hi_bss + 0x12e6\n"
    "\t.globl\tg_rpl_mc_str_5\ng_rpl_mc_str_5 = s_gtos_hi_bss + 0x12f8\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\ng_gtmain_eu_mc_replay_blocks_hdr = s_gtos_hi_bss + 0x131f\n"
    "\t.globl\tk_gtos_replay_delete_prompt\nk_gtos_replay_delete_prompt = s_gtos_hi_bss + 0x135c\n"
    "\t.globl\tk_gtos_replay_delete_prompt_negcon\nk_gtos_replay_delete_prompt_negcon = s_gtos_hi_bss + 0x137b\n"
    "\t.globl\tk_gtos_jp_mc_need_sector_fmt\nk_gtos_jp_mc_need_sector_fmt = s_gtos_hi_bss + 0x1397\n"
    "\t.globl\tk_gtos_jp_mc_files_free_sector_fmt\nk_gtos_jp_mc_files_free_sector_fmt = s_gtos_hi_bss + 0x13b1\n"
    "\t.globl\tg_gtos_us_mc_sector_unit_str\ng_gtos_us_mc_sector_unit_str = s_gtos_hi_bss + 0x13d8\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\nk_gtmain_mc_slot_number_fmt = s_gtos_hi_bss + 0x13e0\n"
    "\t.globl\tg_us_cup_bss_10\ng_us_cup_bss_10 = s_gtos_hi_bss + 0x13e7\n"
    "\t.globl\tg_us_cup_bss_0\ng_us_cup_bss_0 = s_gtos_hi_bss + 0x13f9\n"
    "\t.globl\tg_us_cup_bss_1\ng_us_cup_bss_1 = s_gtos_hi_bss + 0x1405\n"
    "\t.globl\tg_us_cup_bss_2\ng_us_cup_bss_2 = s_gtos_hi_bss + 0x1412\n"
    "\t.globl\tg_us_cup_bss_3\ng_us_cup_bss_3 = s_gtos_hi_bss + 0x141a\n"
    "\t.globl\tg_us_cup_bss_4\ng_us_cup_bss_4 = s_gtos_hi_bss + 0x1424\n"
    "\t.globl\tg_us_cup_bss_5\ng_us_cup_bss_5 = s_gtos_hi_bss + 0x1434\n"
    "\t.globl\tg_us_cup_bss_6\ng_us_cup_bss_6 = s_gtos_hi_bss + 0x1449\n"
    "\t.globl\tg_us_cup_bss_7\ng_us_cup_bss_7 = s_gtos_hi_bss + 0x1457\n"
    "\t.globl\tg_us_cup_bss_8\ng_us_cup_bss_8 = s_gtos_hi_bss + 0x145f\n"
    "\t.globl\tg_us_cup_bss_9\ng_us_cup_bss_9 = s_gtos_hi_bss + 0x1467\n"
    "\t.globl\tg_us_cup_bss_11\ng_us_cup_bss_11 = s_gtos_hi_bss + 0x1471\n"
    "\t.globl\tg_us_cup_bss_12\ng_us_cup_bss_12 = s_gtos_hi_bss + 0x147b\n"
    "\t.globl\tg_us_cup_bss_13\ng_us_cup_bss_13 = s_gtos_hi_bss + 0x148f\n"
    "\t.globl\tg_us_cup_bss_14\ng_us_cup_bss_14 = s_gtos_hi_bss + 0x14a2\n"
    "\t.globl\tg_us_cup_bss_15\ng_us_cup_bss_15 = s_gtos_hi_bss + 0x14b0\n"
    "\t.globl\tg_us_cup_bss_16\ng_us_cup_bss_16 = s_gtos_hi_bss + 0x14c0\n"
    "\t.globl\tg_us_cup_bss_17\ng_us_cup_bss_17 = s_gtos_hi_bss + 0x14ce\n"
    "\t.globl\t_que\n_que = s_gtos_hi_bss + 0x14f0\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtos_hi_bss + 0x1670\n"
    "\t.globl\tg_gtos_arcade_car_color_cnt\ng_gtos_arcade_car_color_cnt = s_gtos_hi_bss + 0x1690\n"
    "\t.globl\tg_gtos_us_active_input_state_ptr\ng_gtos_us_active_input_state_ptr = s_gtos_hi_bss + 0x16b8\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = g_gtos_us_active_input_state_ptr\n"
    "\t.globl\tg_gtos_lang_select_menu_ctx_buf\ng_gtos_lang_select_menu_ctx_buf = s_gtos_hi_bss + 0x16c0\n"
    "\t.globl\tg_gtos_menu_ctx_storage\ng_gtos_menu_ctx_storage = g_gtos_lang_select_menu_ctx_buf\n"
    "\t.globl\tg_gtos_menu_stack_depth\ng_gtos_menu_stack_depth = s_gtos_hi_bss + 0x17c0\n"
    "\t.globl\tg_gtos_menu_viewport_w\ng_gtos_menu_viewport_w = s_gtos_hi_bss + 0x17ca\n"
    "\t.globl\tg_gtos_menu_viewport_h\ng_gtos_menu_viewport_h = s_gtos_hi_bss + 0x17cc\n"
    "\t.globl\tg_gtos_menu_grid_cols\ng_gtos_menu_grid_cols = s_gtos_hi_bss + 0x17ce\n"
    "\t.globl\tg_gtos_menu_grid_rows\ng_gtos_menu_grid_rows = s_gtos_hi_bss + 0x17d0\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\ng_gtos_menu_bg_scroll_flag = s_gtos_hi_bss + 0x17d2\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\ng_gtos_carcade_p2_stage_buf = s_gtos_hi_bss + 0x1810\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\ng_gtos_carcade_p1_stage_buf = s_gtos_hi_bss + 0x1814\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\ng_gtos_arcade_bonus_course_sprs = s_gtos_hi_bss + 0x1820\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\ng_gtos_arcade_mode_banner_sprs = s_gtos_hi_bss + 0x1850\n"
    "\t.globl\tg_gtos_arcade_course_sprs\ng_gtos_arcade_course_sprs = s_gtos_hi_bss + 0x1880\n"
    "\t.globl\tg_gtos_menu_cmd\ng_gtos_menu_cmd = s_gtos_hi_bss + 0x1900\n"
    "\t.globl\tg_gtos_main_menu_dest_id\ng_gtos_main_menu_dest_id = s_gtos_hi_bss + 0x1901\n"
    "\t.globl\tg_gtos_menu_cmd_mode\ng_gtos_menu_cmd_mode = g_gtos_main_menu_dest_id\n"
    "\t.globl\tg_gtos_menu_cmd_selection\ng_gtos_menu_cmd_selection = s_gtos_hi_bss + 0x1902\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\ng_gtos_menu_cmd_maker_p1 = s_gtos_hi_bss + 0x1903\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\ng_gtos_menu_cmd_pad_p1_a = s_gtos_hi_bss + 0x1904\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\ng_gtos_menu_cmd_model_p1 = s_gtos_hi_bss + 0x1905\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\ng_gtos_menu_cmd_model_p2 = s_gtos_hi_bss + 0x1906\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\ng_gtos_menu_cmd_color_p1 = s_gtos_hi_bss + 0x1907\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\ng_gtos_menu_cmd_pad_p1_b = s_gtos_hi_bss + 0x1908\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\ng_gtos_menu_cmd_setting_p1 = s_gtos_hi_bss + 0x1909\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\ng_gtos_menu_cmd_setting_p2 = s_gtos_hi_bss + 0x190a\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\ng_gtos_menu_cmd_gear_p1 = s_gtos_hi_bss + 0x190b\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\ng_gtos_menu_cmd_gear_p2 = s_gtos_hi_bss + 0x190c\n"
    "\t.globl\tg_gtos_menu_cmd_course\ng_gtos_menu_cmd_course = s_gtos_hi_bss + 0x190d\n"
    "\t.globl\tg_gtos_arcade_file_archive\ng_gtos_arcade_file_archive = s_gtos_hi_bss + 0x1910\n"
    "\t.globl\tg_gtos_carcade_slots\ng_gtos_carcade_slots = s_gtos_hi_bss + 0x1920\n"
    "\t.globl\tg_gtos_localized_course_str_buf\ng_gtos_localized_course_str_buf = s_gtos_hi_bss + 0x19c0\n"
    "\t.globl\tg_demo_title_str\ng_demo_title_str = s_gtos_hi_bss + 0x1a23\n"
    "\t.globl\tk_gtos_jp_replay_watch_help\nk_gtos_jp_replay_watch_help = s_gtos_hi_bss + 0x1ad2\n"
    "\t.globl\tk_gtos_jp_replay_rename_help\nk_gtos_jp_replay_rename_help = s_gtos_hi_bss + 0x1ae6\n"
    "\t.globl\tk_gtos_jp_replay_delete_help\nk_gtos_jp_replay_delete_help = s_gtos_hi_bss + 0x1b04\n"
    "\t.globl\tk_gtos_jp_replay_exit_help\nk_gtos_jp_replay_exit_help = s_gtos_hi_bss + 0x1b22\n"
    "\t.globl\tk_gtos_jp_replay_demo_help\nk_gtos_jp_replay_demo_help = s_gtos_hi_bss + 0x1b29\n"
    "\t.globl\tg_opt_title_str\ng_opt_title_str = s_gtos_hi_bss + 0x1b83\n"
    "\t.globl\tk_gtos_jp_car_class_label\nk_gtos_jp_car_class_label = s_gtos_hi_bss + 0x1bd4\n"
    "\t.globl\tg_gtos_us_car_stat_labels\ng_gtos_us_car_stat_labels = s_gtos_hi_bss + 0x1bdb\n"
    "\t.globl\tg_gtos_us_ctrl_accel_label\ng_gtos_us_ctrl_accel_label = s_gtos_hi_bss + 0x1be9\n"
    "\t.globl\tg_gtos_us_change_color_label\ng_gtos_us_change_color_label = s_gtos_hi_bss + 0x1c4b\n"
    "\t.globl\tk_gtos_jp_record_total_label\nk_gtos_jp_record_total_label = s_gtos_hi_bss + 0x1d3a\n"
    "\t.globl\tg_gtos_us_versus_player_labels\ng_gtos_us_versus_player_labels = s_gtos_hi_bss + 0x1d56\n"
    "\t.globl\tg_gtos_us_no_records_label\ng_gtos_us_no_records_label = s_gtos_hi_bss + 0x1d76\n"
    "\t.globl\tk_gtos_jp_opt_sound_label\nk_gtos_jp_opt_sound_label = s_gtos_hi_bss + 0x1e36\n"
    "\t.globl\tg_gtos_view_status_heading_str\ng_gtos_view_status_heading_str = s_gtos_hi_bss + 0x1e89\n"
    "\t.globl\tg_gtos_us_dpad_assign_hint\ng_gtos_us_dpad_assign_hint = s_gtos_hi_bss + 0x1f6f\n"
    "\t.globl\tk_gtos_jp_opt_default_label\nk_gtos_jp_opt_default_label = s_gtos_hi_bss + 0x1fa1\n"
    "\t.globl\tk_gtos_jp_ctrl_digital_label\nk_gtos_jp_ctrl_digital_label = s_gtos_hi_bss + 0x1fba\n"
    "\t.globl\tg_gtos_us_ctrl_gauge_sublabels\ng_gtos_us_ctrl_gauge_sublabels = s_gtos_hi_bss + 0x1fe2\n"
    "\t.globl\tg_gtos_us_ctrl_steering_label\ng_gtos_us_ctrl_steering_label = s_gtos_hi_bss + 0x2002\n"
    "\t.globl\tg_gtos_us_ctrl_push_r_hint\ng_gtos_us_ctrl_push_r_hint = s_gtos_hi_bss + 0x209d\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_max_prompt\nk_gtos_jp_ctrl_steer_max_prompt = s_gtos_hi_bss + 0x20dd\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_opp_max_prompt\nk_gtos_jp_ctrl_steer_opp_max_prompt = s_gtos_hi_bss + 0x2101\n"
    "\t.globl\tk_gtos_jp_calib_steer_center_help\nk_gtos_jp_calib_steer_center_help = s_gtos_hi_bss + 0x2127\n"
    "\t.globl\tk_gtos_jp_calib_steer_margin_help\nk_gtos_jp_calib_steer_margin_help = s_gtos_hi_bss + 0x214b\n"
    "\t.globl\tk_gtos_jp_calib_steer_lock_help\nk_gtos_jp_calib_steer_lock_help = s_gtos_hi_bss + 0x2178\n"
    "\t.globl\tk_gtos_jp_calib_accel_margin_help\nk_gtos_jp_calib_accel_margin_help = s_gtos_hi_bss + 0x21a7\n"
    "\t.globl\tk_gtos_jp_calib_accel_lock_help\nk_gtos_jp_calib_accel_lock_help = s_gtos_hi_bss + 0x21d4\n"
    "\t.globl\tk_gtos_jp_calib_brake_margin_help\nk_gtos_jp_calib_brake_margin_help = s_gtos_hi_bss + 0x2204\n"
    "\t.globl\tk_gtos_jp_calib_brake_lock_help\nk_gtos_jp_calib_brake_lock_help = s_gtos_hi_bss + 0x222b\n"
    "\t.globl\tk_gtos_jp_calib_exit_help\nk_gtos_jp_calib_exit_help = s_gtos_hi_bss + 0x225d\n"
    "\t.globl\tk_gtos_jp_bonus_locked_qmark_str\nk_gtos_jp_bonus_locked_qmark_str = s_gtos_hi_bss + 0x2267\n"
    "\t.globl\tk_gtos_jp_bonus_ending_movie_label\nk_gtos_jp_bonus_ending_movie_label = s_gtos_hi_bss + 0x2269\n"
    "\t.globl\tk_gtos_jp_bonus_gt_hifi_label\nk_gtos_jp_bonus_gt_hifi_label = s_gtos_hi_bss + 0x2282\n"
    "\t.globl\tg_gtos_preview_movie_ctx\ng_gtos_preview_movie_ctx = s_gtos_hi_bss + 0x2320\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\ng_gtos_preview_movie_ring_q = s_gtos_hi_bss + 0x2370\n"
    "\t.globl\tg_gtos_us_transition_active_flag\ng_gtos_us_transition_active_flag = s_gtos_hi_bss + 0x2380\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = g_gtos_us_transition_active_flag\n"
    "\t.globl\tg_gtos_preview_movie_active\ng_gtos_preview_movie_active = g_gtos_us_transition_active_flag\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\ng_gtos_eu_vsync_tick_flag = s_gtos_hi_bss + 0x2381\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\ng_gtos_preview_movie_dct_buf = s_gtos_hi_bss + 0x2384\n"
    "\t.globl\tg_gtos_us_transition_countdown\ng_gtos_us_transition_countdown = s_gtos_hi_bss + 0x2388\n"
    "\t.globl\tg_gtos_preview_movie_delay\ng_gtos_preview_movie_delay = g_gtos_us_transition_countdown\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\ng_gtos_preview_movie_rl_buf = s_gtos_hi_bss + 0x238c\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = s_gtos_hi_bss + 0x2390\n"
    "\t.globl\tg_gtos_preview_movie_frames\ng_gtos_preview_movie_frames = g_gtos_eu_movie_frame_counter\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = s_gtos_hi_bss + 0x2394\n"
    "\t.globl\tg_gtos_preview_movie_skip\ng_gtos_preview_movie_skip = g_gtos_eu_frame_wait_counter\n"
    "\t.globl\tg_gtos_car_sel_color_idx\ng_gtos_car_sel_color_idx = s_gtos_hi_bss + 0x23a0\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\ng_gtos_car_sel_rot_angle = s_gtos_hi_bss + 0x23a4\n"
    "\t.globl\tg_gtos_car_sel_color_count\ng_gtos_car_sel_color_count = s_gtos_hi_bss + 0x23a8\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\ng_gtos_car_sel_p2_stats = s_gtos_hi_bss + 0x23b0\n"
    "\t.globl\tg_gtos_car_sel_img_slot\ng_gtos_car_sel_img_slot = s_gtos_hi_bss + 0x23c0\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\ng_gtos_car_sel_p2_img_slot = s_gtos_hi_bss + 0x23c1\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\ng_gtos_car_sel_p1_stats = s_gtos_hi_bss + 0x23d0\n"
    "\t.globl\tg_gtos_us_versus_p1_ready_flag\ng_gtos_us_versus_p1_ready_flag = s_gtos_hi_bss + 0x23e0\n"
    "\t.globl\tg_gtos_car_sel_step_p1\ng_gtos_car_sel_step_p1 = g_gtos_us_versus_p1_ready_flag\n"
    "\t.globl\tg_gtos_us_versus_p2_ready_flag\ng_gtos_us_versus_p2_ready_flag = s_gtos_hi_bss + 0x23e1\n"
    "\t.globl\tg_gtos_car_sel_step_p2\ng_gtos_car_sel_step_p2 = g_gtos_us_versus_p2_ready_flag\n"
    "\t.globl\tg_gtos_active_options_ptr\ng_gtos_active_options_ptr = s_gtos_hi_bss + 0x23e4\n"
    "\t.globl\tg_gtos_options_ptr\ng_gtos_options_ptr = g_gtos_active_options_ptr\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = s_gtos_hi_bss + 0x23e8\n"
    "\t.globl\tg_gtos_launch_replay_flag\ng_gtos_launch_replay_flag = g_gtos_eu_replay_launch_flag\n"
    "\t.globl\tg_gtos_us_replay_work_buf_ptr\ng_gtos_us_replay_work_buf_ptr = s_gtos_hi_bss + 0x23f0\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = g_gtos_us_replay_work_buf_ptr\n"
    "\t.globl\tg_gtos_us_replay_header_ptr\ng_gtos_us_replay_header_ptr = s_gtos_hi_bss + 0x23f4\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = g_gtos_us_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_title_buf\ng_gtos_replay_title_buf = s_gtos_hi_bss + 0x2400\n"
    "\t.globl\tk_gt_tune_title_stabilizer\nk_gt_tune_title_stabilizer = s_gtos_hi_bss + 0x2525\n"
    "\t.globl\tk_gt_tune_title_brake_balance\nk_gt_tune_title_brake_balance = s_gtos_hi_bss + 0x2541\n"
    "\t.globl\tk_gt_tune_title_tires\nk_gt_tune_title_tires = s_gtos_hi_bss + 0x25b3\n"
    "\t.globl\tk_gt_tune_title_brake_type\nk_gt_tune_title_brake_type = s_gtos_hi_bss + 0x25cb\n"
    "\t.globl\tk_gt_tune_title_suspension_type\nk_gt_tune_title_suspension_type = s_gtos_hi_bss + 0x25e6\n"
    "\t.globl\tk_gt_tune_title_computer\nk_gt_tune_title_computer = s_gtos_hi_bss + 0x2603\n"
    "\t.globl\tk_gt_tune_title_turbine_type\nk_gt_tune_title_turbine_type = s_gtos_hi_bss + 0x2617\n"
    "\t.globl\tk_gt_tune_title_na_tuning\nk_gt_tune_title_na_tuning = s_gtos_hi_bss + 0x262d\n"
    "\t.globl\tk_gt_tune_title_gear_type\nk_gt_tune_title_gear_type = s_gtos_hi_bss + 0x264b\n"
    "\t.globl\tk_gt_tune_title_flywheel\nk_gt_tune_title_flywheel = s_gtos_hi_bss + 0x2669\n"
    "\t.globl\tk_gt_tune_title_clutch\nk_gt_tune_title_clutch = s_gtos_hi_bss + 0x2688\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\nk_gt_tune_title_drive_shaft = s_gtos_hi_bss + 0x26a1\n"
    "\t.globl\tk_gt_tune_title_muffler\nk_gt_tune_title_muffler = s_gtos_hi_bss + 0x26c0\n"
    "\t.globl\tk_gt_tune_title_intercooler\nk_gt_tune_title_intercooler = s_gtos_hi_bss + 0x26e1\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\nk_gtmain_mc_delete_setting_title = s_gtos_hi_bss + 0x2701\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\nk_gtmain_mc_save_setting_title = s_gtos_hi_bss + 0x2718\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\nk_gtmain_mc_load_setting_title = s_gtos_hi_bss + 0x2730\n"
    "\t.globl\tk_gt_tune_desc_default_parts\nk_gt_tune_desc_default_parts = s_gtos_hi_bss + 0x275d\n"
    "\t.globl\tk_gt_tune_cur_tires\nk_gt_tune_cur_tires = s_gtos_hi_bss + 0x29b5\n"
    "\t.globl\tk_gt_tune_cur_brake_type\nk_gt_tune_cur_brake_type = s_gtos_hi_bss + 0x29c9\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\nk_gt_tune_cur_brake_controller = s_gtos_hi_bss + 0x29dc\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\nk_gt_tune_cur_suspension_type = s_gtos_hi_bss + 0x29ef\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\nk_gt_tune_cur_stabilizers = s_gtos_hi_bss + 0x2a08\n"
    "\t.globl\tk_gt_tune_cur_computer\nk_gt_tune_cur_computer = s_gtos_hi_bss + 0x2a24\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\nk_gt_tune_cur_turbine_type = s_gtos_hi_bss + 0x2a39\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\nk_gt_tune_cur_na_tuning = s_gtos_hi_bss + 0x2a50\n"
    "\t.globl\tk_gt_tune_cur_gear_type\nk_gt_tune_cur_gear_type = s_gtos_hi_bss + 0x2a71\n"
    "\t.globl\tk_gt_tune_cur_flywheel\nk_gt_tune_cur_flywheel = s_gtos_hi_bss + 0x2a89\n"
    "\t.globl\tk_gt_tune_cur_clutch\nk_gt_tune_cur_clutch = s_gtos_hi_bss + 0x2aa3\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\nk_gt_tune_cur_drive_shaft = s_gtos_hi_bss + 0x2ab7\n"
    "\t.globl\tk_gt_tune_cur_muffler\nk_gt_tune_cur_muffler = s_gtos_hi_bss + 0x2ad2\n"
    "\t.globl\tk_gt_tune_cur_intercooler\nk_gt_tune_cur_intercooler = s_gtos_hi_bss + 0x2af6\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\nk_gt_tune_desc_semi_racing_tires = s_gtos_hi_bss + 0x2c6d\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\nk_gt_tune_desc_racing_tires = s_gtos_hi_bss + 0x2c90\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\nk_gt_tune_desc_carbon_brake_pads = s_gtos_hi_bss + 0x2ca7\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\nk_gt_tune_desc_brake_balance = s_gtos_hi_bss + 0x2cca\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\nk_gt_tune_desc_susp_street_spec = s_gtos_hi_bss + 0x2cf8\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\nk_gt_tune_desc_susp_circuit_spec = s_gtos_hi_bss + 0x2d0d\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\nk_gt_tune_desc_susp_full_custom = s_gtos_hi_bss + 0x2d24\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\nk_gt_tune_desc_stabilizer_roll = s_gtos_hi_bss + 0x2d48\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\nk_gt_tune_desc_sports_computer = s_gtos_hi_bss + 0x2d65\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\nk_gt_tune_desc_lightly_modified = s_gtos_hi_bss + 0x2d82\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\nk_gt_tune_desc_turbo_racing = s_gtos_hi_bss + 0x2d98\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\nk_gt_tune_desc_turbo_0_400 = s_gtos_hi_bss + 0x2dc1\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\nk_gt_tune_desc_turbo_max_speed = s_gtos_hi_bss + 0x2de5\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\nk_gt_tune_desc_na_light_racing = s_gtos_hi_bss + 0x2e3f\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\nk_gt_tune_desc_na_heavy_racing = s_gtos_hi_bss + 0x2e63\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\nk_gt_tune_desc_gear_close_ratio = s_gtos_hi_bss + 0x2e8b\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\nk_gt_tune_desc_gear_super_close = s_gtos_hi_bss + 0x2ead\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\nk_gt_tune_desc_gear_full_custom = s_gtos_hi_bss + 0x2ed5\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\nk_gt_tune_desc_flywheel_response = s_gtos_hi_bss + 0x2ef5\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\nk_gt_tune_desc_clutch_power = s_gtos_hi_bss + 0x2f16\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\nk_gt_tune_desc_clutch_twin_blade = s_gtos_hi_bss + 0x2f2a\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\nk_gt_tune_desc_clutch_triple_blade = s_gtos_hi_bss + 0x2f4c\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\nk_gt_tune_desc_carbon_prop_shaft = s_gtos_hi_bss + 0x2f70\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\nk_gt_tune_desc_muffler_sports = s_gtos_hi_bss + 0x2f91\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\nk_gt_tune_desc_muffler_competition = s_gtos_hi_bss + 0x2fab\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\nk_gt_tune_desc_muffler_racing = s_gtos_hi_bss + 0x2fc8\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\nk_gt_tune_desc_intercooler_high_cap = s_gtos_hi_bss + 0x2fec\n"
    "\t.globl\tg_gtmain_us_current_car_ptr\ng_gtmain_us_current_car_ptr = s_gtos_hi_bss + 0x3014\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = g_gtmain_us_current_car_ptr\n"
    "\t.globl\tg_gtmain_us_owned_parts_ptr\ng_gtmain_us_owned_parts_ptr = s_gtos_hi_bss + 0x3018\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\ng_gtmain_jp_owned_parts_ptr = g_gtmain_us_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_us_default_parts_buf\ng_gtmain_us_default_parts_buf = s_gtos_hi_bss + 0x301c\n"
    "\t.globl\tg_gtos_default_part_mask_0\ng_gtos_default_part_mask_0 = g_gtmain_us_default_parts_buf\n"
    "\t.globl\tg_gtos_default_part_mask_1\ng_gtos_default_part_mask_1 = s_gtos_hi_bss + 0x301d\n"
    "\t.globl\tg_gtos_default_part_mask_2\ng_gtos_default_part_mask_2 = s_gtos_hi_bss + 0x301e\n"
    "\t.globl\tg_gtos_default_part_mask_3\ng_gtos_default_part_mask_3 = s_gtos_hi_bss + 0x301f\n"
    "\t.globl\tg_gtmain_arcade_class_b_cars\ng_gtmain_arcade_class_b_cars = s_gtos_hi_bss + 0x3020\n"
    "\t.globl\tg_gtos_cd_last_cmd_opcode\ng_gtos_cd_last_cmd_opcode = s_gtos_hi_bss + 0x3024\n"
    "\t.globl\tg_gtos_eu_cd_last_status\ng_gtos_eu_cd_last_status = s_gtos_hi_bss + 0x3028\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\ng_gtos_frame_vsync_cb = s_gtos_hi_bss + 0x3030\n"
    "\t.globl\tg_gtos_frame_vsync_count\ng_gtos_frame_vsync_count = s_gtos_hi_bss + 0x3034\n"
    "\t.globl\tg_gtos_frame_loop_desc\ng_gtos_frame_loop_desc = s_gtos_hi_bss + 0x3038\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\ng_gtos_frame_total_vsyncs = s_gtos_hi_bss + 0x303c\n"
    "\t.globl\tg_gtos_mdec_work_ptr\ng_gtos_mdec_work_ptr = s_gtos_hi_bss + 0x3040\n"
    "\t.globl\tg_gtos_cd_toc_info\ng_gtos_cd_toc_info = s_gtos_hi_bss + 0x3050\n"
    "\t.globl\tg_gtos_font_state\ng_gtos_font_state = s_gtos_hi_bss + 0x3120\n"
    "\t.globl\tg_gtos_font_base_clut\ng_gtos_font_base_clut = s_gtos_hi_bss + 0x3128\n"
    "\t.globl\tg_gtos_font_color_code\ng_gtos_font_color_code = s_gtos_hi_bss + 0x312c\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\ng_gtos_font_color_rgb_hi = s_gtos_hi_bss + 0x312e\n"
    "\t.globl\tg_gtos_font_prim_code\ng_gtos_font_prim_code = s_gtos_hi_bss + 0x312f\n"
    "\t.globl\tg_gtos_font_origin_x\ng_gtos_font_origin_x = s_gtos_hi_bss + 0x3130\n"
    "\t.globl\tg_gtos_font_origin_y\ng_gtos_font_origin_y = s_gtos_hi_bss + 0x3132\n"
    "\t.globl\tg_gtos_font_ot_tail\ng_gtos_font_ot_tail = s_gtos_hi_bss + 0x3134\n"
    "\t.globl\tg_gtos_font_active_clut\ng_gtos_font_active_clut = s_gtos_hi_bss + 0x3138\n"
    "\t.globl\tg_gtos_font_cursor_x\ng_gtos_font_cursor_x = s_gtos_hi_bss + 0x313c\n"
    "\t.globl\tg_gtos_us_font_glyph_spacing\ng_gtos_us_font_glyph_spacing = s_gtos_hi_bss + 0x313e\n"
    "\t.globl\tg_gtos_font_pitch\ng_gtos_font_pitch = g_gtos_us_font_glyph_spacing\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\ng_gtos_cd_read_rem_bytes = s_gtos_hi_bss + 0x3140\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\ng_gtos_cd_read_cur_lba = s_gtos_hi_bss + 0x3144\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\ng_gtos_cd_read_dst_ptr = s_gtos_hi_bss + 0x3148\n"
    "\t.globl\tg_gtos_gpu_pkt_pool_size\ng_gtos_gpu_pkt_pool_size = s_gtos_hi_bss + 0x3150\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtos_hi_bss + 0x3154\n"
    "\t.globl\tg_gtos_gpu_pkt_end\ng_gtos_gpu_pkt_end = s_gtos_hi_bss + 0x3158\n"
    "\t.globl\tg_gtos_gpu_pkt_bases\ng_gtos_gpu_pkt_bases = s_gtos_hi_bss + 0x3160\n"
    "\t.globl\tg_gtos_gpu_pkt_buf_idx\ng_gtos_gpu_pkt_buf_idx = s_gtos_hi_bss + 0x3168\n"
    "\t.globl\tg_gtos_disp_state\ng_gtos_disp_state = s_gtos_hi_bss + 0x3170\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtos_hi_bss + 0x326c\n"
    "\t.globl\tg_gtos_draw_buf_pad_0\ng_gtos_draw_buf_pad_0 = s_gtos_hi_bss + 0x3270\n"
    "\t.globl\tg_gtos_draw_buf_pad_1\ng_gtos_draw_buf_pad_1 = s_gtos_hi_bss + 0x3274\n"
    "\t.globl\tg_gtos_ot_pool_state\ng_gtos_ot_pool_state = s_gtos_hi_bss + 0x3280\n"
    "\t.globl\tk_gtmain_footer_choice_right_rect\nk_gtmain_footer_choice_right_rect = s_gtos_hi_bss + 0x3294\n"
    "\t.globl\tg_gtos_xa_interleave_mask\ng_gtos_xa_interleave_mask = s_gtos_hi_bss + 0x3298\n"
    "\t.globl\tk_gtmain_footer_backdrop_rect\nk_gtmain_footer_backdrop_rect = s_gtos_hi_bss + 0x329c\n"
    "\t.globl\tg_gtos_xa_track_end_lba\ng_gtos_xa_track_end_lba = s_gtos_hi_bss + 0x32a0\n"
    "\t.globl\tk_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = s_gtos_hi_bss + 0x32a4\n"
    "\t.globl\tg_gtos_iso_sector_buf\ng_gtos_iso_sector_buf = s_gtos_hi_bss + 0x32b0\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\ng_gtos_cd_cached_dir_path = s_gtos_hi_bss + 0x3ab0\n"
    "\t.globl\tg_gtos_mc_event_handles\ng_gtos_mc_event_handles = s_gtos_hi_bss + 0x3b30\n"
    "\t.globl\tg_gtos_session_vsync_ticks\ng_gtos_session_vsync_ticks = s_gtos_hi_bss + 0x3b54\n"
    "\t.globl\tg_gtos_global_vsync_ticks\ng_gtos_global_vsync_ticks = s_gtos_hi_bss + 0x3b58\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\ng_gtos_mc_busy_vsync_cb = s_gtos_hi_bss + 0x3b5c\n"
    "\t.globl\tg_gtos_pad_mgr_state\ng_gtos_pad_mgr_state = s_gtos_hi_bss + 0x3b60\n"
    "\t.globl\tg_gtos_pad_dma_bufs\ng_gtos_pad_dma_bufs = s_gtos_hi_bss + 0x3bc0\n"
    "\t.globl\tg_gtos_pad_latched_bufs\ng_gtos_pad_latched_bufs = s_gtos_hi_bss + 0x3c40\n"
    "\t.globl\t_startTime\n_startTime = s_gtos_hi_bss + 0x3cc0\n"
    "\t.globl\t_waitTime\n_waitTime = s_gtos_hi_bss + 0x3cc4\n"
    "\t.globl\tg_gtos_us_session_state_base\ng_gtos_us_session_state_base = s_gtos_hi_bss + 0x3cd0\n"
    "\t.globl\tgtos_state\ngtos_state = g_gtos_us_session_state_base\n"
    "\t.globl\tg_gtos_us_selected_language\ng_gtos_us_selected_language = s_gtos_hi_bss + 0x3d0d\n"
    "\t.globl\tg_gtos_eu_selected_language\ng_gtos_eu_selected_language = g_gtos_us_selected_language\n"
    "\t.globl\tg_gtos_us_boot_resume_target\ng_gtos_us_boot_resume_target = s_gtos_hi_bss + 0x3d0f\n"
    "\t.globl\tg_gtos_title_next_action\ng_gtos_title_next_action = g_gtos_us_boot_resume_target\n"
    "\t.globl\tg_gtos_save_game_ram\ng_gtos_save_game_ram = s_gtos_hi_bss + 0x3d10\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtos_hi_bss + 0x9f0c\n"
    "\t.globl\tg_gtos_arcade_tt_records\ng_gtos_arcade_tt_records = s_gtos_hi_bss + 0xa04c\n"
    "\t.globl\tg_gtos_arcade_hifi_records\ng_gtos_arcade_hifi_records = s_gtos_hi_bss + 0xa5ec\n"
    "\t.globl\tg_gtos_arcade_clear_badges\ng_gtos_arcade_clear_badges = s_gtos_hi_bss + 0xa808\n"
    "\t.globl\tg_gtos_us_options_struct_buf\ng_gtos_us_options_struct_buf = s_gtos_hi_bss + 0xa828\n"
    "\t.globl\tg_gtos_bgm_volume_level\ng_gtos_bgm_volume_level = s_gtos_hi_bss + 0xa837\n"
    "\t.globl\tg_gtos_sfx_volume_level\ng_gtos_sfx_volume_level = s_gtos_hi_bss + 0xa838\n"
    "\t.globl\tg_gtos_us_ctrl_profiles_buf\ng_gtos_us_ctrl_profiles_buf = s_gtos_hi_bss + 0xa852\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\ng_gtos_pad_cfg_profiles = g_gtos_us_ctrl_profiles_buf\n"
    "\t.globl\tg_gtos_save_game_edc\ng_gtos_save_game_edc = s_gtos_hi_bss + 0xa8b4\n"
    "\t.globl\tg_gtos_us_menu_entered_flag\ng_gtos_us_menu_entered_flag = s_gtos_hi_bss + 0xa8c4\n"
    "\t.globl\tg_gtos_exec_launch_kind\ng_gtos_exec_launch_kind = g_gtos_us_menu_entered_flag\n"
    "\t.globl\tg_gtos_exec_arcade_mode\ng_gtos_exec_arcade_mode = s_gtos_hi_bss + 0xa8c5\n"
    "\t.globl\tg_gtos_exec_course_id\ng_gtos_exec_course_id = s_gtos_hi_bss + 0xa8c8\n"
    "\t.globl\tg_gtos_exec_difficulty\ng_gtos_exec_difficulty = s_gtos_hi_bss + 0xa8c9\n"
    "\t.globl\tg_gtos_exec_p1_car_id\ng_gtos_exec_p1_car_id = s_gtos_hi_bss + 0xa8ca\n"
    "\t.globl\tg_gtos_exec_p1_car_color\ng_gtos_exec_p1_car_color = s_gtos_hi_bss + 0xa8cc\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\ng_gtos_exec_p1_gear_type = s_gtos_hi_bss + 0xa8ce\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\ng_gtos_exec_p1_drift_flag = s_gtos_hi_bss + 0xa8cf\n"
    "\t.globl\tg_gtos_exec_p2_car_id\ng_gtos_exec_p2_car_id = s_gtos_hi_bss + 0xa8d0\n"
    "\t.globl\tg_gtos_exec_p2_car_color\ng_gtos_exec_p2_car_color = s_gtos_hi_bss + 0xa8d2\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\ng_gtos_exec_p2_gear_type = s_gtos_hi_bss + 0xa8d4\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\ng_gtos_exec_p2_drift_flag = s_gtos_hi_bss + 0xa8d5\n"
    "\t.globl\tg_gtos_frame_lcg_rng_seed\ng_gtos_frame_lcg_rng_seed = s_gtos_hi_bss + 0xa98c\n"
    "\t.globl\treplays\nreplays = s_gtos_hi_bss + 0xa9b0\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\ng_gtos_replay_hdr_course_id = s_gtos_hi_bss + 0xab44\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\ng_gtos_replay_hdr_car_id = s_gtos_hi_bss + 0xab50\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\ng_gtos_replay_hdr_event_id = s_gtos_hi_bss + 0xac14\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\ng_gtos_replay_hdr_test_idx = s_gtos_hi_bss + 0xac15\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\ng_gtos_replay_hdr_exec_mode = s_gtos_hi_bss + 0xace0\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\ng_gtos_replay_hdr_game_mode = s_gtos_hi_bss + 0xace1\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\ng_gtos_replay_hdr_special_id = s_gtos_hi_bss + 0xace2\n"
    "\t.globl\tghost_replay\nghost_replay = s_gtos_hi_bss + 0xcd04\n"
    "\t.globl\tg_gtos_us_shared_scratch_buf\ng_gtos_us_shared_scratch_buf = s_gtos_hi_bss + 0x160ac\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\ng_gtos_eu_shared_scratch_buf = g_gtos_us_shared_scratch_buf\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\ng_gtos_carcade_hdr_buf = s_gtos_hi_bss + 0x1f8ac\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\ng_gtos_arcade_inst_bank_buf = s_gtos_hi_bss + 0x208ac\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\ng_gtos_arcade_seq_bank_buf = s_gtos_hi_bss + 0x218ac\n"
    "\t.globl\tg_gtos_intro_movie_buf1\ng_gtos_intro_movie_buf1 = s_gtos_hi_bss + 0x220ac\n"
    "\t.globl\tg_gtos_arcade_archive_buf\ng_gtos_arcade_archive_buf = s_gtos_hi_bss + 0x278ac\n"
    "\t.globl\tg_gtos_demo_replay_dir\ng_gtos_demo_replay_dir = s_gtos_hi_bss + 0x27aac\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\ng_gtos_intro_movie_ring_pool = s_gtos_hi_bss + 0x2e0ac\n"
    "\t.globl\tg_gtos_p1_car_model_buf\ng_gtos_p1_car_model_buf = s_gtos_hi_bss + 0xc40ac\n"
    "\t.globl\tg_gtos_p2_car_model_buf\ng_gtos_p2_car_model_buf = s_gtos_hi_bss + 0xca0ac\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\ng_gtos_p1_car_tex_buf = s_gtos_hi_bss + 0xd00ac\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\ng_gtos_p2_car_tex_buf = s_gtos_hi_bss + 0xdc0ac\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtos_hi_bss + 0xe80ac\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtos_hi_bss + 0xf20ac\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\ng_gtos_mdec_still_rl_buf = s_gtos_hi_bss + 0xfa7dc\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtos_hi_bss + 0x1020ac\n"
    "\t.globl\tg_gtos_eu_mc_save_area\ng_gtos_eu_mc_save_area = s_gtos_hi_bss + 0x1120ac\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = g_gtos_eu_mc_save_area\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtos_hi_bss + 0x1310ac\n"
    "\t.globl\tg_gtos_us_mc_op_state\ng_gtos_us_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tgtos_mc_op_state\ngtos_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtos_mc_op_state_pad_0\ng_gtos_mc_op_state_pad_0 = s_gtos_hi_bss + 0x1310b0\n"
    "\t.globl\tg_gtos_us_mc_op_mode\ng_gtos_us_mc_op_mode = s_gtos_hi_bss + 0x1310b4\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = g_gtos_us_mc_op_mode\n"
    "\t.globl\tg_gtos_us_mc_op_is_load\ng_gtos_us_mc_op_is_load = s_gtos_hi_bss + 0x1310b5\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = g_gtos_us_mc_op_is_load\n"
    "\t.globl\tg_gtos_mc_op_state_pad_1\ng_gtos_mc_op_state_pad_1 = s_gtos_hi_bss + 0x1310b8\n"
    "\t.globl\tg_gtos_mc_op_replay_size\ng_gtos_mc_op_replay_size = s_gtos_hi_bss + 0x1310fe\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtos_hi_bss + 0x131104\n"
    "\t.globl\tg_gtos_us_mc_op_allow_cancel\ng_gtos_us_mc_op_allow_cancel = s_gtos_hi_bss + 0x131111\n"
    "\t.globl\tg_gtos_mc_draw_cb\ng_gtos_mc_draw_cb = s_gtos_hi_bss + 0x131558\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtos_hi_bss + 0x1330ac\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtos_hi_bss + 0x1338dc\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtos_hi_bss + 0x13a7e0\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtos_hi_bss + 0x13a7ec\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtos_hi_bss + 0x13a7f0\n"
    "\t.globl\tg_gtos_sysdat_buf\ng_gtos_sysdat_buf = g_system_dat_buf\n"
    "\t.globl\tg_gtos_sysdat_course_count\ng_gtos_sysdat_course_count = g_system_dat_buf + 0x0c\n"
    "\t.globl\tg_gtos_sysdat_car_count\ng_gtos_sysdat_car_count = g_system_dat_buf + 0x0e\n"
    "\t.globl\tg_gtos_sysdat_bgm_count\ng_gtos_sysdat_bgm_count = g_system_dat_buf + 0x12\n"
    "\t.globl\tg_gtos_sysdat_course_codes\ng_gtos_sysdat_course_codes = g_system_dat_buf + 0x18\n"
    "\t.globl\tg_gtos_sysdat_car_names\ng_gtos_sysdat_car_names = g_system_dat_buf + 0x20\n"
    "\t.globl\tg_gtos_sysdat_car_codes\ng_gtos_sysdat_car_codes = g_system_dat_buf + 0x24\n"
    "\t.globl\tg_gtos_sysdat_car_colors\ng_gtos_sysdat_car_colors = g_system_dat_buf + 0x28\n"
    "\t.globl\tg_gtos_us_sysdat_car_names\ng_gtos_us_sysdat_car_names = g_system_dat_buf + 0x2c\n"
    "\t.globl\tg_gtos_sysdat_bgm_codes\ng_gtos_sysdat_bgm_codes = g_system_dat_buf + 0x34\n"
    "\t.globl\tg_gtos_sysdat_xa_tracks\ng_gtos_sysdat_xa_tracks = g_system_dat_buf + 0x38\n"
    "\t.globl\tg_gtos_sysdat_stream_movies\ng_gtos_sysdat_stream_movies = g_system_dat_buf + 0x40\n"
#elif defined(VERSION_EU)
    "\t.globl\tg_gtos_loc_strings_buf\ng_gtos_loc_strings_buf = s_gtos_hi_bss\n"
    "\t.globl\tg_gtos_localized_text_buf\ng_gtos_localized_text_buf = g_gtos_loc_strings_buf\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\nk_gtos_mc_title_save_replay_jp = s_gtos_hi_bss + 0xa\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\nk_gtmain_mc_delete_replay_title = s_gtos_hi_bss + 0x1e\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\nk_gtmain_mc_edit_replay_title = s_gtos_hi_bss + 0x30\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\nk_gtos_mc_title_load_replay_jp = s_gtos_hi_bss + 0x49\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\nk_gtos_mc_title_load_ghost_jp = s_gtos_hi_bss + 0x59\n"
    "\t.globl\tg_gtos_eu_mc_card1_label_str\ng_gtos_eu_mc_card1_label_str = s_gtos_hi_bss + 0xac\n"
    "\t.globl\tg_gtos_eu_osk_end_key_str\ng_gtos_eu_osk_end_key_str = s_gtos_hi_bss + 0x662\n"
    "\t.globl\tk_gtos_str_2p_battle_jp\nk_gtos_str_2p_battle_jp = s_gtos_hi_bss + 0x689\n"
    "\t.globl\tk_gtos_str_exit_jp\nk_gtos_str_exit_jp = s_gtos_hi_bss + 0x835\n"
    "\t.globl\tg_gtos_eu_ctrl_exit_label\ng_gtos_eu_ctrl_exit_label = k_gtos_str_exit_jp\n"
    "\t.globl\tk_gtos_str_ps_unit_jp\nk_gtos_str_ps_unit_jp = s_gtos_hi_bss + 0xc1e\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\nk_gtmain_mc_files_free_fmt = s_gtos_hi_bss + 0xc7f\n"
    "\t.globl\tk_gt_tune_group_suspension\nk_gt_tune_group_suspension = s_gtos_hi_bss + 0xda1\n"
    "\t.globl\tk_gt_tune_group_engine\nk_gt_tune_group_engine = s_gtos_hi_bss + 0xdad\n"
    "\t.globl\tk_gt_tune_group_drivetrain\nk_gt_tune_group_drivetrain = s_gtos_hi_bss + 0xdc2\n"
    "\t.globl\tk_gt_tune_group_aspiration\nk_gt_tune_group_aspiration = s_gtos_hi_bss + 0xdd2\n"
    "\t.globl\tg_gtos_eu_ctrl_brakes_label\ng_gtos_eu_ctrl_brakes_label = s_gtos_hi_bss + 0xe49\n"
    "\t.globl\tk_gt_tune_lbl_tires\nk_gt_tune_lbl_tires = s_gtos_hi_bss + 0xe90\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\nk_gt_tune_lbl_brake_type = s_gtos_hi_bss + 0xea9\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\nk_gt_tune_lbl_brake_controller = s_gtos_hi_bss + 0xeb9\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\nk_gt_tune_lbl_suspension_type = s_gtos_hi_bss + 0xecc\n"
    "\t.globl\tk_gt_tune_lbl_computer\nk_gt_tune_lbl_computer = s_gtos_hi_bss + 0xede\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\nk_gt_tune_lbl_turbine_type = s_gtos_hi_bss + 0xee9\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\nk_gt_tune_lbl_na_tuning = s_gtos_hi_bss + 0xef8\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\nk_gt_tune_lbl_gear_type = s_gtos_hi_bss + 0xf20\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\nk_gt_tune_lbl_flywheel = s_gtos_hi_bss + 0xf2f\n"
    "\t.globl\tk_gt_tune_lbl_clutch\nk_gt_tune_lbl_clutch = s_gtos_hi_bss + 0xf3e\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\nk_gt_tune_lbl_drive_shaft = s_gtos_hi_bss + 0xf48\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\nk_gt_tune_lbl_muffler_air_filter = s_gtos_hi_bss + 0xf58\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\nk_gt_tune_lbl_intercooler = s_gtos_hi_bss + 0xf6c\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\nk_gt_tune_lbl_front_stabilizer = s_gtos_hi_bss + 0xfad\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\nk_gt_tune_lbl_rear_stabilizer = s_gtos_hi_bss + 0xfc1\n"
    "\t.globl\tk_gt_tune_lbl_normal\nk_gt_tune_lbl_normal = s_gtos_hi_bss + 0xfd5\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\nk_gt_tune_lbl_semi_r_hh = s_gtos_hi_bss + 0xfe9\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\nk_gt_tune_lbl_semi_r_sh = s_gtos_hi_bss + 0xffa\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\nk_gt_tune_lbl_semi_r_hs = s_gtos_hi_bss + 0x100b\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\nk_gt_tune_lbl_semi_r_ss = s_gtos_hi_bss + 0x101c\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\nk_gt_tune_lbl_racing_hh = s_gtos_hi_bss + 0x102d\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\nk_gt_tune_lbl_racing_sh = s_gtos_hi_bss + 0x103d\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\nk_gt_tune_lbl_racing_hs = s_gtos_hi_bss + 0x104d\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\nk_gt_tune_lbl_racing_ss = s_gtos_hi_bss + 0x105d\n"
    "\t.globl\tk_gt_tune_lbl_racing\nk_gt_tune_lbl_racing = s_gtos_hi_bss + 0x106d\n"
    "\t.globl\tk_gt_tune_lbl_sports\nk_gt_tune_lbl_sports = s_gtos_hi_bss + 0x107a\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\nk_gt_tune_lbl_semi_racing = s_gtos_hi_bss + 0x1084\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\nk_gt_tune_lbl_racing_support = s_gtos_hi_bss + 0x1091\n"
    "\t.globl\tk_gt_tune_lbl_soft\nk_gt_tune_lbl_soft = s_gtos_hi_bss + 0x10a0\n"
    "\t.globl\tk_gt_tune_lbl_medium\nk_gt_tune_lbl_medium = s_gtos_hi_bss + 0x10a8\n"
    "\t.globl\tk_gt_tune_lbl_hard\nk_gt_tune_lbl_hard = s_gtos_hi_bss + 0x10af\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\nk_gt_tune_lbl_tuned_rom = s_gtos_hi_bss + 0x10b4\n"
    "\t.globl\tk_gt_tune_lbl_spec1\nk_gt_tune_lbl_spec1 = s_gtos_hi_bss + 0x10c6\n"
    "\t.globl\tk_gt_tune_lbl_spec2\nk_gt_tune_lbl_spec2 = s_gtos_hi_bss + 0x10d0\n"
    "\t.globl\tk_gt_tune_lbl_spec3\nk_gt_tune_lbl_spec3 = s_gtos_hi_bss + 0x10da\n"
    "\t.globl\tk_gt_tune_lbl_spec4\nk_gt_tune_lbl_spec4 = s_gtos_hi_bss + 0x10e4\n"
    "\t.globl\tk_gt_tune_lbl_stage1\nk_gt_tune_lbl_stage1 = s_gtos_hi_bss + 0x10ee\n"
    "\t.globl\tk_gt_tune_lbl_stage2\nk_gt_tune_lbl_stage2 = s_gtos_hi_bss + 0x10f6\n"
    "\t.globl\tk_gt_tune_lbl_stage3\nk_gt_tune_lbl_stage3 = s_gtos_hi_bss + 0x10fe\n"
    "\t.globl\tk_gt_tune_lbl_close\nk_gt_tune_lbl_close = s_gtos_hi_bss + 0x1106\n"
    "\t.globl\tk_gt_tune_lbl_super_close\nk_gt_tune_lbl_super_close = s_gtos_hi_bss + 0x1112\n"
    "\t.globl\tk_gt_tune_lbl_single\nk_gt_tune_lbl_single = s_gtos_hi_bss + 0x1124\n"
    "\t.globl\tk_gt_tune_lbl_twin\nk_gt_tune_lbl_twin = s_gtos_hi_bss + 0x112c\n"
    "\t.globl\tk_gt_tune_lbl_triple\nk_gt_tune_lbl_triple = s_gtos_hi_bss + 0x1134\n"
    "\t.globl\tk_gt_tune_lbl_carbon\nk_gt_tune_lbl_carbon = s_gtos_hi_bss + 0x113d\n"
    "\t.globl\tk_gtmain_mc_save_game_label\nk_gtmain_mc_save_game_label = s_gtos_hi_bss + 0x1149\n"
    "\t.globl\tk_gtmain_mc_load_game_label\nk_gtmain_mc_load_game_label = s_gtos_hi_bss + 0x115c\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\nk_gtmain_eu_mc_new_file_label = s_gtos_hi_bss + 0x116d\n"
    "\t.globl\tg_gtos_eu_replay_new_file_label\ng_gtos_eu_replay_new_file_label = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\nk_gtmain_eu_mc_exit_label = s_gtos_hi_bss + 0x1181\n"
    "\t.globl\tg_gtos_eu_replay_exit_entry_label\ng_gtos_eu_replay_exit_entry_label = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tg_gtos_eu_replay_ok_entry_label\ng_gtos_eu_replay_ok_entry_label = s_gtos_hi_bss + 0x118d\n"
    "\t.globl\tg_gtos_eu_replay_time_trial_label\ng_gtos_eu_replay_time_trial_label = s_gtos_hi_bss + 0x1195\n"
    "\t.globl\tg_gtos_eu_replay_accel_400m_label\ng_gtos_eu_replay_accel_400m_label = s_gtos_hi_bss + 0x11a9\n"
    "\t.globl\tg_gtos_eu_replay_accel_1000m_label\ng_gtos_eu_replay_accel_1000m_label = s_gtos_hi_bss + 0x11af\n"
    "\t.globl\tg_gtos_eu_replay_max_speed_label\ng_gtos_eu_replay_max_speed_label = s_gtos_hi_bss + 0x11b6\n"
    "\t.globl\tg_gtos_eu_replay_test_course_label\ng_gtos_eu_replay_test_course_label = s_gtos_hi_bss + 0x11da\n"
    "\t.globl\tg_gtos_eu_replay_license_label\ng_gtos_eu_replay_license_label = s_gtos_hi_bss + 0x11ed\n"
    "\t.globl\tg_gtos_eu_replay_license_b_fmt\ng_gtos_eu_replay_license_b_fmt = s_gtos_hi_bss + 0x11f6\n"
    "\t.globl\tg_gtos_eu_replay_license_a_fmt\ng_gtos_eu_replay_license_a_fmt = s_gtos_hi_bss + 0x1204\n"
    "\t.globl\tg_gtos_eu_replay_license_ia_fmt\ng_gtos_eu_replay_license_ia_fmt = s_gtos_hi_bss + 0x1212\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\nk_gtmain_mc_other_car_file_txt = s_gtos_hi_bss + 0x1221\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\nk_gtmain_mc_missing_parts_txt = s_gtos_hi_bss + 0x1246\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\nk_gtmain_mc_can_load_txt = s_gtos_hi_bss + 0x1262\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\nk_gtmain_eu_mc_overwrite_txt = s_gtos_hi_bss + 0x1276\n"
    "\t.globl\tg_rpl_mc_str_0\ng_rpl_mc_str_0 = k_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\nk_gtmain_eu_mc_cancel_txt = s_gtos_hi_bss + 0x1285\n"
    "\t.globl\tg_rpl_mc_str_7\ng_rpl_mc_str_7 = k_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\nk_gtmain_eu_mc_new_file_txt = s_gtos_hi_bss + 0x128d\n"
    "\t.globl\tg_rpl_mc_str_6\ng_rpl_mc_str_6 = k_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_rpl_mc_str_8\ng_rpl_mc_str_8 = s_gtos_hi_bss + 0x12a1\n"
    "\t.globl\tg_rpl_mc_str_1\ng_rpl_mc_str_1 = s_gtos_hi_bss + 0x12ab\n"
    "\t.globl\tg_rpl_mc_str_2\ng_rpl_mc_str_2 = s_gtos_hi_bss + 0x12b5\n"
    "\t.globl\tg_rpl_mc_str_4\ng_rpl_mc_str_4 = s_gtos_hi_bss + 0x12c4\n"
    "\t.globl\tg_rpl_mc_str_3\ng_rpl_mc_str_3 = s_gtos_hi_bss + 0x12e6\n"
    "\t.globl\tg_rpl_mc_str_5\ng_rpl_mc_str_5 = s_gtos_hi_bss + 0x12f8\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\ng_gtmain_eu_mc_replay_blocks_hdr = s_gtos_hi_bss + 0x131f\n"
    "\t.globl\tk_gtos_replay_delete_prompt\nk_gtos_replay_delete_prompt = s_gtos_hi_bss + 0x135c\n"
    "\t.globl\tk_gtos_replay_delete_prompt_negcon\nk_gtos_replay_delete_prompt_negcon = s_gtos_hi_bss + 0x137b\n"
    "\t.globl\tk_gtos_jp_mc_need_sector_fmt\nk_gtos_jp_mc_need_sector_fmt = s_gtos_hi_bss + 0x1397\n"
    "\t.globl\tk_gtos_jp_mc_files_free_sector_fmt\nk_gtos_jp_mc_files_free_sector_fmt = s_gtos_hi_bss + 0x13b1\n"
    "\t.globl\tg_gtos_eu_mc_sector_unit_str\ng_gtos_eu_mc_sector_unit_str = s_gtos_hi_bss + 0x13d8\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\nk_gtmain_mc_slot_number_fmt = s_gtos_hi_bss + 0x13e0\n"
    "\t.globl\tg_eu_cup_bss_10\ng_eu_cup_bss_10 = s_gtos_hi_bss + 0x13e7\n"
    "\t.globl\tg_eu_cup_bss_0\ng_eu_cup_bss_0 = s_gtos_hi_bss + 0x13f9\n"
    "\t.globl\tg_eu_cup_bss_1\ng_eu_cup_bss_1 = s_gtos_hi_bss + 0x1405\n"
    "\t.globl\tg_eu_cup_bss_2\ng_eu_cup_bss_2 = s_gtos_hi_bss + 0x1412\n"
    "\t.globl\tg_eu_cup_bss_3\ng_eu_cup_bss_3 = s_gtos_hi_bss + 0x141a\n"
    "\t.globl\tg_eu_cup_bss_4\ng_eu_cup_bss_4 = s_gtos_hi_bss + 0x1424\n"
    "\t.globl\tg_eu_cup_bss_5\ng_eu_cup_bss_5 = s_gtos_hi_bss + 0x1434\n"
    "\t.globl\tg_eu_cup_bss_6\ng_eu_cup_bss_6 = s_gtos_hi_bss + 0x1449\n"
    "\t.globl\tg_eu_cup_bss_7\ng_eu_cup_bss_7 = s_gtos_hi_bss + 0x1457\n"
    "\t.globl\tg_eu_cup_bss_8\ng_eu_cup_bss_8 = s_gtos_hi_bss + 0x145f\n"
    "\t.globl\tg_eu_cup_bss_9\ng_eu_cup_bss_9 = s_gtos_hi_bss + 0x1467\n"
    "\t.globl\tg_eu_cup_bss_11\ng_eu_cup_bss_11 = s_gtos_hi_bss + 0x1471\n"
    "\t.globl\tg_eu_cup_bss_12\ng_eu_cup_bss_12 = s_gtos_hi_bss + 0x147b\n"
    "\t.globl\tg_eu_cup_bss_13\ng_eu_cup_bss_13 = s_gtos_hi_bss + 0x148f\n"
    "\t.globl\tg_eu_cup_bss_14\ng_eu_cup_bss_14 = s_gtos_hi_bss + 0x14a2\n"
    "\t.globl\tg_eu_cup_bss_15\ng_eu_cup_bss_15 = s_gtos_hi_bss + 0x14b0\n"
    "\t.globl\tg_eu_cup_bss_16\ng_eu_cup_bss_16 = s_gtos_hi_bss + 0x14c0\n"
    "\t.globl\tg_eu_cup_bss_17\ng_eu_cup_bss_17 = s_gtos_hi_bss + 0x14ce\n"
    "\t.globl\t_que\n_que = s_gtos_hi_bss + 0x14f0\n"
    "\t.globl\tk_gtos_jp_replay_watch_help\nk_gtos_jp_replay_watch_help = s_gtos_hi_bss + 0x1662\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtos_hi_bss + 0x1670\n"
    "\t.globl\tk_gtos_jp_replay_rename_help\nk_gtos_jp_replay_rename_help = s_gtos_hi_bss + 0x1676\n"
    "\t.globl\tg_gtos_arcade_car_color_cnt\ng_gtos_arcade_car_color_cnt = s_gtos_hi_bss + 0x1690\n"
    "\t.globl\tk_gtos_jp_replay_delete_help\nk_gtos_jp_replay_delete_help = s_gtos_hi_bss + 0x1694\n"
    "\t.globl\tk_gtos_jp_replay_exit_help\nk_gtos_jp_replay_exit_help = s_gtos_hi_bss + 0x16b2\n"
    "\t.globl\tg_gtos_eu_active_input_state_ptr\ng_gtos_eu_active_input_state_ptr = s_gtos_hi_bss + 0x16b8\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = g_gtos_eu_active_input_state_ptr\n"
    "\t.globl\tk_gtos_jp_replay_demo_help\nk_gtos_jp_replay_demo_help = s_gtos_hi_bss + 0x16b9\n"
    "\t.globl\tg_gtos_lang_select_menu_ctx_buf\ng_gtos_lang_select_menu_ctx_buf = s_gtos_hi_bss + 0x16c0\n"
    "\t.globl\tg_gtos_menu_ctx_storage\ng_gtos_menu_ctx_storage = g_gtos_lang_select_menu_ctx_buf\n"
    "\t.globl\tg_gtos_menu_stack_depth\ng_gtos_menu_stack_depth = s_gtos_hi_bss + 0x17c0\n"
    "\t.globl\tg_gtos_menu_viewport_w\ng_gtos_menu_viewport_w = s_gtos_hi_bss + 0x17ca\n"
    "\t.globl\tg_gtos_menu_viewport_h\ng_gtos_menu_viewport_h = s_gtos_hi_bss + 0x17cc\n"
    "\t.globl\tg_gtos_menu_grid_cols\ng_gtos_menu_grid_cols = s_gtos_hi_bss + 0x17ce\n"
    "\t.globl\tg_gtos_menu_grid_rows\ng_gtos_menu_grid_rows = s_gtos_hi_bss + 0x17d0\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\ng_gtos_menu_bg_scroll_flag = s_gtos_hi_bss + 0x17d2\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\ng_gtos_carcade_p2_stage_buf = s_gtos_hi_bss + 0x1810\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\ng_gtos_carcade_p1_stage_buf = s_gtos_hi_bss + 0x1814\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\ng_gtos_arcade_bonus_course_sprs = s_gtos_hi_bss + 0x1820\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\ng_gtos_arcade_mode_banner_sprs = s_gtos_hi_bss + 0x1850\n"
    "\t.globl\tg_gtos_arcade_course_sprs\ng_gtos_arcade_course_sprs = s_gtos_hi_bss + 0x1880\n"
    "\t.globl\tg_gtos_menu_cmd\ng_gtos_menu_cmd = s_gtos_hi_bss + 0x1900\n"
    "\t.globl\tg_gtos_main_menu_dest_id\ng_gtos_main_menu_dest_id = s_gtos_hi_bss + 0x1901\n"
    "\t.globl\tg_gtos_menu_cmd_mode\ng_gtos_menu_cmd_mode = g_gtos_main_menu_dest_id\n"
    "\t.globl\tg_gtos_menu_cmd_selection\ng_gtos_menu_cmd_selection = s_gtos_hi_bss + 0x1902\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\ng_gtos_menu_cmd_maker_p1 = s_gtos_hi_bss + 0x1903\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\ng_gtos_menu_cmd_pad_p1_a = s_gtos_hi_bss + 0x1904\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\ng_gtos_menu_cmd_model_p1 = s_gtos_hi_bss + 0x1905\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\ng_gtos_menu_cmd_model_p2 = s_gtos_hi_bss + 0x1906\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\ng_gtos_menu_cmd_color_p1 = s_gtos_hi_bss + 0x1907\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\ng_gtos_menu_cmd_pad_p1_b = s_gtos_hi_bss + 0x1908\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\ng_gtos_menu_cmd_setting_p1 = s_gtos_hi_bss + 0x1909\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\ng_gtos_menu_cmd_setting_p2 = s_gtos_hi_bss + 0x190a\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\ng_gtos_menu_cmd_gear_p1 = s_gtos_hi_bss + 0x190b\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\ng_gtos_menu_cmd_gear_p2 = s_gtos_hi_bss + 0x190c\n"
    "\t.globl\tg_gtos_menu_cmd_course\ng_gtos_menu_cmd_course = s_gtos_hi_bss + 0x190d\n"
    "\t.globl\tg_gtos_arcade_file_archive\ng_gtos_arcade_file_archive = s_gtos_hi_bss + 0x1910\n"
    "\t.globl\tg_gtos_carcade_slots\ng_gtos_carcade_slots = s_gtos_hi_bss + 0x1920\n"
    "\t.globl\tg_gtos_localized_course_str_buf\ng_gtos_localized_course_str_buf = s_gtos_hi_bss + 0x19c0\n"
    "\t.globl\tg_demo_title_str\ng_demo_title_str = s_gtos_hi_bss + 0x1a23\n"
    "\t.globl\tg_opt_title_str\ng_opt_title_str = s_gtos_hi_bss + 0x1b83\n"
    "\t.globl\tk_gtos_jp_car_class_label\nk_gtos_jp_car_class_label = s_gtos_hi_bss + 0x1bd4\n"
    "\t.globl\tg_gtos_eu_car_stat_labels\ng_gtos_eu_car_stat_labels = s_gtos_hi_bss + 0x1bdb\n"
    "\t.globl\tg_gtos_eu_ctrl_accel_label\ng_gtos_eu_ctrl_accel_label = s_gtos_hi_bss + 0x1be9\n"
    "\t.globl\tg_gtos_eu_change_color_label\ng_gtos_eu_change_color_label = s_gtos_hi_bss + 0x1c4b\n"
    "\t.globl\tk_gtos_jp_calib_steer_center_help\nk_gtos_jp_calib_steer_center_help = s_gtos_hi_bss + 0x1cb7\n"
    "\t.globl\tk_gtos_jp_calib_steer_margin_help\nk_gtos_jp_calib_steer_margin_help = s_gtos_hi_bss + 0x1cdb\n"
    "\t.globl\tk_gtos_jp_calib_steer_lock_help\nk_gtos_jp_calib_steer_lock_help = s_gtos_hi_bss + 0x1d08\n"
    "\t.globl\tk_gtos_jp_calib_accel_margin_help\nk_gtos_jp_calib_accel_margin_help = s_gtos_hi_bss + 0x1d37\n"
    "\t.globl\tk_gtos_jp_record_total_label\nk_gtos_jp_record_total_label = s_gtos_hi_bss + 0x1d3a\n"
    "\t.globl\tg_gtos_us_versus_player_labels\ng_gtos_us_versus_player_labels = s_gtos_hi_bss + 0x1d56\n"
    "\t.globl\tk_gtos_jp_calib_accel_lock_help\nk_gtos_jp_calib_accel_lock_help = s_gtos_hi_bss + 0x1d64\n"
    "\t.globl\tg_gtos_eu_no_records_label\ng_gtos_eu_no_records_label = s_gtos_hi_bss + 0x1d76\n"
    "\t.globl\tk_gtos_jp_calib_brake_margin_help\nk_gtos_jp_calib_brake_margin_help = s_gtos_hi_bss + 0x1d94\n"
    "\t.globl\tk_gtos_jp_calib_brake_lock_help\nk_gtos_jp_calib_brake_lock_help = s_gtos_hi_bss + 0x1dbb\n"
    "\t.globl\tk_gtos_jp_calib_exit_help\nk_gtos_jp_calib_exit_help = s_gtos_hi_bss + 0x1ded\n"
    "\t.globl\tk_gtos_jp_opt_sound_label\nk_gtos_jp_opt_sound_label = s_gtos_hi_bss + 0x1e36\n"
    "\t.globl\tg_gtos_view_status_heading_str\ng_gtos_view_status_heading_str = s_gtos_hi_bss + 0x1e89\n"
    "\t.globl\tg_gtos_eu_dpad_assign_hint\ng_gtos_eu_dpad_assign_hint = s_gtos_hi_bss + 0x1f6f\n"
    "\t.globl\tk_gtos_jp_opt_default_label\nk_gtos_jp_opt_default_label = s_gtos_hi_bss + 0x1fa1\n"
    "\t.globl\tk_gtos_jp_ctrl_digital_label\nk_gtos_jp_ctrl_digital_label = s_gtos_hi_bss + 0x1fba\n"
    "\t.globl\tg_gtos_eu_ctrl_gauge_sublabels\ng_gtos_eu_ctrl_gauge_sublabels = s_gtos_hi_bss + 0x1fe2\n"
    "\t.globl\tg_gtos_eu_ctrl_steering_label\ng_gtos_eu_ctrl_steering_label = s_gtos_hi_bss + 0x2002\n"
    "\t.globl\tg_gtos_eu_ctrl_push_r_hint\ng_gtos_eu_ctrl_push_r_hint = s_gtos_hi_bss + 0x209d\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_max_prompt\nk_gtos_jp_ctrl_steer_max_prompt = s_gtos_hi_bss + 0x20dd\n"
    "\t.globl\tk_gtos_jp_ctrl_steer_opp_max_prompt\nk_gtos_jp_ctrl_steer_opp_max_prompt = s_gtos_hi_bss + 0x2101\n"
    "\t.globl\tk_gtos_jp_bonus_locked_qmark_str\nk_gtos_jp_bonus_locked_qmark_str = s_gtos_hi_bss + 0x2267\n"
    "\t.globl\tk_gtos_jp_bonus_ending_movie_label\nk_gtos_jp_bonus_ending_movie_label = s_gtos_hi_bss + 0x2269\n"
    "\t.globl\tk_gtos_jp_bonus_gt_hifi_label\nk_gtos_jp_bonus_gt_hifi_label = s_gtos_hi_bss + 0x2282\n"
    "\t.globl\tg_gtos_preview_movie_ctx\ng_gtos_preview_movie_ctx = s_gtos_hi_bss + 0x2320\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\ng_gtos_preview_movie_ring_q = s_gtos_hi_bss + 0x2370\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = s_gtos_hi_bss + 0x2380\n"
    "\t.globl\tg_gtos_preview_movie_active\ng_gtos_preview_movie_active = g_gtos_eu_transition_active_flag\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\ng_gtos_eu_vsync_tick_flag = s_gtos_hi_bss + 0x2381\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\ng_gtos_preview_movie_dct_buf = s_gtos_hi_bss + 0x2384\n"
    "\t.globl\tg_gtos_preview_movie_delay\ng_gtos_preview_movie_delay = s_gtos_hi_bss + 0x2388\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\ng_gtos_preview_movie_rl_buf = s_gtos_hi_bss + 0x238c\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = s_gtos_hi_bss + 0x2390\n"
    "\t.globl\tg_gtos_preview_movie_frames\ng_gtos_preview_movie_frames = g_gtos_eu_movie_frame_counter\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = s_gtos_hi_bss + 0x2394\n"
    "\t.globl\tg_gtos_preview_movie_skip\ng_gtos_preview_movie_skip = g_gtos_eu_frame_wait_counter\n"
    "\t.globl\tg_gtos_car_sel_color_idx\ng_gtos_car_sel_color_idx = s_gtos_hi_bss + 0x23a0\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\ng_gtos_car_sel_rot_angle = s_gtos_hi_bss + 0x23a4\n"
    "\t.globl\tg_gtos_car_sel_color_count\ng_gtos_car_sel_color_count = s_gtos_hi_bss + 0x23a8\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\ng_gtos_car_sel_p2_stats = s_gtos_hi_bss + 0x23b0\n"
    "\t.globl\tg_gtos_car_sel_img_slot\ng_gtos_car_sel_img_slot = s_gtos_hi_bss + 0x23c0\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\ng_gtos_car_sel_p2_img_slot = s_gtos_hi_bss + 0x23c1\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\ng_gtos_car_sel_p1_stats = s_gtos_hi_bss + 0x23d0\n"
    "\t.globl\tg_gtos_eu_versus_p1_ready_flag\ng_gtos_eu_versus_p1_ready_flag = s_gtos_hi_bss + 0x23e0\n"
    "\t.globl\tg_gtos_car_sel_step_p1\ng_gtos_car_sel_step_p1 = g_gtos_eu_versus_p1_ready_flag\n"
    "\t.globl\tg_gtos_eu_versus_p2_ready_flag\ng_gtos_eu_versus_p2_ready_flag = s_gtos_hi_bss + 0x23e1\n"
    "\t.globl\tg_gtos_car_sel_step_p2\ng_gtos_car_sel_step_p2 = g_gtos_eu_versus_p2_ready_flag\n"
    "\t.globl\tg_gtos_active_options_ptr\ng_gtos_active_options_ptr = s_gtos_hi_bss + 0x23e4\n"
    "\t.globl\tg_gtos_options_ptr\ng_gtos_options_ptr = g_gtos_active_options_ptr\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = s_gtos_hi_bss + 0x23e8\n"
    "\t.globl\tg_gtos_launch_replay_flag\ng_gtos_launch_replay_flag = g_gtos_eu_replay_launch_flag\n"
    "\t.globl\tg_gtos_eu_replay_work_buf_ptr\ng_gtos_eu_replay_work_buf_ptr = s_gtos_hi_bss + 0x23f0\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = g_gtos_eu_replay_work_buf_ptr\n"
    "\t.globl\tg_gtos_eu_replay_header_ptr\ng_gtos_eu_replay_header_ptr = s_gtos_hi_bss + 0x23f4\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = g_gtos_eu_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_title_buf\ng_gtos_replay_title_buf = s_gtos_hi_bss + 0x2400\n"
    "\t.globl\tk_gt_tune_title_stabilizer\nk_gt_tune_title_stabilizer = s_gtos_hi_bss + 0x2525\n"
    "\t.globl\tk_gt_tune_title_brake_balance\nk_gt_tune_title_brake_balance = s_gtos_hi_bss + 0x2541\n"
    "\t.globl\tk_gt_tune_title_tires\nk_gt_tune_title_tires = s_gtos_hi_bss + 0x25b3\n"
    "\t.globl\tk_gt_tune_title_brake_type\nk_gt_tune_title_brake_type = s_gtos_hi_bss + 0x25cb\n"
    "\t.globl\tk_gt_tune_title_suspension_type\nk_gt_tune_title_suspension_type = s_gtos_hi_bss + 0x25e6\n"
    "\t.globl\tk_gt_tune_title_computer\nk_gt_tune_title_computer = s_gtos_hi_bss + 0x2603\n"
    "\t.globl\tk_gt_tune_title_turbine_type\nk_gt_tune_title_turbine_type = s_gtos_hi_bss + 0x2617\n"
    "\t.globl\tk_gt_tune_title_na_tuning\nk_gt_tune_title_na_tuning = s_gtos_hi_bss + 0x262d\n"
    "\t.globl\tk_gt_tune_title_gear_type\nk_gt_tune_title_gear_type = s_gtos_hi_bss + 0x264b\n"
    "\t.globl\tk_gt_tune_title_flywheel\nk_gt_tune_title_flywheel = s_gtos_hi_bss + 0x2669\n"
    "\t.globl\tk_gt_tune_title_clutch\nk_gt_tune_title_clutch = s_gtos_hi_bss + 0x2688\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\nk_gt_tune_title_drive_shaft = s_gtos_hi_bss + 0x26a1\n"
    "\t.globl\tk_gt_tune_title_muffler\nk_gt_tune_title_muffler = s_gtos_hi_bss + 0x26c0\n"
    "\t.globl\tk_gt_tune_title_intercooler\nk_gt_tune_title_intercooler = s_gtos_hi_bss + 0x26e1\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\nk_gtmain_mc_delete_setting_title = s_gtos_hi_bss + 0x2701\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\nk_gtmain_mc_save_setting_title = s_gtos_hi_bss + 0x2718\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\nk_gtmain_mc_load_setting_title = s_gtos_hi_bss + 0x2730\n"
    "\t.globl\tk_gt_tune_desc_default_parts\nk_gt_tune_desc_default_parts = s_gtos_hi_bss + 0x275d\n"
    "\t.globl\tk_gt_tune_cur_tires\nk_gt_tune_cur_tires = s_gtos_hi_bss + 0x29b5\n"
    "\t.globl\tk_gt_tune_cur_brake_type\nk_gt_tune_cur_brake_type = s_gtos_hi_bss + 0x29c9\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\nk_gt_tune_cur_brake_controller = s_gtos_hi_bss + 0x29dc\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\nk_gt_tune_cur_suspension_type = s_gtos_hi_bss + 0x29ef\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\nk_gt_tune_cur_stabilizers = s_gtos_hi_bss + 0x2a08\n"
    "\t.globl\tk_gt_tune_cur_computer\nk_gt_tune_cur_computer = s_gtos_hi_bss + 0x2a24\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\nk_gt_tune_cur_turbine_type = s_gtos_hi_bss + 0x2a39\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\nk_gt_tune_cur_na_tuning = s_gtos_hi_bss + 0x2a50\n"
    "\t.globl\tk_gt_tune_cur_gear_type\nk_gt_tune_cur_gear_type = s_gtos_hi_bss + 0x2a71\n"
    "\t.globl\tk_gt_tune_cur_flywheel\nk_gt_tune_cur_flywheel = s_gtos_hi_bss + 0x2a89\n"
    "\t.globl\tk_gt_tune_cur_clutch\nk_gt_tune_cur_clutch = s_gtos_hi_bss + 0x2aa3\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\nk_gt_tune_cur_drive_shaft = s_gtos_hi_bss + 0x2ab7\n"
    "\t.globl\tk_gt_tune_cur_muffler\nk_gt_tune_cur_muffler = s_gtos_hi_bss + 0x2ad2\n"
    "\t.globl\tk_gt_tune_cur_intercooler\nk_gt_tune_cur_intercooler = s_gtos_hi_bss + 0x2af6\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\nk_gt_tune_desc_semi_racing_tires = s_gtos_hi_bss + 0x2c6d\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\nk_gt_tune_desc_racing_tires = s_gtos_hi_bss + 0x2c90\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\nk_gt_tune_desc_carbon_brake_pads = s_gtos_hi_bss + 0x2ca7\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\nk_gt_tune_desc_brake_balance = s_gtos_hi_bss + 0x2cca\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\nk_gt_tune_desc_susp_street_spec = s_gtos_hi_bss + 0x2cf8\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\nk_gt_tune_desc_susp_circuit_spec = s_gtos_hi_bss + 0x2d0d\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\nk_gt_tune_desc_susp_full_custom = s_gtos_hi_bss + 0x2d24\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\nk_gt_tune_desc_stabilizer_roll = s_gtos_hi_bss + 0x2d48\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\nk_gt_tune_desc_sports_computer = s_gtos_hi_bss + 0x2d65\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\nk_gt_tune_desc_lightly_modified = s_gtos_hi_bss + 0x2d82\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\nk_gt_tune_desc_turbo_racing = s_gtos_hi_bss + 0x2d98\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\nk_gt_tune_desc_turbo_0_400 = s_gtos_hi_bss + 0x2dc1\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\nk_gt_tune_desc_turbo_max_speed = s_gtos_hi_bss + 0x2de5\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\nk_gt_tune_desc_na_light_racing = s_gtos_hi_bss + 0x2e3f\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\nk_gt_tune_desc_na_heavy_racing = s_gtos_hi_bss + 0x2e63\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\nk_gt_tune_desc_gear_close_ratio = s_gtos_hi_bss + 0x2e8b\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\nk_gt_tune_desc_gear_super_close = s_gtos_hi_bss + 0x2ead\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\nk_gt_tune_desc_gear_full_custom = s_gtos_hi_bss + 0x2ed5\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\nk_gt_tune_desc_flywheel_response = s_gtos_hi_bss + 0x2ef5\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\nk_gt_tune_desc_clutch_power = s_gtos_hi_bss + 0x2f16\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\nk_gt_tune_desc_clutch_twin_blade = s_gtos_hi_bss + 0x2f2a\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\nk_gt_tune_desc_clutch_triple_blade = s_gtos_hi_bss + 0x2f4c\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\nk_gt_tune_desc_carbon_prop_shaft = s_gtos_hi_bss + 0x2f70\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\nk_gt_tune_desc_muffler_sports = s_gtos_hi_bss + 0x2f91\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\nk_gt_tune_desc_muffler_competition = s_gtos_hi_bss + 0x2fab\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\nk_gt_tune_desc_muffler_racing = s_gtos_hi_bss + 0x2fc8\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\nk_gt_tune_desc_intercooler_high_cap = s_gtos_hi_bss + 0x2fec\n"
    "\t.globl\tg_gtmain_eu_current_car_ptr\ng_gtmain_eu_current_car_ptr = s_gtos_hi_bss + 0x3014\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_eu_owned_parts_ptr\ng_gtmain_eu_owned_parts_ptr = s_gtos_hi_bss + 0x3018\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\ng_gtmain_jp_owned_parts_ptr = g_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_eu_default_parts_buf\ng_gtmain_eu_default_parts_buf = s_gtos_hi_bss + 0x301c\n"
    "\t.globl\tg_gtos_default_part_mask_0\ng_gtos_default_part_mask_0 = g_gtmain_eu_default_parts_buf\n"
    "\t.globl\tg_gtos_default_part_mask_1\ng_gtos_default_part_mask_1 = s_gtos_hi_bss + 0x301d\n"
    "\t.globl\tg_gtos_default_part_mask_2\ng_gtos_default_part_mask_2 = s_gtos_hi_bss + 0x301e\n"
    "\t.globl\tg_gtos_default_part_mask_3\ng_gtos_default_part_mask_3 = s_gtos_hi_bss + 0x301f\n"
    "\t.globl\tg_gtmain_arcade_class_b_cars\ng_gtmain_arcade_class_b_cars = s_gtos_hi_bss + 0x3020\n"
    "\t.globl\tg_gtos_cd_last_cmd_opcode\ng_gtos_cd_last_cmd_opcode = s_gtos_hi_bss + 0x3024\n"
    "\t.globl\tg_gtos_eu_cd_last_status\ng_gtos_eu_cd_last_status = s_gtos_hi_bss + 0x3028\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\ng_gtos_frame_vsync_cb = s_gtos_hi_bss + 0x3030\n"
    "\t.globl\tg_gtos_frame_vsync_count\ng_gtos_frame_vsync_count = s_gtos_hi_bss + 0x3034\n"
    "\t.globl\tg_gtos_frame_loop_desc\ng_gtos_frame_loop_desc = s_gtos_hi_bss + 0x3038\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\ng_gtos_frame_total_vsyncs = s_gtos_hi_bss + 0x303c\n"
    "\t.globl\tg_gtos_mdec_work_ptr\ng_gtos_mdec_work_ptr = s_gtos_hi_bss + 0x3040\n"
    "\t.globl\tg_gtos_cd_toc_info\ng_gtos_cd_toc_info = s_gtos_hi_bss + 0x3050\n"
    "\t.globl\tg_gtos_font_state\ng_gtos_font_state = s_gtos_hi_bss + 0x3120\n"
    "\t.globl\tg_gtos_font_base_clut\ng_gtos_font_base_clut = s_gtos_hi_bss + 0x3128\n"
    "\t.globl\tg_gtos_font_color_code\ng_gtos_font_color_code = s_gtos_hi_bss + 0x312c\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\ng_gtos_font_color_rgb_hi = s_gtos_hi_bss + 0x312e\n"
    "\t.globl\tg_gtos_font_prim_code\ng_gtos_font_prim_code = s_gtos_hi_bss + 0x312f\n"
    "\t.globl\tg_gtos_font_origin_x\ng_gtos_font_origin_x = s_gtos_hi_bss + 0x3130\n"
    "\t.globl\tg_gtos_font_origin_y\ng_gtos_font_origin_y = s_gtos_hi_bss + 0x3132\n"
    "\t.globl\tg_gtos_font_ot_tail\ng_gtos_font_ot_tail = s_gtos_hi_bss + 0x3134\n"
    "\t.globl\tg_gtos_font_active_clut\ng_gtos_font_active_clut = s_gtos_hi_bss + 0x3138\n"
    "\t.globl\tg_gtos_font_cursor_x\ng_gtos_font_cursor_x = s_gtos_hi_bss + 0x313c\n"
    "\t.globl\tg_gtos_eu_font_glyph_spacing\ng_gtos_eu_font_glyph_spacing = s_gtos_hi_bss + 0x313e\n"
    "\t.globl\tg_gtos_font_pitch\ng_gtos_font_pitch = g_gtos_eu_font_glyph_spacing\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\ng_gtos_cd_read_rem_bytes = s_gtos_hi_bss + 0x3140\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\ng_gtos_cd_read_cur_lba = s_gtos_hi_bss + 0x3144\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\ng_gtos_cd_read_dst_ptr = s_gtos_hi_bss + 0x3148\n"
    "\t.globl\tg_gtos_gpu_pkt_pool_size\ng_gtos_gpu_pkt_pool_size = s_gtos_hi_bss + 0x3150\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtos_hi_bss + 0x3154\n"
    "\t.globl\tg_gtos_gpu_pkt_end\ng_gtos_gpu_pkt_end = s_gtos_hi_bss + 0x3158\n"
    "\t.globl\tg_gtos_gpu_pkt_bases\ng_gtos_gpu_pkt_bases = s_gtos_hi_bss + 0x3160\n"
    "\t.globl\tg_gtos_gpu_pkt_buf_idx\ng_gtos_gpu_pkt_buf_idx = s_gtos_hi_bss + 0x3168\n"
    "\t.globl\tg_gtos_disp_state\ng_gtos_disp_state = s_gtos_hi_bss + 0x3170\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtos_hi_bss + 0x326c\n"
    "\t.globl\tg_gtos_draw_buf_pad_0\ng_gtos_draw_buf_pad_0 = s_gtos_hi_bss + 0x3270\n"
    "\t.globl\tg_gtos_draw_buf_pad_1\ng_gtos_draw_buf_pad_1 = s_gtos_hi_bss + 0x3274\n"
    "\t.globl\tg_gtos_ot_pool_state\ng_gtos_ot_pool_state = s_gtos_hi_bss + 0x3280\n"
    "\t.globl\tk_gtmain_footer_choice_right_rect\nk_gtmain_footer_choice_right_rect = s_gtos_hi_bss + 0x3294\n"
    "\t.globl\tg_gtos_xa_interleave_mask\ng_gtos_xa_interleave_mask = s_gtos_hi_bss + 0x3298\n"
    "\t.globl\tk_gtmain_footer_backdrop_rect\nk_gtmain_footer_backdrop_rect = s_gtos_hi_bss + 0x329c\n"
    "\t.globl\tg_gtos_xa_track_end_lba\ng_gtos_xa_track_end_lba = s_gtos_hi_bss + 0x32a0\n"
    "\t.globl\tk_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = s_gtos_hi_bss + 0x32a4\n"
    "\t.globl\tg_gtos_iso_sector_buf\ng_gtos_iso_sector_buf = s_gtos_hi_bss + 0x32b0\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\ng_gtos_cd_cached_dir_path = s_gtos_hi_bss + 0x3ab0\n"
    "\t.globl\tg_gtos_mc_event_handles\ng_gtos_mc_event_handles = s_gtos_hi_bss + 0x3b30\n"
    "\t.globl\tg_gtos_session_vsync_ticks\ng_gtos_session_vsync_ticks = s_gtos_hi_bss + 0x3b54\n"
    "\t.globl\tg_gtos_global_vsync_ticks\ng_gtos_global_vsync_ticks = s_gtos_hi_bss + 0x3b58\n"
    "\t.globl\tg_gtos_eu_vsync_callback_ptr\ng_gtos_eu_vsync_callback_ptr = s_gtos_hi_bss + 0x3b5c\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\ng_gtos_mc_busy_vsync_cb = g_gtos_eu_vsync_callback_ptr\n"
    "\t.globl\tg_gtos_pad_mgr_state\ng_gtos_pad_mgr_state = s_gtos_hi_bss + 0x3b60\n"
    "\t.globl\tg_gtos_pad_dma_bufs\ng_gtos_pad_dma_bufs = s_gtos_hi_bss + 0x3bc0\n"
    "\t.globl\tg_gtos_pad_latched_bufs\ng_gtos_pad_latched_bufs = s_gtos_hi_bss + 0x3c40\n"
    "\t.globl\t_startTime\n_startTime = s_gtos_hi_bss + 0x3cc0\n"
    "\t.globl\t_waitTime\n_waitTime = s_gtos_hi_bss + 0x3cc4\n"
    "\t.globl\tg_gtos_eu_session_state_base\ng_gtos_eu_session_state_base = s_gtos_hi_bss + 0x3cd0\n"
    "\t.globl\tgtos_state\ngtos_state = g_gtos_eu_session_state_base\n"
    "\t.globl\tg_gtos_us_selected_language\ng_gtos_us_selected_language = s_gtos_hi_bss + 0x3d0d\n"
    "\t.globl\tg_gtos_eu_selected_language\ng_gtos_eu_selected_language = g_gtos_us_selected_language\n"
    "\t.globl\tg_gtos_eu_boot_resume_target\ng_gtos_eu_boot_resume_target = s_gtos_hi_bss + 0x3d0f\n"
    "\t.globl\tg_gtos_title_next_action\ng_gtos_title_next_action = g_gtos_eu_boot_resume_target\n"
    "\t.globl\tg_gtos_save_game_ram\ng_gtos_save_game_ram = s_gtos_hi_bss + 0x3d10\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtos_hi_bss + 0x9f0c\n"
    "\t.globl\tg_gtos_arcade_tt_records\ng_gtos_arcade_tt_records = s_gtos_hi_bss + 0xa04c\n"
    "\t.globl\tg_gtos_arcade_hifi_records\ng_gtos_arcade_hifi_records = s_gtos_hi_bss + 0xa5ec\n"
    "\t.globl\tg_gtos_arcade_clear_badges\ng_gtos_arcade_clear_badges = s_gtos_hi_bss + 0xa808\n"
    "\t.globl\tg_gtos_bgm_volume_level\ng_gtos_bgm_volume_level = s_gtos_hi_bss + 0xa837\n"
    "\t.globl\tg_gtos_sfx_volume_level\ng_gtos_sfx_volume_level = s_gtos_hi_bss + 0xa838\n"
    "\t.globl\tg_gtos_eu_ctrl_profiles_buf\ng_gtos_eu_ctrl_profiles_buf = s_gtos_hi_bss + 0xa852\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\ng_gtos_pad_cfg_profiles = g_gtos_eu_ctrl_profiles_buf\n"
    "\t.globl\tg_gtos_save_game_edc\ng_gtos_save_game_edc = s_gtos_hi_bss + 0xa8b4\n"
    "\t.globl\tg_gtos_eu_menu_entered_flag\ng_gtos_eu_menu_entered_flag = s_gtos_hi_bss + 0xa8c4\n"
    "\t.globl\tg_gtos_exec_launch_kind\ng_gtos_exec_launch_kind = g_gtos_eu_menu_entered_flag\n"
    "\t.globl\tg_gtos_exec_arcade_mode\ng_gtos_exec_arcade_mode = s_gtos_hi_bss + 0xa8c5\n"
    "\t.globl\tg_gtos_exec_course_id\ng_gtos_exec_course_id = s_gtos_hi_bss + 0xa8c8\n"
    "\t.globl\tg_gtos_exec_difficulty\ng_gtos_exec_difficulty = s_gtos_hi_bss + 0xa8c9\n"
    "\t.globl\tg_gtos_exec_p1_car_id\ng_gtos_exec_p1_car_id = s_gtos_hi_bss + 0xa8ca\n"
    "\t.globl\tg_gtos_exec_p1_car_color\ng_gtos_exec_p1_car_color = s_gtos_hi_bss + 0xa8cc\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\ng_gtos_exec_p1_gear_type = s_gtos_hi_bss + 0xa8ce\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\ng_gtos_exec_p1_drift_flag = s_gtos_hi_bss + 0xa8cf\n"
    "\t.globl\tg_gtos_exec_p2_car_id\ng_gtos_exec_p2_car_id = s_gtos_hi_bss + 0xa8d0\n"
    "\t.globl\tg_gtos_exec_p2_car_color\ng_gtos_exec_p2_car_color = s_gtos_hi_bss + 0xa8d2\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\ng_gtos_exec_p2_gear_type = s_gtos_hi_bss + 0xa8d4\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\ng_gtos_exec_p2_drift_flag = s_gtos_hi_bss + 0xa8d5\n"
    "\t.globl\tg_gtos_frame_lcg_rng_seed\ng_gtos_frame_lcg_rng_seed = s_gtos_hi_bss + 0xa98c\n"
    "\t.globl\treplays\nreplays = s_gtos_hi_bss + 0xa9b0\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\ng_gtos_replay_hdr_course_id = s_gtos_hi_bss + 0xab44\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\ng_gtos_replay_hdr_car_id = s_gtos_hi_bss + 0xab50\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\ng_gtos_replay_hdr_event_id = s_gtos_hi_bss + 0xac14\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\ng_gtos_replay_hdr_test_idx = s_gtos_hi_bss + 0xac15\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\ng_gtos_replay_hdr_exec_mode = s_gtos_hi_bss + 0xace0\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\ng_gtos_replay_hdr_game_mode = s_gtos_hi_bss + 0xace1\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\ng_gtos_replay_hdr_special_id = s_gtos_hi_bss + 0xace2\n"
    "\t.globl\tghost_replay\nghost_replay = s_gtos_hi_bss + 0xcd04\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\ng_gtos_eu_shared_scratch_buf = s_gtos_hi_bss + 0x160ac\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\ng_gtos_carcade_hdr_buf = s_gtos_hi_bss + 0x1f8ac\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\ng_gtos_arcade_inst_bank_buf = s_gtos_hi_bss + 0x208ac\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\ng_gtos_arcade_seq_bank_buf = s_gtos_hi_bss + 0x218ac\n"
    "\t.globl\tg_gtos_intro_movie_buf1\ng_gtos_intro_movie_buf1 = s_gtos_hi_bss + 0x220ac\n"
    "\t.globl\tg_gtos_arcade_archive_buf\ng_gtos_arcade_archive_buf = s_gtos_hi_bss + 0x278ac\n"
    "\t.globl\tg_gtos_demo_replay_dir\ng_gtos_demo_replay_dir = s_gtos_hi_bss + 0x27aac\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\ng_gtos_intro_movie_ring_pool = s_gtos_hi_bss + 0x2e0ac\n"
    "\t.globl\tg_gtos_p1_car_model_buf\ng_gtos_p1_car_model_buf = s_gtos_hi_bss + 0xc40ac\n"
    "\t.globl\tg_gtos_p2_car_model_buf\ng_gtos_p2_car_model_buf = s_gtos_hi_bss + 0xca0ac\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\ng_gtos_p1_car_tex_buf = s_gtos_hi_bss + 0xd00ac\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\ng_gtos_p2_car_tex_buf = s_gtos_hi_bss + 0xdc0ac\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtos_hi_bss + 0xe80ac\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtos_hi_bss + 0xf20ac\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\ng_gtos_mdec_still_rl_buf = s_gtos_hi_bss + 0xfa7dc\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtos_hi_bss + 0x1020ac\n"
    "\t.globl\tg_gtos_eu_mc_save_area\ng_gtos_eu_mc_save_area = s_gtos_hi_bss + 0x1120ac\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = g_gtos_eu_mc_save_area\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtos_hi_bss + 0x1310ac\n"
    "\t.globl\tg_gtos_us_mc_op_state\ng_gtos_us_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtos_eu_mc_op_state\ng_gtos_eu_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tgtos_mc_op_state\ngtos_mc_op_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = s_gtos_hi_bss + 0x1310b4\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = s_gtos_hi_bss + 0x1310b5\n"
    "\t.globl\tg_gtos_mc_op_replay_size\ng_gtos_mc_op_replay_size = s_gtos_hi_bss + 0x1310fe\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtos_hi_bss + 0x131104\n"
    "\t.globl\tg_gtos_eu_mc_op_allow_cancel\ng_gtos_eu_mc_op_allow_cancel = s_gtos_hi_bss + 0x131111\n"
    "\t.globl\tg_gtos_mc_draw_cb\ng_gtos_mc_draw_cb = s_gtos_hi_bss + 0x131558\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtos_hi_bss + 0x1330ac\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtos_hi_bss + 0x1338dc\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtos_hi_bss + 0x13a7e0\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtos_hi_bss + 0x13a7ec\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtos_hi_bss + 0x13a7f0\n"
    "\t.globl\tg_gtos_eu_mc_slot1_choice_str\ng_gtos_eu_mc_slot1_choice_str = g_gtos_loc_strings_buf + 0x073\n"
    "\t.globl\tg_gtos_eu_mc_slot2_choice_str\ng_gtos_eu_mc_slot2_choice_str = g_gtos_loc_strings_buf + 0x080\n"
    "\t.globl\tg_gtos_eu_mc_change_slot_choice_str\ng_gtos_eu_mc_change_slot_choice_str = g_gtos_loc_strings_buf + 0x08d\n"
    "\t.globl\tg_gtos_eu_mc_exit_choice_str\ng_gtos_eu_mc_exit_choice_str = g_gtos_loc_strings_buf + 0x09b\n"
    "\t.globl\tg_gtos_eu_mc_yes_choice_str\ng_gtos_eu_mc_yes_choice_str = g_gtos_loc_strings_buf + 0x0a3\n"
    "\t.globl\tg_gtos_eu_mc_no_choice_str\ng_gtos_eu_mc_no_choice_str = g_gtos_loc_strings_buf + 0x0a7\n"
    "\t.globl\tg_gtos_eu_mc_slot1_desc_str\ng_gtos_eu_mc_slot1_desc_str = g_gtos_loc_strings_buf + 0x0f3\n"
    "\t.globl\tg_gtos_eu_mc_slot2_desc_str\ng_gtos_eu_mc_slot2_desc_str = g_gtos_loc_strings_buf + 0x108\n"
    "\t.globl\tg_gtos_eu_mc_choose_other_slot_str\ng_gtos_eu_mc_choose_other_slot_str = g_gtos_loc_strings_buf + 0x11d\n"
    "\t.globl\tg_gtos_eu_mc_format_choice_str\ng_gtos_eu_mc_format_choice_str = g_gtos_loc_strings_buf + 0x204\n"
    "\t.globl\tg_gtos_eu_mc_save_again_choice_str\ng_gtos_eu_mc_save_again_choice_str = g_gtos_loc_strings_buf + 0x306\n"
    "\t.globl\tg_gtos_eu_mc_cancel_choice_str\ng_gtos_eu_mc_cancel_choice_str = g_gtos_loc_strings_buf + 0x31d\n"
    "\t.globl\tg_gtos_eu_mc_load_choice_str\ng_gtos_eu_mc_load_choice_str = g_gtos_loc_strings_buf + 0x33a\n"
    "\t.globl\tg_gtos_eu_mc_load_again_choice_str\ng_gtos_eu_mc_load_again_choice_str = g_gtos_loc_strings_buf + 0x469\n"
    "\t.globl\tg_gtos_eu_mc_complete_choice_str\ng_gtos_eu_mc_complete_choice_str = g_gtos_loc_strings_buf + 0x4c8\n"
    "\t.globl\tg_gtos_eu_mc_try_again_choice_str\ng_gtos_eu_mc_try_again_choice_str = g_gtos_loc_strings_buf + 0x562\n"
    "\t.globl\tg_gtos_eu_mc_overwrite_choice_str\ng_gtos_eu_mc_overwrite_choice_str = g_gtos_loc_strings_buf + 0x5d9\n"
    "\t.globl\tg_gtos_sysdat_buf\ng_gtos_sysdat_buf = g_system_dat_buf\n"
    "\t.globl\tg_gtos_sysdat_car_count\ng_gtos_sysdat_car_count = g_system_dat_buf + 0x0c\n"
    "\t.globl\tg_gtos_sysdat_course_count\ng_gtos_sysdat_course_count = g_system_dat_buf + 0x0e\n"
    "\t.globl\tg_gtos_sysdat_bgm_count\ng_gtos_sysdat_bgm_count = g_system_dat_buf + 0x12\n"
    "\t.globl\tg_gtos_sysdat_course_codes\ng_gtos_sysdat_course_codes = g_system_dat_buf + 0x18\n"
    "\t.globl\tg_gtos_sysdat_car_names\ng_gtos_sysdat_car_names = g_system_dat_buf + 0x18\n"
    "\t.globl\tg_gtos_eu_sysdat_course_names\ng_gtos_eu_sysdat_course_names = g_system_dat_buf + 0x20\n"
    "\t.globl\tg_gtos_sysdat_car_codes\ng_gtos_sysdat_car_codes = g_system_dat_buf + 0x24\n"
    "\t.globl\tg_gtos_sysdat_car_colors\ng_gtos_sysdat_car_colors = g_system_dat_buf + 0x28\n"
    "\t.globl\tg_gtos_eu_sysdat_car_names\ng_gtos_eu_sysdat_car_names = g_system_dat_buf + 0x2c\n"
    "\t.globl\tg_gtos_sysdat_bgm_codes\ng_gtos_sysdat_bgm_codes = g_system_dat_buf + 0x34\n"
    "\t.globl\tg_gtos_sysdat_xa_tracks\ng_gtos_sysdat_xa_tracks = g_system_dat_buf + 0x38\n"
    "\t.globl\tg_gtos_eu_sysdat_bgm_titles\ng_gtos_eu_sysdat_bgm_titles = g_system_dat_buf + 0x3c\n"
    "\t.globl\tg_gtos_sysdat_stream_movies\ng_gtos_sysdat_stream_movies = g_system_dat_buf + 0x40\n"
#else
    "\t.globl\tg_crt_main_argc\ng_crt_main_argc = s_gtos_hi_bss\n"
    "\t.globl\tg_crt_main_argv\ng_crt_main_argv = s_gtos_hi_bss + 0x4\n"
    "\t.globl\t_padFuncNextPort\n_padFuncNextPort = s_gtos_hi_bss + 0x10\n"
    "\t.globl\t_padFuncGetTxd\n_padFuncGetTxd = s_gtos_hi_bss + 0x14\n"
    "\t.globl\t_padFuncPort2Info\n_padFuncPort2Info = s_gtos_hi_bss + 0x18\n"
    "\t.globl\t_que\n_que = s_gtos_hi_bss + 0x20\n"
    "\t.globl\t_padFuncClrInfo\n_padFuncClrInfo = s_gtos_hi_bss + 0x1a0\n"
    "\t.globl\t_padFuncChkEng\n_padFuncChkEng = s_gtos_hi_bss + 0x1a4\n"
    "\t.globl\t_padFuncPtr2Port\n_padFuncPtr2Port = s_gtos_hi_bss + 0x1a8\n"
    "\t.globl\t_padFuncCurrLimit\n_padFuncCurrLimit = s_gtos_hi_bss + 0x1ac\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtos_hi_bss + 0x1b0\n"
    "\t.globl\t_padFuncSendAuto\n_padFuncSendAuto = s_gtos_hi_bss + 0x1c4\n"
    "\t.globl\tg_gtos_arcade_car_color_cnt\ng_gtos_arcade_car_color_cnt = s_gtos_hi_bss + 0x1d0\n"
    "\t.globl\tg_gtos_carcade_slots\ng_gtos_carcade_slots = s_gtos_hi_bss + 0x200\n"
    "\t.globl\tg_gtos_arcade_jp_class_sprs\ng_gtos_arcade_jp_class_sprs = s_gtos_hi_bss + 0x2a0\n"
    "\t.globl\tg_gtos_carcade_p2_stage_buf\ng_gtos_carcade_p2_stage_buf = s_gtos_hi_bss + 0x2d0\n"
    "\t.globl\tg_gtos_carcade_p1_stage_buf\ng_gtos_carcade_p1_stage_buf = s_gtos_hi_bss + 0x2d4\n"
    "\t.globl\tg_gtos_arcade_bonus_course_sprs\ng_gtos_arcade_bonus_course_sprs = s_gtos_hi_bss + 0x2e0\n"
    "\t.globl\tg_gtos_arcade_mode_banner_sprs\ng_gtos_arcade_mode_banner_sprs = s_gtos_hi_bss + 0x310\n"
    "\t.globl\tg_gtos_arcade_course_sprs\ng_gtos_arcade_course_sprs = s_gtos_hi_bss + 0x340\n"
    "\t.globl\tg_gtos_menu_cmd\ng_gtos_menu_cmd = s_gtos_hi_bss + 0x3c0\n"
    "\t.globl\tg_gtos_menu_cmd_mode\ng_gtos_menu_cmd_mode = s_gtos_hi_bss + 0x3c1\n"
    "\t.globl\tg_gtos_menu_cmd_selection\ng_gtos_menu_cmd_selection = s_gtos_hi_bss + 0x3c2\n"
    "\t.globl\tg_gtos_menu_cmd_maker_p1\ng_gtos_menu_cmd_maker_p1 = s_gtos_hi_bss + 0x3c3\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_a\ng_gtos_menu_cmd_pad_p1_a = s_gtos_hi_bss + 0x3c4\n"
    "\t.globl\tg_gtos_menu_cmd_model_p1\ng_gtos_menu_cmd_model_p1 = s_gtos_hi_bss + 0x3c5\n"
    "\t.globl\tg_gtos_menu_cmd_model_p2\ng_gtos_menu_cmd_model_p2 = s_gtos_hi_bss + 0x3c6\n"
    "\t.globl\tg_gtos_menu_cmd_color_p1\ng_gtos_menu_cmd_color_p1 = s_gtos_hi_bss + 0x3c7\n"
    "\t.globl\tg_gtos_menu_cmd_pad_p1_b\ng_gtos_menu_cmd_pad_p1_b = s_gtos_hi_bss + 0x3c8\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p1\ng_gtos_menu_cmd_setting_p1 = s_gtos_hi_bss + 0x3c9\n"
    "\t.globl\tg_gtos_menu_cmd_setting_p2\ng_gtos_menu_cmd_setting_p2 = s_gtos_hi_bss + 0x3ca\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p1\ng_gtos_menu_cmd_gear_p1 = s_gtos_hi_bss + 0x3cb\n"
    "\t.globl\tg_gtos_menu_cmd_gear_p2\ng_gtos_menu_cmd_gear_p2 = s_gtos_hi_bss + 0x3cc\n"
    "\t.globl\tg_gtos_menu_cmd_course\ng_gtos_menu_cmd_course = s_gtos_hi_bss + 0x3cd\n"
    "\t.globl\tg_gtos_arcade_file_archive\ng_gtos_arcade_file_archive = s_gtos_hi_bss + 0x3d0\n"
    "\t.globl\tg_gtos_preview_movie_ctx\ng_gtos_preview_movie_ctx = s_gtos_hi_bss + 0x3e0\n"
    "\t.globl\tg_gtos_preview_movie_ring_q\ng_gtos_preview_movie_ring_q = s_gtos_hi_bss + 0x430\n"
    "\t.globl\tg_gtos_eu_transition_active_flag\ng_gtos_eu_transition_active_flag = s_gtos_hi_bss + 0x440\n"
    "\t.globl\tg_gtos_preview_movie_active\ng_gtos_preview_movie_active = g_gtos_eu_transition_active_flag\n"
    "\t.globl\tg_gtos_eu_vsync_tick_flag\ng_gtos_eu_vsync_tick_flag = s_gtos_hi_bss + 0x441\n"
    "\t.globl\tg_gtos_preview_movie_ready\ng_gtos_preview_movie_ready = g_gtos_eu_vsync_tick_flag\n"
    "\t.globl\tg_gtos_preview_movie_dct_buf\ng_gtos_preview_movie_dct_buf = s_gtos_hi_bss + 0x444\n"
    "\t.globl\tg_gtos_preview_movie_delay\ng_gtos_preview_movie_delay = s_gtos_hi_bss + 0x448\n"
    "\t.globl\tg_gtos_preview_movie_rl_buf\ng_gtos_preview_movie_rl_buf = s_gtos_hi_bss + 0x44c\n"
    "\t.globl\tg_gtos_eu_movie_frame_counter\ng_gtos_eu_movie_frame_counter = s_gtos_hi_bss + 0x450\n"
    "\t.globl\tg_gtos_preview_movie_frames\ng_gtos_preview_movie_frames = g_gtos_eu_movie_frame_counter\n"
    "\t.globl\tg_gtos_eu_frame_wait_counter\ng_gtos_eu_frame_wait_counter = s_gtos_hi_bss + 0x454\n"
    "\t.globl\tg_gtos_preview_movie_skip\ng_gtos_preview_movie_skip = g_gtos_eu_frame_wait_counter\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = s_gtos_hi_bss + 0x458\n"
    "\t.globl\tg_gtos_car_sel_color_idx\ng_gtos_car_sel_color_idx = s_gtos_hi_bss + 0x460\n"
    "\t.globl\tg_gtos_car_sel_rot_angle\ng_gtos_car_sel_rot_angle = s_gtos_hi_bss + 0x464\n"
    "\t.globl\tg_gtos_car_sel_color_count\ng_gtos_car_sel_color_count = s_gtos_hi_bss + 0x468\n"
    "\t.globl\tg_gtos_car_sel_p2_stats\ng_gtos_car_sel_p2_stats = s_gtos_hi_bss + 0x470\n"
    "\t.globl\tg_gtos_car_sel_img_slot\ng_gtos_car_sel_img_slot = s_gtos_hi_bss + 0x480\n"
    "\t.globl\tg_gtos_car_sel_p2_img_slot\ng_gtos_car_sel_p2_img_slot = s_gtos_hi_bss + 0x481\n"
    "\t.globl\tg_gtos_car_sel_p1_stats\ng_gtos_car_sel_p1_stats = s_gtos_hi_bss + 0x490\n"
    "\t.globl\tg_gtos_car_sel_step_p1\ng_gtos_car_sel_step_p1 = s_gtos_hi_bss + 0x4a0\n"
    "\t.globl\tg_gtos_car_sel_step_p2\ng_gtos_car_sel_step_p2 = s_gtos_hi_bss + 0x4a1\n"
    "\t.globl\tg_gtos_menu_ctx_storage\ng_gtos_menu_ctx_storage = s_gtos_hi_bss + 0x4b0\n"
    "\t.globl\tg_gtos_menu_stack_depth\ng_gtos_menu_stack_depth = s_gtos_hi_bss + 0x5b0\n"
    "\t.globl\tg_gtos_menu_viewport_w\ng_gtos_menu_viewport_w = s_gtos_hi_bss + 0x5ba\n"
    "\t.globl\tg_gtos_menu_viewport_h\ng_gtos_menu_viewport_h = s_gtos_hi_bss + 0x5bc\n"
    "\t.globl\tg_gtos_menu_grid_cols\ng_gtos_menu_grid_cols = s_gtos_hi_bss + 0x5be\n"
    "\t.globl\tg_gtos_menu_grid_rows\ng_gtos_menu_grid_rows = s_gtos_hi_bss + 0x5c0\n"
    "\t.globl\tg_gtos_menu_bg_scroll_flag\ng_gtos_menu_bg_scroll_flag = s_gtos_hi_bss + 0x5c2\n"
    "\t.globl\tg_gtos_options_ptr\ng_gtos_options_ptr = s_gtos_hi_bss + 0x5c4\n"
    "\t.globl\tg_gtos_eu_replay_launch_flag\ng_gtos_eu_replay_launch_flag = s_gtos_hi_bss + 0x5c8\n"
    "\t.globl\tg_gtos_launch_replay_flag\ng_gtos_launch_replay_flag = g_gtos_eu_replay_launch_flag\n"
    "\t.globl\tg_gtmain_ui_font_clut_id\ng_gtmain_ui_font_clut_id = s_gtos_hi_bss + 0x5cc\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = s_gtos_hi_bss + 0x5d0\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = s_gtos_hi_bss + 0x5d4\n"
    "\t.globl\tg_gtos_replay_title_buf\ng_gtos_replay_title_buf = s_gtos_hi_bss + 0x5e0\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = s_gtos_hi_bss + 0x604\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\ng_gtmain_jp_owned_parts_ptr = s_gtos_hi_bss + 0x608\n"
    "\t.globl\tg_gtos_default_part_mask_0\ng_gtos_default_part_mask_0 = s_gtos_hi_bss + 0x60c\n"
    "\t.globl\tg_gtos_default_part_mask_1\ng_gtos_default_part_mask_1 = s_gtos_hi_bss + 0x60d\n"
    "\t.globl\tg_gtos_default_part_mask_2\ng_gtos_default_part_mask_2 = s_gtos_hi_bss + 0x60e\n"
    "\t.globl\tg_gtos_default_part_mask_3\ng_gtos_default_part_mask_3 = s_gtos_hi_bss + 0x60f\n"
    "\t.globl\tg_gtmain_arcade_class_b_cars\ng_gtmain_arcade_class_b_cars = s_gtos_hi_bss + 0x610\n"
    "\t.globl\tg_gtos_cd_last_cmd_opcode\ng_gtos_cd_last_cmd_opcode = s_gtos_hi_bss + 0x614\n"
    "\t.globl\tg_gtos_eu_cd_last_status\ng_gtos_eu_cd_last_status = s_gtos_hi_bss + 0x618\n"
    "\t.globl\tg_gtos_cd_last_result_word\ng_gtos_cd_last_result_word = g_gtos_eu_cd_last_status\n"
    "\t.globl\tg_gtos_frame_vsync_cb\ng_gtos_frame_vsync_cb = s_gtos_hi_bss + 0x620\n"
    "\t.globl\tg_gtos_frame_vsync_count\ng_gtos_frame_vsync_count = s_gtos_hi_bss + 0x624\n"
    "\t.globl\tg_gtos_frame_loop_desc\ng_gtos_frame_loop_desc = s_gtos_hi_bss + 0x628\n"
    "\t.globl\tg_gtos_frame_total_vsyncs\ng_gtos_frame_total_vsyncs = s_gtos_hi_bss + 0x62c\n"
    "\t.globl\tg_gtos_mdec_work_ptr\ng_gtos_mdec_work_ptr = s_gtos_hi_bss + 0x630\n"
    "\t.globl\tg_gtos_cd_toc_info\ng_gtos_cd_toc_info = s_gtos_hi_bss + 0x640\n"
    "\t.globl\tg_gtos_cd_read_rem_bytes\ng_gtos_cd_read_rem_bytes = s_gtos_hi_bss + 0x70c\n"
    "\t.globl\tg_gtos_cd_read_cur_lba\ng_gtos_cd_read_cur_lba = s_gtos_hi_bss + 0x710\n"
    "\t.globl\tg_gtos_cd_read_dst_ptr\ng_gtos_cd_read_dst_ptr = s_gtos_hi_bss + 0x714\n"
    "\t.globl\tg_gtos_font_state\ng_gtos_font_state = s_gtos_hi_bss + 0x720\n"
    "\t.globl\tg_gtos_font_base_clut\ng_gtos_font_base_clut = s_gtos_hi_bss + 0x728\n"
    "\t.globl\tg_gtos_font_color_code\ng_gtos_font_color_code = s_gtos_hi_bss + 0x72c\n"
    "\t.globl\tg_gtos_font_color_rgb_hi\ng_gtos_font_color_rgb_hi = s_gtos_hi_bss + 0x72e\n"
    "\t.globl\tg_gtos_font_prim_code\ng_gtos_font_prim_code = s_gtos_hi_bss + 0x72f\n"
    "\t.globl\tg_gtos_font_origin_x\ng_gtos_font_origin_x = s_gtos_hi_bss + 0x730\n"
    "\t.globl\tg_gtos_font_origin_y\ng_gtos_font_origin_y = s_gtos_hi_bss + 0x732\n"
    "\t.globl\tg_gtos_font_ot_tail\ng_gtos_font_ot_tail = s_gtos_hi_bss + 0x734\n"
    "\t.globl\tg_gtos_font_active_clut\ng_gtos_font_active_clut = s_gtos_hi_bss + 0x738\n"
    "\t.globl\tg_gtos_font_cursor_x\ng_gtos_font_cursor_x = s_gtos_hi_bss + 0x73c\n"
    "\t.globl\tg_gtos_xa_track_loop_enable\ng_gtos_xa_track_loop_enable = s_gtos_hi_bss + 0x73e\n"
    "\t.globl\tg_gtos_font_pitch\ng_gtos_font_pitch = g_gtos_xa_track_loop_enable\n"
    "\t.globl\tg_gtos_gpu_pkt_pool_size\ng_gtos_gpu_pkt_pool_size = s_gtos_hi_bss + 0x740\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtos_hi_bss + 0x744\n"
    "\t.globl\tg_gtos_gpu_pkt_end\ng_gtos_gpu_pkt_end = s_gtos_hi_bss + 0x748\n"
    "\t.globl\tg_gtos_gpu_pkt_bases\ng_gtos_gpu_pkt_bases = s_gtos_hi_bss + 0x750\n"
    "\t.globl\tg_gtos_gpu_pkt_buf_idx\ng_gtos_gpu_pkt_buf_idx = s_gtos_hi_bss + 0x758\n"
    "\t.globl\tg_gtos_disp_state\ng_gtos_disp_state = s_gtos_hi_bss + 0x760\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtos_hi_bss + 0x85c\n"
    "\t.globl\tg_gtos_draw_buf_pad_0\ng_gtos_draw_buf_pad_0 = s_gtos_hi_bss + 0x860\n"
    "\t.globl\tg_gtos_draw_buf_pad_1\ng_gtos_draw_buf_pad_1 = s_gtos_hi_bss + 0x864\n"
    "\t.globl\tg_gtos_ot_pool_state\ng_gtos_ot_pool_state = s_gtos_hi_bss + 0x870\n"
    "\t.globl\tg_gtos_iso_sector_buf\ng_gtos_iso_sector_buf = s_gtos_hi_bss + 0x890\n"
    "\t.globl\tg_gtos_cd_cached_dir_path\ng_gtos_cd_cached_dir_path = s_gtos_hi_bss + 0x1090\n"
    "\t.globl\tk_gtmain_footer_choice_right_rect\nk_gtmain_footer_choice_right_rect = s_gtos_hi_bss + 0x110c\n"
    "\t.globl\tg_gtos_xa_interleave_mask\ng_gtos_xa_interleave_mask = s_gtos_hi_bss + 0x1110\n"
    "\t.globl\tk_gtmain_footer_backdrop_rect\nk_gtmain_footer_backdrop_rect = s_gtos_hi_bss + 0x1114\n"
    "\t.globl\tg_gtos_xa_track_end_lba\ng_gtos_xa_track_end_lba = s_gtos_hi_bss + 0x1118\n"
    "\t.globl\tk_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = s_gtos_hi_bss + 0x111c\n"
    "\t.globl\tg_gtos_mc_event_handles\ng_gtos_mc_event_handles = s_gtos_hi_bss + 0x1120\n"
    "\t.globl\tg_gtos_session_vsync_ticks\ng_gtos_session_vsync_ticks = s_gtos_hi_bss + 0x1144\n"
    "\t.globl\tg_gtos_global_vsync_ticks\ng_gtos_global_vsync_ticks = s_gtos_hi_bss + 0x1148\n"
    "\t.globl\tg_gtos_mc_busy_vsync_cb\ng_gtos_mc_busy_vsync_cb = s_gtos_hi_bss + 0x114c\n"
    "\t.globl\tg_gtos_pad_mgr_state\ng_gtos_pad_mgr_state = s_gtos_hi_bss + 0x1150\n"
    "\t.globl\tg_gtos_pad_dma_bufs\ng_gtos_pad_dma_bufs = s_gtos_hi_bss + 0x11b0\n"
    "\t.globl\tg_gtos_pad_latched_bufs\ng_gtos_pad_latched_bufs = s_gtos_hi_bss + 0x1230\n"
    "\t.globl\t_padFuncIntGun\n_padFuncIntGun = s_gtos_hi_bss + 0x12b0\n"
    "\t.globl\t_padFuncSetGunPort\n_padFuncSetGunPort = s_gtos_hi_bss + 0x12b4\n"
    "\t.globl\t_padFuncGetGunPos\n_padFuncGetGunPos = s_gtos_hi_bss + 0x12b8\n"
    "\t.globl\tgtos_state\ngtos_state = s_gtos_hi_bss + 0x12c0\n"
    "\t.globl\tg_gtos_demo_replay_idx\ng_gtos_demo_replay_idx = s_gtos_hi_bss + 0x12fd\n"
    "\t.globl\tg_gtos_title_next_action\ng_gtos_title_next_action = s_gtos_hi_bss + 0x12fe\n"
    "\t.globl\tg_gtos_save_game_ram\ng_gtos_save_game_ram = s_gtos_hi_bss + 0x1300\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtos_hi_bss + 0x74fc\n"
    "\t.globl\tg_gtos_arcade_tt_records\ng_gtos_arcade_tt_records = s_gtos_hi_bss + 0x763c\n"
    "\t.globl\tg_gtos_arcade_hifi_records\ng_gtos_arcade_hifi_records = s_gtos_hi_bss + 0x7bdc\n"
    "\t.globl\tg_gtos_arcade_clear_badges\ng_gtos_arcade_clear_badges = s_gtos_hi_bss + 0x7df8\n"
    "\t.globl\tg_gtos_pad_cfg_profiles\ng_gtos_pad_cfg_profiles = s_gtos_hi_bss + 0x7e40\n"
    "\t.globl\tg_gtos_save_game_edc\ng_gtos_save_game_edc = s_gtos_hi_bss + 0x7ea4\n"
    "\t.globl\tg_gtos_exec_launch_kind\ng_gtos_exec_launch_kind = s_gtos_hi_bss + 0x7eb4\n"
    "\t.globl\tg_gtos_exec_arcade_mode\ng_gtos_exec_arcade_mode = s_gtos_hi_bss + 0x7eb5\n"
    "\t.globl\tg_gtos_exec_course_id\ng_gtos_exec_course_id = s_gtos_hi_bss + 0x7eb8\n"
    "\t.globl\tg_gtos_exec_difficulty\ng_gtos_exec_difficulty = s_gtos_hi_bss + 0x7eb9\n"
    "\t.globl\tg_gtos_exec_p1_car_id\ng_gtos_exec_p1_car_id = s_gtos_hi_bss + 0x7eba\n"
    "\t.globl\tg_gtos_exec_p1_car_color\ng_gtos_exec_p1_car_color = s_gtos_hi_bss + 0x7ebc\n"
    "\t.globl\tg_gtos_exec_p1_gear_type\ng_gtos_exec_p1_gear_type = s_gtos_hi_bss + 0x7ebe\n"
    "\t.globl\tg_gtos_exec_p1_drift_flag\ng_gtos_exec_p1_drift_flag = s_gtos_hi_bss + 0x7ebf\n"
    "\t.globl\tg_gtos_exec_p2_car_id\ng_gtos_exec_p2_car_id = s_gtos_hi_bss + 0x7ec0\n"
    "\t.globl\tg_gtos_exec_p2_car_color\ng_gtos_exec_p2_car_color = s_gtos_hi_bss + 0x7ec2\n"
    "\t.globl\tg_gtos_exec_p2_gear_type\ng_gtos_exec_p2_gear_type = s_gtos_hi_bss + 0x7ec4\n"
    "\t.globl\tg_gtos_exec_p2_drift_flag\ng_gtos_exec_p2_drift_flag = s_gtos_hi_bss + 0x7ec5\n"
    "\t.globl\treplays\nreplays = s_gtos_hi_bss + 0x7f9c\n"
    "\t.globl\tg_gtos_replay_hdr_course_id\ng_gtos_replay_hdr_course_id = s_gtos_hi_bss + 0x8130\n"
    "\t.globl\tg_gtos_replay_hdr_car_id\ng_gtos_replay_hdr_car_id = s_gtos_hi_bss + 0x813c\n"
    "\t.globl\tg_gtos_replay_hdr_event_id\ng_gtos_replay_hdr_event_id = s_gtos_hi_bss + 0x8200\n"
    "\t.globl\tg_gtos_replay_hdr_test_idx\ng_gtos_replay_hdr_test_idx = s_gtos_hi_bss + 0x8201\n"
    "\t.globl\tg_gtos_replay_hdr_exec_mode\ng_gtos_replay_hdr_exec_mode = s_gtos_hi_bss + 0x82cc\n"
    "\t.globl\tg_gtos_replay_hdr_game_mode\ng_gtos_replay_hdr_game_mode = s_gtos_hi_bss + 0x82cd\n"
    "\t.globl\tg_gtos_replay_hdr_special_id\ng_gtos_replay_hdr_special_id = s_gtos_hi_bss + 0x82ce\n"
    "\t.globl\tghost_replay\nghost_replay = s_gtos_hi_bss + 0xa2f0\n"
    "\t.globl\tg_gtos_jp_shared_scratch_buf\ng_gtos_jp_shared_scratch_buf = s_gtos_hi_bss + 0x12698\n"
    "\t.globl\tg_gtos_carcade_hdr_buf\ng_gtos_carcade_hdr_buf = s_gtos_hi_bss + 0x1be98\n"
    "\t.globl\tg_gtos_arcade_inst_bank_buf\ng_gtos_arcade_inst_bank_buf = s_gtos_hi_bss + 0x1ce98\n"
    "\t.globl\tg_gtos_arcade_seq_bank_buf\ng_gtos_arcade_seq_bank_buf = s_gtos_hi_bss + 0x1de98\n"
    "\t.globl\tg_gtos_intro_movie_buf1\ng_gtos_intro_movie_buf1 = s_gtos_hi_bss + 0x1e698\n"
    "\t.globl\tg_gtos_arcade_archive_buf\ng_gtos_arcade_archive_buf = s_gtos_hi_bss + 0x23e98\n"
    "\t.globl\tg_gtos_demo_replay_dir\ng_gtos_demo_replay_dir = s_gtos_hi_bss + 0x24098\n"
    "\t.globl\tg_gtos_arcade_archive_size\ng_gtos_arcade_archive_size = s_gtos_hi_bss + 0x240d0\n"
    "\t.globl\tg_gtos_intro_movie_ring_pool\ng_gtos_intro_movie_ring_pool = s_gtos_hi_bss + 0x2a698\n"
    "\t.globl\tg_gtos_p1_car_model_buf\ng_gtos_p1_car_model_buf = s_gtos_hi_bss + 0xc3698\n"
    "\t.globl\tg_gtos_p2_car_model_buf\ng_gtos_p2_car_model_buf = s_gtos_hi_bss + 0xc9698\n"
    "\t.globl\tg_gtos_p1_car_tex_buf\ng_gtos_p1_car_tex_buf = s_gtos_hi_bss + 0xcf698\n"
    "\t.globl\tg_gtos_p2_car_tex_buf\ng_gtos_p2_car_tex_buf = s_gtos_hi_bss + 0xdb698\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtos_hi_bss + 0xe7698\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtos_hi_bss + 0xf1698\n"
    "\t.globl\tg_gtos_mdec_still_rl_buf\ng_gtos_mdec_still_rl_buf = s_gtos_hi_bss + 0xf9dc8\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtos_hi_bss + 0x101698\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = s_gtos_hi_bss + 0x111698\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtos_hi_bss + 0x130698\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = s_gtos_hi_bss + 0x1306a0\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = s_gtos_hi_bss + 0x1306a1\n"
    "\t.globl\tg_gtos_mc_op_replay_size\ng_gtos_mc_op_replay_size = s_gtos_hi_bss + 0x1306ea\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtos_hi_bss + 0x1306f0\n"
    "\t.globl\tg_gtos_mc_op_exec_mode\ng_gtos_mc_op_exec_mode = s_gtos_hi_bss + 0x1306f1\n"
    "\t.globl\tg_gtos_mc_op_mode_detail\ng_gtos_mc_op_mode_detail = s_gtos_hi_bss + 0x1306f2\n"
    "\t.globl\tg_gtos_mc_op_course_id\ng_gtos_mc_op_course_id = s_gtos_hi_bss + 0x1306f3\n"
    "\t.globl\tg_gtos_mc_op_car_id\ng_gtos_mc_op_car_id = s_gtos_hi_bss + 0x1306f4\n"
    "\t.globl\tg_gtos_mc_op_best_time\ng_gtos_mc_op_best_time = s_gtos_hi_bss + 0x1306f8\n"
    "\t.globl\tg_gtos_mc_op_run_mode\ng_gtos_mc_op_run_mode = s_gtos_hi_bss + 0x1306fc\n"
    "\t.globl\tg_gtos_mc_op_allow_cancel\ng_gtos_mc_op_allow_cancel = s_gtos_hi_bss + 0x1306fd\n"
    "\t.globl\tg_gtos_mc_draw_cb\ng_gtos_mc_draw_cb = s_gtos_hi_bss + 0x130b44\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtos_hi_bss + 0x132698\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtos_hi_bss + 0x132ec8\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtos_hi_bss + 0x139dc8\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtos_hi_bss + 0x139dd4\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtos_hi_bss + 0x139de0\n"
    "\t.globl\tg_gtos_sysdat_buf\ng_gtos_sysdat_buf = g_system_dat_buf\n"
    "\t.globl\tg_gtos_sysdat_course_count\ng_gtos_sysdat_course_count = s_gtos_hi_bss + 0x139dec\n"
    "\t.globl\tg_gtos_sysdat_car_count\ng_gtos_sysdat_car_count = s_gtos_hi_bss + 0x139dee\n"
    "\t.globl\tg_gtos_sysdat_bgm_count\ng_gtos_sysdat_bgm_count = s_gtos_hi_bss + 0x139df2\n"
    "\t.globl\tg_gtos_sysdat_course_codes\ng_gtos_sysdat_course_codes = s_gtos_hi_bss + 0x139df8\n"
    "\t.globl\tg_gtos_sysdat_course_names\ng_gtos_sysdat_course_names = s_gtos_hi_bss + 0x139e00\n"
    "\t.globl\tg_gtos_sysdat_car_codes\ng_gtos_sysdat_car_codes = s_gtos_hi_bss + 0x139e04\n"
    "\t.globl\tg_gtos_sysdat_car_colors\ng_gtos_sysdat_car_colors = s_gtos_hi_bss + 0x139e08\n"
    "\t.globl\tg_gtos_sysdat_car_names\ng_gtos_sysdat_car_names = s_gtos_hi_bss + 0x139e0c\n"
    "\t.globl\tg_gtos_sysdat_bgm_codes\ng_gtos_sysdat_bgm_codes = s_gtos_hi_bss + 0x139e14\n"
    "\t.globl\tg_gtos_sysdat_xa_tracks\ng_gtos_sysdat_xa_tracks = s_gtos_hi_bss + 0x139e18\n"
    "\t.globl\tg_gtos_sysdat_stream_movies\ng_gtos_sysdat_stream_movies = s_gtos_hi_bss + 0x139e20\n"
#endif
);
