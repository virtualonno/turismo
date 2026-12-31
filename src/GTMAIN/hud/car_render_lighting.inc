/* Resets the car render output's fixed lighting values before the cars are drawn. */
#include "../gtmain_internal.h"
#include "car/car_model_render.h"

void reset_car_render_lighting(CarBodyRenderCtx *out)
{
    out->env_shift = 6;
    out->env_clut_tp = 0x267fd3;
    out->gte_off_x = 0x40;
    out->gte_off_y = 0x40;
}
