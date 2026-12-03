#include <sys/types.h>
#include <libpress.h>
#include "movie.h"
#include "gtos_internal.h"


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


int movie_ring_take_frame(MovieRing *);
void movie_ring_release_frame(MovieRing *);

int movie_vlc_frame(Movie *movie, int x, int y)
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
