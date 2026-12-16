/* Japan race result captions (.rdata) and mutable HUD/result label tables (.data). */

#include "race_labels.h"
#include "gtmain_race_result_labels_jp.h"

const char k_gtmain_soclip_overflow_fmt[24] = "SOCLIPTMP(%d) >= 1024\n";
static const char g_gtmain_ordinal_th[4] = "th";
static const char g_gtmain_ordinal_rd[4] = "rd";
static const char g_gtmain_ordinal_nd[4] = "nd";
static const char g_gtmain_ordinal_st[4] = "st";
static const char k_gtmain_hud_go_label[4] = "GO!";
static const char k_gtmain_hud_ready_label[12] = "Ready...";
static const char k_gtmain_hud_full_throttle_label[16] = "Full Throttle!";
static const char k_gtmain_hud_changing_tires_label[16] = "Changing Tires";
static const char k_gtmain_hud_wrong_way_label[12] = "Wrong Way";
static const char k_gtmain_hud_press_any_btn_label[20] = "Press Any Button";
static const char k_gtmain_hud_test_result_label[12] = "Test Result";
static const char k_gtmain_hud_playback_label[12] = "Play Back";
static const char k_gtmain_hud_continue_label[12] = "Continue";
static const char k_gtmain_hud_you_failed_label[12] = "You failed";
static const char k_gtmain_hud_you_passed_label[12] = "You passed";
static const char k_gtmain_hud_point_standing_label[16] = "Point Standing";
static const char k_gtmain_hud_final_result_label[16] = "Final Result";
static const char k_gtmain_hud_time_result_label[12] = "Time Result";
static const char k_gtmain_hud_result_label[8] = "Result";
static const char k_gtmain_hud_car_name_hdr[36] = "CAR NAME  ----------------------";
static const char k_gtmain_hud_winner_label[8] = "Winner";
static const char k_gtmain_hud_max_speed_label[12] = "Max Speed";
static const char k_gtmain_hud_0_1000m_label[12] = "0 - 1000m";
static const char k_gtmain_hud_0_400m_label[12] = "0 - 400m";
static const char k_gtmain_hud_time_trial_label[12] = "Time Trial";
static const char k_gtmain_hud_time_attack_label[12] = "Time Attack";
static const char k_gtmain_hud_final_label[8] = "Final";
static const char k_gtmain_hud_course_name_hdr[36] = "COURSE NAME --------------------";
static const char k_gtmain_hud_session_hdr[16] = "xxxxth Session";
static const char k_gtmain_hud_qualify_label[8] = "Qualify";
static const char k_gtmain_hud_test_run_label[12] = "Test Run";
const char g_gtmain_replay_label[8] = "Replay";
static const char k_gtmain_hud_finish_label[8] = "Finish";
static const char k_gtmain_hud_start_label[8] = "START";

const char *g_gtmain_ordinal_suffix_table[4] = {
    g_gtmain_ordinal_st,
    g_gtmain_ordinal_nd,
    g_gtmain_ordinal_rd,
    g_gtmain_ordinal_th,
};

struct RaceResultLabel g_gtmain_track_banner_labels[10] = {
    { 0, 0, k_gtmain_hud_continue_label },
    { 0, 0, k_gtmain_hud_playback_label },
    { 0, 0, k_gtmain_hud_test_result_label },
    { 0, 0, k_gtmain_hud_press_any_btn_label },
    { 0, 0, k_gtmain_hud_wrong_way_label },
    { 0, 0, k_gtmain_hud_changing_tires_label },
    { 0, 0, k_gtmain_hud_full_throttle_label },
    { 0, 0, k_gtmain_hud_ready_label },
    { 0, 0, k_gtmain_hud_go_label },
    { 0, 0, 0 },
};

struct RaceResultLabel g_gtmain_race_caption_labels[22] = {
    { 0, 0, k_gtmain_hud_start_label },
    { 0, 0, k_gtmain_hud_finish_label },
    { 0, 0, g_gtmain_replay_label },
    { 0, 0, k_gtmain_hud_test_run_label },
    { 0, 0, k_gtmain_hud_qualify_label },
    { 0, 0, k_gtmain_hud_session_hdr },
    { 0, 0, k_gtmain_hud_course_name_hdr },
    { 0, 0, k_gtmain_hud_final_label },
    { 0, 0, k_gtmain_hud_time_attack_label },
    { 0, 0, k_gtmain_hud_time_trial_label },
    { 0, 0, k_gtmain_hud_0_400m_label },
    { 0, 0, k_gtmain_hud_0_1000m_label },
    { 0, 0, k_gtmain_hud_max_speed_label },
    { 0, 0, k_gtmain_hud_winner_label },
    { 0, 0, k_gtmain_hud_car_name_hdr },
    { 0, 0, k_gtmain_hud_result_label },
    { 0, 0, k_gtmain_hud_time_result_label },
    { 0, 0, k_gtmain_hud_final_result_label },
    { 0, 0, k_gtmain_hud_point_standing_label },
    { 0, 0, k_gtmain_hud_you_passed_label },
    { 0, 0, k_gtmain_hud_you_failed_label },
    { 0, 0, 0 },
};

signed char g_gtmain_replay_blink_counter = 0;

asm("\t.globl\tg_gtmain_track_banner_text_base\n"
    "g_gtmain_track_banner_text_base = g_gtmain_track_banner_labels + 4\n"
    "\t.globl\tg_gtmain_license_test_result_label\n"
    "g_gtmain_license_test_result_label = g_gtmain_track_banner_labels + 16\n"
    "\t.globl\tg_gtmain_press_any_button_label\n"
    "g_gtmain_press_any_button_label = g_gtmain_track_banner_labels + 24\n"
    "\t.globl\tg_gtmain_race_caption_text_base\n"
    "g_gtmain_race_caption_text_base = g_gtmain_race_caption_labels + 4\n"
    "\t.globl\tg_gtmain_caption_replay_entry\n"
    "g_gtmain_caption_replay_entry = g_gtmain_race_caption_labels + 16\n"
    "\t.globl\tg_gtmain_caption_test_run_entry\n"
    "g_gtmain_caption_test_run_entry = g_gtmain_race_caption_labels + 24\n"
    "\t.globl\tg_gtmain_caption_qualify_entry\n"
    "g_gtmain_caption_qualify_entry = g_gtmain_race_caption_labels + 32\n"
    "\t.globl\tg_gtmain_result_session_heading_ptr\n"
    "g_gtmain_result_session_heading_ptr = g_gtmain_race_caption_labels + 44\n"
    "\t.globl\tg_gtmain_caption_course_name_entry\n"
    "g_gtmain_caption_course_name_entry = g_gtmain_race_caption_labels + 48\n"
    "\t.globl\tg_gtmain_result_course_heading_ptr\n"
    "g_gtmain_result_course_heading_ptr = g_gtmain_race_caption_labels + 52\n"
    "\t.globl\tg_gtmain_license_pass_fail_labels\n"
    "g_gtmain_license_pass_fail_labels = g_gtmain_race_caption_labels + 152\n");
