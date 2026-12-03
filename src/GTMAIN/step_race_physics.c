#include "wheel_contact.h"
#include "game_mode.h"
#include "gtmain_internal.h"

#ifdef VERSION_EU
#define race_clock_tick race_clock_tick
#endif

extern short start_countdown_seconds;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
extern signed char g_gtmain_cars_by_rank[];
extern unsigned char g_gtmain_active_event_kind;

struct CarSlot;
void update_car_render_pose(struct CarSlot *car);
void update_car_body_poses(struct CarSlot *cars, int count);
void update_race_progress(int car_slots, int count);
void race_clock_tick(void);
void build_wheel_surface_queries(struct CarSlot *cars, int count);
void battle_update_catchup(CarPhys *car0, CarPhys *car1);
void ai_update_catchup(CarPhys *neighbour, CarPhys *car);
void race_standings_update(CarSlot *cars, int count);

static __inline__ void step_collision(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        CarSlot *c = &cars[i];
        c->phys.collision_flags = 0;
    }
    if (start_countdown_seconds == 0) {
        update_car_collisions(cars, count);
    }
}

void step_race_physics(void)
{
    int i;

    update_car_physics((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    step_collision((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    build_wheel_surface_queries(g_gtmain_car_slots, g_gtmain_active_car_count);
    probe_wheel_surfaces((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    update_wheel_contacts((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    update_car_body_poses(g_gtmain_car_slots, g_gtmain_active_car_count);
    race_standings_update((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    update_race_progress((int)g_gtmain_car_slots, g_gtmain_active_car_count);
    race_clock_tick();
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        update_car_render_pose(&((CarSlot *)g_gtmain_car_slots)[i]);
    }
    switch (g_gtmain_active_event_kind) {
    case GAME_MODE_ARCADE:
    case GAME_MODE_CHAMPIONSHIP:
    case GAME_MODE_SPECIAL_EVENT:
        for (i = 0; i < ((CarSlot *)g_gtmain_car_slots)[0].phys.rank - 1; i++) {
            ai_update_catchup(&((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i + 1]].phys, &((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i]].phys);
        }
        for (i = ((CarSlot *)g_gtmain_car_slots)[0].phys.rank; i < g_gtmain_active_car_count; i++) {
            ai_update_catchup(&((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i - 1]].phys, &((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i]].phys);
        }
        break;
    case GAME_MODE_2P_BATTLE:
        battle_update_catchup(&((CarSlot *)g_gtmain_car_slots)[0].phys, &((CarSlot *)g_gtmain_car_slots)[1].phys);
        break;
    case GAME_MODE_TIME_TRIAL:
    case GAME_MODE_LICENSE:
        break;
    }
}

/* The car's lift height on the jack by its timer, in frames: 0 for the first half second, 1228
   until four and a half seconds, then lowered to 0 over the next half second. */

extern int frame_rate;

/* *phase gets 0, 2 or 1 for those three spans. */
int pit_jack_lift_height(int timer, int *phase)
{
    int rate, height;

    rate = frame_rate;
    if (timer >= (rate << 2) + rate - rate / 2) {
        int rate;

        *phase = 1;
        rate = frame_rate;
        return ((rate << 2) + rate - timer) * 1228 / (rate / 2);
    } else {
        int rate;

        rate = frame_rate;
        if (timer < rate / 2) {
            *phase = 0;
            height = 0;
        } else {
            *phase = 2;
            height = 1228;
        }
        return height;
    }
}
