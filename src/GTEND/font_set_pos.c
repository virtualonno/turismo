#include <stdarg.h>
#include <stddef.h>
#include "gtend_internal.h"
#include "font.h"
#include "gt_crt.h"

/* Moves the text origin to (x, y) and the mono cursor back to it. */

void font_set_pos(int x, int y)
{
    ((GtendFontState *)&g_gtend_font)->origin_x = x;
    ((GtendFontState *)&g_gtend_font)->origin_y = y;
    g_gtend_font.cursor_x = 0;
}

static void font_set_mono_width(int width)
{
    g_gtend_font.pitch = width;
}

/* Starts the font's text in an ordering table: emits the font's texture page
   there, and the glyphs drawn next are linked after it. */

void font_begin_ot(void *ot)
{
    g_gtend_font.ot = font_emit_tpage((unsigned short *)&g_gtend_font, ot);
}

int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap);

void font_printf_mono(int ot, int x, int y, char *fmt, ...)
{
    va_list ap;

    font_begin_ot((void *)ot);
    font_set_pos(x, y);
    va_start(ap, fmt);
    fmt_vformat(font_putc_mono, fmt, ap);
    va_end(ap);
}

static void font_draw_string_mono(void *ot, int x, int y, char *s)
{
    int c;

    font_begin_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_putc_mono(c);
    }
}

enum {
    GTEND_FONT_6PX = 0,
    GTEND_FONT_8PX = 1,
    GTEND_FONT_12PX = 2,
    GTEND_FONT_24PX = 3
};

void font_select(int font)
{
    FontState *fs = (FontState *)&g_gtend_font;
    unsigned short clut = fs->clut;
    char *glyphs;
    char *kerns;
    int w;

    switch (font) {
    case GTEND_FONT_6PX:
        glyphs = (char *)font0_glyphs;
        kerns = font0_kerns;
        w = 6;
        break;
    case GTEND_FONT_8PX:
        glyphs = (char *)font1_glyphs;
        kerns = font1_kerns;
        clut += 0x40;
        w = 8;
        break;
    case GTEND_FONT_12PX:
        glyphs = (char *)font2_glyphs;
        kerns = font2_kerns;
        clut += 0x80;
        w = 12;
        break;
    case GTEND_FONT_24PX:
        glyphs = (char *)font3_glyphs;
        kerns = font3_kerns;
        clut += 0xc0;
        w = 24;
        break;
    default:
        return;
    }
    fs->font = font;
    fs->glyphs = glyphs;
    fs->kerns = kerns;
    fs->width = w;
    fs->font_clut = clut;
}

/* Sets the GPU code of the font's glyph sprites: a textured sprite (0x64)
   plus the flags (2 semi-transparent, 1 raw texture). */

void font_set_prim_flags(int flags)
{
    ((GtendFontState *)&g_gtend_font)->code = flags | 0x64;
}

/* Sets the glyph sprite's r, g, b (0xBBGGRR) without touching its GPU code byte. */

void font_set_color(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(&((GtendFontState *)&g_gtend_font)->b) : "memory");
}

/* Width of str in the fixed-pitch cell of font 0-3; 0 for any other font. */

static int font_measure_mono(int font, char *str)
{
    int mult;

    switch (font) {
    case GTEND_FONT_6PX:
        mult = 6;
        break;
    case GTEND_FONT_8PX:
        mult = 8;
        break;
    case GTEND_FONT_12PX:
        mult = 12;
        break;
    case GTEND_FONT_24PX:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
