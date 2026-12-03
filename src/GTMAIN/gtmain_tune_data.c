#include "gt_screen_descriptor.h"
#include "car_setup.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "part_table.h"

/* GTMAIN tuning groups: link records, menus and help references are interleaved. */

extern char k_gt_tune_title_stabilizer[];
extern char k_gt_tune_title_brake_balance[];
extern char k_gt_tune_title_tires[];
extern char k_gt_tune_title_brake_type[];
extern char k_gt_tune_title_suspension_type[];
extern char k_gt_tune_title_computer[];
extern char k_gt_tune_title_turbine_type[];
extern char k_gt_tune_title_na_tuning[];
extern char k_gt_tune_title_gear_type[];
extern char k_gt_tune_title_flywheel[];
extern char k_gt_tune_title_clutch[];
extern char k_gt_tune_title_drive_shaft[];
extern char k_gt_tune_title_muffler[];
extern char k_gt_tune_title_intercooler[];
extern char k_gt_tune_desc_default_parts[];
extern char k_gt_tune_cur_tires[];
extern char k_gt_tune_cur_brake_type[];
extern char k_gt_tune_cur_brake_controller[];
extern char k_gt_tune_cur_suspension_type[];
extern char k_gt_tune_cur_stabilizers[];
extern char k_gt_tune_cur_computer[];
extern char k_gt_tune_cur_turbine_type[];
extern char k_gt_tune_cur_na_tuning[];
extern char k_gt_tune_cur_gear_type[];
extern char k_gt_tune_cur_flywheel[];
extern char k_gt_tune_cur_clutch[];
extern char k_gt_tune_cur_drive_shaft[];
extern char k_gt_tune_cur_muffler[];
extern char k_gt_tune_cur_intercooler[];
extern char k_gt_tune_desc_semi_racing_tires[];
extern char k_gt_tune_desc_racing_tires[];
extern char k_gt_tune_desc_carbon_brake_pads[];
extern char k_gt_tune_desc_brake_balance[];
extern char k_gt_tune_desc_susp_street_spec[];
extern char k_gt_tune_desc_susp_circuit_spec[];
extern char k_gt_tune_desc_susp_full_custom[];
extern char k_gt_tune_desc_stabilizer_roll[];
extern char k_gt_tune_desc_sports_computer[];
extern char k_gt_tune_desc_lightly_modified[];
extern char k_gt_tune_desc_turbo_racing[];
extern char k_gt_tune_desc_turbo_0_400[];
extern char k_gt_tune_desc_turbo_max_speed[];
extern char k_gt_tune_desc_na_light_racing[];
extern char k_gt_tune_desc_na_heavy_racing[];
extern char k_gt_tune_desc_gear_close_ratio[];
extern char k_gt_tune_desc_gear_super_close[];
extern char k_gt_tune_desc_gear_full_custom[];
extern char k_gt_tune_desc_flywheel_response[];
extern char k_gt_tune_desc_clutch_power[];
extern char k_gt_tune_desc_clutch_twin_blade[];
extern char k_gt_tune_desc_clutch_triple_blade[];
extern char k_gt_tune_desc_carbon_prop_shaft[];
extern char k_gt_tune_desc_muffler_sports[];
extern char k_gt_tune_desc_muffler_competition[];
extern char k_gt_tune_desc_muffler_racing[];
extern char k_gt_tune_desc_intercooler_high_cap[];
extern char k_gt_tune_lbl_tires[];
extern char k_gt_tune_lbl_brake_type[];
extern char k_gt_tune_lbl_brake_controller[];
extern char k_gt_tune_lbl_suspension_type[];
extern char k_gt_tune_lbl_computer[];
extern char k_gt_tune_lbl_turbine_type[];
extern char k_gt_tune_lbl_na_tuning[];
extern char k_gt_tune_lbl_gear_type[];
extern char k_gt_tune_lbl_flywheel[];
extern char k_gt_tune_lbl_clutch[];
extern char k_gt_tune_lbl_drive_shaft[];
extern char k_gt_tune_lbl_muffler_air_filter[];
extern char k_gt_tune_lbl_intercooler[];
extern char k_gt_tune_lbl_front_stabilizer[];
extern char k_gt_tune_lbl_rear_stabilizer[];
extern char k_gt_tune_lbl_normal[];
extern char k_gt_tune_lbl_semi_r_hh[];
extern char k_gt_tune_lbl_semi_r_sh[];
extern char k_gt_tune_lbl_semi_r_hs[];
extern char k_gt_tune_lbl_semi_r_ss[];
extern char k_gt_tune_lbl_racing_hh[];
extern char k_gt_tune_lbl_racing_sh[];
extern char k_gt_tune_lbl_racing_hs[];
extern char k_gt_tune_lbl_racing_ss[];
extern char k_gt_tune_lbl_racing[];
extern char k_gt_tune_lbl_sports[];
extern char k_gt_tune_lbl_semi_racing[];
extern char k_gt_tune_lbl_racing_support[];
extern char k_gt_tune_lbl_soft[];
extern char k_gt_tune_lbl_medium[];
extern char k_gt_tune_lbl_hard[];
extern char k_gt_tune_lbl_tuned_rom[];
extern char k_gt_tune_lbl_spec1[];
extern char k_gt_tune_lbl_spec2[];
extern char k_gt_tune_lbl_spec3[];
extern char k_gt_tune_lbl_spec4[];
extern char k_gt_tune_lbl_stage1[];
extern char k_gt_tune_lbl_stage2[];
extern char k_gt_tune_lbl_stage3[];
extern char k_gt_tune_lbl_close[];
extern char k_gt_tune_lbl_super_close[];
extern char k_gt_tune_lbl_single[];
extern char k_gt_tune_lbl_twin[];
extern char k_gt_tune_lbl_triple[];
extern char k_gt_tune_lbl_carbon[];
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];

#if defined(VERSION_US) || defined(VERSION_EU)
int tuning_screen_draw_noop(void);
#define TUNING_DRAW tuning_screen_draw_noop
#else
int tuning_draw(void);
#define TUNING_DRAW tuning_draw
#endif
struct GTScreenDescriptor tuning_screen = {
    0x200, 0, tuning_update, TUNING_DRAW, tuning_init, menu_screen_noop, 0,
};
/* Shared GTOS/mc_screen.c links into GTMAIN and references k_gtos_replay_launch_screen_desc. */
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
unsigned char g_tune_cursor_order[12] = { 0x00, 0x01, 0x20, 0x02, 0x03, 0x20, 0x06, 0x07, 0x20, 0x08, 0x09, 0x20 };
struct TuneCursorHeader g_gtmain_change_parts_group_cursor = { 0x00000404, g_tune_cursor_order, &g_gtmain_tuning_digit_and_cursor_sprites[11], 0x00000020, 0x00000000 };
struct PartSlotPair g_tune_slots_0[6] = {
    { (char *)k_gt_tune_lbl_tires, g_tune_empty },
    { (char *)k_gt_tune_lbl_brake_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_brake_controller, g_tune_empty },
    { (char *)k_gt_tune_lbl_suspension_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_front_stabilizer, g_tune_empty },
    { (char *)k_gt_tune_lbl_rear_stabilizer, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_suspension_links[6] = {
    { 3, (struct PartLabel *)&g_tune_slots_0[0] },
    { 3, (struct PartLabel *)&g_tune_slots_0[1] },
    { 3, (struct PartLabel *)&g_tune_slots_0[2] },
    { 3, (struct PartLabel *)&g_tune_slots_0[3] },
    { 3, (struct PartLabel *)&g_tune_slots_0[4] },
    { 3, (struct PartLabel *)&g_tune_slots_0[5] },
};
struct TuneGroupMenu g_tune_group_0 = { 6, g_gtmain_tune_suspension_links, (char *)k_gt_tune_group_suspension, g_tune_empty, g_tune_empty, 0xfce48406 };
char *g_tune_help_0[6] = { (char *)k_gt_tune_cur_tires, (char *)k_gt_tune_cur_brake_type, (char *)k_gt_tune_cur_brake_controller, (char *)k_gt_tune_cur_suspension_type, (char *)k_gt_tune_cur_stabilizers, (char *)k_gt_tune_cur_stabilizers };
struct PartSlotPair g_tune_slots_1[3] = {
    { (char *)k_gt_tune_lbl_computer, g_tune_empty },
    { (char *)k_gt_tune_lbl_turbine_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_na_tuning, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_engine_links[3] = {
    { 3, (struct PartLabel *)&g_tune_slots_1[0] },
    { 3, (struct PartLabel *)&g_tune_slots_1[1] },
    { 3, (struct PartLabel *)&g_tune_slots_1[2] },
};
struct TuneGroupMenu g_tune_group_1 = { 3, g_gtmain_tune_engine_links, (char *)k_gt_tune_group_engine, g_tune_empty, g_tune_empty, 0x006cfc03 };
char *g_tune_help_1[3] = { (char *)k_gt_tune_cur_computer, (char *)k_gt_tune_cur_turbine_type, (char *)k_gt_tune_cur_na_tuning };
struct PartSlotPair g_tune_slots_2[4] = {
    { (char *)k_gt_tune_lbl_gear_type, g_tune_empty },
    { (char *)k_gt_tune_lbl_flywheel, g_tune_empty },
    { (char *)k_gt_tune_lbl_clutch, g_tune_empty },
    { (char *)k_gt_tune_lbl_drive_shaft, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_drivetrain_links[4] = {
    { 3, (struct PartLabel *)&g_tune_slots_2[0] },
    { 3, (struct PartLabel *)&g_tune_slots_2[1] },
    { 3, (struct PartLabel *)&g_tune_slots_2[2] },
    { 3, (struct PartLabel *)&g_tune_slots_2[3] },
};
struct TuneGroupMenu g_tune_group_2 = { 4, g_gtmain_tune_drivetrain_links, (char *)k_gt_tune_group_drivetrain, g_tune_empty, g_tune_empty, 0x00f4fc04 };
char *g_tune_help_2[4] = { (char *)k_gt_tune_cur_gear_type, (char *)k_gt_tune_cur_flywheel, (char *)k_gt_tune_cur_clutch, (char *)k_gt_tune_cur_drive_shaft };
struct PartSlotPair g_tune_slots_3[2] = {
    { (char *)k_gt_tune_lbl_muffler_air_filter, g_tune_empty },
    { (char *)k_gt_tune_lbl_intercooler, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_aspiration_links[2] = {
    { 3, (struct PartLabel *)&g_tune_slots_3[0] },
    { 3, (struct PartLabel *)&g_tune_slots_3[1] },
};
struct TuneGroupMenu g_tune_group_3 = { 2, g_gtmain_tune_aspiration_links, (char *)k_gt_tune_group_aspiration, g_tune_empty, g_tune_empty, 0x6ccc0002 };
char *g_tune_help_3[2] = { (char *)k_gt_tune_cur_muffler, (char *)k_gt_tune_cur_intercooler };
char **k_gtmain_tune_group_help_tables[4] = { g_tune_help_0, g_tune_help_1, g_tune_help_2, g_tune_help_3 };
signed char k_gtmain_tire_compound_slot_order[12] = { 0, 4, 2, 3, 1, 8, 6, 7, 5, 0, 0, 0 };
struct PartLabel g_gtmain_tune_tire_options[9] = {
    { 0x40a, (char *)k_gt_tune_lbl_normal },
    { 0xa, (char *)k_gt_tune_lbl_semi_r_ss },
    { 0x10a, (char *)k_gt_tune_lbl_semi_r_hs },
    { 0x20a, (char *)k_gt_tune_lbl_semi_r_sh },
    { 0x30a, (char *)k_gt_tune_lbl_semi_r_hh },
    { 0xa, (char *)k_gt_tune_lbl_racing_ss },
    { 0x10a, (char *)k_gt_tune_lbl_racing_hs },
    { 0x20a, (char *)k_gt_tune_lbl_racing_sh },
    { 0x30a, (char *)k_gt_tune_lbl_racing_hh },
};
char *g_tune_desc_0[9] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_semi_racing_tires, (char *)k_gt_tune_desc_semi_racing_tires, (char *)k_gt_tune_desc_semi_racing_tires, (char *)k_gt_tune_desc_semi_racing_tires, (char *)k_gt_tune_desc_racing_tires, (char *)k_gt_tune_desc_racing_tires, (char *)k_gt_tune_desc_racing_tires, (char *)k_gt_tune_desc_racing_tires };
struct PartLabel g_tune_opts_1[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_desc_1[2] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_carbon_brake_pads };
struct PartLabel g_tune_opts_2[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_brake_controller },
};
char *g_tune_desc_2[2] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_brake_balance };
struct PartLabel g_tune_opts_3[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing_support },
};
char *g_tune_desc_3[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_susp_street_spec, (char *)k_gt_tune_desc_susp_circuit_spec, (char *)k_gt_tune_desc_susp_full_custom };
struct PartLabel g_tune_opts_4[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_soft },
    { 0x1, (char *)k_gt_tune_lbl_medium },
    { 0x1, (char *)k_gt_tune_lbl_hard },
};
char *g_tune_desc_4[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_stabilizer_roll, (char *)k_gt_tune_desc_stabilizer_roll, (char *)k_gt_tune_desc_stabilizer_roll };
struct PartLabel g_tune_opts_5[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_soft },
    { 0x1, (char *)k_gt_tune_lbl_medium },
    { 0x1, (char *)k_gt_tune_lbl_hard },
};
char *g_tune_desc_5[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_stabilizer_roll, (char *)k_gt_tune_desc_stabilizer_roll, (char *)k_gt_tune_desc_stabilizer_roll };
struct PartLabel g_tune_opts_6[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_tuned_rom },
};
char *g_tune_desc_6[2] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_sports_computer };
struct PartLabel g_tune_opts_7[5] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_spec1 },
    { 0x1, (char *)k_gt_tune_lbl_spec2 },
    { 0x1, (char *)k_gt_tune_lbl_spec3 },
    { 0x1, (char *)k_gt_tune_lbl_spec4 },
};
char *g_tune_desc_7[5] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_lightly_modified, (char *)k_gt_tune_desc_turbo_racing, (char *)k_gt_tune_desc_turbo_0_400, (char *)k_gt_tune_desc_turbo_max_speed };
struct PartLabel g_tune_opts_8[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_stage1 },
    { 0x1, (char *)k_gt_tune_lbl_stage2 },
    { 0x1, (char *)k_gt_tune_lbl_stage3 },
};
char *g_tune_desc_8[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_lightly_modified, (char *)k_gt_tune_desc_na_light_racing, (char *)k_gt_tune_desc_na_heavy_racing };
struct PartLabel g_tune_opts_9[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_close },
    { 0x1, (char *)k_gt_tune_lbl_super_close },
    { 0x1, (char *)k_gt_tune_lbl_racing_support },
};
char *g_tune_desc_9[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_gear_close_ratio, (char *)k_gt_tune_desc_gear_super_close, (char *)k_gt_tune_desc_gear_full_custom };
struct PartLabel g_tune_opts_10[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_desc_10[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_flywheel_response, (char *)k_gt_tune_desc_flywheel_response, (char *)k_gt_tune_desc_flywheel_response };
struct PartLabel g_tune_opts_11[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_single },
    { 0x1, (char *)k_gt_tune_lbl_twin },
    { 0x1, (char *)k_gt_tune_lbl_triple },
};
char *g_tune_desc_11[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_clutch_power, (char *)k_gt_tune_desc_clutch_twin_blade, (char *)k_gt_tune_desc_clutch_triple_blade };
struct PartLabel g_tune_opts_12[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_carbon },
};
char *g_tune_desc_12[2] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_carbon_prop_shaft };
struct PartLabel g_tune_opts_13[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_desc_13[4] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_muffler_sports, (char *)k_gt_tune_desc_muffler_competition, (char *)k_gt_tune_desc_muffler_racing };
struct PartLabel g_tune_opts_14[3] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_desc_14[3] = { (char *)k_gt_tune_desc_default_parts, (char *)k_gt_tune_desc_intercooler_high_cap, (char *)k_gt_tune_desc_intercooler_high_cap };
unsigned char k_gtmain_tune_suspension_opt_counts[8] = { 0x09, 0x02, 0x02, 0x04, 0x04, 0x04, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_opt_counts[4] = { 0x02, 0x05, 0x04, 0x00 };
unsigned char k_gtmain_tune_drivetrain_opt_counts[4] = { 0x04, 0x04, 0x04, 0x02 };
unsigned char k_gtmain_tune_aspiration_opt_counts[4] = { 0x04, 0x03, 0x00, 0x00 };
struct PartLabel *k_gtmain_tune_suspension_opt_tables[6] = { g_gtmain_tune_tire_options, g_tune_opts_1, g_tune_opts_2, g_tune_opts_3, g_tune_opts_4, g_tune_opts_5 };
struct PartLabel *k_gtmain_tune_engine_opt_tables[3] = { g_tune_opts_6, g_tune_opts_7, g_tune_opts_8 };
struct PartLabel *k_gtmain_tune_drivetrain_opt_tables[4] = { g_tune_opts_9, g_tune_opts_10, g_tune_opts_11, g_tune_opts_12 };
struct PartLabel *k_gtmain_tune_aspiration_opt_tables[2] = { g_tune_opts_13, g_tune_opts_14 };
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
unsigned char k_gtmain_tune_suspension_cat_ids[8] = { 0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_cat_ids[4] = { 0x14, 0x23, 0x1b, 0x00 };
unsigned char k_gtmain_tune_drivetrain_cat_ids[4] = { 0x17, 0x16, 0x12, 0x1d };
unsigned char k_gtmain_tune_aspiration_cat_ids[4] = { 0x1a, 0x18, 0x00, 0x00 };
