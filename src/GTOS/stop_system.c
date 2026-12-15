#include "gt_config.h"
#include "gtos_state.h"
#include "heap.h"
#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include "gtos_internal.h"

/* Western shutdown before a program launch: events, card, pad, sound and callbacks. */
#if GT_LOCALE_WEST
#include <sys/types.h>
#include <libapi.h>
#include <libetc.h>

void mc_events_close(void);
void sound_quit(void);
int vsync_list_stop(void);
void pad_wait_and_stop(void);
void stop_system(void)
{
    mc_events_close();
    StopCARD();
    pad_wait_and_stop();
    sound_quit();
    vsync_list_stop();
    StopCallback();
}
#endif

/* Launch: saves the state block to SPU RAM, shuts the system down and enters the next exe. */

const char *exe_names[] = {
    "gtmain.exe",
    "gtmenu.exe",
    "gtmain.exe",
    "gtend.exe",
#if GT_LOCALE_WEST
    "gtos.exe",
#endif
};
extern GtosSpuState gtos_state;
void gtosExit(GtosSpuState *state);

#if GT_LOCALE_WEST
void stop_system(void);
#endif

int exec_program(int program)
{
    int image;

    heap_init();
#if GT_LOCALE_US
    image = (int)cd_load_file_retry(exe_names[program], g_gtos_us_shared_scratch_buf, 0, 0);
#elif GT_LOCALE_EU
    image = (int)cd_load_file_retry(exe_names[program], g_gtos_eu_shared_scratch_buf, 0, 0);
#else
    image = (int)cd_load_file_retry(exe_names[program], g_gtos_jp_shared_scratch_buf, 0, 0);
#endif
    g_gtos_session_vsync_ticks = 0;
    gtosExit(&gtos_state);
#if GT_LOCALE_WEST
    stop_system();
#else
    mc_events_close();
    StopCARD();
    pad_sys_stop_jp();
    sound_quit();
    vsync_list_stop();
    StopCallback();
#endif
    return exec_boot_image(image);
}
