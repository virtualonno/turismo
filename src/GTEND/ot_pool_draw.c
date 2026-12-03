#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtend_internal.h"

void ot_pool_draw(int pool_index)
{
    int ot_tail;

    ot_tail = ot_pool_tail(pool_index);
    DrawOTag(ot_tail);
}
