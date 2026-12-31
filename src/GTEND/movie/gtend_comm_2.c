/* Common storage block 2: ending movie display delay counter. */

#include "ending/ending_decls.h"
char g_gtend_movie_show_delay;

/* Common storage block 3: ending movie frame ring buffer pointers. */

void *g_gtend_movie_ring_bufs[4];
