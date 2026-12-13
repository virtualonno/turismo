#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gtmain_internal.h"

void draw_flat_triangle(char *ot, unsigned int *verts, unsigned int color)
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

/* Draws a 12-wide arrow pointing up, its tip at (x, y). */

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
    draw_flat_triangle(ot, xy, color);
}

/* Draws a 12-wide arrow pointing down, its tip at (x, y). */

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
    draw_flat_triangle(ot, xy, color);
}

/* Draws a 12-high arrow pointing right, its tip at (x, y). */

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
    draw_flat_triangle(ot, xy, color);
}

/* Draws a 12-high arrow pointing left, its tip at (x, y). */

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
    draw_flat_triangle(ot, xy, color);
}

typedef union {
    struct GpuRgba rgba;
    unsigned int word;
} GpuRgbaWord;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    struct GpuRgba rgb1;
    unsigned int xy1;
    struct GpuRgba rgb2;
    unsigned int xy2;
    struct GpuRgba rgb3;
    unsigned int xy3;
} PolyG4Pkt;

static void emit_gouraud_quad(char *ot, unsigned int *xy, GpuRgbaWord *rgb)
{
    unsigned int **pp = &g_gpu_pkt_ptr;
    PolyG4Pkt *p = (PolyG4Pkt *)*pp;
    unsigned int prev_link;
    unsigned int p8;
    p->tag = 0x08000000;
    p->xy0 = xy[0];
    p->rgb0 = rgb[0].word;
    p->xy1 = xy[1];
    p->rgb1 = rgb[1].rgba;
    p->xy2 = xy[2];
    p->rgb2 = rgb[2].rgba;
    p->xy3 = xy[3];
    p->rgb3 = rgb[3].rgba;
    p8 = (unsigned int)p << 8;
    LWL_OFF(prev_link, ot + 2, 0);
    SWL_OFF(p8, ot, 2);
    SWL_OFF(prev_link, p, 2);
    *pp = (unsigned int *)(p + 1);
}

/* Adds a POLY_G4 rectangle shaded from (r0,g0,b0) along its top edge to
   (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */

#define POLY_G4_CODE 0x38

void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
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

