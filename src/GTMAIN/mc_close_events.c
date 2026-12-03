/* Memory-card events: closes the eight events mc_open_events opened. */
#include "mc_events.h"
#include <sys/types.h>
#include <libapi.h>
#include "gtmain_internal.h"


void mc_close_events(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmain_mc_event_handles[i]);
    }
    ExitCriticalSection();
}
