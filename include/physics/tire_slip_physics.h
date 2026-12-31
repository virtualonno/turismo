#ifndef TIRE_SLIP_PHYSICS_H
#define TIRE_SLIP_PHYSICS_H

#include "../../src/GTMAIN/car_physics.h"

struct DynoCurve;
extern int car_find_peak_slip_angle(CarCfg *cfg);
extern int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve);
extern int g_gtmain_abs_front_base_scale_q12;
extern int g_gtmain_abs_rear_base_scale_q12;
extern int g_gtmain_ai_rank_pace_table[7];
extern int g_gtmain_air_density_q12;
extern unsigned short g_gtmain_oval_frame_axis_x[4];
extern unsigned short g_gtmain_oval_frame_axis_y[4];
extern int g_gtmain_oval_frame_origin[3];
extern int g_gtmain_slipstream_min_drag_q12;
extern int g_gtmain_steer_damper_gain_q12;
extern int g_gtmain_steer_return_gain_q12;
extern int g_gtmain_steer_spring_gain_q12;
extern int g_gtmain_tcs_base_scale_q12;
extern int g_gtmain_tcs_slip_gain_q12;
extern short surface_ripple_scale[8];
extern void update_car_wheel_loads(CarSlot *cars, int count);

#endif
