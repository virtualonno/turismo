#include "car_db.h"
#include "gt_crt.h"
#include "engine_curve.h"

extern char *g_gtmenu_lightweight_eligible_cars[];

enum {
    RACE_FILTER_COUNTRY = 0,
    RACE_FILTER_DRIVETRAIN = 1,
    RACE_FILTER_RACING_CAR = 2,
    RACE_FILTER_LIGHTWEIGHT = 3,
    RACE_FILTER_RACING_MOD = 4
};

int car_matches_race_filter(const unsigned short *car, int field, int value)
{
    int matched = 0;
    const struct CarDbEntry *record;
    char maker;
    int i;
    int flag;
    const char *name;

    record = car_db_get_table(13)->entries;
    record += car[0] & 0xfff;
    switch (field) {
    case RACE_FILTER_COUNTRY:
        maker = record->code[0];
        if (value == 0 && (maker == 't' || maker == 'n' || maker == 'a' ||
                           maker == 'm' || maker == 's' || maker == 'h')) {
            matched = 1;
            break;
        }
        if (value == 1 && (maker == 'c' || maker == 'd')) {
            matched = 1;
            break;
        }
        if (value == 2 && (maker == 'l' || maker == 'v')) {
            matched = 1;
        }
        break;
    case RACE_FILTER_DRIVETRAIN:
        if (value == record->drivetrain) {
            matched = 1;
        }
        break;
    case RACE_FILTER_RACING_MOD:
        flag = car[17];
        if (flag != 0) {
        matched = 1;
        }
        break;
    case RACE_FILTER_RACING_CAR:
        flag = record->flag;
    if (flag != 0) {
            matched = 1;
        }
        break;
    case RACE_FILTER_LIGHTWEIGHT:
        for (i = 0; !matched; i++) {
            name = g_gtmenu_lightweight_eligible_cars[i];
            if (name == 0) {
                break;
            }
            if (strcmp(record->code, name) == 0) {
                matched = 1;
            }
        }
        break;
    }
    return matched;
}

/* A car's torque and power curves from its spec, with the peak of each. */

/* Power is torque times rpm over 716.2, the kgf-m rpm per PS constant. */
typedef struct {
    int power[16];
    int torque[16];
    unsigned short peak_torque;
    char power_peak;
    char torque_peak;
} CarPowerCurve;

static CarPowerCurve *car_calc_power_curve(CarSpec *car, CarPowerCurve *curve, int scale)
{
    int maxPower = 0;
    int maxTorque = 0;
    int i;
    int count = car->curve_points;

    for (i = 0; i < count; i++) {
        curve->torque[i] = car->curve_torque[i] * scale / 100;
        if (maxTorque < curve->torque[i]) {
            maxTorque = curve->torque[i];
            curve->torque_peak = i;
        }
        curve->power[i] = (car->curve_torque[i] * car->curve_rpm[i] * 10) / 7162;
        if (maxPower < curve->power[i]) {
            maxPower = curve->power[i];
            curve->power_peak = i;
        }
    }
    curve->peak_torque = car->curve_torque[curve->torque_peak];
    return curve;
}
