#include "car_physics.h"
#include "gtmain_internal.h"

void engine_reverb_on(struct EngineInitState *eng)
{
    voice_set_reverb(&eng->ch[0].handle, 1);
    voice_set_reverb(&eng->ch[1].handle, 1);
}

extern struct EngineInitBank *g_gtmain_car_engine_inst_ptr_1[];

void init_car_engine(CarSlot *car, int bank)
{
    struct EngineInitState *eng0;
    struct EngineInitBank *inst;
    struct EngineInitState *eng1;
    /* preserves original 8-byte stack frame padding */
    int unused[2];

    eng0 = &car->engine[0];
    inst = g_gtmain_car_engine_inst_ptrs[bank];
    eng1 = &car->engine[1];
    engine_sound_init(eng0, inst, 0, 0);
    engine_reverb_on(eng0);
    engine_sound_init(eng1, g_gtmain_car_engine_inst_ptr_1[bank], 0, 0);
    engine_reverb_on(eng1);
}


void init_player1_engine(CarSlot *car)
{
    init_car_engine(car, 0);
}


void init_player2_engine(CarSlot *car)
{
    init_car_engine(car, 2);
}
