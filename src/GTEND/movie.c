#include <sys/types.h>
#include <libpress.h>
#include "movie.h"
#include "gtend_internal.h"
#include "movie_ring.h"

void mdec_slice_next(MdecSlice *m, int *stream);
int movie_ring_start(MovieRing *ring);

void movie_dct_out_callback(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;

    mdec_slice_next(&movie->slice, movie);
}

void movie_init(Movie *movie, int is24)
{
    movie_ring_init(&movie->ring);
    mdec_slice_init(&movie->slice);
    movie->slice.is24 = is24;
    g_gtend_active_movie_ctx_buf = movie;
}

void movie_set_ring(int capacity, u_long **frames)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;

    movie->ring.capacity = capacity;
    movie->ring.frames = frames;
}

void movie_set_rl_buffers(u_long *buf0, u_long *buf1)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;

    movie->rl_buf[0] = buf0;
    movie->rl_buf[1] = buf1;
}

void movie_set_slice_buffers(int buf0, int buf1)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;

    movie->slice.slice_buf[0] = buf0;
    movie->slice.slice_buf[1] = buf1;
}

void movie_set_sectors(int first, int count)
{
    xa_set_cd_mode(0x80);
    xa_set_filter(1, 7);
    xa_set_loop(0);
    xa_set_sector_range(first, first + count - 1, -2);
}

void movie_start(void)
{
    Movie *movie;

    cd_set_ready_hook(movie_cd_ready_hook);
    DecDCToutCallback(movie_dct_out_callback);
    movie = g_gtend_active_movie_ctx_buf;
    movie_ring_start(&movie->ring);
    movie->rl = 0;
}

/* Movie playback state: 3 when xa_poll_state(0) is 0, 1 or 2 while the ring is empty
   (2 once the last frame has arrived), else 1 while the MDEC is decoding. */


int movie_poll_status(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;
    MdecSlice *slice = &movie->slice;

    if (xa_poll_state(0) == 0) {
        return 3;
    }
    /* explicit unsigned short cast preserves halfword load width under o1_sched */
    if ((unsigned short)movie->ring.count == 0) {
        if (!(movie->ring.flags & MOVIE_RING_END)) {
            return 1;
        }
        return 2;
    }
    return slice->state == 0;
}
