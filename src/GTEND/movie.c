#include <sys/types.h>
#include <libpress.h>
#include <libapi.h>
#include <libcd.h>
#include "mdec_slice.h"
#include "movie.h"
#include "movie_ring.h"
#include "gtend_internal.h"

/* The CD's data-ready hook while a movie plays: reads the sector into the
   frame ring, or while the MDEC decodes sets ring flag 8 and reports whether
   the last frame has arrived. */


extern Movie *g_gtend_active_movie_ctx_buf;
int movie_ring_read_sector(MovieRing *s);

int movie_cd_ready_hook(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;
    unsigned char state = movie->slice.state;
    int flags = movie->ring.flags;
    int result;

    if (state != 0) {
        result = movie_ring_read_sector(&movie->ring);
    } else {
        movie->ring.flags = flags | 8;
        result = (unsigned int)flags >> 2 & 1;
    }
    return result;
}

void mdec_slice_next(MdecSlice *m, int *stream);
void movie_ring_start(MovieRing *ring);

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

/* Movie playback state: 3 when cd_check_xa_status(0) is 0, 1 or 2 while the ring is empty
   (2 once the last frame has arrived), else 1 while the MDEC is decoding. */


int movie_poll_status(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;
    MdecSlice *slice = &movie->slice;

    if (cd_check_xa_status(0) == 0) {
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

/* Movie: stop the MDEC slice decoder and the CD stream. */


void mdec_slice_stop(MdecSlice *m);
void xa_request_stop();

void movie_stop(void)
{
    mdec_slice_stop(&((Movie *)g_gtend_active_movie_ctx_buf)->slice);
    xa_request_stop();
}

/* Detach the movie player's CD-ready hook and MDEC output callback. */

void movie_detach_callbacks(void)
{
    cd_set_ready_hook(0);
    DecDCToutCallback(0);
}
/* Movie: size the MDEC slice decoder to the frame and start decoding the
   bitstream bs into the frame's place in VRAM. */

void mdec_slice_set_size(MdecSlice *m, int width, int height);
void movie_decode_start(MdecSlice *slice, int x, int y, u_long *bs);

static void movie_kick_mdec(Movie *movie, u_long *bs)
{
    MdecSlice *slice;

    slice = &movie->slice;
    mdec_slice_set_size(slice, movie->w, movie->h);
    movie_decode_start(slice, movie->x, movie->y, bs);
}
/* Decode a queued movie frame into a run-level buffer. */
int movie_ring_dequeue(MovieRing *ring);
void movie_ring_release(MovieRing *ring);

int movie_decode_frame_gtend(Movie *movie, int x, int y)
{
    unsigned short *frame;
    u_long *rl;
    u_long *other_rl;

    frame = (unsigned short *)movie_ring_dequeue(&movie->ring);
    movie->x = x;
    movie->y = y;
    movie->w = frame[2];
    movie->h = frame[3];
    rl = movie->rl_buf[0];
    other_rl = movie->rl_buf[1];
    movie->rl_buf[1] = rl;
    movie->rl = rl;
    movie->rl_buf[0] = other_rl;
    mdec_decode_bitstream(frame, (unsigned short *)rl);
    movie_ring_release(&movie->ring);
    return (int)rl;
}
/* Advance the movie one frame: hand the previously decoded run-level buffer to the
   MDEC, then decode the next frame for screen position (x, y). */

static int movie_step_pipelined(int x, int y)
{
    Movie *rec;
    u_long *rl;

    rec = (Movie *)g_gtend_active_movie_ctx_buf;
    rl = rec->rl;
    if (rl != 0) {
        movie_kick_mdec(rec, rl);
    }
    return movie_decode_frame_gtend(rec, x, y);
}
/* Decodes the next queued movie frame for screen position (x, y) and hands it
   straight to the MDEC. */

void movie_decode_and_kick(int x, int y)
{
    Movie *rec;
    u_long *rl;

    rec = g_gtend_active_movie_ctx_buf;
    rl = (u_long *)movie_decode_frame_gtend(rec, x, y);
    movie_kick_mdec(rec, rl);
}

int cd_check_xa_status(int advance_state)
{
    int ret;

    if (cd_poll_disc_ready() != 0) {
        return 3;
    }
    ret = 2;
    EnterCriticalSection();
    switch (*(unsigned char *)&g_gtend_cd_cmd_state) {
    case 0:
        ret = 0;
        break;
    case 0x10:
        if (advance_state != 0) {
            *(char *)&g_gtend_cd_cmd_state = 0xf;
            CdControlF(0x10, 0);
        }
        ret = 1;
        break;
    }
    ExitCriticalSection();
    return ret;
}
