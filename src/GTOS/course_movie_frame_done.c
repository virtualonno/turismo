#include "gtos_internal.h"

extern char g_gtos_preview_movie_disp_buf[];
extern char g_gtos_preview_movie_frames[];

void course_movie_frame_done(void)
{
    int next_buf;
    int v2;

    next_buf = *(int *)g_gtos_preview_movie_disp_buf + 1;
    *(int *)g_gtos_preview_movie_disp_buf = next_buf;
    if (next_buf == 2) {
        *(int *)g_gtos_preview_movie_disp_buf = 0;
    }
    v2 = *(int *)g_gtos_preview_movie_frames;
    *(char *)&g_gtos_preview_movie_ready = 1;
    *(int *)g_gtos_preview_movie_frames = v2 + 1;
}
