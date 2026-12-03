/* Price lookup for a selected tuning part. */
#include "car_list.h"
#include "part_type.h"

typedef union {
    struct {
        unsigned char before_price[0x04];
        int price;
    } weight_reduction;
    struct {
        unsigned char before_price[0x08];
        int price;
    } compact;
    struct {
        unsigned char before_price[0x0c];
        int price;
    } clutch;
    struct {
        unsigned char before_price[0x10];
        int price;
    } racemod_or_brake_ctrl;
    struct {
        unsigned char before_price[0x14];
        int price;
    } engine_tune;
    struct {
        unsigned char before_price[0x18];
        int price;
    } muffler;
    struct {
        unsigned char before_price[0x2c];
        int price;
    } turbine;
    struct {
        unsigned char before_price[0x38];
        int price;
    } transmission;
    struct {
        unsigned char before_price[0x3c];
        int price;
    } suspension;
} PartPriceRow;

int part_get_price(const CarListItem *item)
{
    int price = 0;

    switch (item->list_type) {
    case PART_BRAKE_CONTROLLER:
    case PART_RACING_MODIFICATION:
        price = ((const PartPriceRow *)item->entry.part)->racemod_or_brake_ctrl.price;
        break;
    case PART_SUSPENSION:
        price = ((const PartPriceRow *)item->entry.part)->suspension.price;
        break;
    case PART_TRANSMISSION:
        price = ((const PartPriceRow *)item->entry.part)->transmission.price;
        break;
    case PART_CLUTCH:
        price = ((const PartPriceRow *)item->entry.part)->clutch.price;
        break;
    case PART_MUFFLER:
        price = ((const PartPriceRow *)item->entry.part)->muffler.price;
        break;
    case PART_TURBINE:
        price = ((const PartPriceRow *)item->entry.part)->turbine.price;
        break;
    case PART_WEIGHT_REDUCTION:
        price = ((const PartPriceRow *)item->entry.part)->weight_reduction.price;
        break;
    case PART_ENGINE_BALANCE:
    case PART_ROM_TUNING:
    case PART_DISPLACEMENT_INCREASE:
    case PART_INTERCOOLER:
    case PART_NA_TUNING:
    case PART_PORT_POLISH:
        price = ((const PartPriceRow *)item->entry.part)->engine_tune.price;
        break;
    case PART_BRAKES:
    case PART_FLYWHEEL:
    case PART_DRIVE_SHAFT:
    case PART_FRONT_STABILIZER:
    case PART_REAR_STABILIZER:
    case PART_TIRES:
        price = ((const PartPriceRow *)item->entry.part)->compact.price;
        break;
    }
    return price;
}
