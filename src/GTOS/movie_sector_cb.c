#include <sys/types.h>
#include <libpress.h>
#include "movie.h"
#include "gtos_internal.h"
/* Movie: the CD sector callback.  Reads the sector into the ring at once while the MDEC is
   idle, else leaves it pending for the slice decoder; returns 1 once the last frame has arrived. */
#include "mdec_slice.h"
#include "movie_ring.h"

int movie_ring_push_sector(MovieRing *ring);

int movie_sector_cb(void)
{
    Movie *movie;
    unsigned char state;
    int flags;
    int ret;

    movie = g_gtos_mdec_work_ptr;
    state = movie->slice.state;
    flags = movie->ring.flags;
    if (state != 0) {
        ret = movie_ring_push_sector(&movie->ring);
    } else {
        movie->ring.flags = flags | MOVIE_RING_SECTOR_PENDING;
        ret = (unsigned int)flags >> 2 & 1;
    }
    return ret;
}

void mdec_slice_reset(MdecSlice *m);
void mdec_slice_step(MdecSlice *slice, int *ring_flags);
void movie_ring_clear(MovieRing *ring);
void movie_ring_reset(MovieRing *ring);
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_set_loop(int);
#else
void xa_set_loop_jp(int);
#endif

void movie_dct_out_callback(void)
{
    Movie *movie = g_gtos_mdec_work_ptr;

    mdec_slice_step(&movie->slice, movie);
}

void movie_init(Movie *movie, int is24)
{
    movie_ring_clear(&movie->ring);
    mdec_slice_reset(&movie->slice);
    movie->slice.is24 = is24;
    g_gtos_mdec_work_ptr = movie;
}

void movie_set_ring(int capacity, u_long **frames)
{
    Movie *movie = g_gtos_mdec_work_ptr;

    movie->ring.capacity = capacity;
    movie->ring.frames = frames;
}

void movie_set_rl_buffers(u_long *buf0, u_long *buf1)
{
    Movie *movie = g_gtos_mdec_work_ptr;

    movie->rl_buf[0] = buf0;
    movie->rl_buf[1] = buf1;
}

void movie_set_slice_buffers(int buf0, int buf1)
{
    Movie *movie = g_gtos_mdec_work_ptr;

    movie->slice.slice_buf[0] = buf0;
    movie->slice.slice_buf[1] = buf1;
}

void movie_set_sectors(int first, int count)
{
    int start = first;

    xa_stream_set_mode(0x80);
    xa_stream_set_filter(1, 7);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_set_loop(0);
#else
    xa_set_loop_jp(0);
#endif
    first += count;
    xa_stream_set_range(start, first - 1, -2);
}

void movie_start(void)
{
    Movie *movie;

    xa_set_sector_cb(movie_sector_cb);
    DecDCToutCallback(movie_dct_out_callback);
    movie = g_gtos_mdec_work_ptr;
    movie_ring_reset(&movie->ring);
    movie->rl = 0;
}
