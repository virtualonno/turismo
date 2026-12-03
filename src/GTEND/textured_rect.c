/* Builds a POLY_FT4 textured quad from a screen and a texture rectangle and links it
   into an ordering table. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtend_internal.h"

/* GP0 raw-texture POLY_FT4 command byte (XORed with the caller's CVECTOR word). */
#define GP0_POLY_FT4_RAW_CMD 0x2d000000

typedef struct {
    short u;
    unsigned short v;
} UvSize;


void add_textured_rect(void *ot, unsigned int xy, unsigned int wh, unsigned short uv0,
                       UvSize duv, unsigned int tpage, unsigned int clut, CVECTOR color)
{
    POLY_FT4 *p;
    int x0, w, u0, y0, du, h, tex_v;
    unsigned int ft4_cmd, col, dv, ot_next, link;
    unsigned short tp, cl;

    x0 = xy << 16;
    x0 >>= 16;
    w = wh << 16;
    w >>= 16;
    u0 = uv0 << 16;
    u0 >>= 16;
    ft4_cmd = GP0_POLY_FT4_RAW_CMD;
    y0 = xy >> 16;
    du = duv.u;
    col = *(unsigned int *)&color;
    h = wh >> 16;
    tp = tpage;
    cl = clut;
    tex_v = uv0 >> 16;
    dv = duv.v;

    p = (POLY_FT4 *)g_gtend_prim_buf_cur;
    g_gtend_prim_buf_cur = (unsigned int *)(p + 1);
    link = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");

    setlen(p, 9);
    *(unsigned int *)&p->r0 = col ^ ft4_cmd;
    p->clut = cl;
    p->tpage = tp;
    setXYWH(p, x0, y0, w, h);
    setUVWH(p, u0, tex_v, du, dv);
}
