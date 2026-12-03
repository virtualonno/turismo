#include <sys/types.h>
#include <libpress.h>
#include <libgte.h>
#include <libgpu.h>
#include "mdec_slice.h"
#include "movie_ring.h"
#include "gtend_internal.h"

/* MDEC slice decoder: reset the MDEC and ask the slice loop to stop. */

void mdec_slice_stop(MdecSlice *m)
{
    DecDCTReset(1);
    m->state = 2;
}

/* MDEC slice decoder, run when DecDCTout ends: loads the decoded slice to VRAM and
   decodes the next one, or marks the decoder idle and calls back after the last. */

int movie_ring_read_sector(MovieRing *s);

void mdec_slice_next(MdecSlice *m, int *stream)
{
    int left = m->slices_left;
    LoadImage((RECT *)m, (u_long *)(g_gtend_movie_slice_buf + (left - 1) * 0x1400));
    left--;
    m->slices_left = left;
    m->x += m->w;
    {
        int flags = *stream;
        if (flags & 8) {
            flags &= ~8;
            *stream = flags;
            movie_ring_read_sector((MovieRing *)stream);
        }
    }
    if (!left) {
        m->state = 1;
        if (m->callback != 0) {
            m->callback();
        }
    } else if (m->state != 0) {
        m->state = 1;
    } else {
        DecDCTout((u_long *)(g_gtend_movie_slice_buf + (left - 1) * 0x1400), m->slice_words);
    }
}
