#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font_glyph.h"

extern BitmapFontState g_gtmain_font_state;
extern unsigned int *g_gtmain_prim_alloc_ptr;

int font_draw_char(unsigned char ch)
{
    BitmapFontState *fs = &g_gtmain_font_state;
    int origin = fs->origin_xy;
    GlyphPair *glyph = fs->glyphs;
    int cursor = fs->cursor_x;
    int pitch = fs->pitch;
    /* Retail loads origin_xy as one 32-bit word and sign-extends X via an
     * unsigned left shift followed by signed right shift (casting to short
     * makes GCC emit two lh loads). Schedule differs between JP and US/EU. */
    int x = (int)((unsigned int)origin << 16);
#if defined(VERSION_US) || defined(VERSION_EU)
    int y = origin;
#else
    int y = origin >> 16;
#endif
    unsigned int uv_size;
    unsigned int metrics;
    int height;

#if defined(VERSION_US) || defined(VERSION_EU)
    glyph += ch;
    y >>= 16;
    uv_size = glyph->w0;
    metrics = glyph->w1;
    height = uv_size >> 24;
    x >>= 16;
#else
    x >>= 16;
    glyph += ch;
    uv_size = glyph->w0;
    metrics = glyph->w1;
    height = uv_size >> 24;
#endif
    if (height != 0) {
        int width = (uv_size >> 16) & 0xff;
        int px = x + (metrics & 0xff) + cursor;
#if defined(VERSION_US) || defined(VERSION_EU)
        /* Actual regional behavior: Western builds shift glyph Y up by 4 px. */
        int py = y + ((metrics >> 8) & 0xff) - 4;
#endif
        GlyphPacket *p = (GlyphPacket *)g_gtmain_prim_alloc_ptr;
        /* Direct global accesses (not fs->) preserve retail lui/lw/sw addressing. */
        void *ot = g_gtmain_font_state.ot;
        unsigned int rgb_code = g_gtmain_font_state.color;
        unsigned short clut = g_gtmain_font_state.clut;
        unsigned int ot_next;
        unsigned int link;

        p->tag = 4 << 24;
        p->color = rgb_code;
        p->x = px;
#if defined(VERSION_US) || defined(VERSION_EU)
        p->y = py;
#else
        p->y = y + ((metrics >> 8) & 0xff);
#endif
        p->w = width;
        p->h = height;
        p->uv = uv_size;
        p->tpage = clut;
        /* Monolithic GT_ADD_PRIM breaks retail scheduling under -O1 -fschedule-insns
         * (sll interleaves above the packet stores and do/while shifts CSE on ot).
         * Keep the split lwl/swl/swl form with explicit memory contracts. */
        link = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        g_gtmain_font_state.ot = p;
        g_gtmain_prim_alloc_ptr = (unsigned int *)(p + 1);
    }
    fs->cursor_x = cursor + pitch;
    return 0;
}
