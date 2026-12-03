#include <stdarg.h>
#include <stddef.h>
#include "font_glyph.h"
#include "gt_crt.h"
#include "race_font.h"
#include "gtmain_internal.h"

extern int g_gtmain_font_ot_ptr;

void font_set_ot(int ot)
{
    g_gtmain_font_ot_ptr = font_emit_tpage((int)&g_gtmain_font_state, ot);
}

int font_draw_char(int ch_arg);
void font_set_pos(int x, int y);
int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap);

void font_printf(int ot, int x, int y, char *fmt, ...)
{
    va_list ap;

    font_set_ot(ot);
    font_set_pos(x, y);
    va_start(ap, fmt);
    fmt_vformat(font_draw_char, fmt, ap);
    va_end(ap);
}

void font_draw_mono_string(int ot, int x, int y, char *s)
{
    int c;

    font_set_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_draw_char(c);
    }
}

/* Selects one of the four race fonts (race_font.h): its glyph metrics, kerning
 * table, texture page and cell width. */

extern unsigned short g_gtmain_font_base_tpage;

void font_set_face(int font)
{
    unsigned short clut = g_gtmain_font_base_tpage;
    BitmapFontState *fs = &g_gtmain_font_state;
    GlyphPair *glyphs;
    unsigned int **kerns;
    int pitch;

    switch (font) {
    case RACE_FONT_6:
        glyphs = (GlyphPair *)font0_glyphs;
        kerns = (unsigned int **)font0_kerns;
        pitch = 6;
        break;
    case RACE_FONT_8:
        glyphs = (GlyphPair *)font1_glyphs;
        kerns = (unsigned int **)font1_kerns;
        clut += 0x40;
        pitch = 8;
        break;
    case RACE_FONT_12:
        glyphs = (GlyphPair *)font2_glyphs;
        kerns = (unsigned int **)font2_kerns;
        clut += 0x80;
        pitch = 12;
        break;
    case RACE_FONT_24:
        glyphs = (GlyphPair *)font3_glyphs;
        kerns = (unsigned int **)font3_kerns;
        clut += 0xc0;
        pitch = 24;
        break;
    default:
        return;
    }
    fs->font_id = font;
    fs->glyphs = glyphs;
    fs->kerns = kerns;
    fs->pitch = pitch;
    fs->clut = clut;
}

extern int g_gtmain_font_gpu_code;

void font_set_mode(int mode)
{
    *(char *)&g_gtmain_font_gpu_code = (char)(mode | 0x64);
}

extern unsigned char g_gtmain_font_color_hi_bytes[];

void font_set_tint(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(g_gtmain_font_color_hi_bytes) : "memory");
}

static int font_mono_string_width(int mode, const char *str)
{
    int mult;

    switch (mode) {
    case RACE_FONT_6:
        mult = 6;
        break;
    case RACE_FONT_8:
        mult = 8;
        break;
    case RACE_FONT_12:
        mult = 12;
        break;
    case RACE_FONT_24:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
