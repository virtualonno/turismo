/* Measures a proportional string's pixel width using the bound font metrics and kerning tables. */
#include "gt_config.h"
#include "font/font_glyph.h"

extern unsigned int *font0_kerns[];
extern unsigned int *font1_kerns[];
extern unsigned int *font2_kerns[];
extern unsigned int *font3_kerns[];

int font_string_width(int font, char *s)
{
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int width;
    int c;

    switch (font) {
    case FONT_FACE_6:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        break;
    case FONT_FACE_8:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        break;
    case FONT_FACE_12:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        break;
    case FONT_FACE_24:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        break;
    default:
        return 0;
    }
    width = 0;
    c = *s;
    while (c != 0) {
#if GT_LOCALE_WEST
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
