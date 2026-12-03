/* Selects one of the four race fonts (race_font.h): its glyph metrics, kerning
 * table, texture page and cell width. */
#include "font_glyph.h"
#include "race_font.h"
#include "gtmain_internal.h"

extern unsigned short g_gtmain_font_base_tpage;

void font_set_face(int font)
{
    unsigned short clut = g_gtmain_font_base_tpage;
    BitmapFontState *fs = (BitmapFontState *)g_gtmain_font_state;
    GlyphPair *glyphs;
    unsigned int **kerns;
    int pitch;

    switch (font) {
    case RACE_FONT_6:
        glyphs = (GlyphPair *)k_gtmain_font0_glyph_metrics;
        kerns = (unsigned int **)k_gtmain_font0_kern_table;
        pitch = 6;
        break;
    case RACE_FONT_8:
        glyphs = (GlyphPair *)k_gtmain_font1_glyph_metrics;
        kerns = (unsigned int **)k_gtmain_font1_kern_table;
        clut += 0x40;
        pitch = 8;
        break;
    case RACE_FONT_12:
        glyphs = (GlyphPair *)k_gtmain_font2_glyph_metrics;
        kerns = (unsigned int **)k_gtmain_font2_kern_table;
        clut += 0x80;
        pitch = 12;
        break;
    case RACE_FONT_24:
        glyphs = (GlyphPair *)k_gtmain_font3_glyph_metrics;
        kerns = (unsigned int **)k_gtmain_font3_kern_table;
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
asm("\t.globl\tbmp_font_select\nbmp_font_select = font_set_face\n");
