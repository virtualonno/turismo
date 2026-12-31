#ifndef GT_PARTS_DECLS_H
#define GT_PARTS_DECLS_H

#include "physics/engine_curve.h"
#include "tuning/car_setup.h"
#include "graphics/gt_render.h"
#include "shop/garage_car.h"

struct DbHdr;

extern void build_car_spec_from_parts(CarSpec *dst, TuneCar *settings, struct DbHdr *db);
extern void build_transmission_spec(TransmissionCarSpec *car, Transmission *trans, EngineCurve *eng, int unused);
extern void *k_gtos_exe_chain_stack_top;
extern void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db);
extern unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno);
extern int eval_engine_curve(EngineCurve *c, int x);
extern void parts_mark_car_owned(GarageCar *car);
extern void put_on_part(GarageCar *car);


struct PartLabel;
extern struct PartLabel *k_gtmain_tune_suspension_opt_tables[], *k_gtmain_tune_engine_opt_tables[], *k_gtmain_tune_drivetrain_opt_tables[], *k_gtmain_tune_aspiration_opt_tables[];

#endif
