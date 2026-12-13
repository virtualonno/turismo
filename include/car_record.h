#ifndef CAR_RECORD_H
#define CAR_RECORD_H

#include "car_setup.h"

/* The 96-byte car record includes the fitted parts and adjustments.
   Special models restrict part replacement to the tire table. */
struct CarParts {
    TuneCar setup;
    unsigned char before_special[95 - sizeof(TuneCar)];
    unsigned char special_model;
};

#endif
