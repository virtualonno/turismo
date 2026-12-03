#include "gtmain_internal.h"

void video_apply_envs(void)
{
    video_apply_disp_env(0);
    video_apply_draw_env(1);
}
