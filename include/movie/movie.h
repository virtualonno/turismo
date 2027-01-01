#ifndef MOVIE_H
#define MOVIE_H

#include <sys/types.h>
#include <libpress.h>

#include "movie/movie_ring.h"
#include "movie/mdec_slice.h"

/* A playing movie: the ring CD sectors fill, the MDEC slice decoder, and
   the frame being shown, w by h pixels at x, y. */
typedef struct {
    MovieRing ring;
    MdecSlice slice;
    u_long *rl_buf[2];      /* run-level buffers frames are decoded into */
    u_long *rl;
    short x;
    short y;
    short w;
    short h;
} Movie;


extern void course_movie_init(void);
extern void mdec_slice_next(MdecSlice *m, int *stream);
extern void mdec_slice_stop(MdecSlice *m);
extern void movie_decode_start(MdecSlice *slice, int x, int y, u_long *bs);
extern void play_opening_movie(void);


extern void mdec_slice_set_size(MdecSlice *m, int width, int height);
extern void movie_init(Movie *movie, int is24);
extern void movie_set_ring(int capacity, u_long **frames);
extern void movie_set_rl_buffers(u_long *buf0, u_long *buf1);
extern Movie g_gtos_preview_movie_ctx;

static __inline__ u_long *movie_slice_buf_ptr(u_long (*slot)[0x1400 / 4])
{
    return *slot;
}

#endif
