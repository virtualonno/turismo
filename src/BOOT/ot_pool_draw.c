#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "boot_internal.h"

u_long *ot_pool_tail(int idx);

void ot_pool_draw(int pool_idx)
{
    int ot_tail;

    ot_tail = ot_pool_tail(pool_idx);
    DrawOTag(ot_tail);
}
