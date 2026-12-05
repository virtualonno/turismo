#include "boot_internal.h"


int splash_fill_black(void)
{
    return add_fullscreen_fill(g_boot_splash_ot_node.cur, 0);
}

unsigned int *g_boot_prim_buf_cur;
