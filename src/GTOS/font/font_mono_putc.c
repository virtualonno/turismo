#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font/font_glyph.h"
#include "graphics/gt_render.h"
#include "graphics/ordering_table.h"


int font_mono_putc(int ch)
{
    unsigned char uc = ch;
    BitmapFontState *fs = &g_gtos_font_state;
    int origin = fs->origin_xy;
    GlyphPair *glyph = fs->glyphs;
    int cursor = fs->cursor_x;
    int pitch = fs->pitch;
    int x = (int)((unsigned int)origin << 16);
#if GT_LOCALE_WEST
    int y = origin;
#else
    int y = origin >> 16;
#endif
    unsigned int uv_size;
    unsigned int offset;
    int height;

    FONT_GLYPH_FETCH(glyph, uc, x, y, uv_size, offset, height, w0, w1);
    if (height != 0) {
        int width = (uv_size >> 16) & 255;
        int px = x + (offset & 0xff) + cursor;
        FONT_GLYPH_Y_PRE(py, y, offset);
        SPRT *p = (SPRT *)g_gpu_pkt_ptr;
        void *ot = fs->ot;
        unsigned int color = fs->color;
        unsigned short clut = fs->clut;
        unsigned int ot_next;
        unsigned int link;

        p->tag = 4 << 24;
        *(unsigned int *)&p->r0 = color;
        p->x0 = px;
        p->y0 = FONT_GLYPH_Y_VAL(py, y, offset);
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
