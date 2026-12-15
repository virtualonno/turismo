/* Opponent selection for Arcade races. */

#include "arcade_opponents.h"
#include "gtmain_internal.h"

extern int *g_gtmain_arcade_class_times_ptrs[3];
extern char **g_gtmain_arcade_class_pools_ptrs[4];
extern int g_gtmain_arcade_target_time;

void setup_arcade_opponents(void)
{
    unsigned char count;
    char *car_code;
    int class_idx;
    unsigned long class_offset;
    unsigned char course_idx;
    int *times;
    char **pool;

    clear_opponent_lineup();
    count = g_gtmain_configured_car_count;
    car_code = car_code_by_index((unsigned short)g_gtmain_player_car_entry);
    class_idx = find_car_group_index(g_gtmain_arcade_class_pools_ptrs, car_code);
    if (class_idx < 0) {
        class_idx = 0;
    }
    *(char *)&g_gtmain_arcade_class_idx = class_idx;
    class_offset = class_idx * sizeof(*g_gtmain_arcade_class_pools_ptrs);
    course_idx = g_gtmain_course_ranking_idx;
    times = g_gtmain_arcade_class_times_ptrs[class_idx];
    pool = *(char ***)((unsigned long)g_gtmain_arcade_class_pools_ptrs + class_offset);
    g_gtmain_arcade_target_time = times[course_idx];
    generate_opponent_lineup((int)pool, count, (unsigned short)g_gtmain_player_car_entry, g_gtmain_player_car_color);
}
