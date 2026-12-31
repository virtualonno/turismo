#ifndef CAR_SPEED_LIMIT_H
#define CAR_SPEED_LIMIT_H

#include "../../src/GTMAIN/gtmain_internal.h"
#include "../../src/GTMAIN/car_physics.h"

extern void car_build_tire_curves(unsigned char *x0, unsigned char *y0,
                  unsigned char *z0, unsigned char *w0, int n,
                  unsigned char *x1, unsigned char *y1,
                  unsigned char *z1, unsigned char *w1, int m,
                  CurveSamples *y, CurveSamples *z, CurveSamples *w,
                  short *axis, short *ys, short *zs, short *ws,
                  short *peak0, short *peak1);
extern void car_init_speed_limit(CarCfg *cfg, int update);
extern void car_set_control_mode(CarPhys *car, int mode);
extern void car_set_physics_mode(CarCfg *cfg, int mode);
extern void car_set_transmission_mode(CarPhys *car, int mode);

#endif
