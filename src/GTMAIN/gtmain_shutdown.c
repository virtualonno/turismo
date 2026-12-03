#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>
#include "gt_sound.h"
#include "gtmain_internal.h"

void mc_close_events(void);

void gtmain_shutdown(void)
{
    stop_car_sounds();
    gtosExit((GtosSpuState *)g_gtmain_runtime_lang_cfg);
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

extern char g_gtmain_replay_ghost_header_tail[];

void gtmain_exec_next(int exit_code)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    cd_load_file_retry((char *)next_exe, (int)(g_gtmain_replay_ghost_header_tail + 0x9078), 0, 0);
    gtmain_shutdown();
    exec_overlay_from_stack((int)(g_gtmain_replay_ghost_header_tail + 0x9078));
#else
    cd_load_file_retry((char *)next_exe, (int)(g_gtmain_replay_ghost_header_tail + 0x8078), 0, 0);
    gtmain_shutdown();
    exec_overlay_from_stack((int)(g_gtmain_replay_ghost_header_tail + 0x8078));
#endif
}
