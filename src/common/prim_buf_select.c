/* GPU packet buffers: start filling buffer idx, from its base up to base + size. */
extern char *g_gpu_pkt_bases[2];
extern int g_gpu_pkt_pool_size;
extern void *g_gpu_pkt_ptr;
extern char *g_gpu_pkt_end;
extern int g_gpu_pkt_buf_idx;

void prim_buf_select(int idx)
{
    char *base;
    int size;

    base = g_gpu_pkt_bases[idx];
    size = g_gpu_pkt_pool_size;
    g_gpu_pkt_buf_idx = idx;
    g_gpu_pkt_ptr = base;
    g_gpu_pkt_end = base + size;
}
