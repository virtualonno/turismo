#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gt_crt.h"
#include "movie_ring.h"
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

/* Movie frame ring: reads the CD sector that has just arrived into the ring;
   returns 1 once the last frame has arrived. */

struct MovieSectorHeader {
    unsigned short magic;
    unsigned short type;
    unsigned short sector;
    unsigned short sectors;
    unsigned int frame;
    unsigned int after_frame_reserved;
    unsigned int last_frame;
    unsigned int tail_reserved[3];
};

/* The XA subheader, then the movie header, as CdGetSector reads them. */
struct MovieSector {
    unsigned int subheader[2];
    struct MovieSectorHeader header;
};

int movie_ring_push_sector(MovieRing *ring)
{
    struct MovieSector sector;
    struct MovieSectorHeader *header;
    int flags, current;
    unsigned int frame, incoming, last_frame;
    u_long *dst, *next;
    short index, count, capacity;
    int chunk, chunks;

    int magic, type;

    CdGetSector(&sector, 10);
    magic = sector.header.magic;
    type = sector.header.type;
    header = &sector.header;
    if (magic != 0x160 || type != 0x5349)
        return 0;

    flags = ring->flags;
    current = ring->sector;
    frame = ring->frame;
    dst = ring->write_ptr;
    index = ring->write_index;
    count = ring->count;
    last_frame = header->last_frame & 0x3fffffff;
    capacity = ring->capacity;
    incoming = header->frame;
    chunk = header->sector;
    chunks = header->sectors;
    next = dst;
    if (chunk == 0) {
        flags &= ~MOVIE_RING_SKIP;
        if (count == capacity)
            goto skip;
        frame = incoming;
        dst = ring->frames[index];
        current = 0;
    } else if ((flags & MOVIE_RING_SKIP) || frame != incoming || current != chunk) {
    skip:
        flags |= MOVIE_RING_SKIP;
        if (incoming >= last_frame)
            flags |= MOVIE_RING_END;
        goto done;
    }

    current++;
    next = dst + 504;
    if (chunk == chunks - 1) {
        index++;
        count++;
        if (index == capacity)
            index = 0;
        next = ring->frames[index];
        if (incoming >= last_frame)
            flags |= MOVIE_RING_END;
    }
    CdGetSector(dst, 504);

done:
    ring->flags = flags;
    ring->sector = current;
    ring->frame = frame;
    ring->write_ptr = next;
    ring->write_index = index;
    ring->count = count;
    if (flags & MOVIE_RING_END)
        return 1;
    return 0;
}

/* Movie frame ring: takes the next full frame, or 0 when none is ready. */

int movie_ring_take_frame(MovieRing *ring)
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

/* Movie frame ring: give back the frame last taken, with interrupts disabled. */

void movie_ring_release_frame(MovieRing *ring)
{
    int count;

    EnterCriticalSection();
    count = ring->count;
    if (count != 0) {
        count--;
    }
    ring->count = count;
    ExitCriticalSection();
}
