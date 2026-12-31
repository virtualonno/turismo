#include "gt_crt.h"
#include "movie/mdec_slice.h"
#include "../gtend_internal.h"
/* Resets a movie slice record to idle. */

void mdec_slice_init(MdecSlice *slice)
{
    crt_memset(slice, 0, sizeof(*slice));
    slice->state = 1;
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
