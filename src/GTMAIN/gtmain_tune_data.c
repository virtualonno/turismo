#include "gt_config.h"
#include "gt_screen_descriptor.h"
#include "car_setup.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "part_table.h"
#include "gtmain_tune_data.h"

/* Tuning groups: link records, menus, and help references are interleaved. */

extern unsigned char k_gt_tune_title_stabilizer[16];
extern char k_gt_tune_title_brake_balance[];
extern unsigned char k_gt_tune_title_tires[12];
extern unsigned char k_gt_tune_title_brake_type[16];
extern unsigned char k_gt_tune_title_suspension_type[16];
extern unsigned char k_gt_tune_title_computer[16];
extern unsigned char k_gt_tune_title_turbine_type[16];
extern unsigned char k_gt_tune_title_na_tuning[16];
extern unsigned char k_gt_tune_title_gear_type[12];
extern unsigned char k_gt_tune_title_flywheel[12];
extern unsigned char k_gt_tune_title_clutch[12];
extern unsigned char k_gt_tune_title_drive_shaft[16];
extern unsigned char k_gt_tune_title_muffler[20];
extern unsigned char k_gt_tune_title_intercooler[16];
extern char k_gt_tune_desc_default_parts[];
extern unsigned char k_gt_tune_cur_tires[8];
extern unsigned char k_gt_tune_cur_brake_type[8];
extern unsigned char k_gt_tune_cur_brake_controller[8];
extern unsigned char k_gt_tune_cur_suspension_type[12];
extern unsigned char k_gt_tune_cur_stabilizers[12];
extern unsigned char k_gt_tune_cur_computer[12];
extern unsigned char k_gt_tune_cur_turbine_type[12];
extern unsigned char k_gt_tune_cur_na_tuning[12];
extern unsigned char k_gt_tune_cur_gear_type[12];
extern unsigned char k_gt_tune_cur_flywheel[12];
extern unsigned char k_gt_tune_cur_clutch[8];
extern unsigned char k_gt_tune_cur_drive_shaft[12];
extern unsigned char k_gt_tune_cur_muffler[16];
extern char k_gt_tune_cur_intercooler[];
extern unsigned char k_gt_tune_desc_semi_racing_tires[12];
extern char k_gt_tune_desc_racing_tires[];
extern unsigned char k_gt_tune_desc_carbon_brake_pads[16];
extern unsigned char k_gt_tune_desc_brake_balance[16];
extern unsigned char k_gt_tune_desc_susp_street_spec[12];
extern unsigned char k_gt_tune_desc_susp_circuit_spec[12];
extern unsigned char k_gt_tune_desc_susp_full_custom[16];
extern unsigned char k_gt_tune_desc_stabilizer_roll[16];
extern unsigned char k_gt_tune_desc_sports_computer[12];
extern unsigned char k_gt_tune_desc_lightly_modified[8];
extern unsigned char k_gt_tune_desc_turbo_racing[16];
extern unsigned char k_gt_tune_desc_turbo_0_400[16];
extern char k_gt_tune_desc_turbo_max_speed[];
extern unsigned char k_gt_tune_desc_na_light_racing[12];
extern unsigned char k_gt_tune_desc_na_heavy_racing[12];
extern unsigned char k_gt_tune_desc_gear_close_ratio[8];
extern unsigned char k_gt_tune_desc_gear_super_close[12];
extern unsigned char k_gt_tune_desc_gear_full_custom[16];
extern unsigned char k_gt_tune_desc_flywheel_response[12];
extern unsigned char k_gt_tune_desc_clutch_power[8];
extern unsigned char k_gt_tune_desc_clutch_twin_blade[16];
extern unsigned char k_gt_tune_desc_clutch_triple_blade[16];
extern unsigned char k_gt_tune_desc_carbon_prop_shaft[16];
extern unsigned char k_gt_tune_desc_muffler_sports[12];
extern unsigned char k_gt_tune_desc_muffler_competition[8];
extern unsigned char k_gt_tune_desc_muffler_racing[16];
extern unsigned char k_gt_tune_desc_intercooler_high_cap[12];
extern char k_gt_tune_lbl_tires[];
extern char k_gt_tune_lbl_brake_type[12];
extern char k_gt_tune_lbl_brake_controller[20];
extern char k_gt_tune_lbl_suspension_type[16];
extern char k_gt_tune_lbl_computer[12];
extern char k_gt_tune_lbl_turbine_type[12];
extern char k_gt_tune_lbl_na_tuning[];
extern char k_gt_tune_lbl_gear_type[12];
extern char k_gt_tune_lbl_flywheel[12];
extern char k_gt_tune_lbl_clutch[8];
extern char k_gt_tune_lbl_drive_shaft[16];
extern char k_gt_tune_lbl_muffler_air_filter[20];
extern char k_gt_tune_lbl_intercooler[];
extern char k_gt_tune_lbl_front_stabilizer[20];
extern char k_gt_tune_lbl_rear_stabilizer[16];
extern char k_gt_tune_lbl_normal[];
extern char k_gt_tune_lbl_semi_r_hh[16];
extern char k_gt_tune_lbl_semi_r_sh[16];
extern char k_gt_tune_lbl_semi_r_hs[16];
extern char k_gt_tune_lbl_semi_r_ss[16];
extern char k_gt_tune_lbl_racing_hh[16];
extern char k_gt_tune_lbl_racing_sh[16];
extern char k_gt_tune_lbl_racing_hs[16];
extern char k_gt_tune_lbl_racing_ss[16];
extern char k_gt_tune_lbl_racing[8];
extern char k_gt_tune_lbl_sports[8];
extern char k_gt_tune_lbl_semi_racing[12];
extern char k_gt_tune_lbl_racing_support[16];
extern char k_gt_tune_lbl_soft[8];
extern char k_gt_tune_lbl_medium[8];
extern char k_gt_tune_lbl_hard[8];
extern char k_gt_tune_lbl_tuned_rom[12];
extern char k_gt_tune_lbl_spec1[8];
extern char k_gt_tune_lbl_spec2[8];
extern char k_gt_tune_lbl_spec3[8];
extern char k_gt_tune_lbl_spec4[8];
extern char k_gt_tune_lbl_stage1[8];
extern char k_gt_tune_lbl_stage2[8];
extern char k_gt_tune_lbl_stage3[8];
extern char k_gt_tune_lbl_close[8];
extern char k_gt_tune_lbl_super_close[12];
extern char k_gt_tune_lbl_single[8];
extern char k_gt_tune_lbl_twin[8];
extern char k_gt_tune_lbl_triple[8];
extern char k_gt_tune_lbl_carbon[8];
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];

#if GT_LOCALE_WEST
int tuning_screen_draw_noop(void);
#define TUNING_DRAW tuning_screen_draw_noop
#else
int tuning_draw(void);
#define TUNING_DRAW tuning_draw
#endif
struct GTScreenDescriptor tuning_screen = {
    0x200, 0, tuning_update, TUNING_DRAW, tuning_init, menu_screen_noop, 0,
};
/* Tuning main screen descriptor, also exported as the replay-launch screen alias. */
asm("\t.globl g_gtmain_tuning_main_screen_desc\ng_gtmain_tuning_main_screen_desc = tuning_screen\n"
    "\t.globl k_gtos_replay_launch_screen_desc\nk_gtos_replay_launch_screen_desc = tuning_screen\n");

TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[12] = {
    { 0x01, 0x17, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0000 },
    { 0x01, 0x17, { 0x50, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c00a0 },
    { 0x01, 0x17, { 0x00, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c5000 },
    { 0x01, 0x17, { 0x50, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c5050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0x50, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c50a0 },
    { 0x01, 0x17, { 0x00, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca000 },
    { 0x01, 0x17, { 0x50, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca050 },
    { 0x01, 0x17, { 0xa0, 0x00, 0xa0, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1ca0a0 },
    { 0x01, 0x18, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0000 },
    { 0x01, 0x18, { 0x50, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c0050 },
    { 0x01, 0x18, { 0xa0, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0x00500050, 0x7c1c00a0 },
};
static unsigned char g_tune_cursor_order[12] = { 0x00, 0x01, 0x20, 0x02, 0x03, 0x20, 0x06, 0x07, 0x20, 0x08, 0x09, 0x20 };
struct TuneCursorHeader g_gtmain_change_parts_group_cursor = { 0x00000404, g_tune_cursor_order, &g_gtmain_tuning_digit_and_cursor_sprites[11], 0x00000020, 0x00000000 };
#include "tune_suspension_slots.inc"
struct TuneGroupMenu g_tune_group_0 = { 6, g_gtmain_tune_suspension_links, (char *)k_gt_tune_group_suspension, g_tune_empty, g_tune_empty, 0xfce48406 };
static char *g_tune_help_0[6] = { (char *)k_gt_tune_cur_tires, (char *)k_gt_tune_cur_brake_type, (char *)k_gt_tune_cur_brake_controller, (char *)k_gt_tune_cur_suspension_type, (char *)k_gt_tune_cur_stabilizers, (char *)k_gt_tune_cur_stabilizers };
#include "tune_engine_slots.inc"
struct TuneGroupMenu g_tune_group_1 = { 3, g_gtmain_tune_engine_links, (char *)k_gt_tune_group_engine, g_tune_empty, g_tune_empty, 0x006cfc03 };
static char *g_tune_help_1[3] = { (char *)k_gt_tune_cur_computer, (char *)k_gt_tune_cur_turbine_type, (char *)k_gt_tune_cur_na_tuning };
#include "tune_drivetrain_slots.inc"
struct TuneGroupMenu g_tune_group_2 = { 4, g_gtmain_tune_drivetrain_links, (char *)k_gt_tune_group_drivetrain, g_tune_empty, g_tune_empty, 0x00f4fc04 };
static char *g_tune_help_2[4] = { (char *)k_gt_tune_cur_gear_type, (char *)k_gt_tune_cur_flywheel, (char *)k_gt_tune_cur_clutch, (char *)k_gt_tune_cur_drive_shaft };
#include "tune_aspiration_slots.inc"
struct TuneGroupMenu g_tune_group_3 = { 2, g_gtmain_tune_aspiration_links, (char *)k_gt_tune_group_aspiration, g_tune_empty, g_tune_empty, 0x6ccc0002 };
static char *g_tune_help_3[2] = { (char *)k_gt_tune_cur_muffler, (char *)k_gt_tune_cur_intercooler };
char **k_gtmain_tune_group_help_tables[4] = { g_tune_help_0, g_tune_help_1, g_tune_help_2, g_tune_help_3 };
#define TUNE_DESCRIPTION(index) g_tune_desc_##index
#include "tune_options.inc"
#undef TUNE_DESCRIPTION
unsigned char k_gtmain_tune_suspension_opt_counts[8] = { 0x09, 0x02, 0x02, 0x04, 0x04, 0x04, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_opt_counts[4] = { 0x02, 0x05, 0x04, 0x00 };
unsigned char k_gtmain_tune_drivetrain_opt_counts[4] = { 0x04, 0x04, 0x04, 0x02 };
unsigned char k_gtmain_tune_aspiration_opt_counts[4] = { 0x04, 0x03, 0x00, 0x00 };
#include "tune_option_tables.inc"
int *k_gtmain_tune_suspension_desc_tables[6] = { (int *)g_tune_desc_0, (int *)g_tune_desc_1, (int *)g_tune_desc_2, (int *)g_tune_desc_3, (int *)g_tune_desc_4, (int *)g_tune_desc_5 };
int *k_gtmain_tune_engine_desc_tables[3] = { (int *)g_tune_desc_6, (int *)g_tune_desc_7, (int *)g_tune_desc_8 };
int *k_gtmain_tune_drivetrain_desc_tables[4] = { (int *)g_tune_desc_9, (int *)g_tune_desc_10, (int *)g_tune_desc_11, (int *)g_tune_desc_12 };
int *k_gtmain_tune_aspiration_desc_tables[2] = { (int *)g_tune_desc_13, (int *)g_tune_desc_14 };
struct TunePartListMenu g_gtmain_tune_part_list_menu = { 0x09, 0x00, 0x09, 0x06, g_gtmain_tune_tire_options, 0x01040c02, 0x00000000 };
char *k_gtmain_tune_suspension_part_titles[6] = { (char *)k_gt_tune_title_tires, (char *)k_gt_tune_title_brake_type, (char *)k_gt_tune_title_brake_balance, (char *)k_gt_tune_title_suspension_type, (char *)k_gt_tune_title_stabilizer, (char *)k_gt_tune_title_stabilizer };
char *k_gtmain_tune_engine_part_titles[3] = { (char *)k_gt_tune_title_computer, (char *)k_gt_tune_title_turbine_type, (char *)k_gt_tune_title_na_tuning };
char *k_gtmain_tune_drivetrain_part_titles[4] = { (char *)k_gt_tune_title_gear_type, (char *)k_gt_tune_title_flywheel, (char *)k_gt_tune_title_clutch, (char *)k_gt_tune_title_drive_shaft };
char *k_gtmain_tune_aspiration_part_titles[2] = { (char *)k_gt_tune_title_muffler, (char *)k_gt_tune_title_intercooler };
unsigned char k_gtmain_tune_suspension_icon_ids[8] = { 0x00, 0x01, 0x01, 0x02, 0x03, 0x03, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_icon_ids[4] = { 0x04, 0x05, 0x05, 0x00 };
unsigned char k_gtmain_tune_drivetrain_icon_ids[4] = { 0x07, 0x06, 0x08, 0x09 };
unsigned char k_gtmain_tune_aspiration_icon_ids[4] = { 0x0a, 0x0b, 0x00, 0x00 };
#include "tune_categories.inc"
