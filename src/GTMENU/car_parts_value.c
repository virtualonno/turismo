/* Sums the shop prices of all tuning parts fitted to a garage car. */
#include "carinf_db.h"
#include "garage_car.h"
#include "part_type.h"

int car_db_get_table(int idx);

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_TAIL_VAR int tail[2]
#else
#define PART_TAIL_VAR int tail[3]
#endif

typedef struct { int before_price[4]; int price; int tail[3]; } RacingModPartRow;
typedef struct { int before_price[5]; int price; int tail[2]; } EngineStepPartRow;
typedef struct { int before_price[2]; int price; int tail[3]; } BrakePartRow;
typedef struct { int before_price[4]; int price; int tail[2]; } BrakeControllerPartRow;
typedef struct { int before_price[3]; int price; PART_TAIL_VAR; } ClutchPartRow;
typedef struct { int before_price[5]; int price; PART_TAIL_VAR; } EngineAuxPartRow;
typedef struct { int before_price[2]; int price; PART_TAIL_VAR; } CompactPartRow;
typedef struct { int before_price[14]; int price; PART_TAIL_VAR; } TransmissionPartRow;
typedef struct { int before_price[1]; int price; int tail[3]; } WeightReductionPartRow;
typedef struct { int before_price[6]; int price; PART_TAIL_VAR; } MufflerPartRow;
typedef struct { int before_price[5]; int price; int tail[3]; } NaTuningPartRow;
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
