/* Fitted parts' settings: the values a part row gives a car, with the step each
   takes between the row's bounds. */
#include "car_setup.h"
#include "gt_crt.h"


static int value_step(int min_val, int max_val, int value, int steps)
{
    max_val -= min_val;
    value -= min_val;
    if (max_val == 0) {
        return 0;
    }
    value = (value * (steps - 1)) / max_val;
    if (value < 0) {
        value = 0;
    }
    if (value >= steps) {
        value = steps - 1;
    }
    return value;
}

/* Copies a fitted part's setting values from its table row into a car's settings,
   with the step each value takes between the row's lower and upper bounds. */
void set_part_settings(TuneCar *settings, int table, void *data)
{
    switch (table) {
    case PART_TABLE_BRAKE_CTRL:
        {
            BrakePart *part = (BrakePart *)data;
            settings->brake_f = part->brake_f;
            settings->brake_f_level = value_step(part->brake_f_range.min, part->brake_f_range.max, part->brake_f, part->brake_f_levels);
            settings->brake_r = part->brake_r;
            settings->brake_r_level = value_step(part->brake_r_range.min, part->brake_r_range.max, part->brake_r, part->brake_r_levels);
        }
        break;
    case PART_TABLE_GEARBOX:
        {
            GearPart *part = (GearPart *)data;
            crt_memcpy(settings->gear_ratio, part->gear_ratio, sizeof(settings->gear_ratio));
        }
        break;
    case PART_TABLE_RACING_MOD:
        {
            AeroPart *part = (AeroPart *)data;
            settings->downforce_f = part->downforce_f;
            settings->downforce_r = part->downforce_r;
        }
        break;
    case PART_TABLE_STABILIZER_F:
        {
            StabilizerPart *part = (StabilizerPart *)data;
            settings->stabilizer_f = part->stabilizer;
            settings->stabilizer_f_level = value_step(part->range.min, part->range.max, part->stabilizer, part->levels);
        }
        break;
    case PART_TABLE_STABILIZER_R:
        {
            StabilizerPart *part = (StabilizerPart *)data;
            settings->stabilizer_r = part->stabilizer;
            settings->stabilizer_r_level = value_step(part->range.min, part->range.max, part->stabilizer, part->levels);
        }
        break;
    case PART_TABLE_SUSPENSION:
        {
            SuspensionPart *part = (SuspensionPart *)data;
            settings->ride_height_f = part->ride_height_f;
            settings->spring_f = part->spring_f;
            settings->camber_f = part->camber_f;
            settings->damper_f.f1_bump = part->damper_f.f1_bump;
            settings->damper_f.f1_rev = part->damper_f.f1_rev;
            settings->damper_f.f2_bump = part->damper_f.f2_bump;
            settings->damper_f.f2_rev = part->damper_f.f2_rev;
            settings->damper_f_level = value_step(part->damper_f_range[0].min, part->damper_f_range[0].max, part->damper_f.f1_bump, part->damper_f_levels);
            settings->ride_height_r = part->ride_height_r;
            settings->spring_r = part->spring_r;
            settings->camber_r = part->camber_r;
            settings->damper_r.f1_bump = part->damper_r.f1_bump;
            settings->damper_r.f1_rev = part->damper_r.f1_rev;
            settings->damper_r.f2_bump = part->damper_r.f2_bump;
            settings->damper_r.f2_rev = part->damper_r.f2_rev;
            settings->damper_r_level = value_step(part->damper_r_range[0].min, part->damper_r_range[0].max, part->damper_r.f1_bump, part->damper_r_levels);
        }
        break;
    case PART_TABLE_TURBO:
        {
            TurboPart *part = (TurboPart *)data;
            settings->wastegate = part->wastegate;
        }
        break;
    }
}
