#include "car_physics.h"
#include "gtmain_internal.h"

static void init_ai_car_engine(CarSlot *car)
{
    struct EngineSampleBank **banks = g_gtmain_car_engine_inst_ptrs;
    struct EngineSoundState *eng0 = &car->engine[0];
    struct EngineSoundState *eng1 = &car->engine[1];

    engine_sound_init(eng0, banks[0], 0, 0);
    engine_reverb_on(eng0);
    engine_sound_stop(eng0);
    engine_sound_init(eng1, banks[2], 0, 0);
    engine_reverb_on(eng1);
}

void init_car_engines(void)
{
    for_each_car((void (*)(CarSlot *))init_player1_engine, (void (*)(CarSlot *))init_player2_engine, init_ai_car_engine);
}
