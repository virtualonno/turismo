/* Menu descriptors, custom-font tuning captions, race/memory-card strings,
 * and cup event name table. */

#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"

extern char g_gtos_cup_s_0[];
extern char g_gtos_cup_s_1[];
extern char g_gtos_cup_s_2[];
extern char g_gtos_cup_s_3[];
extern char g_gtos_cup_s_4[];
extern char g_gtos_cup_s_5[];
extern char g_gtos_cup_s_6[];
extern char g_gtos_cup_s_7[];
extern char g_gtos_cup_s_8[];
extern char g_gtos_cup_s_9[];
extern char g_gtos_cup_s_11[];
extern char g_gtos_cup_s_12[];
extern char g_gtos_cup_s_13[];
extern char g_gtos_cup_s_14[];
extern char g_gtos_cup_s_15[];
extern char g_gtos_cup_s_16[];
extern char g_gtos_cup_s_17[];
extern char g_gtos_cup_s_18[];

extern char k_gtmain_str_records[];

struct GTScreenDescriptor g_gtmain_license_award_screen = {
    0x200, k_gtmain_str_congratulation, license_acquired_update, license_acquired_draw,
    license_acquired_init, menu_screen_noop, 18,
};
struct GTScreenDescriptor g_gtmain_license_name_entry_screen = {
    0x200, k_gtmain_str_enter_your_name, license_name_entry_update, license_name_entry_draw,
    license_name_entry_init, menu_screen_noop, 0x12,
};
struct GTScreenDescriptor g_gtmain_license_records_screen = {
    0x200, k_gtmain_str_records, license_records_update, license_records_draw,
    license_records_init, menu_screen_noop, 0xe,
};
static int s_gtmain_license_records_pad = 0;

/* Tuning descriptions in the menu font encoding. */
unsigned char k_gtmain_jp_qualify_entry_title[12] = "\x0d\x3c\x21\x38\x03\x02\x38\x19\x21";
unsigned char k_gtmain_jp_race_grid_title[16] = "\x19\x1b\x03\x20\x0a\x3c\x13\x02\x13\x38\x1e\x22";
unsigned char k_gtmain_jp_qualify_pit_title[16] = "\x12\x0f\x38\x2a\x08\x0b\x04\x2a\x38\x03\x1a\x1e\x17\x36\x3c";
unsigned char k_gtmain_jp_race_pit_title[16] = "\x3a\x03\x19\x04\x2a\x38\x03\x1a\x1e\x17\x36\x3c";
unsigned char k_gtmain_jp_machine_setting_title[8] = "\x1a\x1e\x20\x0a\x3c\x13";
unsigned char k_gtmain_jp_tune_setup_title[8] = "\x27\x03\x1f\x4b\x49";
unsigned char k_gtmain_jp_change_parts_title[8] = "\x27\x03\x1f\x46\x3f";
unsigned char k_gtmain_jp_tune_spring_rate_title[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x26\x25\x3a\x03\x21";
unsigned char k_gtmain_jp_tune_ride_height_title[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x48\x47\x4b\x49";
unsigned char k_gtmain_jp_tune_damper_title[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x1c\x3c\x27\x03";
unsigned char k_gtmain_jp_tune_camber_title[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x10\x33\x3c\x26\x03";
unsigned char k_gt_tune_title_stabilizer[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x19\x1b\x28\x37\x0b\x16\x03";
unsigned char k_gt_tune_title_brake_balance[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x2b\x3a\x03\x10";
unsigned char k_gtmain_jp_tune_gear_ratio_title[12] = "\x0d\x3c\x18\x3c\x04\x3e\x4a\x11\x09\x4e";
unsigned char g_gtmain_us_memcard_prompt_mismatch[16] = { 0x0d, 0x3c, 0x18, 0x3c, 0x04, 0x1b, 0x03, 0x2f, 0x2b, 0x03, 0x19, 0x21, 0x3d, 0x00, 0x00, 0x00 };
unsigned char k_gtmain_jp_tune_downforce_title[20] = "\x43\x50\x1a\x1e\x20\x0a\x3c\x13\x04\x1c\x0c\x3c\x2a\x0e\x03\x19";
unsigned char k_gt_tune_title_tires[12] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x1b\x0b\x34";
unsigned char k_gt_tune_title_brake_type[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x2b\x3a\x03\x10\x10\x1e\x21";
unsigned char k_gt_tune_title_suspension_type[16] = "\x15\x19\x2d\x3c\x17\x36\x3c\x04\x15\x19\x10\x1e\x21";
unsigned char k_gt_tune_title_computer[16] = "\x0d\x3c\x18\x3c\x04\x14\x3c\x29\x35\x03\x1b\x03";
unsigned char k_gt_tune_title_turbine_type[16] = "\x0d\x3c\x18\x3c\x04\x1b\x03\x28\x3c\x10\x1e\x21";
unsigned char k_gt_tune_title_na_tuning[16] = "\x0d\x3c\x18\x3c\x04\x06\x05\x1d\x35\x03\x24\x3c\x13";
unsigned char k_gt_tune_title_gear_type[12] = "\x42\x4c\x44\x04\x11\x09\x10\x1e\x21";
unsigned char k_gt_tune_title_flywheel[12] = "\x42\x4c\x44\x04\x2a\x37\x0b\x2e\x0b\x03\x39";
unsigned char k_gt_tune_title_clutch[12] = "\x42\x4c\x44\x04\x12\x37\x1e\x1d";
unsigned char k_gt_tune_title_drive_shaft[16] = "\x42\x4c\x44\x04\x2c\x3b\x2d\x37\x17\x33\x2a\x21";
unsigned char k_gt_tune_title_muffler[20] = "\x41\x02\x4d\x40\x44\x04\x31\x2a\x37\x03\x02\x0d\x09\x12\x38\x03\x23";
unsigned char k_gt_tune_title_intercooler[16] = "\x41\x40\x02\x4d\x40\x44\x04\x0b\x3c\x1b\x03\x12\x03\x37\x03";
unsigned char k_gtmain_mc_delete_setting_title[12] = { 0x51, 0x38, 0x03, 0x21, 0x04, 0x1a, 0x1e, 0x20, 0x0a, 0x3c, 0x13, 0x00 };
unsigned char k_gtmain_mc_save_setting_title[12] = { 0x1a, 0x03, 0x2b, 0x04, 0x1a, 0x1e, 0x20, 0x0a, 0x3c, 0x13, 0x00, 0x00 };
unsigned char k_gtmain_mc_load_setting_title[12] = { 0x3b, 0x03, 0x22, 0x04, 0x1a, 0x1e, 0x20, 0x0a, 0x3c, 0x13, 0x00, 0x00 };
unsigned char k_gtmain_jp_help_setting_return[12] = "\x2d\x32\x34\x1a\x54\x25\x73\x90";
unsigned char k_gt_tune_desc_default_parts[12] = "\x35\x40\x1e\x50\x36\x14\x3d\x0a\x33";
unsigned char k_gtmain_jp_help_pit_setting[8] = "\x2d\x32\x34\x1a\x54\x25";
unsigned char k_gtmain_jp_help_change_parts[8] = "\x3d\x0a\x33\x8a\x69";
unsigned char k_gtmain_jp_help_setup[8] = "\x47\x29\x54\x82\x79";
unsigned char k_gtmain_jp_help_test_run[8] = "\x40\x4f\x0a\x7c\x6a";
unsigned char k_gtmain_jp_help_start_qualify[8] = "\x24\x1f\x4f\x40\x18\x1b";
unsigned char k_gtmain_jp_help_start_race[4] = "\x51\x0a\x2b";
unsigned char k_gtmain_jp_help_save_setting[16] = "\x2d\x32\x34\x1a\x54\x25\x35\x0a\x2f\x14\x8b\x7e";
unsigned char k_gtmain_jp_help_load_setting[16] = "\x2d\x32\x34\x1a\x54\x25\x35\x0a\x2f\x14\x86\x16\x6d\x16";
unsigned char k_gtmain_jp_help_skip_qualify[12] = "\x24\x1f\x4f\x40\x18\x1b\x73\x90";
unsigned char k_gtmain_jp_help_exit_race[8] = "\x51\x0a\x2b\x73\x90";
unsigned char k_gtmain_jp_help_entry_list[8] = "\x1d\x54\x36\x4f\x0a\x5a\x87";
unsigned char k_gtmain_jp_help_check_grid[16] = "\x2b\x2f\x0a\x34\x1a\x54\x25\x09\x25\x4f\x32\x37\x14\x5a\x87";
unsigned char k_gtmain_jp_hint_switch_to_parts[12] = "\x64\x71\x14\x3d\x0a\x33\x14\x5a\x87";
unsigned char k_gtmain_jp_hint_switch_to_setup[12] = "\x64\x71\x14\x82\x79\x81\x14\x5a\x87";
unsigned char k_gtmain_jp_hint_parts_swap_unused[12] = "\x0c\x0b\x3d\x0a\x33\x14\x8a\x69";
unsigned char k_gtmain_jp_help_spring_rate[12] = "\x64\x71\x14\x3c\x3a\x51\x0a\x36";
unsigned char k_gtmain_jp_help_ride_height[8] = "\x64\x71\x14\x72\x6b";
unsigned char k_gtmain_jp_help_damper[8] = "\x64\x71\x14\x30\x54\x3d\x0a";
unsigned char k_gtmain_jp_help_stabilizer[12] = "\x64\x71\x14\x2b\x2f\x3e\x4e\x1b\x28\x0a";
unsigned char k_gtmain_jp_help_camber[12] = "\x64\x71\x14\x22\x4a\x54\x3c\x0a";
unsigned char k_gtmain_jp_help_brake_balance[12] = "\x64\x71\x14\x41\x51\x0a\x22\x3c\x4e\x54\x2b";
unsigned char k_gtmain_jp_help_turbo_boost[12] = "\x64\x71\x14\x2f\x0a\x45\x41\x0a\x2b\x36\x55";
unsigned char k_gtmain_jp_help_gear_ratio[12] = "\x64\x71\x14\x59\x7d\x23\x19\x89";
unsigned char k_gtmain_jp_help_drivetrain_unused_a[12] = "\x64\x71\x14\x40\x18\x1b\x38\x50\x23\x19";
unsigned char k_gtmain_jp_help_drivetrain_unused_b[8] = "\x64\x71\x14\x61\x5c\x83\x68";
unsigned char k_gtmain_jp_help_downforce[8] = "\x64\x71\x14\x61\x92\x84\x78";
unsigned char k_gt_tune_cur_tires[8] = "\x64\x71\x14\x2f\x1b\x4b";
unsigned char k_gt_tune_cur_brake_type[8] = "\x64\x71\x14\x41\x51\x0a\x22";
unsigned char k_gt_tune_cur_brake_controller[8] = "\x64\x71\x14\x41\x51\x0a\x22";
unsigned char k_gt_tune_cur_suspension_type[12] = "\x64\x71\x14\x27\x2b\x22\x32\x36";
unsigned char k_gt_tune_cur_stabilizers[12] = "\x64\x71\x14\x2b\x2f\x3e\x4e\x1b\x28\x0a";
unsigned char k_gt_tune_cur_computer[12] = "\x64\x71\x14\x26\x54\x3f\x4c\x0a\x2f\x0a";
unsigned char k_gt_tune_cur_turbine_type[12] = "\x64\x71\x14\x2f\x0a\x3e\x54\x22\x32\x36";
unsigned char k_gt_tune_cur_na_tuning[12] = "\x64\x71\x14\x07\x05\x31\x4c\x0a\x39\x54\x25";
unsigned char k_gt_tune_cur_gear_type[12] = "\x64\x71\x14\x23\x19\x22\x32\x36";
unsigned char k_gt_tune_cur_flywheel[12] = "\x64\x71\x14\x40\x4e\x1b\x44\x1b\x0a\x50";
unsigned char k_gt_tune_cur_clutch[8] = "\x64\x71\x14\x24\x4e\x32\x31";
unsigned char k_gt_tune_cur_drive_shaft[12] = "\x64\x71\x14\x42\x52\x43\x4e\x29\x4a\x40\x36";
unsigned char k_gt_tune_cur_muffler[16] = "\x64\x71\x14\x47\x40\x4e\x0a\x13\x1d\x19\x24\x4f\x0a\x38\x0a";
unsigned char k_gt_tune_cur_intercooler[12] = "\x64\x71\x14\x1b\x54\x2f\x0a\x24\x0a\x4e\x0a";
unsigned char k_gtmain_jp_desc_spring_rate[20] = "\x7b\x66\x14\x3c\x3a\x51\x0a\x36\x17\x85\x8f\x0f\x11\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_ride_height[16] = "\x7b\x66\x14\x72\x6b\x17\x85\x8f\x0f\x11\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_damper[20] = "\x29\x4d\x32\x24\x19\x41\x2e\x0a\x3c\x0a\x14\x63\x76\x92\x82\x79";
unsigned char k_gtmain_jp_desc_camber[16] = "\x3a\x21\x34\x1a\x41\x22\x4a\x54\x3c\x0a\x5b\x14\x82\x79";
unsigned char k_gtmain_jp_desc_stabilizer[20] = "\x7b\x66\x85\x8f\x0f\x11\x52\x0a\x50\x6c\x78\x17\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_brake_balance[20] = "\x41\x51\x0a\x22\x14\x7b\x66\x3c\x4e\x54\x2b\x17\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_turbo_boost[20] = "\x70\x80\x41\x0a\x2b\x36\x55\x02\x3d\x53\x0a\x17\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_gear_ratio[12] = "\x23\x19\x51\x29\x1f\x17\x82\x79\x0f\x15\x10";
unsigned char k_gtmain_jp_desc_drivetrain_unused[12] = "\x40\x18\x1b\x38\x50\x23\x19\x14\x82\x79";
unsigned char k_gtmain_jp_desc_downforce[20] = "\x7b\x66\x14\x30\x1c\x54\x40\x1e\x0a\x2b\x17\x82\x79\x0f\x15\x10";
unsigned char k_gt_tune_desc_semi_racing_tires[12] = "\x2b\x46\x0a\x33\x7c\x6a\x8e\x2f\x1b\x4b";
unsigned char k_gt_tune_desc_racing_tires[8] = "\x51\x0a\x2b\x8e\x2f\x1b\x4b";
unsigned char k_gtmain_jp_desc_tire_unused_a[16] = "\x2b\x42\x4f\x54\x36\x51\x0a\x2b\x8e\x2e\x40\x36\x2d\x32\x36";
unsigned char k_gtmain_jp_desc_tire_unused_b[16] = "\x7f\x5e\x51\x0a\x2b\x8e\x3b\x0a\x37\x2d\x32\x36";
unsigned char k_gtmain_jp_desc_susp_unused_a[12] = "\x19\x54\x30\x0a\x2d\x32\x34\x1a\x54\x25";
unsigned char k_gtmain_jp_desc_susp_unused_b[12] = "\x1f\x0a\x3c\x0a\x2d\x32\x34\x1a\x54\x25";
unsigned char k_gt_tune_desc_carbon_brake_pads[16] = "\x20\x0a\x45\x54\x48\x2f\x4f\x32\x24\x3d\x32\x37";
unsigned char k_gt_tune_desc_brake_balance[16] = "\x7b\x66\x14\x41\x51\x0a\x22\x3c\x4e\x54\x2b\x17\x82\x79";
unsigned char k_gt_tune_desc_susp_street_spec[12] = "\x2b\x36\x4f\x0a\x36\x2b\x43\x32\x24";
unsigned char k_gt_tune_desc_susp_circuit_spec[12] = "\x27\x0a\x22\x32\x36\x2b\x43\x32\x24";
unsigned char k_gt_tune_desc_susp_full_custom[16] = "\x40\x50\x20\x2b\x2f\x47\x1b\x2c\x09\x27\x0a\x3e\x2b";
unsigned char k_gt_tune_desc_stabilizer_roll[16] = "\x6e\x56\x14\x52\x0a\x50\x17\x77\x65\x0f\x15\x10";
unsigned char k_gt_tune_desc_sports_computer[12] = "\x2b\x46\x0a\x33\x26\x54\x3f\x4c\x0a\x2f\x0a";
unsigned char k_gt_tune_desc_lightly_modified[8] = "\x4e\x1b\x36\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_turbo_racing[16] = "\x51\x0a\x2b\x8e\x3c\x4e\x54\x2b\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_turbo_0_400[16] = "\x03\x01\x04\x03\x03\x8e\x80\x3d\x53\x0a\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_turbo_max_speed[16] = "\x70\x6b\x7d\x8e\x06\x05\x08\x3d\x53\x0a\x31\x4c\x0a\x54";
unsigned char k_gtmain_jp_desc_part_unused[16] = "\x2b\x46\x0a\x33\x7c\x6a\x8e\x4e\x1b\x36\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_na_light_racing[12] = "\x51\x0a\x2b\x8e\x4e\x1b\x36\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_na_heavy_racing[12] = "\x51\x0a\x2b\x8e\x3b\x0a\x37\x31\x4c\x0a\x54";
unsigned char k_gt_tune_desc_gear_close_ratio[8] = "\x24\x52\x2b\x51\x29\x1f";
unsigned char k_gt_tune_desc_gear_super_close[12] = "\x2b\x0a\x3d\x0a\x24\x52\x2b\x51\x29\x1f";
unsigned char k_gt_tune_desc_gear_full_custom[16] = "\x40\x50\x20\x2b\x2f\x47\x1b\x2c\x09\x27\x0a\x3e\x2b";
unsigned char k_gt_tune_desc_flywheel_response[12] = "\x1d\x54\x2a\x54\x51\x2b\x46\x54\x2b\x67\x75";
unsigned char k_gt_tune_desc_clutch_power[8] = "\x60\x57\x24\x4e\x32\x31";
unsigned char k_gt_tune_desc_clutch_twin_blade[16] = "\x33\x1b\x54\x42\x51\x0a\x36\x60\x57\x24\x4e\x32\x31";
unsigned char k_gt_tune_desc_clutch_triple_blade[16] = "\x36\x4f\x42\x50\x42\x51\x0a\x36\x60\x57\x24\x4e\x32\x31";
unsigned char k_gt_tune_desc_carbon_prop_shaft[16] = "\x20\x0a\x45\x54\x7a\x14\x42\x52\x43\x4e\x29\x4a\x40\x36";
unsigned char k_gt_tune_desc_muffler_sports[12] = "\x2b\x46\x0a\x33\x47\x40\x4e\x0a";
unsigned char k_gt_tune_desc_muffler_competition[8] = "\x5f\x5d\x8e\x47\x40\x4e\x0a";
unsigned char k_gt_tune_desc_muffler_racing[16] = "\x51\x0a\x2b\x8e\x2b\x36\x51\x0a\x36\x47\x40\x4e\x0a";
unsigned char k_gt_tune_desc_intercooler_high_cap[12] = "\x80\x8d\x91\x1b\x54\x2f\x0a\x24\x0a\x4e\x0a";
char k_osk_end_key_str[4] = "END";

/* Race types and results. */
char k_gtmain_str_single_race[12] = "Single Race";
char k_gtmain_str_time_attack[12] = "Time Attack";
char k_gtmain_str_2p_versus[16] = "2 Player Battle";
char k_gtmain_str_time_trial[12] = "Time Trial";
char k_gtmain_str_arcade_hifi[12] = "Arcade HiFi";
char k_gtmain_str_gt_hifi[8] = "GT HiFi";
char k_gtmain_str_result[8] = "Result";
char k_gtmain_str_you_get_new_record[24] = "You Get The New Record!";
char k_gtmain_str_enter_your_name[20] = "Enter Your Name.";
char g_gtmain_str_total_time[12] = "Total Time";
char k_gtmain_str_lap_time[12] = "Lap Time";
char k_gtmain_str_lap[4] = "Lap";
char k_gtmain_str_cancel[8] = "Cancel";
char k_gtmain_str_save_new_record[20] = "Save  New Record?";
char k_gtmain_str_new_record[12] = "New Record!";
char k_gtmain_str_player1_win[16] = "Player 1 WIN!";
char k_gtmain_str_player2_win[16] = "Player 2 WIN!";
char k_gtmain_str_draw[8] = "Draw";
char k_gtmain_str_get_bonus_item[20] = "Get The Bonus Item!";
char k_gtmain_str_check_your_goodies[20] = "Check Your Goodies.";
char k_gtmain_str_start[8] = "Start";
char k_gtmain_str_try_again[12] = "Try Again";
char k_gtmain_str_change_machine[16] = "Change Machine";
char k_gtmain_str_change_course[16] = "Change Course";
char k_gtmain_str_records[8] = "Records";
char k_gtmain_str_records_ellipsis[12] = "Records ...";
char k_gtmain_str_menu_replay[8] = "Replay";
char k_gtmain_str_save_replay[16] = "Save Replay ...";
char k_gtmain_str_load_ghost_replay[24] = "Load Ghost Replay ...";
char g_rpl_lbl_4[8] = "Exit";
char k_gtmain_str_check_grid[16] = "Check Grid ...";
char k_gtmain_str_grid[8] = "Grid";
char k_gtmain_str_machine[8] = "Machine";
char g_gtmain_str_no_entry[16] = "- No Entry -";
char k_gtmain_str_menu_continue[12] = "Continue";
char k_gtmain_str_get_gold_prize[20] = "GET THE GOLD PRIZE!";
char k_gtmain_str_get_silver_prize[24] = "GET THE SILVER PRIZE!";
char k_gtmain_str_get_bronze_prize[24] = "GET THE BRONZE PRIZE!";
char k_gtmain_str_failed[8] = "FAILED";
char k_gtmain_str_press_any_button[20] = "Press Any Button";
char k_gtmain_str_congratulation[16] = "Congratulation!";
char k_gtmain_str_get_b_license[20] = "Get The B License!";
char k_gtmain_str_get_a_license[20] = "Get The A License!";
char k_gtmain_str_get_ia_license[20] = "Get The IA License!";
char k_gtmain_str_try_session[16] = "Try Session   ";
char k_gtmain_fmt_decimal[4] = "%d";
char k_gtmain_fmt_session_num[12] = "Session %d";
char k_gtmain_str_get_new_machine[24] = "Get The New Machine!";
char k_gtmain_str_check_your_garage[20] = "Check Your Garage.";
char k_gtmain_str_bonus_credit[16] = "Bonus Credit";
char k_gtmain_str_total_credit[16] = "Total Credit";
char k_gtmain_str_pole_position[16] = "Pole Position";
char k_gtmain_str_you_win[12] = "You Win!!";
char k_gtmain_str_credit_unit[4] = "Cr";
char g_gtmain_championship_bonus_str[20] = "Championship Bonus";
char k_gtmain_str_0_400m_challenge[20] = "0-400m Challenge";
char k_gtmain_str_0_1000m_challenge[20] = "0-1000m Challenge";
char g_gtmain_max_speed_challenge_str[20] = "Max Speed Challenge";
char k_gtmain_str_0_400m_records[16] = "0-400m Records";
char k_gtmain_str_0_1000m_records[16] = "0-1000m Records";
char k_gtmain_str_max_speed_records[20] = "Max Speed Records";
char k_gtmain_str_time[8] = "Time";
char k_gtmain_str_ranking[8] = "Ranking";
char k_gtmain_str_max_speed[12] = "Max Speed";
char k_gtmain_str_out_of_ranking[16] = "Out Of Ranking";
char k_gtmain_fmt_rank_th[8] = "%dth";
char g_gtmain_fmt_speed_kmh[8] = "%dKm/h";
char k_gtmain_str_championship[16] = "Championship";
char k_gtmain_str_next_session[16] = "Next Session";
char k_gtmain_str_transmission[16] = "Transmission";
char k_gtmain_str_gearbox_at[4] = "AT";
char k_gtmain_str_gearbox_mt[4] = "MT";
char k_gtmain_str_change_parts_hdr[16] = "CHANGE PARTS";
char k_gtmain_str_setup_hdr[8] = "SET UP";
char k_gtmain_str_confirm_start_qualify[16] = "Start Qualify ?";
char k_gtmain_str_confirm_start_race[16] = "Start Race ?";
char k_gtmain_str_yes[4] = "Yes";
char k_gtmain_str_no[4] = "No";
char k_gtmain_str_confirm_skip_qualify[16] = "Skip Qualify ?";
char k_gtmain_str_confirm_exit_champ[20] = "Exit Championship ?";
char k_gtmain_str_drivetrain_fr[4] = "FR";
char k_gtmain_str_drivetrain_ff[4] = "FF";
char k_gtmain_str_drivetrain_4wd[4] = "4WD";
char k_gtmain_str_drivetrain_mr[4] = "MR";
char k_gtmain_str_drivetrain_rr[4] = "RR";
char g_gtmain_unit_power_ps[4] = "PS";
char k_gtmain_unit_weight_kg[4] = "Kg";
char k_gtmain_fmt_points[8] = "%dpts";
char g_gtmain_unit_rpm_upper[4] = "RPM";
char k_gtmain_unit_kmh[8] = "Km/h";
char k_gtmain_fmt_rpm_lower[8] = "%drpm";
char k_gtmain_unit_x1000_rpm[12] = "*1000rpm";
char k_gtmain_unit_torque_kgm[4] = "kgm";
char g_gtmain_unit_torque_kgm_slash[8] = "kgm/";
char k_gtmain_unit_power_ps_slash[4] = "PS/";
char g_gtmain_str_max_power[12] = "Max Power";
char k_gtmain_str_max_torque[12] = "Max Torque";
char k_gtmain_btn_label_r1[4] = "R1";
char tune_part_summary_screen[4] = "L1";
char g_gtmain_btn_label_r[4] = "R";
char k_gtmain_btn_label_l[4] = "L";
char k_gtmain_mc_files_free_fmt[20] = "%d/%d files free.";
char k_gtmain_str_machine_setting[20] = "Machine Setting ...";
char k_gtmain_str_pit_test_run[12] = "Test Run";
char k_gtmain_str_pit_start_qualify[16] = "Start Qualify";
char k_gtmain_pit_str_start_race[12] = "Start Race";
char k_gtmain_pit_str_race_end[12] = "Race End";
char k_gtmain_pit_str_entry_list[16] = "Entry List ...";
char k_gtmain_pit_str_check_grid[16] = "Check Grid ...";
char k_gtmain_pit_str_set_up[12] = "Set Up ...";
char k_gtmain_pit_str_change_parts[20] = "Change Parts ...";
char k_gtmain_pit_str_save_setting[20] = "Save Setting ...";
char k_gtmain_pit_str_load_setting[20] = "Load Setting ...";
char k_gtmain_pit_str_return[8] = "Return";

/* Tuning controls and part labels. */
char k_gt_tune_group_suspension[12] = "SUSPENSION";
char k_gt_tune_group_engine[8] = "ENGINE";
char k_gtmain_tune_str_aerodynamics[16] = "AERO DYNAMICS";
char k_gt_tune_group_drivetrain[12] = "DRIVE TRAIN";
char k_gt_tune_group_aspiration[12] = "ASPIRATION";
char k_gtmain_empty_text_label[4] = "";
char k_gtmain_tune_str_front[8] = "Front";
char k_gtmain_tune_str_rear[8] = "Rear";
char k_gtmain_tune_str_balance[8] = "Balance";
char k_gtmain_tune_str_spring_rate[12] = "Spring Rate";
char k_gtmain_tune_str_ride_height[12] = "Ride Height";
char k_gtmain_tune_str_damper[8] = "Damper";
char k_gtmain_tune_str_stabilizer[12] = "Stabilizer";
char k_gtmain_tune_str_camber[8] = "Camber";
char k_gtmain_tune_str_brake[8] = "Brake";
char k_gtmain_tune_str_turbo_boost[12] = "Turbo Boost";
char k_gtmain_tune_str_gear_ratio[12] = "Gear Ratio";
char k_gtmain_tune_str_down_force[12] = "Down Force";
char k_gtmain_tune_str_drag_coeff[4] = "cd";
char k_gt_tune_lbl_tires[12] = "Tire Set";
char k_gtmain_tune_str_wheel[8] = "Wheel";
char k_gt_tune_lbl_brake_type[12] = "Brake Kit";
char k_gt_tune_lbl_brake_controller[20] = "Brake Controller";
char k_gt_tune_lbl_suspension_type[16] = "Suspension Kit";
char k_gt_tune_lbl_computer[12] = "Computer";
char k_gt_tune_lbl_turbine_type[12] = "Turbine Kit";
char k_gt_tune_lbl_na_tuning[12] = "NA Tuning";
char k_gtmain_tune_str_aero_parts[12] = "Aero Parts";
char k_gt_tune_lbl_gear_type[12] = "Gear Kit";
char k_gt_tune_lbl_flywheel[12] = "Flywheel";
char k_gt_tune_lbl_clutch[8] = "Clutch";
char k_gt_tune_lbl_drive_shaft[16] = "Propeller Shaft";
char k_gt_tune_lbl_muffler_air_filter[20] = "Muffler, Air-Filter";
char k_gt_tune_lbl_intercooler[12] = "Intercooler";
char k_gtmain_str_ordinal_1st[4] = "1st";
char k_gtmain_str_ordinal_2nd[4] = "2nd";
char k_gtmain_str_ordinal_3rd[4] = "3rd";
char k_gtmain_str_ordinal_4th[4] = "4th";
char k_gtmain_str_ordinal_5th[4] = "5th";
char k_gtmain_str_ordinal_6th[4] = "6th";
char k_gtmain_str_ordinal_7th[4] = "7th";
char k_gtmain_str_gear_final[8] = "Final";
char k_gtmain_str_turbo_boost[8] = "Boost";
char k_gt_tune_lbl_front_stabilizer[20] = "Front Stabilizer";
char k_gt_tune_lbl_rear_stabilizer[16] = "Rear Stabilizer";
char k_gt_tune_lbl_normal[8] = "Normal";
char k_gtmain_tire_fmt_front[8] = "F:%s";
char k_gtmain_tire_fmt_rear[8] = "R:%s";
char k_gt_tune_lbl_semi_r_hh[16] = "Semi-R : H H";
char k_gt_tune_lbl_semi_r_sh[16] = "Semi-R : S H";
char k_gt_tune_lbl_semi_r_hs[16] = "Semi-R : H S";
char k_gt_tune_lbl_semi_r_ss[16] = "Semi-R : S S";
char k_gt_tune_lbl_racing_hh[16] = "Racing : H H";
char k_gt_tune_lbl_racing_sh[16] = "Racing : S H";
char k_gt_tune_lbl_racing_hs[16] = "Racing : H S";
char k_gt_tune_lbl_racing_ss[16] = "Racing : S S";
char k_gt_tune_lbl_racing[8] = "Racing";
char k_gt_tune_lbl_sports[8] = "Sports";
char k_gt_tune_lbl_semi_racing[12] = "Semi Racing";
char k_gt_tune_lbl_racing_support[16] = "Racing Support";
char k_gt_tune_lbl_soft[8] = "Soft";
char k_gt_tune_lbl_medium[8] = "Midium";
char k_gt_tune_lbl_hard[8] = "Hard";
char k_gt_tune_lbl_tuned_rom[12] = "Tuned Rom";
char k_gt_tune_lbl_spec1[8] = "Spec 1";
char k_gt_tune_lbl_spec2[8] = "Spec 2";
char k_gt_tune_lbl_spec3[8] = "Spec 3";
char k_gt_tune_lbl_spec4[8] = "Spec 4";
char k_gt_tune_lbl_stage1[8] = "Stage 1";
char k_gt_tune_lbl_stage2[8] = "Stage 2";
char k_gt_tune_lbl_stage3[8] = "Stage 3";
char k_gt_tune_lbl_close[8] = "Close";
char k_gt_tune_lbl_super_close[12] = "Super Close";
char k_gt_tune_lbl_single[8] = "Single";
char k_gt_tune_lbl_twin[8] = "Twin";
char k_gt_tune_lbl_triple[8] = "Triple";
char k_gt_tune_lbl_carbon[8] = "Carbon";

/* Memory-card menus and status messages. */
char k_gtmain_mc_save_game_label[12] = "Save Game";
char k_gtmain_mc_load_game_label[12] = "Load Game";
char k_gtmain_eu_mc_new_file_label[16] = "- New File -";
char k_gtmain_eu_mc_exit_label[12] = "- Exit -";
char k_gtmain_replay_list_str_ok[8] = "- Ok -";
char k_gtmain_replay_str_time_attack[12] = "TIME ATTACK";
char k_gtmain_replay_str_0_400m[8] = "0-400";
char k_gtmain_replay_str_0_1000m[8] = "0-1000";
char k_gtmain_replay_str_max_speed[12] = "MAX SPEED";
char k_gtmain_replay_str_championship[16] = "CHAMPIONSHIP";
char k_gtmain_replay_str_test_course[12] = "TEST COURSE";
char k_gtmain_replay_str_license[8] = "LICENSE";
char k_gtmain_replay_fmt_license_b[16] = "LICENSE B-%d";
char k_gtmain_replay_fmt_license_a[16] = "LICENSE A-%d";
char k_gtmain_replay_fmt_license_ia[16] = "LICENSE IA-%d";
/* EUC-JP: "他のマシン用のファイルです。" */
unsigned char k_gtmain_mc_other_car_file_txt[32] =
    "\xc2\xbe\xa4\xce\xa5\xde\xa5\xb7\xa5\xf3\xcd\xd1\xa4\xce\xa5\xd5"
    "\xa5\xa1\xa5\xa4\xa5\xeb\xa4\xc7\xa4\xb9\xa1\xa3";
/* EUC-JP: "パーツが足りません。" */
unsigned char k_gtmain_mc_missing_parts_txt[24] =
    "\xa5\xd1\xa1\xbc\xa5\xc4\xa4\xac\xc2\xad\xa4\xea\xa4\xde\xa4\xbb"
    "\xa4\xf3\xa1\xa3";
/* EUC-JP: "ロードできます。" */
unsigned char k_gtmain_mc_can_load_txt[20] = "\xa5\xed\xa1\xbc\xa5\xc9\xa4\xc7\xa4\xad\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "上書きします。" */
unsigned char k_gtmain_eu_mc_overwrite_txt[16] = "\xbe\xe5\xbd\xf1\xa4\xad\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "中止します。" */
unsigned char k_gtmain_eu_mc_cancel_txt[16] = "\xc3\xe6\xbb\xdf\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "新規ファイルです。" */
unsigned char k_gtmain_eu_mc_new_file_txt[20] =
    "\xbf\xb7\xb5\xac\xa5\xd5\xa5\xa1\xa5\xa4\xa5\xeb\xa4\xc7\xa4\xb9"
    "\xa1\xa3";
/* EUC-JP: "実行します。" */
unsigned char g_mc_act_8[16] = "\xbc\xc2\xb9\xd4\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "削除します。" */
unsigned char k_gtmain_mc_delete_txt[16] = "\xba\xef\xbd\xfc\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "名前を変更します。" */
unsigned char g_mc_act_2[20] =
    "\xcc\xbe\xc1\xb0\xa4\xf2\xca\xd1\xb9\xb9\xa4\xb7\xa4\xde\xa4\xb9"
    "\xa1\xa3";
/* EUC-JP: "空きセクタが足りません。" */
unsigned char g_mc_act_4[28] =
    "\xb6\xf5\xa4\xad\xa5\xbb\xa5\xaf\xa5\xbf\xa4\xac\xc2\xad\xa4\xea"
    "\xa4\xde\xa4\xbb\xa4\xf3\xa1\xa3";
/* EUC-JP: "再生します。" */
unsigned char g_mc_act_3[16] = "\xba\xc6\xc0\xb8\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "コース、またはゲームモードが違います。" */
unsigned char g_mc_act_5[40] =
    "\xa5\xb3\xa1\xbc\xa5\xb9\xa1\xa2\xa4\xde\xa4\xbf\xa4\xcf\xa5\xb2"
    "\xa1\xbc\xa5\xe0\xa5\xe2\xa1\xbc\xa5\xc9\xa4\xac\xb0\xe3\xa4\xa4"
    "\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "リプレイデータを作成します。" */
unsigned char k_gtmain_replay_prompt_create_data[32] =
    "\xa5\xea\xa5\xd7\xa5\xec\xa5\xa4\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xf2"
    "\xba\xee\xc0\xae\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3";
/* EUC-JP: "確保するブロック数を決定して下さい。" */
unsigned char k_gtmain_replay_prompt_select_blocks[40] =
    "\xb3\xce\xca\xdd\xa4\xb9\xa4\xeb\xa5\xd6\xa5\xed\xa5\xc3\xa5\xaf"
    "\xbf\xf4\xa4\xf2\xb7\xe8\xc4\xea\xa4\xb7\xa4\xc6\xb2\xbc\xa4\xb5"
    "\xa4\xa4\xa1\xa3";
char k_gtos_replay_delete_prompt[32] = "Press L1+R1 to Delete Mode.\n";
char k_gtos_replay_delete_prompt_negcon[28] = "Press L+R to Delete Mode.\n";
char k_gtmain_jp_mc_need_sector_fmt[16] = "need %d sector.";
char k_gtmain_jp_mc_files_free_sector_fmt[32] = "%d files  %d/%d sector free.";
char k_gtmain_replay_str_sector_unit[8] = "sector";
char k_gtmain_mc_slot_number_fmt[8] = "No.%d";
char k_gtmain_replay_str_spot_race[12] = "SPOT RACE";

/* Race cup name lookup and its two menu descriptors. */
char *k_gtmain_cup_event_name_table[26] = {
    g_gtos_cup_s_0,
    g_gtos_cup_s_1,
    g_gtos_cup_s_2,
    g_gtos_cup_s_3,
    g_gtos_cup_s_4,
    g_gtos_cup_s_5,
    g_gtos_cup_s_6,
    g_gtos_cup_s_7,
    g_gtos_cup_s_8,
    g_gtos_cup_s_9,
    k_gtmain_replay_str_spot_race,
    k_gtmain_replay_str_spot_race,
    k_gtmain_replay_str_spot_race,
    k_gtmain_replay_str_spot_race,
    k_gtmain_replay_str_spot_race,
    g_gtos_cup_s_11,
    g_gtos_cup_s_12,
    g_gtos_cup_s_13,
    g_gtos_cup_s_14,
    g_gtos_cup_s_15,
    g_gtos_cup_s_16,
    g_gtos_cup_s_17,
    g_gtos_cup_s_18,
    g_gtos_cup_s_18,
    g_gtos_cup_s_18,
    g_gtos_cup_s_18,
};
struct GTScreenDescriptor g_gtmain_menu_root_screen_desc = {
    0x200, 0, race_menu_root_update, race_menu_root_draw,
    race_menu_root_init, race_menu_root_exit, 0,
};
struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc = {
    0x200, 0, race_menu_exit_update, race_menu_exit_draw,
    race_menu_exit_init, menu_screen_noop, 0,
};

asm("\t.globl\tk_gtmain_empty_label_str\n"
    "k_gtmain_empty_label_str = k_gtmain_empty_text_label\n"
    "\t.globl\tg_tune_empty\n"
    "g_tune_empty = k_gtmain_empty_text_label\n"
    "\t.globl\tg_mc_act_1\n"
    "g_mc_act_1 = k_gtmain_mc_delete_txt\n");
