#ifndef MOVIE_RING_H
#define MOVIE_RING_H

#include <sys/types.h>
#include "movie/mdec_slice.h"

/* The ring of movie frame buffers CD sectors fill: sectors are written at
   write_index, frames are taken at read_index, and count frames are full. */
typedef struct {
    int flags;
    short read_index;
    short write_index;
    short count;
    short capacity;
    u_long **frames;
    u_long *write_ptr;
    unsigned int frame;     /* number of the frame being received */
    int sector;             /* next sector expected within that frame */
} MovieRing;

#define MOVIE_RING_SKIP 2   /* drop sectors until a frame's first */
#define MOVIE_RING_END 4    /* the last frame has arrived */
#define MOVIE_RING_SECTOR_PENDING 8 /* a sector waits for the MDEC slice to finish */

extern int EnterCriticalSection(void);
extern void ExitCriticalSection(void);

static inline int movie_ring_take_frame_inline(MovieRing *ring)
{
    int index, count, capacity;
    u_long *frame;

    EnterCriticalSection();
    index = ring->read_index;
    count = ring->count;
    capacity = ring->capacity;
    frame = 0;
    if (count != 0) {
        frame = ring->frames[index];
        index++;
        if (index == capacity)
            index = 0;
        ring->read_index = index;
    }
    ExitCriticalSection();
    return (int)frame;
}

void movie_ring_init(MovieRing *ring);

extern void mdec_slice_abort(MdecSlice *m);
extern void mdec_slice_reset(MdecSlice *m);
extern void mdec_slice_start(MdecSlice *m, int x, int y, int rl);
extern void mdec_slice_step(MdecSlice *slice, int *ring_flags);
extern void movie_ring_clear(MovieRing *ring);
extern int movie_ring_dequeue(MovieRing *ring);
extern int movie_ring_push_sector(MovieRing *ring);
extern int movie_ring_read_sector(MovieRing *s);
extern void movie_ring_release(MovieRing *ring);
extern void movie_ring_release_frame(MovieRing *ring);
extern void movie_ring_reset(MovieRing *ring);
extern void movie_ring_start(MovieRing *ring);
extern int movie_ring_take_frame(MovieRing *ring);

#endif
