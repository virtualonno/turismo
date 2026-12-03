/* The ending movie's per-frame step: counts down to the movie's start, then decodes
   each ready frame into the two VRAM frame areas in turn. */
#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

enum {
    ENDING_MOVIE_READY = 0,
    ENDING_MOVIE_BUSY = 1,
    ENDING_MOVIE_DONE = 2
};
extern short k_gtend_movie_vram_coords[][2];
extern char g_gtend_movie_play[];  /* [0] nonzero while playing, [1] frames until it starts */

void ending_movie_update(void)
{
    if (g_gtend_movie_play[0] != 0) {
        if (g_gtend_movie_play[1] > 0) {
            g_gtend_movie_play[1]--;
            if (g_gtend_movie_play[1] == 0) {
                ending_movie_begin();
            }
        } else {
            switch (movie_poll_status()) {
            case ENDING_MOVIE_READY:
                movie_decode_and_kick(k_gtend_movie_vram_coords[movie_area][0], k_gtend_movie_vram_coords[movie_area][1]);
                movie_area++;
                if (movie_area == 2) {
                    movie_area = 0;
                }
                break;
            case ENDING_MOVIE_BUSY:
                VSync(-1);
                break;
            case ENDING_MOVIE_DONE:
                break;
            }
            g_gtend_movie_vsync = VSync(-1);
        }
    }
}

void movie_stop(void);

void movie_request_stop(void)
{
    g_gtend_movie_play[0] = 0;
    movie_stop();
}

void movie_close(void)
{
    movie_detach_callbacks();
    do {
    } while (cd_check_xa_status(0) != 0);
}
