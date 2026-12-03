#include "gt_render.h"
#include "gtmain_internal.h"


void *add_tpage_prim(unsigned int *ot, unsigned short tpage)
{
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x01000000;
    link = (unsigned int)p << 8;
    p[1] = 0xe1000000 | tpage;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gtmain_prim_alloc_ptr = p + 2;
    return p;
}
asm("\t.globl\tadd_draw_mode\nadd_draw_mode = add_tpage_prim\n");
