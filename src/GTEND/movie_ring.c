#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gt_crt.h"
#include "movie_ring.h"
#include "gtend_internal.h"

void movie_ring_init(MovieRing *ring)
{
    crt_memset(ring, 0, sizeof(*ring));
}

/* Movie ring: empty the ring of frames, keeping only flag bit 0, and start the
   CD stream. */

void movie_ring_start(MovieRing *ring)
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
    xa_play();
}

typedef struct {
    unsigned short magic0;
    unsigned short magic1;
    unsigned short chunk;
    unsigned short total_chunks;
    unsigned int frame;
    unsigned int after_frame_reserved;
    unsigned int end_frame;
    unsigned int tail_reserved;
} StrHdr;

int movie_ring_read_sector(MovieRing *s)
{
    union {
        int words[10];
        unsigned short shorts[20];
    } raw;
    StrHdr *hdr;
    unsigned int m0, m1;

    CdGetSector(raw.words, 10);
    m0 = raw.shorts[4];
    m1 = raw.shorts[5];
    hdr = (StrHdr *)&raw.words[2];
    if (!(m0 == 0x160 && m1 == 0x5349)) {
        return 0;
    }
    {
        int flags;
        int cur_chunk;
        unsigned int cur_frame;
        int dst;
        int next_dst;
        short idx;
        short count;
        short max;
        unsigned int end_frame;
        unsigned int frame;
        int chunk;
        int total_chunks;
        end_frame = hdr->end_frame & 0x3fffffff;
        flags = s->flags;
        cur_chunk = s->sector;
        cur_frame = s->frame;
        dst = (int)s->write_ptr;
        idx = s->write_index;
        count = s->count;
        max = s->capacity;
        frame = hdr->frame;
        chunk = hdr->chunk;
        total_chunks = hdr->total_chunks;
        next_dst = dst;

        if (chunk == 0) {
            flags &= ~2;
            if (count == max) {
                goto drop;
            }
            cur_frame = frame;
            dst = (int)s->frames[idx];
            cur_chunk = 0;
        } else {
            if ((flags & 2) || cur_frame != frame || cur_chunk != chunk) {
            drop:
                flags |= 2;
                if (frame >= end_frame) {
                    flags |= 4;
                }
                goto done;
            }
        }

        cur_chunk++;
        next_dst = dst + 0x7e0;
        if (chunk == total_chunks - 1) {
            idx++;
            count++;
            if (idx == max) {
                idx = 0;
            }
            next_dst = (int)s->frames[idx];
            if (frame >= end_frame) {
                flags |= 4;
            }
        }
        CdGetSector((void *)dst, 504);

    done:
        s->flags = flags;
        s->sector = cur_chunk;
        s->frame = cur_frame;
        s->write_ptr = (u_long *)next_dst;
        s->write_index = idx;
        s->count = count;
        {
            int ret = flags & 4;
            return ret != 0;
        }
    }
}

/* Movie frame ring: takes the next full frame, or 0 when none is ready. */


int movie_ring_dequeue(MovieRing *ring)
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

/* Releases the movie frame just decoded: one frame fewer queued in the ring. */


void movie_ring_release(MovieRing *ring)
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
