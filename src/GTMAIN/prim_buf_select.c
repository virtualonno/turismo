#include "gtmain_internal.h"

extern int g_gtmain_prim_buf_end;
extern int g_gtmain_prim_buf_idx;

int prim_buf_select(int buf_idx)
{
    int base;
    int v2;
    int v3;

    base = ((int *)&g_gtmain_prim_buf_bases)[buf_idx];
    v2 = g_gtmain_prim_buf_size;
    g_gtmain_prim_buf_idx = buf_idx;
    g_gtmain_prim_alloc_ptr = base;
    v3 = base + v2;
    g_gtmain_prim_buf_end = v3;
    return v3;
}
