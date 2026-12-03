#include "car_db.h"
#include "carinf_db.h"
#include "engine_curve.h"
#include "garage_car.h"
#include "gt_crt.h"
#include "part_type.h"
#include "gtmenu_internal.h"

/* Tuning-part check for race entry. A zero part index means no part is fitted. */

int car_has_fitted_parts(int car)
{
    int fitted = 1;
    const unsigned short *words = (const unsigned short *)car;

    if (words[0x11] == 0 &&
        words[0x02] == 0 &&
        words[0x03] == 0 &&
        words[0x04] == 0 &&
        words[0x05] == 0 &&
        words[0x07] == 0 &&
        words[0x08] == 0 &&
        words[0x09] == 0 &&
        words[0x0a] == 0 &&
        words[0x0b] == 0 &&
        words[0x0c] == 0 &&
        words[0x0d] == 0 &&
        words[0x0e] == 0 &&
        words[0x0f] == 0 &&
        words[0x10] == 0 &&
        words[0x16] == 0 &&
        words[0x12] == 0 &&
        words[0x13] == 0 &&
        words[0x14] == 0) {
        fitted = words[0x15] != 0;
    }
    return fitted;
}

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
    const CarDbEntry *record;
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

/* Sums the shop prices of all tuning parts fitted to a garage car. */

struct CarDb;
struct CarDb *car_db_get_table(int idx);

typedef struct { int before_price[3]; int price; PART_TAIL_VAR; } ClutchPartRow;
typedef struct { int before_price[5]; int price; PART_TAIL_VAR; } EngineAuxPartRow;
typedef struct { int before_price[14]; int price; PART_TAIL_VAR; } TransmissionPartRow;
typedef struct { int before_price[6]; int price; PART_TAIL_VAR; } MufflerPartRow;
typedef struct { int before_price[11]; int price; PART_TAIL_VAR; } TurbinePartRow;
typedef struct { int before_price[15]; int price; PART_TAIL_VAR; } SuspensionPartRow;

#define PART_TABLE_ROWS(type, table_id) ((const type *)((CarinfTable *)car_db_get_table(table_id) + 1))

int car_fitted_parts_value(GarageCar *car)
{
    int total;

    total = 0;
    if (car->racing_modification != 0) {
        const RacingModPartRow *p = PART_TABLE_ROWS(RacingModPartRow, PART_RACING_MODIFICATION);
        p += car->racing_modification - 1;
        total += p->price;
    }
    if (car->engine_balance != 0) {
        const EngineStepPartRow *p = PART_TABLE_ROWS(EngineStepPartRow, PART_ENGINE_BALANCE);
        p += car->engine_balance - 1;
        total += p->price;
    }
    if (car->brakes != 0) {
        const BrakePartRow *p = PART_TABLE_ROWS(BrakePartRow, PART_BRAKES);
        p += car->brakes - 1;
        total += p->price;
    }
    if (car->brake_controller != 0) {
        const BrakeControllerPartRow *p = PART_TABLE_ROWS(BrakeControllerPartRow, PART_BRAKE_CONTROLLER);
        p += car->brake_controller - 1;
        total += p->price;
    }
    if (car->clutch != 0) {
        const ClutchPartRow *p = PART_TABLE_ROWS(ClutchPartRow, PART_CLUTCH);
        p += car->clutch - 1;
        total += p->price;
    }
    if (car->rom_tuning != 0) {
        const EngineAuxPartRow *p = PART_TABLE_ROWS(EngineAuxPartRow, PART_ROM_TUNING);
        p += car->rom_tuning - 1;
        total += p->price;
    }
    if (car->displacement_increase != 0) {
        const EngineStepPartRow *p = PART_TABLE_ROWS(EngineStepPartRow, PART_DISPLACEMENT_INCREASE);
        p += car->displacement_increase - 1;
        total += p->price;
    }
    if (car->flywheel != 0) {
        const CompactPartRow *p = PART_TABLE_ROWS(CompactPartRow, PART_FLYWHEEL);
        p += car->flywheel - 1;
        total += p->price;
    }
    if (car->transmission != 0) {
        const TransmissionPartRow *p = PART_TABLE_ROWS(TransmissionPartRow, PART_TRANSMISSION);
        p += car->transmission - 1;
        total += p->price;
    }
    if (car->intercooler != 0) {
        const EngineAuxPartRow *p = PART_TABLE_ROWS(EngineAuxPartRow, PART_INTERCOOLER);
        p += car->intercooler - 1;
        total += p->price;
    }
    if (car->weight_reduction != 0) {
        const WeightReductionPartRow *p = PART_TABLE_ROWS(WeightReductionPartRow, PART_WEIGHT_REDUCTION);
        p += car->weight_reduction - 1;
        total += p->price;
    }
    if (car->muffler != 0) {
        const MufflerPartRow *p = PART_TABLE_ROWS(MufflerPartRow, PART_MUFFLER);
        p += car->muffler - 1;
        total += p->price;
    }
    if (car->na_tuning != 0) {
        const NaTuningPartRow *p = PART_TABLE_ROWS(NaTuningPartRow, PART_NA_TUNING);
        p += car->na_tuning - 1;
        total += p->price;
    }
    if (car->port_polish != 0) {
        const EngineStepPartRow *p = PART_TABLE_ROWS(EngineStepPartRow, PART_PORT_POLISH);
        p += car->port_polish - 1;
        total += p->price;
    }
    if (car->drive_shaft != 0) {
        const CompactPartRow *p = PART_TABLE_ROWS(CompactPartRow, PART_DRIVE_SHAFT);
        p += car->drive_shaft - 1;
        total += p->price;
    }
    if (car->turbine != 0) {
        const TurbinePartRow *p = PART_TABLE_ROWS(TurbinePartRow, PART_TURBINE);
        p += car->turbine - 1;
        total += p->price;
    }
    if (car->front_stabilizer != 0) {
        const CompactPartRow *p = PART_TABLE_ROWS(CompactPartRow, PART_FRONT_STABILIZER);
        p += car->front_stabilizer - 1;
        total += p->price;
    }
    if (car->rear_stabilizer != 0) {
        const CompactPartRow *p = PART_TABLE_ROWS(CompactPartRow, PART_REAR_STABILIZER);
        p += car->rear_stabilizer - 1;
        total += p->price;
    }
    if (car->suspension != 0) {
        const SuspensionPartRow *p = PART_TABLE_ROWS(SuspensionPartRow, PART_SUSPENSION);
        p += car->suspension - 1;
        total += p->price;
    }
    if (car->tires != 0) {
        const CompactPartRow *p = PART_TABLE_ROWS(CompactPartRow, PART_TIRES);
        p += car->tires - 1;
        total += p->price;
    }
    return total;
}
#undef PART_TABLE_ROWS

/* Marks every part installed on a car bought at the trade screen as owned. */

/* A garage car record holds one unsigned short per PartType from
   PART_ENGINE_BALANCE, starting at byte 4: the installed part's id + 1, or 0. */
#define CAR_PART(car, type) ((unsigned short *)(car))[2 + (type) - PART_ENGINE_BALANCE]

#define MARK_OWNED(car, owned, type)                                        \
    if (CAR_PART(car, type) != 0) {                                         \
        unsigned char *bits = (unsigned char *)car_part_slot_ptr(owned, type); \
        int id = CAR_PART(car, type) - 1;                                   \
        bits[id >> 3] |= 1 << (id & 7);                                     \
    }

void parts_mark_traded_owned(void *car)
{
    char *owned = g_gtmenu_owned_parts_bitfield;

    MARK_OWNED(car, owned, PART_RACING_MODIFICATION)
    MARK_OWNED(car, owned, PART_ENGINE_BALANCE)
    MARK_OWNED(car, owned, PART_BRAKES)
    MARK_OWNED(car, owned, PART_CLUTCH)
    MARK_OWNED(car, owned, PART_ROM_TUNING)
    MARK_OWNED(car, owned, PART_DISPLACEMENT_INCREASE)
    MARK_OWNED(car, owned, PART_FLYWHEEL)
    MARK_OWNED(car, owned, PART_TRANSMISSION)
    MARK_OWNED(car, owned, PART_INTERCOOLER)
    MARK_OWNED(car, owned, PART_WEIGHT_REDUCTION)
    MARK_OWNED(car, owned, PART_MUFFLER)
    MARK_OWNED(car, owned, PART_NA_TUNING)
    MARK_OWNED(car, owned, PART_PORT_POLISH)
    MARK_OWNED(car, owned, PART_DRIVE_SHAFT)
    MARK_OWNED(car, owned, PART_TURBINE)
    MARK_OWNED(car, owned, PART_FRONT_STABILIZER)
    MARK_OWNED(car, owned, PART_REAR_STABILIZER)
    MARK_OWNED(car, owned, PART_SUSPENSION)
    MARK_OWNED(car, owned, PART_TIRES)
}
#undef CAR_PART
#undef MARK_OWNED

int car_matches_maker(unsigned short *car, int manufacturer)
{
    CarDbEntry *entries;
    char code;

    entries = car_db_get_table(13)->entries;
    code = entries[*car & 0xfff].code[0];
    if (code == 't' && manufacturer == 1)
        return 1;
    if ((code == 'n' && manufacturer == 2) ||
        (code == 'a' && manufacturer == 3) ||
        (code == 'm' && manufacturer == 5) ||
        (code == 'h' && manufacturer == 6) ||
        (code == 's' && manufacturer == 4) ||
        (code == 'l' && manufacturer == 7) ||
        (code == 'd' && manufacturer == 10) ||
        (code == 'v' && manufacturer == 9) ||
        (code == 'c' && manufacturer == 8))
        return 1;
    return 0;
}
