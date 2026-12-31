#include "../gtmain_internal.h"
#include <sys/types.h>
#include <libetc.h>
#include "video.h"

void video_apply_envs(void)
{
    video_apply_disp_env(0);
    video_apply_draw_env(1);
}

void video_wait_vsync(void)
{
    DispState *v = &g_gtmain_disp_state;
    int wait = v->vsync;

    if (wait == 0) {
        return;
    }
    if (wait == 1) {
        VSync(0);
    } else {
        VSync(v->vsync);
    }
}
