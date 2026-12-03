#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"
#include "setup_page.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "setting_slider.h"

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
extern unsigned char setup_engine_items[];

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
        setup_engine_items[0] &= 0x1f;
        value = car->wastegate - parts[index].wastegate_range.min + 1;
    } else {
        setup_engine_items[0] |= 0x20;
    }
    g_gtmain_setup_boost_value = value;
    return 2;
}

extern char setup_ratio_labels[];
struct SetupRatios;
extern struct SetupRatios setup_ratios;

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
extern char g_gtmain_str_results_title[];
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
        unsigned char *flags = &((struct MenuItems *)&setup_ratios)->flags;
        *flags &= 0x1f;
    } else {
        unsigned char *flags = &((struct MenuItems *)&setup_ratios)->flags;
        *flags |= 0x20;
    }
    count = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->count;
    ((struct MenuItems *)&setup_ratios)->count = count + 1;
    i = 0;
    if (count) {
        value = ((struct MenuItems *)&setup_ratios)->values;
        label = ((struct MenuItems *)&setup_ratios)->labels;
        src = (char **)setup_ratio_labels;
        do {
            const char *text = src[i];
            int offset = i * sizeof(short);
            label[i] = text;
            value[i] = ((struct RaceItems *)((char *)*(struct RaceItems **)g_gtmain_tune_car_spec_ptr + offset))->values[0];
            i++;
        } while (i < count);
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    ((struct MenuItems *)&setup_ratios)->labels[i] = g_gtmain_str_results_title + 0x8d9;
#else
    ((struct MenuItems *)&setup_ratios)->labels[i] = k_gtmain_str_gear_final;
#endif
    ((struct MenuItems *)&setup_ratios)->values[i] = ((struct RaceItems **)g_gtmain_tune_car_spec_ptr)[0]->finalValue;
    return 3;
}

asm("\t.extern\tk_gtmain_car_part_slot_offsets, 24\n");
extern struct ScrollMenuItem setup_aero_items[1];
struct CarParts;

static short g_gtmain_setup_downforce_front = 0;
static short g_gtmain_setup_downforce_rear = 0;

int setup_load_aero(void)
{
    unsigned char *p; /* local pointer keeps bitmask read-modify-write on one base register */

    if (*(unsigned short *)((char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[*(short *)&g_gtmain_tune_active_part_id]) != 0) {
        p = (unsigned char *)setup_aero_items;
        *p &= 0x1f;
    } else {
        p = (unsigned char *)setup_aero_items;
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
struct ScrollMenuItem setup_aero_items[1] = { { 0, 0, &setup_aero_label } };
struct SetupPage setup_aero_page = {
    1, 0, { 0, 0 }, setup_aero_items, k_gtmain_tune_str_aerodynamics, k_gtmain_tune_str_front, k_gtmain_tune_str_rear, 1, 0x24, 0x6c, 0xfc,
};
char *setup_aero_help[1] = { k_gtmain_jp_help_downforce };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };

#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gt_tune_group_suspension[], k_gt_tune_cur_tires[], g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
extern char *setup_aero_label;
extern char *setup_suspension_help[6], *setup_engine_help[2];
int setup_aero_count = 2;
struct ScrollMenuItem setup_aero_items[1] = { { 0, 0, &setup_aero_label } };
struct SetupPage setup_aero_page = {
    1, 0, { 0, 0 }, setup_aero_items, k_gt_tune_group_suspension + 0x13, g_gtmain_str_setup_front, g_gtmain_str_setup_rear, 1, 0x24, 0x6c, 0xfc,
};
char *setup_aero_help[1] = { k_gt_tune_cur_tires - 0x24 };
void *setup_help_pages[3] = { setup_suspension_help, setup_engine_help, setup_aero_help };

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

struct SetupPartSyncEntry {
    short part_id;
    short pad;
    void *load;
    void *apply;
};

#if defined(VERSION_US) || defined(VERSION_EU)
extern int setup_load_front_stabilizer_west(void);
#else
extern int setup_load_front_stabilizer(void);
#endif
struct SetupPartSyncEntry k_gtmain_setup_part_sync_table[8] = {
    { 33, 0, (void *)&setup_load_suspension, (void *)&setup_apply_suspension },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 31, 0, (void *)&setup_load_front_stabilizer_west, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#else
    { 31, 0, (void *)&setup_load_front_stabilizer, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#endif
    { 17, 0, (void *)&setup_load_brake, (void *)&setup_apply_brake },
    { 35, 0, (void *)&setup_load_turbo, (void *)&setup_apply_turbo },
    { 23, 0, (void *)&setup_load_gear_ratios, (void *)&setup_apply_gear_ratios },
    { 30, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
    { -1, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
};

void setup_load_all_pages(void)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->part_id;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = id;
        setup_invoke_handler((void (*)(void))p->load);
        p++;
    }
}

void setup_apply_part_defaults(int part_id)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->part_id;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = part_id;
        if (part_id == id) {
            setup_invoke_handler((void (*)(void))p->apply);
        }
        p++;
    }
    printf("status change ok.\n\n");
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
#endif

SettingItem g_gtmain_slider_spring_rate[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 4353, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 4353, 0, 0
    }
};

void setting_load_spring_rate(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char front;
    unsigned short partId;
    unsigned char rear;
    int idx;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    front = car->spring_f;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    g_gtmain_slider_spring_rate[0].value = front;
    rear = car->spring_r;
    idx = partId - 1;
    g_gtmain_slider_spring_rate[1].value = rear;
    g_gtmain_slider_spring_rate[0].min = parts[idx].spring_f_range.min;
    g_gtmain_slider_spring_rate[0].max = parts[idx].spring_f_range.max;
    g_gtmain_slider_spring_rate[1].min = parts[idx].spring_r_range.min;
    g_gtmain_slider_spring_rate[1].max = parts[idx].spring_r_range.max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#else
#endif

SettingItem g_gtmain_slider_ride_height[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 8448, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 8448, 0, 0
    }
};

void setting_load_ride_height(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char front;
    unsigned short partId;
    unsigned char rear;
    int idx;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    front = car->ride_height_f;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    g_gtmain_slider_ride_height[0].value = front;
    rear = car->ride_height_r;
    idx = partId - 1;
    g_gtmain_slider_ride_height[1].value = rear;
    g_gtmain_slider_ride_height[0].min = parts[idx].ride_height_f_range.min;
    g_gtmain_slider_ride_height[0].max = parts[idx].ride_height_f_range.max;
    g_gtmain_slider_ride_height[1].min = parts[idx].ride_height_r_range.min;
    g_gtmain_slider_ride_height[1].max = parts[idx].ride_height_r_range.max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#else
#endif

SettingItem g_gtmain_slider_damper[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 20736, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 20736, 0, 0
    }
};

void setting_load_damper(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;
    unsigned char rear;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->damper_f_level;
    g_gtmain_slider_damper[0].min = 1;
    idx = partId - 1;
    g_gtmain_slider_damper[0].value = front + 1;
    g_gtmain_slider_damper[0].max = parts[idx].damper_f_levels;
    rear = car->damper_r_level;
    g_gtmain_slider_damper[1].min = 1;
    g_gtmain_slider_damper[1].value = rear + 1;
    g_gtmain_slider_damper[1].max = parts[idx].damper_r_levels;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#else
#endif

SettingItem g_gtmain_slider_camber[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 12545, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 12545, 0, 0
    }
};

void setting_load_camber(void)
{
    SuspensionPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char front;
    unsigned short partId;
    unsigned char rear;
    int idx;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    partOff = k_gtmain_car_part_slot_offsets[18];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    front = car->camber_f;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    g_gtmain_slider_camber[0].value = front;
    rear = car->camber_r;
    idx = partId - 1;
    g_gtmain_slider_camber[1].value = rear;
    g_gtmain_slider_camber[0].min = parts[idx].camber_f_range.min;
    g_gtmain_slider_camber[0].max = parts[idx].camber_f_range.max;
    g_gtmain_slider_camber[1].min = parts[idx].camber_r_range.min;
    g_gtmain_slider_camber[1].max = parts[idx].camber_r_range.max;
}

extern SettingItem g_gtmain_slider_stabilizer[2];

void setting_load_stabilizer(void)
{
    StabilizerPart *frontParts;
    StabilizerPart *rearParts;
    unsigned int frontOffset;
    TuneCar *car;
    unsigned int rearOffset;
    unsigned short frontId;
    unsigned short rearId;
    int frontIndex;
    int rearIndex;
    int value;
    int enabled;
    int max;

    frontParts = (StabilizerPart *)car_db_section_ptr(0x1f);
    rearParts = (StabilizerPart *)car_db_section_ptr(0x20);
    frontOffset = k_gtmain_car_part_slot_offsets[16];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    rearOffset = k_gtmain_car_part_slot_offsets[17];
    frontId = *(unsigned short *)((unsigned char *)car + frontOffset);
    rearId = *(unsigned short *)((unsigned char *)car + rearOffset);
    frontIndex = frontId - 1;
    rearIndex = rearId - 1;
    if (frontIndex >= 0) {
        value = car->stabilizer_f_level;
        max = frontParts[frontIndex].levels;
        enabled = 1;
    } else {
        value = -1;
        enabled = 0;
        max = 0;
    }
    g_gtmain_slider_stabilizer[0].value = value + 1;
    g_gtmain_slider_stabilizer[0].min = enabled;
    g_gtmain_slider_stabilizer[0].max = max;
    if (rearIndex >= 0) {
        value = ((TuneCar *)g_gtmain_tune_car_record_ptr)->stabilizer_r_level;
        max = rearParts[rearIndex].levels;
        enabled = 1;
    } else {
        value = -1;
        enabled = 0;
        max = 0;
    }
    g_gtmain_slider_stabilizer[1].value = value + 1;
    g_gtmain_slider_stabilizer[1].min = enabled;
    g_gtmain_slider_stabilizer[1].max = max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[], k_gtmain_tune_str_rear[];
#endif
SettingItem g_gtmain_slider_stabilizer[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 0x5100, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 0x5100, 0, 0
    },
};

#if defined(VERSION_US) || defined(VERSION_EU)
#else
#endif

SettingItem g_gtmain_slider_brake_balance[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 20736, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 20736, 0, 0
    }
};

void setting_load_brake_balance(void)
{
    BrakePart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;
    unsigned char rear;

    parts = (BrakePart *)car_db_section_ptr(0x11);
    partOff = k_gtmain_car_part_slot_offsets[2];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->brake_f_level;
    g_gtmain_slider_brake_balance[0].min = 1;
    idx = partId - 1;
    g_gtmain_slider_brake_balance[0].value = front + 1;
    g_gtmain_slider_brake_balance[0].max = parts[idx].brake_f_levels;
    rear = car->brake_r_level;
    g_gtmain_slider_brake_balance[1].min = 1;
    g_gtmain_slider_brake_balance[1].value = rear + 1;
    g_gtmain_slider_brake_balance[1].max = parts[idx].brake_r_levels;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_turbo_boost[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_boost[];
#endif

SettingItem g_gtmain_slider_turbo_boost = {
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_setup_boost,
#else
    k_gtmain_str_turbo_boost,
#endif
    200, 600, 200, 20736, 0, 0
};

void setting_load_turbo_boost(void)
{
    TurboPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned char boost;
    int idx;
    unsigned char minBoost;

    parts = (TurboPart *)car_db_section_ptr(0x23);
    partOff = k_gtmain_car_part_slot_offsets[20];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    boost = car->wastegate;
    idx = *(unsigned short *)((unsigned char *)car + partOff) - 1;
    g_gtmain_slider_turbo_boost.value = boost;
    minBoost = parts[idx].wastegate_range.min;
    g_gtmain_slider_turbo_boost.min = minBoost;
    g_gtmain_slider_turbo_boost.offset = minBoost - 1;
    g_gtmain_slider_turbo_boost.max = parts[idx].wastegate_range.max;
}

/* Gear-ratio sliders of the tuning screen: the tuned car's ratios within its transmission part's limits. */

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_ordinal_1st[];
extern char k_gtmain_str_ordinal_2nd[];
extern char k_gtmain_str_ordinal_3rd[];
extern char k_gtmain_str_ordinal_4th[];
extern char k_gtmain_str_ordinal_5th[];
extern char k_gtmain_str_ordinal_6th[];
extern char k_gtmain_str_ordinal_7th[];
extern char k_gtmain_str_gear_final[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_ordinal_1st_base[];
#define GEAR_LABEL(i, text) (g_gtmain_str_ordinal_1st_base + (i) * 4)
#else
#define GEAR_LABEL(i, text) (text)
#endif

SettingItem g_gtmain_slider_gear_ratios[8] = {
    { GEAR_LABEL(0, k_gtmain_str_ordinal_1st), 0, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(1, k_gtmain_str_ordinal_2nd), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(2, k_gtmain_str_ordinal_3rd), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(3, k_gtmain_str_ordinal_4th), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(4, k_gtmain_str_ordinal_5th), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(5, k_gtmain_str_ordinal_6th), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(6, k_gtmain_str_ordinal_7th), 200, 600, 200, 259, 0, 0 },
    { GEAR_LABEL(7, k_gtmain_str_gear_final), 200, 600, 200, 259, 0, 0 }
};

void setting_load_gear_ratios(void)
{
    GearPart *parts;
    unsigned int slot_offset;
    TuneCar *car;
    unsigned short part_id;
    unsigned short ratio_1st;
    int index;
    unsigned short max_1st, max_2nd, max_3rd, max_4th, max_5th, max_6th;
    unsigned char gears;
    SettingItem *sliders = g_gtmain_slider_gear_ratios;

    parts = (GearPart *)car_db_section_ptr(0x17);
    slot_offset = k_gtmain_car_part_slot_offsets[8];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    part_id = *(unsigned short *)((unsigned char *)car + slot_offset);
    g_gtmain_slider_gear_ratios[0].label = GEAR_LABEL(0, k_gtmain_str_ordinal_1st);
    ratio_1st = car->gear_ratio[0];
    index = part_id - 1;
    g_gtmain_slider_gear_ratios[0].value = ratio_1st;
    g_gtmain_slider_gear_ratios[0].min = parts[index].gear_range[0].min;
    max_1st = parts[index].gear_range[0].max;
    g_gtmain_slider_gear_ratios[1].label = GEAR_LABEL(1, k_gtmain_str_ordinal_2nd);
    g_gtmain_slider_gear_ratios[0].max = max_1st;
    g_gtmain_slider_gear_ratios[1].value = car->gear_ratio[1];
    g_gtmain_slider_gear_ratios[1].min = parts[index].gear_range[1].min;
    max_2nd = parts[index].gear_range[1].max;
    g_gtmain_slider_gear_ratios[2].label = GEAR_LABEL(2, k_gtmain_str_ordinal_3rd);
    g_gtmain_slider_gear_ratios[1].max = max_2nd;
    g_gtmain_slider_gear_ratios[2].value = car->gear_ratio[2];
    g_gtmain_slider_gear_ratios[2].min = parts[index].gear_range[2].min;
    max_3rd = parts[index].gear_range[2].max;
    g_gtmain_slider_gear_ratios[3].label = GEAR_LABEL(3, k_gtmain_str_ordinal_4th);
    g_gtmain_slider_gear_ratios[2].max = max_3rd;
    g_gtmain_slider_gear_ratios[3].value = car->gear_ratio[3];
    g_gtmain_slider_gear_ratios[3].min = parts[index].gear_range[3].min;
    max_4th = parts[index].gear_range[3].max;
    g_gtmain_slider_gear_ratios[4].label = GEAR_LABEL(4, k_gtmain_str_ordinal_5th);
    g_gtmain_slider_gear_ratios[3].max = max_4th;
    g_gtmain_slider_gear_ratios[4].value = car->gear_ratio[4];
    g_gtmain_slider_gear_ratios[4].min = parts[index].gear_range[4].min;
    max_5th = parts[index].gear_range[4].max;
    g_gtmain_slider_gear_ratios[5].label = GEAR_LABEL(5, k_gtmain_str_ordinal_6th);
    g_gtmain_slider_gear_ratios[4].max = max_5th;
    g_gtmain_slider_gear_ratios[5].value = car->gear_ratio[5];
    g_gtmain_slider_gear_ratios[5].min = parts[index].gear_range[5].min;
    max_6th = parts[index].gear_range[5].max;
    g_gtmain_slider_gear_ratios[6].label = GEAR_LABEL(6, k_gtmain_str_ordinal_7th);
    g_gtmain_slider_gear_ratios[5].max = max_6th;
    g_gtmain_slider_gear_ratios[6].value = car->gear_ratio[6];
    g_gtmain_slider_gear_ratios[6].min = parts[index].gear_range[6].min;
    g_gtmain_slider_gear_ratios[6].max = parts[index].gear_range[6].max;
    gears = parts[index].gear_count;
    ((SettingSliderList *)&tune_setting_selection)->count = gears + 1;
    sliders[gears].label = GEAR_LABEL(7, k_gtmain_str_gear_final);
    sliders[gears].value = car->gear_ratio[7];
    sliders[gears].min = parts[index].gear_range[7].min;
    sliders[gears].max = parts[index].gear_range[7].max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#else
#endif

SettingItem g_gtmain_slider_downforce[2] = {
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_front,
#else
        k_gtmain_tune_str_front,
#endif
        200, 600, 200, 258, 0, 0
    },
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_str_setup_rear,
#else
        k_gtmain_tune_str_rear,
#endif
        200, 600, 200, 258, 0, 0
    }
};

void setting_load_downforce(void)
{
    AeroPart *parts;
    unsigned int partOff;
    TuneCar *car;
    unsigned short partId;
    unsigned char front;
    int idx;

    parts = (AeroPart *)car_db_section_ptr(0x1e);
    partOff = k_gtmain_car_part_slot_offsets[15];
    car = (TuneCar *)g_gtmain_tune_car_record_ptr;
    partId = *(unsigned short *)((unsigned char *)car + partOff);
    front = car->downforce_f;
    idx = partId - 1;
    g_gtmain_slider_downforce[0].value = front;
    g_gtmain_slider_downforce[0].min = parts[idx].downforce_f_range.min;
    g_gtmain_slider_downforce[0].max = parts[idx].downforce_f_range.max;
    g_gtmain_slider_downforce[1].value = car->downforce_r;
    g_gtmain_slider_downforce[1].min = parts[idx].downforce_r_range.min;
    g_gtmain_slider_downforce[1].max = parts[idx].downforce_r_range.max;
}

/* Tuning screen: the spring-rate sliders' values stored into the tuned car's setup. */

void setting_save_spring_rate(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->spring_f = g_gtmain_slider_spring_rate[0].value;
    (*car)->spring_r = g_gtmain_slider_spring_rate[1].value;
}

/* Tuning screen: the ride-height sliders' values stored into the tuned car's setup. */

void setting_save_ride_height(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->ride_height_f = g_gtmain_slider_ride_height[0].value;
    (*car)->ride_height_r = g_gtmain_slider_ride_height[1].value;
}

void setting_save_damper(void)
{
    SuspensionPart *parts;
    SuspensionPart *part;
    TuneCar **car;
    unsigned int offset;
    int partId;
    int partOffset;
    int setting;
    int steps;

    parts = (SuspensionPart *)car_db_section_ptr(0x21);
    car = (TuneCar **)&g_gtmain_tune_car_record_ptr;
    offset = k_gtmain_car_part_slot_offsets[18];
    setting = g_gtmain_slider_damper[0].value - 1;
    partId = *(unsigned short *)((unsigned char *)*car + offset);
    (*car)->damper_f_level = setting;
    partOffset = (partId - 1) * (int)sizeof(*part);
    part = (SuspensionPart *)(partOffset + (int)parts);
    steps = part->damper_f_levels;
    (*car)->damper_f.f1_bump = setup_level_to_value(part->damper_f_range[0].min, part->damper_f_range[0].max, setting, steps);
    (*car)->damper_f.f2_bump = setup_level_to_value(part->damper_f_range[2].min, part->damper_f_range[2].max, setting, steps);
    (*car)->damper_f.f1_rev = setup_level_to_value(part->damper_f_range[1].min, part->damper_f_range[1].max, setting, steps);
    (*car)->damper_f.f2_rev = setup_level_to_value(part->damper_f_range[3].min, part->damper_f_range[3].max, setting, steps);
    setting = g_gtmain_slider_damper[1].value - 1;
    (*car)->damper_r_level = setting;
    steps = part->damper_r_levels;
    (*car)->damper_r.f1_bump = setup_level_to_value(part->damper_r_range[0].min, part->damper_r_range[0].max, setting, steps);
    (*car)->damper_r.f2_bump = setup_level_to_value(part->damper_r_range[2].min, part->damper_r_range[2].max, setting, steps);
    (*car)->damper_r.f1_rev = setup_level_to_value(part->damper_r_range[1].min, part->damper_r_range[1].max, setting, steps);
    (*car)->damper_r.f2_rev = setup_level_to_value(part->damper_r_range[3].min, part->damper_r_range[3].max, setting, steps);
}

/* Tuning screen: the camber sliders' values stored into the tuned car's setup. */

void setting_save_camber(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->camber_f = g_gtmain_slider_camber[0].value;
    (*car)->camber_r = g_gtmain_slider_camber[1].value;
}

void setting_save_stabilizer(void)
{
    StabilizerPart *firstTable = (StabilizerPart *)car_db_section_ptr(31);
    StabilizerPart *secondTable = (StabilizerPart *)car_db_section_ptr(32);
    int first = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[16])) - 1;
    int second = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[17])) - 1;

    int setting;
    if (first >= 0) {
        setting = g_gtmain_slider_stabilizer[0].value - 1;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x4b] = setting;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x42] = setup_level_to_value(((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->range.min, ((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->range.max, setting, ((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->levels);
    }
    if (second >= 0) {
        setting = g_gtmain_slider_stabilizer[1].value - 1;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x58] = setting;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x4f] = setup_level_to_value(((StabilizerPart *)(second * sizeof(StabilizerPart) + (unsigned char *)secondTable))->range.min, ((StabilizerPart *)(second * sizeof(StabilizerPart) + (unsigned char *)secondTable))->range.max, setting, ((StabilizerPart *)(second * sizeof(StabilizerPart) + (unsigned char *)secondTable))->levels);
    }
}

typedef struct {
    unsigned char lead_padding[2];
    unsigned char front_min;
    unsigned char front_max;
    unsigned char front_steps;
    unsigned char rear_min;
    unsigned char rear_max;
    unsigned char rear_steps;
    unsigned char tail_padding[20];
} Part11Entry;


void setting_save_brake_balance(void)
{
    Part11Entry *parts;
    Part11Entry *part;
    unsigned char **car;
    unsigned int offset;
    int partIndex;
    int setting;
    int partOffset;

    parts = (Part11Entry *)car_db_section_ptr(17);
    car = (unsigned char **)&g_gtmain_tune_car_record_ptr;
    offset = k_gtmain_car_part_slot_offsets[2];
    partIndex = *(unsigned short *)(*car + offset) - 1;
    setting = g_gtmain_slider_brake_balance[0].value - 1;
    (*car)[0x4a] = setting;
    partOffset = partIndex * (int)sizeof(*part);
    part = (Part11Entry *)(partOffset + (int)parts);
    (*car)[0x40] = setup_level_to_value(part->front_min, part->front_max, setting, part->front_steps);
    setting = g_gtmain_slider_brake_balance[1].value - 1;
    (*car)[0x57] = setting;
    (*car)[0x4d] = setup_level_to_value(part->rear_min, part->rear_max, setting, part->rear_steps);
}

/* Tuning screen: the turbo boost slider's value stored as the tuned car's wastegate setting. */

void setting_save_turbo_boost(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->wastegate = g_gtmain_slider_turbo_boost.value;
    rebuild_player_car_spec();
}
