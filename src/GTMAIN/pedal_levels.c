/* Packs the control record's throttle (low nibble) and brake (high nibble)
   into car->f7ae, each 0..15: an analog value's high byte capped at 15, or 15 when digital. */
#include "car_physics.h"

struct CarPedalCtrl {
    unsigned short flags;
    short steer;
    short brake;
    short throttle;
};

void car_set_pedal_levels(CarPhys *car, struct CarPedalCtrl *ctrl)
{
    int value;
    int level;

    car->f7ae = 0;
    if ((ctrl->flags & 2) == 0) {
        if (ctrl->throttle != 0) {
            car->f7ae = 0xf;
        }
    } else {
        value = (unsigned short)ctrl->throttle << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            car->f7ae |= level;
        }
    }
    if ((ctrl->flags & 4) == 0) {
        if (ctrl->brake != 0) {
            car->f7ae |= 0xf0;
        }
    } else {
        value = (unsigned short)ctrl->brake << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            car->f7ae |= level << 4;
        }
    }
}
