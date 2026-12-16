#include <sys/types.h>
#include "movie.h"
#include "gtos_internal.h"
#include "course_movie_frame.h"

/* Course select: sets up the course preview movie's work area, frame ring and buffers. */

extern char g_gtos_preview_movie_disp_buf[];
extern char g_gtos_preview_movie_frames[];

void course_movie_frame_done(void)
{
    int next_buf;
    int frame_count;

    next_buf = *(int *)g_gtos_preview_movie_disp_buf + 1;
    *(int *)g_gtos_preview_movie_disp_buf = next_buf;
    if (next_buf == 2) {
        *(int *)g_gtos_preview_movie_disp_buf = 0;
    }
    frame_count = *(int *)g_gtos_preview_movie_frames;
    *(char *)&g_gtos_preview_movie_ready = 1;
    *(int *)g_gtos_preview_movie_frames = frame_count + 1;
}

extern Movie g_gtos_preview_movie_ctx;
void movie_init(Movie *movie, int is24);
void movie_set_ring(int capacity, u_long **frames);
void movie_set_rl_buffers(u_long *buf0, u_long *buf1);

void course_movie_init(void)
{
    g_gtos_preview_movie_active = 0;
    movie_init(&g_gtos_preview_movie_ctx, 0);
    ((Movie *)g_gtos_mdec_work_ptr)->slice.callback = course_movie_frame_done;
    movie_set_ring(4, g_gtos_preview_movie_ring_q);
    movie_set_rl_buffers(g_gtos_preview_movie_rl_buf, g_gtos_preview_movie_rl_buf + 0x8000);
    movie_set_slice_buffers(g_gtos_preview_movie_dct_buf, g_gtos_preview_movie_dct_buf + 0xa00);
}

/* Movie: the shown buffer index, or -1 while the movie is off or still counting down. */

extern int g_gtos_eu_transition_active_flag;
extern int g_gtos_eu_vsync_tick_flag;
extern char g_gtos_eu_frame_wait_counter[];

int course_movie_shown_buf(void)
{
    int vsync_flag;
    int transition_active;
    char wait_frames;
    char prev_wait;
    int shown_buf;

    vsync_flag = *(char *)&g_gtos_eu_vsync_tick_flag;
    transition_active = *(char *)&g_gtos_eu_transition_active_flag;
    if (((unsigned char)(vsync_flag == 0) | (unsigned char)(transition_active == 0)) == 0) {
        wait_frames = *(char *)g_gtos_eu_frame_wait_counter;
    if (wait_frames <= 0) {
        shown_buf = g_gtos_course_movie_disp_buf_eu;
        return shown_buf;
    }
    prev_wait = wait_frames;
    *(char *)g_gtos_eu_frame_wait_counter = prev_wait + -1;
    shown_buf = -1;
    return shown_buf;
    } else {
        shown_buf = -1;
        return shown_buf;
    }
}
