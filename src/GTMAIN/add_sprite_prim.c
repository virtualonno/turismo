#include "gt_render.h"
#include "gtmain_internal.h"


void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0)
{
    struct Sprt *p = g_gtmain_prim_alloc_ptr;

    p->tag = 0x04000000;
    p->rgb0 = rgb0 ^ 0x65000000;
    p->xy0 = xy0;
    p->uv0 = uv0;
    p->wh = wh;
    ADD_PRIM(ot, p);
    g_gtmain_prim_alloc_ptr = p + 1;
    return p;
}
asm("\t.globl\tadd_sprt\nadd_sprt = add_sprite_prim\n");
