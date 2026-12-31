#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "../gtmenu_internal.h"

void gtmenu_hw_shutdown(void)
{
    gtmenu_sound_quit();
    mc_events_close();
    StopCARD();
    pad_hw_shutdown();
    vsync_mgr_shutdown();
    StopCallback();
}
