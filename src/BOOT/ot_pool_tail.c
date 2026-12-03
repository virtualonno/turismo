#include "boot_internal.h"
#include "ordering_table.h"

/* Starts filling primitive buffer idx from its base. */

extern int g_boot_prim_buf_end;
extern int g_boot_prim_buf_idx;

void prim_buf_reset(int idx)
{
    int base;
    int size;

    base = g_boot_prim_buf_base[idx];
    size = g_boot_prim_buf_size;
    g_boot_prim_buf_idx = idx;
    g_boot_prim_buf_cur = base;
    g_boot_prim_buf_end = base + size;
}

/* Ordering-table pool: the last tag of one of the two tables. */

extern struct OtPool g_boot_ot_pool_state;

u_long *ot_pool_tail(int idx)
{
    return g_boot_ot_pool_state.ot[idx] + g_boot_ot_pool_state.limit - 1;
}
