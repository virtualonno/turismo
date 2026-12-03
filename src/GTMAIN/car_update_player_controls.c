#include "car_physics.h"
#include "gtmain_internal.h"

struct CarInputPhysState {
    unsigned char lead_padding[0x10];
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    unsigned short f16;
    unsigned short f18;
    unsigned char before_gear_padding[6];
    unsigned char f20;
};
struct AiAssistConfig {
    unsigned char f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fa;
};
extern struct AiAssistConfig g_gtmain_ai_assist_cfg_table[];
struct CarControllerInput;
void car_apply_abs(void *car);
void car_apply_tcs(void *car);

void car_update_player_controls(struct CarInputPhysState *car, struct CarControllerInput *input, int car_idx)
{
    /* Scratchpad control outputs at PHYS_SCRATCH->ctrl (4-byte stride per car). */
    car_apply_player_input(car, input, (unsigned char *)((int *)0x1f8001fc + car_idx), car_idx);
    car->f12 = car->f10;
    car->f16 = car->f14;
    car->f18 = car->f14;
    if (g_gtmain_ai_assist_cfg_table[car_idx].f6 != 0) {
        car_apply_abs(car);
    }
    if (car->f20 == 0 || g_gtmain_ai_assist_cfg_table[car_idx].f5 != 0) {
        car_apply_tcs(car);
    }
}

/* Caches each car's step delta in the scratchpad: its velocity and yaw rate
 * scaled by its step time. */

void car_cache_step_deltas(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        /* the scratchpad's step delta {x, z, height, yaw} for car i */
        int *delta = ((int (*)[4])0x1f8000b4)[i];
        SCRATCH_STEP_TIME = car->dt;
        delta[0] = (car->vel[0] * SCRATCH_STEP_TIME) / 65536;
        delta[1] = (car->vel[1] * SCRATCH_STEP_TIME) / 65536;
        delta[2] = (car->vel[2] * SCRATCH_STEP_TIME) / 65536;
        delta[3] = (car->yaw_vel * SCRATCH_STEP_TIME) / 65536;
    }
}
