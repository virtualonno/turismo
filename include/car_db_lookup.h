#ifndef CAR_DB_LOOKUP_H
#define CAR_DB_LOOKUP_H

#include "engine_curve.h"

extern void *copy_car_base_spec(CarSpec *dst, const void *src);
extern unsigned int k_gtmain_part_cmd_adjustment[7];
extern unsigned int k_gtmain_part_cmd_brakes[4];
extern unsigned int k_gtmain_part_cmd_clutch[7];
extern unsigned int k_gtmain_part_cmd_driveshaft[4];
extern unsigned int k_gtmain_part_cmd_flywheel[5];
extern unsigned int k_gtmain_part_cmd_gearbox[2];
extern unsigned int k_gtmain_part_cmd_lightweight[2];
extern unsigned int k_gtmain_part_cmd_racing_mod[6];
extern unsigned int k_gtmain_part_cmd_suspension[11];
extern unsigned int k_gtmain_part_cmd_tires[5];

#endif
