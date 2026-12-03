/* Sets up a car for a race: its spec, its place on the course and its race state. */
#include "car_physics.h"
#include "gtmain_internal.h"

static char g_gtmain_drivetrain_aid_ff[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_fr_mr[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_rr[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};
static char g_gtmain_drivetrain_aid_awd[24] = {
    0, 16, 0, 16, 0, 0, 0, 0, 0, 16, 85, 5, 0, 8, 41, 0, 0, 0, 10,
    0, 0, 0, 100, 0,
};

void car_set_control_mode(CarPhys *car, int mode);
void car_set_transmission_mode(CarPhys *car, int mode);
void car_build_physics_params(void *p, void *s, int mode, int update_speed_limit, int physics_mode);
void car_reset_heading(CarPhys *car);
int course_line_pick(unsigned int pref);
void car_set_line(int car_addr, int line);
void car_update_time_step(CarPhys *car);

void car_init(CarPhys *car, const void *spec, int sector, int x, int z,
                   int sin, int cos, int a7, int a8, int a9, int a10)
{
    CarCfg *cfg;
    unsigned int half;
    int *course;
    int value;

    car_set_control_mode((int)car, a7);
    cfg = &car->cfg;
    car_build_physics_params(cfg, spec, car->state, 1, a10);
    car->flags_3a = 0;
    car_place(car, sector, x, z, sin, cos);
    car_reset_heading(car);
    car_reset(car);
    car_reset_tires(car);
    car_update_time_step(car);

    car->ai_pace_scale = a7 == 0 ? 4096 : -1;
    switch (cfg->drivetrain) {
    case DRIVETRAIN_REAR:
        car->f6ac = g_gtmain_drivetrain_aid_ff;
        break;
    case DRIVETRAIN_FRONT:
    case DRIVETRAIN_4WD_FRONT:
        car->f6ac = g_gtmain_drivetrain_aid_fr_mr;
        break;
    case DRIVETRAIN_4WD:
        car->f6ac = g_gtmain_drivetrain_aid_rr;
        break;
    case DRIVETRAIN_4WD_REAR:
        car->f6ac = g_gtmain_drivetrain_aid_awd;
        break;
    }
    car_set_transmission_mode(car, a8);
    car->collision_disabled = a9;
    course = g_gtmain_track_nodes_ptr;
    car->lap = 0;
    half = (unsigned int)*course >> 1;
    if (car->course_dist < half)
        car->lap = 1;

    car->lap_start_time = 0;
    car->next_gap_point = 0;
    car->next_checkpoint = 0;
    car->ai_recovery_state = 0;
    car->flag_698 = 0;
    car->timer_0c = 0;
    car->finished = 0;
    car->travel = 0;
    car->f7ac = 0;
    car->timer_7ad = 0;
    car->f77c = cfg->top_speed;
    value = cfg->top_speed;
    car->idx = 0;
    car->f780 = value;
    car->f69f = course_line_pit_entry(0);
    car->rank = 1;
    car_set_line((int)car, course_line_pick(6));
}
