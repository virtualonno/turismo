#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font_glyph.h"
#include "gt_render.h"

extern unsigned int *g_gpu_pkt_ptr;

int font_mono_putc(int ch)
{
    unsigned char uc = ch;
    BitmapFontState *fs = &g_gtos_font_state;
    int origin = fs->origin_xy;
    GlyphPair *glyph = fs->glyphs;
    int cursor = fs->cursor_x;
    int pitch = fs->pitch;
    int x = (int)((unsigned int)origin << 16);
#if defined(VERSION_US) || defined(VERSION_EU)
    int y = origin;
#else
    int y = origin >> 16;
#endif
    unsigned int uv_size;
    unsigned int offset;
    int height;

#if defined(VERSION_US) || defined(VERSION_EU)
    glyph += uc;
    y >>= 16;
    uv_size = glyph->w0;
    offset = glyph->w1;
    height = uv_size >> 24;
    x >>= 16;
#else
    x >>= 16;
    glyph += uc;
    uv_size = glyph->w0;
    offset = glyph->w1;
    height = uv_size >> 24;
#endif
    if (height != 0) {
        int width = (uv_size >> 16) & 255;
        int px = x + (offset & 0xff) + cursor;
#if defined(VERSION_US) || defined(VERSION_EU)
        int py = y + ((offset >> 8) & 0xff) - 4;
#endif
        SPRT *p = (SPRT *)g_gpu_pkt_ptr;
        void *ot = fs->ot;
        unsigned int color = fs->color;
        unsigned short clut = fs->clut;
        unsigned int ot_next;
        unsigned int link;

        p->tag = 4 << 24;
        *(unsigned int *)&p->r0 = color;
        p->x0 = px;
#if defined(VERSION_US) || defined(VERSION_EU)
        p->y0 = py;
#else
        p->y0 = y + ((offset >> 8) & 0xff);
#endif
        p->w = width;
        p->h = height;
        *(unsigned short *)&p->u0 = uv_size;
        p->clut = clut;
        link = (unsigned int)p << 8;
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, p, 2);
        fs->ot = p;
        g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    }
    fs->cursor_x = cursor + pitch;
    return 0;
}
