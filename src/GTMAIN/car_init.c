#include "car_physics.h"
#include "gtmain_internal.h"

/* Sets up a car for a race: its spec, its place on the course and its race state. */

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
struct CarParam;
struct CarSpec;
void car_build_physics_params(struct CarParam *p, struct CarSpec *s, int mode, int update_speed_limit, int physics_mode);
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
    car->notice = 0;
    car->notice_timer = 0;
    car->f77c = cfg->top_speed;
    value = cfg->top_speed;
    car->idx = 0;
    car->f780 = value;
    car->pit_entry_index = course_line_pit_entry(0);
    car->rank = 1;
    car_set_line((int)car, course_line_pick(6));
}

/* Applies the game mode's race rules: catch-up boost and the tire temperature level. */
#if defined(VERSION_US)
#define g_gtmain_session_settings g_gtmain_us_session_settings
#elif defined(VERSION_EU)
#define g_gtmain_session_settings g_gtmain_eu_session_settings
#endif

extern char g_gtmain_session_settings[];
void catchup_params_init(int);
void set_tire_temperature_level(int);
void set_catchup_base_scale(int);

void apply_game_mode_settings(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int volume = 100;
    if ((unsigned char)g_gtmain_session_settings[0] == 1) {
        volume = 125;
    }
    set_catchup_base_scale(volume);
#endif
    switch ((unsigned char)g_gtmain_session_settings[1]) {
    case 4:
        catchup_params_init(0);
        set_tire_temperature_level(0);
        break;
    case 0:
        catchup_params_init(1);
        set_tire_temperature_level(0);
        break;
    case 1:
        catchup_params_init(0);
        break;
    case 2:
    case 3:
    case 5:
        catchup_params_init(1);
        break;
    }
    physics_init_tables(1);
}
