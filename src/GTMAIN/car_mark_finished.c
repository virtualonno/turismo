#include "car_physics.h"
int car_set_drive_mode(void *car, int mode);

typedef struct {
    unsigned char pad_000[0x6a0];
    unsigned char state;
    unsigned char pad_6a1[3];
    short ai_corner_grip_scale;
    unsigned char pad_6a6[0x102];
    unsigned char finished;
} Car;

void car_mark_finished(Car *car)
{
    if (car->finished == 0) {
        unsigned char state = car->state;
        car->finished = 1;
        if (state == DRIVE_PIT_IN || state == DRIVE_PIT_STOP) {
            return;
        }
        if (car->state == DRIVE_PIT_OUT) {
            return;
        }
    }
    car_set_drive_mode(car, DRIVE_FINISHED);
    car->ai_corner_grip_scale /= 2;
}
