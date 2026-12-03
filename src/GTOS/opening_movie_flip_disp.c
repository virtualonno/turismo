#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"
extern short g_gtos_intro_vsync_ticks;

void opening_movie_flip_disp(void)
{
    PutDispEnv((DISPENV *)g_gtos_intro_dispenvs[g_gtos_intro_disp_idx]);
    disp_set_mask(1);
    g_gtos_intro_disp_idx++;
    if (g_gtos_intro_disp_idx == 4) {
        g_gtos_intro_disp_idx = 0;
    }
    g_gtos_intro_flip_pending = 0;
    g_gtos_intro_vsync_ticks = 0;
}
