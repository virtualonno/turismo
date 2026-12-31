#include "movie/movie.h"
#include "ending/ending_decls.h"

/* Common storage block 4: ending movie playback context. */


Movie g_gtend_movie_work;

/* Common storage block 5: movie slice/run-level buffers and ready flag. */

char *g_gtend_movie_slice_buf;
void *g_gtend_movie_rl_buf;
char g_gtend_movie_frame_ready;
