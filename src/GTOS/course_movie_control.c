#include "gtos_internal.h"

extern int g_gtos_preview_movie_delay;
extern int g_gtos_preview_movie_skip;

void course_movie_select(int clip_id)
{
    g_gtos_preview_movie_active = 1;
    *(char *)&g_gtos_preview_movie_delay = 0xf;
    *(char *)&g_gtos_preview_movie_ready = 0;
    *(char *)&g_gtos_preview_movie_skip = 2;
    movie_select_clip(clip_id & 0xff);
}

/* Movie: reset the playback state and start the movie again. */

extern int g_gtos_course_movie_dec_buf_eu;
extern int g_gtos_eu_movie_frame_counter;

void course_movie_restart(void)
{
    g_gtos_course_movie_disp_buf_eu = 0;
    g_gtos_course_movie_dec_buf_eu = 1;
    g_gtos_eu_movie_frame_counter = 1;
    movie_start();
}

#ifndef VERSION_US
enum {
    COURSE_MOVIE_READY = 0,
    COURSE_MOVIE_BUSY = 1,
    COURSE_MOVIE_DONE = 2,
    COURSE_MOVIE_ERROR = 3
};

extern unsigned short g_gtos_course_movie_vram_xy_jp[];
extern char g_gtos_preview_movie_dec_buf[];
extern char g_gtos_preview_movie_active;
void course_movie_restart();
int movie_poll_status();
void movie_vlc_then_decode(int x, int y);

void course_movie_update(void)
{
    char count;

    if (!g_gtos_preview_movie_active)
        return;

    count = *(char *)&g_gtos_preview_movie_delay;
    if (count > 0) {
        --count;
        *(char *)&g_gtos_preview_movie_delay = count;
        if (count == 0)
            goto restart;
        return;
    }

    switch (movie_poll_status()) {
    case COURSE_MOVIE_READY: {
        short *entry = (short *)g_gtos_course_movie_vram_xy_jp + *(int *)g_gtos_preview_movie_dec_buf * 2;
        movie_vlc_then_decode(entry[0], entry[1]);
        if (++(*(int *)g_gtos_preview_movie_dec_buf) == 2)
            (*(int *)g_gtos_preview_movie_dec_buf) = 0;
        break;
    }
    case COURSE_MOVIE_BUSY:
        break;
    case COURSE_MOVIE_DONE:
    case COURSE_MOVIE_ERROR:
    restart:
        course_movie_restart();
        break;
    }
}
#endif
