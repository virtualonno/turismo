#include "ot_pool.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmenu_internal.h"


void gtmenu_ot_draw(int buf_idx)
{
    u_long *ot;

    ot = gtmenu_ot_last_tag(buf_idx);
    DrawOTag(ot);
}
