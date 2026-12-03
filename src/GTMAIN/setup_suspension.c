#include "car_setup.h"
#include "engine_curve.h"
#include "scroll_menu.h"
#include "setup_page.h"
#include "tune_setting.h"
#include "gtmain_internal.h"

extern char g_gtmain_car_param_db_buf[];
int car_db_section_ptr();
int setup_value_to_level();
int part_stage();

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
unsigned char tune_page_order[12] = { 0, 1, 0x20, 2, 3, 0x20, 4, 5, 0x20 };
struct TuneViewportCursor tune_viewport_cursor = { 3, 3, 0, 0, tune_page_order, &g_gtmain_tuning_digit_and_cursor_sprites[11], 0x20, 0 };
asm("\t.globl g_gtmain_setup_category_cursor\ng_gtmain_setup_category_cursor = tune_viewport_cursor\n"
    "\t.globl g_gtmain_setup_selected_category\ng_gtmain_setup_selected_category = tune_viewport_cursor + 13\n");
#ifdef VERSION_US
asm("\t.globl g_gtmain_us_tune_category_cursor\ng_gtmain_us_tune_category_cursor = tune_viewport_cursor\n"
    "\t.globl g_gtmain_us_tune_category_index\ng_gtmain_us_tune_category_index = tune_viewport_cursor + 13\n");
#else
asm("\t.globl g_gtmain_eu_tune_category_cursor\ng_gtmain_eu_tune_category_cursor = tune_viewport_cursor\n");
#endif
#endif

struct SetupRec {
    char *name;
    short front;
    short rear;
    unsigned char places;
    unsigned char icon;
};
extern struct SetupRec g_gtmain_setup_suspension_rows[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gt_tune_group_suspension[];
#define SETUP_SPRING_RATE (k_gt_tune_group_suspension + 0x60)
#define SETUP_RIDE_HEIGHT (k_gt_tune_group_suspension + 0x6d)
#define SETUP_DAMPER      (k_gt_tune_group_suspension + 0x7e)
#define SETUP_STABILIZER  (k_gt_tune_group_suspension + 0x8d)
#define SETUP_CAMBER      (k_gt_tune_group_suspension + 0x9c)
#define SETUP_BRAKE       (k_gt_tune_group_suspension + 0xa8)
#else
extern char k_gtmain_tune_str_spring_rate[];
extern char k_gtmain_tune_str_ride_height[];
extern char k_gtmain_tune_str_damper[];
extern char k_gtmain_tune_str_stabilizer[];
extern char k_gtmain_tune_str_camber[];
extern char k_gtmain_tune_str_brake[];
#define SETUP_SPRING_RATE k_gtmain_tune_str_spring_rate
#define SETUP_RIDE_HEIGHT k_gtmain_tune_str_ride_height
#define SETUP_DAMPER      k_gtmain_tune_str_damper
#define SETUP_STABILIZER  k_gtmain_tune_str_stabilizer
#define SETUP_CAMBER      k_gtmain_tune_str_camber
#define SETUP_BRAKE       k_gtmain_tune_str_brake
#endif

struct SetupRec g_gtmain_setup_suspension_rows[6] = {
    { SETUP_SPRING_RATE, 0, 0, 1, 1 },
    { SETUP_RIDE_HEIGHT, 0, 0, 0, 2 },
    { SETUP_DAMPER, 0, 0, 0, 5 },
    { SETUP_CAMBER, 1, 0, 1, 3 },
    { SETUP_STABILIZER, 0, 0, 0, 5 },
    { SETUP_BRAKE, 0, 0, 0, 5 },
};

struct SetupItem {
    unsigned char flags;
    struct SetupRec *entry;
};
struct SetupItem setup_select_items[6] = {
    { 0, &g_gtmain_setup_suspension_rows[0] }, { 0, &g_gtmain_setup_suspension_rows[1] }, { 0, &g_gtmain_setup_suspension_rows[2] },
    { 0, &g_gtmain_setup_suspension_rows[3] }, { 0, &g_gtmain_setup_suspension_rows[4] }, { 0x20, &g_gtmain_setup_suspension_rows[5] },
};
asm("\t.globl g_gtmain_setup_suspension_items\ng_gtmain_setup_suspension_items = setup_select_items\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_west_setup_stab_flags\ng_gtmain_west_setup_stab_flags = setup_select_items + 32\n"
    "\t.globl g_gtmain_setup_brake_item\ng_gtmain_setup_brake_item = setup_select_items + 40\n");
#endif

int setup_load_suspension(void)
{
    struct SetupItem *items;
    SuspensionPart *part;
    CarSpec **spec_ptr;
    CarSpec *spec;
    int part_id;
    int damper_front;
    int damper_rear;
    int rear_camber;

    items = setup_select_items;
    items[0].flags |= 0x20;
    items[1].flags |= 0x20;
    items[2].flags |= 0x20;
    items[3].flags |= 0x20;
    part_id = *(unsigned short *)((unsigned char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    damper_front = 0;
    damper_rear = 0;
    if (part_id > 0) {
        part = (SuspensionPart *)(part_id * sizeof(SuspensionPart) + car_db_section_ptr(PART_TABLE_SUSPENSION));
        spec_ptr = (CarSpec **)g_gtmain_tune_car_spec_ptr;
        damper_front = setup_value_to_level(
            part[-1].damper_f_range[0].min,
            part[-1].damper_f_range[0].max,
            (*spec_ptr)->damper_f_f1_bump,
            part[-1].damper_f_levels) + 1;
        damper_rear = setup_value_to_level(
            part[-1].damper_r_range[0].min,
            part[-1].damper_r_range[0].max,
            (*spec_ptr)->damper_r_f1_bump,
            part[-1].damper_r_levels) + 1;
        switch (part_stage(PART_TABLE_SUSPENSION, part_id, g_gtmain_car_param_db_buf)) {
        case 2:
            items[0].flags &= 0x1f;
        case 1:
            setup_select_items[1].flags &= 0x1f;
        case 0:
            setup_select_items[2].flags &= 0x1f;
            setup_select_items[3].flags &= 0x1f;
            break;
        }
    }
    spec = *(CarSpec **)g_gtmain_tune_car_spec_ptr;
    g_gtmain_setup_suspension_rows[0].front = spec->spring_f;
    g_gtmain_setup_suspension_rows[0].rear = spec->spring_r;
    g_gtmain_setup_suspension_rows[1].front = spec->ride_height_f;
    g_gtmain_setup_suspension_rows[1].rear = spec->ride_height_r;
    g_gtmain_setup_suspension_rows[3].front = spec->camber_f;
    rear_camber = spec->camber_r;
    g_gtmain_setup_suspension_rows[2].front = damper_front;
    g_gtmain_setup_suspension_rows[2].rear = damper_rear;
    g_gtmain_setup_suspension_rows[3].rear = rear_camber;
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_west_setup_stab_front\ng_gtmain_west_setup_stab_front = g_gtmain_setup_suspension_rows + 52\n"
    "\t.globl g_gtmain_west_setup_stab_rear\ng_gtmain_west_setup_stab_rear = g_gtmain_setup_suspension_rows + 54\n");
#else
asm("\t.globl g_gtmain_setup_stabilizer_front\ng_gtmain_setup_stabilizer_front = g_gtmain_setup_suspension_rows + 52\n"
    "\t.globl g_gtmain_setup_stabilizer_rear\ng_gtmain_setup_stabilizer_rear = g_gtmain_setup_suspension_rows + 54\n"
    "\t.globl g_gtmain_setup_stabilizer_item\ng_gtmain_setup_stabilizer_item = setup_select_items + 32\n"
    "\t.globl g_gtmain_setup_brake_item\ng_gtmain_setup_brake_item = setup_select_items + 40\n");
#endif
asm("\t.globl g_gtmain_setup_brake_front\ng_gtmain_setup_brake_front = g_gtmain_setup_suspension_rows + 64\n"
    "\t.globl g_gtmain_setup_brake_rear\ng_gtmain_setup_brake_rear = g_gtmain_setup_suspension_rows + 66\n");

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_jp_help_spring_rate[];
extern char k_gtmain_jp_help_ride_height[];
extern char k_gtmain_jp_help_damper[];
extern char k_gtmain_jp_help_camber[];
extern char k_gtmain_jp_help_stabilizer[];
extern char k_gtmain_jp_help_brake_balance[];
extern char k_gtmain_tune_str_turbo_boost[];
extern char k_gtmain_tune_str_gear_ratio[];
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
extern char k_gtmain_empty_label_str[];
extern char k_gtmain_tune_str_down_force[];
extern char k_gtmain_jp_help_turbo_boost[];
extern char k_gtmain_jp_help_gear_ratio[];
extern char k_gtmain_jp_help_downforce[];
extern char k_gtmain_tune_str_aerodynamics[];
extern char k_gtmain_str_ordinal_1st[];
extern char k_gtmain_str_ordinal_2nd[];
extern char k_gtmain_str_ordinal_3rd[];
extern char k_gtmain_str_ordinal_4th[];
extern char k_gtmain_str_ordinal_5th[];
extern char k_gtmain_str_ordinal_6th[];
extern char k_gtmain_str_ordinal_7th[];
extern char k_gtmain_str_gear_final[];
extern char k_gt_tune_group_suspension[], k_gt_tune_group_engine[];

struct SetupPage setup_suspension_page = {
    6, setup_select_items, k_gt_tune_group_suspension, k_gtmain_tune_str_front, k_gtmain_tune_str_rear, 0xfce48406,
};
char *setup_suspension_help[6] = {
    k_gtmain_jp_help_spring_rate, k_gtmain_jp_help_ride_height, k_gtmain_jp_help_damper, k_gtmain_jp_help_camber, k_gtmain_jp_help_stabilizer, k_gtmain_jp_help_brake_balance,
};

struct SetupChoices {
    char *label;
    short value;
    unsigned char pad;
    unsigned char count;
};
struct SetupChoices setup_boost = { k_gtmain_tune_str_turbo_boost, 0, 0, 5 };
char *setup_ratio_labels[7] = {
    k_gtmain_str_ordinal_1st, k_gtmain_str_ordinal_2nd, k_gtmain_str_ordinal_3rd, k_gtmain_str_ordinal_4th,
    k_gtmain_str_ordinal_5th, k_gtmain_str_ordinal_6th, k_gtmain_str_ordinal_7th,
};
struct SetupRatios {
    char *label;
    unsigned char count;
    char *choices[8];
    short values[8];
};
struct SetupRatios setup_ratios = {
    k_gtmain_tune_str_gear_ratio, 7,
    { k_gtmain_str_ordinal_1st, k_gtmain_str_ordinal_2nd, k_gtmain_str_ordinal_3rd, k_gtmain_str_ordinal_4th,
      k_gtmain_str_ordinal_5th, k_gtmain_str_ordinal_6th, k_gtmain_str_ordinal_7th, k_gtmain_str_gear_final },
    { 0 },
};
struct ScrollMenuItem setup_engine_items[2] = { { 1, 0, &setup_boost }, { 2, 0, &setup_ratios } };
struct SetupPage setup_engine_page = {
    2, setup_engine_items, k_gt_tune_group_engine, k_gtmain_empty_label_str, k_gtmain_empty_label_str, 0x006cfc02,
};
char *setup_engine_help[2] = { k_gtmain_jp_help_turbo_boost, k_gtmain_jp_help_gear_ratio };
char *setup_aero_label = k_gtmain_tune_str_down_force;
asm("\t.globl g_gtmain_setup_boost_value\ng_gtmain_setup_boost_value = setup_boost + 4\n");
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl g_gtmain_setup_suspension_page\ng_gtmain_setup_suspension_page = setup_suspension_page\n");
asm("\t.globl g_gtmain_setup_gear_ratio_labels\ng_gtmain_setup_gear_ratio_labels = setup_ratio_labels\n");
asm("\t.globl g_gtmain_setup_gear_ratios_state\ng_gtmain_setup_gear_ratios_state = setup_ratios\n");
asm("\t.globl g_gtmain_setup_engine_items\ng_gtmain_setup_engine_items = setup_engine_items\n");
asm("\t.globl g_gtmain_setup_engine_page\ng_gtmain_setup_engine_page = setup_engine_page\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gt_tune_group_engine[], g_tune_empty[];
extern char g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
extern char k_gt_tune_cur_tires[];
extern char g_gtmain_str_ordinal_1st_base[], g_gear_label_1[], g_gear_label_2[], g_gear_label_3[];
extern char g_gear_label_4[], g_gear_label_5[], g_gear_label_6[];

struct SetupPage setup_suspension_page = {
    6, setup_select_items, k_gt_tune_group_suspension, g_gtmain_str_setup_front, g_gtmain_str_setup_rear, 0xfce48406,
};
char *setup_suspension_help[6] = {
    k_gt_tune_cur_tires - 0xee, k_gt_tune_cur_tires - 0xd5,
    k_gt_tune_cur_tires - 0xc0, k_gt_tune_cur_tires - 0x90,
    k_gt_tune_cur_tires - 0xa9, k_gt_tune_cur_tires - 0x7b,
};
struct SetupChoices {
    char *label;
    short value;
    unsigned char selected;
    unsigned char count;
};
struct SetupChoices setup_boost = { k_gt_tune_group_suspension + 0xb0, 0, 0, 5 };
char *setup_ratio_labels[7] = {
    g_gtmain_str_ordinal_1st_base, g_gear_label_1, g_gear_label_2, g_gear_label_3,
    g_gear_label_4, g_gear_label_5, g_gear_label_6,
};
struct SetupRatios {
    char *label;
    unsigned char count;
    char *choices[8];
    short values[8];
};
struct SetupRatios setup_ratios = {
    k_gt_tune_group_suspension + 0xbf, 7,
    { g_gtmain_str_ordinal_1st_base, g_gear_label_1, g_gear_label_2, g_gear_label_3,
      g_gear_label_4, g_gear_label_5, g_gear_label_6, g_gear_label_6 + 4 },
    { 0 },
};
struct ScrollMenuItem setup_engine_items[2] = { { 1, 0, &setup_boost }, { 2, 0, &setup_ratios } };
struct SetupPage setup_engine_page = {
    2, setup_engine_items, k_gt_tune_group_engine, g_tune_empty, g_tune_empty, 0x006cfc02,
};
char *setup_engine_help[2] = { k_gt_tune_cur_tires - 0x5f, k_gt_tune_cur_tires - 0x41 };
char *setup_aero_label = k_gt_tune_group_suspension + 0xd1;
asm("\t.globl g_gtmain_setup_boost_value\ng_gtmain_setup_boost_value = setup_boost + 4\n"
    "\t.globl g_gtmain_setup_gear_ratio_labels\ng_gtmain_setup_gear_ratio_labels = setup_ratio_labels\n"
    "\t.globl g_gtmain_setup_gear_ratios_state\ng_gtmain_setup_gear_ratios_state = setup_ratios\n"
    "\t.globl g_gtmain_setup_engine_items\ng_gtmain_setup_engine_items = setup_engine_items\n");
#endif
