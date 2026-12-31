#ifndef CAR_RECORD_H
#define CAR_RECORD_H

#include "tuning/car_setup.h"

/* The arcade selection fills these three bytes before the grid reads them. */
struct DrivingOptions {
    unsigned char control_mode;
    unsigned char transmission_mode;
    unsigned char physics_mode;
};

/* The 96-byte car record includes the fitted parts and adjustments.
   Special models restrict part replacement to the tire table. */
struct CarParts {
    TuneCar setup;
    unsigned short odometer;
    struct DrivingOptions driving;
    unsigned char special_model;
};

#endif
