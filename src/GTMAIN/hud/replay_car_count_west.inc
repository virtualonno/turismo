#include "../gtmain_internal.h"


void sync_replay_car_count_west(void)
{
    unsigned char event_kind;

    event_kind = *(unsigned char *)&g_gtmain_eu_active_event_kind;
    if (event_kind == 1 && replay_mode == event_kind) {
        g_gtmain_eu_active_car_count = (short)*(unsigned char *)&g_gtmain_eu_cfg_car_count;
    }
}
