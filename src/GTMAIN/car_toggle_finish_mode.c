#include "car_physics.h"
int car_set_drive_mode(void *car, int mode);

typedef struct {
    unsigned char pad_000[0x6a0];
    unsigned char state;
} Car;

static void car_toggle_finish_mode(Car *car)
{
    if (car->state != DRIVE_FINISHED) {
        car_set_drive_mode(car, DRIVE_FINISHED);
    } else {
        car_set_drive_mode(car, DRIVE_RACE);
    }
}
