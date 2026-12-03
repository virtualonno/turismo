#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gtmain_internal.h"

void draw_flat_triangle(char *ot, unsigned int *verts, unsigned int color)
{
    unsigned int **pp = &g_gtmain_prim_alloc_ptr;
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

/* Draws a 12-wide arrow pointing up, its tip at (x, y). */

void draw_arrow_up_gtmain(int ot, int x, int y, int color)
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
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_up\ndraw_arrow_up = draw_arrow_up_gtmain\n");

/* Draws a 12-wide arrow pointing down, its tip at (x, y). */

void draw_arrow_down_gtmain(int ot, int x, int y, int color)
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
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_down\ndraw_arrow_down = draw_arrow_down_gtmain\n");

/* Draws a 12-high arrow pointing right, its tip at (x, y). */

void draw_arrow_right_gtmain(int ot, int x, int y, int color)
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
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_right\ndraw_arrow_right = draw_arrow_right_gtmain\n");

/* Draws a 12-high arrow pointing left, its tip at (x, y). */

void draw_arrow_left_gtmain(int ot, int x, int y, int color)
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
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_left\ndraw_arrow_left = draw_arrow_left_gtmain\n");

static void emit_gouraud_quad(char *ot, unsigned int *xy, struct GpuRgba *rgb)
{
    unsigned int **pp = &g_gtmain_prim_alloc_ptr;
    unsigned int *p = *pp;
    unsigned int prev_link;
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
    LWL_OFF(prev_link, ot + 2, 0);
    SWL_OFF(p8, ot, 2);
    SWL_OFF(prev_link, p, 2);
    *pp = p + 9;
}

/* Adds a POLY_G4 rectangle shaded from (r0,g0,b0) along its top edge to
   (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */


#define POLY_G4_CODE 0x38

static void emit_gouraud_quad();

void draw_vertical_gradient(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    DVECTOR corners[4];
    short right;
    short bottom;
    union {
        CVECTOR rgb;
        unsigned int word;
    } colors[4];

    corners[0].vy = y;
    corners[1].vy = y;
    bottom = y + h;
    corners[0].vx = x;
    corners[2].vx = x;
    corners[2].vy = bottom;
    corners[3].vy = bottom;
    /* Only the first vertex carries the GPU command byte. */
    colors[0].rgb.cd = POLY_G4_CODE;
    colors[0].rgb.r = r0 * bright >> 8;
    colors[0].rgb.g = g0 * bright >> 8;
    colors[0].rgb.b = b0 * bright >> 8;
    colors[2].rgb.r = r1 * bright >> 8;
    colors[2].rgb.g = g1 * bright >> 8;
    colors[2].rgb.b = b1 * bright >> 8;
    right = x + w;
    corners[1].vx = right;
    corners[3].vx = right;
    colors[1] = colors[0];
    colors[3] = colors[2];
    emit_gouraud_quad(ot, corners, colors);
}
asm("\t.globl\tdraw_gradient_rect\ndraw_gradient_rect = draw_vertical_gradient\n");
