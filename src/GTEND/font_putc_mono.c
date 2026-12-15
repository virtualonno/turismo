#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font_glyph.h"
#include "gt_render.h"

extern BitmapFontState g_gtend_font;
extern unsigned int *g_gtend_prim_buf_cur;

int font_putc_mono(int ch)
{
    BitmapFontState *fs = &g_gtend_font;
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

    ch &= 0xff;

    FONT_GLYPH_FETCH(glyph, ch, x, y, uv_size, offset, height, w0, w1);
    if (height != 0) {
        int width = (uv_size >> 16) & 255;
        int px = x + (offset & 0xff) + cursor;
        FONT_GLYPH_Y_PRE(py, y, offset);
        SPRT *p = (SPRT *)g_gtend_prim_buf_cur;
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
        g_gtend_prim_buf_cur = (unsigned int *)(p + 1);
    }
    fs->cursor_x = cursor + pitch;
    return 0;
}
