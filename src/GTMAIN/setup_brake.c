#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"
#include "setup_page.h"
#include "tune_setting.h"
#include "gtmain_internal.h"

extern short g_gtmain_setup_brake_front;
extern short g_gtmain_setup_brake_rear;
extern unsigned char g_gtmain_setup_brake_item[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern short g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
struct CarParts;
extern struct CarParts *g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int table);
int setup_value_to_level(int min_val, int max_val, int value, int levels);

int setup_load_brake(void)
{
    unsigned short part;
    unsigned char *rec;
    unsigned char **car;

    part = *(unsigned short *)((char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    if (part != 0) {
        rec = (unsigned char *)(part * 28 + car_db_section_ptr(0x11));
        car = (unsigned char **)g_gtmain_tune_car_spec_ptr;
        g_gtmain_setup_brake_front = setup_value_to_level(rec[-0x1a], rec[-0x19], (*car)[0x2e], rec[-0x18]) + 1;
        g_gtmain_setup_brake_rear = setup_value_to_level(rec[-0x17], rec[-0x16], (*car)[0x2f], rec[-0x15]) + 1;
        g_gtmain_setup_brake_item[0] &= 0x1f;
    } else {
        g_gtmain_setup_brake_front = 0;
        g_gtmain_setup_brake_rear = 0;
        g_gtmain_setup_brake_item[0] |= 0x20;
    }
    return 2;
}

extern short g_gtmain_setup_boost_value;
extern unsigned char g_gtmain_setup_engine_items[];

int setup_load_turbo(void)
{
    TurboPart *parts;
    unsigned int partOff;
    TuneCar *car;
    int value = 0;
    int index;

    parts = (TurboPart *)car_db_section_ptr(0x23);
    partOff = k_gtmain_car_part_slot_offsets[20];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    index = *(unsigned short *)((unsigned char *)car + partOff) - 1;
    if (index >= 0) {
        g_gtmain_setup_engine_items[0] &= 0x1f;
        value = car->wastegate - parts[index].wastegate_range.min + 1;
    } else {
        g_gtmain_setup_engine_items[0] |= 0x20;
    }
    g_gtmain_setup_boost_value = value;
    return 2;
}

extern char g_gtmain_setup_gear_ratio_labels[];
extern char g_gtmain_setup_gear_ratios_state[];

struct MenuItems {
    int lead_padding;
    unsigned char count;
    const char *labels[8];
    unsigned short values[12];
    unsigned char flags;
};
struct RaceItems {
    char pad[26];
    unsigned short values[7];
    unsigned short finalValue;
    unsigned char count;
};
asm("\t.extern\tk_gtmain_car_part_slot_offsets, 24\n");
#if defined(VERSION_US) || defined(VERSION_EU)
extern const char g_gtmain_str_results_title[];
#else
extern char k_gtmain_str_gear_final[];
#endif
int setup_load_gear_ratios(void)
{
    int pad[2];
    int i;
    int count;
    const char **label;
    unsigned short *value;
    char **src;


    if (*(unsigned short *)(*(unsigned char **)&g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[*(short *)&g_gtmain_tune_active_part_id])) {
        unsigned char *flags = &((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->flags;
        *flags &= 0x1f;
    } else {
        unsigned char *flags = &((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->flags;
        *flags |= 0x20;
    }
    count = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->count;
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->count = count + 1;
    i = 0;
    if (count) {
        value = ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->values;
        label = ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels;
        src = (char **)g_gtmain_setup_gear_ratio_labels;
        do {
            const char *text = src[i];
            int offset = i * sizeof(short);
            label[i] = text;
            value[i] = ((struct RaceItems *)((char *)*(struct RaceItems **)g_gtmain_tune_car_spec_ptr + offset))->values[0];
            i++;
        } while (i < count);
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels[i] = g_gtmain_str_results_title + 0x8d9;
#else
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->labels[i] = k_gtmain_str_gear_final;
#endif
    ((struct MenuItems *)g_gtmain_setup_gear_ratios_state)->values[i] = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->finalValue;
    return 3;
}

asm("\t.extern\tk_gtmain_car_part_slot_offsets, 24\n");
extern short g_gtmain_setup_downforce_front;
extern short g_gtmain_setup_downforce_rear;
extern unsigned char g_gtmain_setup_aero_items;
struct CarParts;

static short g_gtmain_setup_downforce_front = 0;
static short g_gtmain_setup_downforce_rear = 0;

int setup_load_aero(void)
{
    unsigned char *p; /* local pointer keeps bitmask read-modify-write on one base register */

    if (*(unsigned short *)((char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[*(short *)&g_gtmain_tune_active_part_id]) != 0) {
        p = &g_gtmain_setup_aero_items;
        *p &= 0x1f;
    } else {
        p = &g_gtmain_setup_aero_items;
        *p |= 0x20;
    }
    g_gtmain_setup_downforce_front = (*(unsigned char **)g_gtmain_tune_car_spec_ptr)[0x88];
    g_gtmain_setup_downforce_rear = (*(unsigned char **)g_gtmain_tune_car_spec_ptr)[0x89];
    return 4;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_tune_str_aerodynamics[], k_gtmain_tune_str_front[], k_gtmain_tune_str_rear[], k_gtmain_jp_help_downforce[];
extern char *setup_aero_label;
extern char *setup_suspension_help[6], *setup_engine_help[2];

int setup_aero_count = 2;
struct {
    unsigned char flags;
    void *data;
} setup_aero_items[1] = { { 0, &setup_aero_label } };
struct SetupPage setup_aero_page = {
    1, setup_aero_items, k_gtmain_tune_str_aerodynamics, k_gtmain_tune_str_front, k_gtmain_tune_str_rear, 0xfc6c2401,
};
char *setup_aero_help[1] = { k_gtmain_jp_help_downforce };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };
asm("\t.globl g_gtmain_setup_aero_items\ng_gtmain_setup_aero_items = setup_aero_items\n");
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl g_gtmain_setup_aero_page\ng_gtmain_setup_aero_page = setup_aero_page\n");
asm("\t.globl k_gtmain_setup_page_help_tables\nk_gtmain_setup_page_help_tables = setup_help_pages\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gt_tune_group_suspension[], k_gt_tune_cur_tires[], g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
extern char *setup_aero_label;
extern char *setup_suspension_help[6], *setup_engine_help[2];
int setup_aero_count = 2;
struct {
    unsigned char flags;
    void *data;
} setup_aero_items[1] = { { 0, &setup_aero_label } };
struct SetupPage setup_aero_page = {
    1, setup_aero_items, k_gt_tune_group_suspension + 0x13, g_gtmain_str_setup_front, g_gtmain_str_setup_rear, 0xfc6c2401,
};
char *setup_aero_help[1] = { k_gt_tune_cur_tires - 0x24 };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };
asm("\t.globl g_gtmain_setup_aero_items\ng_gtmain_setup_aero_items = setup_aero_items\n"
#ifdef VERSION_US
    "\t.globl g_gtmain_us_setup_help_pages\ng_gtmain_us_setup_help_pages = setup_help_pages\n"
#else
    "\t.globl g_gtmain_eu_setup_help_pages\ng_gtmain_eu_setup_help_pages = setup_help_pages\n"
#endif
);
#endif

/* Fitting a part to the tuned car: copy the part row's default settings into
   the car record, set the matching slider levels and print the result. */




int setup_apply_suspension(void)
{
    short *category;
    TuneCar **car;
    int table;
    SuspensionPart *part;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (SuspensionPart *)(idx * sizeof(SuspensionPart) + table);
        (*car)->spring_f = part->spring_f;
        (*car)->spring_r = part->spring_r;
        (*car)->ride_height_f = part->ride_height_f;
        (*car)->ride_height_r = part->ride_height_r;
        (*car)->camber_f = part->camber_f;
        (*car)->camber_r = part->camber_r;
        (*car)->damper_f_level = setup_value_to_level_checked(part->damper_f_range[0].min, part->damper_f_range[0].max, part->damper_f.f1_bump, part->damper_f_levels);
        (*car)->damper_r_level = setup_value_to_level_checked(part->damper_r_range[0].min, part->damper_r_range[0].max, part->damper_r.f1_bump, part->damper_r_levels);
        (*car)->damper_f.f1_bump = part->damper_f.f1_bump;
        (*car)->damper_f.f2_bump = part->damper_f.f2_bump;
        (*car)->damper_f.f1_rev = part->damper_f.f1_rev;
        (*car)->damper_f.f2_rev = part->damper_f.f2_rev;
        (*car)->damper_r.f1_bump = part->damper_r.f1_bump;
        (*car)->damper_r.f2_bump = part->damper_r.f2_bump;
        (*car)->damper_r.f1_rev = part->damper_r.f1_rev;
        (*car)->damper_r.f2_rev = part->damper_r.f2_rev;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Camber     F <%d>\n", (*car)->camber_f);
        printf("                R <%d>\n", (*car)->camber_r);
        printf("     RideHeight F <%d>\n", (*car)->ride_height_f);
        printf("                R <%d>\n", (*car)->ride_height_r);
        printf("     Spring     F <%d>\n", (*car)->spring_f);
        printf("                R <%d>\n", (*car)->spring_r);
        printf("     Damper F1Bump F <%d>\n", (*car)->damper_f.f1_bump);
        printf("            F2Bump F <%d>\n", (*car)->damper_f.f2_bump);
        printf("             F1Rev F <%d>\n", (*car)->damper_f.f1_rev);
        printf("             F2Rev F <%d>\n", (*car)->damper_f.f2_rev);
        printf("     Damper F1Bump R <%d>\n", (*car)->damper_r.f1_bump);
        printf("            F2Bump R <%d>\n", (*car)->damper_r.f2_bump);
        printf("             F1Rev R <%d>\n", (*car)->damper_r.f1_rev);
        printf("             F2Rev R <%d>\n", (*car)->damper_r.f2_rev);
        result = 0;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_front_stabilizer(void)
{
    short *category;
    TuneCar **car;
    int table;
    StabilizerPart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (StabilizerPart *)(idx * sizeof(StabilizerPart) + table);
        level = setup_value_to_level_checked(part->range.min, part->range.max, part->stabilizer, part->levels);
        (*car)->stabilizer_f_level = level;
        (*car)->stabilizer_f = part->stabilizer;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Stabilizer F <%d> level<%d/%d>\n", (*car)->stabilizer_f, level + 1, part->levels);
        printf("                   min<%d> max<%d>\n", part->range.min, part->range.max);
        result = 1;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_rear_stabilizer(void)
{
    short *category;
    TuneCar **car;
    int table;
    StabilizerPart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (StabilizerPart *)(idx * sizeof(StabilizerPart) + table);
        level = setup_value_to_level_checked(part->range.min, part->range.max, part->stabilizer, part->levels);
        (*car)->stabilizer_r_level = level;
        (*car)->stabilizer_r = part->stabilizer;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     Stabilizer R <%d> level<%d/%d>\n", (*car)->stabilizer_r, level + 1, part->levels);
        printf("                   min<%d> max<%d>\n", part->range.min, part->range.max);
        result = 2;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_brake(void)
{
    short *category;
    TuneCar **car;
    int table;
    BrakePart *part;
    u_short part_no;
    int idx;
    int level;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        part = (BrakePart *)(idx * sizeof(BrakePart) + table);
        level = setup_value_to_level_checked(part->brake_f_range.min, part->brake_f_range.max, part->brake_f, part->brake_f_levels);
        (*car)->brake_f_level = level;
        (*car)->brake_f = part->brake_f;
        printf("     ABS F <%d> level<%d/%d>\n", (*car)->brake_f, level + 1, part->brake_f_levels);
        printf("                   min<%d> max<%d>\n", part->brake_f_range.min, part->brake_f_range.max);
        level = setup_value_to_level_checked(part->brake_r_range.min, part->brake_r_range.max, part->brake_r, part->brake_r_levels);
        (*car)->brake_r_level = level;
        (*car)->brake_r = part->brake_r;
        printf("     ABS R <%d> level<%d/%d>\n", (*car)->brake_r, level + 1, part->brake_r_levels);
        printf("                   min<%d> max<%d>\n", part->brake_r_range.min, part->brake_r_range.max);
        result = 2;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_turbo(void)
{
    short *category;
    TuneCar **car;
    TurboPart *parts;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    parts = (TurboPart *)car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        (*car)->wastegate = parts[idx].wastegate;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("     WasteGate <%d>\n", (*car)->wastegate);
        result = 3;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_gear_ratios(void)
{
    short *category;
    TuneCar **car;
    int table;
    GearPart *part;
    TuneCar *tuned;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (GearPart *)(idx * sizeof(GearPart) + table);
        (*car)->gear_count = part->gear_count;
        tuned = *car;
        tuned->gear_ratio[0] = part->gear_ratio[0];
        tuned->gear_ratio[1] = part->gear_ratio[1];
        tuned->gear_ratio[2] = part->gear_ratio[2];
        tuned->gear_ratio[3] = part->gear_ratio[3];
        tuned->gear_ratio[4] = part->gear_ratio[4];
        tuned->gear_ratio[5] = part->gear_ratio[5];
        tuned->gear_ratio[6] = part->gear_ratio[6];
        tuned->gear_ratio[7] = part->gear_ratio[7];

        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);

        printf("          gear <%d>\n", (*car)->gear_count);
        printf("           1st <%d>\n", (*car)->gear_ratio[0]);
        printf("           2nd <%d>\n", (*car)->gear_ratio[1]);
        printf("           3rd <%d>\n", (*car)->gear_ratio[2]);
        printf("           4th <%d>\n", (*car)->gear_ratio[3]);
        printf("           5th <%d>\n", (*car)->gear_ratio[4]);
        printf("           6th <%d>\n", (*car)->gear_ratio[5]);
        printf("           7th <%d>\n", (*car)->gear_ratio[6]);
        printf("         final <%d>\n", (*car)->gear_ratio[7]);
        result = 4;
    } else {
        result = -1;
    }
    return result;
}


int setup_apply_aero(void)
{
    short *category;
    TuneCar **car;
    int table;
    AeroPart *part;
    u_short part_no;
    int idx;
    int result;

    category = (short *)&g_gtmain_tune_active_part_id;
    table = car_db_section_ptr(*category);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    part_no = *(u_short *)((u_char *)*car + k_gtmain_car_part_slot_offsets[*category - 15]);
    idx = part_no - 1;
    if (idx >= 0) {
        part = (AeroPart *)(idx * sizeof(AeroPart) + table);
        (*car)->downforce_f = part->downforce_f;
        (*car)->downforce_r = part->downforce_r;
        printf("---------------- CARINFMODIFY parameter -----------------\n");
        printf(" <CARINF___%d> parts No.<%d>  effects  as follows....\n", *category, part_no);
        printf("          Cl F <%d>\n", (*car)->downforce_f);
        printf("             R <%d>\n", (*car)->downforce_r);
        result = 5;
    } else {
        result = -1;
    }
    return result;
}
