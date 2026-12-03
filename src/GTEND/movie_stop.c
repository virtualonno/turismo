/* Movie: stop the MDEC slice decoder and the CD stream. */
#include "movie.h"
#include "mdec_slice.h"

extern Movie *g_gtend_active_movie_ctx_buf;
void mdec_slice_stop(MdecSlice *m);
void xa_request_stop();

void movie_stop(void)
{
    mdec_slice_stop(&g_gtend_active_movie_ctx_buf->slice);
    xa_request_stop();
}
