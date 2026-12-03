/* Launch: saves the state block to SPU RAM, shuts the system down and enters the next exe. */
#include "gtos_state.h"
#include "heap.h"
#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "gtos_internal.h"

const char *exe_names[] = {
    "gtmain.exe",
    "gtmenu.exe",
    "gtmain.exe",
    "gtend.exe",
#if defined(VERSION_US) || defined(VERSION_EU)
    "gtos.exe",
#endif
};
extern GtosSpuState gtos_state;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif
void gtosExit(GtosSpuState *state);

#if defined(VERSION_US) || defined(VERSION_EU)
void stop_system();
#endif

int exec_program(int program)
{
    int image;

    heap_init();
#if defined(VERSION_US)
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_us_shared_scratch_buf, 0, 0);
#elif defined(VERSION_EU)
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_eu_shared_scratch_buf, 0, 0);
#else
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_jp_shared_scratch_buf, 0, 0);
#endif
    g_gtos_session_vsync_ticks = 0;
    gtosExit(&gtos_state);
#if defined(VERSION_US) || defined(VERSION_EU)
    stop_system();
#else
    mc_events_close();
    StopCARD();
    pad_sys_stop_jp();
    gtos_sound_quit();
    vsync_list_stop();
    StopCallback();
#endif
    return exec_boot_image(image);
}
