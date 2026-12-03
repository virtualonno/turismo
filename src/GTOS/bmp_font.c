#include "font_glyph.h"
#include "gt_crt.h"
#include "gtos_internal.h"

/* Bitmap font: selects one of the four fonts, its glyph and kerning tables,
   CLUT row and character pitch. */

extern GlyphInfo font0_glyphs[];
extern GlyphInfo font1_glyphs[];
extern GlyphInfo font2_glyphs[];
extern GlyphInfo font3_glyphs[];
extern unsigned short g_gtos_font_base_clut;

enum {
    BMP_FONT_TINY = 0,
    BMP_FONT_SMALL = 1,
    BMP_FONT_MEDIUM = 2,
    BMP_FONT_LARGE = 3
};

void font_set_face(int font)
{
    unsigned short clut = g_gtos_font_base_clut;
    BitmapFontState *fs = &g_gtos_font_state;
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int pitch;

    switch (font) {
    case BMP_FONT_TINY:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        pitch = 6;
        break;
    case BMP_FONT_SMALL:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        clut += 0x40;
        pitch = 8;
        break;
    case BMP_FONT_MEDIUM:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        clut += 0x80;
        pitch = 12;
        break;
    case BMP_FONT_LARGE:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        clut += 0xc0;
        pitch = 24;
        break;
    default:
        return;
    }
    fs->font_id = font;
    fs->glyphs = (GlyphPair *)glyphs;
    fs->kerns = kerns;
    fs->pitch = pitch;
    fs->clut = clut;
}

extern int g_gtos_font_prim_code;

void font_set_mode(int code)
{
    *(char *)&g_gtos_font_prim_code = (char)(code | 0x64);
}

extern unsigned char g_gtos_font_color_rgb_hi[];

void font_set_tint(unsigned int rgb)
{
    __asm__ volatile ("swl %0, 0(%1)" : : "r"(rgb << 8), "r"(g_gtos_font_color_rgb_hi) : "memory");
}

enum {
    GTOS_MONO_FONT_6PX = 0,
    GTOS_MONO_FONT_8PX = 1,
    GTOS_MONO_FONT_12PX = 2,
    GTOS_MONO_FONT_24PX = 3
};

static int font_mono_width(int font_size, const char *str)
{
    int mult;

    switch (font_size) {
    case GTOS_MONO_FONT_6PX:
        mult = 6;
        break;
    case GTOS_MONO_FONT_8PX:
        mult = 8;
        break;
    case GTOS_MONO_FONT_12PX:
        mult = 12;
        break;
    case GTOS_MONO_FONT_24PX:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
