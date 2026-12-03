/* GPU packet buffers: sets the two buffers' bases and the size each may fill. */
extern char *g_gpu_pkt_bases[2];
extern int g_gpu_pkt_pool_size;

void prim_buf_init(char *pool0, char *pool1, int size)
{
    char **bases = g_gpu_pkt_bases;

    *bases++ = pool0;
    *bases = pool1;
    g_gpu_pkt_pool_size = size;
}
