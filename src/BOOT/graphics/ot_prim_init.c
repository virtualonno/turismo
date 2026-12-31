#include "../boot_internal.h"

/* Sets up the pair of ordering tables, len entries each, and clears both. */

enum {
    BOOT_OT_INIT_CLEAR_BOTH = 2
};

void ot_init(int ot0, int ot1, int len)
{
    ot_pool_init((unsigned long *)ot0, (unsigned long *)ot1, len);
    ot_clear_disp(BOOT_OT_INIT_CLEAR_BOTH);
}

/* Sets the two primitive buffers the splash draws into, one per display buffer. */

void prim_buf_init(char *pool0, char *pool1, int size)
{
    g_boot_prim_buf_base[0] = (int)pool0;
    g_boot_prim_buf_base[1] = (int)pool1;
    g_boot_prim_buf_size = size;
}

char *g_boot_cd_read_dst;
