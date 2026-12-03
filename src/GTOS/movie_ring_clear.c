#include "movie_ring.h"
#include "gt_crt.h"
#include "gtos_internal.h"
/* Movie frame ring: zeroes the ring record. */


void movie_ring_clear(MovieRing *ring)
{
    crt_memset(ring, 0, sizeof(MovieRing));
}

/* Movie frame ring: empties the ring and restarts the CD stream into it. */


void movie_ring_reset(MovieRing *ring)
{
    int flags;
    u_long **frames;
    u_long *first;

    flags = ring->flags;
    frames = ring->frames;
    ring->read_index = 0;
    ring->write_index = 0;
    ring->count = 0;
    ring->flags = flags & 1;
    first = *frames;
    ring->frame = 0;
    ring->sector = 0;
    ring->write_ptr = first;
    cd_stream_restart();
}
