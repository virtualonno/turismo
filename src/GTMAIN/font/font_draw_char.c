#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font/font_glyph.h"
#include "graphics/gt_render.h"
#include "hw/psx_intrinsics.h"
#include "font/font_decls.h"
#include "graphics/ordering_table.h"


int font_draw_char(int ch_arg)
{
    unsigned char ch = ch_arg;
    BitmapFontState *fs = &g_gtmain_font_state;
    int origin = fs->origin_xy;
    GlyphPair *glyph = fs->glyphs;
    int cursor = fs->cursor_x;
    int pitch = fs->pitch;
    /* Unpack signed 16-bit X and Y coordinates from the packed 32-bit origin word. */
    int x = (int)((unsigned int)origin << 16);
#if GT_LOCALE_WEST
    int y = origin;
#else
    int y = origin >> 16;
#endif
    unsigned int uv_size;
    unsigned int metrics;
    int height;

    FONT_GLYPH_FETCH(glyph, ch, x, y, uv_size, metrics, height, w0, w1);
    if (height != 0) {
        int width = (uv_size >> 16) & 0xff;
        int px = x + (metrics & 0xff) + cursor;
        FONT_GLYPH_Y_PRE(py, y, metrics);
        GlyphPacket *p = (GlyphPacket *)g_gpu_pkt_ptr;
        void *ot = fs->ot;
        unsigned int rgb_code = fs->color;
        unsigned short clut = fs->clut;
        unsigned int ot_next;
        unsigned int link;

        p->tag = 4 << 24;
        p->color = rgb_code;
        p->x = px;
        p->y = FONT_GLYPH_Y_VAL(py, y, metrics);
        p->w = width;
        p->h = height;
        p->uv = uv_size;
        p->tpage = clut;
        /* A monolithic single-asm OT link breaks retail scheduling under -O1 -fschedule-insns
         * (sll interleaves above the packet stores and do/while shifts CSE on ot).
         * Keep the split lwl/swl/swl form with explicit memory contracts. */
        link = (unsigned int)p << 8;
        PSX_OT_LOAD_MEM(ot_next, ot);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, p, 2);
        fs->ot = p;
        g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    }
    fs->cursor_x = cursor + pitch;
    return 0;
}
