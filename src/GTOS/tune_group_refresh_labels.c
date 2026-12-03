#include "texture_sprite.h"
#include "car_setup.h"
#include "part_table.h"
#include "gtos_internal.h"

#if defined(VERSION_US)
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define DEFAULT_PARTS g_gtmain_us_default_parts_buf
#define PART_DATA g_gtos_us_shared_scratch_buf
#elif defined(VERSION_EU)
#define CURRENT_CAR g_gtmain_eu_current_car_ptr
#define DEFAULT_PARTS g_gtmain_eu_default_parts_buf
#define PART_DATA g_gtos_eu_shared_scratch_buf
#else
#define CURRENT_CAR g_gtos_current_car_setting_ptr
#define DEFAULT_PARTS g_gtos_default_part_mask_0
#define PART_DATA g_gtos_jp_shared_scratch_buf
#endif





extern char g_tune_empty[];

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

struct PartGroupMenu {
    int count;
    struct PartLabelLink *links;
    char *title;
    char *primary_subtitle;
    char *secondary_subtitle;
    unsigned int flags;
};

struct PartCatMeta {
    unsigned char b[4];
    struct PartLabel *first_opts;
    unsigned char c[4];
    int pad;
};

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
extern char k_gt_tune_group_suspension[];
extern char k_gt_tune_group_engine[];
extern char k_gt_tune_group_drivetrain[];
extern char k_gt_tune_group_aspiration[];


extern IconInfo k_gtos_frontend_icon_table[];

#ifndef GTMAIN_TUNING_TABLES
static unsigned char s_tune_glyph_map[16] = {
    0x00, 0x01, 0x20, 0x02, 0x03, 0x20, 0x06, 0x07,
    0x20, 0x08, 0x09, 0x20, 0x04, 0x04, 0x00, 0x00,
};

static struct {
    unsigned char *map;
    IconInfo *icons;
    int count;
    int pad;
} s_tune_glyph_tbl = { s_tune_glyph_map, &k_gtos_frontend_icon_table[28], 0x20, 0 };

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
struct PartGroupMenu g_tune_group_menu_0 = { 6, g_gtmain_tune_suspension_links, k_gt_tune_group_suspension, g_tune_empty, g_tune_empty, 0xfce48406u };
char *g_tune_slot_desc_0[6] = { k_gt_tune_cur_tires, k_gt_tune_cur_brake_type, k_gt_tune_cur_brake_controller, k_gt_tune_cur_suspension_type, k_gt_tune_cur_stabilizers, k_gt_tune_cur_stabilizers };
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
struct PartGroupMenu g_tune_group_menu_1 = { 3, g_gtmain_tune_engine_links, k_gt_tune_group_engine, g_tune_empty, g_tune_empty, 0x006cfc03u };
char *g_tune_slot_desc_1[3] = { k_gt_tune_cur_computer, k_gt_tune_cur_turbine_type, k_gt_tune_cur_na_tuning };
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
struct PartGroupMenu g_tune_group_menu_2 = { 4, g_gtmain_tune_drivetrain_links, k_gt_tune_group_drivetrain, g_tune_empty, g_tune_empty, 0x00f4fc04u };
char *g_tune_slot_desc_2[4] = { k_gt_tune_cur_gear_type, k_gt_tune_cur_flywheel, k_gt_tune_cur_clutch, k_gt_tune_cur_drive_shaft };
struct PartSlotPair g_tune_slots_3[2] = {
    { (char *)k_gt_tune_lbl_muffler_air_filter, g_tune_empty },
    { (char *)k_gt_tune_lbl_intercooler, g_tune_empty },
};
struct PartLabelLink g_gtmain_tune_aspiration_links[2] = {
    { 3, (struct PartLabel *)&g_tune_slots_3[0] },
    { 3, (struct PartLabel *)&g_tune_slots_3[1] },
};
struct PartGroupMenu g_tune_group_menu_3 = { 2, g_gtmain_tune_aspiration_links, k_gt_tune_group_aspiration, g_tune_empty, g_tune_empty, 0x6ccc0002u };
char *g_tune_slot_desc_3[2] = { k_gt_tune_cur_muffler, k_gt_tune_cur_intercooler };
char **g_tune_group_descs[4] = { g_tune_slot_desc_0, g_tune_slot_desc_1, g_tune_slot_desc_2, g_tune_slot_desc_3 };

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
char *g_tune_opt_desc_0[9] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_semi_racing_tires, k_gt_tune_desc_semi_racing_tires, k_gt_tune_desc_semi_racing_tires, k_gt_tune_desc_semi_racing_tires, k_gt_tune_desc_racing_tires, k_gt_tune_desc_racing_tires, k_gt_tune_desc_racing_tires, k_gt_tune_desc_racing_tires };
struct PartLabel g_tune_opts_1[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_opt_desc_1[2] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_carbon_brake_pads };
struct PartLabel g_tune_opts_2[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_brake_controller },
};
char *g_tune_opt_desc_2[2] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_brake_balance };
struct PartLabel g_tune_opts_3[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing_support },
};
char *g_tune_opt_desc_3[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_susp_street_spec, k_gt_tune_desc_susp_circuit_spec, k_gt_tune_desc_susp_full_custom };
struct PartLabel g_tune_opts_4[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_soft },
    { 0x1, (char *)k_gt_tune_lbl_medium },
    { 0x1, (char *)k_gt_tune_lbl_hard },
};
char *g_tune_opt_desc_4[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_stabilizer_roll, k_gt_tune_desc_stabilizer_roll, k_gt_tune_desc_stabilizer_roll };
struct PartLabel g_tune_opts_5[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_soft },
    { 0x1, (char *)k_gt_tune_lbl_medium },
    { 0x1, (char *)k_gt_tune_lbl_hard },
};
char *g_tune_opt_desc_5[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_stabilizer_roll, k_gt_tune_desc_stabilizer_roll, k_gt_tune_desc_stabilizer_roll };
struct PartLabel g_tune_opts_6[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_tuned_rom },
};
char *g_tune_opt_desc_6[2] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_sports_computer };
struct PartLabel g_tune_opts_7[5] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_spec1 },
    { 0x1, (char *)k_gt_tune_lbl_spec2 },
    { 0x1, (char *)k_gt_tune_lbl_spec3 },
    { 0x1, (char *)k_gt_tune_lbl_spec4 },
};
char *g_tune_opt_desc_7[5] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_lightly_modified, k_gt_tune_desc_turbo_racing, k_gt_tune_desc_turbo_0_400, k_gt_tune_desc_turbo_max_speed };
struct PartLabel g_tune_opts_8[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_stage1 },
    { 0x1, (char *)k_gt_tune_lbl_stage2 },
    { 0x1, (char *)k_gt_tune_lbl_stage3 },
};
char *g_tune_opt_desc_8[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_lightly_modified, k_gt_tune_desc_na_light_racing, k_gt_tune_desc_na_heavy_racing };
struct PartLabel g_tune_opts_9[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_close },
    { 0x1, (char *)k_gt_tune_lbl_super_close },
    { 0x1, (char *)k_gt_tune_lbl_racing_support },
};
char *g_tune_opt_desc_9[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_gear_close_ratio, k_gt_tune_desc_gear_super_close, k_gt_tune_desc_gear_full_custom };
struct PartLabel g_tune_opts_10[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_opt_desc_10[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_flywheel_response, k_gt_tune_desc_flywheel_response, k_gt_tune_desc_flywheel_response };
struct PartLabel g_tune_opts_11[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_single },
    { 0x1, (char *)k_gt_tune_lbl_twin },
    { 0x1, (char *)k_gt_tune_lbl_triple },
};
char *g_tune_opt_desc_11[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_clutch_power, k_gt_tune_desc_clutch_twin_blade, k_gt_tune_desc_clutch_triple_blade };
struct PartLabel g_tune_opts_12[2] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_carbon },
};
char *g_tune_opt_desc_12[2] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_carbon_prop_shaft };
struct PartLabel g_tune_opts_13[4] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_semi_racing },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_opt_desc_13[4] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_muffler_sports, k_gt_tune_desc_muffler_competition, k_gt_tune_desc_muffler_racing };
struct PartLabel g_tune_opts_14[3] = {
    { 0x1, (char *)k_gt_tune_lbl_normal },
    { 0x1, (char *)k_gt_tune_lbl_sports },
    { 0x1, (char *)k_gt_tune_lbl_racing },
};
char *g_tune_opt_desc_14[3] = { k_gt_tune_desc_default_parts, k_gt_tune_desc_intercooler_high_cap, k_gt_tune_desc_intercooler_high_cap };

unsigned char g_tune_opt_counts_0[8] = { 9, 2, 2, 4, 4, 4, 0, 0 };
unsigned char g_tune_opt_counts_1[4] = { 2, 5, 4, 0 };
unsigned char g_tune_opt_counts_2[4] = { 4, 4, 4, 2 };
unsigned char g_tune_opt_counts_3[4] = { 4, 3, 0, 0 };

struct PartLabel *k_gtmain_tune_suspension_opt_tables[6] = { g_gtmain_tune_tire_options, g_tune_opts_1, g_tune_opts_2, g_tune_opts_3, g_tune_opts_4, g_tune_opts_5 };
struct PartLabel *k_gtmain_tune_engine_opt_tables[3] = { g_tune_opts_6, g_tune_opts_7, g_tune_opts_8 };
struct PartLabel *k_gtmain_tune_drivetrain_opt_tables[4] = { g_tune_opts_9, g_tune_opts_10, g_tune_opts_11, g_tune_opts_12 };
struct PartLabel *k_gtmain_tune_aspiration_opt_tables[2] = { g_tune_opts_13, g_tune_opts_14 };

char **g_tune_desc_tbl[15] = {
    g_tune_opt_desc_0, g_tune_opt_desc_1, g_tune_opt_desc_2, g_tune_opt_desc_3, g_tune_opt_desc_4, g_tune_opt_desc_5,
    g_tune_opt_desc_6, g_tune_opt_desc_7, g_tune_opt_desc_8,
    g_tune_opt_desc_9, g_tune_opt_desc_10, g_tune_opt_desc_11, g_tune_opt_desc_12,
    g_tune_opt_desc_13, g_tune_opt_desc_14,
};
struct PartCatMeta g_tune_cat_meta = { { 9, 0, 9, 6 }, g_gtmain_tune_tire_options, { 2, 12, 4, 1 }, 0 };
char *g_tune_cat_desc[15] = { k_gt_tune_title_tires, k_gt_tune_title_brake_type, k_gt_tune_title_brake_balance, k_gt_tune_title_suspension_type, k_gt_tune_title_stabilizer, k_gt_tune_title_stabilizer, k_gt_tune_title_computer, k_gt_tune_title_turbine_type, k_gt_tune_title_na_tuning, k_gt_tune_title_gear_type, k_gt_tune_title_flywheel, k_gt_tune_title_clutch, k_gt_tune_title_drive_shaft, k_gt_tune_title_muffler, k_gt_tune_title_intercooler };
unsigned char g_tune_cat_order[20] = { 0, 1, 1, 2, 3, 3, 0, 0, 4, 5, 5, 0, 7, 6, 8, 9, 10, 11, 0, 0 };

unsigned char k_gtmain_tune_suspension_cat_ids[8] = { 0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x00, 0x00 };
unsigned char k_gtmain_tune_engine_cat_ids[4] = { 0x14, 0x23, 0x1b, 0x00 };
unsigned char k_gtmain_tune_drivetrain_cat_ids[4] = { 0x17, 0x16, 0x12, 0x1d };
unsigned char k_gtmain_tune_aspiration_cat_ids[4] = { 0x1a, 0x18, 0x00, 0x00 };
short k_gtos_part_check_categories[16] = {
    0x22, 0x10, 0x11, 0x21, 0x1f, 0x20, 0x14, 0x23,
    0x1b, 0x17, 0x16, 0x12, 0x1d, 0x1a, 0x18, -1,
};

#else
extern struct PartLabelLink g_gtmain_tune_suspension_links[], g_gtmain_tune_engine_links[], g_gtmain_tune_drivetrain_links[], g_gtmain_tune_aspiration_links[];
extern struct PartLabel *k_gtmain_tune_suspension_opt_tables[], *k_gtmain_tune_engine_opt_tables[], *k_gtmain_tune_drivetrain_opt_tables[], *k_gtmain_tune_aspiration_opt_tables[];
extern unsigned char k_gtmain_tune_suspension_cat_ids[], k_gtmain_tune_engine_cat_ids[], k_gtmain_tune_drivetrain_cat_ids[], k_gtmain_tune_aspiration_cat_ids[];
#endif

static struct PartLabelLink *k_gtos_tune_group_links[4] = {
    g_gtmain_tune_suspension_links, g_gtmain_tune_engine_links, g_gtmain_tune_drivetrain_links, g_gtmain_tune_aspiration_links,
};
static struct PartLabel **k_gtos_tune_group_labels[4] = {
    k_gtmain_tune_suspension_opt_tables, k_gtmain_tune_engine_opt_tables, k_gtmain_tune_drivetrain_opt_tables, k_gtmain_tune_aspiration_opt_tables,
};
static unsigned char *k_gtos_tune_group_types[4] = {
    k_gtmain_tune_suspension_cat_ids, k_gtmain_tune_engine_cat_ids, k_gtmain_tune_drivetrain_cat_ids, k_gtmain_tune_aspiration_cat_ids,
};
static unsigned char k_gtos_tune_group_counts[4] = { 0x06, 0x03, 0x04, 0x02 };
extern int k_gtmain_car_part_field_offsets;
extern int CURRENT_CAR;
extern unsigned char DEFAULT_PARTS[];
#if defined(VERSION_US)
asm("\t.extern\tg_gtos_us_shared_scratch_buf, 4\n");
#elif defined(VERSION_EU)
asm("\t.extern\tg_gtos_eu_shared_scratch_buf, 4\n");
#else
asm("\t.extern\tg_gtos_jp_shared_scratch_buf, 4\n");
#endif
extern char PART_DATA[];

void tune_group_refresh_labels(int group)
{
    /* preserves original 8-byte stack frame padding */
    char scratch[8];
    int offsets = (int)&k_gtmain_car_part_field_offsets;
    char *data = PART_DATA;
    int count = k_gtos_tune_group_counts[group];
    struct PartLabelLink *firstLink = k_gtos_tune_group_links[group];
    struct PartLabel **firstLabels = k_gtos_tune_group_labels[group];
    unsigned char *firstTypes = k_gtos_tune_group_types[group];
    int i = 0;

    if (count != 0) {
        char *empty = "----";
        unsigned char *defaults = DEFAULT_PARTS + group;
        unsigned char *types = firstTypes;
        struct PartLabel **labels = firstLabels;
        struct PartLabelLink *link = firstLink;

        do {
            int type = *types;
            int offset = *(unsigned char *)(type + offsets);
            unsigned char *car = (unsigned char *)CURRENT_CAR;
            struct PartLabel *slot = link->slot;
            int part = *(unsigned short *)(car + offset);
            struct PartLabel *options = *labels;

            if (part == 0) {
                slot->label = empty;
                if ((*defaults >> i) & 1)
                    slot->label = options[0].label;
            } else {
                int index = part_get_type(type, part, data);
                index++;
                slot->label = options[index].label;
            }
            types++;
            labels++;
            i++;
            link++;
        } while (i < count);
    }
}
