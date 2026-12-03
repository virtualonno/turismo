#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtmenu_internal.h"

extern MenuVideoMode k_gtmenu_video_modes[];
extern DispState g_disp_state;

void disp_set_video_mode(int flags)
{
    DispState *video;
    int mode;
    MenuVideoMode *entry;
    int i;
    unsigned int mode_value;

    mode = flags & 7;
    entry = &((MenuVideoMode *)k_gtmenu_video_modes)[mode];
    video = &g_disp_state;
    video->mode = mode;
    mode_value = entry->mode;
    video->rect[0].x = 0;
    video->rect[0].y = 0;
    video->flag = mode_value;
    video->rect[0].w = entry->width;
    video->rect[0].h = entry->height;
    video->rect[1].x = entry->second_x;
    video->rect[1].y = entry->second_y;
    video->rect[1].w = entry->width;
    video->rect[1].h = entry->height;

    if (flags & 0x20)
        SetVideoMode(1);

    i = 0;
    do {
        SetDefDispEnv(&video->disp[i], video->rect[i].x, video->rect[i].y,
                      video->rect[i].w, video->rect[i].h);
        SetDefDrawEnv(&video->draw[i], video->rect[i].x, video->rect[i].y,
                      video->rect[i].w, video->rect[i].h);
        if (flags & 0x10)
            video->disp[i].isrgb24 = 1;
        if (flags & 8)
            video->disp[i].isinter = 1;
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37)
#else
            if (mode == 6)
#endif
                video->disp[i].screen.y = 16;
            else
                video->disp[i].screen.y = 24;
        }
    } while (++i < 2);

    if (!(flags & 0x40)) {
        video->front = 0;
        video->back = 1;
    }
    video->vsync = 1;
}

void disp_reset_and_apply(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
