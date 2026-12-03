#include <sys/types.h>
#include <libpress.h>
#include "movie.h"
#include "gtend_internal.h"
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

void movie_kick_mdec(Movie *movie, u_long *bs)
{
    MdecSlice *slice;

    slice = &movie->slice;
    mdec_slice_set_size(slice, movie->w, movie->h);
    movie_decode_start(slice, movie->x, movie->y, bs);
}

/* Decode a queued movie frame into a run-level buffer. */


int movie_ring_dequeue(MovieRing *);
void movie_ring_release(MovieRing *);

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
    int rec;
    int rl;

    rec = g_gtend_active_movie_ctx_buf;
    rl = movie_decode_frame_gtend(rec, x, y);
    movie_kick_mdec(rec, rl);
}
