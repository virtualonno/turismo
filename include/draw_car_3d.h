#ifndef DRAW_CAR_3D_H
#define DRAW_CAR_3D_H

#include "car_model_render.h"

extern int draw_car_body_3d(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod);
extern void draw_car_wheels_3d(CarBodyRenderCtx *ctx, WheelSpec *spec, int bank_in, int steer, int spin);

#endif
