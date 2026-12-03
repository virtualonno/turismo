#include "garage_car.h"
#include "part_type.h"
#include "gtmenu_internal.h"
/* Marks every part fitted to a garage car as owned in the parts inventory. */


void parts_mark_car_owned(GarageCar *car)
{
    char *owned;

    owned = g_gtmenu_owned_parts_bitfield;
    if (car->racing_modification != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_RACING_MODIFICATION);
        id = car->racing_modification - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->engine_balance != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_ENGINE_BALANCE);
        id = car->engine_balance - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->brakes != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_BRAKES);
        id = car->brakes - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->brake_controller != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_BRAKE_CONTROLLER);
        id = car->brake_controller - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->clutch != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_CLUTCH);
        id = car->clutch - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->rom_tuning != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_ROM_TUNING);
        id = car->rom_tuning - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->displacement_increase != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_DISPLACEMENT_INCREASE);
        id = car->displacement_increase - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->flywheel != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_FLYWHEEL);
        id = car->flywheel - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->transmission != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_TRANSMISSION);
        id = car->transmission - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->intercooler != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_INTERCOOLER);
        id = car->intercooler - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->weight_reduction != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_WEIGHT_REDUCTION);
        id = car->weight_reduction - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->muffler != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_MUFFLER);
        id = car->muffler - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->na_tuning != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_NA_TUNING);
        id = car->na_tuning - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->port_polish != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_PORT_POLISH);
        id = car->port_polish - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->drive_shaft != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_DRIVE_SHAFT);
        id = car->drive_shaft - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->turbine != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_TURBINE);
        id = car->turbine - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->front_stabilizer != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_FRONT_STABILIZER);
        id = car->front_stabilizer - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->rear_stabilizer != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_REAR_STABILIZER);
        id = car->rear_stabilizer - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->suspension != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_SUSPENSION);
        id = car->suspension - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
    if (car->tires != 0) {
        unsigned char *bits;
        int id;

        bits = (unsigned char *)car_part_slot_ptr(owned, PART_TIRES);
        id = car->tires - 1;
        bits[id >> 3] |= 1 << (id & 7);
    }
}


int parts_sync_special_car(int car_entry)
{
    int is_special;

    if (is_special_race_car(car_entry) != 0) {
        parts_mark_car_owned(car_entry);
        is_special = 1;
    } else {
        is_special = 0;
    }
    return is_special;
}
