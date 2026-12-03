#include "car_physics.h"
#include "gtmain_internal.h"

/* Sets a leading computer car's catch-up scale (CarPhys.mass, 1/4096) from its
 * lap and distance differences: 1.0 up to the start gap, falling to 1 less the
 * maximum slowdown at the peak gap. */

void ai_catchup_slowdown(CarPhys *car, int lap_diff, int pos_diff)
{
    int scale;

    if (lap_diff > 0 || pos_diff >= g_gtmain_ai_lead_slowdown_peak_gap) {
        scale = 4096 - g_gtmain_ai_lead_slowdown_max_q12;
    } else if (pos_diff > g_gtmain_ai_lead_slowdown_start_gap) {
        int ratio = ((long long)(pos_diff - g_gtmain_ai_lead_slowdown_start_gap) << 12) / (long long)(g_gtmain_ai_lead_slowdown_peak_gap - g_gtmain_ai_lead_slowdown_start_gap);
        scale = 4096 - (ratio * g_gtmain_ai_lead_slowdown_max_q12) / 4096;
    } else {
        scale = 4096;
    }
    car->mass = scale;
}

/* Catch-up for a computer car: sets its catch-up scale (CarPhys.mass, 1/4096) from its lap and
 * distance difference to the next car toward the player, as the race's catch-up mode decides. */

void ai_catchup_boost(CarPhys *car, int lap_diff, int pos_diff);
void car_progress_diff(void *car0, void *car1, int *lap_diff, int *progress_diff);

void ai_update_catchup(CarPhys *neighbour, CarPhys *car)
{
    int lap_diff, pos_diff;
    int trailing;
    long long scaled;
    short base;

    if (car->finished != 0)
        return;

    car_progress_diff(neighbour, car, &lap_diff, &pos_diff);
    trailing = lap_diff > 0 ? 1 : lap_diff < 0 ? 0 : pos_diff > 0;
    switch (*(unsigned char *)&g_gtmain_ai_rubberband_mode) {
    case AI_RUBBERBAND_GRIP:
        if (trailing) {
            if (g_gtmain_ai_trail_boost_max_q12 == 0) {
                car->mass = *(short *)&g_gtmain_ai_base_handicap_q12;
                break;
            }
            ai_catchup_boost(car, lap_diff, pos_diff);
        } else {
            if (g_gtmain_ai_lead_slowdown_max_q12 == 0) {
                car->mass = *(short *)&g_gtmain_ai_base_handicap_q12;
                break;
            }
            ai_catchup_slowdown((char *)car, -lap_diff, -pos_diff);
        }
        car->mass = (car->mass * g_gtmain_ai_base_handicap_q12) / 4096;
        break;
    case AI_RUBBERBAND_SPEED_SCALE:
        if (trailing) {
            if (g_gtmain_ai_trail_boost_max_q12 == 0) {
                short handicap = *(short *)&g_gtmain_ai_base_handicap_q12;
                car->ai_speed_catchup = 4096;
                car->mass = handicap;
                break;
            }
            ai_catchup_boost(car, lap_diff, pos_diff);
        } else {
            if (g_gtmain_ai_lead_slowdown_max_q12 == 0) {
                short handicap = *(short *)&g_gtmain_ai_base_handicap_q12;
                car->ai_speed_catchup = 4096;
                car->mass = handicap;
                break;
            }
            ai_catchup_slowdown((char *)car, -lap_diff, -pos_diff);
        }
        {
            short handicap = *(short *)&g_gtmain_ai_base_handicap_q12;
            car->ai_speed_catchup = car->mass;
            car->mass = handicap;
        }
        break;
    case AI_RUBBERBAND_SPEED_OFFSET:
        if (trailing) {
            if (g_gtmain_ai_trail_boost_max_q12 == 0) {
                short handicap = *(short *)&g_gtmain_ai_base_handicap_q12;
                car->ai_speed_catchup = 0;
                car->mass = handicap;
                break;
            }
            ai_catchup_boost(car, lap_diff, pos_diff);
        } else {
            if (g_gtmain_ai_lead_slowdown_max_q12 == 0) {
                short handicap = *(short *)&g_gtmain_ai_base_handicap_q12;
                car->ai_speed_catchup = 0;
                car->mass = handicap;
                break;
            }
            ai_catchup_slowdown((char *)car, -lap_diff, -pos_diff);
        }
        scaled = (long long)(car->mass - 4096) * 113800;
        if (scaled < 0)
            scaled += 4095;
        base = *(short *)&g_gtmain_ai_base_handicap_q12;
        car->ai_speed_catchup = scaled >> 12;
        car->mass = base;
        break;
    }
}
