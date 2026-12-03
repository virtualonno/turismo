#include "gtmain_internal.h"

extern char g_gtmain_car_param_db_buf[];


extern char g_gtmain_replay_ghost_header_tail[];

void gtmain_exec_next(int exit_code)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    cd_load_file_retry(next_exe, (int)(g_gtmain_replay_ghost_header_tail + 0x9078), 0, 0);
    gtmain_shutdown();
    exec_overlay_from_stack((int)(g_gtmain_replay_ghost_header_tail + 0x9078));
#else
    cd_load_file_retry(next_exe, (int)(g_gtmain_replay_ghost_header_tail + 0x8078), 0, 0);
    gtmain_shutdown();
    exec_overlay_from_stack((int)(g_gtmain_replay_ghost_header_tail + 0x8078));
#endif
}
