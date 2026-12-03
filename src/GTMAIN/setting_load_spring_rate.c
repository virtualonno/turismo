#include "car_setup.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "setting_slider.h"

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

asm("\t.globl g_gtmain_slider_spring_rate_front_val\ng_gtmain_slider_spring_rate_front_val = g_gtmain_slider_spring_rate + 8\n"
    "\t.globl g_gtmain_slider_spring_rate_rear_val\ng_gtmain_slider_spring_rate_rear_val = g_gtmain_slider_spring_rate + 24\n");

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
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

asm("\t.globl g_gtmain_slider_ride_height_front_val\ng_gtmain_slider_ride_height_front_val = g_gtmain_slider_ride_height + 8\n"
    "\t.globl g_gtmain_slider_ride_height_rear_val\ng_gtmain_slider_ride_height_rear_val = g_gtmain_slider_ride_height + 24\n");

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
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

asm("\t.globl g_gtmain_slider_damper_front_val\ng_gtmain_slider_damper_front_val = g_gtmain_slider_damper + 8\n"
    "\t.globl g_gtmain_slider_damper_rear_val\ng_gtmain_slider_damper_rear_val = g_gtmain_slider_damper + 24\n");

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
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

asm("\t.globl g_gtmain_slider_camber_front_val\ng_gtmain_slider_camber_front_val = g_gtmain_slider_camber + 8\n"
    "\t.globl g_gtmain_slider_camber_rear_val\ng_gtmain_slider_camber_rear_val = g_gtmain_slider_camber + 24\n");

extern int g_gtmain_slider_stabilizer_front_min;
extern int g_gtmain_slider_stabilizer_front_max;
extern int g_gtmain_slider_stabilizer_rear_min;
extern int g_gtmain_slider_stabilizer_rear_max;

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
    *(short *)&g_gtmain_slider_stabilizer_front_val = value + 1;
    *(short *)&g_gtmain_slider_stabilizer_front_min = enabled;
    *(short *)&g_gtmain_slider_stabilizer_front_max = max;
    if (rearIndex >= 0) {
        value = ((TuneCar *)g_gtmain_tune_car_record_ptr)->stabilizer_r_level;
        max = rearParts[rearIndex].levels;
        enabled = 1;
    } else {
        value = -1;
        enabled = 0;
        max = 0;
    }
    *(short *)&g_gtmain_slider_stabilizer_rear_val = value + 1;
    *(short *)&g_gtmain_slider_stabilizer_rear_min = enabled;
    *(short *)&g_gtmain_slider_stabilizer_rear_max = max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[], g_gtmain_str_setup_rear[];
#define DAMPER_FRONT g_gtmain_str_setup_front
#define DAMPER_REAR g_gtmain_str_setup_rear
#else
extern char k_gtmain_tune_str_front[], k_gtmain_tune_str_rear[];
#define DAMPER_FRONT k_gtmain_tune_str_front
#define DAMPER_REAR k_gtmain_tune_str_rear
#endif
SettingItem g_gtmain_slider_stabilizer[2] = {
    { DAMPER_FRONT, 200, 600, 200, 0x5100, 0, 0 },
    { DAMPER_REAR, 200, 600, 200, 0x5100, 0, 0 },
};
asm("\t.globl g_gtmain_slider_stabilizer_front_min\ng_gtmain_slider_stabilizer_front_min = g_gtmain_slider_stabilizer + 4\n"
    "\t.globl g_gtmain_slider_stabilizer_front_max\ng_gtmain_slider_stabilizer_front_max = g_gtmain_slider_stabilizer + 6\n"
    "\t.globl g_gtmain_slider_stabilizer_front_val\ng_gtmain_slider_stabilizer_front_val = g_gtmain_slider_stabilizer + 8\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_min\ng_gtmain_slider_stabilizer_rear_min = g_gtmain_slider_stabilizer + 20\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_max\ng_gtmain_slider_stabilizer_rear_max = g_gtmain_slider_stabilizer + 22\n"
    "\t.globl g_gtmain_slider_stabilizer_rear_val\ng_gtmain_slider_stabilizer_rear_val = g_gtmain_slider_stabilizer + 24\n");

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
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

asm("\t.globl g_gtmain_slider_turbo_boost_val\ng_gtmain_slider_turbo_boost_val = g_gtmain_slider_turbo_boost + 8\n");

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
    ((SettingSliderList *)&g_gtmain_active_slider_menu)->count = gears + 1;
    sliders[gears].label = GEAR_LABEL(7, k_gtmain_str_gear_final);
    sliders[gears].value = car->gear_ratio[7];
    sliders[gears].min = parts[index].gear_range[7].min;
    sliders[gears].max = parts[index].gear_range[7].max;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_setup_front[];
extern char g_gtmain_str_setup_rear[];
#else
extern char k_gtmain_tune_str_front[];
extern char k_gtmain_tune_str_rear[];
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

asm("\t.globl g_gtmain_slider_downforce_front_val\ng_gtmain_slider_downforce_front_val = g_gtmain_slider_downforce + 8\n"
    "\t.globl g_gtmain_slider_downforce_rear_val\ng_gtmain_slider_downforce_rear_val = g_gtmain_slider_downforce + 24\n");

/* Tuning screen: the spring-rate sliders' values stored into the tuned car's setup. */

extern short g_gtmain_slider_spring_rate_front_val;
extern short g_gtmain_slider_spring_rate_rear_val;

void setting_save_spring_rate(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->spring_f = g_gtmain_slider_spring_rate_front_val;
    (*car)->spring_r = g_gtmain_slider_spring_rate_rear_val;
}

/* Tuning screen: the ride-height sliders' values stored into the tuned car's setup. */

extern short g_gtmain_slider_ride_height_front_val;
extern short g_gtmain_slider_ride_height_rear_val;

void setting_save_ride_height(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->ride_height_f = g_gtmain_slider_ride_height_front_val;
    (*car)->ride_height_r = g_gtmain_slider_ride_height_rear_val;
}

extern int g_gtmain_slider_damper_front_val;
extern int g_gtmain_slider_damper_rear_val;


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
    setting = *(short *)&g_gtmain_slider_damper_front_val - 1;
    partId = *(unsigned short *)((unsigned char *)*car + offset);
    (*car)->damper_f_level = setting;
    partOffset = (partId - 1) * (int)sizeof(*part);
    part = (SuspensionPart *)(partOffset + (int)parts);
    steps = part->damper_f_levels;
    (*car)->damper_f.f1_bump = setup_level_to_value(part->damper_f_range[0].min, part->damper_f_range[0].max, setting, steps);
    (*car)->damper_f.f2_bump = setup_level_to_value(part->damper_f_range[2].min, part->damper_f_range[2].max, setting, steps);
    (*car)->damper_f.f1_rev = setup_level_to_value(part->damper_f_range[1].min, part->damper_f_range[1].max, setting, steps);
    (*car)->damper_f.f2_rev = setup_level_to_value(part->damper_f_range[3].min, part->damper_f_range[3].max, setting, steps);
    setting = *(short *)&g_gtmain_slider_damper_rear_val - 1;
    (*car)->damper_r_level = setting;
    steps = part->damper_r_levels;
    (*car)->damper_r.f1_bump = setup_level_to_value(part->damper_r_range[0].min, part->damper_r_range[0].max, setting, steps);
    (*car)->damper_r.f2_bump = setup_level_to_value(part->damper_r_range[2].min, part->damper_r_range[2].max, setting, steps);
    (*car)->damper_r.f1_rev = setup_level_to_value(part->damper_r_range[1].min, part->damper_r_range[1].max, setting, steps);
    (*car)->damper_r.f2_rev = setup_level_to_value(part->damper_r_range[3].min, part->damper_r_range[3].max, setting, steps);
}

/* Tuning screen: the camber sliders' values stored into the tuned car's setup. */

extern short g_gtmain_slider_camber_front_val;
extern short g_gtmain_slider_camber_rear_val;

void setting_save_camber(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->camber_f = g_gtmain_slider_camber_front_val;
    (*car)->camber_r = g_gtmain_slider_camber_rear_val;
}

void setting_save_stabilizer(void)
{
    StabilizerPart *firstTable = (StabilizerPart *)car_db_section_ptr(31);
    StabilizerPart *secondTable = (StabilizerPart *)car_db_section_ptr(32);
    int first = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[16])) - 1;
    int second = *(unsigned short *)((*(unsigned char **)&g_gtmain_tune_car_record_ptr) + (k_gtmain_car_part_slot_offsets[17])) - 1;

    int setting;
    if (first >= 0) {
        setting = (*(short *)&g_gtmain_slider_stabilizer_front_val) - 1;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x4b] = setting;
        (*(unsigned char **)&g_gtmain_tune_car_record_ptr)[0x42] = setup_level_to_value(((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->range.min, ((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->range.max, setting, ((StabilizerPart *)(first * sizeof(StabilizerPart) + (unsigned char *)firstTable))->levels);
    }
    if (second >= 0) {
        setting = (*(short *)&g_gtmain_slider_stabilizer_rear_val) - 1;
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


extern SettingItem g_gtmain_slider_brake_balance[2];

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

extern short g_gtmain_slider_turbo_boost_val;

void setting_save_turbo_boost(void)
{
    TuneCar **car = (TuneCar **)&g_gtmain_tune_car_record_ptr;

    (*car)->wastegate = g_gtmain_slider_turbo_boost_val;
    rebuild_player_car_spec();
}
