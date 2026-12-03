#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "menu_font.h"

extern unsigned char g_gtmenu_ascii_font_state[];
extern int g_gtmenu_ascii_font_pen_x;
extern unsigned int *g_gtmenu_pkt_ptr;

int menu_font_draw_char(unsigned char ch)
{
    MenuFont *fs = (MenuFont *)g_gtmenu_ascii_font_state;
    int origin = g_gtmenu_ascii_font_pen_x;
    MenuFontGlyphWords *glyph = (MenuFontGlyphWords *)fs->glyphs;
    int cursor = fs->cursor;
    int pitch = fs->height;
    int x = origin << 16;
#if defined(VERSION_US) || defined(VERSION_EU)
    int y = origin;
#else
    int y = origin >> 16;
#endif
    unsigned int uv_size;
    unsigned int offset;
    int height;

#if defined(VERSION_US) || defined(VERSION_EU)
    glyph += ch;
    y >>= 16;
    uv_size = glyph->uvSize;
    offset = glyph->offset;
    height = uv_size >> 24;
    x >>= 16;
#else
    x >>= 16;
    glyph += ch;
    uv_size = glyph->uvSize;
    offset = glyph->offset;
    height = uv_size >> 24;
#endif
    if (height != 0) {
        int width = (uv_size >> 16) & 255;
        int px = x + (offset & 0xff) + cursor;
#if defined(VERSION_US) || defined(VERSION_EU)
        int py = y + ((offset >> 8) & 0xff) - 4;
#endif
        SPRT *p = (SPRT *)g_gtmenu_pkt_ptr;
        void *ot = ((MenuFont *)g_gtmenu_ascii_font_state)->ot;
        unsigned int color = ((MenuFont *)g_gtmenu_ascii_font_state)->color;
        unsigned short clut = ((MenuFont *)g_gtmenu_ascii_font_state)->clut;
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
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        ((MenuFont *)g_gtmenu_ascii_font_state)->ot = p;
        g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    }
    fs->cursor = cursor + pitch;
    return 0;
}
