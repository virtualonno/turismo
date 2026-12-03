#include "gt_render.h"
#include "gtos_internal.h"

void add_poly_f3(char *ot, unsigned int *verts, unsigned int color)
{
    unsigned int **pp = &g_gpu_pkt_ptr;
    unsigned int *p = *pp;
    unsigned int prev_tag;
    unsigned int link = (unsigned int)p << 8;
    p[0] = 0x04000000;
    p[1] = (color & 0x00ffffff) | 0x20000000;
    p[2] = verts[0];
    p[3] = verts[1];
    p[4] = verts[2];
    LWL_OFF(prev_tag, ot + 2, 0);
    SWL_OFF(link, ot, 2);
    SWL_OFF(prev_tag, p, 2);
    *pp = p + 5;
}

void draw_arrow_up(int ot, int x, int y, int color)
{
    short xy[8];
    int bottom;

    xy[1] = y;
    bottom = y + 6;
    xy[0] = x;
    xy[2] = x + 6;
    xy[3] = bottom;
    xy[4] = x - 6;
    xy[5] = bottom;
    add_poly_f3((char *)ot, (unsigned int *)xy, color);
}

/* A downward arrowhead, 12 pixels wide, with its tip at (x, y). */

void draw_arrow_down(int ot, int x, int y, int color)
{
    int top;
    short xy[8];

    top = y - 6;
    xy[0] = x - 6;
    xy[1] = top;
    xy[2] = x + 6;
    xy[3] = top;
    xy[4] = x;
    xy[5] = y;
    add_poly_f3((char *)ot, (unsigned int *)xy, color);
}

/* A rightward arrowhead, 12 pixels high, with its tip at (x, y). */

void draw_arrow_right(int ot, int x, int y, int color)
{
    int left;
    short xy[8];

    left = x - 6;
    xy[0] = left;
    xy[1] = y - 6;
    xy[2] = x;
    xy[3] = y;
    xy[4] = left;
    xy[5] = y + 6;
    add_poly_f3((char *)ot, (unsigned int *)xy, color);
}

/* A leftward arrowhead, 12 pixels high, with its tip at (x, y). */

void draw_arrow_left(int ot, int x, int y, int color)
{
    short xy[8];
    int right;

    xy[0] = x;
    right = x + 6;
    xy[1] = y;
    xy[2] = right;
    xy[3] = y - 6;
    xy[4] = right;
    xy[5] = y + 6;
    add_poly_f3((char *)ot, (unsigned int *)xy, color);
}

static void add_poly_g4(char *ot, unsigned int *xy, struct GpuRgba *rgb)
{
    unsigned int **pp = &g_gpu_pkt_ptr;
    unsigned int *p = *pp;
    unsigned int ot_next;
    unsigned int p8;
    p[0] = 0x08000000;
    p[2] = xy[0];
    p[1] = *(unsigned int *)&rgb[0];
    p[4] = xy[1];
    *(struct GpuRgba *)&p[3] = rgb[1];
    p[6] = xy[2];
    *(struct GpuRgba *)&p[5] = rgb[2];
    p[8] = xy[3];
    *(struct GpuRgba *)&p[7] = rgb[3];
    p8 = (unsigned int)p << 8;
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(ot_next)
        : "r"(ot + 2), "r"(p8), "r"(ot), "r"(p)
        : "memory"
    );
    *pp = p + 9;
}
static void add_poly_g4();

/* Adds a POLY_G4 (code 0x38) rectangle shaded from (r0,g0,b0) along its top edge
   to (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    short xy[8];
    int rgb[4];

    ((unsigned char *)rgb)[3] = 0x38;
    ((unsigned char *)rgb)[0] = (r0 * bright) >> 8;
    ((unsigned char *)rgb)[1] = (g0 * bright) >> 8;
    ((unsigned char *)rgb)[2] = (b0 * bright) >> 8;
    ((unsigned char *)rgb)[8] = (r1 * bright) >> 8;
    ((unsigned char *)rgb)[9] = (g1 * bright) >> 8;
    ((unsigned char *)rgb)[10] = (b1 * bright) >> 8;
    rgb[1] = rgb[0];
    rgb[3] = rgb[2];
    xy[0] = x;
    xy[1] = y;
    xy[2] = x + w;
    xy[3] = y;
    xy[4] = x;
    xy[5] = y + h;
    xy[6] = x + w;
    xy[7] = y + h;
    add_poly_g4(ot, xy, rgb);
}
