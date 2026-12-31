#include <sys/types.h>
#include <libapi.h>
#include "../gtos_internal.h"

void mc_events_close(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtos_mc_event_handles[i]);
    }
    ExitCriticalSection();
}
