#include "gt_config.h"
#include "car_physics.h"
#include "gtmain_internal.h"
#include "car_init.h"
#include "car_physics_reset.h"
#include "car_speed_limit.h"
#include "car_update_time_step.h"

/* Sets up a car for a race: its spec, its place on the course and its race state. */

static AiParams g_gtmain_drivetrain_aid_ff = {
    4096, 4096, 0, 4096, 1365, 2048, 41, 655360, 6553600,
};
static AiParams g_gtmain_drivetrain_aid_fr_mr = {
    4096, 4096, 0, 4096, 1365, 2048, 41, 655360, 6553600,
};
static AiParams g_gtmain_drivetrain_aid_rr = {
    4096, 4096, 0, 4096, 1365, 2048, 41, 655360, 6553600,
};
static AiParams g_gtmain_drivetrain_aid_awd = {
    4096, 4096, 0, 4096, 1365, 2048, 41, 655360, 6553600,
};

struct CarParam;
struct CarSpec;
void car_build_physics_params(struct CarParam *p, struct CarSpec *s, int mode, int update_speed_limit, int physics_mode);
int course_line_pick(unsigned int pref);
void car_set_line(int car_addr, int line);

void car_init(CarPhys *car, const void *spec, int sector, int x, int z,
              int sin, int cos, int control_mode, int transmission_mode,
              int collision_disabled, int physics_mode)
{
    CarCfg *cfg;
    unsigned int half;
    int *course;
    int value;

    car_set_control_mode(car, control_mode);
    cfg = &car->cfg;
    car_build_physics_params((struct CarParam *)cfg, (struct CarSpec *)spec, car->state, 1, physics_mode);
    car->flags_3a = 0;
    car_place(car, sector, x, z, sin, cos);
    car_reset_heading(car);
    car_reset(car);
    car_reset_tires(car);
    car_update_time_step(car);

    car->ai_pace_scale = control_mode == 0 ? 4096 : -1;
    switch (cfg->drivetrain) {
    case DRIVETRAIN_REAR:
        car->ai_params = &g_gtmain_drivetrain_aid_ff;
        break;
    case DRIVETRAIN_FRONT:
    case DRIVETRAIN_4WD_FRONT:
        car->ai_params = &g_gtmain_drivetrain_aid_fr_mr;
        break;
    case DRIVETRAIN_4WD:
        car->ai_params = &g_gtmain_drivetrain_aid_rr;
        break;
    case DRIVETRAIN_4WD_REAR:
        car->ai_params = &g_gtmain_drivetrain_aid_awd;
        break;
    }
    car_set_transmission_mode(car, transmission_mode);
    car->collision_disabled = collision_disabled;
    course = g_gtmain_track_nodes_ptr;
    car->lap = 0;
    half = (unsigned int)*course >> 1;
    if (car->course_dist < half)
        car->lap = 1;

    car->lap_start_time = 0;
    car->next_gap_point = 0;
    car->next_checkpoint = 0;
    car->ai_recovery_state = 0;
    car->start_countdown_active = 0;
    car->pit_stop_timer = 0;
    car->finished = 0;
    car->travel = 0;
    car->notice = 0;
    car->notice_timer = 0;
    car->segment_speed = cfg->top_speed;
    value = cfg->top_speed;
    car->idx = 0;
    car->next_segment_speed = value;
    car->pit_entry_index = course_line_pit_entry(0);
    car->rank = 1;
    car_set_line((int)car, course_line_pick(6));
}

/* Applies the game mode's race rules: catch-up boost and the tire temperature level. */
#if GT_LOCALE_US
#define SESSION_SETTINGS g_gtmain_us_session_settings
#elif GT_LOCALE_EU
#define SESSION_SETTINGS g_gtmain_eu_session_settings
#else
#define SESSION_SETTINGS g_gtmain_session_settings
#endif

extern char SESSION_SETTINGS[];

void apply_game_mode_settings(void)
{
#if GT_LOCALE_WEST
    int volume = 100;
    if ((unsigned char)SESSION_SETTINGS[0] == 1) {
        volume = 125;
    }
    set_catchup_base_scale(volume);
#endif
    switch ((unsigned char)SESSION_SETTINGS[1]) {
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
