#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "menu_font.h"
#include "gtmenu_internal.h"
#include <strings.h>

extern unsigned char g_gtmenu_ascii_font_state[];
extern int g_gtmenu_ascii_font_pen_x;
extern unsigned int *g_gpu_pkt_ptr;

int menu_font_draw_char(int ch)
{
    MenuFont *fs = (MenuFont *)g_gtmenu_ascii_font_state;
    int origin = g_gtmenu_ascii_font_pen_x;
    MenuFontGlyphWords *glyph = (MenuFontGlyphWords *)fs->glyphs;
    int cursor = fs->cursor;
    int pitch = fs->pitch;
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
    glyph += (unsigned char)ch;
    y >>= 16;
    uv_size = glyph->uvSize;
    offset = glyph->offset;
    height = uv_size >> 24;
    x >>= 16;
#else
    x >>= 16;
    glyph += (unsigned char)ch;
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
        SPRT *p = (SPRT *)g_gpu_pkt_ptr;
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
        g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    }
    fs->cursor = cursor + pitch;
    return 0;
}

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
            advance = font->pitch - 2;
    } else {
        if (ch == ',')
            advance = 10;
        else
            advance = font->pitch - 2;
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
        SPRT *p = (SPRT *)g_gpu_pkt_ptr;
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
        g_gpu_pkt_ptr = (unsigned int *)(p + 1);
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
    f->kerns = kerning;
    f->pitch = height;
    f->clut = clut;
}

extern int g_gtmenu_kanji_font_gpu_code;
extern int g_gtmenu_ascii_font_gpu_code;

static void menu_font_set_prim_code(int prim_flags)
{
    int code;

    code = prim_flags | 0x64;
    *(char *)&g_gtmenu_ascii_font_gpu_code = code;
    *(char *)&g_gtmenu_kanji_font_gpu_code = code;
}

/* Sets the colour (0xBBGGRR) of both menu fonts, scaled by the text brightness in tenths. */

extern int g_gtmenu_text_brightness_scale;
extern unsigned int g_gtmenu_kanji_font_rgb;
extern unsigned int g_gtmenu_ascii_font_color;

void menu_font_set_color(int color)
{
    int scale = g_gtmenu_text_brightness_scale;
    int r, g, b;
    unsigned char rc, gc, bc;
    unsigned int rgb;

    r = (color & 0xff) * 10;
    r *= scale;
    g = (((unsigned int)color >> 8) & 0xff) * 10;
    g *= scale;
    b = (((unsigned int)color >> 16) & 0xff) * 10;
    b *= scale;
    rc = r / 100;
    gc = g / 100;
    bc = b / 100;
    rgb = (rc | (gc << 8) | (bc << 16)) << 8;
    /* kept: swl at byte 2 writes bytes 0..2, the colour, and leaves the primitive code in byte 3; no C form found emits it */
    __asm__ ("swl %1, 0(%2)" : "=m"(((unsigned char *)&g_gtmenu_ascii_font_color)[2]) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + 2));
    __asm__ ("swl %1, 0(%2)" : "=m"(((unsigned char *)&g_gtmenu_kanji_font_rgb)[2]) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_kanji_font_rgb + 2));
}

int menu_font_line_height(int font_id)
{
    if (!(font_id != 1)) {
        return 0x18;
    }
    if (font_id == 0) {
        return 0x10;
    } else if (font_id == 2) {
        return 0x12;
    } else {
        return 0 - (unsigned char)((font_id ^ 3) == 0) & 0x12;
    }
}

enum {
    MF_MONO_FONT_16 = 0,
    MF_MONO_FONT_24 = 1,
    MF_MONO_FONT_18_A = 2,
    MF_MONO_FONT_18_B = 3
};

static int menu_font_mono_width(int mode, const char *str)
{
    int scale;

    switch (mode) {
    case MF_MONO_FONT_16:
        scale = 16;
        break;
    case MF_MONO_FONT_24:
        scale = 24;
        break;
    case MF_MONO_FONT_18_A:
    case MF_MONO_FONT_18_B:
        scale = 18;
        break;
    default:
        return 0;
    }

    return strlen(str) * scale;
}

enum {
    MF_AMT_FONT_16 = 0,
    MF_AMT_FONT_24 = 1,
    MF_AMT_FONT_18_A = 2,
    MF_AMT_FONT_18_B = 3
};

int menu_font_amount_width(int font_id, char *str)
{
    int w;
    int cw;
    int len;
    int i;

    if (str == 0) {
        return 0;
    }
    switch (font_id) {
    case MF_AMT_FONT_16:
        cw = 14;
        break;
    case MF_AMT_FONT_24:
        cw = 24;
        break;
    case MF_AMT_FONT_18_A:
    case MF_AMT_FONT_18_B:
        cw = 18;
        break;
    default:
        return 0;
    }
    w = 0;
    len = strlen(str);
    for (i = 0; i < len; i++) {
        if (str[i] == ',') {
            w += 4;
        } else {
            w += cw;
        }
    }
    return w;
}
