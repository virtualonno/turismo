/* Measures a proportional string's pixel width using the bound font metrics and kerning tables. */
#include "font_glyph.h"

static __inline__ int common_font_string_width_body(
    GlyphInfo *font0_g, unsigned int **font0_k,
    GlyphInfo *font1_g, unsigned int **font1_k,
    GlyphInfo *font2_g, unsigned int **font2_k,
    GlyphInfo *font3_g, unsigned int **font3_k,
    int font, char *s)
{
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int width;
    int c;

    switch (font) {
    case 0:
        glyphs = font0_g;
        kerns = font0_k;
        break;
    case 1:
        glyphs = font1_g;
        kerns = font1_k;
        break;
    case 2:
        glyphs = font2_g;
        kerns = font2_k;
        break;
    case 3:
        glyphs = font3_g;
        kerns = font3_k;
        break;
    default:
        return 0;
    }
    width = 0;
    c = *s;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int next;
        int idx;
        int shift;
        int kern;
        s++;
        c &= 0xff;
        next = *s;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        kern = (kerns[c][idx] >> shift) & 0xf;
#else
        int next = *(signed char *)++s;
        int idx = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerns[c][idx] >> shift) & 0xf;
#endif
        width += glyphs[c].adv - kern + 1;
        c = next;
    }
    return width;
}
