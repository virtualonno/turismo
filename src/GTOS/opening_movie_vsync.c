#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"
#include "gt_crt.h"

void opening_movie_flip_disp(void);

#ifndef VERSION_EU
extern volatile short g_gtos_movie_ready_frame_count;
extern short g_gtos_intro_flip_pending;
extern short g_gtos_intro_vsync_ticks;

void opening_movie_vsync(void)
{
    if (++g_gtos_intro_vsync_ticks >= 2 && g_gtos_intro_flip_pending < g_gtos_movie_ready_frame_count) {
        --g_gtos_movie_ready_frame_count;
        opening_movie_flip_disp();
    }
}
#endif

volatile short g_gtos_movie_ready_frame_count = 0;

#ifdef VERSION_EU
#endif

void opening_movie_frame_ready(void)
{
    g_gtos_movie_ready_frame_count = g_gtos_movie_ready_frame_count + 1;
    (void) g_gtos_movie_ready_frame_count;
#ifdef VERSION_EU
    g_gtos_movie_ready_frame_count = 0;
    opening_movie_flip_disp();
#endif
}

void vram_clear_screen(void)
{
    short local_b58[4];
    int row;
    int v2;
    int v3;
    int v4;
    int local_b50[720];

    crt_memset((int)&local_b50, 0, 0xb40);
    DrawSync(0);
    row = 0;
    v2 = 0x3c0;
    v3 = 1;
    v4 = (int)&local_b58;
    do {
        local_b58[0] = 0;
        local_b58[1] = row;
        local_b58[2] = v2;
        local_b58[3] = v3;
        LoadImage(v4, (int)&local_b50);
        DrawSync(0);
        ++row;
        v4 = (int)&local_b58;
    } while ((unsigned char)(row < 0x1e0) != 0);
}
