#include <sys/types.h>
#include <libpress.h>
#include "movie/mdec_slice.h"
#include "../gtend_internal.h"
#include "movie/movie.h"


void movie_decode_start(MdecSlice *slice, int x, int y, u_long *bs)
{
    unsigned char is24;
    unsigned short count;
    int last;

    is24 = slice->is24;
    count = slice->slices;
    slice->state = 0;
    slice->slices_left = count;
    if (is24 != 0) {
        slice->x = (x * 3) >> 1;
    } else {
        slice->x = x;
    }
    slice->y = y;
    DecDCTReset(1);
    DecDCTin(bs, is24 & 1);
    last = count - 1;
    DecDCTout(movie_slice_buf_ptr(&((u_long (*)[0x1400 / 4])g_gtend_movie_slice_buf)[last]), slice->slice_words);
}
