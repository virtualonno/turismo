/* VRAM destinations (x, y) for the two alternating ending-movie decode buffers. */

#include "ending/ending_decls.h"
short k_gtend_movie_vram_coords[2][2] = {
    { 640, 0 },
    { 640, 256 },
};
