#ifdef VERSION_US
struct ReplayHeader;
extern char g_gtos_us_replay_new_file_label[];
extern char g_gtos_us_replay_exit_entry_label[];
extern char g_gtos_us_replay_ok_entry_label[];
extern char g_gtos_us_replay_time_trial_label[];
extern char g_gtos_us_replay_accel_400m_label[];
extern char g_gtos_us_replay_accel_1000m_label[];
extern char g_gtos_us_replay_max_speed_label[];
extern char g_gtos_us_replay_test_course_label[];
extern char g_gtos_us_replay_license_label[];
extern char g_gtos_us_replay_license_b_fmt[];
extern char k_gtos_mc_rename_complete_status_jp[];
extern char g_gtos_us_replay_license_ia_fmt[];
extern char g_gtos_us_mc_sector_unit_str[];
extern char *g_gtos_cup_event_names_us[];
extern char *g_gtos_replay_event_mode_strs_us[];
extern int g_gtos_opt_flags_or_replay_entries;
extern int g_gtos_replay_delete_tint_us;
extern int g_gtos_replay_dim_ineligible_us;
extern unsigned char g_gtos_replay_delete_anim_us;
extern struct ReplayHeader *g_gtos_us_replay_header_ptr;

#define RID_FUNC                replay_item_draw_us
#define RID_NEW_FILE_LABEL      g_gtos_us_replay_new_file_label
#define RID_EXIT_ENTRY_LABEL    g_gtos_us_replay_exit_entry_label
#define RID_OK_ENTRY_LABEL      g_gtos_us_replay_ok_entry_label
#define RID_TIME_TRIAL_LABEL    g_gtos_us_replay_time_trial_label
#define RID_ACCEL_400M_LABEL    g_gtos_us_replay_accel_400m_label
#define RID_ACCEL_1000M_LABEL   g_gtos_us_replay_accel_1000m_label
#define RID_MAX_SPEED_LABEL     g_gtos_us_replay_max_speed_label
#define RID_TEST_COURSE_LABEL   g_gtos_us_replay_test_course_label
#define RID_LICENSE_LABEL       g_gtos_us_replay_license_label
#define RID_LICENSE_B_FMT       g_gtos_us_replay_license_b_fmt
#define RID_LICENSE_A_FMT       k_gtos_mc_rename_complete_status_jp
#define RID_LICENSE_IA_FMT      g_gtos_us_replay_license_ia_fmt
#define RID_SECTOR_UNIT_STR     g_gtos_us_mc_sector_unit_str
#define RID_CUP_EVENT_NAMES     g_gtos_cup_event_names_us
#define RID_EVENT_MODE_STRS     g_gtos_replay_event_mode_strs_us
#define RID_ENTRIES             g_gtos_opt_flags_or_replay_entries
#define RID_DELETE_TINT         g_gtos_replay_delete_tint_us
#define RID_DIM_INELIGIBLE      g_gtos_replay_dim_ineligible_us
#define RID_DELETE_ANIM         g_gtos_replay_delete_anim_us
#define RID_HEADER_PTR          g_gtos_us_replay_header_ptr
#define RID_COURSE_DISPLAY_NAME car_display_name

#include "replay_item_draw_west.h"

asm("\t.globl\treplay_item_draw_jp\nreplay_item_draw_jp = replay_item_draw_us\n");

char g_gtos_replay_list_menu_state[16] = { 0, 0, 0, 4, 0, 0, 0, 0, 0, 36, 4, 1, 0, 0, 0, 0 };
asm("\t.globl\tg_gtos_replay_list_menu_us\ng_gtos_replay_list_menu_us = g_gtos_replay_list_menu_state\n"
    "\t.globl\tg_gtos_replay_list_menu_cursor\ng_gtos_replay_list_menu_cursor = g_gtos_replay_list_menu_state + 1\n");

extern char g_rpl_mc_str_0[], g_rpl_mc_str_1[], g_rpl_mc_str_2[], g_rpl_mc_str_3[], g_rpl_mc_str_4[], g_rpl_mc_str_5[], g_rpl_mc_str_6[], g_rpl_mc_str_7[], g_rpl_mc_str_8[];
extern char g_tune_empty[];

char *k_gtos_replay_mc_action_table[6][5] = {
    { (char *)g_rpl_mc_str_0, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, (char *)g_rpl_mc_str_3, (char *)g_rpl_mc_str_3 },
    { (char *)g_rpl_mc_str_4, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, g_tune_empty, (char *)g_rpl_mc_str_5 },
    { (char *)g_rpl_mc_str_6, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7 },
    { (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, g_tune_empty, g_tune_empty },
};

char g_gtos_name_edit_keyboard_us[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
char g_tune_empty[4] = "";
asm("\t.globl\tg_gtos_mc_osk_edit_state\ng_gtos_mc_osk_edit_state = g_gtos_name_edit_keyboard_us\n"
    "\t.globl\tk_gtmain_empty_text_label\nk_gtmain_empty_text_label = g_tune_empty\n");

extern char g_us_cup_bss_0[], g_us_cup_bss_1[], g_us_cup_bss_2[], g_us_cup_bss_3[], g_us_cup_bss_4[], g_us_cup_bss_5[], g_us_cup_bss_6[], g_us_cup_bss_7[], g_us_cup_bss_8[], g_us_cup_bss_9[], g_us_cup_bss_10[], g_us_cup_bss_11[], g_us_cup_bss_12[], g_us_cup_bss_13[], g_us_cup_bss_14[], g_us_cup_bss_15[], g_us_cup_bss_16[], g_us_cup_bss_17[];
extern char g_us_cup_empty[];
char *g_gtos_cup_event_names_us[26] = {
    g_us_cup_bss_0, g_us_cup_bss_1, g_us_cup_bss_2, g_us_cup_bss_3,
    g_us_cup_bss_4, g_us_cup_bss_5, g_us_cup_bss_6, g_us_cup_bss_7,
    g_us_cup_bss_8, g_us_cup_bss_9, g_us_cup_bss_10, g_us_cup_bss_10,
    g_us_cup_bss_10, g_us_cup_bss_10, g_us_cup_bss_10, g_us_cup_bss_11,
    g_us_cup_bss_12, g_us_cup_bss_13, g_us_cup_bss_14, g_us_cup_bss_15,
    g_us_cup_bss_16, g_us_cup_bss_17, (char *)g_us_cup_empty, (char *)g_us_cup_empty,
    (char *)g_us_cup_empty, (char *)g_us_cup_empty,
};
#endif

#ifdef VERSION_EU
struct ReplayHeader;
extern char g_gtos_eu_replay_new_file_label[];
extern char g_gtos_eu_replay_exit_entry_label[];
extern char g_gtos_eu_replay_ok_entry_label[];
extern char g_gtos_eu_replay_time_trial_label[];
extern char g_gtos_eu_replay_accel_400m_label[];
extern char g_gtos_eu_replay_accel_1000m_label[];
extern char g_gtos_eu_replay_max_speed_label[];
extern char g_gtos_eu_replay_test_course_label[];
extern char g_gtos_eu_replay_license_label[];
extern char g_gtos_eu_replay_license_b_fmt[];
extern char g_gtos_eu_replay_license_a_fmt[];
extern char g_gtos_eu_replay_license_ia_fmt[];
extern char g_gtos_eu_mc_sector_unit_str[];
extern char *g_gtos_cup_event_names_eu[];
extern char *g_gtos_replay_event_mode_strs_eu[];
extern int g_gtos_replay_list_entries_eu;
extern int g_gtos_replay_delete_tint_eu;
extern int g_gtos_replay_dim_ineligible_eu;
extern char g_gtos_replay_delete_anim_eu[];
extern struct ReplayHeader *g_gtos_eu_replay_header_ptr;

#define RID_FUNC                replay_item_draw_eu
#define RID_NEW_FILE_LABEL      g_gtos_eu_replay_new_file_label
#define RID_EXIT_ENTRY_LABEL    g_gtos_eu_replay_exit_entry_label
#define RID_OK_ENTRY_LABEL      g_gtos_eu_replay_ok_entry_label
#define RID_TIME_TRIAL_LABEL    g_gtos_eu_replay_time_trial_label
#define RID_ACCEL_400M_LABEL    g_gtos_eu_replay_accel_400m_label
#define RID_ACCEL_1000M_LABEL   g_gtos_eu_replay_accel_1000m_label
#define RID_MAX_SPEED_LABEL     g_gtos_eu_replay_max_speed_label
#define RID_TEST_COURSE_LABEL   g_gtos_eu_replay_test_course_label
#define RID_LICENSE_LABEL       g_gtos_eu_replay_license_label
#define RID_LICENSE_B_FMT       g_gtos_eu_replay_license_b_fmt
#define RID_LICENSE_A_FMT       g_gtos_eu_replay_license_a_fmt
#define RID_LICENSE_IA_FMT      g_gtos_eu_replay_license_ia_fmt
#define RID_SECTOR_UNIT_STR     g_gtos_eu_mc_sector_unit_str
#define RID_CUP_EVENT_NAMES     g_gtos_cup_event_names_eu
#define RID_EVENT_MODE_STRS     g_gtos_replay_event_mode_strs_eu
#define RID_ENTRIES             g_gtos_replay_list_entries_eu
#define RID_DELETE_TINT         g_gtos_replay_delete_tint_eu
#define RID_DIM_INELIGIBLE      g_gtos_replay_dim_ineligible_eu
#define RID_DELETE_ANIM         (*(unsigned char *)g_gtos_replay_delete_anim_eu)
#define RID_HEADER_PTR          g_gtos_eu_replay_header_ptr
#define RID_COURSE_DISPLAY_NAME course_display_name_eu

#include "replay_item_draw_west.h"

asm("\t.globl\treplay_item_draw_jp\nreplay_item_draw_jp = replay_item_draw_eu\n");

char g_gtos_replay_list_menu_state[16] = { 0, 0, 0, 4, 0, 0, 0, 0, 0, 36, 4, 1, 0, 0, 0, 0 };

extern char g_rpl_mc_str_0[], g_rpl_mc_str_1[], g_rpl_mc_str_2[], g_rpl_mc_str_3[], g_rpl_mc_str_4[], g_rpl_mc_str_5[], g_rpl_mc_str_6[], g_rpl_mc_str_7[], g_rpl_mc_str_8[];
extern char g_tune_empty[];

char *k_gtos_replay_mc_action_table[6][5] = {
    { (char *)g_rpl_mc_str_0, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, (char *)g_rpl_mc_str_3, (char *)g_rpl_mc_str_3 },
    { (char *)g_rpl_mc_str_4, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, g_tune_empty, (char *)g_rpl_mc_str_5 },
    { (char *)g_rpl_mc_str_6, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7, (char *)g_rpl_mc_str_7 },
    { (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, g_tune_empty, g_tune_empty },
};

char g_gtos_mc_osk_edit_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
char g_tune_empty[4] = "";

extern char g_eu_cup_bss_0[], g_eu_cup_bss_1[], g_eu_cup_bss_2[], g_eu_cup_bss_3[], g_eu_cup_bss_4[], g_eu_cup_bss_5[], g_eu_cup_bss_6[], g_eu_cup_bss_7[], g_eu_cup_bss_8[], g_eu_cup_bss_9[], g_eu_cup_bss_10[], g_eu_cup_bss_11[], g_eu_cup_bss_12[], g_eu_cup_bss_13[], g_eu_cup_bss_14[], g_eu_cup_bss_15[], g_eu_cup_bss_16[], g_eu_cup_bss_17[];
extern char g_eu_cup_empty[];
char *g_gtos_cup_event_names_eu[26] = {
    g_eu_cup_bss_0, g_eu_cup_bss_1, g_eu_cup_bss_2, g_eu_cup_bss_3,
    g_eu_cup_bss_4, g_eu_cup_bss_5, g_eu_cup_bss_6, g_eu_cup_bss_7,
    g_eu_cup_bss_8, g_eu_cup_bss_9, g_eu_cup_bss_10, g_eu_cup_bss_10,
    g_eu_cup_bss_10, g_eu_cup_bss_10, g_eu_cup_bss_10, g_eu_cup_bss_11,
    g_eu_cup_bss_12, g_eu_cup_bss_13, g_eu_cup_bss_14, g_eu_cup_bss_15,
    g_eu_cup_bss_16, g_eu_cup_bss_17, (char *)g_eu_cup_empty, (char *)g_eu_cup_empty,
    (char *)g_eu_cup_empty, (char *)g_eu_cup_empty,
};
asm(
    "\t.globl\tg_gtos_replay_list_menu_eu\ng_gtos_replay_list_menu_eu = g_gtos_replay_list_menu_state\n"
    "\t.globl\tg_gtos_replay_list_cursor_eu\ng_gtos_replay_list_cursor_eu = g_gtos_replay_list_menu_state + 1\n"
    "\t.globl\tg_gtos_replay_list_menu_cursor\ng_gtos_replay_list_menu_cursor = g_gtos_replay_list_menu_state + 1\n"
    "\t.globl\tk_gtmain_empty_text_label\nk_gtmain_empty_text_label = g_tune_empty\n"
);
#endif
