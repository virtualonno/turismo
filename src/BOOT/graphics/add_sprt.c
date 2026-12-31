#include "graphics/gt_render.h"
#include "../boot_internal.h"
/* Adds a textured sprite from the primitive buffer to an ordering table entry. */



unsigned int *add_sprt(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0)
{
    struct Sprt *p = g_boot_prim_buf_cur;

    p->tag = 0x04000000;
    p->rgb0 = rgb0 ^ 0x65000000;   /* 0x65: free-size sprite, raw texture */
    p->xy0 = xy0;
    p->uv0 = uv0;
    p->wh = wh;
    ADD_PRIM(ot, p);
    g_boot_prim_buf_cur = p + 1;
    return p;
}

/* Primitives: adds a texture-page change (GPU command 0xE1) to an ordering-table entry. */


unsigned int *add_dr_tpage(unsigned int *ot, unsigned short tpage)
{
    unsigned int *prim = g_boot_prim_buf_cur;
    unsigned int link;
    unsigned int ot_next;

    prim[0] = 0x01000000;
    link = (unsigned int)prim << 8;
    prim[1] = 0xe1000000 | tpage;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, prim, 2);
    g_boot_prim_buf_cur = prim + 2;
    return prim;
}

int g_boot_cd_lba;
