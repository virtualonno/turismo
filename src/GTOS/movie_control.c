#include <sys/types.h>
#include <libpress.h>
#include "mdec_slice.h"
#include "movie.h"
#include "movie_ring.h"
#include "gtos_internal.h"

/* Movie: the CD sector callback.  Reads the sector into the ring at once while the MDEC is
   idle, else leaves it pending for the slice decoder; returns 1 once the last frame has arrived. */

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

/* Movie playback state: 3 when xa_get_status(0) is 0, 1 or 2 while the ring is empty
   (2 once the last frame has arrived), else 1 while the MDEC is decoding. */

int movie_poll_status(void)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    MdecSlice *slice = &movie->slice;

    if (xa_get_status(0) == 0) {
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

/* Stops the playing movie: its MDEC slice decoding and its XA audio. */


void mdec_slice_abort(MdecSlice *m);
int xa_stream_request_stop(void);

void movie_abort(void)
{
    mdec_slice_abort(&((Movie *)g_gtos_mdec_work_ptr)->slice);
    xa_stream_request_stop();
}

void movie_stop(void)
{
    xa_set_sector_cb(0);
    DecDCToutCallback(0);
}
/* Movie: sizes the MDEC slice decoder for the current frame and starts it on run-level data rl. */

void mdec_slice_set_size(MdecSlice *m, int width, int height);
void mdec_slice_start(MdecSlice *m, int x, int y, int rl);

void movie_decode_frame_gtend(Movie *movie, int rl)
{
    MdecSlice *slice = &movie->slice;

    mdec_slice_set_size(slice, movie->w, movie->h);
    mdec_slice_start(slice, movie->x, movie->y, rl);
}
/* Decode a queued movie frame into a run-level buffer. */
int movie_ring_take_frame(MovieRing *ring);
void movie_ring_release_frame(MovieRing *ring);

static int movie_vlc_frame(Movie *movie, int x, int y)
{
    unsigned short *frame;
    u_long *rl;
    u_long *next;

    frame = (unsigned short *)movie_ring_take_frame(&movie->ring);
    movie->x = x;
    movie->y = y;
    movie->w = frame[2];
    movie->h = frame[3];
    rl = movie->rl_buf[0];
    next = movie->rl_buf[1];
    movie->rl_buf[1] = rl;
    movie->rl = rl;
    movie->rl_buf[0] = next;
    mdec_vlc_decode(frame, (unsigned short *)rl);
    movie_ring_release_frame(&movie->ring);
    return (int)rl;
}
/* Movie: starts the MDEC on the frame already run-level decoded, then VLC-decodes
   the next frame, to be shown at x, y. */

void movie_decode_then_vlc(int x, int y)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    u_long *rl = movie->rl;

    if (rl != 0) {
        movie_decode_frame_gtend(movie, rl);
    }
    movie_vlc_frame(movie, x, y);
}
/* Movie: VLC-decodes the next frame, to be shown at x, y, then starts the MDEC on it. */

void movie_vlc_then_decode(int x, int y)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    int rl;

    rl = movie_vlc_frame(movie, x, y);
    movie_decode_frame_gtend(movie, rl);
}
