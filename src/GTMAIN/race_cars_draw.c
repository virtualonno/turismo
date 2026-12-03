/* Draws every car in the race: sorts each by distance from the camera,
   sets its camera visibility and draws its model unless it carries the camera. */
#include "car_physics.h"
#include "race_car_render_pass.h"
#include "gtmain_internal.h"

struct CarRenderInput;

extern int g_gtmain_car_render_sort_head;
extern short g_gtmain_race_display_frame;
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
extern int g_gtmain_eu_countdown_secs;
extern unsigned char g_gtmain_ghost_visibility_flag;
#endif

asm("\t.extern\tg_gtmain_race_display_frame, 2\n");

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
                if ((g_gtmain_race_display_frame++ & 1) == 0) {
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
