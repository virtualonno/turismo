#include "gtmain_internal.h"

#include "common_font_string_width.inl"

int font_string_width(int font, char *s)
{
    return common_font_string_width_body(
        (GlyphInfo *)k_gtmain_font0_glyph_metrics, k_gtmain_font0_kern_table,
        (GlyphInfo *)k_gtmain_font1_glyph_metrics, k_gtmain_font1_kern_table,
        (GlyphInfo *)k_gtmain_font2_glyph_metrics, k_gtmain_font2_kern_table,
        (GlyphInfo *)k_gtmain_font3_glyph_metrics, k_gtmain_font3_kern_table,
        font, s);
}
asm("\t.globl\tfont_string_width_gtos\nfont_string_width_gtos = font_string_width\n");
