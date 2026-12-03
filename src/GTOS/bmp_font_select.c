/* Bitmap font: selects one of the four fonts, its glyph and kerning tables,
   CLUT row and character pitch. */
#include "font_glyph.h"
#include "gtos_internal.h"

extern GlyphInfo font0_glyphs[];
extern GlyphInfo font1_glyphs[];
extern GlyphInfo font2_glyphs[];
extern GlyphInfo font3_glyphs[];
extern unsigned short g_gtos_font_base_clut;

void bmp_font_select(int font)
{
    unsigned short clut = g_gtos_font_base_clut;
    BitmapFontState *fs = (BitmapFontState *)g_gtos_font_state;
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int pitch;

    switch (font) {
    case 0:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        pitch = 6;
        break;
    case 1:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        clut += 0x40;
        pitch = 8;
        break;
    case 2:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        clut += 0x80;
        pitch = 12;
        break;
    case 3:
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
