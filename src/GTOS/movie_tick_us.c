#include "gt_config.h"
#if GT_LOCALE_US
/* Movie: each frame, after the start delay, decode the next frame pair when the decoder is idle and restart the movie when it ends. */
enum {
    US_MOVIE_READY = 0,
    US_MOVIE_BUSY = 1,
    US_MOVIE_DONE = 2,
    US_MOVIE_ERROR = 3
};

extern unsigned short g_gtos_course_movie_vram_xy_west[];
extern char g_gtos_course_movie_dec_buf_us[];
extern int g_gtos_us_transition_active_flag;
extern char g_gtos_us_transition_countdown[];
void course_movie_restart(void);
int movie_poll_status(void);
void movie_vlc_then_decode(int x, int y);

void movie_tick_us(void)
{
    if ((*(char *)&g_gtos_us_transition_active_flag) == 0)
        return;
    if (g_gtos_us_transition_countdown[0] > 0) {
        if (--g_gtos_us_transition_countdown[0] == 0)
            course_movie_restart();
        return;
    }
    switch (movie_poll_status()) {
    case US_MOVIE_READY: {
        short *pair = (short *)g_gtos_course_movie_vram_xy_west + *(int *)g_gtos_course_movie_dec_buf_us * 2;
        movie_vlc_then_decode(pair[0], pair[1]);
        if (++(*(int *)g_gtos_course_movie_dec_buf_us) == 2)
            *(int *)g_gtos_course_movie_dec_buf_us = 0;
        break;
    }
    case US_MOVIE_BUSY:
        break;
    case US_MOVIE_DONE:
    case US_MOVIE_ERROR:
        course_movie_restart();
        break;
    }
}
#endif
