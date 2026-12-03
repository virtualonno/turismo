/* Width in pixels of a string in one of the four fonts: each glyph's advance
   less the kerning against the next character, plus one pixel between glyphs. */

/* A glyph: atlas u, v, sprite w, h, then y offset and advance in bytes 5 and 6.
   Each kerning row holds a 4-bit value per following character. */
#include "gtend_internal.h"

typedef struct {
    unsigned char u, v, w, h;
    unsigned char before_y_ofs_padding;
    unsigned char y_ofs;
    unsigned char adv;
    unsigned char after_adv_padding;
} GlyphInfo;

enum {
    GTEND_MEASURE_FONT_6PX = 0,
    GTEND_MEASURE_FONT_8PX = 1,
    GTEND_MEASURE_FONT_12PX = 2,
    GTEND_MEASURE_FONT_24PX = 3
};

int font_measure_string_gtend(int font, char *str)
{
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int width;
    int c;

    switch (font) {
    case GTEND_MEASURE_FONT_6PX:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        break;
    case GTEND_MEASURE_FONT_8PX:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        break;
    case GTEND_MEASURE_FONT_12PX:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        break;
    case GTEND_MEASURE_FONT_24PX:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        break;
    default:
        return 0;
    }
    width = 0;
    c = *str;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int next;
        int idx;
        int shift;
        int kern;
        str++;
        c &= 0xff;
        next = *str;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        kern = (kerns[c][idx] >> shift) & 0xf;
#else
        int next = *(signed char *)++str;
        int idx = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerns[c][idx] >> shift) & 0xf;
#endif
        width += glyphs[c].adv - kern + 1;
        c = next;
    }
    return width;
}
