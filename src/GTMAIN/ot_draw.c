#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmain_internal.h"
#include "ot_last_tag.h"

void ot_draw(int pool_index)
{
    u_long *last_tag;

    last_tag = gtmain_ot_last_tag(pool_index);
    DrawOTag(last_tag);
}
