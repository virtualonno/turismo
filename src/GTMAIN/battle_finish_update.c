#include "gtmain_internal.h"

void battle_finish_update(void)
{
    int state;
    int count;

    state = g_gtmain_finish_phase;
    count = g_gtmain_finish_phase_timer;
    if (state == 6) {
        count--;
        if (count == 0) {
            g_gtmain_session_exit_code = 2;
        }
    }
    g_gtmain_finish_phase_timer = count;
}
