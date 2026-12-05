#include "gtmain_internal.h"

extern int g_gtmain_eu_cfg_car_count;
extern short g_gtmain_eu_active_car_count;
extern unsigned char g_gtmain_eu_active_event_kind;

void sync_replay_car_count_west(void)
{
    unsigned char event_kind;

    event_kind = *(unsigned char *)&g_gtmain_eu_active_event_kind;
    if (event_kind == 1 && replay_mode == event_kind) {
        g_gtmain_eu_active_car_count = (short)*(unsigned char *)&g_gtmain_eu_cfg_car_count;
    }
}
