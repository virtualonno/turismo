#include "gt_render.h"
#include "gtos_internal.h"
#include "font_glyph.h"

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

typedef union {
    struct GpuRgba rgba;
    struct {
        unsigned char r, g, b, cd;
    } c;
    unsigned int word;
} GtosGpuRgbaWord;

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
} GtosPolyG4Pkt;

static void add_poly_g4(char *ot, unsigned int *xy, GtosGpuRgbaWord *rgb)
{
    unsigned int **pp = &g_gpu_pkt_ptr;
    GtosPolyG4Pkt *p = (GtosPolyG4Pkt *)*pp;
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
    p8 = (unsigned int)p << 8;
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(ot_next)
        : "r"(ot + 2), "r"(p8), "r"(ot), "r"(p)
        : "memory"
    );
    *pp = (unsigned int *)(p + 1);
}
static void add_poly_g4();

/* Adds a POLY_G4 (code 0x38) rectangle shaded from (r0,g0,b0) along its top edge
   to (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    short xy[8];
    GtosGpuRgbaWord rgb[4];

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

#if defined(VERSION_US) || defined(VERSION_EU)
    y -= 4;
#endif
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
#if defined(VERSION_US) || defined(VERSION_EU)
        code &= 0xff;
#endif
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
            sh = (unsigned int)packet << 8;
            __asm__ volatile("lwl %0, 0(%1)" : "=r"(link) : "r"((char *)head + 2));
            SWL_OFF(sh, head, 2);
            __asm__ volatile("swl %0, 0(%1)" : : "r"(link), "r"((char *)packet + 2) : "memory");
            packet++;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        text++;
        next = *text;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#else
        next = *(signed char *)++text;
        idx = next >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#endif
        x += ((metrics >> 16) & 0xff) - adj + spacing;
        code = next;
    }
    g_gpu_pkt_ptr = (unsigned int *)packet;
}

int draw_spaced_text(int ot, int x, int y, int text, int spacing)
{
    font_draw_string_spaced(&g_gtos_font_state, (void *)ot, x, y, (char *)text, spacing);
}

/* Bitmap font: width of a string drawn with extra spacing between characters. */
int font_string_width(int font, char *s);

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
