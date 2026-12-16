#include "gt_config.h"
#include "texture_sprite.h"
#include "car_setup.h"
#include "part_table.h"
#include "gtos_internal.h"
#include "tune_group_refresh_labels.h"

#if GT_LOCALE_US
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define DEFAULT_PARTS g_gtmain_us_default_parts_buf
#define PART_DATA g_gtos_us_shared_scratch_buf
asm("\t.extern\tg_gtos_us_shared_scratch_buf, 4\n");
#elif GT_LOCALE_EU
#define CURRENT_CAR g_gtmain_eu_current_car_ptr
#define DEFAULT_PARTS g_gtmain_eu_default_parts_buf
#define PART_DATA g_gtos_eu_shared_scratch_buf
asm("\t.extern\tg_gtos_eu_shared_scratch_buf, 4\n");
#else
#define CURRENT_CAR g_gtos_current_car_setting_ptr
#define DEFAULT_PARTS g_gtos_default_part_mask_0
#define PART_DATA g_gtos_jp_shared_scratch_buf
asm("\t.extern\tg_gtos_jp_shared_scratch_buf, 4\n");
#endif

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
    unsigned char pad_0c[4];
};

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
extern char k_gt_tune_group_suspension[12];
extern char k_gt_tune_group_engine[];
extern char k_gt_tune_group_drivetrain[12];
extern char k_gt_tune_group_aspiration[12];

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
    unsigned char pad_0c[4];
} s_tune_glyph_tbl = { s_tune_glyph_map, &k_gtos_frontend_icon_table[28], 0x20, { 0 } };

#include "tune_suspension_slots.inc"
struct PartGroupMenu g_tune_group_menu_0 = { 6, g_gtmain_tune_suspension_links, k_gt_tune_group_suspension, g_tune_empty, g_tune_empty, 0xfce48406u };
char *g_tune_slot_desc_0[6] = { k_gt_tune_cur_tires, k_gt_tune_cur_brake_type, k_gt_tune_cur_brake_controller, k_gt_tune_cur_suspension_type, k_gt_tune_cur_stabilizers, k_gt_tune_cur_stabilizers };
#include "tune_engine_slots.inc"
struct PartGroupMenu g_tune_group_menu_1 = { 3, g_gtmain_tune_engine_links, k_gt_tune_group_engine, g_tune_empty, g_tune_empty, 0x006cfc03u };
char *g_tune_slot_desc_1[3] = { k_gt_tune_cur_computer, k_gt_tune_cur_turbine_type, k_gt_tune_cur_na_tuning };
#include "tune_drivetrain_slots.inc"
struct PartGroupMenu g_tune_group_menu_2 = { 4, g_gtmain_tune_drivetrain_links, k_gt_tune_group_drivetrain, g_tune_empty, g_tune_empty, 0x00f4fc04u };
char *g_tune_slot_desc_2[4] = { k_gt_tune_cur_gear_type, k_gt_tune_cur_flywheel, k_gt_tune_cur_clutch, k_gt_tune_cur_drive_shaft };
#include "tune_aspiration_slots.inc"
struct PartGroupMenu g_tune_group_menu_3 = { 2, g_gtmain_tune_aspiration_links, k_gt_tune_group_aspiration, g_tune_empty, g_tune_empty, 0x6ccc0002u };
char *g_tune_slot_desc_3[2] = { k_gt_tune_cur_muffler, k_gt_tune_cur_intercooler };
char **g_tune_group_descs[4] = { g_tune_slot_desc_0, g_tune_slot_desc_1, g_tune_slot_desc_2, g_tune_slot_desc_3 };

#define TUNE_DESCRIPTION(index) g_tune_opt_desc_##index
#include "tune_options.inc"
#undef TUNE_DESCRIPTION

unsigned char g_tune_opt_counts_0[8] = { 9, 2, 2, 4, 4, 4, 0, 0 };
unsigned char g_tune_opt_counts_1[4] = { 2, 5, 4, 0 };
unsigned char g_tune_opt_counts_2[4] = { 4, 4, 4, 2 };
unsigned char g_tune_opt_counts_3[4] = { 4, 3, 0, 0 };

#include "tune_option_tables.inc"

char **g_tune_desc_tbl[15] = {
    g_tune_opt_desc_0, g_tune_opt_desc_1, g_tune_opt_desc_2, g_tune_opt_desc_3, g_tune_opt_desc_4, g_tune_opt_desc_5,
    g_tune_opt_desc_6, g_tune_opt_desc_7, g_tune_opt_desc_8,
    g_tune_opt_desc_9, g_tune_opt_desc_10, g_tune_opt_desc_11, g_tune_opt_desc_12,
    g_tune_opt_desc_13, g_tune_opt_desc_14,
};
struct PartCatMeta g_tune_cat_meta = { { 9, 0, 9, 6 }, g_gtmain_tune_tire_options, { 2, 12, 4, 1 }, { 0 } };
char *g_tune_cat_desc[15] = { k_gt_tune_title_tires, k_gt_tune_title_brake_type, k_gt_tune_title_brake_balance, k_gt_tune_title_suspension_type, k_gt_tune_title_stabilizer, k_gt_tune_title_stabilizer, k_gt_tune_title_computer, k_gt_tune_title_turbine_type, k_gt_tune_title_na_tuning, k_gt_tune_title_gear_type, k_gt_tune_title_flywheel, k_gt_tune_title_clutch, k_gt_tune_title_drive_shaft, k_gt_tune_title_muffler, k_gt_tune_title_intercooler };
unsigned char g_tune_cat_order[20] = { 0, 1, 1, 2, 3, 3, 0, 0, 4, 5, 5, 0, 7, 6, 8, 9, 10, 11, 0, 0 };

#include "tune_categories.inc"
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
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern int CURRENT_CAR;
extern unsigned char DEFAULT_PARTS;
extern char PART_DATA[];

void tune_group_refresh_labels(int group)
{
    /* preserves original 8-byte stack frame padding */
    char scratch[8];
    int offsets = (int)(k_gtmain_car_part_slot_offsets - 15);
    char *data = PART_DATA;
    int count = k_gtos_tune_group_counts[group];
    struct PartLabelLink *firstLink = k_gtos_tune_group_links[group];
    struct PartLabel **firstLabels = k_gtos_tune_group_labels[group];
    unsigned char *firstTypes = k_gtos_tune_group_types[group];
    int i = 0;

    if (count != 0) {
        char *empty = "----";
        unsigned char *defaults = &DEFAULT_PARTS + group;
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
                int index = part_stage(type, part, (struct DbHdr *)data);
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
