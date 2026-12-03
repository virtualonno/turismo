/* GTMAIN high .bss globals. */
#include "bss_layout.h"

union GtmainSystemDatSlot {
    unsigned char raw[0x4000];
    struct {
        unsigned char hdr_00[0x0c];
        short count_0c;
        short count_0e;
        short count_10;
        short bgm_count;
        unsigned char hdr_14[0x04];
        void *table_18;
        unsigned char hdr_1c[0x04];
        void *table_20;
        void *table_24;
        void *table_28;
        void *table_2c;
        void *table_30;
        void *table_34;
        void *xa_tracks;
        unsigned char payload[0x3fc4];
    } fields;
};

/* Shared 0x2a000-byte render work arena: menu OT/GPU pools vs race HUD strings,
 * 4192-sample course fog Ramp LUT, two 0x8320-byte race OTs, and prim pool 0. */
union GtmainRenderArena {
    struct {
        unsigned char ot_double_buf[0x0a000];
        unsigned char gpu_pkt_pool0[0x10000];
        unsigned char gpu_pkt_pool1[0x10000];
    } menu;
    struct {
        char hud_total_time_str[16];
        char hud_total_record_str[16];
        char hud_fastest_lap_str[16];
        short course_fog_lut[4192];
        unsigned char race_ot_buf_0[0x08320];
        unsigned char race_ot_buf_1[0x08320];
        unsigned char race_prim_pool_0[0x178d0];
    } race;
};

BSS_ASSERT(sizeof(struct BssGpuQueueEntry[4]) == 0x180);
BSS_ASSERT(sizeof(struct BssSpuReqQueue) == 20);
BSS_ASSERT(sizeof(union GtmainSystemDatSlot) == 0x4000);
BSS_ASSERT(sizeof(union GtmainRenderArena) == 0x2a000);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, race.course_fog_lut) == 0x0030);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, race.race_ot_buf_0) == 0x20f0);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, menu.gpu_pkt_pool0) == 0xa000);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, race.race_ot_buf_1) == 0xa410);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, race.race_prim_pool_0) == 0x12730);
BSS_ASSERT(BSS_OFFSETOF(union GtmainRenderArena, menu.gpu_pkt_pool1) == 0x1a000);

#ifdef VERSION_US
struct GtmainHiBssUs {
    unsigned char bss_padding_1[0x4];
    struct BssGpuQueueEntry gpu_queue[4];
    struct { struct BssSpuReqQueue rq; unsigned char pad_tail[12]; } spu_rq;
    unsigned char g_gtmain_champ_session_flag;
    unsigned char bss_padding_2[0xf];
    unsigned char g_gtmain_ot_node_prio1_overlay[0x18];
    int g_gtmain_ot_cur_prio1_overlay;
    int replay_mode;
    signed char g_gtmain_pit_menu_stage_flag;
    unsigned char bss_padding_3[0x1];
    short start_countdown_frames;
    int g_gtmain_xa_play_loop_flag;
    int frame_rate_mode;
    int g_gtmain_arcade_class_idx;
    unsigned char g_gtmain_ot_node_prio5_world[0x18];
    int g_gtmain_ot_cur_prio5_world;
    char g_gtmain_split_screen_flag;
    unsigned char bss_padding_4[0x7];
    char g_gtmain_p1_controller_port;
    unsigned char bss_padding_5[0x3];
    int g_gtmain_saved_odometer_dist;
    short g_gtmain_race_lap_limit;
    unsigned char g_gtmain_champ_overall_place[0x2];
    unsigned char g_gtmain_ot_node_prio2_hud[0x18];
    int g_gtmain_ot_cur_prio2_hud;
    unsigned char bss_padding_6[0x4];
    unsigned char g_gtmain_ot_node_prio4_mirror[0x18];
    int g_gtmain_ot_cur_prio4_mirror;
    int g_gtmain_pit_menu_variant;
    int next_exe;
    unsigned char g_gtmain_configured_car_count;
    unsigned char bss_padding_7[0x27];
    unsigned char current_course;
    unsigned char g_gtmain_course_ranking_idx;
    unsigned char g_gtmain_default_grid_size[0x1];
    char g_gtmain_race_bgm_track_id;
    unsigned char g_gtmain_session_exit_code;
    unsigned char g_gtmain_active_xa_track_id[0x1];
    signed char g_gtmain_prestart_gear_select;
    unsigned char bss_padding_8[0x1];
    short g_gtmain_player_car_ids;
    short g_gtmain_p2_car_id;
    char g_gtmain_mirror_render_enable;
    char g_gtmain_p2_controller_port;
    unsigned char g_gtmain_race_finished_flag;
    unsigned char bss_padding_9[0x5];
    char g_gtmain_player_car_slot_meta[0x2];
    char g_gtmain_player_finish_rank;
    unsigned char bss_padding_10[0x3];
    short g_gtmain_finish_phase;
    char g_gtmain_pause_active;
    char g_gtmain_xa_music_playing;
    short g_gtmain_finish_phase_timer;
    char demo_replay;
    unsigned char bss_padding_11[0x1];
    short start_countdown_seconds;
    unsigned char g_gtmain_ot_node_prio6_bg[0x18];
    int g_gtmain_ot_cur_prio6_bg;
    unsigned char bss_padding_12[0x4];
    void *camera_event;
    unsigned char bss_padding_13[0xc];
    char g_gtmain_p1_camera_state[0xf8];
    int g_gtmain_p1_camera_hud_hide;
    unsigned char bss_padding_14[0x18];
    char g_gtmain_p2_camera_state[0x114];
    int g_gtmain_active_camera_ptr;
    unsigned char bss_padding_15[0x4];
    int g_gtmain_race_rng_seed;
    unsigned char bss_padding_16[0xa];
    unsigned char g_gtmain_ai_car_packed_base[0x2];
    char g_gtmain_ai_car_packed_ids[0x10];
    char g_gtmain_grid_order_map[0x6];
    short g_gtmain_total_entrant_slots;
    unsigned char bss_padding_17[0x8];
    char g_gtmain_race_entries[0x3];
    unsigned char g_gtmain_p1_entry_grid_slot;
    unsigned char g_gtmain_car_image_entries[0x48];
    unsigned char g_gtmain_entry1_car_id[0x2];
    unsigned char g_gtmain_entry1_car_color[0x1];
    unsigned char g_gtmain_entry1_grid_slot[0x5];
    int g_gtmain_entry1_model_ptr;
    unsigned char bss_padding_18[0x178];
    unsigned char g_gtmain_champ_points[0x10];
    char g_gtmain_car_slots[0x1c];
    unsigned char g_gtmain_car0_slot_pad[0x4];
    int g_gtmain_car0_finish_time;
    unsigned short g_gtmain_car0_finish_place;
    unsigned char bss_padding_19[0x2];
    char g_gtmain_car0_phys_state[0x38];
    short g_gtmain_car0_lap_count;
    unsigned char bss_padding_20[0x776];
    int g_gtmain_car0_odometer;
    unsigned char bss_padding_21[0xd8];
    unsigned char g_gtmain_car0_pose[0x68];
    int g_gtmain_car0_model_id;
    void *g_gtmain_car0_model_ptr;
    unsigned char bss_padding_22[0x42c];
    unsigned char g_gtmain_car_slots_tail_bss[0x41f0];
    char g_gtmain_player_car_records[0x5a];
    short g_gtmain_car0_wear_factor;
    unsigned char bss_padding_23[0x1];
    unsigned char g_gtmain_car0_trans_mode;
    unsigned char bss_padding_24[0x2];
    char g_gtmain_p2_car_record[0x60];
    char g_gtmain_car_specs[0x182];
    char g_gtmain_car1_spec[0x78e];
    char g_gtmain_event_setup_backup[0x46];
    short g_gtmain_active_car_count;
    int g_gtmain_track_nodes_ptr;
    int g_gtmain_course_ai_lines_ptr;
    void *g_gtmain_course_data_ptr;
    int g_gtmain_arcade_target_time;
    unsigned char bss_padding_25[0x8];
    char g_gtmain_p1_pad_state[0x6];
    unsigned short g_gtmain_p1_pad_held;
    int g_gtmain_p1_pad_pressed;
    unsigned char bss_padding_26[0x54];
    char g_gtmain_aux_pad_state[0x60];
    char g_gtmain_p2_pad_state[0x60];
    char g_gtmain_license_title_buf[0x20];
    char g_gtmain_loc_string_block[0xa];
    unsigned char k_gtos_mc_title_save_replay_jp[0x14];
    unsigned char k_gtmain_mc_delete_replay_title[0x12];
    unsigned char k_gtmain_mc_edit_replay_title[0x19];
    unsigned char k_gtos_mc_title_load_replay_jp[0x10];
    unsigned char k_gtos_mc_title_load_ghost_jp[0x1a];
    char g_gtmain_us_mc_opt_slot_1[0xd];
    char g_gtmain_us_mc_opt_slot_2[0xd];
    char g_gtmain_us_mc_opt_change_slot[0xe];
    char g_gtmain_us_mc_opt_exit[0x8];
    char g_gtmain_us_mc_opt_yes[0x4];
    char g_gtmain_us_mc_opt_no[0x4c];
    char g_gtmain_us_mc_prompt_slot_1[0x15];
    char g_gtmain_us_mc_prompt_slot_2[0x15];
    char g_gtmain_us_mc_str_choose_other_slot[0xe7];
    char g_gtmain_us_mc_str_format[0x102];
    char g_gtmain_us_mc_str_save_again[0x17];
    char g_gtmain_us_mc_str_cancel[0x1d];
    char g_gtmain_us_mc_str_load[0x12f];
    char g_gtmain_us_mc_str_load_again[0x5f];
    char g_gtmain_us_mc_str_complete[0x9a];
    char g_gtmain_us_mc_str_try_again[0x77];
    char g_gtmain_us_mc_str_overwrite[0x89];
    unsigned char g_gtmain_us_str_end_menu_base[0x61];
    char g_gtmain_str_results_title[0x22];
    char g_gtmain_str_enter_your_name[0x16];
    char g_gtmain_str_total_time[0x1e];
    char g_gtmain_us_str_lap_caption[0x11];
    char g_gtmain_us_str_new_record_caption[0x6a];
    char g_gtmain_str_menu_start[0x41];
    char g_gtmain_str_menu_records[0x60];
    char g_rpl_lbl_4[0x3b];
    char g_gtmain_str_no_entry[0x9c];
    char g_gtmain_str_press_any_button[0x19];
    char g_gtmain_str_congratulations[0xdc];
    char g_gtmain_str_total_credits[0xf];
    char g_gtmain_str_pole_position[0x45];
    char g_gtmain_us_str_challenge_400m[0x13];
    char g_gtmain_us_str_challenge_1000m[0x14];
    char g_gtmain_str_challenge_max_speed_or_eu_rpm[0xaa];
    char g_gtmain_fmt_speed_kmh[0x64];
    char g_gtmain_str_start_qualify_prompt[0x94];
    char g_gtmain_unit_power_ps[0xe];
    char g_gtmain_unit_rpm_upper[0x53];
    unsigned char k_gtmain_mc_files_free_fmt[0x122];
    char k_gt_tune_group_suspension[0xc];
    char k_gt_tune_group_engine[0x15];
    char k_gt_tune_group_drivetrain[0x10];
    char k_gt_tune_group_aspiration[0xbe];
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
    char k_gt_tune_lbl_intercooler[0x14];
    char g_gtmain_str_ordinal_1st_base[0x4];
    char g_gear_label_1[0x4];
    char g_gear_label_2[0x4];
    char g_gear_label_3[0x4];
    char g_gear_label_4[0x4];
    char g_gear_label_5[0x4];
    char g_gear_label_6[0x15];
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
    char k_gtmain_replay_list_str_ok[0x8];
    char k_gtmain_replay_str_time_attack[0x14];
    char k_gtmain_replay_str_0_400m[0x6];
    char k_gtmain_replay_str_0_1000m[0x7];
    char k_gtmain_replay_str_max_speed[0x24];
    char k_gtmain_replay_str_test_course[0x13];
    char k_gtmain_replay_str_license[0x9];
    char k_gtmain_replay_fmt_license_b[0xe];
    char k_gtmain_replay_fmt_license_a[0xe];
    char k_gtmain_replay_fmt_license_ia[0xf];
    unsigned char k_gtmain_mc_other_car_file_txt[0x25];
    unsigned char k_gtmain_mc_missing_parts_txt[0x1c];
    unsigned char k_gtmain_mc_can_load_txt[0x14];
    char k_gtmain_eu_mc_overwrite_txt[0xf];
    char k_gtmain_eu_mc_cancel_txt[0x8];
    char k_gtmain_eu_mc_new_file_txt[0x14];
    char g_mc_act_8[0xa];
    char g_mc_act_1[0xa];
    char g_mc_act_2[0xf];
    char g_mc_act_4[0x22];
    char g_mc_act_3[0x12];
    char g_mc_act_5[0x27];
    unsigned char g_gtmain_eu_mc_replay_blocks_hdr[0x3d];
    char k_gtos_replay_delete_prompt[0x3b];
    unsigned char g_gtmain_str_mc_need_sector_fmt[0x1a];
    unsigned char g_gtmain_str_mc_sector_free_fmt[0x27];
    char k_gtmain_replay_str_sector_unit[0x8];
    unsigned char k_gtmain_mc_slot_number_fmt[0x7];
    char g_gtmain_str_cup_spot_race[0x12];
    char g_gtmain_str_cup_sunday[0xc];
    char g_gtmain_str_cup_clubman[0xd];
    char g_gtmain_str_cup_gt[0x8];
    char g_gtmain_str_cup_gt_i[0xa];
    char g_gtmain_str_cup_normal_car[0x10];
    char g_gtmain_str_cup_tuned_car[0x15];
    char g_gtmain_str_cup_light_weight[0xe];
    char g_gtmain_str_cup_ff[0x8];
    char g_gtmain_str_cup_fr[0x8];
    char g_gtmain_str_cup_4wd[0xa];
    char g_gtmain_str_cup_mega[0xa];
    char g_gtmain_str_cup_jp_vs_us[0x14];
    char g_gtmain_str_cup_jp_vs_uk[0x13];
    char g_gtmain_str_cup_us_vs_uk[0xe];
    char g_gtmain_str_cup_g_valley_300[0x10];
    char g_gtmain_str_cup_all_night_1[0xe];
    char g_gtmain_str_cup_all_night_2[0xf];
    char g_gtmain_str_menu_ghost[0x13];
    char g_gtmain_eu_hud_locale_text_bank[0x3b];
    char k_gtmain_hud_at_label[0x30];
    char g_gtmain_str_pause_continue[0xa];
    char g_gtmain_str_hud_fastest_lap[0x50];
    char g_gtmain_str_pause_exit[0x10];
    char g_gtmain_str_pause_ghost[0x3f];
    char g_gtmain_us_str_goal_time[0xa];
    char k_gtmain_hud_lap_label[0x7];
    char g_gtmain_str_hud_lap_time[0x11];
    char g_gtmain_str_license_prefix[0x9];
    char g_gtmain_jp_license_exam_label[0x15];
    char g_gtmain_eu_str_loading[0x15];
    char k_gtmain_hud_mt_label[0x30];
    unsigned char g_gtmain_hud_pause_str_pad[0xa];
    char g_gtmain_str_pause_pit_in[0x5a];
    char g_gtmain_us_str_hud_replay[0x2d];
    char g_gtmain_str_pause_skip_qualify[0x24];
    char g_gtmain_str_pause_start_finals[0x11];
    char g_gtmain_str_pause_start_qualify[0x16];
    char session_text[0x58];
    char g_gtmain_str_hud_total_record[0xe];
    char total_time_label[0x75];
    short g_gtmain_session_max_speed;
    unsigned char bss_padding_27[0x2];
    int g_gtmain_p1_battle_finish_time;
    int g_gtmain_best_lap_record_ms;
    int g_gtmain_best_total_record_ms;
    char g_gtmain_dist_checkpoint_times[0x14];
    int g_gtmain_p2_battle_finish_time;
    unsigned char bss_padding_28[0x8];
    unsigned char g_gtmain_lap_times_ms[0x190];
    unsigned char g_gtmain_new_best_lap_flag[0x1];
    unsigned char g_gtmain_new_total_record_flag[0x3];
    int total_time_ms;
    unsigned char g_gtos_active_menu_ctx[0x8];
    char g_gtmain_menu_root_ctx[0x100];
    int g_gtmain_pit_dialog_open_flag;
    unsigned char bss_padding_29[0x6];
    unsigned char g_gtmain_pit_dialog_width[0x2];
    unsigned char g_gtmain_pit_dialog_height[0x2];
    unsigned char g_gtmain_pit_dialog_margin_y[0x2];
    unsigned char g_gtmain_pit_dialog_row_step[0x2];
    unsigned char g_gtmain_pit_dialog_scroll_pos[0xe];
    char g_gtmain_pitmenu_locale_text_bank[0x79];
    char g_gtmain_str_tune_change_parts_title[0x8c];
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
    unsigned char k_gtmain_mc_delete_setting_title[0x17];
    unsigned char k_gtmain_mc_save_setting_title[0x18];
    char k_gtmain_mc_load_setting_title[0x2d];
    char k_gt_tune_desc_default_parts[0x124];
    char g_gtmain_us_str_change_parts_help[0x1f];
    char g_gtmain_us_str_tune_setup_help[0x115];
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
    char k_gt_tune_desc_intercooler_high_cap[0x24];
    int g_gtmain_tune_active_part_id;
    int g_gtmain_pit_menu_status;
    unsigned char bss_padding_30[0x8];
    void *g_gtos_replay_card_buf_ptr;
    void *g_gtos_replay_header_ptr;
    unsigned char bss_padding_31[0x8];
    char g_gtmain_kb_text_buffer[0x20];
    char g_gtmain_tune_car_spec_ptr[0x4];
    int g_gtmain_us_current_car_ptr;
    int g_gtmain_us_owned_parts_ptr;
    unsigned char g_gtmain_us_default_parts_buf;
    unsigned char g_gtmain_tune_group1_mask;
    unsigned char g_gtmain_tune_group2_mask;
    unsigned char g_gtmain_tune_group3_mask;
    unsigned char g_gtmain_tuning_active_flag;
    unsigned char bss_padding_32[0x72];
    char g_rpl_title[0xe];
    unsigned char g_rpl_lbl_3[0x53];
    unsigned char g_rpl_lbl_0[0x16];
    unsigned char g_rpl_lbl_1[0x20];
    unsigned char g_rpl_lbl_2[0x18];
    unsigned char g_rpl_desc_0[0x14];
    unsigned char g_rpl_desc_1[0x1e];
    unsigned char g_rpl_desc_2[0x1e];
    char g_rpl_desc_4[0x7];
    unsigned char g_rpl_desc_3[0x92b];
    int g_gtmain_phys_dt_fixed;
    int frame_rate;
    void *g_gtmain_course_line_tbl_ptr;
    unsigned char g_gtmain_race_ctrl_state[0x10];
    unsigned char g_gtmain_aero_drag_curve[0x10];
    int g_gtmain_coll_buf_idx;
    unsigned char bss_padding_33[0xc];
    char g_gtmain_coll_contact_edge[0x20];
    char g_gtmain_coll_contact_face[0x20];
    unsigned char g_gtmain_coll_local_corners[0x780];
    char g_gtmain_coll_corner_valid[0xf0];
    unsigned char g_gtmain_coll_toi_frac[0x40];
    char g_gtmain_cars_by_rank[0x8];
    int g_gtmain_prim_buf_size;
    int g_gtos_gpu_pkt_ptr;
    int g_gtmain_prim_buf_end;
    unsigned char bss_padding_34[0x4];
    char g_gtmain_prim_buf_bases[0x8];
    int g_gtmain_prim_buf_idx;
    unsigned char bss_padding_35[0xc];
    unsigned char g_gtmain_disp_state[0xf8];
    int g_gtmain_back_buffer_idx;
    int g_gtmain_active_draw_buf_idx;
    int g_gtmain_disp_mask_state;
    int g_gtmain_video_rate_div;
    unsigned char bss_padding_36[0x8];
    char g_gtmain_camera_view_basis[0xf0];
    char g_gtmain_font_state[0x8];
    unsigned short g_gtmain_font_base_tpage;
    unsigned char bss_padding_37[0x2];
    unsigned char g_gtmain_font_color_cmd[0x2];
    char g_gtmain_font_color_hi_bytes[0x1];
    unsigned char g_gtmain_font_gpu_code[0x1];
    short g_gtmain_font_cursor_xy;
    short g_gtmain_font_cursor_y;
    int g_gtmain_font_ot_ptr;
    unsigned char g_gtmain_font_active_tpage[0x4];
    short g_gtmain_font_pen_x;
    unsigned char g_gtmain_us_font_glyph_spacing[0x2];
    int g_gtmain_loop_vsync_cb;
    int g_gtmain_loop_total_ticks;
    unsigned char g_gtmain_us_loop_scene_desc[0x4];
    int g_gtmain_loop_frame_ticks;
    int g_gtmain_xa_cur_sector;
    int g_gtmain_xa_sector_mask;
    int g_gtmain_xa_start_sector;
    int g_gtmain_xa_end_sector;
    unsigned char g_gtmain_xa_cd_mode;
    unsigned char bss_padding_38[0x7];
    int g_gtmain_cd_last_cmd_param;
    int g_gtmain_cd_last_cmd_code;
    int g_gtmain_cd_last_status;
    unsigned char bss_padding_39[0x4];
    short g_gtmain_car_loader_tex_limit;
    short g_gtmain_car_loader_pal_limit;
    void *g_gtmain_car_loader_tex_slots;
    int g_gtmain_car_loader_entry_id;
    int g_gtmain_car_loader_file_id;
    char g_gtmain_car_loader_offset[0x4];
    void *g_gtmain_car_loader_pal_slots;
    unsigned char g_gtmain_ot_pool_state[0x20];
    unsigned char g_gtmain_cd_toc_table[0xd0];
    char g_gtmain_iso_sector_buf[0x800];
    char g_gtmain_iso_path_buf[0x7c];
    int g_gtmain_cd_read_rem_bytes;
    int g_gtmain_cd_read_lba;
    int g_gtmain_cd_read_dst_ptr;
    unsigned char bss_padding_40[0x8];
    unsigned char g_gtmain_mc_event_handles[0x20];
    int g_gtmain_mc_done_callback;
    unsigned char bss_padding_41[0x4];
    int g_gtmain_vsync_tick_count;
    int g_gtmain_vsync_aux_counter;
    char g_gtmain_pad_driver_state[0x60];
    char g_gtmain_pad_dma_buf[0x80];
    char g_gtmain_pad_snapshot_buf[0x80];
    union GtmainSystemDatSlot system_dat_buf;
    unsigned char sdk_startTime[0x4];
    unsigned char sdk_waitTime[0xc];
    char g_gtmain_runtime_lang_cfg[0x3d];
    unsigned char g_gtmain_eu_language_index[0x3];
    char g_gtmain_save_data_buf[0x4];
    int g_gtmain_player_credits;
    int g_gtmain_game_day_counter;
    unsigned char g_gtmain_garage_header[0xc];
    unsigned char g_gtmain_garage_record_store[0x2714];
    char g_gtmain_owned_parts_table[0x428];
    unsigned char g_gtmain_license_progress[0x18];
    char g_gtmain_license_record_names[0x2a18];
    char g_gtmain_course_time_records_primary[0x498];
    char g_gtmain_course_time_records_secondary[0x150];
    unsigned char speed_test_400m_records[0x230];
    unsigned char speed_test_1000m_records[0x230];
    unsigned char speed_test_max_speed_records[0x230];
    char g_gtmain_arcade_records_bss[0x140];
    char g_gtmain_arcade_time_attack_rankings[0x5a0];
    char g_gtmain_sim_time_attack_rankings[0x23c];
    int g_gtmain_session_camera_setting;
    unsigned char g_gtmain_hud_minimap_hide_flag[0x1];
    unsigned char g_gtmain_default_camera_preset[0x1];
    unsigned char g_gtmain_driving_option_flag[0x5];
    unsigned char g_gtmain_us_speed_unit_flag;
    unsigned char g_gtmain_ghost_visibility_flag;
    unsigned char bss_padding_42[0x1];
    unsigned char g_gtmain_vibration_disable_flag[0x1];
    unsigned char g_gtmain_bgm_music_setting;
    unsigned char g_gtmain_sfx_volume_setting;
    unsigned char bss_padding_43[0x2];
    unsigned char g_gtmain_arcade_2p_lap_index;
    unsigned char g_gtmain_arcade_replay_tag[0xa];
    unsigned char g_gtmain_sim_2p_lap_index;
    unsigned char bss_padding_44[0x1];
    unsigned char g_gtmain_sim_replay_tag[0xa];
    char g_gtmain_p1_controller_config[0x29];
    char g_gtmain_p2_controller_config[0x39];
    int g_gtmain_save_data_checksum;
    unsigned char bss_padding_45[0xc];
    char g_gtmain_session_settings[0x1];
    unsigned char g_gtmain_active_event_kind;
    unsigned char g_gtmain_active_stage_phase[0x2];
    unsigned char g_gtmain_active_series_or_license_class;
    unsigned char g_gtmain_active_round_or_license_test;
    short g_gtmain_player_car_entry;
    unsigned char g_gtmain_player_car_color;
    unsigned char g_gtmain_player_car_option_b3;
    unsigned char g_gtmain_player_car_option_b4;
    unsigned char g_gtmain_player_car_option_b5;
    unsigned char bss_padding_46[0x5a];
    char g_gtmain_p2_car_entry[0x66];
    char g_gtmain_race_bgm_shuffle_bag[0x20];
    int g_gtmain_replay_primary_buf;
    char g_gtmain_replay_primary_lap_times[0x190];
    unsigned short g_gtmain_replay_primary_course_id;
    unsigned char bss_padding_47[0xa];
    unsigned short g_gtmain_replay_primary_car_id;
    unsigned char bss_padding_48[0x5f];
    unsigned char g_gtmain_replay_primary_physics_opt[0x63];
    unsigned char g_gtmain_replay_primary_series_class;
    unsigned char g_gtmain_replay_primary_test_subindex;
    unsigned char bss_padding_49[0xca];
    unsigned char g_gtmain_replay_primary_session_cat;
    unsigned char g_gtmain_replay_primary_event_kind;
    unsigned char g_gtmain_replay_primary_stage_subkind;
    unsigned char bss_padding_50[0x2];
    char g_gtmain_replay_primary_spec_param;
    unsigned char bss_padding_51[0x6];
    char g_gtmain_replay_primary_input_stream[0x2018];
    char g_gtmain_replay_ghost_buf[0x1a0];
    int g_gtmain_replay_ghost_car_flags;
    char g_gtmain_replay_ghost_car_spec[0x18c];
    char g_gtmain_replay_ghost_header_tail[0x6];
    unsigned char g_gtmain_replay_ghost_valid_count;
    unsigned char bss_padding_52[0x5];
    char g_gtmain_replay_ghost_input_stream[0x2018];
    char g_gtmain_player_name_entry_buf[0x54];
    char g_gtmain_us_sky_resource_buf[0x7000];
    char g_gtos_us_shared_scratch_buf[0xe];
    unsigned char g_gtmain_car_param_db_count_base[0x2];
    unsigned char g_gtmain_car_param_db_section_offsets[0x8];
    unsigned char g_gtmain_car_param_db_payload_base[0x117e8];
    char g_gtmain_mc_replay_block_map[0x200];
    char g_gtmain_mc_replay_contents_buf[0x9c600];
    char g_gtmain_car_staging_buf_0[0x6000];
    char g_gtmain_car_staging_buf_1[0x6000];
    char g_gtmain_car_staging_buf_2[0xc000];
    char g_gtmain_eu_license_desc_table[0x1];
    char g_gtmain_license_desc_text_base[0xf];
    unsigned char g_gtmain_license_desc_a_offsets[0x10];
    unsigned char g_gtmain_license_desc_ia_offsets[0xbfe0];
    union GtmainRenderArena render_arena;
    char g_gtos_mc_save_area[0x4];
    int g_gtmain_time_records_table_ptr;
    unsigned char bss_padding_53[0x4];
    unsigned char g_gtmain_result_lap_pad_0[0x2];
    signed char g_gtmain_us_result_lap_color_index;
    unsigned char bss_padding_54[0x19];
    unsigned char g_gtmain_result_lap_pad_1[0x4];
    unsigned char g_gtmain_result_lap_pad_2[0x1c];
    unsigned char g_gtmain_prize_credit_color_index;
    unsigned char bss_padding_55[0x3fb7];
    char g_gtmain_license_result_tim_buf[0xe];
    unsigned char g_gtmain_prize_tim_frame_count[0x4722];
    char g_gtmain_race_prim_pool_1[0x168d0];
    char g_gtos_mc_op_ctx[0x8];
    unsigned char g_gtmain_mc_file_category[0x1];
    unsigned char g_gtmain_mc_load_mode_flag[0x49];
    short s_g_gtmain_mc_replay_size_field_work;
    unsigned char bss_padding_56[0x4];
    char g_gtmain_mc_replay_submode;
    char g_gtmain_mc_replay_session_cat;
    unsigned char bss_padding_57[0x1];
    char g_gtmain_mc_replay_course_id;
    unsigned char bss_padding_58[0x4];
    int gt_g_gtmain_mc_replay_total_time;
    char g_gtmain_mc_replay_event_kind;
    char g_gtmain_mc_choice_allow_cancel;
    unsigned char bss_padding_59[0x446];
    int g_gtmain_mc_screen_draw_cb;
    unsigned char bss_padding_60[0xb50];
    char g_gtmain_quick_menu_state[0x2];
    short g_gtmain_quick_menu_car_yaw;
    signed char g_gtmain_license_award_status;
    unsigned char bss_padding_61[0x2];
    signed char g_gtmain_license_current_test_idx;
    unsigned char bss_padding_62[0x3];
    signed char g_gtmain_license_next_test_idx;
    signed char g_gtmain_license_unlocked_count;
    signed char g_gtmain_quick_menu_show_car_flag;
    unsigned char g_gtmain_quick_menu_next_session_flag[0x1];
    char g_gtmain_quick_menu_kind;
    char g_gtmain_records_selected_course;
    unsigned char bss_padding_63[0x1b];
    unsigned char g_gtmain_title_anim_blink_parity;
    unsigned char bss_padding_64[0x1];
    short g_gtmain_title_anim_countdown;
    unsigned char bss_padding_65[0xc4];
    unsigned char g_gtmain_license_records_group_ptr[0xf0c];
    char g_gtmain_shared_kanji_cache[0x830];
    unsigned char g_gtmain_shared_kanji_cache_end[0x6f04];
    unsigned char crt_ctor_list__[0x8];
    unsigned char sdk_ctor_padding[0x4];
    unsigned char crt_dtor_list__[0x4];
    unsigned char StMode[0x4];
};
BSS_ASSERT(sizeof(struct GtmainHiBssUs) == 0x1455e8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, gpu_queue) == 0x4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, spu_rq) == 0x184);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_car_slots_tail_bss) == 0x1464);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, system_dat_buf) == 0xaab4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_garage_record_store) == 0xeb1c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_license_record_names) == 0x11670);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_replay_primary_input_stream) == 0x15ae0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_replay_ghost_input_stream) == 0x17e34);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_us_sky_resource_buf) == 0x19ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_car_param_db_payload_base) == 0x20eb8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_mc_replay_contents_buf) == 0x328a0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_car_staging_buf_0) == 0xceea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_car_staging_buf_1) == 0xd4ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_car_staging_buf_2) == 0xdaea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_license_desc_ia_offsets) == 0xe6ec0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, render_arena) == 0xf2ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_prize_credit_color_index) == 0x11cee8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_prize_tim_frame_count) == 0x120eae);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_race_prim_pool_1) == 0x1255d0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssUs, g_gtmain_shared_kanji_cache_end) == 0x13e6d0);
static struct GtmainHiBssUs s_gtmain_hi_bss;
#elif defined(VERSION_EU)
struct GtmainHiBssEu {
    unsigned char bss_padding_1[0x4];
    struct BssGpuQueueEntry gpu_queue[4];
    struct { struct BssSpuReqQueue rq; unsigned char pad_tail[12]; } spu_rq;
    unsigned char g_gtmain_champ_session_flag;
    unsigned char bss_padding_2[0xf];
    unsigned char g_gtmain_ot_node_prio1_overlay[0x18];
    int g_gtmain_ot_cur_prio1_overlay;
    int replay_mode;
    signed char g_gtmain_pit_menu_stage_flag;
    unsigned char bss_padding_3[0x1];
    short start_countdown_frames;
    int g_gtmain_xa_play_loop_flag;
    int frame_rate_mode;
    int g_gtmain_arcade_class_idx;
    unsigned char g_gtmain_ot_node_prio5_world[0x18];
    int g_gtmain_ot_cur_prio5_world;
    char g_gtmain_split_screen_flag;
    unsigned char bss_padding_4[0x7];
    char g_gtmain_p1_controller_port;
    unsigned char bss_padding_5[0x3];
    int g_gtmain_saved_odometer_dist;
    short g_gtmain_race_lap_limit;
    unsigned char g_gtmain_champ_overall_place[0x2];
    unsigned char g_gtmain_ot_node_prio2_hud[0x18];
    int g_gtmain_ot_cur_prio2_hud;
    unsigned char bss_padding_6[0x4];
    unsigned char g_gtmain_ot_node_prio4_mirror[0x18];
    int g_gtmain_ot_cur_prio4_mirror;
    int g_gtmain_pit_menu_variant;
    int next_exe;
    unsigned char g_gtmain_configured_car_count;
    unsigned char bss_padding_7[0x27];
    unsigned char current_course;
    unsigned char g_gtmain_course_ranking_idx;
    unsigned char g_gtmain_default_grid_size[0x1];
    char g_gtmain_race_bgm_track_id;
    unsigned char g_gtmain_session_exit_code;
    unsigned char g_gtmain_active_xa_track_id[0x1];
    signed char g_gtmain_prestart_gear_select;
    unsigned char bss_padding_8[0x1];
    short g_gtmain_player_car_ids;
    short g_gtmain_p2_car_id;
    char g_gtmain_mirror_render_enable;
    char g_gtmain_p2_controller_port;
    unsigned char g_gtmain_race_finished_flag;
    unsigned char bss_padding_9[0x5];
    char g_gtmain_player_car_slot_meta[0x2];
    char g_gtmain_player_finish_rank;
    unsigned char bss_padding_10[0x3];
    short g_gtmain_finish_phase;
    char g_gtmain_pause_active;
    char g_gtmain_xa_music_playing;
    short g_gtmain_finish_phase_timer;
    char demo_replay;
    unsigned char bss_padding_11[0x1];
    short start_countdown_seconds;
    unsigned char g_gtmain_ot_node_prio6_bg[0x18];
    int g_gtmain_ot_cur_prio6_bg;
    unsigned char bss_padding_12[0x4];
    void *camera_event;
    unsigned char bss_padding_13[0xc];
    char g_gtmain_p1_camera_state[0xf8];
    int g_gtmain_p1_camera_hud_hide;
    unsigned char bss_padding_14[0x18];
    char g_gtmain_p2_camera_state[0x114];
    int g_gtmain_active_camera_ptr;
    unsigned char bss_padding_15[0x4];
    int g_gtmain_race_rng_seed;
    unsigned char bss_padding_16[0xa];
    unsigned char g_gtmain_ai_car_packed_base[0x2];
    char g_gtmain_ai_car_packed_ids[0x10];
    char g_gtmain_grid_order_map[0x6];
    short g_gtmain_total_entrant_slots;
    unsigned char bss_padding_17[0x8];
    char g_gtmain_race_entries[0x3];
    unsigned char g_gtmain_p1_entry_grid_slot;
    unsigned char g_gtmain_car_image_entries[0x48];
    unsigned char g_gtmain_entry1_car_id[0x2];
    unsigned char g_gtmain_entry1_car_color[0x1];
    unsigned char g_gtmain_entry1_grid_slot[0x5];
    int g_gtmain_entry1_model_ptr;
    unsigned char bss_padding_18[0x178];
    unsigned char g_gtmain_champ_points[0x10];
    char g_gtmain_car_slots[0x1c];
    unsigned char g_gtmain_car0_slot_pad[0x4];
    int g_gtmain_car0_finish_time;
    unsigned short g_gtmain_car0_finish_place;
    unsigned char bss_padding_19[0x2];
    char g_gtmain_car0_phys_state[0x38];
    short g_gtmain_car0_lap_count;
    unsigned char bss_padding_20[0x776];
    int g_gtmain_car0_odometer;
    unsigned char bss_padding_21[0xd8];
    unsigned char g_gtmain_car0_pose[0x68];
    int g_gtmain_car0_model_id;
    void *g_gtmain_car0_model_ptr;
    unsigned char bss_padding_22[0x42c];
    unsigned char g_gtmain_car_slots_tail_bss[0x41f0];
    char g_gtmain_player_car_records[0x5a];
    short g_gtmain_car0_wear_factor;
    unsigned char bss_padding_23[0x1];
    unsigned char g_gtmain_car0_trans_mode;
    unsigned char bss_padding_24[0x2];
    char g_gtmain_p2_car_record[0x60];
    char g_gtmain_car_specs[0x182];
    char g_gtmain_car1_spec[0x78e];
    char g_gtmain_event_setup_backup[0x46];
    short g_gtmain_active_car_count;
    int g_gtmain_track_nodes_ptr;
    int g_gtmain_course_ai_lines_ptr;
    void *g_gtmain_course_data_ptr;
    int g_gtmain_arcade_target_time;
    unsigned char bss_padding_25[0x8];
    char g_gtmain_p1_pad_state[0x6];
    unsigned short g_gtmain_p1_pad_held;
    int g_gtmain_p1_pad_pressed;
    unsigned char bss_padding_26[0x54];
    char g_gtmain_aux_pad_state[0x60];
    char g_gtmain_p2_pad_state[0x60];
    char g_gtmain_license_title_buf[0x20];
    char g_gtmain_loc_string_block[0xa];
    unsigned char k_gtos_mc_title_save_replay_jp[0x14];
    unsigned char k_gtmain_mc_delete_replay_title[0x12];
    unsigned char k_gtmain_mc_edit_replay_title[0x19];
    unsigned char k_gtos_mc_title_load_replay_jp[0x10];
    unsigned char k_gtos_mc_title_load_ghost_jp[0x1a];
    char g_gtmain_eu_mc_opt0_choice_a[0xd];
    char g_gtmain_eu_mc_opt0_choice_b[0xd];
    char g_gtmain_eu_mc_opt1_choice_a[0xe];
    char g_gtmain_eu_mc_opt1_choice_b[0x8];
    char g_gtmain_eu_mc_opt2_choice_a[0x4];
    char g_gtmain_eu_mc_opt3_choice_b[0x4c];
    char g_gtmain_eu_mc_prompt0_line_a[0x15];
    char g_gtmain_eu_mc_prompt0_line_b[0x15];
    char g_gtmain_eu_mc_str_choose_other_slot[0xe7];
    char g_gtmain_eu_mc_str_format[0x102];
    char g_gtmain_eu_mc_str_save_again[0x17];
    char g_gtmain_eu_mc_str_cancel[0x1d];
    char g_gtmain_eu_mc_str_load[0x12f];
    char g_gtmain_eu_mc_str_load_again[0x5f];
    char g_gtmain_eu_mc_str_complete[0x9a];
    char g_gtmain_eu_mc_str_try_again[0x77];
    char g_gtmain_eu_mc_str_overwrite[0x89];
    unsigned char g_gtmain_eu_str_end_menu_base[0x61];
    char g_gtmain_str_results_title[0x22];
    char g_gtmain_str_enter_your_name[0x16];
    char g_gtmain_str_total_time[0x1e];
    char g_gtmain_eu_str_lap_caption[0x11];
    char g_gtmain_eu_str_new_record_caption[0x6a];
    char g_gtmain_str_menu_start[0x41];
    char g_gtmain_str_menu_records[0x60];
    char g_rpl_lbl_4[0x3b];
    char g_gtmain_str_no_entry[0x9c];
    char g_gtmain_eu_str_press_any_button[0x19];
    char g_gtmain_str_congratulations[0xdc];
    char g_gtmain_str_total_credits[0xf];
    char g_gtmain_str_pole_position[0x45];
    char g_gtmain_eu_str_challenge_400m[0x13];
    char g_gtmain_eu_str_challenge_1000m[0x14];
    char g_gtmain_eu_str_challenge_max_speed[0xaa];
    char g_gtmain_fmt_speed_kmh[0x64];
    char g_gtmain_str_start_qualify_prompt[0x94];
    char g_gtmain_unit_power_ps[0xe];
    char g_gtmain_unit_rpm_upper[0x53];
    unsigned char k_gtmain_mc_files_free_fmt[0x122];
    char k_gt_tune_group_suspension[0xc];
    char k_gt_tune_group_engine[0x15];
    char k_gt_tune_group_drivetrain[0x10];
    char k_gt_tune_group_aspiration[0xbe];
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
    char k_gt_tune_lbl_intercooler[0x14];
    char g_gtmain_str_ordinal_1st_base[0x4];
    char g_gear_label_1[0x4];
    char g_gear_label_2[0x4];
    char g_gear_label_3[0x4];
    char g_gear_label_4[0x4];
    char g_gear_label_5[0x4];
    char g_gear_label_6[0x15];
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
    char k_gtmain_replay_list_str_ok[0x8];
    char k_gtmain_replay_str_time_attack[0x14];
    char k_gtmain_replay_str_0_400m[0x6];
    char k_gtmain_replay_str_0_1000m[0x7];
    char k_gtmain_replay_str_max_speed[0x24];
    char k_gtmain_replay_str_test_course[0x13];
    char k_gtmain_replay_str_license[0x9];
    char k_gtmain_replay_fmt_license_b[0xe];
    char k_gtmain_replay_fmt_license_a[0xe];
    char k_gtmain_replay_fmt_license_ia[0xf];
    unsigned char k_gtmain_mc_other_car_file_txt[0x25];
    unsigned char k_gtmain_mc_missing_parts_txt[0x1c];
    unsigned char k_gtmain_mc_can_load_txt[0x14];
    char k_gtmain_eu_mc_overwrite_txt[0xf];
    char k_gtmain_eu_mc_cancel_txt[0x8];
    char k_gtmain_eu_mc_new_file_txt[0x14];
    char g_mc_act_8[0xa];
    char g_mc_act_1[0xa];
    char g_mc_act_2[0xf];
    char g_mc_act_4[0x22];
    char g_mc_act_3[0x12];
    char g_mc_act_5[0x27];
    unsigned char g_gtmain_eu_mc_replay_blocks_hdr[0x3d];
    char k_gtos_replay_delete_prompt[0x3b];
    unsigned char g_gtmain_str_mc_need_sector_fmt[0x1a];
    unsigned char g_gtmain_str_mc_sector_free_fmt[0x27];
    char k_gtmain_replay_str_sector_unit[0x8];
    unsigned char k_gtmain_mc_slot_number_fmt[0x7];
    char g_gtmain_str_cup_spot_race[0x12];
    char g_gtmain_str_cup_sunday[0xc];
    char g_gtmain_str_cup_clubman[0xd];
    char g_gtmain_str_cup_gt[0x8];
    char g_gtmain_str_cup_gt_i[0xa];
    char g_gtmain_str_cup_normal_car[0x10];
    char g_gtmain_str_cup_tuned_car[0x15];
    char g_gtmain_str_cup_light_weight[0xe];
    char g_gtmain_str_cup_ff[0x8];
    char g_gtmain_str_cup_fr[0x8];
    char g_gtmain_str_cup_4wd[0xa];
    char g_gtmain_str_cup_mega[0xa];
    char g_gtmain_str_cup_jp_vs_us[0x14];
    char g_gtmain_str_cup_jp_vs_uk[0x13];
    char g_gtmain_str_cup_us_vs_uk[0xe];
    char g_gtmain_str_cup_g_valley_300[0x10];
    char g_gtmain_str_cup_all_night_1[0xe];
    char g_gtmain_str_cup_all_night_2[0xf];
    char g_gtmain_str_menu_ghost[0x13];
    char g_gtmain_eu_hud_locale_text_bank[0x3b];
    char k_gtmain_hud_at_label[0x30];
    char g_gtmain_str_pause_continue[0xa];
    char g_gtmain_str_hud_fastest_lap[0x60];
    char g_gtmain_str_pause_ghost[0x3f];
    char g_gtmain_eu_str_goal_time[0xa];
    char k_gtmain_hud_lap_label[0x7];
    char g_gtmain_str_hud_lap_time[0x11];
    char g_gtmain_str_license_prefix[0x9];
    char g_gtmain_jp_license_exam_label[0x15];
    char g_gtmain_eu_str_loading[0x15];
    char k_gtmain_hud_mt_label[0x30];
    unsigned char g_gtmain_hud_pause_str_pad[0xa];
    char g_gtmain_str_pause_pit_in[0x5a];
    char g_gtmain_eu_str_hud_replay[0x2d];
    char g_gtmain_str_pause_skip_qualify[0x24];
    char g_gtmain_str_pause_start_finals[0x11];
    char g_gtmain_str_pause_start_qualify[0x16];
    char session_text[0x58];
    char g_gtmain_str_hud_total_record[0xe];
    char total_time_label[0x75];
    short g_gtmain_session_max_speed;
    unsigned char bss_padding_27[0x2];
    int g_gtmain_p1_battle_finish_time;
    int g_gtmain_best_lap_record_ms;
    int g_gtmain_best_total_record_ms;
    char g_gtmain_dist_checkpoint_times[0x14];
    int g_gtmain_p2_battle_finish_time;
    unsigned char bss_padding_28[0x8];
    unsigned char g_gtmain_lap_times_ms[0x190];
    unsigned char g_gtmain_new_best_lap_flag[0x1];
    unsigned char g_gtmain_new_total_record_flag[0x3];
    int total_time_ms;
    unsigned char g_gtos_active_menu_ctx[0x8];
    char g_gtmain_menu_root_ctx[0x100];
    int g_gtmain_pit_dialog_open_flag;
    unsigned char bss_padding_29[0x6];
    unsigned char g_gtmain_pit_dialog_width[0x2];
    unsigned char g_gtmain_pit_dialog_height[0x2];
    unsigned char g_gtmain_pit_dialog_margin_y[0x2];
    unsigned char g_gtmain_pit_dialog_row_step[0x2];
    unsigned char g_gtmain_pit_dialog_scroll_pos[0xe];
    char g_gtmain_pitmenu_locale_text_bank[0x79];
    char g_gtmain_str_tune_change_parts_title[0x8c];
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
    unsigned char k_gtmain_mc_delete_setting_title[0x17];
    unsigned char k_gtmain_mc_save_setting_title[0x18];
    char k_gtmain_mc_load_setting_title[0x2d];
    char k_gt_tune_desc_default_parts[0x124];
    char g_gtmain_eu_str_change_parts_help[0x1f];
    char g_gtmain_eu_str_tune_setup_help[0x115];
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
    char k_gt_tune_desc_intercooler_high_cap[0x24];
    int g_gtmain_tune_active_part_id;
    int g_gtmain_pit_menu_status;
    unsigned char bss_padding_30[0x8];
    void *g_gtos_replay_card_buf_ptr;
    void *g_gtos_replay_header_ptr;
    unsigned char bss_padding_31[0x8];
    char g_gtmain_kb_text_buffer[0x20];
    char g_gtmain_tune_car_spec_ptr[0x4];
    int g_gtmain_eu_current_car_ptr;
    int g_gtmain_eu_owned_parts_ptr;
    unsigned char g_gtmain_eu_default_parts_buf;
    unsigned char g_gtmain_tune_group1_mask;
    unsigned char g_gtmain_tune_group2_mask;
    unsigned char g_gtmain_tune_group3_mask;
    unsigned char g_gtmain_tuning_active_flag;
    unsigned char bss_padding_32[0x72];
    char g_rpl_title[0xe];
    unsigned char g_rpl_lbl_3[0x53];
    unsigned char g_rpl_lbl_0[0x16];
    unsigned char g_rpl_lbl_1[0x20];
    unsigned char g_rpl_lbl_2[0x18];
    unsigned char g_rpl_desc_0[0x14];
    unsigned char g_rpl_desc_1[0x1e];
    unsigned char g_rpl_desc_2[0x1e];
    char g_rpl_desc_4[0x7];
    unsigned char g_rpl_desc_3[0x92b];
    int g_gtmain_phys_dt_fixed;
    int frame_rate;
    void *g_gtmain_course_line_tbl_ptr;
    unsigned char g_gtmain_race_ctrl_state[0x10];
    unsigned char g_gtmain_aero_drag_curve[0x10];
    int g_gtmain_coll_buf_idx;
    unsigned char bss_padding_33[0xc];
    char g_gtmain_coll_contact_edge[0x20];
    char g_gtmain_coll_contact_face[0x20];
    unsigned char g_gtmain_coll_local_corners[0x780];
    char g_gtmain_coll_corner_valid[0xf0];
    unsigned char g_gtmain_coll_toi_frac[0x40];
    char g_gtmain_cars_by_rank[0x8];
    int g_gtmain_prim_buf_size;
    int g_gtos_gpu_pkt_ptr;
    int g_gtmain_prim_buf_end;
    unsigned char bss_padding_34[0x4];
    char g_gtmain_prim_buf_bases[0x8];
    int g_gtmain_prim_buf_idx;
    unsigned char bss_padding_35[0xc];
    unsigned char g_gtmain_disp_state[0xf8];
    int g_gtmain_back_buffer_idx;
    int g_gtmain_active_draw_buf_idx;
    int g_gtmain_disp_mask_state;
    int g_gtmain_video_rate_div;
    unsigned char bss_padding_36[0x8];
    char g_gtmain_camera_view_basis[0xf0];
    char g_gtmain_font_state[0x8];
    unsigned short g_gtmain_font_base_tpage;
    unsigned char bss_padding_37[0x2];
    unsigned char g_gtmain_font_color_cmd[0x2];
    char g_gtmain_font_color_hi_bytes[0x1];
    unsigned char g_gtmain_font_gpu_code[0x1];
    short g_gtmain_font_cursor_xy;
    short g_gtmain_font_cursor_y;
    int g_gtmain_font_ot_ptr;
    unsigned char g_gtmain_font_active_tpage[0x4];
    short g_gtmain_font_pen_x;
    unsigned char g_gtmain_eu_font_glyph_spacing[0x2];
    int g_gtmain_loop_vsync_cb;
    int g_gtmain_loop_total_ticks;
    unsigned char g_gtmain_eu_loop_scene_desc[0x4];
    int g_gtmain_loop_frame_ticks;
    int g_gtmain_xa_cur_sector;
    int g_gtmain_xa_sector_mask;
    int g_gtmain_xa_start_sector;
    int g_gtmain_xa_end_sector;
    unsigned char g_gtmain_xa_cd_mode;
    unsigned char bss_padding_38[0x7];
    int g_gtmain_cd_last_cmd_param;
    int g_gtmain_cd_last_cmd_code;
    int g_gtmain_cd_last_status;
    unsigned char bss_padding_39[0x4];
    short g_gtmain_car_loader_tex_limit;
    short g_gtmain_car_loader_pal_limit;
    void *g_gtmain_car_loader_tex_slots;
    int g_gtmain_car_loader_entry_id;
    int g_gtmain_car_loader_file_id;
    char g_gtmain_car_loader_offset[0x4];
    void *g_gtmain_car_loader_pal_slots;
    unsigned char g_gtmain_ot_pool_state[0x20];
    unsigned char g_gtmain_cd_toc_table[0xd0];
    char g_gtmain_iso_sector_buf[0x800];
    char g_gtmain_iso_path_buf[0x7c];
    int g_gtmain_cd_read_rem_bytes;
    int g_gtmain_cd_read_lba;
    int g_gtmain_cd_read_dst_ptr;
    unsigned char bss_padding_40[0x8];
    unsigned char g_gtmain_mc_event_handles[0x20];
    int g_gtmain_mc_done_callback;
    unsigned char bss_padding_41[0x4];
    int g_gtmain_vsync_tick_count;
    int g_gtmain_vsync_aux_counter;
    char g_gtmain_pad_driver_state[0x60];
    char g_gtmain_pad_dma_buf[0x80];
    char g_gtmain_pad_snapshot_buf[0x80];
    union GtmainSystemDatSlot system_dat_buf;
    unsigned char sdk_startTime[0x4];
    unsigned char sdk_waitTime[0xc];
    char g_gtmain_runtime_lang_cfg[0x3d];
    unsigned char g_gtmain_eu_language_index[0x3];
    char g_gtmain_save_data_buf[0x4];
    int g_gtmain_player_credits;
    int g_gtmain_game_day_counter;
    unsigned char g_gtmain_garage_header[0xc];
    unsigned char g_gtmain_garage_record_store[0x2714];
    char g_gtmain_owned_parts_table[0x428];
    unsigned char g_gtmain_license_progress[0x18];
    char g_gtmain_license_record_names[0x2a18];
    char g_gtmain_course_time_records_primary[0x498];
    char g_gtmain_course_time_records_secondary[0x150];
    unsigned char speed_test_400m_records[0x230];
    unsigned char speed_test_1000m_records[0x230];
    unsigned char speed_test_max_speed_records[0x230];
    char g_gtmain_arcade_records_bss[0x140];
    char g_gtmain_arcade_time_attack_rankings[0x5a0];
    char g_gtmain_sim_time_attack_rankings[0x23c];
    int g_gtmain_session_camera_setting;
    unsigned char g_gtmain_hud_minimap_hide_flag[0x1];
    unsigned char g_gtmain_default_camera_preset[0x1];
    unsigned char g_gtmain_driving_option_flag[0x5];
    unsigned char g_gtmain_eu_speed_unit_flag;
    unsigned char g_gtmain_ghost_visibility_flag;
    unsigned char bss_padding_42[0x1];
    unsigned char g_gtmain_vibration_disable_flag[0x1];
    unsigned char g_gtmain_bgm_music_setting;
    unsigned char g_gtmain_sfx_volume_setting;
    unsigned char bss_padding_43[0x2];
    unsigned char g_gtmain_arcade_2p_lap_index;
    unsigned char g_gtmain_arcade_replay_tag[0xa];
    unsigned char g_gtmain_sim_2p_lap_index;
    unsigned char bss_padding_44[0x1];
    unsigned char g_gtmain_sim_replay_tag[0xa];
    char g_gtmain_p1_controller_config[0x29];
    char g_gtmain_p2_controller_config[0x39];
    int g_gtmain_save_data_checksum;
    unsigned char bss_padding_45[0xc];
    char g_gtmain_session_settings[0x1];
    unsigned char g_gtmain_active_event_kind;
    unsigned char g_gtmain_active_stage_phase[0x2];
    unsigned char g_gtmain_active_series_or_license_class;
    unsigned char g_gtmain_active_round_or_license_test;
    short g_gtmain_player_car_entry;
    unsigned char g_gtmain_player_car_color;
    unsigned char g_gtmain_player_car_option_b3;
    unsigned char g_gtmain_player_car_option_b4;
    unsigned char g_gtmain_player_car_option_b5;
    unsigned char bss_padding_46[0x5a];
    char g_gtmain_p2_car_entry[0x66];
    char g_gtmain_race_bgm_shuffle_bag[0x20];
    int g_gtmain_replay_primary_buf;
    char g_gtmain_replay_primary_lap_times[0x190];
    unsigned short g_gtmain_replay_primary_course_id;
    unsigned char bss_padding_47[0xa];
    unsigned short g_gtmain_replay_primary_car_id;
    unsigned char bss_padding_48[0x5f];
    unsigned char g_gtmain_replay_primary_physics_opt[0x63];
    unsigned char g_gtmain_replay_primary_series_class;
    unsigned char g_gtmain_replay_primary_test_subindex;
    unsigned char bss_padding_49[0xca];
    unsigned char g_gtmain_replay_primary_session_cat;
    unsigned char g_gtmain_replay_primary_event_kind;
    unsigned char g_gtmain_replay_primary_stage_subkind;
    unsigned char bss_padding_50[0x2];
    char g_gtmain_replay_primary_spec_param;
    unsigned char bss_padding_51[0x6];
    char g_gtmain_replay_primary_input_stream[0x2018];
    char g_gtmain_replay_ghost_buf[0x1a0];
    int g_gtmain_replay_ghost_car_flags;
    char g_gtmain_replay_ghost_car_spec[0x18c];
    char g_gtmain_replay_ghost_header_tail[0x6];
    unsigned char g_gtmain_replay_ghost_valid_count;
    unsigned char bss_padding_52[0x5];
    char g_gtmain_replay_ghost_input_stream[0x2018];
    char g_gtmain_player_name_entry_buf[0x54];
    char g_gtmain_eu_sky_resource_buf[0x7000];
    char g_gtos_eu_shared_scratch_buf[0xe];
    unsigned char g_gtmain_car_param_db_count_base[0x2];
    unsigned char g_gtmain_car_param_db_section_offsets[0x8];
    unsigned char g_gtmain_car_param_db_payload_base[0x117e8];
    char g_gtmain_mc_replay_block_map[0x200];
    char g_gtmain_mc_replay_contents_buf[0x9c600];
    char g_gtmain_car_staging_buf_0[0x6000];
    char g_gtmain_car_staging_buf_1[0x6000];
    char g_gtmain_car_staging_buf_2[0xc000];
    char g_gtmain_eu_license_desc_table[0x1];
    char g_gtmain_license_desc_text_base[0xf];
    unsigned char g_gtmain_license_desc_a_offsets[0x10];
    unsigned char g_gtmain_license_desc_ia_offsets[0xbfe0];
    union GtmainRenderArena render_arena;
    char g_gtos_mc_save_area[0x4];
    int g_gtmain_time_records_table_ptr;
    unsigned char bss_padding_53[0x4];
    unsigned char g_gtmain_result_lap_pad_0[0x2];
    signed char g_gtmain_eu_result_lap_color_index;
    unsigned char bss_padding_54[0x19];
    unsigned char g_gtmain_result_lap_pad_1[0x4];
    unsigned char g_gtmain_result_lap_pad_2[0x1c];
    unsigned char g_gtmain_prize_credit_color_index;
    unsigned char bss_padding_55[0x3fb7];
    char g_gtmain_license_result_tim_buf[0xe];
    unsigned char g_gtmain_prize_tim_frame_count[0x4722];
    char g_gtmain_race_prim_pool_1[0x168d0];
    char g_gtos_mc_op_ctx[0x8];
    unsigned char g_gtmain_mc_file_category[0x1];
    unsigned char g_gtmain_mc_load_mode_flag[0x49];
    short s_g_gtmain_mc_replay_size_field_work;
    unsigned char bss_padding_56[0x4];
    char g_gtmain_mc_replay_submode;
    char g_gtmain_mc_replay_session_cat;
    unsigned char bss_padding_57[0x1];
    char g_gtmain_mc_replay_course_id;
    unsigned char bss_padding_58[0x4];
    int gt_g_gtmain_mc_replay_total_time;
    char g_gtmain_mc_replay_event_kind;
    char g_gtmain_mc_choice_allow_cancel;
    unsigned char bss_padding_59[0x446];
    int g_gtmain_mc_screen_draw_cb;
    unsigned char bss_padding_60[0xb50];
    char g_gtmain_quick_menu_state[0x2];
    short g_gtmain_quick_menu_car_yaw;
    signed char g_gtmain_license_award_status;
    unsigned char bss_padding_61[0x2];
    signed char g_gtmain_license_current_test_idx;
    unsigned char bss_padding_62[0x3];
    signed char g_gtmain_license_next_test_idx;
    signed char g_gtmain_license_unlocked_count;
    signed char g_gtmain_quick_menu_show_car_flag;
    unsigned char g_gtmain_quick_menu_next_session_flag[0x1];
    char g_gtmain_quick_menu_kind;
    char g_gtmain_records_selected_course;
    unsigned char bss_padding_63[0x1b];
    unsigned char g_gtmain_title_anim_blink_parity;
    unsigned char bss_padding_64[0x1];
    short g_gtmain_title_anim_countdown;
    unsigned char bss_padding_65[0xc4];
    unsigned char g_gtmain_license_records_group_ptr[0xf0c];
    char g_gtmain_shared_kanji_cache[0x830];
    unsigned char g_gtmain_shared_kanji_cache_end[0x6f04];
    unsigned char crt_ctor_list__[0x8];
    unsigned char sdk_ctor_padding[0x4];
    unsigned char crt_dtor_list__[0x4];
    unsigned char StMode[0x4];
};
BSS_ASSERT(sizeof(struct GtmainHiBssEu) == 0x1455e8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, gpu_queue) == 0x4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, spu_rq) == 0x184);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_car_slots_tail_bss) == 0x1464);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, system_dat_buf) == 0xaab4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_garage_record_store) == 0xeb1c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_license_record_names) == 0x11670);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_replay_primary_input_stream) == 0x15ae0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_replay_ghost_input_stream) == 0x17e34);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_eu_sky_resource_buf) == 0x19ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_car_param_db_payload_base) == 0x20eb8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_mc_replay_contents_buf) == 0x328a0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_car_staging_buf_0) == 0xceea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_car_staging_buf_1) == 0xd4ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_car_staging_buf_2) == 0xdaea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_license_desc_ia_offsets) == 0xe6ec0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, render_arena) == 0xf2ea0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_prize_credit_color_index) == 0x11cee8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_prize_tim_frame_count) == 0x120eae);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_race_prim_pool_1) == 0x1255d0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssEu, g_gtmain_shared_kanji_cache_end) == 0x13e6d0);
static struct GtmainHiBssEu s_gtmain_hi_bss;
#else
struct GtmainHiBssJp {
    unsigned char g_crt_main_argc[0x4];
    unsigned char g_crt_main_argv[0x10];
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
    unsigned char g_gtmain_champ_session_flag;
    unsigned char bss_padding_1[0xf];
    unsigned char g_gtmain_ot_node_prio1_overlay[0x18];
    int g_gtmain_ot_cur_prio1_overlay;
    int replay_mode;
    signed char g_gtmain_pit_menu_stage_flag;
    unsigned char bss_padding_2[0x1];
    short start_countdown_frames;
    int g_gtmain_xa_play_loop_flag;
    int frame_rate_mode;
    int g_gtmain_arcade_class_idx;
    unsigned char g_gtmain_ot_node_prio5_world[0x18];
    int g_gtmain_ot_cur_prio5_world;
    char g_gtmain_split_screen_flag;
    unsigned char bss_padding_3[0x7];
    char g_gtmain_p1_controller_port;
    unsigned char bss_padding_4[0x3];
    int g_gtmain_saved_odometer_dist;
    short g_gtmain_race_lap_limit;
    unsigned char g_gtmain_champ_overall_place[0x2];
    unsigned char g_gtmain_ot_node_prio2_hud[0x18];
    int g_gtmain_ot_cur_prio2_hud;
    unsigned char bss_padding_5[0x4];
    unsigned char g_gtmain_ot_node_prio4_mirror[0x18];
    int g_gtmain_ot_cur_prio4_mirror;
    int g_gtmain_pit_menu_variant;
    int next_exe;
    unsigned char g_gtmain_configured_car_count;
    unsigned char bss_padding_6[0x27];
    unsigned char current_course;
    unsigned char g_gtmain_course_ranking_idx;
    unsigned char g_gtmain_default_grid_size[0x1];
    char g_gtmain_race_bgm_track_id;
    unsigned char g_gtmain_session_exit_code;
    unsigned char g_gtmain_active_xa_track_id[0x1];
    signed char g_gtmain_prestart_gear_select;
    unsigned char bss_padding_7[0x1];
    short g_gtmain_player_car_ids;
    short g_gtmain_p2_car_id;
    char g_gtmain_mirror_render_enable;
    char g_gtmain_p2_controller_port;
    unsigned char bss_padding_8[0x6];
    char g_gtmain_player_car_slot_meta[0x2];
    char g_gtmain_player_finish_rank;
    unsigned char bss_padding_9[0x3];
    short g_gtmain_finish_phase;
    char g_gtmain_pause_active;
    char g_gtmain_xa_music_playing;
    short g_gtmain_finish_phase_timer;
    unsigned char bss_padding_10[0x2];
    short start_countdown_seconds;
    unsigned char g_gtmain_ot_node_prio6_bg[0x18];
    int g_gtmain_ot_cur_prio6_bg;
    unsigned char bss_padding_11[0x4];
    void *camera_event;
    unsigned char bss_padding_12[0xc];
    char g_gtmain_p1_camera_state[0xf8];
    int g_gtmain_p1_camera_hud_hide;
    unsigned char bss_padding_13[0x18];
    char g_gtmain_p2_camera_state[0x114];
    int g_gtmain_active_camera_ptr;
    unsigned char bss_padding_14[0x4];
    int g_gtmain_race_rng_seed;
    unsigned char bss_padding_15[0xa];
    unsigned char g_gtmain_ai_car_packed_base[0x2];
    char g_gtmain_ai_car_packed_ids[0x10];
    char g_gtmain_grid_order_map[0x6];
    short g_gtmain_total_entrant_slots;
    unsigned char bss_padding_16[0x8];
    char g_gtmain_race_entries[0x3];
    unsigned char g_gtmain_p1_entry_grid_slot;
    unsigned char g_gtmain_car_image_entries[0x48];
    unsigned char g_gtmain_entry1_car_id[0x2];
    unsigned char g_gtmain_entry1_car_color[0x1];
    unsigned char g_gtmain_entry1_grid_slot[0x5];
    int g_gtmain_entry1_model_ptr;
    unsigned char bss_padding_17[0x178];
    unsigned char g_gtmain_champ_points[0x10];
    char g_gtmain_car_slots[0x1c];
    unsigned char g_gtmain_car0_slot_pad[0x4];
    int g_gtmain_car0_finish_time;
    unsigned short g_gtmain_car0_finish_place;
    unsigned char bss_padding_18[0x2];
    char g_gtmain_car0_phys_state[0x38];
    short g_gtmain_car0_lap_count;
    unsigned char bss_padding_19[0x776];
    int g_gtmain_car0_odometer;
    unsigned char bss_padding_20[0xd8];
    unsigned char g_gtmain_car0_pose[0x68];
    int g_gtmain_car0_model_id;
    void *g_gtmain_car0_model_ptr;
    unsigned char bss_padding_21[0x42c];
    unsigned char g_gtmain_car_slots_tail_bss[0x41f0];
    char g_gtmain_player_car_records[0x5a];
    short g_gtmain_car0_wear_factor;
    unsigned char bss_padding_22[0x1];
    unsigned char g_gtmain_car0_trans_mode;
    unsigned char bss_padding_23[0x2];
    char g_gtmain_p2_car_record[0x60];
    char g_gtmain_car_specs[0x182];
    char g_gtmain_car1_spec[0x78e];
    char g_gtmain_event_setup_backup[0x46];
    short g_gtmain_active_car_count;
    int g_gtmain_track_nodes_ptr;
    int g_gtmain_course_ai_lines_ptr;
    void *g_gtmain_course_data_ptr;
    int g_gtmain_arcade_target_time;
    unsigned char bss_padding_24[0x8];
    char g_gtmain_p1_pad_state[0x6];
    unsigned short g_gtmain_p1_pad_held;
    int g_gtmain_p1_pad_pressed;
    unsigned char bss_padding_25[0x54];
    char g_gtmain_aux_pad_state[0x60];
    char g_gtmain_p2_pad_state[0x60];
    short g_gtmain_session_max_speed;
    unsigned char bss_padding_26[0x2];
    int g_gtmain_p1_battle_finish_time;
    int g_gtmain_best_lap_record_ms;
    int g_gtmain_best_total_record_ms;
    char g_gtmain_dist_checkpoint_times[0x14];
    int g_gtmain_p2_battle_finish_time;
    unsigned char bss_padding_27[0x8];
    unsigned char g_gtmain_lap_times_ms[0x190];
    unsigned char g_gtmain_new_best_lap_flag[0x1];
    unsigned char g_gtmain_new_total_record_flag[0x3];
    int total_time_ms;
    unsigned char g_gtos_active_menu_ctx[0x8];
    char g_gtmain_menu_root_ctx[0x100];
    int g_gtmain_pit_dialog_open_flag;
    unsigned char bss_padding_28[0x6];
    unsigned char g_gtmain_pit_dialog_width[0x2];
    unsigned char g_gtmain_pit_dialog_height[0x2];
    unsigned char g_gtmain_pit_dialog_margin_y[0x2];
    unsigned char g_gtmain_pit_dialog_row_step[0x2];
    unsigned char g_gtmain_pit_dialog_scroll_pos[0x2];
    short g_gtmain_ui_font_clut_id;
    unsigned char g_gtmain_pit_font_clut_b[0x2];
    int g_gtmain_tune_active_part_id;
    int g_gtmain_pit_menu_status;
    void *g_gtos_replay_header_ptr;
    void *g_gtos_replay_card_buf_ptr;
    unsigned char bss_padding_29[0x8];
    char g_gtmain_kb_text_buffer[0x20];
    char g_gtmain_tune_car_spec_ptr[0x4];
    int g_gtos_current_car_setting_ptr;
    int g_gtmain_jp_owned_parts_ptr;
    unsigned char g_gtos_default_part_mask_0;
    unsigned char g_gtmain_tune_group1_mask;
    unsigned char g_gtmain_tune_group2_mask;
    unsigned char g_gtmain_tune_group3_mask;
    unsigned char g_gtmain_tuning_active_flag;
    unsigned char bss_padding_30[0x7f];
    unsigned char g_gtmain_jp_arcade_card_0[0x10];
    unsigned char g_gtmain_jp_arcade_card_1[0x10];
    char g_gtmain_jp_arcade_card_2[0xa4];
    int g_gtmain_phys_dt_fixed;
    int frame_rate;
    void *g_gtmain_course_line_tbl_ptr;
    unsigned char g_gtmain_race_ctrl_state[0x10];
    unsigned char g_gtmain_aero_drag_curve[0x10];
    int g_gtmain_coll_buf_idx;
    unsigned char bss_padding_31[0xc];
    char g_gtmain_coll_contact_edge[0x20];
    char g_gtmain_coll_contact_face[0x20];
    unsigned char g_gtmain_coll_local_corners[0x780];
    char g_gtmain_coll_corner_valid[0xf0];
    unsigned char g_gtmain_coll_toi_frac[0x40];
    char g_gtmain_cars_by_rank[0x8];
    int g_gtmain_prim_buf_size;
    int g_gtos_gpu_pkt_ptr;
    int g_gtmain_prim_buf_end;
    unsigned char bss_padding_32[0x4];
    char g_gtmain_prim_buf_bases[0x8];
    int g_gtmain_prim_buf_idx;
    unsigned char bss_padding_33[0xc];
    unsigned char g_gtmain_disp_state[0xf8];
    int g_gtmain_back_buffer_idx;
    int g_gtmain_active_draw_buf_idx;
    int g_gtmain_disp_mask_state;
    int g_gtmain_video_rate_div;
    unsigned char bss_padding_34[0x8];
    char g_gtmain_camera_view_basis[0xf0];
    char g_gtmain_font_state[0x8];
    unsigned short g_gtmain_font_base_tpage;
    unsigned char bss_padding_35[0x2];
    unsigned char g_gtmain_font_color_cmd[0x2];
    char g_gtmain_font_color_hi_bytes[0x1];
    unsigned char g_gtmain_font_gpu_code[0x1];
    short g_gtmain_font_cursor_xy;
    short g_gtmain_font_cursor_y;
    int g_gtmain_font_ot_ptr;
    unsigned char g_gtmain_font_active_tpage[0x4];
    short g_gtmain_font_pen_x;
    unsigned char g_gtmain_font_glyph_width[0x2];
    int g_gtmain_xa_cur_sector;
    int g_gtmain_xa_sector_mask;
    int g_gtmain_xa_start_sector;
    int g_gtmain_xa_end_sector;
    unsigned char g_gtmain_xa_cd_mode;
    unsigned char bss_padding_36[0x7];
    int g_gtmain_cd_last_cmd_param;
    int g_gtmain_cd_last_cmd_code;
    int g_gtmain_cd_last_status;
    unsigned char bss_padding_37[0x4];
    int g_gtmain_loop_vsync_cb;
    int g_gtmain_loop_total_ticks;
    int g_gtmain_active_loop_desc;
    int g_gtmain_loop_frame_ticks;
    short g_gtmain_car_loader_tex_limit;
    short g_gtmain_car_loader_pal_limit;
    void *g_gtmain_car_loader_tex_slots;
    int g_gtmain_car_loader_entry_id;
    int g_gtmain_car_loader_file_id;
    char g_gtmain_car_loader_offset[0x4];
    void *g_gtmain_car_loader_pal_slots;
    unsigned char g_gtmain_ot_pool_state[0x20];
    unsigned char g_gtmain_cd_toc_table[0xd0];
    char g_gtmain_iso_sector_buf[0x800];
    char g_gtmain_iso_path_buf[0x7c];
    int g_gtmain_cd_read_rem_bytes;
    int g_gtmain_cd_read_lba;
    int g_gtmain_cd_read_dst_ptr;
    unsigned char bss_padding_38[0x8];
    unsigned char g_gtmain_mc_event_handles[0x20];
    int g_gtmain_mc_done_callback;
    unsigned char bss_padding_39[0x4];
    int g_gtmain_vsync_tick_count;
    int g_gtmain_vsync_aux_counter;
    char g_gtmain_pad_driver_state[0x60];
    char g_gtmain_pad_dma_buf[0x80];
    char g_gtmain_pad_snapshot_buf[0x80];
    union GtmainSystemDatSlot system_dat_buf;
    unsigned char sdk_padFuncIntGun[0x4];
    unsigned char sdk_padFuncSetGunPort[0x4];
    unsigned char sdk_padFuncGetGunPos[0x8];
    char g_gtmain_runtime_lang_cfg[0x40];
    char g_gtmain_save_data_buf[0x4];
    int g_gtmain_player_credits;
    int g_gtmain_game_day_counter;
    unsigned char g_gtmain_garage_header[0xc];
    unsigned char g_gtmain_garage_record_store[0x2714];
    char g_gtmain_owned_parts_table[0x428];
    unsigned char g_gtmain_license_progress[0x18];
    char g_gtmain_license_record_names[0x2a18];
    char g_gtmain_course_time_records_primary[0x498];
    char g_gtmain_course_time_records_secondary[0x150];
    unsigned char speed_test_400m_records[0x230];
    unsigned char speed_test_1000m_records[0x230];
    unsigned char speed_test_max_speed_records[0x230];
    char g_gtmain_arcade_records_bss[0x140];
    char g_gtmain_arcade_time_attack_rankings[0x5a0];
    char g_gtmain_sim_time_attack_rankings[0x23c];
    int g_gtmain_session_camera_setting;
    unsigned char g_gtmain_hud_minimap_hide_flag[0x1];
    unsigned char g_gtmain_default_camera_preset[0x1];
    unsigned char g_gtmain_driving_option_flag[0x6];
    unsigned char g_gtmain_vibration_disable_flag[0x1];
    unsigned char g_gtmain_bgm_music_setting;
    unsigned char g_gtmain_sfx_volume_setting;
    unsigned char bss_padding_40[0x2];
    unsigned char g_gtmain_arcade_2p_lap_index;
    unsigned char g_gtmain_arcade_replay_tag[0xa];
    unsigned char g_gtmain_sim_2p_lap_index;
    unsigned char bss_padding_41[0x1];
    unsigned char g_gtmain_sim_replay_tag[0xa];
    char g_gtmain_p1_controller_config[0x29];
    char g_gtmain_p2_controller_config[0x3b];
    int g_gtmain_save_data_checksum;
    unsigned char bss_padding_42[0xc];
    char g_gtmain_session_settings[0x1];
    unsigned char g_gtmain_active_event_kind;
    unsigned char g_gtmain_active_stage_phase[0x2];
    unsigned char g_gtmain_active_series_or_license_class;
    unsigned char g_gtmain_active_round_or_license_test;
    short g_gtmain_player_car_entry;
    unsigned char g_gtmain_player_car_color;
    unsigned char g_gtmain_player_car_option_b3;
    unsigned char g_gtmain_player_car_option_b4;
    unsigned char g_gtmain_player_car_option_b5;
    unsigned char bss_padding_43[0x5a];
    char g_gtmain_p2_car_entry[0x60];
    char g_gtmain_race_bgm_shuffle_bag[0x10];
    char g_gtmain_replay_bgm_shuffle_bag[0x12];
    int g_gtmain_replay_primary_buf;
    char g_gtmain_replay_primary_lap_times[0x190];
    unsigned short g_gtmain_replay_primary_course_id;
    unsigned char bss_padding_44[0xa];
    unsigned short g_gtmain_replay_primary_car_id;
    unsigned char bss_padding_45[0x5f];
    unsigned char g_gtmain_replay_primary_physics_opt[0x63];
    unsigned char g_gtmain_replay_primary_series_class;
    unsigned char g_gtmain_replay_primary_test_subindex;
    unsigned char bss_padding_46[0xca];
    unsigned char g_gtmain_replay_primary_session_cat;
    unsigned char g_gtmain_replay_primary_event_kind;
    unsigned char g_gtmain_replay_primary_stage_subkind;
    unsigned char bss_padding_47[0x2];
    char g_gtmain_replay_primary_spec_param;
    unsigned char bss_padding_48[0x6];
    char g_gtmain_replay_primary_input_stream[0x2018];
    char g_gtmain_replay_ghost_buf[0x1a0];
    int g_gtmain_replay_ghost_car_flags;
    char g_gtmain_replay_ghost_car_spec[0x18c];
    char g_gtmain_replay_ghost_header_tail[0x6];
    unsigned char g_gtmain_replay_ghost_valid_count;
    unsigned char bss_padding_49[0x5];
    char g_gtmain_replay_ghost_input_stream[0x2018];
    char g_gtmain_player_name_entry_buf[0x54];
    char g_gtmain_jp_sky_resource_buf[0x6000];
    char g_gtos_jp_shared_scratch_buf[0xe];
    unsigned char g_gtmain_car_param_db_count_base[0x2];
    unsigned char g_gtmain_car_param_db_section_offsets[0x8];
    unsigned char g_gtmain_car_param_db_payload_base[0x117e8];
    char g_gtmain_mc_replay_block_map[0x200];
    char g_gtmain_mc_replay_contents_buf[0x9f600];
    char g_gtmain_car_staging_buf_0[0x6000];
    char g_gtmain_car_staging_buf_1[0x6000];
    char g_gtmain_car_staging_buf_2[0x12000];
    unsigned char g_gtmain_text_glyph_cache[0x6000];
    union GtmainRenderArena render_arena;
    char g_gtos_mc_save_area[0x4];
    int g_gtmain_time_records_table_ptr;
    unsigned char bss_padding_50[0x4];
    unsigned char g_gtmain_result_lap_pad_0[0x2];
    signed char g_gtmain_result_lap_color_index;
    unsigned char bss_padding_51[0x19];
    unsigned char g_gtmain_result_lap_pad_1[0x4];
    unsigned char g_gtmain_result_lap_pad_2[0x1c];
    unsigned char g_gtmain_prize_credit_color_index;
    unsigned char bss_padding_52[0x3fb7];
    char g_gtmain_license_result_tim_buf[0xe];
    unsigned char g_gtmain_prize_tim_frame_count[0x4722];
    char g_gtmain_race_prim_pool_1[0x168d0];
    char g_gtos_mc_op_ctx[0x8];
    unsigned char g_gtmain_mc_file_category[0x1];
    unsigned char g_gtmain_mc_load_mode_flag[0x49];
    short s_g_gtmain_mc_replay_size_field_work;
    unsigned char bss_padding_53[0x4];
    char g_gtmain_mc_replay_submode;
    char g_gtmain_mc_replay_session_cat;
    char g_gtmain_mc_replay_subindex;
    char g_gtmain_mc_replay_course_id;
    short g_gtmain_mc_replay_car_id;
    unsigned char bss_padding_54[0x2];
    int gt_g_gtmain_mc_replay_total_time;
    char g_gtmain_mc_replay_event_kind;
    char g_gtmain_mc_choice_allow_cancel;
    unsigned char bss_padding_55[0x446];
    int g_gtmain_mc_screen_draw_cb;
    unsigned char bss_padding_56[0xb50];
    char g_gtmain_quick_menu_state[0x2];
    short g_gtmain_quick_menu_car_yaw;
    unsigned char bss_padding_57[0x3];
    signed char g_gtmain_license_current_test_idx;
    unsigned char bss_padding_58[0x3];
    signed char g_gtmain_license_next_test_idx;
    signed char g_gtmain_license_unlocked_count;
    signed char g_gtmain_quick_menu_show_car_flag;
    unsigned char g_gtmain_quick_menu_next_session_flag[0x1];
    char g_gtmain_quick_menu_kind;
    char g_gtmain_records_selected_course;
    unsigned char bss_padding_59[0x1b];
    unsigned char g_gtmain_title_anim_blink_parity;
    unsigned char bss_padding_60[0x1];
    short g_gtmain_title_anim_countdown;
    unsigned char bss_padding_61[0xc4];
    unsigned char g_gtmain_license_records_group_ptr[0xf0c];
    char g_gtmain_shared_kanji_cache[0x830];
    unsigned char g_gtmain_shared_kanji_cache_end[0x6f00];
    unsigned char crt_ctor_list__[0x8];
    unsigned char sdk_ctor_padding[0x4];
    unsigned char crt_dtor_list__[0x4];
};
BSS_ASSERT(sizeof(struct GtmainHiBssJp) == 0x14484c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_crt_main_argc) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, gpu_queue) == 0x24);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, spu_rq) == 0x1b4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_car_slots_tail_bss) == 0x1494);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, system_dat_buf) == 0x7d24);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_garage_record_store) == 0xbd8c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_license_record_names) == 0xe8e0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_replay_primary_input_stream) == 0x12d4c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_replay_ghost_input_stream) == 0x150a0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_jp_sky_resource_buf) == 0x1710c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_car_param_db_payload_base) == 0x1d124);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_mc_replay_contents_buf) == 0x2eb0c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_car_staging_buf_0) == 0xce10c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_car_staging_buf_1) == 0xd410c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_car_staging_buf_2) == 0xda10c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_text_glyph_cache) == 0xec10c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, render_arena) == 0xf210c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_prize_credit_color_index) == 0x11c154);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_prize_tim_frame_count) == 0x12011a);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_race_prim_pool_1) == 0x12483c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainHiBssJp, g_gtmain_shared_kanji_cache_end) == 0x13d93c);
static struct GtmainHiBssJp s_gtmain_hi_bss;
#endif

asm(
#ifdef VERSION_US
    "\t.globl\t_que\n_que = s_gtmain_hi_bss + 0x4\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtmain_hi_bss + 0x184\n"
    "\t.globl\tg_gtmain_champ_session_flag\ng_gtmain_champ_session_flag = s_gtmain_hi_bss + 0x1a4\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\ng_gtmain_ot_node_prio1_overlay = s_gtmain_hi_bss + 0x1b4\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\ng_gtmain_ot_cur_prio1_overlay = s_gtmain_hi_bss + 0x1cc\n"
    "\t.globl\treplay_mode\nreplay_mode = s_gtmain_hi_bss + 0x1d0\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_eu_replay_flag\ng_gtmain_eu_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_us_replay_flag\ng_gtmain_us_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\ng_gtmain_pit_menu_stage_flag = s_gtmain_hi_bss + 0x1d4\n"
    "\t.globl\tstart_countdown_frames\nstart_countdown_frames = s_gtmain_hi_bss + 0x1d6\n"
    "\t.globl\tg_gtmain_us_countdown_frames\ng_gtmain_us_countdown_frames = start_countdown_frames\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\ng_gtmain_xa_play_loop_flag = s_gtmain_hi_bss + 0x1d8\n"
    "\t.globl\tframe_rate_mode\nframe_rate_mode = s_gtmain_hi_bss + 0x1dc\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\ng_gtmain_arcade_class_idx = s_gtmain_hi_bss + 0x1e0\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\ng_gtmain_ot_node_prio5_world = s_gtmain_hi_bss + 0x1e4\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\ng_gtmain_ot_cur_prio5_world = s_gtmain_hi_bss + 0x1fc\n"
    "\t.globl\tg_gtmain_split_screen_flag\ng_gtmain_split_screen_flag = s_gtmain_hi_bss + 0x200\n"
    "\t.globl\tg_gtmain_p1_controller_port\ng_gtmain_p1_controller_port = s_gtmain_hi_bss + 0x208\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\ng_gtmain_saved_odometer_dist = s_gtmain_hi_bss + 0x20c\n"
    "\t.globl\tg_gtmain_race_lap_limit\ng_gtmain_race_lap_limit = s_gtmain_hi_bss + 0x210\n"
    "\t.globl\tg_gtmain_champ_overall_place\ng_gtmain_champ_overall_place = s_gtmain_hi_bss + 0x212\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\ng_gtmain_ot_node_prio2_hud = s_gtmain_hi_bss + 0x214\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\ng_gtmain_ot_cur_prio2_hud = s_gtmain_hi_bss + 0x22c\n"
    "\t.globl\tg_gtmain_us_ot_cur_prio2_hud\ng_gtmain_us_ot_cur_prio2_hud = g_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\ng_gtmain_ot_node_prio4_mirror = s_gtmain_hi_bss + 0x234\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\ng_gtmain_ot_cur_prio4_mirror = s_gtmain_hi_bss + 0x24c\n"
    "\t.globl\tg_gtmain_pit_menu_variant\ng_gtmain_pit_menu_variant = s_gtmain_hi_bss + 0x250\n"
    "\t.globl\tnext_exe\nnext_exe = s_gtmain_hi_bss + 0x254\n"
    "\t.globl\tg_gtmain_configured_car_count\ng_gtmain_configured_car_count = s_gtmain_hi_bss + 0x258\n"
    "\t.globl\tg_gtmain_eu_cfg_car_count\ng_gtmain_eu_cfg_car_count = g_gtmain_configured_car_count\n"
    "\t.globl\tcurrent_course\ncurrent_course = s_gtmain_hi_bss + 0x280\n"
    "\t.globl\tg_gtmain_us_current_course\ng_gtmain_us_current_course = current_course\n"
    "\t.globl\tg_gtmain_course_ranking_idx\ng_gtmain_course_ranking_idx = s_gtmain_hi_bss + 0x281\n"
    "\t.globl\tg_gtmain_default_grid_size\ng_gtmain_default_grid_size = s_gtmain_hi_bss + 0x282\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\ng_gtmain_race_bgm_track_id = s_gtmain_hi_bss + 0x283\n"
    "\t.globl\tg_gtmain_us_race_bgm_track\ng_gtmain_us_race_bgm_track = g_gtmain_race_bgm_track_id\n"
    "\t.globl\tg_gtmain_session_exit_code\ng_gtmain_session_exit_code = s_gtmain_hi_bss + 0x284\n"
    "\t.globl\tg_gtmain_active_xa_track_id\ng_gtmain_active_xa_track_id = s_gtmain_hi_bss + 0x285\n"
    "\t.globl\tg_gtmain_prestart_gear_select\ng_gtmain_prestart_gear_select = s_gtmain_hi_bss + 0x286\n"
    "\t.globl\tg_gtmain_player_car_ids\ng_gtmain_player_car_ids = s_gtmain_hi_bss + 0x288\n"
    "\t.globl\tg_gtmain_us_player_car_id\ng_gtmain_us_player_car_id = g_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_p2_car_id\ng_gtmain_p2_car_id = s_gtmain_hi_bss + 0x28a\n"
    "\t.globl\tg_gtmain_mirror_render_enable\ng_gtmain_mirror_render_enable = s_gtmain_hi_bss + 0x28c\n"
    "\t.globl\tg_gtmain_p2_controller_port\ng_gtmain_p2_controller_port = s_gtmain_hi_bss + 0x28d\n"
    "\t.globl\tg_gtmain_race_finished_flag\ng_gtmain_race_finished_flag = s_gtmain_hi_bss + 0x28e\n"
    "\t.globl\tg_gtmain_us_race_finished_flag\ng_gtmain_us_race_finished_flag = g_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\ng_gtmain_player_car_slot_meta = s_gtmain_hi_bss + 0x294\n"
    "\t.globl\tg_gtmain_player_finish_rank\ng_gtmain_player_finish_rank = s_gtmain_hi_bss + 0x296\n"
    "\t.globl\tg_gtmain_finish_phase\ng_gtmain_finish_phase = s_gtmain_hi_bss + 0x29a\n"
    "\t.globl\tg_gtmain_us_finish_phase\ng_gtmain_us_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_pause_active\ng_gtmain_pause_active = s_gtmain_hi_bss + 0x29c\n"
    "\t.globl\tg_gtmain_us_pause_active\ng_gtmain_us_pause_active = g_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_xa_music_playing\ng_gtmain_xa_music_playing = s_gtmain_hi_bss + 0x29d\n"
    "\t.globl\tg_gtmain_finish_phase_timer\ng_gtmain_finish_phase_timer = s_gtmain_hi_bss + 0x29e\n"
    "\t.globl\tg_gtmain_us_finish_phase_timer\ng_gtmain_us_finish_phase_timer = g_gtmain_finish_phase_timer\n"
    "\t.globl\tdemo_replay\ndemo_replay = s_gtmain_hi_bss + 0x2a0\n"
    "\t.globl\tstart_countdown_seconds\nstart_countdown_seconds = s_gtmain_hi_bss + 0x2a2\n"
    "\t.globl\tg_gtmain_us_countdown_secs\ng_gtmain_us_countdown_secs = start_countdown_seconds\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\ng_gtmain_ot_node_prio6_bg = s_gtmain_hi_bss + 0x2a4\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\ng_gtmain_ot_cur_prio6_bg = s_gtmain_hi_bss + 0x2bc\n"
    "\t.globl\tcamera_event\ncamera_event = s_gtmain_hi_bss + 0x2c4\n"
    "\t.globl\tg_gtmain_p1_camera_state\ng_gtmain_p1_camera_state = s_gtmain_hi_bss + 0x2d4\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\ng_gtmain_p1_camera_hud_hide = s_gtmain_hi_bss + 0x3cc\n"
    "\t.globl\tg_gtmain_p2_camera_state\ng_gtmain_p2_camera_state = s_gtmain_hi_bss + 0x3e8\n"
    "\t.globl\tg_gtmain_active_camera_ptr\ng_gtmain_active_camera_ptr = s_gtmain_hi_bss + 0x4fc\n"
    "\t.globl\tg_gtmain_race_rng_seed\ng_gtmain_race_rng_seed = s_gtmain_hi_bss + 0x504\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\ng_gtmain_ai_car_packed_base = s_gtmain_hi_bss + 0x512\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\ng_gtmain_ai_car_packed_ids = s_gtmain_hi_bss + 0x514\n"
    "\t.globl\tg_gtmain_grid_order_map\ng_gtmain_grid_order_map = s_gtmain_hi_bss + 0x524\n"
    "\t.globl\tg_gtmain_total_entrant_slots\ng_gtmain_total_entrant_slots = s_gtmain_hi_bss + 0x52a\n"
    "\t.globl\tg_gtmain_race_entries\ng_gtmain_race_entries = s_gtmain_hi_bss + 0x534\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\ng_gtmain_p1_entry_grid_slot = s_gtmain_hi_bss + 0x537\n"
    "\t.globl\tg_gtmain_car_image_entries\ng_gtmain_car_image_entries = s_gtmain_hi_bss + 0x538\n"
    "\t.globl\tg_gtmain_entry1_car_id\ng_gtmain_entry1_car_id = s_gtmain_hi_bss + 0x580\n"
    "\t.globl\tg_gtmain_entry1_car_color\ng_gtmain_entry1_car_color = s_gtmain_hi_bss + 0x582\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\ng_gtmain_entry1_grid_slot = s_gtmain_hi_bss + 0x583\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\ng_gtmain_entry1_model_ptr = s_gtmain_hi_bss + 0x588\n"
    "\t.globl\tg_gtmain_champ_points\ng_gtmain_champ_points = s_gtmain_hi_bss + 0x704\n"
    "\t.globl\tg_gtmain_car_slots\ng_gtmain_car_slots = s_gtmain_hi_bss + 0x714\n"
    "\t.globl\tg_gtmain_us_car_slots\ng_gtmain_us_car_slots = g_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_gtmain_hi_bss + 0x730\n"
    "\t.globl\tg_gtmain_car0_finish_time\ng_gtmain_car0_finish_time = s_gtmain_hi_bss + 0x734\n"
    "\t.globl\tg_gtmain_car0_finish_place\ng_gtmain_car0_finish_place = s_gtmain_hi_bss + 0x738\n"
    "\t.globl\tg_gtmain_car0_phys_state\ng_gtmain_car0_phys_state = s_gtmain_hi_bss + 0x73c\n"
    "\t.globl\tg_gtmain_car0_lap_count\ng_gtmain_car0_lap_count = s_gtmain_hi_bss + 0x774\n"
    "\t.globl\tg_gtmain_car0_odometer\ng_gtmain_car0_odometer = s_gtmain_hi_bss + 0xeec\n"
    "\t.globl\tg_gtmain_car0_pose\ng_gtmain_car0_pose = s_gtmain_hi_bss + 0xfc8\n"
    "\t.globl\tg_gtmain_car0_model_id\ng_gtmain_car0_model_id = s_gtmain_hi_bss + 0x1030\n"
    "\t.globl\tg_gtmain_car0_model_ptr\ng_gtmain_car0_model_ptr = s_gtmain_hi_bss + 0x1034\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\ng_gtmain_car_slots_tail_bss = s_gtmain_hi_bss + 0x1464\n"
    "\t.globl\tg_gtmain_player_car_records\ng_gtmain_player_car_records = s_gtmain_hi_bss + 0x5654\n"
    "\t.globl\tg_gtmain_car0_wear_factor\ng_gtmain_car0_wear_factor = s_gtmain_hi_bss + 0x56ae\n"
    "\t.globl\tg_gtmain_car0_trans_mode\ng_gtmain_car0_trans_mode = s_gtmain_hi_bss + 0x56b1\n"
    "\t.globl\tg_gtmain_p2_car_record\ng_gtmain_p2_car_record = s_gtmain_hi_bss + 0x56b4\n"
    "\t.globl\tg_gtmain_car_specs\ng_gtmain_car_specs = s_gtmain_hi_bss + 0x5714\n"
    "\t.globl\tg_gtmain_us_car_specs\ng_gtmain_us_car_specs = g_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_car1_spec\ng_gtmain_car1_spec = s_gtmain_hi_bss + 0x5896\n"
    "\t.globl\tg_gtmain_event_setup_backup\ng_gtmain_event_setup_backup = s_gtmain_hi_bss + 0x6024\n"
    "\t.globl\tg_gtmain_active_car_count\ng_gtmain_active_car_count = s_gtmain_hi_bss + 0x606a\n"
    "\t.globl\tg_gtmain_eu_active_car_count\ng_gtmain_eu_active_car_count = g_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\ng_gtmain_track_nodes_ptr = s_gtmain_hi_bss + 0x606c\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\ng_gtmain_course_ai_lines_ptr = s_gtmain_hi_bss + 0x6070\n"
    "\t.globl\tg_gtmain_course_data_ptr\ng_gtmain_course_data_ptr = s_gtmain_hi_bss + 0x6074\n"
    "\t.globl\tg_gtmain_arcade_target_time\ng_gtmain_arcade_target_time = s_gtmain_hi_bss + 0x6078\n"
    "\t.globl\tg_gtmain_p1_pad_state\ng_gtmain_p1_pad_state = s_gtmain_hi_bss + 0x6084\n"
    "\t.globl\tg_gtmain_p1_pad_held\ng_gtmain_p1_pad_held = s_gtmain_hi_bss + 0x608a\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\ng_gtmain_p1_pad_pressed = s_gtmain_hi_bss + 0x608c\n"
    "\t.globl\tg_gtmain_aux_pad_state\ng_gtmain_aux_pad_state = s_gtmain_hi_bss + 0x60e4\n"
    "\t.globl\tg_gtmain_p2_pad_state\ng_gtmain_p2_pad_state = s_gtmain_hi_bss + 0x6144\n"
    "\t.globl\tg_gtmain_license_title_buf\ng_gtmain_license_title_buf = s_gtmain_hi_bss + 0x61a4\n"
    "\t.globl\tg_gtmain_loc_string_block\ng_gtmain_loc_string_block = s_gtmain_hi_bss + 0x61c4\n"
    "\t.globl\tg_gtmain_locale_text_bank_off_on\ng_gtmain_locale_text_bank_off_on = g_gtmain_loc_string_block\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\nk_gtos_mc_title_save_replay_jp = s_gtmain_hi_bss + 0x61ce\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\nk_gtmain_mc_delete_replay_title = s_gtmain_hi_bss + 0x61e2\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\nk_gtmain_mc_edit_replay_title = s_gtmain_hi_bss + 0x61f4\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\nk_gtos_mc_title_load_replay_jp = s_gtmain_hi_bss + 0x620d\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\nk_gtos_mc_title_load_ghost_jp = s_gtmain_hi_bss + 0x621d\n"
    "\t.globl\tg_gtmain_us_mc_opt_slot_1\ng_gtmain_us_mc_opt_slot_1 = s_gtmain_hi_bss + 0x6237\n"
    "\t.globl\tg_gtmain_us_mc_opt_slot_2\ng_gtmain_us_mc_opt_slot_2 = s_gtmain_hi_bss + 0x6244\n"
    "\t.globl\tg_gtmain_us_mc_opt_change_slot\ng_gtmain_us_mc_opt_change_slot = s_gtmain_hi_bss + 0x6251\n"
    "\t.globl\tg_gtmain_us_mc_opt_exit\ng_gtmain_us_mc_opt_exit = s_gtmain_hi_bss + 0x625f\n"
    "\t.globl\tg_gtmain_us_mc_opt_yes\ng_gtmain_us_mc_opt_yes = s_gtmain_hi_bss + 0x6267\n"
    "\t.globl\tg_gtmain_us_mc_opt_no\ng_gtmain_us_mc_opt_no = s_gtmain_hi_bss + 0x626b\n"
    "\t.globl\tg_gtmain_us_mc_prompt_slot_1\ng_gtmain_us_mc_prompt_slot_1 = s_gtmain_hi_bss + 0x62b7\n"
    "\t.globl\tg_gtmain_us_mc_prompt_slot_2\ng_gtmain_us_mc_prompt_slot_2 = s_gtmain_hi_bss + 0x62cc\n"
    "\t.globl\tg_gtmain_us_mc_str_choose_other_slot\ng_gtmain_us_mc_str_choose_other_slot = s_gtmain_hi_bss + 0x62e1\n"
    "\t.globl\tg_gtmain_us_mc_str_format\ng_gtmain_us_mc_str_format = s_gtmain_hi_bss + 0x63c8\n"
    "\t.globl\tg_gtmain_us_mc_str_save_again\ng_gtmain_us_mc_str_save_again = s_gtmain_hi_bss + 0x64ca\n"
    "\t.globl\tg_gtmain_us_mc_str_cancel\ng_gtmain_us_mc_str_cancel = s_gtmain_hi_bss + 0x64e1\n"
    "\t.globl\tg_gtmain_us_mc_str_load\ng_gtmain_us_mc_str_load = s_gtmain_hi_bss + 0x64fe\n"
    "\t.globl\tg_gtmain_us_mc_str_load_again\ng_gtmain_us_mc_str_load_again = s_gtmain_hi_bss + 0x662d\n"
    "\t.globl\tg_gtmain_us_mc_str_complete\ng_gtmain_us_mc_str_complete = s_gtmain_hi_bss + 0x668c\n"
    "\t.globl\tg_gtmain_us_mc_str_try_again\ng_gtmain_us_mc_str_try_again = s_gtmain_hi_bss + 0x6726\n"
    "\t.globl\tg_gtmain_us_mc_str_overwrite\ng_gtmain_us_mc_str_overwrite = s_gtmain_hi_bss + 0x679d\n"
    "\t.globl\tg_gtmain_us_str_end_menu_base\ng_gtmain_us_str_end_menu_base = s_gtmain_hi_bss + 0x6826\n"
    "\t.globl\tg_gtmain_str_results_title\ng_gtmain_str_results_title = s_gtmain_hi_bss + 0x6887\n"
    "\t.globl\tg_gtmain_str_enter_your_name\ng_gtmain_str_enter_your_name = s_gtmain_hi_bss + 0x68a9\n"
    "\t.globl\tg_gtmain_str_total_time\ng_gtmain_str_total_time = s_gtmain_hi_bss + 0x68bf\n"
    "\t.globl\tg_gtmain_str_total_time_2\ng_gtmain_str_total_time_2 = g_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_us_str_lap_caption\ng_gtmain_us_str_lap_caption = s_gtmain_hi_bss + 0x68dd\n"
    "\t.globl\tg_gtmain_us_str_new_record_caption\ng_gtmain_us_str_new_record_caption = s_gtmain_hi_bss + 0x68ee\n"
    "\t.globl\tg_gtmain_str_menu_start\ng_gtmain_str_menu_start = s_gtmain_hi_bss + 0x6958\n"
    "\t.globl\tg_gtmain_str_menu_records\ng_gtmain_str_menu_records = s_gtmain_hi_bss + 0x6999\n"
    "\t.globl\tg_rpl_lbl_4\ng_rpl_lbl_4 = s_gtmain_hi_bss + 0x69f9\n"
    "\t.globl\tg_gtmain_str_no_entry\ng_gtmain_str_no_entry = s_gtmain_hi_bss + 0x6a34\n"
    "\t.globl\tg_gtmain_str_press_any_button\ng_gtmain_str_press_any_button = s_gtmain_hi_bss + 0x6ad0\n"
    "\t.globl\tg_gtmain_str_congratulations\ng_gtmain_str_congratulations = s_gtmain_hi_bss + 0x6ae9\n"
    "\t.globl\tg_gtmain_str_total_credits\ng_gtmain_str_total_credits = s_gtmain_hi_bss + 0x6bc5\n"
    "\t.globl\tg_gtmain_str_pole_position\ng_gtmain_str_pole_position = s_gtmain_hi_bss + 0x6bd4\n"
    "\t.globl\tg_gtmain_us_str_challenge_400m\ng_gtmain_us_str_challenge_400m = s_gtmain_hi_bss + 0x6c19\n"
    "\t.globl\tg_gtmain_us_str_challenge_1000m\ng_gtmain_us_str_challenge_1000m = s_gtmain_hi_bss + 0x6c2c\n"
    "\t.globl\tg_gtmain_str_challenge_max_speed_or_eu_rpm\ng_gtmain_str_challenge_max_speed_or_eu_rpm = s_gtmain_hi_bss + 0x6c40\n"
    "\t.globl\tg_gtmain_fmt_speed_kmh\ng_gtmain_fmt_speed_kmh = s_gtmain_hi_bss + 0x6cea\n"
    "\t.globl\tg_gtmain_str_start_qualify_prompt\ng_gtmain_str_start_qualify_prompt = s_gtmain_hi_bss + 0x6d4e\n"
    "\t.globl\tg_gtmain_unit_power_ps\ng_gtmain_unit_power_ps = s_gtmain_hi_bss + 0x6de2\n"
    "\t.globl\tg_gtmain_unit_rpm_upper\ng_gtmain_unit_rpm_upper = s_gtmain_hi_bss + 0x6df0\n"
    "\t.globl\tg_gtmain_us_str_rpm_label\ng_gtmain_us_str_rpm_label = g_gtmain_unit_rpm_upper\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\nk_gtmain_mc_files_free_fmt = s_gtmain_hi_bss + 0x6e43\n"
    "\t.globl\tk_gt_tune_group_suspension\nk_gt_tune_group_suspension = s_gtmain_hi_bss + 0x6f65\n"
    "\t.globl\tk_gt_tune_group_engine\nk_gt_tune_group_engine = s_gtmain_hi_bss + 0x6f71\n"
    "\t.globl\tk_gt_tune_group_drivetrain\nk_gt_tune_group_drivetrain = s_gtmain_hi_bss + 0x6f86\n"
    "\t.globl\tk_gt_tune_group_aspiration\nk_gt_tune_group_aspiration = s_gtmain_hi_bss + 0x6f96\n"
    "\t.globl\tk_gt_tune_lbl_tires\nk_gt_tune_lbl_tires = s_gtmain_hi_bss + 0x7054\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\nk_gt_tune_lbl_brake_type = s_gtmain_hi_bss + 0x706d\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\nk_gt_tune_lbl_brake_controller = s_gtmain_hi_bss + 0x707d\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\nk_gt_tune_lbl_suspension_type = s_gtmain_hi_bss + 0x7090\n"
    "\t.globl\tk_gt_tune_lbl_computer\nk_gt_tune_lbl_computer = s_gtmain_hi_bss + 0x70a2\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\nk_gt_tune_lbl_turbine_type = s_gtmain_hi_bss + 0x70ad\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\nk_gt_tune_lbl_na_tuning = s_gtmain_hi_bss + 0x70bc\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\nk_gt_tune_lbl_gear_type = s_gtmain_hi_bss + 0x70e4\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\nk_gt_tune_lbl_flywheel = s_gtmain_hi_bss + 0x70f3\n"
    "\t.globl\tk_gt_tune_lbl_clutch\nk_gt_tune_lbl_clutch = s_gtmain_hi_bss + 0x7102\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\nk_gt_tune_lbl_drive_shaft = s_gtmain_hi_bss + 0x710c\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\nk_gt_tune_lbl_muffler_air_filter = s_gtmain_hi_bss + 0x711c\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\nk_gt_tune_lbl_intercooler = s_gtmain_hi_bss + 0x7130\n"
    "\t.globl\tg_gtmain_str_ordinal_1st_base\ng_gtmain_str_ordinal_1st_base = s_gtmain_hi_bss + 0x7144\n"
    "\t.globl\tg_gear_label_1\ng_gear_label_1 = s_gtmain_hi_bss + 0x7148\n"
    "\t.globl\tg_gear_label_2\ng_gear_label_2 = s_gtmain_hi_bss + 0x714c\n"
    "\t.globl\tg_gear_label_3\ng_gear_label_3 = s_gtmain_hi_bss + 0x7150\n"
    "\t.globl\tg_gear_label_4\ng_gear_label_4 = s_gtmain_hi_bss + 0x7154\n"
    "\t.globl\tg_gear_label_5\ng_gear_label_5 = s_gtmain_hi_bss + 0x7158\n"
    "\t.globl\tg_gear_label_6\ng_gear_label_6 = s_gtmain_hi_bss + 0x715c\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\nk_gt_tune_lbl_front_stabilizer = s_gtmain_hi_bss + 0x7171\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\nk_gt_tune_lbl_rear_stabilizer = s_gtmain_hi_bss + 0x7185\n"
    "\t.globl\tk_gt_tune_lbl_normal\nk_gt_tune_lbl_normal = s_gtmain_hi_bss + 0x7199\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\nk_gt_tune_lbl_semi_r_hh = s_gtmain_hi_bss + 0x71ad\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\nk_gt_tune_lbl_semi_r_sh = s_gtmain_hi_bss + 0x71be\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\nk_gt_tune_lbl_semi_r_hs = s_gtmain_hi_bss + 0x71cf\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\nk_gt_tune_lbl_semi_r_ss = s_gtmain_hi_bss + 0x71e0\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\nk_gt_tune_lbl_racing_hh = s_gtmain_hi_bss + 0x71f1\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\nk_gt_tune_lbl_racing_sh = s_gtmain_hi_bss + 0x7201\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\nk_gt_tune_lbl_racing_hs = s_gtmain_hi_bss + 0x7211\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\nk_gt_tune_lbl_racing_ss = s_gtmain_hi_bss + 0x7221\n"
    "\t.globl\tk_gt_tune_lbl_racing\nk_gt_tune_lbl_racing = s_gtmain_hi_bss + 0x7231\n"
    "\t.globl\tk_gt_tune_lbl_sports\nk_gt_tune_lbl_sports = s_gtmain_hi_bss + 0x723e\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\nk_gt_tune_lbl_semi_racing = s_gtmain_hi_bss + 0x7248\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\nk_gt_tune_lbl_racing_support = s_gtmain_hi_bss + 0x7255\n"
    "\t.globl\tk_gt_tune_lbl_soft\nk_gt_tune_lbl_soft = s_gtmain_hi_bss + 0x7264\n"
    "\t.globl\tk_gt_tune_lbl_medium\nk_gt_tune_lbl_medium = s_gtmain_hi_bss + 0x726c\n"
    "\t.globl\tk_gt_tune_lbl_hard\nk_gt_tune_lbl_hard = s_gtmain_hi_bss + 0x7273\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\nk_gt_tune_lbl_tuned_rom = s_gtmain_hi_bss + 0x7278\n"
    "\t.globl\tk_gt_tune_lbl_spec1\nk_gt_tune_lbl_spec1 = s_gtmain_hi_bss + 0x728a\n"
    "\t.globl\tk_gt_tune_lbl_spec2\nk_gt_tune_lbl_spec2 = s_gtmain_hi_bss + 0x7294\n"
    "\t.globl\tk_gt_tune_lbl_spec3\nk_gt_tune_lbl_spec3 = s_gtmain_hi_bss + 0x729e\n"
    "\t.globl\tk_gt_tune_lbl_spec4\nk_gt_tune_lbl_spec4 = s_gtmain_hi_bss + 0x72a8\n"
    "\t.globl\tk_gt_tune_lbl_stage1\nk_gt_tune_lbl_stage1 = s_gtmain_hi_bss + 0x72b2\n"
    "\t.globl\tk_gt_tune_lbl_stage2\nk_gt_tune_lbl_stage2 = s_gtmain_hi_bss + 0x72ba\n"
    "\t.globl\tk_gt_tune_lbl_stage3\nk_gt_tune_lbl_stage3 = s_gtmain_hi_bss + 0x72c2\n"
    "\t.globl\tk_gt_tune_lbl_close\nk_gt_tune_lbl_close = s_gtmain_hi_bss + 0x72ca\n"
    "\t.globl\tk_gt_tune_lbl_super_close\nk_gt_tune_lbl_super_close = s_gtmain_hi_bss + 0x72d6\n"
    "\t.globl\tk_gt_tune_lbl_single\nk_gt_tune_lbl_single = s_gtmain_hi_bss + 0x72e8\n"
    "\t.globl\tk_gt_tune_lbl_twin\nk_gt_tune_lbl_twin = s_gtmain_hi_bss + 0x72f0\n"
    "\t.globl\tk_gt_tune_lbl_triple\nk_gt_tune_lbl_triple = s_gtmain_hi_bss + 0x72f8\n"
    "\t.globl\tk_gt_tune_lbl_carbon\nk_gt_tune_lbl_carbon = s_gtmain_hi_bss + 0x7301\n"
    "\t.globl\tk_gtmain_mc_save_game_label\nk_gtmain_mc_save_game_label = s_gtmain_hi_bss + 0x730d\n"
    "\t.globl\tk_gtmain_mc_load_game_label\nk_gtmain_mc_load_game_label = s_gtmain_hi_bss + 0x7320\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\nk_gtmain_eu_mc_new_file_label = s_gtmain_hi_bss + 0x7331\n"
    "\t.globl\tk_gtmain_replay_list_str_new_file\nk_gtmain_replay_list_str_new_file = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\nk_gtmain_eu_mc_exit_label = s_gtmain_hi_bss + 0x7345\n"
    "\t.globl\tk_gtmain_replay_list_str_exit\nk_gtmain_replay_list_str_exit = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tk_gtmain_replay_list_str_ok\nk_gtmain_replay_list_str_ok = s_gtmain_hi_bss + 0x7351\n"
    "\t.globl\tk_gtmain_replay_str_time_attack\nk_gtmain_replay_str_time_attack = s_gtmain_hi_bss + 0x7359\n"
    "\t.globl\tk_gtmain_replay_str_0_400m\nk_gtmain_replay_str_0_400m = s_gtmain_hi_bss + 0x736d\n"
    "\t.globl\tk_gtmain_replay_str_0_1000m\nk_gtmain_replay_str_0_1000m = s_gtmain_hi_bss + 0x7373\n"
    "\t.globl\tk_gtmain_replay_str_max_speed\nk_gtmain_replay_str_max_speed = s_gtmain_hi_bss + 0x737a\n"
    "\t.globl\tk_gtmain_replay_str_test_course\nk_gtmain_replay_str_test_course = s_gtmain_hi_bss + 0x739e\n"
    "\t.globl\tg_gtmain_str_test_course\ng_gtmain_str_test_course = k_gtmain_replay_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_license\nk_gtmain_replay_str_license = s_gtmain_hi_bss + 0x73b1\n"
    "\t.globl\tk_gtmain_replay_fmt_license_b\nk_gtmain_replay_fmt_license_b = s_gtmain_hi_bss + 0x73ba\n"
    "\t.globl\tk_gtmain_replay_fmt_license_a\nk_gtmain_replay_fmt_license_a = s_gtmain_hi_bss + 0x73c8\n"
    "\t.globl\tk_gtmain_replay_fmt_license_ia\nk_gtmain_replay_fmt_license_ia = s_gtmain_hi_bss + 0x73d6\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\nk_gtmain_mc_other_car_file_txt = s_gtmain_hi_bss + 0x73e5\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\nk_gtmain_mc_missing_parts_txt = s_gtmain_hi_bss + 0x740a\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\nk_gtmain_mc_can_load_txt = s_gtmain_hi_bss + 0x7426\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\nk_gtmain_eu_mc_overwrite_txt = s_gtmain_hi_bss + 0x743a\n"
    "\t.globl\tg_mc_act_0\ng_mc_act_0 = k_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\nk_gtmain_eu_mc_cancel_txt = s_gtmain_hi_bss + 0x7449\n"
    "\t.globl\tg_mc_act_7\ng_mc_act_7 = k_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\nk_gtmain_eu_mc_new_file_txt = s_gtmain_hi_bss + 0x7451\n"
    "\t.globl\tg_mc_act_6\ng_mc_act_6 = k_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_mc_act_8\ng_mc_act_8 = s_gtmain_hi_bss + 0x7465\n"
    "\t.globl\tg_mc_act_1\ng_mc_act_1 = s_gtmain_hi_bss + 0x746f\n"
    "\t.globl\tg_mc_act_2\ng_mc_act_2 = s_gtmain_hi_bss + 0x7479\n"
    "\t.globl\tg_mc_act_4\ng_mc_act_4 = s_gtmain_hi_bss + 0x7488\n"
    "\t.globl\tg_mc_act_3\ng_mc_act_3 = s_gtmain_hi_bss + 0x74aa\n"
    "\t.globl\tg_mc_act_5\ng_mc_act_5 = s_gtmain_hi_bss + 0x74bc\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\ng_gtmain_eu_mc_replay_blocks_hdr = s_gtmain_hi_bss + 0x74e3\n"
    "\t.globl\tk_gtos_replay_delete_prompt\nk_gtos_replay_delete_prompt = s_gtmain_hi_bss + 0x7520\n"
    "\t.globl\tg_gtmain_str_mc_need_sector_fmt\ng_gtmain_str_mc_need_sector_fmt = s_gtmain_hi_bss + 0x755b\n"
    "\t.globl\tg_gtmain_str_mc_sector_free_fmt\ng_gtmain_str_mc_sector_free_fmt = s_gtmain_hi_bss + 0x7575\n"
    "\t.globl\tk_gtmain_replay_str_sector_unit\nk_gtmain_replay_str_sector_unit = s_gtmain_hi_bss + 0x759c\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\nk_gtmain_mc_slot_number_fmt = s_gtmain_hi_bss + 0x75a4\n"
    "\t.globl\tg_gtmain_str_cup_spot_race\ng_gtmain_str_cup_spot_race = s_gtmain_hi_bss + 0x75ab\n"
    "\t.globl\tg_gtmain_str_cup_sunday\ng_gtmain_str_cup_sunday = s_gtmain_hi_bss + 0x75bd\n"
    "\t.globl\tg_gtmain_str_cup_clubman\ng_gtmain_str_cup_clubman = s_gtmain_hi_bss + 0x75c9\n"
    "\t.globl\tg_gtmain_str_cup_gt\ng_gtmain_str_cup_gt = s_gtmain_hi_bss + 0x75d6\n"
    "\t.globl\tg_gtmain_str_cup_gt_i\ng_gtmain_str_cup_gt_i = s_gtmain_hi_bss + 0x75de\n"
    "\t.globl\tg_gtmain_str_cup_normal_car\ng_gtmain_str_cup_normal_car = s_gtmain_hi_bss + 0x75e8\n"
    "\t.globl\tg_gtmain_str_cup_tuned_car\ng_gtmain_str_cup_tuned_car = s_gtmain_hi_bss + 0x75f8\n"
    "\t.globl\tg_gtmain_str_cup_light_weight\ng_gtmain_str_cup_light_weight = s_gtmain_hi_bss + 0x760d\n"
    "\t.globl\tg_gtmain_str_cup_ff\ng_gtmain_str_cup_ff = s_gtmain_hi_bss + 0x761b\n"
    "\t.globl\tg_gtmain_str_cup_fr\ng_gtmain_str_cup_fr = s_gtmain_hi_bss + 0x7623\n"
    "\t.globl\tg_gtmain_str_cup_4wd\ng_gtmain_str_cup_4wd = s_gtmain_hi_bss + 0x762b\n"
    "\t.globl\tg_gtmain_str_cup_mega\ng_gtmain_str_cup_mega = s_gtmain_hi_bss + 0x7635\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_us\ng_gtmain_str_cup_jp_vs_us = s_gtmain_hi_bss + 0x763f\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_uk\ng_gtmain_str_cup_jp_vs_uk = s_gtmain_hi_bss + 0x7653\n"
    "\t.globl\tg_gtmain_str_cup_us_vs_uk\ng_gtmain_str_cup_us_vs_uk = s_gtmain_hi_bss + 0x7666\n"
    "\t.globl\tg_gtmain_str_cup_g_valley_300\ng_gtmain_str_cup_g_valley_300 = s_gtmain_hi_bss + 0x7674\n"
    "\t.globl\tg_gtmain_str_cup_all_night_1\ng_gtmain_str_cup_all_night_1 = s_gtmain_hi_bss + 0x7684\n"
    "\t.globl\tg_gtmain_str_cup_all_night_2\ng_gtmain_str_cup_all_night_2 = s_gtmain_hi_bss + 0x7692\n"
    "\t.globl\tg_gtmain_str_menu_ghost\ng_gtmain_str_menu_ghost = s_gtmain_hi_bss + 0x76a1\n"
    "\t.globl\tg_gtmain_eu_hud_locale_text_bank\ng_gtmain_eu_hud_locale_text_bank = s_gtmain_hi_bss + 0x76b4\n"
    "\t.globl\tk_gtmain_hud_at_label\nk_gtmain_hud_at_label = s_gtmain_hi_bss + 0x76ef\n"
    "\t.globl\tg_gtmain_us_str_license_at\ng_gtmain_us_str_license_at = k_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_str_pause_continue\ng_gtmain_str_pause_continue = s_gtmain_hi_bss + 0x771f\n"
    "\t.globl\tg_gtmain_str_hud_fastest_lap\ng_gtmain_str_hud_fastest_lap = s_gtmain_hi_bss + 0x7729\n"
    "\t.globl\tg_gtmain_str_pause_exit\ng_gtmain_str_pause_exit = s_gtmain_hi_bss + 0x7779\n"
    "\t.globl\tg_gtmain_str_pause_ghost\ng_gtmain_str_pause_ghost = s_gtmain_hi_bss + 0x7789\n"
    "\t.globl\tg_gtmain_us_str_goal_time\ng_gtmain_us_str_goal_time = s_gtmain_hi_bss + 0x77c8\n"
    "\t.globl\tk_gtmain_hud_lap_label\nk_gtmain_hud_lap_label = s_gtmain_hi_bss + 0x77d2\n"
    "\t.globl\tg_gtmain_str_hud_lap_time\ng_gtmain_str_hud_lap_time = s_gtmain_hi_bss + 0x77d9\n"
    "\t.globl\tg_gtmain_str_license_prefix\ng_gtmain_str_license_prefix = s_gtmain_hi_bss + 0x77ea\n"
    "\t.globl\tg_gtmain_jp_license_exam_label\ng_gtmain_jp_license_exam_label = s_gtmain_hi_bss + 0x77f3\n"
    "\t.globl\tg_gtmain_us_str_license_test\ng_gtmain_us_str_license_test = g_gtmain_jp_license_exam_label\n"
    "\t.globl\tg_gtmain_eu_str_loading\ng_gtmain_eu_str_loading = s_gtmain_hi_bss + 0x7808\n"
    "\t.globl\tk_gtmain_hud_mt_label\nk_gtmain_hud_mt_label = s_gtmain_hi_bss + 0x781d\n"
    "\t.globl\tg_gtmain_hud_pause_str_pad\ng_gtmain_hud_pause_str_pad = s_gtmain_hi_bss + 0x784d\n"
    "\t.globl\tg_gtmain_str_pause_pit_in\ng_gtmain_str_pause_pit_in = s_gtmain_hi_bss + 0x7857\n"
    "\t.globl\tg_gtmain_us_str_hud_replay\ng_gtmain_us_str_hud_replay = s_gtmain_hi_bss + 0x78b1\n"
    "\t.globl\tg_gtmain_str_pause_skip_qualify\ng_gtmain_str_pause_skip_qualify = s_gtmain_hi_bss + 0x78de\n"
    "\t.globl\tg_gtmain_str_pause_start_finals\ng_gtmain_str_pause_start_finals = s_gtmain_hi_bss + 0x7902\n"
    "\t.globl\tg_gtmain_str_pause_start_qualify\ng_gtmain_str_pause_start_qualify = s_gtmain_hi_bss + 0x7913\n"
    "\t.globl\tsession_text\nsession_text = s_gtmain_hi_bss + 0x7929\n"
    "\t.globl\tg_gtmain_str_hud_total_record\ng_gtmain_str_hud_total_record = s_gtmain_hi_bss + 0x7981\n"
    "\t.globl\ttotal_time_label\ntotal_time_label = s_gtmain_hi_bss + 0x798f\n"
    "\t.globl\tg_gtmain_session_max_speed\ng_gtmain_session_max_speed = s_gtmain_hi_bss + 0x7a04\n"
    "\t.globl\tg_gtmain_us_speed_test_max_speed\ng_gtmain_us_speed_test_max_speed = g_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\ng_gtmain_p1_battle_finish_time = s_gtmain_hi_bss + 0x7a08\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\ng_gtmain_best_lap_record_ms = s_gtmain_hi_bss + 0x7a0c\n"
    "\t.globl\tg_gtmain_best_total_record_ms\ng_gtmain_best_total_record_ms = s_gtmain_hi_bss + 0x7a10\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\ng_gtmain_dist_checkpoint_times = s_gtmain_hi_bss + 0x7a14\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\ng_gtmain_p2_battle_finish_time = s_gtmain_hi_bss + 0x7a28\n"
    "\t.globl\tg_gtmain_lap_times_ms\ng_gtmain_lap_times_ms = s_gtmain_hi_bss + 0x7a34\n"
    "\t.globl\tg_gtmain_us_speed_test_goal_time\ng_gtmain_us_speed_test_goal_time = g_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\ng_gtmain_new_best_lap_flag = s_gtmain_hi_bss + 0x7bc4\n"
    "\t.globl\tg_gtmain_new_total_record_flag\ng_gtmain_new_total_record_flag = s_gtmain_hi_bss + 0x7bc5\n"
    "\t.globl\ttotal_time_ms\ntotal_time_ms = s_gtmain_hi_bss + 0x7bc8\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = s_gtmain_hi_bss + 0x7bcc\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_us_menu_command_input_ptr\ng_gtmain_us_menu_command_input_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\ng_gtmain_menu_root_ctx = s_gtmain_hi_bss + 0x7bd4\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\ng_gtmain_pit_dialog_open_flag = s_gtmain_hi_bss + 0x7cd4\n"
    "\t.globl\tg_gtmain_pit_dialog_width\ng_gtmain_pit_dialog_width = s_gtmain_hi_bss + 0x7cde\n"
    "\t.globl\tg_gtmain_pit_dialog_height\ng_gtmain_pit_dialog_height = s_gtmain_hi_bss + 0x7ce0\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\ng_gtmain_pit_dialog_margin_y = s_gtmain_hi_bss + 0x7ce2\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\ng_gtmain_pit_dialog_row_step = s_gtmain_hi_bss + 0x7ce4\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\ng_gtmain_pit_dialog_scroll_pos = s_gtmain_hi_bss + 0x7ce6\n"
    "\t.globl\tg_gtmain_pitmenu_locale_text_bank\ng_gtmain_pitmenu_locale_text_bank = s_gtmain_hi_bss + 0x7cf4\n"
    "\t.globl\tg_gtmain_str_tune_change_parts_title\ng_gtmain_str_tune_change_parts_title = s_gtmain_hi_bss + 0x7d6d\n"
    "\t.globl\tk_gt_tune_title_stabilizer\nk_gt_tune_title_stabilizer = s_gtmain_hi_bss + 0x7df9\n"
    "\t.globl\tk_gt_tune_title_brake_balance\nk_gt_tune_title_brake_balance = s_gtmain_hi_bss + 0x7e15\n"
    "\t.globl\tk_gt_tune_title_tires\nk_gt_tune_title_tires = s_gtmain_hi_bss + 0x7e87\n"
    "\t.globl\tk_gt_tune_title_brake_type\nk_gt_tune_title_brake_type = s_gtmain_hi_bss + 0x7e9f\n"
    "\t.globl\tk_gt_tune_title_suspension_type\nk_gt_tune_title_suspension_type = s_gtmain_hi_bss + 0x7eba\n"
    "\t.globl\tk_gt_tune_title_computer\nk_gt_tune_title_computer = s_gtmain_hi_bss + 0x7ed7\n"
    "\t.globl\tk_gt_tune_title_turbine_type\nk_gt_tune_title_turbine_type = s_gtmain_hi_bss + 0x7eeb\n"
    "\t.globl\tk_gt_tune_title_na_tuning\nk_gt_tune_title_na_tuning = s_gtmain_hi_bss + 0x7f01\n"
    "\t.globl\tk_gt_tune_title_gear_type\nk_gt_tune_title_gear_type = s_gtmain_hi_bss + 0x7f1f\n"
    "\t.globl\tk_gt_tune_title_flywheel\nk_gt_tune_title_flywheel = s_gtmain_hi_bss + 0x7f3d\n"
    "\t.globl\tk_gt_tune_title_clutch\nk_gt_tune_title_clutch = s_gtmain_hi_bss + 0x7f5c\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\nk_gt_tune_title_drive_shaft = s_gtmain_hi_bss + 0x7f75\n"
    "\t.globl\tk_gt_tune_title_muffler\nk_gt_tune_title_muffler = s_gtmain_hi_bss + 0x7f94\n"
    "\t.globl\tk_gt_tune_title_intercooler\nk_gt_tune_title_intercooler = s_gtmain_hi_bss + 0x7fb5\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\nk_gtmain_mc_delete_setting_title = s_gtmain_hi_bss + 0x7fd5\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\nk_gtmain_mc_save_setting_title = s_gtmain_hi_bss + 0x7fec\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\nk_gtmain_mc_load_setting_title = s_gtmain_hi_bss + 0x8004\n"
    "\t.globl\tk_gt_tune_desc_default_parts\nk_gt_tune_desc_default_parts = s_gtmain_hi_bss + 0x8031\n"
    "\t.globl\tg_gtmain_us_str_change_parts_help\ng_gtmain_us_str_change_parts_help = s_gtmain_hi_bss + 0x8155\n"
    "\t.globl\tg_gtmain_us_str_tune_setup_help\ng_gtmain_us_str_tune_setup_help = s_gtmain_hi_bss + 0x8174\n"
    "\t.globl\tk_gt_tune_cur_tires\nk_gt_tune_cur_tires = s_gtmain_hi_bss + 0x8289\n"
    "\t.globl\tk_gt_tune_cur_brake_type\nk_gt_tune_cur_brake_type = s_gtmain_hi_bss + 0x829d\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\nk_gt_tune_cur_brake_controller = s_gtmain_hi_bss + 0x82b0\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\nk_gt_tune_cur_suspension_type = s_gtmain_hi_bss + 0x82c3\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\nk_gt_tune_cur_stabilizers = s_gtmain_hi_bss + 0x82dc\n"
    "\t.globl\tk_gt_tune_cur_computer\nk_gt_tune_cur_computer = s_gtmain_hi_bss + 0x82f8\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\nk_gt_tune_cur_turbine_type = s_gtmain_hi_bss + 0x830d\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\nk_gt_tune_cur_na_tuning = s_gtmain_hi_bss + 0x8324\n"
    "\t.globl\tk_gt_tune_cur_gear_type\nk_gt_tune_cur_gear_type = s_gtmain_hi_bss + 0x8345\n"
    "\t.globl\tk_gt_tune_cur_flywheel\nk_gt_tune_cur_flywheel = s_gtmain_hi_bss + 0x835d\n"
    "\t.globl\tk_gt_tune_cur_clutch\nk_gt_tune_cur_clutch = s_gtmain_hi_bss + 0x8377\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\nk_gt_tune_cur_drive_shaft = s_gtmain_hi_bss + 0x838b\n"
    "\t.globl\tk_gt_tune_cur_muffler\nk_gt_tune_cur_muffler = s_gtmain_hi_bss + 0x83a6\n"
    "\t.globl\tk_gt_tune_cur_intercooler\nk_gt_tune_cur_intercooler = s_gtmain_hi_bss + 0x83ca\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\nk_gt_tune_desc_semi_racing_tires = s_gtmain_hi_bss + 0x8541\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\nk_gt_tune_desc_racing_tires = s_gtmain_hi_bss + 0x8564\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\nk_gt_tune_desc_carbon_brake_pads = s_gtmain_hi_bss + 0x857b\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\nk_gt_tune_desc_brake_balance = s_gtmain_hi_bss + 0x859e\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\nk_gt_tune_desc_susp_street_spec = s_gtmain_hi_bss + 0x85cc\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\nk_gt_tune_desc_susp_circuit_spec = s_gtmain_hi_bss + 0x85e1\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\nk_gt_tune_desc_susp_full_custom = s_gtmain_hi_bss + 0x85f8\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\nk_gt_tune_desc_stabilizer_roll = s_gtmain_hi_bss + 0x861c\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\nk_gt_tune_desc_sports_computer = s_gtmain_hi_bss + 0x8639\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\nk_gt_tune_desc_lightly_modified = s_gtmain_hi_bss + 0x8656\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\nk_gt_tune_desc_turbo_racing = s_gtmain_hi_bss + 0x866c\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\nk_gt_tune_desc_turbo_0_400 = s_gtmain_hi_bss + 0x8695\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\nk_gt_tune_desc_turbo_max_speed = s_gtmain_hi_bss + 0x86b9\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\nk_gt_tune_desc_na_light_racing = s_gtmain_hi_bss + 0x8713\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\nk_gt_tune_desc_na_heavy_racing = s_gtmain_hi_bss + 0x8737\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\nk_gt_tune_desc_gear_close_ratio = s_gtmain_hi_bss + 0x875f\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\nk_gt_tune_desc_gear_super_close = s_gtmain_hi_bss + 0x8781\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\nk_gt_tune_desc_gear_full_custom = s_gtmain_hi_bss + 0x87a9\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\nk_gt_tune_desc_flywheel_response = s_gtmain_hi_bss + 0x87c9\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\nk_gt_tune_desc_clutch_power = s_gtmain_hi_bss + 0x87ea\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\nk_gt_tune_desc_clutch_twin_blade = s_gtmain_hi_bss + 0x87fe\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\nk_gt_tune_desc_clutch_triple_blade = s_gtmain_hi_bss + 0x8820\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\nk_gt_tune_desc_carbon_prop_shaft = s_gtmain_hi_bss + 0x8844\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\nk_gt_tune_desc_muffler_sports = s_gtmain_hi_bss + 0x8865\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\nk_gt_tune_desc_muffler_competition = s_gtmain_hi_bss + 0x887f\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\nk_gt_tune_desc_muffler_racing = s_gtmain_hi_bss + 0x889c\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\nk_gt_tune_desc_intercooler_high_cap = s_gtmain_hi_bss + 0x88c0\n"
    "\t.globl\tg_gtmain_tune_active_part_id\ng_gtmain_tune_active_part_id = s_gtmain_hi_bss + 0x88e4\n"
    "\t.globl\tg_gtmain_tune_active_slot_index\ng_gtmain_tune_active_slot_index = g_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_pit_menu_status\ng_gtmain_pit_menu_status = s_gtmain_hi_bss + 0x88e8\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = s_gtmain_hi_bss + 0x88f4\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\ng_gtmain_mc_replay_buf_ptr = g_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = s_gtmain_hi_bss + 0x88f8\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\ng_gtmain_kb_text_buffer = s_gtmain_hi_bss + 0x8904\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\ng_gtmain_tune_car_spec_ptr = s_gtmain_hi_bss + 0x8924\n"
    "\t.globl\tg_gtmain_tune_car_setup_ptr\ng_gtmain_tune_car_setup_ptr = g_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_us_current_car_ptr\ng_gtmain_us_current_car_ptr = s_gtmain_hi_bss + 0x8928\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\ng_gtmain_tune_car_record_ptr = g_gtmain_us_current_car_ptr\n"
    "\t.globl\tg_gtmain_tune_car_parts_ptr\ng_gtmain_tune_car_parts_ptr = g_gtmain_us_current_car_ptr\n"
    "\t.globl\tg_gtmain_us_owned_parts_ptr\ng_gtmain_us_owned_parts_ptr = s_gtmain_hi_bss + 0x892c\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_us_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_us_default_parts_buf\ng_gtmain_us_default_parts_buf = s_gtmain_hi_bss + 0x8930\n"
    "\t.globl\tg_gtmain_tune_group0_mask\ng_gtmain_tune_group0_mask = g_gtmain_us_default_parts_buf\n"
    "\t.globl\tg_gtmain_tune_group1_mask\ng_gtmain_tune_group1_mask = s_gtmain_hi_bss + 0x8931\n"
    "\t.globl\tg_gtmain_tune_group2_mask\ng_gtmain_tune_group2_mask = s_gtmain_hi_bss + 0x8932\n"
    "\t.globl\tg_gtmain_tune_group3_mask\ng_gtmain_tune_group3_mask = s_gtmain_hi_bss + 0x8933\n"
    "\t.globl\tg_gtmain_tuning_active_flag\ng_gtmain_tuning_active_flag = s_gtmain_hi_bss + 0x8934\n"
    "\t.globl\tg_rpl_title\ng_rpl_title = s_gtmain_hi_bss + 0x89a7\n"
    "\t.globl\tg_rpl_lbl_3\ng_rpl_lbl_3 = s_gtmain_hi_bss + 0x89b5\n"
    "\t.globl\tg_rpl_lbl_0\ng_rpl_lbl_0 = s_gtmain_hi_bss + 0x8a08\n"
    "\t.globl\tg_rpl_lbl_1\ng_rpl_lbl_1 = s_gtmain_hi_bss + 0x8a1e\n"
    "\t.globl\tg_rpl_lbl_2\ng_rpl_lbl_2 = s_gtmain_hi_bss + 0x8a3e\n"
    "\t.globl\tg_rpl_desc_0\ng_rpl_desc_0 = s_gtmain_hi_bss + 0x8a56\n"
    "\t.globl\tg_rpl_desc_1\ng_rpl_desc_1 = s_gtmain_hi_bss + 0x8a6a\n"
    "\t.globl\tg_rpl_desc_2\ng_rpl_desc_2 = s_gtmain_hi_bss + 0x8a88\n"
    "\t.globl\tg_rpl_desc_4\ng_rpl_desc_4 = s_gtmain_hi_bss + 0x8aa6\n"
    "\t.globl\tg_rpl_desc_3\ng_rpl_desc_3 = s_gtmain_hi_bss + 0x8aad\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\ng_gtmain_phys_dt_fixed = s_gtmain_hi_bss + 0x93d8\n"
    "\t.globl\tframe_rate\nframe_rate = s_gtmain_hi_bss + 0x93dc\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\ng_gtmain_course_line_tbl_ptr = s_gtmain_hi_bss + 0x93e0\n"
    "\t.globl\tg_gtmain_race_ctrl_state\ng_gtmain_race_ctrl_state = s_gtmain_hi_bss + 0x93e4\n"
    "\t.globl\tg_gtmain_aero_drag_curve\ng_gtmain_aero_drag_curve = s_gtmain_hi_bss + 0x93f4\n"
    "\t.globl\tg_gtmain_coll_buf_idx\ng_gtmain_coll_buf_idx = s_gtmain_hi_bss + 0x9404\n"
    "\t.globl\tg_gtmain_coll_contact_edge\ng_gtmain_coll_contact_edge = s_gtmain_hi_bss + 0x9414\n"
    "\t.globl\tg_gtmain_coll_contact_face\ng_gtmain_coll_contact_face = s_gtmain_hi_bss + 0x9434\n"
    "\t.globl\tg_gtmain_coll_local_corners\ng_gtmain_coll_local_corners = s_gtmain_hi_bss + 0x9454\n"
    "\t.globl\tg_gtmain_coll_corner_valid\ng_gtmain_coll_corner_valid = s_gtmain_hi_bss + 0x9bd4\n"
    "\t.globl\tg_gtmain_coll_toi_frac\ng_gtmain_coll_toi_frac = s_gtmain_hi_bss + 0x9cc4\n"
    "\t.globl\tg_gtmain_cars_by_rank\ng_gtmain_cars_by_rank = s_gtmain_hi_bss + 0x9d04\n"
    "\t.globl\tg_gtmain_prim_buf_size\ng_gtmain_prim_buf_size = s_gtmain_hi_bss + 0x9d0c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmain_hi_bss + 0x9d10\n"
    "\t.globl\tg_gtmain_prim_alloc_ptr\ng_gtmain_prim_alloc_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmain_prim_buf_end\ng_gtmain_prim_buf_end = s_gtmain_hi_bss + 0x9d14\n"
    "\t.globl\tg_gtmain_prim_buf_bases\ng_gtmain_prim_buf_bases = s_gtmain_hi_bss + 0x9d1c\n"
    "\t.globl\tg_gtmain_prim_buf_idx\ng_gtmain_prim_buf_idx = s_gtmain_hi_bss + 0x9d24\n"
    "\t.globl\tg_gtmain_disp_state\ng_gtmain_disp_state = s_gtmain_hi_bss + 0x9d34\n"
    "\t.globl\tg_gtmain_us_frame_timing_buf\ng_gtmain_us_frame_timing_buf = g_gtmain_disp_state\n"
    "\t.globl\tg_gtmain_back_buffer_idx\ng_gtmain_back_buffer_idx = s_gtmain_hi_bss + 0x9e2c\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtmain_hi_bss + 0x9e30\n"
    "\t.globl\tg_gtmain_front_buffer_idx\ng_gtmain_front_buffer_idx = g_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\ng_gtmain_disp_mask_state = s_gtmain_hi_bss + 0x9e34\n"
    "\t.globl\tg_gtmain_video_rate_div\ng_gtmain_video_rate_div = s_gtmain_hi_bss + 0x9e38\n"
    "\t.globl\tg_gtmain_camera_view_basis\ng_gtmain_camera_view_basis = s_gtmain_hi_bss + 0x9e44\n"
    "\t.globl\tg_gtmain_font_state\ng_gtmain_font_state = s_gtmain_hi_bss + 0x9f34\n"
    "\t.globl\tg_gtmain_font_base_tpage\ng_gtmain_font_base_tpage = s_gtmain_hi_bss + 0x9f3c\n"
    "\t.globl\tg_gtmain_font_color_cmd\ng_gtmain_font_color_cmd = s_gtmain_hi_bss + 0x9f40\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\ng_gtmain_font_color_hi_bytes = s_gtmain_hi_bss + 0x9f42\n"
    "\t.globl\tg_gtmain_font_gpu_code\ng_gtmain_font_gpu_code = s_gtmain_hi_bss + 0x9f43\n"
    "\t.globl\tg_gtmain_font_cursor_xy\ng_gtmain_font_cursor_xy = s_gtmain_hi_bss + 0x9f44\n"
    "\t.globl\tg_gtmain_font_cursor_y\ng_gtmain_font_cursor_y = s_gtmain_hi_bss + 0x9f46\n"
    "\t.globl\tg_gtmain_font_ot_ptr\ng_gtmain_font_ot_ptr = s_gtmain_hi_bss + 0x9f48\n"
    "\t.globl\tg_gtmain_font_active_tpage\ng_gtmain_font_active_tpage = s_gtmain_hi_bss + 0x9f4c\n"
    "\t.globl\tg_gtmain_font_pen_x\ng_gtmain_font_pen_x = s_gtmain_hi_bss + 0x9f50\n"
    "\t.globl\tg_gtmain_us_font_glyph_spacing\ng_gtmain_us_font_glyph_spacing = s_gtmain_hi_bss + 0x9f52\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\ng_gtmain_loop_vsync_cb = s_gtmain_hi_bss + 0x9f54\n"
    "\t.globl\tg_gtmain_us_loop_draw_cb\ng_gtmain_us_loop_draw_cb = g_gtmain_loop_vsync_cb\n"
    "\t.globl\tg_gtmain_loop_total_ticks\ng_gtmain_loop_total_ticks = s_gtmain_hi_bss + 0x9f58\n"
    "\t.globl\tg_gtmain_us_loop_frame_state\ng_gtmain_us_loop_frame_state = g_gtmain_loop_total_ticks\n"
    "\t.globl\tg_gtmain_us_loop_scene_desc\ng_gtmain_us_loop_scene_desc = s_gtmain_hi_bss + 0x9f5c\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\ng_gtmain_loop_frame_ticks = s_gtmain_hi_bss + 0x9f60\n"
    "\t.globl\tg_gtmain_xa_cur_sector\ng_gtmain_xa_cur_sector = s_gtmain_hi_bss + 0x9f64\n"
    "\t.globl\tg_gtmain_xa_sector_mask\ng_gtmain_xa_sector_mask = s_gtmain_hi_bss + 0x9f68\n"
    "\t.globl\tg_gtmain_xa_start_sector\ng_gtmain_xa_start_sector = s_gtmain_hi_bss + 0x9f6c\n"
    "\t.globl\tg_gtmain_xa_end_sector\ng_gtmain_xa_end_sector = s_gtmain_hi_bss + 0x9f70\n"
    "\t.globl\tg_gtmain_xa_cd_mode\ng_gtmain_xa_cd_mode = s_gtmain_hi_bss + 0x9f74\n"
    "\t.globl\tg_gtmain_cd_last_cmd_param\ng_gtmain_cd_last_cmd_param = s_gtmain_hi_bss + 0x9f7c\n"
    "\t.globl\tg_gtmain_cd_last_cmd_code\ng_gtmain_cd_last_cmd_code = s_gtmain_hi_bss + 0x9f80\n"
    "\t.globl\tg_gtmain_cd_last_status\ng_gtmain_cd_last_status = s_gtmain_hi_bss + 0x9f84\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = s_gtmain_hi_bss + 0x9f8c\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = s_gtmain_hi_bss + 0x9f8e\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\ng_gtmain_car_loader_tex_slots = s_gtmain_hi_bss + 0x9f90\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\ng_gtmain_car_loader_entry_id = s_gtmain_hi_bss + 0x9f94\n"
    "\t.globl\tg_gtmain_car_loader_file_id\ng_gtmain_car_loader_file_id = s_gtmain_hi_bss + 0x9f98\n"
    "\t.globl\tg_gtmain_car_loader_offset\ng_gtmain_car_loader_offset = s_gtmain_hi_bss + 0x9f9c\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\ng_gtmain_car_loader_pal_slots = s_gtmain_hi_bss + 0x9fa0\n"
    "\t.globl\tg_gtmain_ot_pool_state\ng_gtmain_ot_pool_state = s_gtmain_hi_bss + 0x9fa4\n"
    "\t.globl\tg_gtmain_cd_toc_table\ng_gtmain_cd_toc_table = s_gtmain_hi_bss + 0x9fc4\n"
    "\t.globl\tg_gtmain_iso_sector_buf\ng_gtmain_iso_sector_buf = s_gtmain_hi_bss + 0xa094\n"
    "\t.globl\tg_gtmain_iso_path_buf\ng_gtmain_iso_path_buf = s_gtmain_hi_bss + 0xa894\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\ng_gtmain_cd_read_rem_bytes = s_gtmain_hi_bss + 0xa910\n"
    "\t.globl\tg_gtmain_cd_read_lba\ng_gtmain_cd_read_lba = s_gtmain_hi_bss + 0xa914\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\ng_gtmain_cd_read_dst_ptr = s_gtmain_hi_bss + 0xa918\n"
    "\t.globl\tg_gtmain_mc_event_handles\ng_gtmain_mc_event_handles = s_gtmain_hi_bss + 0xa924\n"
    "\t.globl\tg_gtmain_mc_done_callback\ng_gtmain_mc_done_callback = s_gtmain_hi_bss + 0xa944\n"
    "\t.globl\tg_gtmain_us_mc_vsync_cb\ng_gtmain_us_mc_vsync_cb = g_gtmain_mc_done_callback\n"
    "\t.globl\tg_gtmain_vsync_tick_count\ng_gtmain_vsync_tick_count = s_gtmain_hi_bss + 0xa94c\n"
    "\t.globl\tg_gtmain_us_vsync_tick_count\ng_gtmain_us_vsync_tick_count = g_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\ng_gtmain_vsync_aux_counter = s_gtmain_hi_bss + 0xa950\n"
    "\t.globl\tg_gtmain_pad_driver_state\ng_gtmain_pad_driver_state = s_gtmain_hi_bss + 0xa954\n"
    "\t.globl\tg_gtmain_pad_dma_buf\ng_gtmain_pad_dma_buf = s_gtmain_hi_bss + 0xa9b4\n"
    "\t.globl\tg_gtmain_pad_snapshot_buf\ng_gtmain_pad_snapshot_buf = s_gtmain_hi_bss + 0xaa34\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtmain_hi_bss + 0xaab4\n"
    "\t.globl\tg_gtmain_sysdat_course_count\ng_gtmain_sysdat_course_count = s_gtmain_hi_bss + 0xaac0\n"
    "\t.globl\tg_gtmain_sysdat_car_count\ng_gtmain_sysdat_car_count = s_gtmain_hi_bss + 0xaac2\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\ng_gtmain_sysdat_xa_count = s_gtmain_hi_bss + 0xaac6\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\ng_gtmain_sysdat_course_keys = s_gtmain_hi_bss + 0xaacc\n"
    "\t.globl\tg_gtmain_sysdat_course_info\ng_gtmain_sysdat_course_info = s_gtmain_hi_bss + 0xaad0\n"
    "\t.globl\tg_gtmain_sysdat_course_names\ng_gtmain_sysdat_course_names = s_gtmain_hi_bss + 0xaad4\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\ng_gtmain_sysdat_car_codes = s_gtmain_hi_bss + 0xaad8\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\ng_gtmain_sysdat_car_colors = s_gtmain_hi_bss + 0xaadc\n"
    "\t.globl\tg_gtmain_sysdat_car_names\ng_gtmain_sysdat_car_names = s_gtmain_hi_bss + 0xaae0\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\ng_gtmain_sysdat_xa_names = s_gtmain_hi_bss + 0xaae8\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\ng_gtmain_sysdat_xa_tracks = s_gtmain_hi_bss + 0xaaec\n"
    "\t.globl\t_startTime\n_startTime = s_gtmain_hi_bss + 0xeab4\n"
    "\t.globl\t_waitTime\n_waitTime = s_gtmain_hi_bss + 0xeab8\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\ng_gtmain_runtime_lang_cfg = s_gtmain_hi_bss + 0xeac4\n"
    "\t.globl\tg_gtmain_eu_language_index\ng_gtmain_eu_language_index = s_gtmain_hi_bss + 0xeb01\n"
    "\t.globl\tg_gtmain_us_language_index\ng_gtmain_us_language_index = g_gtmain_eu_language_index\n"
    "\t.globl\tg_gtmain_save_data_buf\ng_gtmain_save_data_buf = s_gtmain_hi_bss + 0xeb04\n"
    "\t.globl\tg_gtmain_player_credits\ng_gtmain_player_credits = s_gtmain_hi_bss + 0xeb08\n"
    "\t.globl\tg_gtmain_game_day_counter\ng_gtmain_game_day_counter = s_gtmain_hi_bss + 0xeb0c\n"
    "\t.globl\tg_gtmain_garage_header\ng_gtmain_garage_header = s_gtmain_hi_bss + 0xeb10\n"
    "\t.globl\tg_gtmain_garage_record_store\ng_gtmain_garage_record_store = s_gtmain_hi_bss + 0xeb1c\n"
    "\t.globl\tg_gtmain_owned_parts_table\ng_gtmain_owned_parts_table = s_gtmain_hi_bss + 0x11230\n"
    "\t.globl\tg_gtmain_license_progress\ng_gtmain_license_progress = s_gtmain_hi_bss + 0x11658\n"
    "\t.globl\tg_gtmain_license_record_names\ng_gtmain_license_record_names = s_gtmain_hi_bss + 0x11670\n"
    "\t.globl\tg_gtmain_course_time_records_primary\ng_gtmain_course_time_records_primary = s_gtmain_hi_bss + 0x14088\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\ng_gtmain_course_time_records_secondary = s_gtmain_hi_bss + 0x14520\n"
    "\t.globl\tspeed_test_400m_records\nspeed_test_400m_records = s_gtmain_hi_bss + 0x14670\n"
    "\t.globl\tspeed_test_1000m_records\nspeed_test_1000m_records = s_gtmain_hi_bss + 0x148a0\n"
    "\t.globl\tspeed_test_max_speed_records\nspeed_test_max_speed_records = s_gtmain_hi_bss + 0x14ad0\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtmain_hi_bss + 0x14d00\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\ng_gtmain_arcade_time_attack_rankings = s_gtmain_hi_bss + 0x14e40\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\ng_gtmain_sim_time_attack_rankings = s_gtmain_hi_bss + 0x153e0\n"
    "\t.globl\tg_gtmain_session_camera_setting\ng_gtmain_session_camera_setting = s_gtmain_hi_bss + 0x1561c\n"
    "\t.globl\tg_gtmain_us_session_options_block\ng_gtmain_us_session_options_block = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\ng_gtmain_hud_minimap_hide_flag = s_gtmain_hi_bss + 0x15620\n"
    "\t.globl\tg_gtmain_default_camera_preset\ng_gtmain_default_camera_preset = s_gtmain_hi_bss + 0x15621\n"
    "\t.globl\tg_gtmain_west_camera_preset\ng_gtmain_west_camera_preset = g_gtmain_default_camera_preset\n"
    "\t.globl\tg_gtmain_driving_option_flag\ng_gtmain_driving_option_flag = s_gtmain_hi_bss + 0x15622\n"
    "\t.globl\tg_gtmain_us_speed_unit_flag\ng_gtmain_us_speed_unit_flag = s_gtmain_hi_bss + 0x15627\n"
    "\t.globl\tg_gtmain_ghost_visibility_flag\ng_gtmain_ghost_visibility_flag = s_gtmain_hi_bss + 0x15628\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\ng_gtmain_vibration_disable_flag = s_gtmain_hi_bss + 0x1562a\n"
    "\t.globl\tg_gtmain_bgm_music_setting\ng_gtmain_bgm_music_setting = s_gtmain_hi_bss + 0x1562b\n"
    "\t.globl\tg_gtmain_west_bgm_volume\ng_gtmain_west_bgm_volume = g_gtmain_bgm_music_setting\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\ng_gtmain_sfx_volume_setting = s_gtmain_hi_bss + 0x1562c\n"
    "\t.globl\tg_gtmain_west_sfx_volume\ng_gtmain_west_sfx_volume = g_gtmain_sfx_volume_setting\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\ng_gtmain_arcade_2p_lap_index = s_gtmain_hi_bss + 0x1562f\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\ng_gtmain_arcade_replay_tag = s_gtmain_hi_bss + 0x15630\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\ng_gtmain_sim_2p_lap_index = s_gtmain_hi_bss + 0x1563a\n"
    "\t.globl\tg_gtmain_sim_replay_tag\ng_gtmain_sim_replay_tag = s_gtmain_hi_bss + 0x1563c\n"
    "\t.globl\tg_gtmain_p1_controller_config\ng_gtmain_p1_controller_config = s_gtmain_hi_bss + 0x15646\n"
    "\t.globl\tg_gtmain_p2_controller_config\ng_gtmain_p2_controller_config = s_gtmain_hi_bss + 0x1566f\n"
    "\t.globl\tg_gtmain_save_data_checksum\ng_gtmain_save_data_checksum = s_gtmain_hi_bss + 0x156a8\n"
    "\t.globl\tg_gtmain_session_settings\ng_gtmain_session_settings = s_gtmain_hi_bss + 0x156b8\n"
    "\t.globl\tg_gtmain_eu_session_settings\ng_gtmain_eu_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_us_session_settings\ng_gtmain_us_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_active_event_kind\ng_gtmain_active_event_kind = s_gtmain_hi_bss + 0x156b9\n"
    "\t.globl\tg_gtmain_eu_active_event_kind\ng_gtmain_eu_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_us_active_event_kind\ng_gtmain_us_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_active_stage_phase\ng_gtmain_active_stage_phase = s_gtmain_hi_bss + 0x156ba\n"
    "\t.globl\tg_gtmain_us_active_stage_phase\ng_gtmain_us_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\ng_gtmain_active_series_or_license_class = s_gtmain_hi_bss + 0x156bc\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\ng_gtmain_active_round_or_license_test = s_gtmain_hi_bss + 0x156bd\n"
    "\t.globl\tg_gtmain_player_car_entry\ng_gtmain_player_car_entry = s_gtmain_hi_bss + 0x156be\n"
    "\t.globl\tg_gtmain_player_car_color\ng_gtmain_player_car_color = s_gtmain_hi_bss + 0x156c0\n"
    "\t.globl\tg_gtmain_player_car_option_b3\ng_gtmain_player_car_option_b3 = s_gtmain_hi_bss + 0x156c1\n"
    "\t.globl\tg_gtmain_player_car_option_b4\ng_gtmain_player_car_option_b4 = s_gtmain_hi_bss + 0x156c2\n"
    "\t.globl\tg_gtmain_player_car_option_b5\ng_gtmain_player_car_option_b5 = s_gtmain_hi_bss + 0x156c3\n"
    "\t.globl\tg_gtmain_p2_car_entry\ng_gtmain_p2_car_entry = s_gtmain_hi_bss + 0x1571e\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\ng_gtmain_race_bgm_shuffle_bag = s_gtmain_hi_bss + 0x15784\n"
    "\t.globl\tg_gtmain_replay_primary_buf\ng_gtmain_replay_primary_buf = s_gtmain_hi_bss + 0x157a4\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\ng_gtmain_replay_primary_lap_times = s_gtmain_hi_bss + 0x157a8\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\ng_gtmain_replay_primary_course_id = s_gtmain_hi_bss + 0x15938\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\ng_gtmain_replay_primary_car_id = s_gtmain_hi_bss + 0x15944\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\ng_gtmain_replay_primary_physics_opt = s_gtmain_hi_bss + 0x159a5\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\ng_gtmain_replay_primary_series_class = s_gtmain_hi_bss + 0x15a08\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\ng_gtmain_replay_primary_test_subindex = s_gtmain_hi_bss + 0x15a09\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\ng_gtmain_replay_primary_session_cat = s_gtmain_hi_bss + 0x15ad4\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\ng_gtmain_replay_primary_event_kind = s_gtmain_hi_bss + 0x15ad5\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\ng_gtmain_replay_primary_stage_subkind = s_gtmain_hi_bss + 0x15ad6\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\ng_gtmain_replay_primary_spec_param = s_gtmain_hi_bss + 0x15ad9\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\ng_gtmain_replay_primary_input_stream = s_gtmain_hi_bss + 0x15ae0\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\ng_gtmain_replay_ghost_buf = s_gtmain_hi_bss + 0x17af8\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\ng_gtmain_replay_ghost_car_flags = s_gtmain_hi_bss + 0x17c98\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\ng_gtmain_replay_ghost_car_spec = s_gtmain_hi_bss + 0x17c9c\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\ng_gtmain_replay_ghost_header_tail = s_gtmain_hi_bss + 0x17e28\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\ng_gtmain_replay_ghost_valid_count = s_gtmain_hi_bss + 0x17e2e\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\ng_gtmain_replay_ghost_input_stream = s_gtmain_hi_bss + 0x17e34\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\ng_gtmain_player_name_entry_buf = s_gtmain_hi_bss + 0x19e4c\n"
    "\t.globl\tg_gtmain_us_sky_resource_buf\ng_gtmain_us_sky_resource_buf = s_gtmain_hi_bss + 0x19ea0\n"
    "\t.globl\tg_gtos_us_shared_scratch_buf\ng_gtos_us_shared_scratch_buf = s_gtmain_hi_bss + 0x20ea0\n"
    "\t.globl\tg_gtmain_car_param_db_buf\ng_gtmain_car_param_db_buf = g_gtos_us_shared_scratch_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\ng_gtmain_car_param_db_count_base = s_gtmain_hi_bss + 0x20eae\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\ng_gtmain_car_param_db_section_offsets = s_gtmain_hi_bss + 0x20eb0\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\ng_gtmain_car_param_db_payload_base = s_gtmain_hi_bss + 0x20eb8\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\ng_gtmain_mc_replay_block_map = s_gtmain_hi_bss + 0x326a0\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\ng_gtmain_mc_replay_contents_buf = s_gtmain_hi_bss + 0x328a0\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\ng_gtmain_car_staging_buf_0 = s_gtmain_hi_bss + 0xceea0\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\ng_gtmain_car_staging_buf_1 = s_gtmain_hi_bss + 0xd4ea0\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\ng_gtmain_car_staging_buf_2 = s_gtmain_hi_bss + 0xdaea0\n"
    "\t.globl\tg_gtmain_eu_license_desc_table\ng_gtmain_eu_license_desc_table = s_gtmain_hi_bss + 0xe6ea0\n"
    "\t.globl\tg_gtmain_license_desc_b_offsets\ng_gtmain_license_desc_b_offsets = g_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_text_base\ng_gtmain_license_desc_text_base = s_gtmain_hi_bss + 0xe6ea1\n"
    "\t.globl\tg_gtmain_license_desc_a_offsets\ng_gtmain_license_desc_a_offsets = s_gtmain_hi_bss + 0xe6eb0\n"
    "\t.globl\tg_gtmain_license_desc_ia_offsets\ng_gtmain_license_desc_ia_offsets = s_gtmain_hi_bss + 0xe6ec0\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtmain_hi_bss + 0xf2ea0\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\ng_gtmain_hud_total_record_str = s_gtmain_hi_bss + 0xf2eb0\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\ng_gtmain_hud_fastest_lap_str = s_gtmain_hi_bss + 0xf2ec0\n"
    "\t.globl\tg_gtmain_course_fog_lut\ng_gtmain_course_fog_lut = s_gtmain_hi_bss + 0xf2ed0\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\ng_gtmain_race_ot_buf_0 = s_gtmain_hi_bss + 0xf4f90\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtmain_hi_bss + 0xfcea0\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\ng_gtmain_race_ot_buf_1 = s_gtmain_hi_bss + 0xfd2b0\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\ng_gtmain_race_prim_pool_0 = s_gtmain_hi_bss + 0x1055d0\n"
    "\t.globl\tg_gtmain_us_load_scratch_buf\ng_gtmain_us_load_scratch_buf = g_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtmain_hi_bss + 0x10cea0\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = s_gtmain_hi_bss + 0x11cea0\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_us_menu_work_area\ng_gtmain_us_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\ng_gtmain_time_records_table_ptr = s_gtmain_hi_bss + 0x11cea4\n"
    "\t.globl\tg_gtmain_result_lap_pad_0\ng_gtmain_result_lap_pad_0 = s_gtmain_hi_bss + 0x11ceac\n"
    "\t.globl\tg_gtmain_us_result_lap_color_index\ng_gtmain_us_result_lap_color_index = s_gtmain_hi_bss + 0x11ceae\n"
    "\t.globl\tg_gtmain_result_lap_pad_1\ng_gtmain_result_lap_pad_1 = s_gtmain_hi_bss + 0x11cec8\n"
    "\t.globl\tg_gtmain_result_lap_pad_2\ng_gtmain_result_lap_pad_2 = s_gtmain_hi_bss + 0x11cecc\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\ng_gtmain_prize_credit_color_index = s_gtmain_hi_bss + 0x11cee8\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\ng_gtmain_license_result_tim_buf = s_gtmain_hi_bss + 0x120ea0\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\ng_gtmain_prize_tim_frame_count = s_gtmain_hi_bss + 0x120eae\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\ng_gtmain_race_prim_pool_1 = s_gtmain_hi_bss + 0x1255d0\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtmain_hi_bss + 0x13bea0\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_us_mc_screen_state\ng_gtmain_us_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = s_gtmain_hi_bss + 0x13bea8\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = s_gtmain_hi_bss + 0x13bea9\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\ns_g_gtmain_mc_replay_size_field_work = s_gtmain_hi_bss + 0x13bef2\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtmain_hi_bss + 0x13bef8\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\ng_gtmain_mc_replay_session_cat = s_gtmain_hi_bss + 0x13bef9\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\ng_gtmain_mc_replay_course_id = s_gtmain_hi_bss + 0x13befb\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\ngt_g_gtmain_mc_replay_total_time = s_gtmain_hi_bss + 0x13bf00\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\ng_gtmain_mc_replay_event_kind = s_gtmain_hi_bss + 0x13bf04\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\ng_gtmain_mc_choice_allow_cancel = s_gtmain_hi_bss + 0x13bf05\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\ng_gtmain_mc_screen_draw_cb = s_gtmain_hi_bss + 0x13c34c\n"
    "\t.globl\tg_gtmain_us_mc_screen_draw_cb\ng_gtmain_us_mc_screen_draw_cb = g_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_quick_menu_state\ng_gtmain_quick_menu_state = s_gtmain_hi_bss + 0x13cea0\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\ng_gtmain_quick_menu_car_yaw = s_gtmain_hi_bss + 0x13cea2\n"
    "\t.globl\tg_gtmain_license_award_status\ng_gtmain_license_award_status = s_gtmain_hi_bss + 0x13cea4\n"
    "\t.globl\tg_gtmain_license_current_test_idx\ng_gtmain_license_current_test_idx = s_gtmain_hi_bss + 0x13cea7\n"
    "\t.globl\tg_gtmain_license_next_test_idx\ng_gtmain_license_next_test_idx = s_gtmain_hi_bss + 0x13ceab\n"
    "\t.globl\tg_gtmain_license_unlocked_count\ng_gtmain_license_unlocked_count = s_gtmain_hi_bss + 0x13ceac\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\ng_gtmain_quick_menu_show_car_flag = s_gtmain_hi_bss + 0x13cead\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\ng_gtmain_quick_menu_next_session_flag = s_gtmain_hi_bss + 0x13ceae\n"
    "\t.globl\tg_gtmain_quick_menu_kind\ng_gtmain_quick_menu_kind = s_gtmain_hi_bss + 0x13ceaf\n"
    "\t.globl\tg_gtmain_records_selected_course\ng_gtmain_records_selected_course = s_gtmain_hi_bss + 0x13ceb0\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\ng_gtmain_title_anim_blink_parity = s_gtmain_hi_bss + 0x13cecc\n"
    "\t.globl\tg_gtmain_title_anim_countdown\ng_gtmain_title_anim_countdown = s_gtmain_hi_bss + 0x13cece\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\ng_gtmain_license_records_group_ptr = s_gtmain_hi_bss + 0x13cf94\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtmain_hi_bss + 0x13dea0\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\ng_gtmain_kanji_glyph_cache = g_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtmain_hi_bss + 0x13e6d0\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtmain_hi_bss + 0x1455d4\n"
    "\t.globl\t_ctor_pad0\n_ctor_pad0 = s_gtmain_hi_bss + 0x1455dc\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtmain_hi_bss + 0x1455e0\n"
    "\t.globl\tStMode\nStMode = s_gtmain_hi_bss + 0x1455e4\n"
    "\t.globl\tg_gtmain_str_setup_front\ng_gtmain_str_setup_front = k_gt_tune_group_suspension + 0x3d\n"
    "\t.globl\tg_gtmain_str_setup_rear\ng_gtmain_str_setup_rear = k_gt_tune_group_suspension + 0x47\n"
    "\t.globl\tg_gtmain_str_setup_boost\ng_gtmain_str_setup_boost = g_gtmain_str_ordinal_1st_base + 0x23\n"
    "\t.globl\tg_gtmain_str_tune_transmission\ng_gtmain_str_tune_transmission = g_gtmain_str_start_qualify_prompt - 0x3b\n"
    "\t.globl\tg_gtmain_str_tune_at\ng_gtmain_str_tune_at = g_gtmain_str_start_qualify_prompt - 0x2e\n"
    "\t.globl\tg_gtmain_str_tune_mt\ng_gtmain_str_tune_mt = g_gtmain_str_start_qualify_prompt - 0x2b\n"
    "\t.globl\tg_gtmain_str_pit_choice_yes\ng_gtmain_str_pit_choice_yes = g_gtmain_str_start_qualify_prompt + 0x32\n"
    "\t.globl\tg_gtmain_str_pit_choice_no\ng_gtmain_str_pit_choice_no = g_gtmain_str_start_qualify_prompt + 0x36\n"
    "\t.globl\tg_gtmain_str_skip_qualify_prompt\ng_gtmain_str_skip_qualify_prompt = g_gtmain_str_start_qualify_prompt + 0x3b\n"
    "\t.globl\tg_gtmain_str_tune_file_title\ng_gtmain_str_tune_file_title = g_gtmain_pitmenu_locale_text_bank + 0x5a\n"
    "\t.globl\tg_gtmain_str_tune_setup_title\ng_gtmain_str_tune_setup_title = g_gtmain_pitmenu_locale_text_bank + 0x68\n"
    "\t.globl\tarcade_theater_title\narcade_theater_title = g_rpl_desc_3 + 0x84\n"
    "\t.globl\tarcade_bonus_caption\narcade_bonus_caption = g_rpl_desc_3 + 0x9c\n"
    "\t.globl\tarcade_course_text\narcade_course_text = g_rpl_desc_3 + 0x138\n"
    "\t.globl\tarcade_machine_cards\narcade_machine_cards = g_rpl_desc_3 + 0x867\n"
    "\t.globl\tarcade_distance_text\narcade_distance_text = g_gtmain_tuning_active_flag + 0x10\n"
    "\t.globl\tarcade_race_type_text\narcade_race_type_text = g_gtmain_us_str_end_menu_base + 5\n"
#elif defined(VERSION_EU)
    "\t.globl\t_que\n_que = s_gtmain_hi_bss + 0x4\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtmain_hi_bss + 0x184\n"
    "\t.globl\tg_gtmain_champ_session_flag\ng_gtmain_champ_session_flag = s_gtmain_hi_bss + 0x1a4\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\ng_gtmain_ot_node_prio1_overlay = s_gtmain_hi_bss + 0x1b4\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\ng_gtmain_ot_cur_prio1_overlay = s_gtmain_hi_bss + 0x1cc\n"
    "\t.globl\treplay_mode\nreplay_mode = s_gtmain_hi_bss + 0x1d0\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_eu_replay_flag\ng_gtmain_eu_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_us_replay_flag\ng_gtmain_us_replay_flag = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\ng_gtmain_pit_menu_stage_flag = s_gtmain_hi_bss + 0x1d4\n"
    "\t.globl\tstart_countdown_frames\nstart_countdown_frames = s_gtmain_hi_bss + 0x1d6\n"
    "\t.globl\tg_gtmain_eu_countdown_frames\ng_gtmain_eu_countdown_frames = start_countdown_frames\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\ng_gtmain_xa_play_loop_flag = s_gtmain_hi_bss + 0x1d8\n"
    "\t.globl\tframe_rate_mode\nframe_rate_mode = s_gtmain_hi_bss + 0x1dc\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_eu_fps_mode\ng_gtmain_eu_fps_mode = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\ng_gtmain_arcade_class_idx = s_gtmain_hi_bss + 0x1e0\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\ng_gtmain_ot_node_prio5_world = s_gtmain_hi_bss + 0x1e4\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\ng_gtmain_ot_cur_prio5_world = s_gtmain_hi_bss + 0x1fc\n"
    "\t.globl\tg_gtmain_split_screen_flag\ng_gtmain_split_screen_flag = s_gtmain_hi_bss + 0x200\n"
    "\t.globl\tg_gtmain_p1_controller_port\ng_gtmain_p1_controller_port = s_gtmain_hi_bss + 0x208\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\ng_gtmain_saved_odometer_dist = s_gtmain_hi_bss + 0x20c\n"
    "\t.globl\tg_gtmain_race_lap_limit\ng_gtmain_race_lap_limit = s_gtmain_hi_bss + 0x210\n"
    "\t.globl\tg_gtmain_champ_overall_place\ng_gtmain_champ_overall_place = s_gtmain_hi_bss + 0x212\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\ng_gtmain_ot_node_prio2_hud = s_gtmain_hi_bss + 0x214\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\ng_gtmain_ot_cur_prio2_hud = s_gtmain_hi_bss + 0x22c\n"
    "\t.globl\tg_gtmain_eu_ot_cur_prio2_hud\ng_gtmain_eu_ot_cur_prio2_hud = g_gtmain_ot_cur_prio2_hud\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\ng_gtmain_ot_node_prio4_mirror = s_gtmain_hi_bss + 0x234\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\ng_gtmain_ot_cur_prio4_mirror = s_gtmain_hi_bss + 0x24c\n"
    "\t.globl\tg_gtmain_pit_menu_variant\ng_gtmain_pit_menu_variant = s_gtmain_hi_bss + 0x250\n"
    "\t.globl\tnext_exe\nnext_exe = s_gtmain_hi_bss + 0x254\n"
    "\t.globl\tg_gtmain_configured_car_count\ng_gtmain_configured_car_count = s_gtmain_hi_bss + 0x258\n"
    "\t.globl\tg_gtmain_eu_cfg_car_count\ng_gtmain_eu_cfg_car_count = g_gtmain_configured_car_count\n"
    "\t.globl\tcurrent_course\ncurrent_course = s_gtmain_hi_bss + 0x280\n"
    "\t.globl\tg_gtmain_eu_current_course\ng_gtmain_eu_current_course = current_course\n"
    "\t.globl\tg_gtmain_course_ranking_idx\ng_gtmain_course_ranking_idx = s_gtmain_hi_bss + 0x281\n"
    "\t.globl\tg_gtmain_default_grid_size\ng_gtmain_default_grid_size = s_gtmain_hi_bss + 0x282\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\ng_gtmain_race_bgm_track_id = s_gtmain_hi_bss + 0x283\n"
    "\t.globl\tg_gtmain_eu_race_bgm_track\ng_gtmain_eu_race_bgm_track = g_gtmain_race_bgm_track_id\n"
    "\t.globl\tg_gtmain_session_exit_code\ng_gtmain_session_exit_code = s_gtmain_hi_bss + 0x284\n"
    "\t.globl\tg_gtmain_active_xa_track_id\ng_gtmain_active_xa_track_id = s_gtmain_hi_bss + 0x285\n"
    "\t.globl\tg_gtmain_prestart_gear_select\ng_gtmain_prestart_gear_select = s_gtmain_hi_bss + 0x286\n"
    "\t.globl\tg_gtmain_player_car_ids\ng_gtmain_player_car_ids = s_gtmain_hi_bss + 0x288\n"
    "\t.globl\tg_gtmain_eu_player_car_id\ng_gtmain_eu_player_car_id = g_gtmain_player_car_ids\n"
    "\t.globl\tg_gtmain_p2_car_id\ng_gtmain_p2_car_id = s_gtmain_hi_bss + 0x28a\n"
    "\t.globl\tg_gtmain_mirror_render_enable\ng_gtmain_mirror_render_enable = s_gtmain_hi_bss + 0x28c\n"
    "\t.globl\tg_gtmain_p2_controller_port\ng_gtmain_p2_controller_port = s_gtmain_hi_bss + 0x28d\n"
    "\t.globl\tg_gtmain_race_finished_flag\ng_gtmain_race_finished_flag = s_gtmain_hi_bss + 0x28e\n"
    "\t.globl\tg_gtmain_us_race_finished_flag\ng_gtmain_us_race_finished_flag = g_gtmain_race_finished_flag\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\ng_gtmain_player_car_slot_meta = s_gtmain_hi_bss + 0x294\n"
    "\t.globl\tg_gtmain_player_finish_rank\ng_gtmain_player_finish_rank = s_gtmain_hi_bss + 0x296\n"
    "\t.globl\tg_gtmain_finish_phase\ng_gtmain_finish_phase = s_gtmain_hi_bss + 0x29a\n"
    "\t.globl\tg_gtmain_eu_finish_phase\ng_gtmain_eu_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_us_finish_phase\ng_gtmain_us_finish_phase = g_gtmain_finish_phase\n"
    "\t.globl\tg_gtmain_pause_active\ng_gtmain_pause_active = s_gtmain_hi_bss + 0x29c\n"
    "\t.globl\tg_gtmain_eu_pause_active\ng_gtmain_eu_pause_active = g_gtmain_pause_active\n"
    "\t.globl\tg_gtmain_xa_music_playing\ng_gtmain_xa_music_playing = s_gtmain_hi_bss + 0x29d\n"
    "\t.globl\tg_gtmain_finish_phase_timer\ng_gtmain_finish_phase_timer = s_gtmain_hi_bss + 0x29e\n"
    "\t.globl\tg_gtmain_us_finish_phase_timer\ng_gtmain_us_finish_phase_timer = g_gtmain_finish_phase_timer\n"
    "\t.globl\tdemo_replay\ndemo_replay = s_gtmain_hi_bss + 0x2a0\n"
    "\t.globl\tstart_countdown_seconds\nstart_countdown_seconds = s_gtmain_hi_bss + 0x2a2\n"
    "\t.globl\tg_gtmain_eu_countdown_secs\ng_gtmain_eu_countdown_secs = start_countdown_seconds\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\ng_gtmain_ot_node_prio6_bg = s_gtmain_hi_bss + 0x2a4\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\ng_gtmain_ot_cur_prio6_bg = s_gtmain_hi_bss + 0x2bc\n"
    "\t.globl\tcamera_event\ncamera_event = s_gtmain_hi_bss + 0x2c4\n"
    "\t.globl\tg_gtmain_p1_camera_state\ng_gtmain_p1_camera_state = s_gtmain_hi_bss + 0x2d4\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\ng_gtmain_p1_camera_hud_hide = s_gtmain_hi_bss + 0x3cc\n"
    "\t.globl\tg_gtmain_p2_camera_state\ng_gtmain_p2_camera_state = s_gtmain_hi_bss + 0x3e8\n"
    "\t.globl\tg_gtmain_active_camera_ptr\ng_gtmain_active_camera_ptr = s_gtmain_hi_bss + 0x4fc\n"
    "\t.globl\tg_gtmain_race_rng_seed\ng_gtmain_race_rng_seed = s_gtmain_hi_bss + 0x504\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\ng_gtmain_ai_car_packed_base = s_gtmain_hi_bss + 0x512\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\ng_gtmain_ai_car_packed_ids = s_gtmain_hi_bss + 0x514\n"
    "\t.globl\tg_gtmain_grid_order_map\ng_gtmain_grid_order_map = s_gtmain_hi_bss + 0x524\n"
    "\t.globl\tg_gtmain_total_entrant_slots\ng_gtmain_total_entrant_slots = s_gtmain_hi_bss + 0x52a\n"
    "\t.globl\tg_gtmain_race_entries\ng_gtmain_race_entries = s_gtmain_hi_bss + 0x534\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\ng_gtmain_p1_entry_grid_slot = s_gtmain_hi_bss + 0x537\n"
    "\t.globl\tg_gtmain_car_image_entries\ng_gtmain_car_image_entries = s_gtmain_hi_bss + 0x538\n"
    "\t.globl\tg_gtmain_entry1_car_id\ng_gtmain_entry1_car_id = s_gtmain_hi_bss + 0x580\n"
    "\t.globl\tg_gtmain_entry1_car_color\ng_gtmain_entry1_car_color = s_gtmain_hi_bss + 0x582\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\ng_gtmain_entry1_grid_slot = s_gtmain_hi_bss + 0x583\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\ng_gtmain_entry1_model_ptr = s_gtmain_hi_bss + 0x588\n"
    "\t.globl\tg_gtmain_champ_points\ng_gtmain_champ_points = s_gtmain_hi_bss + 0x704\n"
    "\t.globl\tg_gtmain_car_slots\ng_gtmain_car_slots = s_gtmain_hi_bss + 0x714\n"
    "\t.globl\tg_gtmain_eu_car_slots\ng_gtmain_eu_car_slots = g_gtmain_car_slots\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_gtmain_hi_bss + 0x730\n"
    "\t.globl\tg_gtmain_car0_finish_time\ng_gtmain_car0_finish_time = s_gtmain_hi_bss + 0x734\n"
    "\t.globl\tg_gtmain_car0_finish_place\ng_gtmain_car0_finish_place = s_gtmain_hi_bss + 0x738\n"
    "\t.globl\tg_gtmain_car0_phys_state\ng_gtmain_car0_phys_state = s_gtmain_hi_bss + 0x73c\n"
    "\t.globl\tg_gtmain_car0_lap_count\ng_gtmain_car0_lap_count = s_gtmain_hi_bss + 0x774\n"
    "\t.globl\tg_gtmain_car0_odometer\ng_gtmain_car0_odometer = s_gtmain_hi_bss + 0xeec\n"
    "\t.globl\tg_gtmain_car0_pose\ng_gtmain_car0_pose = s_gtmain_hi_bss + 0xfc8\n"
    "\t.globl\tg_gtmain_car0_model_id\ng_gtmain_car0_model_id = s_gtmain_hi_bss + 0x1030\n"
    "\t.globl\tg_gtmain_car0_model_ptr\ng_gtmain_car0_model_ptr = s_gtmain_hi_bss + 0x1034\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\ng_gtmain_car_slots_tail_bss = s_gtmain_hi_bss + 0x1464\n"
    "\t.globl\tg_gtmain_player_car_records\ng_gtmain_player_car_records = s_gtmain_hi_bss + 0x5654\n"
    "\t.globl\tg_gtmain_car0_wear_factor\ng_gtmain_car0_wear_factor = s_gtmain_hi_bss + 0x56ae\n"
    "\t.globl\tg_gtmain_car0_trans_mode\ng_gtmain_car0_trans_mode = s_gtmain_hi_bss + 0x56b1\n"
    "\t.globl\tg_gtmain_p2_car_record\ng_gtmain_p2_car_record = s_gtmain_hi_bss + 0x56b4\n"
    "\t.globl\tg_gtmain_car_specs\ng_gtmain_car_specs = s_gtmain_hi_bss + 0x5714\n"
    "\t.globl\tg_gtmain_eu_car_specs\ng_gtmain_eu_car_specs = g_gtmain_car_specs\n"
    "\t.globl\tg_gtmain_car1_spec\ng_gtmain_car1_spec = s_gtmain_hi_bss + 0x5896\n"
    "\t.globl\tg_gtmain_event_setup_backup\ng_gtmain_event_setup_backup = s_gtmain_hi_bss + 0x6024\n"
    "\t.globl\tg_gtmain_active_car_count\ng_gtmain_active_car_count = s_gtmain_hi_bss + 0x606a\n"
    "\t.globl\tg_gtmain_eu_active_car_count\ng_gtmain_eu_active_car_count = g_gtmain_active_car_count\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\ng_gtmain_track_nodes_ptr = s_gtmain_hi_bss + 0x606c\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\ng_gtmain_course_ai_lines_ptr = s_gtmain_hi_bss + 0x6070\n"
    "\t.globl\tg_gtmain_course_data_ptr\ng_gtmain_course_data_ptr = s_gtmain_hi_bss + 0x6074\n"
    "\t.globl\tg_gtmain_arcade_target_time\ng_gtmain_arcade_target_time = s_gtmain_hi_bss + 0x6078\n"
    "\t.globl\tg_gtmain_p1_pad_state\ng_gtmain_p1_pad_state = s_gtmain_hi_bss + 0x6084\n"
    "\t.globl\tg_gtmain_p1_pad_held\ng_gtmain_p1_pad_held = s_gtmain_hi_bss + 0x608a\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\ng_gtmain_p1_pad_pressed = s_gtmain_hi_bss + 0x608c\n"
    "\t.globl\tg_gtmain_aux_pad_state\ng_gtmain_aux_pad_state = s_gtmain_hi_bss + 0x60e4\n"
    "\t.globl\tg_gtmain_p2_pad_state\ng_gtmain_p2_pad_state = s_gtmain_hi_bss + 0x6144\n"
    "\t.globl\tg_gtmain_license_title_buf\ng_gtmain_license_title_buf = s_gtmain_hi_bss + 0x61a4\n"
    "\t.globl\tg_gtmain_loc_string_block\ng_gtmain_loc_string_block = s_gtmain_hi_bss + 0x61c4\n"
    "\t.globl\tg_gtmain_locale_text_bank_off_on\ng_gtmain_locale_text_bank_off_on = g_gtmain_loc_string_block\n"
    "\t.globl\tk_gtos_mc_title_save_replay_jp\nk_gtos_mc_title_save_replay_jp = s_gtmain_hi_bss + 0x61ce\n"
    "\t.globl\tk_gtmain_mc_delete_replay_title\nk_gtmain_mc_delete_replay_title = s_gtmain_hi_bss + 0x61e2\n"
    "\t.globl\tk_gtmain_mc_edit_replay_title\nk_gtmain_mc_edit_replay_title = s_gtmain_hi_bss + 0x61f4\n"
    "\t.globl\tk_gtos_mc_title_load_replay_jp\nk_gtos_mc_title_load_replay_jp = s_gtmain_hi_bss + 0x620d\n"
    "\t.globl\tk_gtos_mc_title_load_ghost_jp\nk_gtos_mc_title_load_ghost_jp = s_gtmain_hi_bss + 0x621d\n"
    "\t.globl\tg_gtmain_eu_mc_opt0_choice_a\ng_gtmain_eu_mc_opt0_choice_a = s_gtmain_hi_bss + 0x6237\n"
    "\t.globl\tg_gtmain_eu_mc_opt0_choice_b\ng_gtmain_eu_mc_opt0_choice_b = s_gtmain_hi_bss + 0x6244\n"
    "\t.globl\tg_gtmain_eu_mc_opt1_choice_a\ng_gtmain_eu_mc_opt1_choice_a = s_gtmain_hi_bss + 0x6251\n"
    "\t.globl\tg_gtmain_eu_mc_opt1_choice_b\ng_gtmain_eu_mc_opt1_choice_b = s_gtmain_hi_bss + 0x625f\n"
    "\t.globl\tg_gtmain_eu_mc_opt2_choice_a\ng_gtmain_eu_mc_opt2_choice_a = s_gtmain_hi_bss + 0x6267\n"
    "\t.globl\tg_gtmain_eu_mc_opt3_choice_b\ng_gtmain_eu_mc_opt3_choice_b = s_gtmain_hi_bss + 0x626b\n"
    "\t.globl\tg_gtmain_eu_mc_prompt0_line_a\ng_gtmain_eu_mc_prompt0_line_a = s_gtmain_hi_bss + 0x62b7\n"
    "\t.globl\tg_gtmain_eu_mc_prompt0_line_b\ng_gtmain_eu_mc_prompt0_line_b = s_gtmain_hi_bss + 0x62cc\n"
    "\t.globl\tg_gtmain_eu_mc_str_choose_other_slot\ng_gtmain_eu_mc_str_choose_other_slot = s_gtmain_hi_bss + 0x62e1\n"
    "\t.globl\tg_gtmain_eu_mc_str_format\ng_gtmain_eu_mc_str_format = s_gtmain_hi_bss + 0x63c8\n"
    "\t.globl\tg_gtmain_eu_mc_str_save_again\ng_gtmain_eu_mc_str_save_again = s_gtmain_hi_bss + 0x64ca\n"
    "\t.globl\tg_gtmain_eu_mc_str_cancel\ng_gtmain_eu_mc_str_cancel = s_gtmain_hi_bss + 0x64e1\n"
    "\t.globl\tg_gtmain_eu_mc_str_load\ng_gtmain_eu_mc_str_load = s_gtmain_hi_bss + 0x64fe\n"
    "\t.globl\tg_gtmain_eu_mc_str_load_again\ng_gtmain_eu_mc_str_load_again = s_gtmain_hi_bss + 0x662d\n"
    "\t.globl\tg_gtmain_eu_mc_str_complete\ng_gtmain_eu_mc_str_complete = s_gtmain_hi_bss + 0x668c\n"
    "\t.globl\tg_gtmain_eu_mc_str_try_again\ng_gtmain_eu_mc_str_try_again = s_gtmain_hi_bss + 0x6726\n"
    "\t.globl\tg_gtmain_eu_mc_str_overwrite\ng_gtmain_eu_mc_str_overwrite = s_gtmain_hi_bss + 0x679d\n"
    "\t.globl\tg_gtmain_eu_str_end_menu_base\ng_gtmain_eu_str_end_menu_base = s_gtmain_hi_bss + 0x6826\n"
    "\t.globl\tg_gtmain_str_results_title\ng_gtmain_str_results_title = s_gtmain_hi_bss + 0x6887\n"
    "\t.globl\tg_gtmain_str_enter_your_name\ng_gtmain_str_enter_your_name = s_gtmain_hi_bss + 0x68a9\n"
    "\t.globl\tg_gtmain_str_total_time\ng_gtmain_str_total_time = s_gtmain_hi_bss + 0x68bf\n"
    "\t.globl\tg_gtmain_str_total_time_2\ng_gtmain_str_total_time_2 = g_gtmain_str_total_time\n"
    "\t.globl\tg_gtmain_eu_str_lap_caption\ng_gtmain_eu_str_lap_caption = s_gtmain_hi_bss + 0x68dd\n"
    "\t.globl\tg_gtmain_eu_str_new_record_caption\ng_gtmain_eu_str_new_record_caption = s_gtmain_hi_bss + 0x68ee\n"
    "\t.globl\tg_gtmain_str_menu_start\ng_gtmain_str_menu_start = s_gtmain_hi_bss + 0x6958\n"
    "\t.globl\tg_gtmain_str_menu_records\ng_gtmain_str_menu_records = s_gtmain_hi_bss + 0x6999\n"
    "\t.globl\tg_rpl_lbl_4\ng_rpl_lbl_4 = s_gtmain_hi_bss + 0x69f9\n"
    "\t.globl\tg_gtmain_str_no_entry\ng_gtmain_str_no_entry = s_gtmain_hi_bss + 0x6a34\n"
    "\t.globl\tg_gtmain_eu_str_press_any_button\ng_gtmain_eu_str_press_any_button = s_gtmain_hi_bss + 0x6ad0\n"
    "\t.globl\tg_gtmain_str_press_any_button\ng_gtmain_str_press_any_button = g_gtmain_eu_str_press_any_button\n"
    "\t.globl\tg_gtmain_str_congratulations\ng_gtmain_str_congratulations = s_gtmain_hi_bss + 0x6ae9\n"
    "\t.globl\tg_gtmain_str_total_credits\ng_gtmain_str_total_credits = s_gtmain_hi_bss + 0x6bc5\n"
    "\t.globl\tg_gtmain_str_pole_position\ng_gtmain_str_pole_position = s_gtmain_hi_bss + 0x6bd4\n"
    "\t.globl\tg_gtmain_eu_str_challenge_400m\ng_gtmain_eu_str_challenge_400m = s_gtmain_hi_bss + 0x6c19\n"
    "\t.globl\tg_gtmain_eu_str_challenge_1000m\ng_gtmain_eu_str_challenge_1000m = s_gtmain_hi_bss + 0x6c2c\n"
    "\t.globl\tg_gtmain_eu_str_challenge_max_speed\ng_gtmain_eu_str_challenge_max_speed = s_gtmain_hi_bss + 0x6c40\n"
    "\t.globl\tg_gtmain_fmt_speed_kmh\ng_gtmain_fmt_speed_kmh = s_gtmain_hi_bss + 0x6cea\n"
    "\t.globl\tg_gtmain_str_start_qualify_prompt\ng_gtmain_str_start_qualify_prompt = s_gtmain_hi_bss + 0x6d4e\n"
    "\t.globl\tg_gtmain_unit_power_ps\ng_gtmain_unit_power_ps = s_gtmain_hi_bss + 0x6de2\n"
    "\t.globl\tg_gtmain_unit_rpm_upper\ng_gtmain_unit_rpm_upper = s_gtmain_hi_bss + 0x6df0\n"
    "\t.globl\tg_gtmain_str_challenge_max_speed_or_eu_rpm\ng_gtmain_str_challenge_max_speed_or_eu_rpm = g_gtmain_unit_rpm_upper\n"
    "\t.globl\tk_gtmain_mc_files_free_fmt\nk_gtmain_mc_files_free_fmt = s_gtmain_hi_bss + 0x6e43\n"
    "\t.globl\tk_gt_tune_group_suspension\nk_gt_tune_group_suspension = s_gtmain_hi_bss + 0x6f65\n"
    "\t.globl\tk_gt_tune_group_engine\nk_gt_tune_group_engine = s_gtmain_hi_bss + 0x6f71\n"
    "\t.globl\tk_gt_tune_group_drivetrain\nk_gt_tune_group_drivetrain = s_gtmain_hi_bss + 0x6f86\n"
    "\t.globl\tk_gt_tune_group_aspiration\nk_gt_tune_group_aspiration = s_gtmain_hi_bss + 0x6f96\n"
    "\t.globl\tk_gt_tune_lbl_tires\nk_gt_tune_lbl_tires = s_gtmain_hi_bss + 0x7054\n"
    "\t.globl\tk_gt_tune_lbl_brake_type\nk_gt_tune_lbl_brake_type = s_gtmain_hi_bss + 0x706d\n"
    "\t.globl\tk_gt_tune_lbl_brake_controller\nk_gt_tune_lbl_brake_controller = s_gtmain_hi_bss + 0x707d\n"
    "\t.globl\tk_gt_tune_lbl_suspension_type\nk_gt_tune_lbl_suspension_type = s_gtmain_hi_bss + 0x7090\n"
    "\t.globl\tk_gt_tune_lbl_computer\nk_gt_tune_lbl_computer = s_gtmain_hi_bss + 0x70a2\n"
    "\t.globl\tk_gt_tune_lbl_turbine_type\nk_gt_tune_lbl_turbine_type = s_gtmain_hi_bss + 0x70ad\n"
    "\t.globl\tk_gt_tune_lbl_na_tuning\nk_gt_tune_lbl_na_tuning = s_gtmain_hi_bss + 0x70bc\n"
    "\t.globl\tk_gt_tune_lbl_gear_type\nk_gt_tune_lbl_gear_type = s_gtmain_hi_bss + 0x70e4\n"
    "\t.globl\tk_gt_tune_lbl_flywheel\nk_gt_tune_lbl_flywheel = s_gtmain_hi_bss + 0x70f3\n"
    "\t.globl\tk_gt_tune_lbl_clutch\nk_gt_tune_lbl_clutch = s_gtmain_hi_bss + 0x7102\n"
    "\t.globl\tk_gt_tune_lbl_drive_shaft\nk_gt_tune_lbl_drive_shaft = s_gtmain_hi_bss + 0x710c\n"
    "\t.globl\tk_gt_tune_lbl_muffler_air_filter\nk_gt_tune_lbl_muffler_air_filter = s_gtmain_hi_bss + 0x711c\n"
    "\t.globl\tk_gt_tune_lbl_intercooler\nk_gt_tune_lbl_intercooler = s_gtmain_hi_bss + 0x7130\n"
    "\t.globl\tg_gtmain_str_ordinal_1st_base\ng_gtmain_str_ordinal_1st_base = s_gtmain_hi_bss + 0x7144\n"
    "\t.globl\tg_gear_label_1\ng_gear_label_1 = s_gtmain_hi_bss + 0x7148\n"
    "\t.globl\tg_gear_label_2\ng_gear_label_2 = s_gtmain_hi_bss + 0x714c\n"
    "\t.globl\tg_gear_label_3\ng_gear_label_3 = s_gtmain_hi_bss + 0x7150\n"
    "\t.globl\tg_gear_label_4\ng_gear_label_4 = s_gtmain_hi_bss + 0x7154\n"
    "\t.globl\tg_gear_label_5\ng_gear_label_5 = s_gtmain_hi_bss + 0x7158\n"
    "\t.globl\tg_gear_label_6\ng_gear_label_6 = s_gtmain_hi_bss + 0x715c\n"
    "\t.globl\tk_gt_tune_lbl_front_stabilizer\nk_gt_tune_lbl_front_stabilizer = s_gtmain_hi_bss + 0x7171\n"
    "\t.globl\tk_gt_tune_lbl_rear_stabilizer\nk_gt_tune_lbl_rear_stabilizer = s_gtmain_hi_bss + 0x7185\n"
    "\t.globl\tk_gt_tune_lbl_normal\nk_gt_tune_lbl_normal = s_gtmain_hi_bss + 0x7199\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hh\nk_gt_tune_lbl_semi_r_hh = s_gtmain_hi_bss + 0x71ad\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_sh\nk_gt_tune_lbl_semi_r_sh = s_gtmain_hi_bss + 0x71be\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_hs\nk_gt_tune_lbl_semi_r_hs = s_gtmain_hi_bss + 0x71cf\n"
    "\t.globl\tk_gt_tune_lbl_semi_r_ss\nk_gt_tune_lbl_semi_r_ss = s_gtmain_hi_bss + 0x71e0\n"
    "\t.globl\tk_gt_tune_lbl_racing_hh\nk_gt_tune_lbl_racing_hh = s_gtmain_hi_bss + 0x71f1\n"
    "\t.globl\tk_gt_tune_lbl_racing_sh\nk_gt_tune_lbl_racing_sh = s_gtmain_hi_bss + 0x7201\n"
    "\t.globl\tk_gt_tune_lbl_racing_hs\nk_gt_tune_lbl_racing_hs = s_gtmain_hi_bss + 0x7211\n"
    "\t.globl\tk_gt_tune_lbl_racing_ss\nk_gt_tune_lbl_racing_ss = s_gtmain_hi_bss + 0x7221\n"
    "\t.globl\tk_gt_tune_lbl_racing\nk_gt_tune_lbl_racing = s_gtmain_hi_bss + 0x7231\n"
    "\t.globl\tk_gt_tune_lbl_sports\nk_gt_tune_lbl_sports = s_gtmain_hi_bss + 0x723e\n"
    "\t.globl\tk_gt_tune_lbl_semi_racing\nk_gt_tune_lbl_semi_racing = s_gtmain_hi_bss + 0x7248\n"
    "\t.globl\tk_gt_tune_lbl_racing_support\nk_gt_tune_lbl_racing_support = s_gtmain_hi_bss + 0x7255\n"
    "\t.globl\tk_gt_tune_lbl_soft\nk_gt_tune_lbl_soft = s_gtmain_hi_bss + 0x7264\n"
    "\t.globl\tk_gt_tune_lbl_medium\nk_gt_tune_lbl_medium = s_gtmain_hi_bss + 0x726c\n"
    "\t.globl\tk_gt_tune_lbl_hard\nk_gt_tune_lbl_hard = s_gtmain_hi_bss + 0x7273\n"
    "\t.globl\tk_gt_tune_lbl_tuned_rom\nk_gt_tune_lbl_tuned_rom = s_gtmain_hi_bss + 0x7278\n"
    "\t.globl\tk_gt_tune_lbl_spec1\nk_gt_tune_lbl_spec1 = s_gtmain_hi_bss + 0x728a\n"
    "\t.globl\tk_gt_tune_lbl_spec2\nk_gt_tune_lbl_spec2 = s_gtmain_hi_bss + 0x7294\n"
    "\t.globl\tk_gt_tune_lbl_spec3\nk_gt_tune_lbl_spec3 = s_gtmain_hi_bss + 0x729e\n"
    "\t.globl\tk_gt_tune_lbl_spec4\nk_gt_tune_lbl_spec4 = s_gtmain_hi_bss + 0x72a8\n"
    "\t.globl\tk_gt_tune_lbl_stage1\nk_gt_tune_lbl_stage1 = s_gtmain_hi_bss + 0x72b2\n"
    "\t.globl\tk_gt_tune_lbl_stage2\nk_gt_tune_lbl_stage2 = s_gtmain_hi_bss + 0x72ba\n"
    "\t.globl\tk_gt_tune_lbl_stage3\nk_gt_tune_lbl_stage3 = s_gtmain_hi_bss + 0x72c2\n"
    "\t.globl\tk_gt_tune_lbl_close\nk_gt_tune_lbl_close = s_gtmain_hi_bss + 0x72ca\n"
    "\t.globl\tk_gt_tune_lbl_super_close\nk_gt_tune_lbl_super_close = s_gtmain_hi_bss + 0x72d6\n"
    "\t.globl\tk_gt_tune_lbl_single\nk_gt_tune_lbl_single = s_gtmain_hi_bss + 0x72e8\n"
    "\t.globl\tk_gt_tune_lbl_twin\nk_gt_tune_lbl_twin = s_gtmain_hi_bss + 0x72f0\n"
    "\t.globl\tk_gt_tune_lbl_triple\nk_gt_tune_lbl_triple = s_gtmain_hi_bss + 0x72f8\n"
    "\t.globl\tk_gt_tune_lbl_carbon\nk_gt_tune_lbl_carbon = s_gtmain_hi_bss + 0x7301\n"
    "\t.globl\tk_gtmain_mc_save_game_label\nk_gtmain_mc_save_game_label = s_gtmain_hi_bss + 0x730d\n"
    "\t.globl\tk_gtmain_mc_load_game_label\nk_gtmain_mc_load_game_label = s_gtmain_hi_bss + 0x7320\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_label\nk_gtmain_eu_mc_new_file_label = s_gtmain_hi_bss + 0x7331\n"
    "\t.globl\tk_gtmain_replay_list_str_new_file\nk_gtmain_replay_list_str_new_file = k_gtmain_eu_mc_new_file_label\n"
    "\t.globl\tk_gtmain_eu_mc_exit_label\nk_gtmain_eu_mc_exit_label = s_gtmain_hi_bss + 0x7345\n"
    "\t.globl\tk_gtmain_replay_list_str_exit\nk_gtmain_replay_list_str_exit = k_gtmain_eu_mc_exit_label\n"
    "\t.globl\tk_gtmain_replay_list_str_ok\nk_gtmain_replay_list_str_ok = s_gtmain_hi_bss + 0x7351\n"
    "\t.globl\tk_gtmain_replay_str_time_attack\nk_gtmain_replay_str_time_attack = s_gtmain_hi_bss + 0x7359\n"
    "\t.globl\tk_gtmain_replay_str_0_400m\nk_gtmain_replay_str_0_400m = s_gtmain_hi_bss + 0x736d\n"
    "\t.globl\tk_gtmain_replay_str_0_1000m\nk_gtmain_replay_str_0_1000m = s_gtmain_hi_bss + 0x7373\n"
    "\t.globl\tk_gtmain_replay_str_max_speed\nk_gtmain_replay_str_max_speed = s_gtmain_hi_bss + 0x737a\n"
    "\t.globl\tk_gtmain_replay_str_test_course\nk_gtmain_replay_str_test_course = s_gtmain_hi_bss + 0x739e\n"
    "\t.globl\tg_gtmain_str_test_course\ng_gtmain_str_test_course = k_gtmain_replay_str_test_course\n"
    "\t.globl\tk_gtmain_replay_str_license\nk_gtmain_replay_str_license = s_gtmain_hi_bss + 0x73b1\n"
    "\t.globl\tk_gtmain_replay_fmt_license_b\nk_gtmain_replay_fmt_license_b = s_gtmain_hi_bss + 0x73ba\n"
    "\t.globl\tk_gtmain_replay_fmt_license_a\nk_gtmain_replay_fmt_license_a = s_gtmain_hi_bss + 0x73c8\n"
    "\t.globl\tk_gtmain_replay_fmt_license_ia\nk_gtmain_replay_fmt_license_ia = s_gtmain_hi_bss + 0x73d6\n"
    "\t.globl\tk_gtmain_mc_other_car_file_txt\nk_gtmain_mc_other_car_file_txt = s_gtmain_hi_bss + 0x73e5\n"
    "\t.globl\tk_gtmain_mc_missing_parts_txt\nk_gtmain_mc_missing_parts_txt = s_gtmain_hi_bss + 0x740a\n"
    "\t.globl\tk_gtmain_mc_can_load_txt\nk_gtmain_mc_can_load_txt = s_gtmain_hi_bss + 0x7426\n"
    "\t.globl\tk_gtmain_eu_mc_overwrite_txt\nk_gtmain_eu_mc_overwrite_txt = s_gtmain_hi_bss + 0x743a\n"
    "\t.globl\tg_mc_act_0\ng_mc_act_0 = k_gtmain_eu_mc_overwrite_txt\n"
    "\t.globl\tk_gtmain_eu_mc_cancel_txt\nk_gtmain_eu_mc_cancel_txt = s_gtmain_hi_bss + 0x7449\n"
    "\t.globl\tg_mc_act_7\ng_mc_act_7 = k_gtmain_eu_mc_cancel_txt\n"
    "\t.globl\tk_gtmain_eu_mc_new_file_txt\nk_gtmain_eu_mc_new_file_txt = s_gtmain_hi_bss + 0x7451\n"
    "\t.globl\tg_mc_act_6\ng_mc_act_6 = k_gtmain_eu_mc_new_file_txt\n"
    "\t.globl\tg_mc_act_8\ng_mc_act_8 = s_gtmain_hi_bss + 0x7465\n"
    "\t.globl\tg_mc_act_1\ng_mc_act_1 = s_gtmain_hi_bss + 0x746f\n"
    "\t.globl\tg_mc_act_2\ng_mc_act_2 = s_gtmain_hi_bss + 0x7479\n"
    "\t.globl\tg_mc_act_4\ng_mc_act_4 = s_gtmain_hi_bss + 0x7488\n"
    "\t.globl\tg_mc_act_3\ng_mc_act_3 = s_gtmain_hi_bss + 0x74aa\n"
    "\t.globl\tg_mc_act_5\ng_mc_act_5 = s_gtmain_hi_bss + 0x74bc\n"
    "\t.globl\tg_gtmain_eu_mc_replay_blocks_hdr\ng_gtmain_eu_mc_replay_blocks_hdr = s_gtmain_hi_bss + 0x74e3\n"
    "\t.globl\tk_gtos_replay_delete_prompt\nk_gtos_replay_delete_prompt = s_gtmain_hi_bss + 0x7520\n"
    "\t.globl\tg_gtmain_str_mc_need_sector_fmt\ng_gtmain_str_mc_need_sector_fmt = s_gtmain_hi_bss + 0x755b\n"
    "\t.globl\tg_gtmain_str_mc_sector_free_fmt\ng_gtmain_str_mc_sector_free_fmt = s_gtmain_hi_bss + 0x7575\n"
    "\t.globl\tk_gtmain_replay_str_sector_unit\nk_gtmain_replay_str_sector_unit = s_gtmain_hi_bss + 0x759c\n"
    "\t.globl\tk_gtmain_mc_slot_number_fmt\nk_gtmain_mc_slot_number_fmt = s_gtmain_hi_bss + 0x75a4\n"
    "\t.globl\tg_gtmain_str_cup_spot_race\ng_gtmain_str_cup_spot_race = s_gtmain_hi_bss + 0x75ab\n"
    "\t.globl\tg_gtmain_str_cup_sunday\ng_gtmain_str_cup_sunday = s_gtmain_hi_bss + 0x75bd\n"
    "\t.globl\tg_gtmain_str_cup_clubman\ng_gtmain_str_cup_clubman = s_gtmain_hi_bss + 0x75c9\n"
    "\t.globl\tg_gtmain_str_cup_gt\ng_gtmain_str_cup_gt = s_gtmain_hi_bss + 0x75d6\n"
    "\t.globl\tg_gtmain_str_cup_gt_i\ng_gtmain_str_cup_gt_i = s_gtmain_hi_bss + 0x75de\n"
    "\t.globl\tg_gtmain_str_cup_normal_car\ng_gtmain_str_cup_normal_car = s_gtmain_hi_bss + 0x75e8\n"
    "\t.globl\tg_gtmain_str_cup_tuned_car\ng_gtmain_str_cup_tuned_car = s_gtmain_hi_bss + 0x75f8\n"
    "\t.globl\tg_gtmain_str_cup_light_weight\ng_gtmain_str_cup_light_weight = s_gtmain_hi_bss + 0x760d\n"
    "\t.globl\tg_gtmain_str_cup_ff\ng_gtmain_str_cup_ff = s_gtmain_hi_bss + 0x761b\n"
    "\t.globl\tg_gtmain_str_cup_fr\ng_gtmain_str_cup_fr = s_gtmain_hi_bss + 0x7623\n"
    "\t.globl\tg_gtmain_str_cup_4wd\ng_gtmain_str_cup_4wd = s_gtmain_hi_bss + 0x762b\n"
    "\t.globl\tg_gtmain_str_cup_mega\ng_gtmain_str_cup_mega = s_gtmain_hi_bss + 0x7635\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_us\ng_gtmain_str_cup_jp_vs_us = s_gtmain_hi_bss + 0x763f\n"
    "\t.globl\tg_gtmain_str_cup_jp_vs_uk\ng_gtmain_str_cup_jp_vs_uk = s_gtmain_hi_bss + 0x7653\n"
    "\t.globl\tg_gtmain_str_cup_us_vs_uk\ng_gtmain_str_cup_us_vs_uk = s_gtmain_hi_bss + 0x7666\n"
    "\t.globl\tg_gtmain_str_cup_g_valley_300\ng_gtmain_str_cup_g_valley_300 = s_gtmain_hi_bss + 0x7674\n"
    "\t.globl\tg_gtmain_str_cup_all_night_1\ng_gtmain_str_cup_all_night_1 = s_gtmain_hi_bss + 0x7684\n"
    "\t.globl\tg_gtmain_str_cup_all_night_2\ng_gtmain_str_cup_all_night_2 = s_gtmain_hi_bss + 0x7692\n"
    "\t.globl\tg_gtmain_str_menu_ghost\ng_gtmain_str_menu_ghost = s_gtmain_hi_bss + 0x76a1\n"
    "\t.globl\tg_gtmain_eu_hud_locale_text_bank\ng_gtmain_eu_hud_locale_text_bank = s_gtmain_hi_bss + 0x76b4\n"
    "\t.globl\tk_gtmain_hud_at_label\nk_gtmain_hud_at_label = s_gtmain_hi_bss + 0x76ef\n"
    "\t.globl\tg_gtmain_eu_str_license_at\ng_gtmain_eu_str_license_at = k_gtmain_hud_at_label\n"
    "\t.globl\tg_gtmain_str_pause_continue\ng_gtmain_str_pause_continue = s_gtmain_hi_bss + 0x771f\n"
    "\t.globl\tg_gtmain_str_hud_fastest_lap\ng_gtmain_str_hud_fastest_lap = s_gtmain_hi_bss + 0x7729\n"
    "\t.globl\tg_gtmain_str_pause_ghost\ng_gtmain_str_pause_ghost = s_gtmain_hi_bss + 0x7789\n"
    "\t.globl\tg_gtmain_eu_str_goal_time\ng_gtmain_eu_str_goal_time = s_gtmain_hi_bss + 0x77c8\n"
    "\t.globl\tk_gtmain_hud_lap_label\nk_gtmain_hud_lap_label = s_gtmain_hi_bss + 0x77d2\n"
    "\t.globl\tg_gtmain_str_hud_lap_time\ng_gtmain_str_hud_lap_time = s_gtmain_hi_bss + 0x77d9\n"
    "\t.globl\tg_gtmain_str_license_prefix\ng_gtmain_str_license_prefix = s_gtmain_hi_bss + 0x77ea\n"
    "\t.globl\tg_gtmain_jp_license_exam_label\ng_gtmain_jp_license_exam_label = s_gtmain_hi_bss + 0x77f3\n"
    "\t.globl\tg_gtmain_eu_str_license_test\ng_gtmain_eu_str_license_test = g_gtmain_jp_license_exam_label\n"
    "\t.globl\tg_gtmain_eu_str_loading\ng_gtmain_eu_str_loading = s_gtmain_hi_bss + 0x7808\n"
    "\t.globl\tk_gtmain_hud_mt_label\nk_gtmain_hud_mt_label = s_gtmain_hi_bss + 0x781d\n"
    "\t.globl\tg_gtmain_hud_pause_str_pad\ng_gtmain_hud_pause_str_pad = s_gtmain_hi_bss + 0x784d\n"
    "\t.globl\tg_gtmain_str_pause_pit_in\ng_gtmain_str_pause_pit_in = s_gtmain_hi_bss + 0x7857\n"
    "\t.globl\tg_gtmain_eu_str_hud_replay\ng_gtmain_eu_str_hud_replay = s_gtmain_hi_bss + 0x78b1\n"
    "\t.globl\tg_gtmain_str_pause_skip_qualify\ng_gtmain_str_pause_skip_qualify = s_gtmain_hi_bss + 0x78de\n"
    "\t.globl\tg_gtmain_str_pause_start_finals\ng_gtmain_str_pause_start_finals = s_gtmain_hi_bss + 0x7902\n"
    "\t.globl\tg_gtmain_str_pause_start_qualify\ng_gtmain_str_pause_start_qualify = s_gtmain_hi_bss + 0x7913\n"
    "\t.globl\tsession_text\nsession_text = s_gtmain_hi_bss + 0x7929\n"
    "\t.globl\tg_gtmain_str_hud_total_record\ng_gtmain_str_hud_total_record = s_gtmain_hi_bss + 0x7981\n"
    "\t.globl\ttotal_time_label\ntotal_time_label = s_gtmain_hi_bss + 0x798f\n"
    "\t.globl\tg_gtmain_session_max_speed\ng_gtmain_session_max_speed = s_gtmain_hi_bss + 0x7a04\n"
    "\t.globl\tg_gtmain_eu_speed_test_max_speed\ng_gtmain_eu_speed_test_max_speed = g_gtmain_session_max_speed\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\ng_gtmain_p1_battle_finish_time = s_gtmain_hi_bss + 0x7a08\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\ng_gtmain_best_lap_record_ms = s_gtmain_hi_bss + 0x7a0c\n"
    "\t.globl\tg_gtmain_best_total_record_ms\ng_gtmain_best_total_record_ms = s_gtmain_hi_bss + 0x7a10\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\ng_gtmain_dist_checkpoint_times = s_gtmain_hi_bss + 0x7a14\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\ng_gtmain_p2_battle_finish_time = s_gtmain_hi_bss + 0x7a28\n"
    "\t.globl\tg_gtmain_lap_times_ms\ng_gtmain_lap_times_ms = s_gtmain_hi_bss + 0x7a34\n"
    "\t.globl\tg_gtmain_eu_speed_test_goal_time\ng_gtmain_eu_speed_test_goal_time = g_gtmain_lap_times_ms\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\ng_gtmain_new_best_lap_flag = s_gtmain_hi_bss + 0x7bc4\n"
    "\t.globl\tg_gtmain_new_total_record_flag\ng_gtmain_new_total_record_flag = s_gtmain_hi_bss + 0x7bc5\n"
    "\t.globl\ttotal_time_ms\ntotal_time_ms = s_gtmain_hi_bss + 0x7bc8\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = s_gtmain_hi_bss + 0x7bcc\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\ng_gtmain_menu_root_ctx = s_gtmain_hi_bss + 0x7bd4\n"
    "\t.globl\tg_gtmain_eu_menu_root_state\ng_gtmain_eu_menu_root_state = g_gtmain_menu_root_ctx\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\ng_gtmain_pit_dialog_open_flag = s_gtmain_hi_bss + 0x7cd4\n"
    "\t.globl\tg_gtmain_pit_dialog_width\ng_gtmain_pit_dialog_width = s_gtmain_hi_bss + 0x7cde\n"
    "\t.globl\tg_gtmain_pit_dialog_height\ng_gtmain_pit_dialog_height = s_gtmain_hi_bss + 0x7ce0\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\ng_gtmain_pit_dialog_margin_y = s_gtmain_hi_bss + 0x7ce2\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\ng_gtmain_pit_dialog_row_step = s_gtmain_hi_bss + 0x7ce4\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\ng_gtmain_pit_dialog_scroll_pos = s_gtmain_hi_bss + 0x7ce6\n"
    "\t.globl\tg_gtmain_pitmenu_locale_text_bank\ng_gtmain_pitmenu_locale_text_bank = s_gtmain_hi_bss + 0x7cf4\n"
    "\t.globl\tg_gtmain_str_tune_change_parts_title\ng_gtmain_str_tune_change_parts_title = s_gtmain_hi_bss + 0x7d6d\n"
    "\t.globl\tk_gt_tune_title_stabilizer\nk_gt_tune_title_stabilizer = s_gtmain_hi_bss + 0x7df9\n"
    "\t.globl\tk_gt_tune_title_brake_balance\nk_gt_tune_title_brake_balance = s_gtmain_hi_bss + 0x7e15\n"
    "\t.globl\tk_gt_tune_title_tires\nk_gt_tune_title_tires = s_gtmain_hi_bss + 0x7e87\n"
    "\t.globl\tk_gt_tune_title_brake_type\nk_gt_tune_title_brake_type = s_gtmain_hi_bss + 0x7e9f\n"
    "\t.globl\tk_gt_tune_title_suspension_type\nk_gt_tune_title_suspension_type = s_gtmain_hi_bss + 0x7eba\n"
    "\t.globl\tk_gt_tune_title_computer\nk_gt_tune_title_computer = s_gtmain_hi_bss + 0x7ed7\n"
    "\t.globl\tk_gt_tune_title_turbine_type\nk_gt_tune_title_turbine_type = s_gtmain_hi_bss + 0x7eeb\n"
    "\t.globl\tk_gt_tune_title_na_tuning\nk_gt_tune_title_na_tuning = s_gtmain_hi_bss + 0x7f01\n"
    "\t.globl\tk_gt_tune_title_gear_type\nk_gt_tune_title_gear_type = s_gtmain_hi_bss + 0x7f1f\n"
    "\t.globl\tk_gt_tune_title_flywheel\nk_gt_tune_title_flywheel = s_gtmain_hi_bss + 0x7f3d\n"
    "\t.globl\tk_gt_tune_title_clutch\nk_gt_tune_title_clutch = s_gtmain_hi_bss + 0x7f5c\n"
    "\t.globl\tk_gt_tune_title_drive_shaft\nk_gt_tune_title_drive_shaft = s_gtmain_hi_bss + 0x7f75\n"
    "\t.globl\tk_gt_tune_title_muffler\nk_gt_tune_title_muffler = s_gtmain_hi_bss + 0x7f94\n"
    "\t.globl\tk_gt_tune_title_intercooler\nk_gt_tune_title_intercooler = s_gtmain_hi_bss + 0x7fb5\n"
    "\t.globl\tk_gtmain_mc_delete_setting_title\nk_gtmain_mc_delete_setting_title = s_gtmain_hi_bss + 0x7fd5\n"
    "\t.globl\tk_gtmain_mc_save_setting_title\nk_gtmain_mc_save_setting_title = s_gtmain_hi_bss + 0x7fec\n"
    "\t.globl\tk_gtmain_mc_load_setting_title\nk_gtmain_mc_load_setting_title = s_gtmain_hi_bss + 0x8004\n"
    "\t.globl\tk_gt_tune_desc_default_parts\nk_gt_tune_desc_default_parts = s_gtmain_hi_bss + 0x8031\n"
    "\t.globl\tg_gtmain_eu_str_change_parts_help\ng_gtmain_eu_str_change_parts_help = s_gtmain_hi_bss + 0x8155\n"
    "\t.globl\tg_gtmain_eu_str_tune_setup_help\ng_gtmain_eu_str_tune_setup_help = s_gtmain_hi_bss + 0x8174\n"
    "\t.globl\tk_gt_tune_cur_tires\nk_gt_tune_cur_tires = s_gtmain_hi_bss + 0x8289\n"
    "\t.globl\tk_gt_tune_cur_brake_type\nk_gt_tune_cur_brake_type = s_gtmain_hi_bss + 0x829d\n"
    "\t.globl\tk_gt_tune_cur_brake_controller\nk_gt_tune_cur_brake_controller = s_gtmain_hi_bss + 0x82b0\n"
    "\t.globl\tk_gt_tune_cur_suspension_type\nk_gt_tune_cur_suspension_type = s_gtmain_hi_bss + 0x82c3\n"
    "\t.globl\tk_gt_tune_cur_stabilizers\nk_gt_tune_cur_stabilizers = s_gtmain_hi_bss + 0x82dc\n"
    "\t.globl\tk_gt_tune_cur_computer\nk_gt_tune_cur_computer = s_gtmain_hi_bss + 0x82f8\n"
    "\t.globl\tk_gt_tune_cur_turbine_type\nk_gt_tune_cur_turbine_type = s_gtmain_hi_bss + 0x830d\n"
    "\t.globl\tk_gt_tune_cur_na_tuning\nk_gt_tune_cur_na_tuning = s_gtmain_hi_bss + 0x8324\n"
    "\t.globl\tk_gt_tune_cur_gear_type\nk_gt_tune_cur_gear_type = s_gtmain_hi_bss + 0x8345\n"
    "\t.globl\tk_gt_tune_cur_flywheel\nk_gt_tune_cur_flywheel = s_gtmain_hi_bss + 0x835d\n"
    "\t.globl\tk_gt_tune_cur_clutch\nk_gt_tune_cur_clutch = s_gtmain_hi_bss + 0x8377\n"
    "\t.globl\tk_gt_tune_cur_drive_shaft\nk_gt_tune_cur_drive_shaft = s_gtmain_hi_bss + 0x838b\n"
    "\t.globl\tk_gt_tune_cur_muffler\nk_gt_tune_cur_muffler = s_gtmain_hi_bss + 0x83a6\n"
    "\t.globl\tk_gt_tune_cur_intercooler\nk_gt_tune_cur_intercooler = s_gtmain_hi_bss + 0x83ca\n"
    "\t.globl\tk_gt_tune_desc_semi_racing_tires\nk_gt_tune_desc_semi_racing_tires = s_gtmain_hi_bss + 0x8541\n"
    "\t.globl\tk_gt_tune_desc_racing_tires\nk_gt_tune_desc_racing_tires = s_gtmain_hi_bss + 0x8564\n"
    "\t.globl\tk_gt_tune_desc_carbon_brake_pads\nk_gt_tune_desc_carbon_brake_pads = s_gtmain_hi_bss + 0x857b\n"
    "\t.globl\tk_gt_tune_desc_brake_balance\nk_gt_tune_desc_brake_balance = s_gtmain_hi_bss + 0x859e\n"
    "\t.globl\tk_gt_tune_desc_susp_street_spec\nk_gt_tune_desc_susp_street_spec = s_gtmain_hi_bss + 0x85cc\n"
    "\t.globl\tk_gt_tune_desc_susp_circuit_spec\nk_gt_tune_desc_susp_circuit_spec = s_gtmain_hi_bss + 0x85e1\n"
    "\t.globl\tk_gt_tune_desc_susp_full_custom\nk_gt_tune_desc_susp_full_custom = s_gtmain_hi_bss + 0x85f8\n"
    "\t.globl\tk_gt_tune_desc_stabilizer_roll\nk_gt_tune_desc_stabilizer_roll = s_gtmain_hi_bss + 0x861c\n"
    "\t.globl\tk_gt_tune_desc_sports_computer\nk_gt_tune_desc_sports_computer = s_gtmain_hi_bss + 0x8639\n"
    "\t.globl\tk_gt_tune_desc_lightly_modified\nk_gt_tune_desc_lightly_modified = s_gtmain_hi_bss + 0x8656\n"
    "\t.globl\tk_gt_tune_desc_turbo_racing\nk_gt_tune_desc_turbo_racing = s_gtmain_hi_bss + 0x866c\n"
    "\t.globl\tk_gt_tune_desc_turbo_0_400\nk_gt_tune_desc_turbo_0_400 = s_gtmain_hi_bss + 0x8695\n"
    "\t.globl\tk_gt_tune_desc_turbo_max_speed\nk_gt_tune_desc_turbo_max_speed = s_gtmain_hi_bss + 0x86b9\n"
    "\t.globl\tk_gt_tune_desc_na_light_racing\nk_gt_tune_desc_na_light_racing = s_gtmain_hi_bss + 0x8713\n"
    "\t.globl\tk_gt_tune_desc_na_heavy_racing\nk_gt_tune_desc_na_heavy_racing = s_gtmain_hi_bss + 0x8737\n"
    "\t.globl\tk_gt_tune_desc_gear_close_ratio\nk_gt_tune_desc_gear_close_ratio = s_gtmain_hi_bss + 0x875f\n"
    "\t.globl\tk_gt_tune_desc_gear_super_close\nk_gt_tune_desc_gear_super_close = s_gtmain_hi_bss + 0x8781\n"
    "\t.globl\tk_gt_tune_desc_gear_full_custom\nk_gt_tune_desc_gear_full_custom = s_gtmain_hi_bss + 0x87a9\n"
    "\t.globl\tk_gt_tune_desc_flywheel_response\nk_gt_tune_desc_flywheel_response = s_gtmain_hi_bss + 0x87c9\n"
    "\t.globl\tk_gt_tune_desc_clutch_power\nk_gt_tune_desc_clutch_power = s_gtmain_hi_bss + 0x87ea\n"
    "\t.globl\tk_gt_tune_desc_clutch_twin_blade\nk_gt_tune_desc_clutch_twin_blade = s_gtmain_hi_bss + 0x87fe\n"
    "\t.globl\tk_gt_tune_desc_clutch_triple_blade\nk_gt_tune_desc_clutch_triple_blade = s_gtmain_hi_bss + 0x8820\n"
    "\t.globl\tk_gt_tune_desc_carbon_prop_shaft\nk_gt_tune_desc_carbon_prop_shaft = s_gtmain_hi_bss + 0x8844\n"
    "\t.globl\tk_gt_tune_desc_muffler_sports\nk_gt_tune_desc_muffler_sports = s_gtmain_hi_bss + 0x8865\n"
    "\t.globl\tk_gt_tune_desc_muffler_competition\nk_gt_tune_desc_muffler_competition = s_gtmain_hi_bss + 0x887f\n"
    "\t.globl\tk_gt_tune_desc_muffler_racing\nk_gt_tune_desc_muffler_racing = s_gtmain_hi_bss + 0x889c\n"
    "\t.globl\tk_gt_tune_desc_intercooler_high_cap\nk_gt_tune_desc_intercooler_high_cap = s_gtmain_hi_bss + 0x88c0\n"
    "\t.globl\tg_gtmain_tune_active_part_id\ng_gtmain_tune_active_part_id = s_gtmain_hi_bss + 0x88e4\n"
    "\t.globl\tg_gtmain_tune_active_slot_index\ng_gtmain_tune_active_slot_index = g_gtmain_tune_active_part_id\n"
    "\t.globl\tg_gtmain_pit_menu_status\ng_gtmain_pit_menu_status = s_gtmain_hi_bss + 0x88e8\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = s_gtmain_hi_bss + 0x88f4\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\ng_gtmain_mc_replay_buf_ptr = g_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = s_gtmain_hi_bss + 0x88f8\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\ng_gtmain_kb_text_buffer = s_gtmain_hi_bss + 0x8904\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\ng_gtmain_tune_car_spec_ptr = s_gtmain_hi_bss + 0x8924\n"
    "\t.globl\tg_gtmain_tune_car_setup_ptr\ng_gtmain_tune_car_setup_ptr = g_gtmain_tune_car_spec_ptr\n"
    "\t.globl\tg_gtmain_eu_current_car_ptr\ng_gtmain_eu_current_car_ptr = s_gtmain_hi_bss + 0x8928\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\ng_gtmain_tune_car_record_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_tune_car_parts_ptr\ng_gtmain_tune_car_parts_ptr = g_gtmain_eu_current_car_ptr\n"
    "\t.globl\tg_gtmain_eu_owned_parts_ptr\ng_gtmain_eu_owned_parts_ptr = s_gtmain_hi_bss + 0x892c\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_eu_owned_parts_ptr\n"
    "\t.globl\tg_gtmain_eu_default_parts_buf\ng_gtmain_eu_default_parts_buf = s_gtmain_hi_bss + 0x8930\n"
    "\t.globl\tg_gtmain_tune_group0_mask\ng_gtmain_tune_group0_mask = g_gtmain_eu_default_parts_buf\n"
    "\t.globl\tg_gtmain_tune_group1_mask\ng_gtmain_tune_group1_mask = s_gtmain_hi_bss + 0x8931\n"
    "\t.globl\tg_gtmain_tune_group2_mask\ng_gtmain_tune_group2_mask = s_gtmain_hi_bss + 0x8932\n"
    "\t.globl\tg_gtmain_tune_group3_mask\ng_gtmain_tune_group3_mask = s_gtmain_hi_bss + 0x8933\n"
    "\t.globl\tg_gtmain_tuning_active_flag\ng_gtmain_tuning_active_flag = s_gtmain_hi_bss + 0x8934\n"
    "\t.globl\tg_rpl_title\ng_rpl_title = s_gtmain_hi_bss + 0x89a7\n"
    "\t.globl\tg_rpl_lbl_3\ng_rpl_lbl_3 = s_gtmain_hi_bss + 0x89b5\n"
    "\t.globl\tg_rpl_lbl_0\ng_rpl_lbl_0 = s_gtmain_hi_bss + 0x8a08\n"
    "\t.globl\tg_rpl_lbl_1\ng_rpl_lbl_1 = s_gtmain_hi_bss + 0x8a1e\n"
    "\t.globl\tg_rpl_lbl_2\ng_rpl_lbl_2 = s_gtmain_hi_bss + 0x8a3e\n"
    "\t.globl\tg_rpl_desc_0\ng_rpl_desc_0 = s_gtmain_hi_bss + 0x8a56\n"
    "\t.globl\tg_rpl_desc_1\ng_rpl_desc_1 = s_gtmain_hi_bss + 0x8a6a\n"
    "\t.globl\tg_rpl_desc_2\ng_rpl_desc_2 = s_gtmain_hi_bss + 0x8a88\n"
    "\t.globl\tg_rpl_desc_4\ng_rpl_desc_4 = s_gtmain_hi_bss + 0x8aa6\n"
    "\t.globl\tg_rpl_desc_3\ng_rpl_desc_3 = s_gtmain_hi_bss + 0x8aad\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\ng_gtmain_phys_dt_fixed = s_gtmain_hi_bss + 0x93d8\n"
    "\t.globl\tframe_rate\nframe_rate = s_gtmain_hi_bss + 0x93dc\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\ng_gtmain_course_line_tbl_ptr = s_gtmain_hi_bss + 0x93e0\n"
    "\t.globl\tg_gtmain_race_ctrl_state\ng_gtmain_race_ctrl_state = s_gtmain_hi_bss + 0x93e4\n"
    "\t.globl\tg_gtmain_aero_drag_curve\ng_gtmain_aero_drag_curve = s_gtmain_hi_bss + 0x93f4\n"
    "\t.globl\tg_gtmain_coll_buf_idx\ng_gtmain_coll_buf_idx = s_gtmain_hi_bss + 0x9404\n"
    "\t.globl\tg_gtmain_coll_contact_edge\ng_gtmain_coll_contact_edge = s_gtmain_hi_bss + 0x9414\n"
    "\t.globl\tg_gtmain_coll_contact_face\ng_gtmain_coll_contact_face = s_gtmain_hi_bss + 0x9434\n"
    "\t.globl\tg_gtmain_coll_local_corners\ng_gtmain_coll_local_corners = s_gtmain_hi_bss + 0x9454\n"
    "\t.globl\tg_gtmain_coll_corner_valid\ng_gtmain_coll_corner_valid = s_gtmain_hi_bss + 0x9bd4\n"
    "\t.globl\tg_gtmain_coll_toi_frac\ng_gtmain_coll_toi_frac = s_gtmain_hi_bss + 0x9cc4\n"
    "\t.globl\tg_gtmain_cars_by_rank\ng_gtmain_cars_by_rank = s_gtmain_hi_bss + 0x9d04\n"
    "\t.globl\tg_gtmain_prim_buf_size\ng_gtmain_prim_buf_size = s_gtmain_hi_bss + 0x9d0c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmain_hi_bss + 0x9d10\n"
    "\t.globl\tg_gtmain_prim_alloc_ptr\ng_gtmain_prim_alloc_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmain_eu_gpu_prim_cursor\ng_gtmain_eu_gpu_prim_cursor = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmain_prim_buf_end\ng_gtmain_prim_buf_end = s_gtmain_hi_bss + 0x9d14\n"
    "\t.globl\tg_gtmain_prim_buf_bases\ng_gtmain_prim_buf_bases = s_gtmain_hi_bss + 0x9d1c\n"
    "\t.globl\tg_gtmain_prim_buf_idx\ng_gtmain_prim_buf_idx = s_gtmain_hi_bss + 0x9d24\n"
    "\t.globl\tg_gtmain_disp_state\ng_gtmain_disp_state = s_gtmain_hi_bss + 0x9d34\n"
    "\t.globl\tg_gtmain_eu_frame_timing_buf\ng_gtmain_eu_frame_timing_buf = g_gtmain_disp_state\n"
    "\t.globl\tg_gtmain_back_buffer_idx\ng_gtmain_back_buffer_idx = s_gtmain_hi_bss + 0x9e2c\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtmain_hi_bss + 0x9e30\n"
    "\t.globl\tg_gtmain_front_buffer_idx\ng_gtmain_front_buffer_idx = g_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\ng_gtmain_disp_mask_state = s_gtmain_hi_bss + 0x9e34\n"
    "\t.globl\tg_gtmain_video_rate_div\ng_gtmain_video_rate_div = s_gtmain_hi_bss + 0x9e38\n"
    "\t.globl\tg_gtmain_camera_view_basis\ng_gtmain_camera_view_basis = s_gtmain_hi_bss + 0x9e44\n"
    "\t.globl\tg_gtmain_font_state\ng_gtmain_font_state = s_gtmain_hi_bss + 0x9f34\n"
    "\t.globl\tg_gtmain_font_base_tpage\ng_gtmain_font_base_tpage = s_gtmain_hi_bss + 0x9f3c\n"
    "\t.globl\tg_gtmain_font_color_cmd\ng_gtmain_font_color_cmd = s_gtmain_hi_bss + 0x9f40\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\ng_gtmain_font_color_hi_bytes = s_gtmain_hi_bss + 0x9f42\n"
    "\t.globl\tg_gtmain_font_gpu_code\ng_gtmain_font_gpu_code = s_gtmain_hi_bss + 0x9f43\n"
    "\t.globl\tg_gtmain_font_cursor_xy\ng_gtmain_font_cursor_xy = s_gtmain_hi_bss + 0x9f44\n"
    "\t.globl\tg_gtmain_font_cursor_y\ng_gtmain_font_cursor_y = s_gtmain_hi_bss + 0x9f46\n"
    "\t.globl\tg_gtmain_font_ot_ptr\ng_gtmain_font_ot_ptr = s_gtmain_hi_bss + 0x9f48\n"
    "\t.globl\tg_gtmain_font_active_tpage\ng_gtmain_font_active_tpage = s_gtmain_hi_bss + 0x9f4c\n"
    "\t.globl\tg_gtmain_font_pen_x\ng_gtmain_font_pen_x = s_gtmain_hi_bss + 0x9f50\n"
    "\t.globl\tg_gtmain_eu_font_glyph_spacing\ng_gtmain_eu_font_glyph_spacing = s_gtmain_hi_bss + 0x9f52\n"
    "\t.globl\tg_gtmain_us_font_glyph_spacing\ng_gtmain_us_font_glyph_spacing = g_gtmain_eu_font_glyph_spacing\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\ng_gtmain_loop_vsync_cb = s_gtmain_hi_bss + 0x9f54\n"
    "\t.globl\tg_gtmain_eu_loop_draw_cb\ng_gtmain_eu_loop_draw_cb = g_gtmain_loop_vsync_cb\n"
    "\t.globl\tg_gtmain_loop_total_ticks\ng_gtmain_loop_total_ticks = s_gtmain_hi_bss + 0x9f58\n"
    "\t.globl\tg_gtmain_eu_loop_frame_state\ng_gtmain_eu_loop_frame_state = g_gtmain_loop_total_ticks\n"
    "\t.globl\tg_gtmain_eu_loop_scene_desc\ng_gtmain_eu_loop_scene_desc = s_gtmain_hi_bss + 0x9f5c\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\ng_gtmain_loop_frame_ticks = s_gtmain_hi_bss + 0x9f60\n"
    "\t.globl\tg_gtmain_eu_loop_vsync_ticks\ng_gtmain_eu_loop_vsync_ticks = g_gtmain_loop_frame_ticks\n"
    "\t.globl\tg_gtmain_xa_cur_sector\ng_gtmain_xa_cur_sector = s_gtmain_hi_bss + 0x9f64\n"
    "\t.globl\tg_gtmain_xa_sector_mask\ng_gtmain_xa_sector_mask = s_gtmain_hi_bss + 0x9f68\n"
    "\t.globl\tg_gtmain_xa_start_sector\ng_gtmain_xa_start_sector = s_gtmain_hi_bss + 0x9f6c\n"
    "\t.globl\tg_gtmain_xa_end_sector\ng_gtmain_xa_end_sector = s_gtmain_hi_bss + 0x9f70\n"
    "\t.globl\tg_gtmain_xa_cd_mode\ng_gtmain_xa_cd_mode = s_gtmain_hi_bss + 0x9f74\n"
    "\t.globl\tg_gtmain_cd_last_cmd_param\ng_gtmain_cd_last_cmd_param = s_gtmain_hi_bss + 0x9f7c\n"
    "\t.globl\tg_gtmain_cd_last_cmd_code\ng_gtmain_cd_last_cmd_code = s_gtmain_hi_bss + 0x9f80\n"
    "\t.globl\tg_gtmain_cd_last_status\ng_gtmain_cd_last_status = s_gtmain_hi_bss + 0x9f84\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = s_gtmain_hi_bss + 0x9f8c\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = s_gtmain_hi_bss + 0x9f8e\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\ng_gtmain_car_loader_tex_slots = s_gtmain_hi_bss + 0x9f90\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\ng_gtmain_car_loader_entry_id = s_gtmain_hi_bss + 0x9f94\n"
    "\t.globl\tg_gtmain_car_loader_file_id\ng_gtmain_car_loader_file_id = s_gtmain_hi_bss + 0x9f98\n"
    "\t.globl\tg_gtmain_car_loader_offset\ng_gtmain_car_loader_offset = s_gtmain_hi_bss + 0x9f9c\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\ng_gtmain_car_loader_pal_slots = s_gtmain_hi_bss + 0x9fa0\n"
    "\t.globl\tg_gtmain_ot_pool_state\ng_gtmain_ot_pool_state = s_gtmain_hi_bss + 0x9fa4\n"
    "\t.globl\tg_gtmain_cd_toc_table\ng_gtmain_cd_toc_table = s_gtmain_hi_bss + 0x9fc4\n"
    "\t.globl\tg_gtmain_iso_sector_buf\ng_gtmain_iso_sector_buf = s_gtmain_hi_bss + 0xa094\n"
    "\t.globl\tg_gtmain_iso_path_buf\ng_gtmain_iso_path_buf = s_gtmain_hi_bss + 0xa894\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\ng_gtmain_cd_read_rem_bytes = s_gtmain_hi_bss + 0xa910\n"
    "\t.globl\tg_gtmain_cd_read_lba\ng_gtmain_cd_read_lba = s_gtmain_hi_bss + 0xa914\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\ng_gtmain_cd_read_dst_ptr = s_gtmain_hi_bss + 0xa918\n"
    "\t.globl\tg_gtmain_mc_event_handles\ng_gtmain_mc_event_handles = s_gtmain_hi_bss + 0xa924\n"
    "\t.globl\tg_gtmain_mc_done_callback\ng_gtmain_mc_done_callback = s_gtmain_hi_bss + 0xa944\n"
    "\t.globl\tg_gtmain_eu_mc_vsync_cb\ng_gtmain_eu_mc_vsync_cb = g_gtmain_mc_done_callback\n"
    "\t.globl\tg_gtmain_vsync_tick_count\ng_gtmain_vsync_tick_count = s_gtmain_hi_bss + 0xa94c\n"
    "\t.globl\tg_gtmain_eu_vsync_tick_count\ng_gtmain_eu_vsync_tick_count = g_gtmain_vsync_tick_count\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\ng_gtmain_vsync_aux_counter = s_gtmain_hi_bss + 0xa950\n"
    "\t.globl\tg_gtmain_pad_driver_state\ng_gtmain_pad_driver_state = s_gtmain_hi_bss + 0xa954\n"
    "\t.globl\tg_gtmain_pad_dma_buf\ng_gtmain_pad_dma_buf = s_gtmain_hi_bss + 0xa9b4\n"
    "\t.globl\tg_gtmain_pad_snapshot_buf\ng_gtmain_pad_snapshot_buf = s_gtmain_hi_bss + 0xaa34\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtmain_hi_bss + 0xaab4\n"
    "\t.globl\tg_gtmain_sysdat_course_count\ng_gtmain_sysdat_course_count = s_gtmain_hi_bss + 0xaac0\n"
    "\t.globl\tg_gtmain_sysdat_car_count\ng_gtmain_sysdat_car_count = s_gtmain_hi_bss + 0xaac2\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\ng_gtmain_sysdat_xa_count = s_gtmain_hi_bss + 0xaac6\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\ng_gtmain_sysdat_course_keys = s_gtmain_hi_bss + 0xaacc\n"
    "\t.globl\tg_gtmain_sysdat_course_info\ng_gtmain_sysdat_course_info = s_gtmain_hi_bss + 0xaad0\n"
    "\t.globl\tg_gtmain_sysdat_course_names\ng_gtmain_sysdat_course_names = s_gtmain_hi_bss + 0xaad4\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\ng_gtmain_sysdat_car_codes = s_gtmain_hi_bss + 0xaad8\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\ng_gtmain_sysdat_car_colors = s_gtmain_hi_bss + 0xaadc\n"
    "\t.globl\tg_gtmain_sysdat_car_names\ng_gtmain_sysdat_car_names = s_gtmain_hi_bss + 0xaae0\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\ng_gtmain_sysdat_xa_names = s_gtmain_hi_bss + 0xaae8\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\ng_gtmain_sysdat_xa_tracks = s_gtmain_hi_bss + 0xaaec\n"
    "\t.globl\t_startTime\n_startTime = s_gtmain_hi_bss + 0xeab4\n"
    "\t.globl\t_waitTime\n_waitTime = s_gtmain_hi_bss + 0xeab8\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\ng_gtmain_runtime_lang_cfg = s_gtmain_hi_bss + 0xeac4\n"
    "\t.globl\tg_gtmain_eu_language_index\ng_gtmain_eu_language_index = s_gtmain_hi_bss + 0xeb01\n"
    "\t.globl\tg_gtmain_save_data_buf\ng_gtmain_save_data_buf = s_gtmain_hi_bss + 0xeb04\n"
    "\t.globl\tg_gtmain_player_credits\ng_gtmain_player_credits = s_gtmain_hi_bss + 0xeb08\n"
    "\t.globl\tg_gtmain_game_day_counter\ng_gtmain_game_day_counter = s_gtmain_hi_bss + 0xeb0c\n"
    "\t.globl\tg_gtmain_garage_header\ng_gtmain_garage_header = s_gtmain_hi_bss + 0xeb10\n"
    "\t.globl\tg_gtmain_garage_record_store\ng_gtmain_garage_record_store = s_gtmain_hi_bss + 0xeb1c\n"
    "\t.globl\tg_gtmain_owned_parts_table\ng_gtmain_owned_parts_table = s_gtmain_hi_bss + 0x11230\n"
    "\t.globl\tg_gtmain_license_progress\ng_gtmain_license_progress = s_gtmain_hi_bss + 0x11658\n"
    "\t.globl\tg_gtmain_license_record_names\ng_gtmain_license_record_names = s_gtmain_hi_bss + 0x11670\n"
    "\t.globl\tg_gtmain_course_time_records_primary\ng_gtmain_course_time_records_primary = s_gtmain_hi_bss + 0x14088\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\ng_gtmain_course_time_records_secondary = s_gtmain_hi_bss + 0x14520\n"
    "\t.globl\tspeed_test_400m_records\nspeed_test_400m_records = s_gtmain_hi_bss + 0x14670\n"
    "\t.globl\tspeed_test_1000m_records\nspeed_test_1000m_records = s_gtmain_hi_bss + 0x148a0\n"
    "\t.globl\tspeed_test_max_speed_records\nspeed_test_max_speed_records = s_gtmain_hi_bss + 0x14ad0\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtmain_hi_bss + 0x14d00\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\ng_gtmain_arcade_time_attack_rankings = s_gtmain_hi_bss + 0x14e40\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\ng_gtmain_sim_time_attack_rankings = s_gtmain_hi_bss + 0x153e0\n"
    "\t.globl\tg_gtmain_session_camera_setting\ng_gtmain_session_camera_setting = s_gtmain_hi_bss + 0x1561c\n"
    "\t.globl\tg_gtmain_eu_session_camera_setting\ng_gtmain_eu_session_camera_setting = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_us_session_options_block\ng_gtmain_us_session_options_block = g_gtmain_session_camera_setting\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\ng_gtmain_hud_minimap_hide_flag = s_gtmain_hi_bss + 0x15620\n"
    "\t.globl\tg_gtmain_default_camera_preset\ng_gtmain_default_camera_preset = s_gtmain_hi_bss + 0x15621\n"
    "\t.globl\tg_gtmain_west_camera_preset\ng_gtmain_west_camera_preset = g_gtmain_default_camera_preset\n"
    "\t.globl\tg_gtmain_driving_option_flag\ng_gtmain_driving_option_flag = s_gtmain_hi_bss + 0x15622\n"
    "\t.globl\tg_gtmain_eu_speed_unit_flag\ng_gtmain_eu_speed_unit_flag = s_gtmain_hi_bss + 0x15627\n"
    "\t.globl\tg_gtmain_ghost_visibility_flag\ng_gtmain_ghost_visibility_flag = s_gtmain_hi_bss + 0x15628\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\ng_gtmain_vibration_disable_flag = s_gtmain_hi_bss + 0x1562a\n"
    "\t.globl\tg_gtmain_bgm_music_setting\ng_gtmain_bgm_music_setting = s_gtmain_hi_bss + 0x1562b\n"
    "\t.globl\tg_gtmain_west_bgm_volume\ng_gtmain_west_bgm_volume = g_gtmain_bgm_music_setting\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\ng_gtmain_sfx_volume_setting = s_gtmain_hi_bss + 0x1562c\n"
    "\t.globl\tg_gtmain_west_sfx_volume\ng_gtmain_west_sfx_volume = g_gtmain_sfx_volume_setting\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\ng_gtmain_arcade_2p_lap_index = s_gtmain_hi_bss + 0x1562f\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\ng_gtmain_arcade_replay_tag = s_gtmain_hi_bss + 0x15630\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\ng_gtmain_sim_2p_lap_index = s_gtmain_hi_bss + 0x1563a\n"
    "\t.globl\tg_gtmain_sim_replay_tag\ng_gtmain_sim_replay_tag = s_gtmain_hi_bss + 0x1563c\n"
    "\t.globl\tg_gtmain_p1_controller_config\ng_gtmain_p1_controller_config = s_gtmain_hi_bss + 0x15646\n"
    "\t.globl\tg_gtmain_p2_controller_config\ng_gtmain_p2_controller_config = s_gtmain_hi_bss + 0x1566f\n"
    "\t.globl\tg_gtmain_save_data_checksum\ng_gtmain_save_data_checksum = s_gtmain_hi_bss + 0x156a8\n"
    "\t.globl\tg_gtmain_session_settings\ng_gtmain_session_settings = s_gtmain_hi_bss + 0x156b8\n"
    "\t.globl\tg_gtmain_eu_session_settings\ng_gtmain_eu_session_settings = g_gtmain_session_settings\n"
    "\t.globl\tg_gtmain_active_event_kind\ng_gtmain_active_event_kind = s_gtmain_hi_bss + 0x156b9\n"
    "\t.globl\tg_gtmain_eu_active_event_kind\ng_gtmain_eu_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_us_active_event_kind\ng_gtmain_us_active_event_kind = g_gtmain_active_event_kind\n"
    "\t.globl\tg_gtmain_active_stage_phase\ng_gtmain_active_stage_phase = s_gtmain_hi_bss + 0x156ba\n"
    "\t.globl\tg_gtmain_eu_active_stage_phase\ng_gtmain_eu_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_us_active_stage_phase\ng_gtmain_us_active_stage_phase = g_gtmain_active_stage_phase\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\ng_gtmain_active_series_or_license_class = s_gtmain_hi_bss + 0x156bc\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\ng_gtmain_active_round_or_license_test = s_gtmain_hi_bss + 0x156bd\n"
    "\t.globl\tg_gtmain_player_car_entry\ng_gtmain_player_car_entry = s_gtmain_hi_bss + 0x156be\n"
    "\t.globl\tg_gtmain_player_car_color\ng_gtmain_player_car_color = s_gtmain_hi_bss + 0x156c0\n"
    "\t.globl\tg_gtmain_player_car_option_b3\ng_gtmain_player_car_option_b3 = s_gtmain_hi_bss + 0x156c1\n"
    "\t.globl\tg_gtmain_player_car_option_b4\ng_gtmain_player_car_option_b4 = s_gtmain_hi_bss + 0x156c2\n"
    "\t.globl\tg_gtmain_player_car_option_b5\ng_gtmain_player_car_option_b5 = s_gtmain_hi_bss + 0x156c3\n"
    "\t.globl\tg_gtmain_p2_car_entry\ng_gtmain_p2_car_entry = s_gtmain_hi_bss + 0x1571e\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\ng_gtmain_race_bgm_shuffle_bag = s_gtmain_hi_bss + 0x15784\n"
    "\t.globl\tg_gtmain_replay_primary_buf\ng_gtmain_replay_primary_buf = s_gtmain_hi_bss + 0x157a4\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\ng_gtmain_replay_primary_lap_times = s_gtmain_hi_bss + 0x157a8\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\ng_gtmain_replay_primary_course_id = s_gtmain_hi_bss + 0x15938\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\ng_gtmain_replay_primary_car_id = s_gtmain_hi_bss + 0x15944\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\ng_gtmain_replay_primary_physics_opt = s_gtmain_hi_bss + 0x159a5\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\ng_gtmain_replay_primary_series_class = s_gtmain_hi_bss + 0x15a08\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\ng_gtmain_replay_primary_test_subindex = s_gtmain_hi_bss + 0x15a09\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\ng_gtmain_replay_primary_session_cat = s_gtmain_hi_bss + 0x15ad4\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\ng_gtmain_replay_primary_event_kind = s_gtmain_hi_bss + 0x15ad5\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\ng_gtmain_replay_primary_stage_subkind = s_gtmain_hi_bss + 0x15ad6\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\ng_gtmain_replay_primary_spec_param = s_gtmain_hi_bss + 0x15ad9\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\ng_gtmain_replay_primary_input_stream = s_gtmain_hi_bss + 0x15ae0\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\ng_gtmain_replay_ghost_buf = s_gtmain_hi_bss + 0x17af8\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\ng_gtmain_replay_ghost_car_flags = s_gtmain_hi_bss + 0x17c98\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\ng_gtmain_replay_ghost_car_spec = s_gtmain_hi_bss + 0x17c9c\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\ng_gtmain_replay_ghost_header_tail = s_gtmain_hi_bss + 0x17e28\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\ng_gtmain_replay_ghost_valid_count = s_gtmain_hi_bss + 0x17e2e\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\ng_gtmain_replay_ghost_input_stream = s_gtmain_hi_bss + 0x17e34\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\ng_gtmain_player_name_entry_buf = s_gtmain_hi_bss + 0x19e4c\n"
    "\t.globl\tg_gtmain_eu_sky_resource_buf\ng_gtmain_eu_sky_resource_buf = s_gtmain_hi_bss + 0x19ea0\n"
    "\t.globl\tg_gtos_eu_shared_scratch_buf\ng_gtos_eu_shared_scratch_buf = s_gtmain_hi_bss + 0x20ea0\n"
    "\t.globl\tg_gtmain_car_param_db_buf\ng_gtmain_car_param_db_buf = g_gtos_eu_shared_scratch_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\ng_gtmain_car_param_db_count_base = s_gtmain_hi_bss + 0x20eae\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\ng_gtmain_car_param_db_section_offsets = s_gtmain_hi_bss + 0x20eb0\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\ng_gtmain_car_param_db_payload_base = s_gtmain_hi_bss + 0x20eb8\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\ng_gtmain_mc_replay_block_map = s_gtmain_hi_bss + 0x326a0\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\ng_gtmain_mc_replay_contents_buf = s_gtmain_hi_bss + 0x328a0\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\ng_gtmain_car_staging_buf_0 = s_gtmain_hi_bss + 0xceea0\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\ng_gtmain_car_staging_buf_1 = s_gtmain_hi_bss + 0xd4ea0\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\ng_gtmain_car_staging_buf_2 = s_gtmain_hi_bss + 0xdaea0\n"
    "\t.globl\tg_gtmain_eu_license_desc_table\ng_gtmain_eu_license_desc_table = s_gtmain_hi_bss + 0xe6ea0\n"
    "\t.globl\tg_gtmain_license_desc_b_offsets\ng_gtmain_license_desc_b_offsets = g_gtmain_eu_license_desc_table\n"
    "\t.globl\tg_gtmain_license_desc_text_base\ng_gtmain_license_desc_text_base = s_gtmain_hi_bss + 0xe6ea1\n"
    "\t.globl\tg_gtmain_license_desc_a_offsets\ng_gtmain_license_desc_a_offsets = s_gtmain_hi_bss + 0xe6eb0\n"
    "\t.globl\tg_gtmain_license_desc_ia_offsets\ng_gtmain_license_desc_ia_offsets = s_gtmain_hi_bss + 0xe6ec0\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtmain_hi_bss + 0xf2ea0\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\ng_gtmain_hud_total_record_str = s_gtmain_hi_bss + 0xf2eb0\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\ng_gtmain_hud_fastest_lap_str = s_gtmain_hi_bss + 0xf2ec0\n"
    "\t.globl\tg_gtmain_course_fog_lut\ng_gtmain_course_fog_lut = s_gtmain_hi_bss + 0xf2ed0\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\ng_gtmain_race_ot_buf_0 = s_gtmain_hi_bss + 0xf4f90\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtmain_hi_bss + 0xfcea0\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\ng_gtmain_race_ot_buf_1 = s_gtmain_hi_bss + 0xfd2b0\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\ng_gtmain_race_prim_pool_0 = s_gtmain_hi_bss + 0x1055d0\n"
    "\t.globl\tg_gtmain_eu_load_scratch_buf\ng_gtmain_eu_load_scratch_buf = g_gtmain_race_prim_pool_0\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtmain_hi_bss + 0x10cea0\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = s_gtmain_hi_bss + 0x11cea0\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_eu_menu_work_area\ng_gtmain_eu_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_us_menu_work_area\ng_gtmain_us_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\ng_gtmain_time_records_table_ptr = s_gtmain_hi_bss + 0x11cea4\n"
    "\t.globl\tg_gtmain_result_lap_pad_0\ng_gtmain_result_lap_pad_0 = s_gtmain_hi_bss + 0x11ceac\n"
    "\t.globl\tg_gtmain_eu_result_lap_color_index\ng_gtmain_eu_result_lap_color_index = s_gtmain_hi_bss + 0x11ceae\n"
    "\t.globl\tg_gtmain_result_lap_pad_1\ng_gtmain_result_lap_pad_1 = s_gtmain_hi_bss + 0x11cec8\n"
    "\t.globl\tg_gtmain_result_lap_pad_2\ng_gtmain_result_lap_pad_2 = s_gtmain_hi_bss + 0x11cecc\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\ng_gtmain_prize_credit_color_index = s_gtmain_hi_bss + 0x11cee8\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\ng_gtmain_license_result_tim_buf = s_gtmain_hi_bss + 0x120ea0\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\ng_gtmain_prize_tim_frame_count = s_gtmain_hi_bss + 0x120eae\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\ng_gtmain_race_prim_pool_1 = s_gtmain_hi_bss + 0x1255d0\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtmain_hi_bss + 0x13bea0\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_eu_mc_screen_state\ng_gtmain_eu_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = s_gtmain_hi_bss + 0x13bea8\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = s_gtmain_hi_bss + 0x13bea9\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\ns_g_gtmain_mc_replay_size_field_work = s_gtmain_hi_bss + 0x13bef2\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtmain_hi_bss + 0x13bef8\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\ng_gtmain_mc_replay_session_cat = s_gtmain_hi_bss + 0x13bef9\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\ng_gtmain_mc_replay_course_id = s_gtmain_hi_bss + 0x13befb\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\ngt_g_gtmain_mc_replay_total_time = s_gtmain_hi_bss + 0x13bf00\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\ng_gtmain_mc_replay_event_kind = s_gtmain_hi_bss + 0x13bf04\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\ng_gtmain_mc_choice_allow_cancel = s_gtmain_hi_bss + 0x13bf05\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\ng_gtmain_mc_screen_draw_cb = s_gtmain_hi_bss + 0x13c34c\n"
    "\t.globl\tg_gtmain_eu_mc_screen_draw_cb\ng_gtmain_eu_mc_screen_draw_cb = g_gtmain_mc_screen_draw_cb\n"
    "\t.globl\tg_gtmain_quick_menu_state\ng_gtmain_quick_menu_state = s_gtmain_hi_bss + 0x13cea0\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\ng_gtmain_quick_menu_car_yaw = s_gtmain_hi_bss + 0x13cea2\n"
    "\t.globl\tg_gtmain_license_award_status\ng_gtmain_license_award_status = s_gtmain_hi_bss + 0x13cea4\n"
    "\t.globl\tg_gtmain_license_current_test_idx\ng_gtmain_license_current_test_idx = s_gtmain_hi_bss + 0x13cea7\n"
    "\t.globl\tg_gtmain_license_next_test_idx\ng_gtmain_license_next_test_idx = s_gtmain_hi_bss + 0x13ceab\n"
    "\t.globl\tg_gtmain_license_unlocked_count\ng_gtmain_license_unlocked_count = s_gtmain_hi_bss + 0x13ceac\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\ng_gtmain_quick_menu_show_car_flag = s_gtmain_hi_bss + 0x13cead\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\ng_gtmain_quick_menu_next_session_flag = s_gtmain_hi_bss + 0x13ceae\n"
    "\t.globl\tg_gtmain_quick_menu_kind\ng_gtmain_quick_menu_kind = s_gtmain_hi_bss + 0x13ceaf\n"
    "\t.globl\tg_gtmain_records_selected_course\ng_gtmain_records_selected_course = s_gtmain_hi_bss + 0x13ceb0\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\ng_gtmain_title_anim_blink_parity = s_gtmain_hi_bss + 0x13cecc\n"
    "\t.globl\tg_gtmain_title_anim_countdown\ng_gtmain_title_anim_countdown = s_gtmain_hi_bss + 0x13cece\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\ng_gtmain_license_records_group_ptr = s_gtmain_hi_bss + 0x13cf94\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtmain_hi_bss + 0x13dea0\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\ng_gtmain_kanji_glyph_cache = g_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtmain_hi_bss + 0x13e6d0\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtmain_hi_bss + 0x1455d4\n"
    "\t.globl\t_ctor_pad0\n_ctor_pad0 = s_gtmain_hi_bss + 0x1455dc\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtmain_hi_bss + 0x1455e0\n"
    "\t.globl\tStMode\nStMode = s_gtmain_hi_bss + 0x1455e4\n"
    "\t.globl\tg_gtmain_str_setup_front\ng_gtmain_str_setup_front = k_gt_tune_group_suspension + 0x3d\n"
    "\t.globl\tg_gtmain_str_setup_rear\ng_gtmain_str_setup_rear = k_gt_tune_group_suspension + 0x47\n"
    "\t.globl\tg_gtmain_str_setup_boost\ng_gtmain_str_setup_boost = g_gtmain_str_ordinal_1st_base + 0x23\n"
    "\t.globl\tg_gtmain_str_tune_transmission\ng_gtmain_str_tune_transmission = g_gtmain_str_start_qualify_prompt - 0x3b\n"
    "\t.globl\tg_gtmain_str_tune_at\ng_gtmain_str_tune_at = g_gtmain_str_start_qualify_prompt - 0x2e\n"
    "\t.globl\tg_gtmain_str_tune_mt\ng_gtmain_str_tune_mt = g_gtmain_str_start_qualify_prompt - 0x2b\n"
    "\t.globl\tg_gtmain_str_pit_choice_yes\ng_gtmain_str_pit_choice_yes = g_gtmain_str_start_qualify_prompt + 0x32\n"
    "\t.globl\tg_gtmain_str_pit_choice_no\ng_gtmain_str_pit_choice_no = g_gtmain_str_start_qualify_prompt + 0x36\n"
    "\t.globl\tg_gtmain_str_skip_qualify_prompt\ng_gtmain_str_skip_qualify_prompt = g_gtmain_str_start_qualify_prompt + 0x3b\n"
    "\t.globl\tg_gtmain_str_tune_file_title\ng_gtmain_str_tune_file_title = g_gtmain_pitmenu_locale_text_bank + 0x5a\n"
    "\t.globl\tg_gtmain_str_tune_setup_title\ng_gtmain_str_tune_setup_title = g_gtmain_pitmenu_locale_text_bank + 0x68\n"
    "\t.globl\tarcade_theater_title\narcade_theater_title = g_rpl_desc_3 + 0x84\n"
    "\t.globl\tarcade_bonus_caption\narcade_bonus_caption = g_rpl_desc_3 + 0x9c\n"
    "\t.globl\tarcade_course_text\narcade_course_text = g_rpl_desc_3 + 0x138\n"
    "\t.globl\tarcade_machine_cards\narcade_machine_cards = g_rpl_desc_3 + 0x867\n"
    "\t.globl\tarcade_distance_text\narcade_distance_text = g_gtmain_tuning_active_flag + 0x10\n"
    "\t.globl\tarcade_race_type_text\narcade_race_type_text = g_gtmain_eu_str_end_menu_base + 5\n"
#else
    "\t.globl\tg_crt_main_argc\ng_crt_main_argc = s_gtmain_hi_bss\n"
    "\t.globl\tg_crt_main_argv\ng_crt_main_argv = s_gtmain_hi_bss + 0x4\n"
    "\t.globl\t_padFuncNextPort\n_padFuncNextPort = s_gtmain_hi_bss + 0x14\n"
    "\t.globl\t_padFuncGetTxd\n_padFuncGetTxd = s_gtmain_hi_bss + 0x18\n"
    "\t.globl\t_padFuncPort2Info\n_padFuncPort2Info = s_gtmain_hi_bss + 0x1c\n"
    "\t.globl\t_que\n_que = s_gtmain_hi_bss + 0x24\n"
    "\t.globl\t_padFuncClrInfo\n_padFuncClrInfo = s_gtmain_hi_bss + 0x1a4\n"
    "\t.globl\t_padFuncChkEng\n_padFuncChkEng = s_gtmain_hi_bss + 0x1a8\n"
    "\t.globl\t_padFuncPtr2Port\n_padFuncPtr2Port = s_gtmain_hi_bss + 0x1ac\n"
    "\t.globl\t_padFuncCurrLimit\n_padFuncCurrLimit = s_gtmain_hi_bss + 0x1b0\n"
    "\t.globl\t_spu_RQ\n_spu_RQ = s_gtmain_hi_bss + 0x1b4\n"
    "\t.globl\t_padFuncSendAuto\n_padFuncSendAuto = s_gtmain_hi_bss + 0x1c8\n"
    "\t.globl\tg_gtmain_champ_session_flag\ng_gtmain_champ_session_flag = s_gtmain_hi_bss + 0x1d4\n"
    "\t.globl\tg_gtmain_ot_node_prio1_overlay\ng_gtmain_ot_node_prio1_overlay = s_gtmain_hi_bss + 0x1e4\n"
    "\t.globl\tg_gtmain_ot_cur_prio1_overlay\ng_gtmain_ot_cur_prio1_overlay = s_gtmain_hi_bss + 0x1fc\n"
    "\t.globl\treplay_mode\nreplay_mode = s_gtmain_hi_bss + 0x200\n"
    "\t.globl\tg_gtmain_replay_flag_alias\ng_gtmain_replay_flag_alias = replay_mode\n"
    "\t.globl\tg_gtmain_pit_menu_stage_flag\ng_gtmain_pit_menu_stage_flag = s_gtmain_hi_bss + 0x204\n"
    "\t.globl\tstart_countdown_frames\nstart_countdown_frames = s_gtmain_hi_bss + 0x206\n"
    "\t.globl\tg_gtmain_xa_play_loop_flag\ng_gtmain_xa_play_loop_flag = s_gtmain_hi_bss + 0x208\n"
    "\t.globl\tframe_rate_mode\nframe_rate_mode = s_gtmain_hi_bss + 0x20c\n"
    "\t.globl\tg_gtmain_fps_mode_alias\ng_gtmain_fps_mode_alias = frame_rate_mode\n"
    "\t.globl\tg_gtmain_arcade_class_idx\ng_gtmain_arcade_class_idx = s_gtmain_hi_bss + 0x210\n"
    "\t.globl\tg_gtmain_ot_node_prio5_world\ng_gtmain_ot_node_prio5_world = s_gtmain_hi_bss + 0x214\n"
    "\t.globl\tg_gtmain_ot_cur_prio5_world\ng_gtmain_ot_cur_prio5_world = s_gtmain_hi_bss + 0x22c\n"
    "\t.globl\tg_gtmain_split_screen_flag\ng_gtmain_split_screen_flag = s_gtmain_hi_bss + 0x230\n"
    "\t.globl\tg_gtmain_p1_controller_port\ng_gtmain_p1_controller_port = s_gtmain_hi_bss + 0x238\n"
    "\t.globl\tg_gtmain_saved_odometer_dist\ng_gtmain_saved_odometer_dist = s_gtmain_hi_bss + 0x23c\n"
    "\t.globl\tg_gtmain_race_lap_limit\ng_gtmain_race_lap_limit = s_gtmain_hi_bss + 0x240\n"
    "\t.globl\tg_gtmain_champ_overall_place\ng_gtmain_champ_overall_place = s_gtmain_hi_bss + 0x242\n"
    "\t.globl\tg_gtmain_ot_node_prio2_hud\ng_gtmain_ot_node_prio2_hud = s_gtmain_hi_bss + 0x244\n"
    "\t.globl\tg_gtmain_ot_cur_prio2_hud\ng_gtmain_ot_cur_prio2_hud = s_gtmain_hi_bss + 0x25c\n"
    "\t.globl\tg_gtmain_ot_node_prio4_mirror\ng_gtmain_ot_node_prio4_mirror = s_gtmain_hi_bss + 0x264\n"
    "\t.globl\tg_gtmain_ot_cur_prio4_mirror\ng_gtmain_ot_cur_prio4_mirror = s_gtmain_hi_bss + 0x27c\n"
    "\t.globl\tg_gtmain_pit_menu_variant\ng_gtmain_pit_menu_variant = s_gtmain_hi_bss + 0x280\n"
    "\t.globl\tnext_exe\nnext_exe = s_gtmain_hi_bss + 0x284\n"
    "\t.globl\tg_gtmain_configured_car_count\ng_gtmain_configured_car_count = s_gtmain_hi_bss + 0x288\n"
    "\t.globl\tcurrent_course\ncurrent_course = s_gtmain_hi_bss + 0x2b0\n"
    "\t.globl\tg_gtmain_course_ranking_idx\ng_gtmain_course_ranking_idx = s_gtmain_hi_bss + 0x2b1\n"
    "\t.globl\tg_gtmain_default_grid_size\ng_gtmain_default_grid_size = s_gtmain_hi_bss + 0x2b2\n"
    "\t.globl\tg_gtmain_race_bgm_track_id\ng_gtmain_race_bgm_track_id = s_gtmain_hi_bss + 0x2b3\n"
    "\t.globl\tg_gtmain_session_exit_code\ng_gtmain_session_exit_code = s_gtmain_hi_bss + 0x2b4\n"
    "\t.globl\tg_gtmain_active_xa_track_id\ng_gtmain_active_xa_track_id = s_gtmain_hi_bss + 0x2b5\n"
    "\t.globl\tg_gtmain_prestart_gear_select\ng_gtmain_prestart_gear_select = s_gtmain_hi_bss + 0x2b6\n"
    "\t.globl\tg_gtmain_player_car_ids\ng_gtmain_player_car_ids = s_gtmain_hi_bss + 0x2b8\n"
    "\t.globl\tg_gtmain_p2_car_id\ng_gtmain_p2_car_id = s_gtmain_hi_bss + 0x2ba\n"
    "\t.globl\tg_gtmain_mirror_render_enable\ng_gtmain_mirror_render_enable = s_gtmain_hi_bss + 0x2bc\n"
    "\t.globl\tg_gtmain_p2_controller_port\ng_gtmain_p2_controller_port = s_gtmain_hi_bss + 0x2bd\n"
    "\t.globl\tg_gtmain_player_car_slot_meta\ng_gtmain_player_car_slot_meta = s_gtmain_hi_bss + 0x2c4\n"
    "\t.globl\tg_gtmain_player_finish_rank\ng_gtmain_player_finish_rank = s_gtmain_hi_bss + 0x2c6\n"
    "\t.globl\tg_gtmain_finish_phase\ng_gtmain_finish_phase = s_gtmain_hi_bss + 0x2ca\n"
    "\t.globl\tg_gtmain_pause_active\ng_gtmain_pause_active = s_gtmain_hi_bss + 0x2cc\n"
    "\t.globl\tg_gtmain_xa_music_playing\ng_gtmain_xa_music_playing = s_gtmain_hi_bss + 0x2cd\n"
    "\t.globl\tg_gtmain_finish_phase_timer\ng_gtmain_finish_phase_timer = s_gtmain_hi_bss + 0x2ce\n"
    "\t.globl\tstart_countdown_seconds\nstart_countdown_seconds = s_gtmain_hi_bss + 0x2d2\n"
    "\t.globl\tg_gtmain_ot_node_prio6_bg\ng_gtmain_ot_node_prio6_bg = s_gtmain_hi_bss + 0x2d4\n"
    "\t.globl\tg_gtmain_ot_cur_prio6_bg\ng_gtmain_ot_cur_prio6_bg = s_gtmain_hi_bss + 0x2ec\n"
    "\t.globl\tcamera_event\ncamera_event = s_gtmain_hi_bss + 0x2f4\n"
    "\t.globl\tg_gtmain_p1_camera_state\ng_gtmain_p1_camera_state = s_gtmain_hi_bss + 0x304\n"
    "\t.globl\tg_gtmain_p1_camera_hud_hide\ng_gtmain_p1_camera_hud_hide = s_gtmain_hi_bss + 0x3fc\n"
    "\t.globl\tg_gtmain_p2_camera_state\ng_gtmain_p2_camera_state = s_gtmain_hi_bss + 0x418\n"
    "\t.globl\tg_gtmain_active_camera_ptr\ng_gtmain_active_camera_ptr = s_gtmain_hi_bss + 0x52c\n"
    "\t.globl\tg_gtmain_race_rng_seed\ng_gtmain_race_rng_seed = s_gtmain_hi_bss + 0x534\n"
    "\t.globl\tg_gtmain_ai_car_packed_base\ng_gtmain_ai_car_packed_base = s_gtmain_hi_bss + 0x542\n"
    "\t.globl\tg_gtmain_ai_car_packed_ids\ng_gtmain_ai_car_packed_ids = s_gtmain_hi_bss + 0x544\n"
    "\t.globl\tg_gtmain_grid_order_map\ng_gtmain_grid_order_map = s_gtmain_hi_bss + 0x554\n"
    "\t.globl\tg_gtmain_total_entrant_slots\ng_gtmain_total_entrant_slots = s_gtmain_hi_bss + 0x55a\n"
    "\t.globl\tg_gtmain_race_entries\ng_gtmain_race_entries = s_gtmain_hi_bss + 0x564\n"
    "\t.globl\tg_gtmain_p1_entry_grid_slot\ng_gtmain_p1_entry_grid_slot = s_gtmain_hi_bss + 0x567\n"
    "\t.globl\tg_gtmain_car_image_entries\ng_gtmain_car_image_entries = s_gtmain_hi_bss + 0x568\n"
    "\t.globl\tg_gtmain_entry1_car_id\ng_gtmain_entry1_car_id = s_gtmain_hi_bss + 0x5b0\n"
    "\t.globl\tg_gtmain_entry1_car_color\ng_gtmain_entry1_car_color = s_gtmain_hi_bss + 0x5b2\n"
    "\t.globl\tg_gtmain_entry1_grid_slot\ng_gtmain_entry1_grid_slot = s_gtmain_hi_bss + 0x5b3\n"
    "\t.globl\tg_gtmain_entry1_model_ptr\ng_gtmain_entry1_model_ptr = s_gtmain_hi_bss + 0x5b8\n"
    "\t.globl\tg_gtmain_champ_points\ng_gtmain_champ_points = s_gtmain_hi_bss + 0x734\n"
    "\t.globl\tg_gtmain_car_slots\ng_gtmain_car_slots = s_gtmain_hi_bss + 0x744\n"
    "\t.globl\tg_gtmain_car0_slot_pad\ng_gtmain_car0_slot_pad = s_gtmain_hi_bss + 0x760\n"
    "\t.globl\tg_gtmain_car0_finish_time\ng_gtmain_car0_finish_time = s_gtmain_hi_bss + 0x764\n"
    "\t.globl\tg_gtmain_car0_finish_place\ng_gtmain_car0_finish_place = s_gtmain_hi_bss + 0x768\n"
    "\t.globl\tg_gtmain_car0_phys_state\ng_gtmain_car0_phys_state = s_gtmain_hi_bss + 0x76c\n"
    "\t.globl\tg_gtmain_car0_lap_count\ng_gtmain_car0_lap_count = s_gtmain_hi_bss + 0x7a4\n"
    "\t.globl\tg_gtmain_car0_odometer\ng_gtmain_car0_odometer = s_gtmain_hi_bss + 0xf1c\n"
    "\t.globl\tg_gtmain_car0_pose\ng_gtmain_car0_pose = s_gtmain_hi_bss + 0xff8\n"
    "\t.globl\tg_gtmain_car0_model_id\ng_gtmain_car0_model_id = s_gtmain_hi_bss + 0x1060\n"
    "\t.globl\tg_gtmain_car0_model_ptr\ng_gtmain_car0_model_ptr = s_gtmain_hi_bss + 0x1064\n"
    "\t.globl\tg_gtmain_car_slots_tail_bss\ng_gtmain_car_slots_tail_bss = s_gtmain_hi_bss + 0x1494\n"
    "\t.globl\tg_gtmain_player_car_records\ng_gtmain_player_car_records = s_gtmain_hi_bss + 0x5684\n"
    "\t.globl\tg_gtmain_car0_wear_factor\ng_gtmain_car0_wear_factor = s_gtmain_hi_bss + 0x56de\n"
    "\t.globl\tg_gtmain_car0_trans_mode\ng_gtmain_car0_trans_mode = s_gtmain_hi_bss + 0x56e1\n"
    "\t.globl\tg_gtmain_p2_car_record\ng_gtmain_p2_car_record = s_gtmain_hi_bss + 0x56e4\n"
    "\t.globl\tg_gtmain_car_specs\ng_gtmain_car_specs = s_gtmain_hi_bss + 0x5744\n"
    "\t.globl\tg_gtmain_car1_spec\ng_gtmain_car1_spec = s_gtmain_hi_bss + 0x58c6\n"
    "\t.globl\tg_gtmain_event_setup_backup\ng_gtmain_event_setup_backup = s_gtmain_hi_bss + 0x6054\n"
    "\t.globl\tg_gtmain_active_car_count\ng_gtmain_active_car_count = s_gtmain_hi_bss + 0x609a\n"
    "\t.globl\tg_gtmain_track_nodes_ptr\ng_gtmain_track_nodes_ptr = s_gtmain_hi_bss + 0x609c\n"
    "\t.globl\tg_gtmain_course_ai_lines_ptr\ng_gtmain_course_ai_lines_ptr = s_gtmain_hi_bss + 0x60a0\n"
    "\t.globl\tg_gtmain_course_data_ptr\ng_gtmain_course_data_ptr = s_gtmain_hi_bss + 0x60a4\n"
    "\t.globl\tg_gtmain_arcade_target_time\ng_gtmain_arcade_target_time = s_gtmain_hi_bss + 0x60a8\n"
    "\t.globl\tg_gtmain_p1_pad_state\ng_gtmain_p1_pad_state = s_gtmain_hi_bss + 0x60b4\n"
    "\t.globl\tg_gtmain_p1_pad_held\ng_gtmain_p1_pad_held = s_gtmain_hi_bss + 0x60ba\n"
    "\t.globl\tg_gtmain_p1_pad_pressed\ng_gtmain_p1_pad_pressed = s_gtmain_hi_bss + 0x60bc\n"
    "\t.globl\tg_gtmain_aux_pad_state\ng_gtmain_aux_pad_state = s_gtmain_hi_bss + 0x6114\n"
    "\t.globl\tg_gtmain_p2_pad_state\ng_gtmain_p2_pad_state = s_gtmain_hi_bss + 0x6174\n"
    "\t.globl\tg_gtmain_session_max_speed\ng_gtmain_session_max_speed = s_gtmain_hi_bss + 0x61d4\n"
    "\t.globl\tg_gtmain_p1_battle_finish_time\ng_gtmain_p1_battle_finish_time = s_gtmain_hi_bss + 0x61d8\n"
    "\t.globl\tg_gtmain_best_lap_record_ms\ng_gtmain_best_lap_record_ms = s_gtmain_hi_bss + 0x61dc\n"
    "\t.globl\tg_gtmain_best_total_record_ms\ng_gtmain_best_total_record_ms = s_gtmain_hi_bss + 0x61e0\n"
    "\t.globl\tg_gtmain_dist_checkpoint_times\ng_gtmain_dist_checkpoint_times = s_gtmain_hi_bss + 0x61e4\n"
    "\t.globl\tg_gtmain_p2_battle_finish_time\ng_gtmain_p2_battle_finish_time = s_gtmain_hi_bss + 0x61f8\n"
    "\t.globl\tg_gtmain_lap_times_ms\ng_gtmain_lap_times_ms = s_gtmain_hi_bss + 0x6204\n"
    "\t.globl\tg_gtmain_new_best_lap_flag\ng_gtmain_new_best_lap_flag = s_gtmain_hi_bss + 0x6394\n"
    "\t.globl\tg_gtmain_new_total_record_flag\ng_gtmain_new_total_record_flag = s_gtmain_hi_bss + 0x6395\n"
    "\t.globl\ttotal_time_ms\ntotal_time_ms = s_gtmain_hi_bss + 0x6398\n"
    "\t.globl\tg_gtos_active_menu_ctx\ng_gtos_active_menu_ctx = s_gtmain_hi_bss + 0x639c\n"
    "\t.globl\tg_gtmain_menu_runner_ptr\ng_gtmain_menu_runner_ptr = g_gtos_active_menu_ctx\n"
    "\t.globl\tg_gtmain_menu_root_ctx\ng_gtmain_menu_root_ctx = s_gtmain_hi_bss + 0x63a4\n"
    "\t.globl\tg_gtmain_pit_dialog_open_flag\ng_gtmain_pit_dialog_open_flag = s_gtmain_hi_bss + 0x64a4\n"
    "\t.globl\tg_gtmain_pit_dialog_width\ng_gtmain_pit_dialog_width = s_gtmain_hi_bss + 0x64ae\n"
    "\t.globl\tg_gtmain_pit_dialog_height\ng_gtmain_pit_dialog_height = s_gtmain_hi_bss + 0x64b0\n"
    "\t.globl\tg_gtmain_pit_dialog_margin_y\ng_gtmain_pit_dialog_margin_y = s_gtmain_hi_bss + 0x64b2\n"
    "\t.globl\tg_gtmain_pit_dialog_row_step\ng_gtmain_pit_dialog_row_step = s_gtmain_hi_bss + 0x64b4\n"
    "\t.globl\tg_gtmain_pit_dialog_scroll_pos\ng_gtmain_pit_dialog_scroll_pos = s_gtmain_hi_bss + 0x64b6\n"
    "\t.globl\tg_gtmain_ui_font_clut_id\ng_gtmain_ui_font_clut_id = s_gtmain_hi_bss + 0x64b8\n"
    "\t.globl\tg_gtmain_pit_font_clut_a\ng_gtmain_pit_font_clut_a = g_gtmain_ui_font_clut_id\n"
    "\t.globl\tg_gtmain_pit_font_clut_b\ng_gtmain_pit_font_clut_b = s_gtmain_hi_bss + 0x64ba\n"
    "\t.globl\tg_gtmain_tune_active_part_id\ng_gtmain_tune_active_part_id = s_gtmain_hi_bss + 0x64bc\n"
    "\t.globl\tg_gtmain_pit_menu_status\ng_gtmain_pit_menu_status = s_gtmain_hi_bss + 0x64c0\n"
    "\t.globl\tg_gtos_replay_header_ptr\ng_gtos_replay_header_ptr = s_gtmain_hi_bss + 0x64c4\n"
    "\t.globl\tg_gtmain_mc_replay_header_ptr\ng_gtmain_mc_replay_header_ptr = g_gtos_replay_header_ptr\n"
    "\t.globl\tg_gtos_replay_card_buf_ptr\ng_gtos_replay_card_buf_ptr = s_gtmain_hi_bss + 0x64c8\n"
    "\t.globl\tg_gtmain_mc_replay_buf_ptr\ng_gtmain_mc_replay_buf_ptr = g_gtos_replay_card_buf_ptr\n"
    "\t.globl\tg_gtmain_kb_text_buffer\ng_gtmain_kb_text_buffer = s_gtmain_hi_bss + 0x64d4\n"
    "\t.globl\tg_gtmain_tune_car_spec_ptr\ng_gtmain_tune_car_spec_ptr = s_gtmain_hi_bss + 0x64f4\n"
    "\t.globl\tg_gtos_current_car_setting_ptr\ng_gtos_current_car_setting_ptr = s_gtmain_hi_bss + 0x64f8\n"
    "\t.globl\tg_gtmain_tune_car_record_ptr\ng_gtmain_tune_car_record_ptr = g_gtos_current_car_setting_ptr\n"
    "\t.globl\tg_gtmain_jp_owned_parts_ptr\ng_gtmain_jp_owned_parts_ptr = s_gtmain_hi_bss + 0x64fc\n"
    "\t.globl\tg_gtmain_tune_owned_parts_ptr\ng_gtmain_tune_owned_parts_ptr = g_gtmain_jp_owned_parts_ptr\n"
    "\t.globl\tg_gtos_default_part_mask_0\ng_gtos_default_part_mask_0 = s_gtmain_hi_bss + 0x6500\n"
    "\t.globl\tg_gtmain_tune_group0_mask\ng_gtmain_tune_group0_mask = g_gtos_default_part_mask_0\n"
    "\t.globl\tg_gtmain_tune_group1_mask\ng_gtmain_tune_group1_mask = s_gtmain_hi_bss + 0x6501\n"
    "\t.globl\tg_gtmain_tune_group2_mask\ng_gtmain_tune_group2_mask = s_gtmain_hi_bss + 0x6502\n"
    "\t.globl\tg_gtmain_tune_group3_mask\ng_gtmain_tune_group3_mask = s_gtmain_hi_bss + 0x6503\n"
    "\t.globl\tg_gtmain_tuning_active_flag\ng_gtmain_tuning_active_flag = s_gtmain_hi_bss + 0x6504\n"
    "\t.globl\tg_gtmain_jp_arcade_card_0\ng_gtmain_jp_arcade_card_0 = s_gtmain_hi_bss + 0x6584\n"
    "\t.globl\tg_gtmain_jp_arcade_card_1\ng_gtmain_jp_arcade_card_1 = s_gtmain_hi_bss + 0x6594\n"
    "\t.globl\tg_gtmain_jp_arcade_card_2\ng_gtmain_jp_arcade_card_2 = s_gtmain_hi_bss + 0x65a4\n"
    "\t.globl\tg_gtmain_phys_dt_fixed\ng_gtmain_phys_dt_fixed = s_gtmain_hi_bss + 0x6648\n"
    "\t.globl\tframe_rate\nframe_rate = s_gtmain_hi_bss + 0x664c\n"
    "\t.globl\tg_gtmain_frame_rate_alias\ng_gtmain_frame_rate_alias = frame_rate\n"
    "\t.globl\tg_gtmain_course_line_tbl_ptr\ng_gtmain_course_line_tbl_ptr = s_gtmain_hi_bss + 0x6650\n"
    "\t.globl\tg_gtmain_race_ctrl_state\ng_gtmain_race_ctrl_state = s_gtmain_hi_bss + 0x6654\n"
    "\t.globl\tg_gtmain_aero_drag_curve\ng_gtmain_aero_drag_curve = s_gtmain_hi_bss + 0x6664\n"
    "\t.globl\tg_gtmain_coll_buf_idx\ng_gtmain_coll_buf_idx = s_gtmain_hi_bss + 0x6674\n"
    "\t.globl\tg_gtmain_coll_contact_edge\ng_gtmain_coll_contact_edge = s_gtmain_hi_bss + 0x6684\n"
    "\t.globl\tg_gtmain_coll_contact_face\ng_gtmain_coll_contact_face = s_gtmain_hi_bss + 0x66a4\n"
    "\t.globl\tg_gtmain_coll_local_corners\ng_gtmain_coll_local_corners = s_gtmain_hi_bss + 0x66c4\n"
    "\t.globl\tg_gtmain_coll_corner_valid\ng_gtmain_coll_corner_valid = s_gtmain_hi_bss + 0x6e44\n"
    "\t.globl\tg_gtmain_coll_toi_frac\ng_gtmain_coll_toi_frac = s_gtmain_hi_bss + 0x6f34\n"
    "\t.globl\tg_gtmain_cars_by_rank\ng_gtmain_cars_by_rank = s_gtmain_hi_bss + 0x6f74\n"
    "\t.globl\tg_gtmain_prim_buf_size\ng_gtmain_prim_buf_size = s_gtmain_hi_bss + 0x6f7c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmain_hi_bss + 0x6f80\n"
    "\t.globl\tg_gtmain_prim_alloc_ptr\ng_gtmain_prim_alloc_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmain_prim_buf_end\ng_gtmain_prim_buf_end = s_gtmain_hi_bss + 0x6f84\n"
    "\t.globl\tg_gtmain_prim_buf_bases\ng_gtmain_prim_buf_bases = s_gtmain_hi_bss + 0x6f8c\n"
    "\t.globl\tg_gtmain_prim_buf_idx\ng_gtmain_prim_buf_idx = s_gtmain_hi_bss + 0x6f94\n"
    "\t.globl\tg_gtmain_disp_state\ng_gtmain_disp_state = s_gtmain_hi_bss + 0x6fa4\n"
    "\t.globl\tg_gtmain_back_buffer_idx\ng_gtmain_back_buffer_idx = s_gtmain_hi_bss + 0x709c\n"
    "\t.globl\tg_gtmain_active_draw_buf_idx\ng_gtmain_active_draw_buf_idx = s_gtmain_hi_bss + 0x70a0\n"
    "\t.globl\tg_gtmain_front_buffer_idx\ng_gtmain_front_buffer_idx = g_gtmain_active_draw_buf_idx\n"
    "\t.globl\tg_gtmain_disp_mask_state\ng_gtmain_disp_mask_state = s_gtmain_hi_bss + 0x70a4\n"
    "\t.globl\tg_gtmain_video_rate_div\ng_gtmain_video_rate_div = s_gtmain_hi_bss + 0x70a8\n"
    "\t.globl\tg_gtmain_camera_view_basis\ng_gtmain_camera_view_basis = s_gtmain_hi_bss + 0x70b4\n"
    "\t.globl\tg_gtmain_font_state\ng_gtmain_font_state = s_gtmain_hi_bss + 0x71a4\n"
    "\t.globl\tg_gtmain_font_base_tpage\ng_gtmain_font_base_tpage = s_gtmain_hi_bss + 0x71ac\n"
    "\t.globl\tg_gtmain_font_color_cmd\ng_gtmain_font_color_cmd = s_gtmain_hi_bss + 0x71b0\n"
    "\t.globl\tg_gtmain_font_color_hi_bytes\ng_gtmain_font_color_hi_bytes = s_gtmain_hi_bss + 0x71b2\n"
    "\t.globl\tg_gtmain_font_gpu_code\ng_gtmain_font_gpu_code = s_gtmain_hi_bss + 0x71b3\n"
    "\t.globl\tg_gtmain_font_cursor_xy\ng_gtmain_font_cursor_xy = s_gtmain_hi_bss + 0x71b4\n"
    "\t.globl\tg_gtmain_font_cursor_y\ng_gtmain_font_cursor_y = s_gtmain_hi_bss + 0x71b6\n"
    "\t.globl\tg_gtmain_font_ot_ptr\ng_gtmain_font_ot_ptr = s_gtmain_hi_bss + 0x71b8\n"
    "\t.globl\tg_gtmain_font_active_tpage\ng_gtmain_font_active_tpage = s_gtmain_hi_bss + 0x71bc\n"
    "\t.globl\tg_gtmain_font_pen_x\ng_gtmain_font_pen_x = s_gtmain_hi_bss + 0x71c0\n"
    "\t.globl\tg_gtmain_font_glyph_width\ng_gtmain_font_glyph_width = s_gtmain_hi_bss + 0x71c2\n"
    "\t.globl\tg_gtmain_xa_cur_sector\ng_gtmain_xa_cur_sector = s_gtmain_hi_bss + 0x71c4\n"
    "\t.globl\tg_gtmain_xa_sector_mask\ng_gtmain_xa_sector_mask = s_gtmain_hi_bss + 0x71c8\n"
    "\t.globl\tg_gtmain_xa_start_sector\ng_gtmain_xa_start_sector = s_gtmain_hi_bss + 0x71cc\n"
    "\t.globl\tg_gtmain_xa_end_sector\ng_gtmain_xa_end_sector = s_gtmain_hi_bss + 0x71d0\n"
    "\t.globl\tg_gtmain_xa_cd_mode\ng_gtmain_xa_cd_mode = s_gtmain_hi_bss + 0x71d4\n"
    "\t.globl\tg_gtmain_cd_last_cmd_param\ng_gtmain_cd_last_cmd_param = s_gtmain_hi_bss + 0x71dc\n"
    "\t.globl\tg_gtmain_cd_last_cmd_code\ng_gtmain_cd_last_cmd_code = s_gtmain_hi_bss + 0x71e0\n"
    "\t.globl\tg_gtmain_cd_last_status\ng_gtmain_cd_last_status = s_gtmain_hi_bss + 0x71e4\n"
    "\t.globl\tg_gtmain_loop_vsync_cb\ng_gtmain_loop_vsync_cb = s_gtmain_hi_bss + 0x71ec\n"
    "\t.globl\tg_gtmain_loop_total_ticks\ng_gtmain_loop_total_ticks = s_gtmain_hi_bss + 0x71f0\n"
    "\t.globl\tg_gtmain_active_loop_desc\ng_gtmain_active_loop_desc = s_gtmain_hi_bss + 0x71f4\n"
    "\t.globl\tg_gtmain_loop_frame_ticks\ng_gtmain_loop_frame_ticks = s_gtmain_hi_bss + 0x71f8\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = s_gtmain_hi_bss + 0x71fc\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = s_gtmain_hi_bss + 0x71fe\n"
    "\t.globl\tg_gtmain_car_loader_tex_slots\ng_gtmain_car_loader_tex_slots = s_gtmain_hi_bss + 0x7200\n"
    "\t.globl\tg_gtmain_car_loader_entry_id\ng_gtmain_car_loader_entry_id = s_gtmain_hi_bss + 0x7204\n"
    "\t.globl\tg_gtmain_car_loader_file_id\ng_gtmain_car_loader_file_id = s_gtmain_hi_bss + 0x7208\n"
    "\t.globl\tg_gtmain_car_loader_offset\ng_gtmain_car_loader_offset = s_gtmain_hi_bss + 0x720c\n"
    "\t.globl\tg_gtmain_car_loader_pal_slots\ng_gtmain_car_loader_pal_slots = s_gtmain_hi_bss + 0x7210\n"
    "\t.globl\tg_gtmain_ot_pool_state\ng_gtmain_ot_pool_state = s_gtmain_hi_bss + 0x7214\n"
    "\t.globl\tg_gtmain_cd_toc_table\ng_gtmain_cd_toc_table = s_gtmain_hi_bss + 0x7234\n"
    "\t.globl\tg_gtmain_iso_sector_buf\ng_gtmain_iso_sector_buf = s_gtmain_hi_bss + 0x7304\n"
    "\t.globl\tg_gtmain_iso_path_buf\ng_gtmain_iso_path_buf = s_gtmain_hi_bss + 0x7b04\n"
    "\t.globl\tg_gtmain_cd_read_rem_bytes\ng_gtmain_cd_read_rem_bytes = s_gtmain_hi_bss + 0x7b80\n"
    "\t.globl\tg_gtmain_cd_read_lba\ng_gtmain_cd_read_lba = s_gtmain_hi_bss + 0x7b84\n"
    "\t.globl\tg_gtmain_cd_read_dst_ptr\ng_gtmain_cd_read_dst_ptr = s_gtmain_hi_bss + 0x7b88\n"
    "\t.globl\tg_gtmain_mc_event_handles\ng_gtmain_mc_event_handles = s_gtmain_hi_bss + 0x7b94\n"
    "\t.globl\tg_gtmain_mc_done_callback\ng_gtmain_mc_done_callback = s_gtmain_hi_bss + 0x7bb4\n"
    "\t.globl\tg_gtmain_vsync_tick_count\ng_gtmain_vsync_tick_count = s_gtmain_hi_bss + 0x7bbc\n"
    "\t.globl\tg_gtmain_vsync_aux_counter\ng_gtmain_vsync_aux_counter = s_gtmain_hi_bss + 0x7bc0\n"
    "\t.globl\tg_gtmain_pad_driver_state\ng_gtmain_pad_driver_state = s_gtmain_hi_bss + 0x7bc4\n"
    "\t.globl\tg_gtmain_pad_dma_buf\ng_gtmain_pad_dma_buf = s_gtmain_hi_bss + 0x7c24\n"
    "\t.globl\tg_gtmain_pad_snapshot_buf\ng_gtmain_pad_snapshot_buf = s_gtmain_hi_bss + 0x7ca4\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtmain_hi_bss + 0x7d24\n"
    "\t.globl\tg_gtmain_sysdat_course_count\ng_gtmain_sysdat_course_count = s_gtmain_hi_bss + 0x7d30\n"
    "\t.globl\tg_gtmain_sysdat_car_count\ng_gtmain_sysdat_car_count = s_gtmain_hi_bss + 0x7d32\n"
    "\t.globl\tg_gtmain_sysdat_xa_count\ng_gtmain_sysdat_xa_count = s_gtmain_hi_bss + 0x7d36\n"
    "\t.globl\tg_gtmain_sysdat_course_keys\ng_gtmain_sysdat_course_keys = s_gtmain_hi_bss + 0x7d3c\n"
    "\t.globl\tg_gtmain_sysdat_course_info\ng_gtmain_sysdat_course_info = s_gtmain_hi_bss + 0x7d40\n"
    "\t.globl\tg_gtmain_sysdat_course_names\ng_gtmain_sysdat_course_names = s_gtmain_hi_bss + 0x7d44\n"
    "\t.globl\tg_gtmain_sysdat_car_codes\ng_gtmain_sysdat_car_codes = s_gtmain_hi_bss + 0x7d48\n"
    "\t.globl\tg_gtmain_sysdat_car_colors\ng_gtmain_sysdat_car_colors = s_gtmain_hi_bss + 0x7d4c\n"
    "\t.globl\tg_gtmain_sysdat_car_names\ng_gtmain_sysdat_car_names = s_gtmain_hi_bss + 0x7d50\n"
    "\t.globl\tg_gtmain_sysdat_xa_names\ng_gtmain_sysdat_xa_names = s_gtmain_hi_bss + 0x7d58\n"
    "\t.globl\tg_gtmain_sysdat_xa_tracks\ng_gtmain_sysdat_xa_tracks = s_gtmain_hi_bss + 0x7d5c\n"
    "\t.globl\t_padFuncIntGun\n_padFuncIntGun = s_gtmain_hi_bss + 0xbd24\n"
    "\t.globl\t_padFuncSetGunPort\n_padFuncSetGunPort = s_gtmain_hi_bss + 0xbd28\n"
    "\t.globl\t_padFuncGetGunPos\n_padFuncGetGunPos = s_gtmain_hi_bss + 0xbd2c\n"
    "\t.globl\tg_gtmain_runtime_lang_cfg\ng_gtmain_runtime_lang_cfg = s_gtmain_hi_bss + 0xbd34\n"
    "\t.globl\tg_gtmain_save_data_buf\ng_gtmain_save_data_buf = s_gtmain_hi_bss + 0xbd74\n"
    "\t.globl\tg_gtmain_player_credits\ng_gtmain_player_credits = s_gtmain_hi_bss + 0xbd78\n"
    "\t.globl\tg_gtmain_game_day_counter\ng_gtmain_game_day_counter = s_gtmain_hi_bss + 0xbd7c\n"
    "\t.globl\tg_gtmain_garage_header\ng_gtmain_garage_header = s_gtmain_hi_bss + 0xbd80\n"
    "\t.globl\tg_gtmain_garage_record_store\ng_gtmain_garage_record_store = s_gtmain_hi_bss + 0xbd8c\n"
    "\t.globl\tg_gtmain_owned_parts_table\ng_gtmain_owned_parts_table = s_gtmain_hi_bss + 0xe4a0\n"
    "\t.globl\tg_gtmain_license_progress\ng_gtmain_license_progress = s_gtmain_hi_bss + 0xe8c8\n"
    "\t.globl\tg_gtmain_license_record_names\ng_gtmain_license_record_names = s_gtmain_hi_bss + 0xe8e0\n"
    "\t.globl\tg_gtmain_course_time_records_primary\ng_gtmain_course_time_records_primary = s_gtmain_hi_bss + 0x112f8\n"
    "\t.globl\tg_gtmain_course_time_records_secondary\ng_gtmain_course_time_records_secondary = s_gtmain_hi_bss + 0x11790\n"
    "\t.globl\tspeed_test_400m_records\nspeed_test_400m_records = s_gtmain_hi_bss + 0x118e0\n"
    "\t.globl\tspeed_test_1000m_records\nspeed_test_1000m_records = s_gtmain_hi_bss + 0x11b10\n"
    "\t.globl\tspeed_test_max_speed_records\nspeed_test_max_speed_records = s_gtmain_hi_bss + 0x11d40\n"
    "\t.globl\tg_gtmain_arcade_records_bss\ng_gtmain_arcade_records_bss = s_gtmain_hi_bss + 0x11f70\n"
    "\t.globl\tg_gtmain_arcade_progress_records\ng_gtmain_arcade_progress_records = g_gtmain_arcade_records_bss\n"
    "\t.globl\tg_gtmain_arcade_time_attack_rankings\ng_gtmain_arcade_time_attack_rankings = s_gtmain_hi_bss + 0x120b0\n"
    "\t.globl\tg_gtmain_sim_time_attack_rankings\ng_gtmain_sim_time_attack_rankings = s_gtmain_hi_bss + 0x12650\n"
    "\t.globl\tg_gtmain_session_camera_setting\ng_gtmain_session_camera_setting = s_gtmain_hi_bss + 0x1288c\n"
    "\t.globl\tg_gtmain_hud_minimap_hide_flag\ng_gtmain_hud_minimap_hide_flag = s_gtmain_hi_bss + 0x12890\n"
    "\t.globl\tg_gtmain_default_camera_preset\ng_gtmain_default_camera_preset = s_gtmain_hi_bss + 0x12891\n"
    "\t.globl\tg_gtmain_driving_option_flag\ng_gtmain_driving_option_flag = s_gtmain_hi_bss + 0x12892\n"
    "\t.globl\tg_gtmain_vibration_disable_flag\ng_gtmain_vibration_disable_flag = s_gtmain_hi_bss + 0x12898\n"
    "\t.globl\tg_gtmain_bgm_music_setting\ng_gtmain_bgm_music_setting = s_gtmain_hi_bss + 0x12899\n"
    "\t.globl\tg_gtmain_sfx_volume_setting\ng_gtmain_sfx_volume_setting = s_gtmain_hi_bss + 0x1289a\n"
    "\t.globl\tg_gtmain_arcade_2p_lap_index\ng_gtmain_arcade_2p_lap_index = s_gtmain_hi_bss + 0x1289d\n"
    "\t.globl\tg_gtmain_arcade_replay_tag\ng_gtmain_arcade_replay_tag = s_gtmain_hi_bss + 0x1289e\n"
    "\t.globl\tg_gtmain_sim_2p_lap_index\ng_gtmain_sim_2p_lap_index = s_gtmain_hi_bss + 0x128a8\n"
    "\t.globl\tg_gtmain_sim_replay_tag\ng_gtmain_sim_replay_tag = s_gtmain_hi_bss + 0x128aa\n"
    "\t.globl\tg_gtmain_p1_controller_config\ng_gtmain_p1_controller_config = s_gtmain_hi_bss + 0x128b4\n"
    "\t.globl\tg_gtmain_p2_controller_config\ng_gtmain_p2_controller_config = s_gtmain_hi_bss + 0x128dd\n"
    "\t.globl\tg_gtmain_save_data_checksum\ng_gtmain_save_data_checksum = s_gtmain_hi_bss + 0x12918\n"
    "\t.globl\tg_gtmain_session_settings\ng_gtmain_session_settings = s_gtmain_hi_bss + 0x12928\n"
    "\t.globl\tg_gtmain_active_event_kind\ng_gtmain_active_event_kind = s_gtmain_hi_bss + 0x12929\n"
    "\t.globl\tg_gtmain_active_stage_phase\ng_gtmain_active_stage_phase = s_gtmain_hi_bss + 0x1292a\n"
    "\t.globl\tg_gtmain_active_series_or_license_class\ng_gtmain_active_series_or_license_class = s_gtmain_hi_bss + 0x1292c\n"
    "\t.globl\tg_gtmain_active_round_or_license_test\ng_gtmain_active_round_or_license_test = s_gtmain_hi_bss + 0x1292d\n"
    "\t.globl\tg_gtmain_player_car_entry\ng_gtmain_player_car_entry = s_gtmain_hi_bss + 0x1292e\n"
    "\t.globl\tg_gtmain_player_car_color\ng_gtmain_player_car_color = s_gtmain_hi_bss + 0x12930\n"
    "\t.globl\tg_gtmain_player_car_option_b3\ng_gtmain_player_car_option_b3 = s_gtmain_hi_bss + 0x12931\n"
    "\t.globl\tg_gtmain_player_car_option_b4\ng_gtmain_player_car_option_b4 = s_gtmain_hi_bss + 0x12932\n"
    "\t.globl\tg_gtmain_player_car_option_b5\ng_gtmain_player_car_option_b5 = s_gtmain_hi_bss + 0x12933\n"
    "\t.globl\tg_gtmain_p2_car_entry\ng_gtmain_p2_car_entry = s_gtmain_hi_bss + 0x1298e\n"
    "\t.globl\tg_gtmain_race_bgm_shuffle_bag\ng_gtmain_race_bgm_shuffle_bag = s_gtmain_hi_bss + 0x129ee\n"
    "\t.globl\tg_gtmain_replay_bgm_shuffle_bag\ng_gtmain_replay_bgm_shuffle_bag = s_gtmain_hi_bss + 0x129fe\n"
    "\t.globl\tg_gtmain_replay_primary_buf\ng_gtmain_replay_primary_buf = s_gtmain_hi_bss + 0x12a10\n"
    "\t.globl\tg_gtmain_replay_primary_lap_times\ng_gtmain_replay_primary_lap_times = s_gtmain_hi_bss + 0x12a14\n"
    "\t.globl\tg_gtmain_replay_primary_course_id\ng_gtmain_replay_primary_course_id = s_gtmain_hi_bss + 0x12ba4\n"
    "\t.globl\tg_gtmain_replay_primary_car_id\ng_gtmain_replay_primary_car_id = s_gtmain_hi_bss + 0x12bb0\n"
    "\t.globl\tg_gtmain_replay_primary_physics_opt\ng_gtmain_replay_primary_physics_opt = s_gtmain_hi_bss + 0x12c11\n"
    "\t.globl\tg_gtmain_replay_primary_series_class\ng_gtmain_replay_primary_series_class = s_gtmain_hi_bss + 0x12c74\n"
    "\t.globl\tg_gtmain_replay_primary_test_subindex\ng_gtmain_replay_primary_test_subindex = s_gtmain_hi_bss + 0x12c75\n"
    "\t.globl\tg_gtmain_replay_primary_session_cat\ng_gtmain_replay_primary_session_cat = s_gtmain_hi_bss + 0x12d40\n"
    "\t.globl\tg_gtmain_replay_primary_event_kind\ng_gtmain_replay_primary_event_kind = s_gtmain_hi_bss + 0x12d41\n"
    "\t.globl\tg_gtmain_replay_primary_stage_subkind\ng_gtmain_replay_primary_stage_subkind = s_gtmain_hi_bss + 0x12d42\n"
    "\t.globl\tg_gtmain_replay_primary_spec_param\ng_gtmain_replay_primary_spec_param = s_gtmain_hi_bss + 0x12d45\n"
    "\t.globl\tg_gtmain_replay_primary_input_stream\ng_gtmain_replay_primary_input_stream = s_gtmain_hi_bss + 0x12d4c\n"
    "\t.globl\tg_gtmain_replay_ghost_buf\ng_gtmain_replay_ghost_buf = s_gtmain_hi_bss + 0x14d64\n"
    "\t.globl\tg_gtmain_replay_ghost_car_flags\ng_gtmain_replay_ghost_car_flags = s_gtmain_hi_bss + 0x14f04\n"
    "\t.globl\tg_gtmain_replay_ghost_car_spec\ng_gtmain_replay_ghost_car_spec = s_gtmain_hi_bss + 0x14f08\n"
    "\t.globl\tg_gtmain_replay_ghost_header_tail\ng_gtmain_replay_ghost_header_tail = s_gtmain_hi_bss + 0x15094\n"
    "\t.globl\tg_gtmain_replay_ghost_valid_count\ng_gtmain_replay_ghost_valid_count = s_gtmain_hi_bss + 0x1509a\n"
    "\t.globl\tg_gtmain_replay_ghost_input_stream\ng_gtmain_replay_ghost_input_stream = s_gtmain_hi_bss + 0x150a0\n"
    "\t.globl\tg_gtmain_player_name_entry_buf\ng_gtmain_player_name_entry_buf = s_gtmain_hi_bss + 0x170b8\n"
    "\t.globl\tg_gtmain_jp_sky_resource_buf\ng_gtmain_jp_sky_resource_buf = s_gtmain_hi_bss + 0x1710c\n"
    "\t.globl\tg_gtos_jp_shared_scratch_buf\ng_gtos_jp_shared_scratch_buf = s_gtmain_hi_bss + 0x1d10c\n"
    "\t.globl\tg_gtmain_car_param_db_buf\ng_gtmain_car_param_db_buf = g_gtos_jp_shared_scratch_buf\n"
    "\t.globl\tg_gtmain_car_param_db_count_base\ng_gtmain_car_param_db_count_base = s_gtmain_hi_bss + 0x1d11a\n"
    "\t.globl\tg_gtmain_car_param_db_section_offsets\ng_gtmain_car_param_db_section_offsets = s_gtmain_hi_bss + 0x1d11c\n"
    "\t.globl\tg_gtmain_car_param_db_payload_base\ng_gtmain_car_param_db_payload_base = s_gtmain_hi_bss + 0x1d124\n"
    "\t.globl\tg_gtmain_mc_replay_block_map\ng_gtmain_mc_replay_block_map = s_gtmain_hi_bss + 0x2e90c\n"
    "\t.globl\tg_gtmain_mc_replay_contents_buf\ng_gtmain_mc_replay_contents_buf = s_gtmain_hi_bss + 0x2eb0c\n"
    "\t.globl\tg_gtmain_car_staging_buf_0\ng_gtmain_car_staging_buf_0 = s_gtmain_hi_bss + 0xce10c\n"
    "\t.globl\tg_gtmain_car_staging_buf_1\ng_gtmain_car_staging_buf_1 = s_gtmain_hi_bss + 0xd410c\n"
    "\t.globl\tg_gtmain_car_staging_buf_2\ng_gtmain_car_staging_buf_2 = s_gtmain_hi_bss + 0xda10c\n"
    "\t.globl\tg_gtmain_text_glyph_cache\ng_gtmain_text_glyph_cache = s_gtmain_hi_bss + 0xec10c\n"
    "\t.globl\tg_gtos_ot_double_buf\ng_gtos_ot_double_buf = s_gtmain_hi_bss + 0xf210c\n"
    "\t.globl\tg_gtmain_hud_time_and_fog_buf\ng_gtmain_hud_time_and_fog_buf = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_time_str\ng_gtmain_hud_total_time_str = g_gtos_ot_double_buf\n"
    "\t.globl\tg_gtmain_hud_total_record_str\ng_gtmain_hud_total_record_str = s_gtmain_hi_bss + 0xf211c\n"
    "\t.globl\tg_gtmain_hud_fastest_lap_str\ng_gtmain_hud_fastest_lap_str = s_gtmain_hi_bss + 0xf212c\n"
    "\t.globl\tg_gtmain_course_fog_lut\ng_gtmain_course_fog_lut = s_gtmain_hi_bss + 0xf213c\n"
    "\t.globl\tg_gtmain_race_ot_buf_0\ng_gtmain_race_ot_buf_0 = s_gtmain_hi_bss + 0xf41fc\n"
    "\t.globl\tg_gtos_gpu_pkt_pool0\ng_gtos_gpu_pkt_pool0 = s_gtmain_hi_bss + 0xfc10c\n"
    "\t.globl\tg_gtmain_race_ot_buf_1\ng_gtmain_race_ot_buf_1 = s_gtmain_hi_bss + 0xfc51c\n"
    "\t.globl\tg_gtmain_race_prim_pool_0\ng_gtmain_race_prim_pool_0 = s_gtmain_hi_bss + 0x10483c\n"
    "\t.globl\tg_gtos_gpu_pkt_pool1\ng_gtos_gpu_pkt_pool1 = s_gtmain_hi_bss + 0x10c10c\n"
    "\t.globl\tg_gtos_mc_save_area\ng_gtos_mc_save_area = s_gtmain_hi_bss + 0x11c10c\n"
    "\t.globl\tg_gtmain_menu_work_area\ng_gtmain_menu_work_area = g_gtos_mc_save_area\n"
    "\t.globl\tg_gtmain_time_records_table_ptr\ng_gtmain_time_records_table_ptr = s_gtmain_hi_bss + 0x11c110\n"
    "\t.globl\tg_gtmain_result_lap_pad_0\ng_gtmain_result_lap_pad_0 = s_gtmain_hi_bss + 0x11c118\n"
    "\t.globl\tg_gtmain_result_lap_color_index\ng_gtmain_result_lap_color_index = s_gtmain_hi_bss + 0x11c11a\n"
    "\t.globl\tg_gtmain_result_lap_pad_1\ng_gtmain_result_lap_pad_1 = s_gtmain_hi_bss + 0x11c134\n"
    "\t.globl\tg_gtmain_result_lap_pad_2\ng_gtmain_result_lap_pad_2 = s_gtmain_hi_bss + 0x11c138\n"
    "\t.globl\tg_gtmain_prize_credit_color_index\ng_gtmain_prize_credit_color_index = s_gtmain_hi_bss + 0x11c154\n"
    "\t.globl\tg_gtmain_license_result_tim_buf\ng_gtmain_license_result_tim_buf = s_gtmain_hi_bss + 0x12010c\n"
    "\t.globl\tg_gtmain_prize_tim_frame_count\ng_gtmain_prize_tim_frame_count = s_gtmain_hi_bss + 0x12011a\n"
    "\t.globl\tg_gtmain_race_prim_pool_1\ng_gtmain_race_prim_pool_1 = s_gtmain_hi_bss + 0x12483c\n"
    "\t.globl\tg_gtos_mc_op_ctx\ng_gtos_mc_op_ctx = s_gtmain_hi_bss + 0x13b10c\n"
    "\t.globl\tg_gtmain_mc_screen_state\ng_gtmain_mc_screen_state = g_gtos_mc_op_ctx\n"
    "\t.globl\tg_gtmain_mc_file_category\ng_gtmain_mc_file_category = s_gtmain_hi_bss + 0x13b114\n"
    "\t.globl\tg_gtmain_mc_load_mode_flag\ng_gtmain_mc_load_mode_flag = s_gtmain_hi_bss + 0x13b115\n"
    "\t.globl\ts_g_gtmain_mc_replay_size_field_work\ns_g_gtmain_mc_replay_size_field_work = s_gtmain_hi_bss + 0x13b15e\n"
    "\t.globl\tg_gtmain_mc_replay_submode\ng_gtmain_mc_replay_submode = s_gtmain_hi_bss + 0x13b164\n"
    "\t.globl\tg_gtmain_mc_replay_action_code\ng_gtmain_mc_replay_action_code = g_gtmain_mc_replay_submode\n"
    "\t.globl\tg_gtmain_mc_replay_session_cat\ng_gtmain_mc_replay_session_cat = s_gtmain_hi_bss + 0x13b165\n"
    "\t.globl\tg_gtmain_mc_replay_subindex\ng_gtmain_mc_replay_subindex = s_gtmain_hi_bss + 0x13b166\n"
    "\t.globl\tg_gtmain_mc_replay_course_id\ng_gtmain_mc_replay_course_id = s_gtmain_hi_bss + 0x13b167\n"
    "\t.globl\tg_gtmain_mc_replay_car_id\ng_gtmain_mc_replay_car_id = s_gtmain_hi_bss + 0x13b168\n"
    "\t.globl\tgt_g_gtmain_mc_replay_total_time\ngt_g_gtmain_mc_replay_total_time = s_gtmain_hi_bss + 0x13b16c\n"
    "\t.globl\tg_gtmain_mc_replay_event_kind\ng_gtmain_mc_replay_event_kind = s_gtmain_hi_bss + 0x13b170\n"
    "\t.globl\tg_gtmain_mc_choice_allow_cancel\ng_gtmain_mc_choice_allow_cancel = s_gtmain_hi_bss + 0x13b171\n"
    "\t.globl\tg_gtmain_mc_screen_draw_cb\ng_gtmain_mc_screen_draw_cb = s_gtmain_hi_bss + 0x13b5b8\n"
    "\t.globl\tg_gtmain_quick_menu_state\ng_gtmain_quick_menu_state = s_gtmain_hi_bss + 0x13c10c\n"
    "\t.globl\tg_gtmain_quick_menu_car_yaw\ng_gtmain_quick_menu_car_yaw = s_gtmain_hi_bss + 0x13c10e\n"
    "\t.globl\tg_gtmain_license_current_test_idx\ng_gtmain_license_current_test_idx = s_gtmain_hi_bss + 0x13c113\n"
    "\t.globl\tg_gtmain_license_next_test_idx\ng_gtmain_license_next_test_idx = s_gtmain_hi_bss + 0x13c117\n"
    "\t.globl\tg_gtmain_license_unlocked_count\ng_gtmain_license_unlocked_count = s_gtmain_hi_bss + 0x13c118\n"
    "\t.globl\tg_gtmain_quick_menu_show_car_flag\ng_gtmain_quick_menu_show_car_flag = s_gtmain_hi_bss + 0x13c119\n"
    "\t.globl\tg_gtmain_quick_menu_next_session_flag\ng_gtmain_quick_menu_next_session_flag = s_gtmain_hi_bss + 0x13c11a\n"
    "\t.globl\tg_gtmain_quick_menu_kind\ng_gtmain_quick_menu_kind = s_gtmain_hi_bss + 0x13c11b\n"
    "\t.globl\tg_gtmain_records_selected_course\ng_gtmain_records_selected_course = s_gtmain_hi_bss + 0x13c11c\n"
    "\t.globl\tg_gtmain_title_anim_blink_parity\ng_gtmain_title_anim_blink_parity = s_gtmain_hi_bss + 0x13c138\n"
    "\t.globl\tg_gtmain_title_anim_countdown\ng_gtmain_title_anim_countdown = s_gtmain_hi_bss + 0x13c13a\n"
    "\t.globl\tg_gtmain_license_records_group_ptr\ng_gtmain_license_records_group_ptr = s_gtmain_hi_bss + 0x13c200\n"
    "\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache = s_gtmain_hi_bss + 0x13d10c\n"
    "\t.globl\tg_gtmain_kanji_glyph_cache\ng_gtmain_kanji_glyph_cache = g_gtmain_shared_kanji_cache\n"
    "\t.globl\tg_gtmain_shared_kanji_cache_end\ng_gtmain_shared_kanji_cache_end = s_gtmain_hi_bss + 0x13d93c\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtmain_hi_bss + 0x14483c\n"
    "\t.globl\t_ctor_pad0\n_ctor_pad0 = s_gtmain_hi_bss + 0x144844\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtmain_hi_bss + 0x144848\n"
#endif
);
