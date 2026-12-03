#include "car_physics.h"
#include "gtmain_internal.h"


static void init_ai_car_engine(CarSlot *car)
{
    struct EngineInitBank **banks = g_gtmain_car_engine_inst_ptrs;
    struct EngineInitState *eng0 = &car->engine[0];
    struct EngineInitState *eng1 = &car->engine[1];

    engine_sound_init(eng0, banks[0], 0, 0);
    engine_reverb_on(eng0);
    engine_sound_stop((struct EngineStopState *)eng0);
    engine_sound_init(eng1, banks[2], 0, 0);
    engine_reverb_on(eng1);
}

void for_each_car(void (*player1)(struct Car *), void (*player2)(struct Car *), void (*other)(struct Car *));

void init_car_engines(void)
{
    for_each_car(init_player1_engine, init_player2_engine, init_ai_car_engine);
}
