#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include "mdec_slice.h"
#include "gt_crt.h"
#include "movie_ring.h"
/* MDEC slice decoder: clear a decoder and mark it idle. */


void mdec_slice_reset(MdecSlice *m)
{
    crt_memset(m, 0, 0x1c);
    m->state = 1;
}

/* MDEC slice decoder: size the slices for a picture of width by height pixels. */

void mdec_slice_set_size(MdecSlice *m, int width, int height)
{
    int stride;

    width = (width + 15) >> 4;
    height = (height + 15) & -16;
    m->slices = width;
    if (m->is24 == 0) {
        stride = height * 8;
        width = 16;
    } else {
        stride = height * 12;
        width = 24;
    }
    m->w = width;
    m->h = height;
    m->slice_words = stride;
}

void mdec_slice_start(MdecSlice *m, int x, int y, int rl)
{
    unsigned char is24;
    unsigned short slices;

    is24 = m->is24;
    slices = m->slices;
    m->state = 0;
    m->slices_left = slices;
    if (is24 != 0) {
        m->x = x * 3 >> 1;
    } else {
        m->x = x;
    }
    m->y = y;
    DecDCTReset(1);
    if (is24 == 0) {
        DrawSync(0);
    }
    DecDCTin(rl, is24 & 1);
    DecDCTout(m->slice_buf[slices & 1], m->slice_words);
}

/* MDEC slice decoder: reset the MDEC and ask the slice loop to stop. */


void mdec_slice_abort(MdecSlice *m)
{
    DecDCTReset(1);
    m->state = 2;
}

int movie_ring_push_sector(MovieRing *ring);

void mdec_slice_step(MdecSlice *slice, int *ring_flags)
{
    int cnt = slice->slices_left;
    unsigned char is24 = slice->is24;
    int flg;

    LoadImage(slice, slice->slice_buf[cnt & 1]);
    cnt--;
    slice->slices_left = cnt;
    slice->x += slice->w;
    flg = *ring_flags;
    if (flg & 8) {
        flg &= ~8;
        *ring_flags = flg;
        movie_ring_push_sector(ring_flags);
    }
    if (cnt == 0) {
        slice->state = 1;
        if (slice->callback != 0) {
            slice->callback();
        }
    } else if (slice->state != 0) {
        slice->state = 1;
    } else {
        if (is24 == 0) {
            DrawSync(0);
        }
        DecDCTout(slice->slice_buf[cnt & 1], slice->slice_words);
    }
}
