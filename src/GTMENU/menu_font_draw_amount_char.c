#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "menu_font.h"
#include "gtmenu_internal.h"

extern short g_gtmenu_ascii_font_id, g_gtmenu_ascii_font_cursor_x;

int menu_font_draw_amount_char(char ch)
{
    MenuFont *font = &g_gtmenu_ascii_font_state;
    int origin = g_gtmenu_ascii_font_pen_x;
    int y = origin >> 16;
    int x = (short)origin;
    int mode = g_gtmenu_ascii_font_id;
    int cursor = g_gtmenu_ascii_font_cursor_x;
    int c = ch & 0xff;
    int advance;
    MenuFontGlyphWords *glyph;
    unsigned int uvSize, offset;
    int height;

    if (mode == 0) {
        if (ch == ',')
            advance = 10;
        else
            advance = font->height - 2;
    } else {
        if (ch == ',')
            advance = 10;
        else
            advance = font->height - 2;
    }
    glyph = (MenuFontGlyphWords *)font->glyphs;
    glyph += c;
    uvSize = glyph->uvSize;
    offset = glyph->offset;
    height = uvSize >> 24;
    if (height != 0) {
        int width = (uvSize >> 16) & 255;
        int px = x + (offset & 255) + cursor;
#if defined(VERSION_US) || defined(VERSION_EU)
        int py = y + ((offset >> 8) & 255) - 4;
#endif
        SPRT *p = (SPRT *)g_gtmenu_pkt_ptr;
        void *tail = font->ot;
        unsigned int color = font->color;
        unsigned short clut = font->clut;

        p->tag = 4 << 24;
        *(unsigned int *)&p->r0 = color;
#if defined(VERSION_US) || defined(VERSION_EU)
        p->x0 = px;
        p->y0 = py;
#else
        p->y0 = y + ((offset >> 8) & 255);
        p->x0 = px;
#endif
        p->w = width;
        p->h = height;
        *(unsigned short *)&p->u0 = uvSize;
        p->clut = clut;
        {
            unsigned int ot_next;
            unsigned int _sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(tail));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(tail) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        }
        font->ot = p;
        g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    }
    font->cursor = cursor + advance;
    return 0;
}

extern MenuFont g_gtmenu_kanji_font_state;
extern unsigned short g_gtmenu_ascii_font_base_clut;
extern unsigned char k_gtmenu_font2_kern_rows[];

void menu_font_select(int id)
{
    int clut;
    MenuFont *f20;
    MenuFont *f00;
    MenuFont *f;
    void *glyphs;
    void *kerning;
    short height;

    clut = g_gtmenu_ascii_font_base_clut;
    f20 = &g_gtmenu_ascii_font_state;
    f00 = &g_gtmenu_kanji_font_state;
    switch (id) {
    case MENU_FONT_24:
        f = f20;
        clut += 64;
        glyphs = menuFont24Data;
        kerning = k_gtmenu_font1_kern_rows;
        height = 24;
        break;
    case MENU_FONT_16:
        f = f20;
        glyphs = k_gtmenu_font0_glyphs;
        kerning = k_gtmenu_font0_kern_rows;
        height = 16;
        break;
    case MENU_FONT_20:
        f00->color = f20->color;
        f = f00;
        glyphs = k_gtmenu_font2_glyphs;
        kerning = k_gtmenu_font2_kern_rows;
        clut = f->base_clut;
        height = 20;
        break;
    case MENU_FONT_20_ALT:
        f00->color = f20->color;
        f = f00;
        glyphs = k_gtmenu_font3_glyphs;
        kerning = k_gtmenu_font3_kern_rows;
        clut = f->base_clut + 64;
        height = 20;
        break;
    default:
        return;
    }
    f->id = id;
    f->glyphs = glyphs;
    f->kerning = kerning;
    f->height = height;
    f->clut = clut;
}
