extern short g_gtmain_race_display_timing_0;
extern short g_gtmain_race_display_img_ready;
short race_display = 0;
short g_gtmain_race_display_timing_0 = 0;
short g_gtmain_race_display_img_ready = 0;
#include "car_physics.h"
#include "race_car_render_pass.h"
#include "gtmain_internal.h"

/* Draws every car in the race: sorts each by distance from the camera,
   sets its camera visibility and draws its model unless it carries the camera. */

struct CarRenderInput;

extern int g_gtmain_car_render_sort_head;
struct IntBox {
    int val;
};

extern int g_gtmain_ot_cur_prio5_world;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
#if defined(VERSION_US)
extern short g_gtmain_us_countdown_secs;
extern unsigned char g_gtmain_ghost_visibility_flag;
#elif defined(VERSION_EU)
extern short g_gtmain_eu_countdown_secs;
extern unsigned char g_gtmain_ghost_visibility_flag;
#endif


int car_camera_visibility(CarSlot *car);
int car_is_bumper_camera(CarSlot *car);
int camera_follows_car(CarSlot *car);
void sort_car_by_camera_distance(CarSlot *car);

void draw_race_cars(RaceCarRenderPass *dest)
{
    CarSlot *car;
    int i;
    int ot;
    RaceCarRenderPass *out;

    car = (CarSlot *)g_gtmain_car_slots;
    /* local alias and struct-boxed ot read preserve o1_sched_hf allocation */
    out = dest;
    g_gtmain_car_render_sort_head = 0;
    reset_car_render_lighting((struct CarRenderOutput *)out);
    ot = ((struct IntBox *)&g_gtmain_ot_cur_prio5_world)->val;
    out->image = 0;
    out->count = 0x10000000;
    out->base = ot;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        if (car->flags & 1) {
            if (car->driver == 3) {
#if defined(VERSION_US)
                if (g_gtmain_us_countdown_secs != 0) {
                    continue;
                }
#elif defined(VERSION_EU)
                if (*(short *)&g_gtmain_eu_countdown_secs != 0) {
                    continue;
                }
#endif
                if ((race_display++ & 1) == 0) {
                    continue;
                }
#if defined(VERSION_US) || defined(VERSION_EU)
                if (g_gtmain_ghost_visibility_flag != 0) {
                    continue;
                }
#endif
            }
            sort_car_by_camera_distance(car);
            car->camera_visibility = car_camera_visibility(car);
            if (!car_is_bumper_camera(car)) {
                draw_car_model((struct CarModelRenderCtx *)out, (struct CarRenderInput *)car, camera_follows_car(car) != 0);
            }
        }
    }
}

/* Draws the cars in the rear-view mirror: each car in the camera sort after the first, out to
   the mirror's draw distance. */

struct MirrorCarRenderInput {
    struct MirrorCarRenderInput *next;
    char before_dist_padding[0x894];
    unsigned int dist;
};

void draw_mirror_cars(void *view, int ot)
{
    RaceCarRenderPass *out;
    struct MirrorCarRenderInput *car;
    int i;

    i = 0;
    car = (struct MirrorCarRenderInput *)g_gtmain_car_render_sort_head;
    out = view;
    out->base = ot + 16;
    out->image = -1;
    out->count = 0;
    for (; car != 0; car = car->next, i++) {
        if (i != 0) {
            if (car->dist > 0x95FFFF)
                break;
            draw_car_model((struct CarModelRenderCtx *)out, (struct CarRenderInput *)car, 2);
        }
    }
}

/* Finds the car holding a race position, wrapping past either end of the field. */


CarSlot *find_car_by_rank(int rank)
{
    int count = g_gtmain_active_car_count;
    int i;
    CarSlot *car;

    if (rank <= 0) {
        rank = count;
    } else if (rank > count) {
        rank = 1;
    }
    for (i = 0; i < count; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        if (car->driver != 3 && rank == car->phys.rank) {
            return car;
        }
    }
    return 0;
}

/* Zeroes the stored replay's car count unless it was recorded in the session's mode, on the
   current course and over the same lap limit, and never in high frame-rate mode. */

/* A replay header in the session settings, laid out as the one init_replay_header fills. */

struct GhostReplayHead {
    char before_course_padding[0x194];
    unsigned short course;
    char before_mode_padding[0x330 - 0x196];
    unsigned short mode;        /* the session's mode and sub-mode bytes */
    char before_car_count_padding[4];
    unsigned char car_count;
    unsigned char lap_limit;
};

extern char g_gtmain_session_settings[];
extern unsigned char current_course;
extern short g_gtmain_race_lap_limit;
extern int frame_rate_mode;

#if defined(VERSION_US) || defined(VERSION_EU)
#define GHOST_REPLAY_HEAD_OFFSET 0x2440
#else
#define GHOST_REPLAY_HEAD_OFFSET 0x243C
#endif

void validate_ghost_replay(void)
{
    struct GhostReplayHead *head = (struct GhostReplayHead *)(g_gtmain_session_settings + GHOST_REPLAY_HEAD_OFFSET);
    if (*(unsigned short *)g_gtmain_session_settings != head->mode || current_course != head->course || *(short *)&g_gtmain_race_lap_limit != head->lap_limit || frame_rate_mode == 1) {
        head->car_count = 0;
    }
}
