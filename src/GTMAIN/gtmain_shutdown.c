#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "sound_driver.h"
#include "gtmain_internal.h"

void mc_close_events();

void gtmain_shutdown(void)
{
    stop_car_sounds();
    gtosExit((int)g_gtmain_runtime_lang_cfg);
    mc_close_events();
    StopCARD();
    pad_stop_com();
    sound_quit();
    vsync_list_stop();
    StopCallback();
}

void gtmain_run_main(void)
{
    gtmain_init();
    run_session();
    gtmain_exec_next(0);
}
