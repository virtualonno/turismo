#include "car_list.h"
#include "car_setup.h"
#include "garage_car.h"
#include "part_type.h"
#include "put_on_part.h"
void set_part_settings(TuneCar *settings, int table, void *data);

void put_on_part(GarageCar *car)
{
    CarListItem *part;
    unsigned short id;
    unsigned char type;
    int fitted;

    part = g_gtmenu_tune_selected_part_ptr;
    id = part->index;
    type = part->list_type;
    fitted = id + 1;
    switch (type) {
    case PART_BRAKES:
        car->brakes = fitted;
        break;
    case PART_BRAKE_CONTROLLER:
        car->brake_controller = fitted;
        break;
    case PART_CLUTCH:
        car->clutch = fitted;
        break;
    case PART_COMPRESSION:
        car->compression = fitted;
        break;
    case PART_ROM_TUNING:
        car->rom_tuning = fitted;
        break;
    case PART_FLYWHEEL:
        car->flywheel = fitted;
        break;
    case PART_TRANSMISSION:
        car->transmission = fitted;
        break;
    case PART_INTERCOOLER:
        car->intercooler = fitted;
        break;
    case PART_MUFFLER:
        car->muffler = fitted;
        break;
    case PART_DRIVE_SHAFT:
        car->drive_shaft = fitted;
        break;
    case PART_FRONT_STABILIZER:
        car->front_stabilizer = fitted;
        break;
    case PART_REAR_STABILIZER:
        car->rear_stabilizer = fitted;
        break;
    case PART_SUSPENSION:
        car->suspension = fitted;
        break;
    case PART_TIRES:
        car->tires = fitted;
        break;
    case PART_NA_TUNING:
        car->na_tuning = fitted;
        if (car->turbine != 0) {
            car->turbine = 0;
        }
        break;
    case PART_TURBINE:
        car->turbine = fitted;
        if (car->na_tuning != 0) {
            car->na_tuning = 0;
        }
        break;
    }
    set_part_settings(car, type, g_gtmenu_tune_selected_part_ptr->entry.part);
}
