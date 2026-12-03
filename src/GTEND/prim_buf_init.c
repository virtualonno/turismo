/* GPU packet buffers: set the two frame buffers' packet areas and their size. */
#include "gtend_internal.h"

void prim_buf_init(int buf0, int buf1, int size)
{
    /* post-increment pointer keeps both buffer stores on one base register */
    int *p = g_gtend_gpu_pkt_bufs_buf;

    *p++ = buf0;
    *p = buf1;
    g_gtend_gpu_pkt_buf_size = size;
}
