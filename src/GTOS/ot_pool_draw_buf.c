#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"

u_long *ot_pool_tail(int idx);
void ot_pool_draw_buf(int pool_index)
{
    u_long *ot;

    ot = ot_pool_tail(pool_index);
    DrawOTag(ot);
}
