#include "gt_config.h"
#include "graphics/gouraud_quad.h"
#include "../gtos_internal.h"
#include "font/font_glyph.h"
#include "hw/psx_intrinsics.h"
#include "graphics/gpu_prim_helpers.h"

void add_poly_f3(char *ot, unsigned int *verts, unsigned int color)
{
    char **pp = &g_gpu_pkt_ptr;
    unsigned int *p = *pp;
    unsigned int prev_tag;
    unsigned int link = (unsigned int)((unsigned long)p << 8);
    p[0] = 0x04000000;
    p[1] = (color & 0x00ffffff) | 0x20000000;
    p[2] = verts[0];
    p[3] = verts[1];
    p[4] = verts[2];
    LWL_OFF(prev_tag, (char *)ot + 2, 0);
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

static void add_poly_g4(char *ot, unsigned int *xy, GpuRgbaWord *rgb)
{
    char **pp = &g_gpu_pkt_ptr;
    GouraudQuadPacket *p = (GouraudQuadPacket *)*pp;
    unsigned int ot_next;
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
    p8 = (unsigned int)((unsigned long)p << 8);
    PSX_LINK_U32_UNALIGNED(ot_next, (char *)ot + 2, p8, ot, p);
    *pp = p + 1;
}

/* Adds a POLY_G4 (code 0x38) rectangle shaded from (r0,g0,b0) along its top edge
   to (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    short xy[8];
    GpuRgbaWord rgb[4];

    rgb[0].c.cd = 0x38;
    rgb[0].c.r = (r0 * bright) >> 8;
    rgb[0].c.g = (g0 * bright) >> 8;
    rgb[0].c.b = (b0 * bright) >> 8;
    rgb[2].c.r = (r1 * bright) >> 8;
    rgb[2].c.g = (g1 * bright) >> 8;
    rgb[2].c.b = (b1 * bright) >> 8;
    rgb[1].word = rgb[0].word;
    rgb[3].word = rgb[2].word;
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

/* Proportional bitmap text: glyph sprites linked into an ordering table entry,
   advanced by each glyph's width, its kerning against the next and a spacing. */

static void font_draw_string_spaced(BitmapFontState *font, void *ot, int x, int y, char *text, int spacing)
{
    void *head;
    GlyphPacket *packet;
    GlyphPair *glyphs;
    unsigned int **kern;
    unsigned int color;
    int code;
    unsigned short tpage;

    FONT_GLYPH_SPACED_Y_BIAS(y);
    head = add_tpage((unsigned short *)font, ot);
    packet = (GlyphPacket *)g_gpu_pkt_ptr;
    glyphs = font->glyphs;
    kern = font->kerns;
    color = font->color;
    code = *text;
    tpage = font->clut;
    while (code != 0) {
        unsigned int uvSize, metrics, height;
        int next, idx, shift, adj;
        FONT_GLYPH_MASK_CODE(code);
        uvSize = glyphs[code].w0;
        metrics = glyphs[code].w1;
        height = uvSize >> 24;
        if (height != 0) {
            unsigned int link;
            unsigned int sh;
            packet->tag = 0x04000000;
            packet->y = y + ((metrics >> 8) & 0xff);
            packet->w = (uvSize >> 16) & 0xff;
            packet->color = color;
            packet->x = x;
            packet->h = height;
            packet->uv = uvSize;
            packet->tpage = tpage;
            sh = (unsigned int)((unsigned long)packet << 8);
            PSX_READ_U32_UNALIGNED(link, (char *)head + 2, 0);
            SWL_OFF(sh, head, 2);
            PSX_WRITE_U32_UNALIGNED_OBJECT(link, packet, 2);
            packet++;
        }
        FONT_SPACED_KERN_STEP(text, next, idx, shift, adj, kern, code);
        x += ((metrics >> 16) & 0xff) - adj + spacing;
        code = next;
    }
    g_gpu_pkt_ptr = packet;
}

void draw_spaced_text(unsigned int *ot, int x, int y, const char *text, int spacing)
{
    font_draw_string_spaced(&g_gtos_font_state, ot, x, y, (char *)text, spacing);
}

/* Bitmap font: width of a string drawn with extra spacing between characters. */

int font_text_width_spaced(int font, char *str, int spacing)
{
    int len;
    char *p;

    len = 0;
    if (*str != 0) {
        p = str;
        do {
            ++p;
            ++len;
        } while (*p != 0);
    }
    return font_string_width(font, str) + len * (spacing - 1);
}
