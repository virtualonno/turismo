#ifndef MOVIE_DECODE_H
#define MOVIE_DECODE_H

#include <sys/types.h>
#include <libpress.h>
#include "mdec_slice.h"

extern void movie_decode_start(MdecSlice *slice, int x, int y, u_long *bs);

#endif
