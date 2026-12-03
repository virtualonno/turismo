#include "gtos_internal.h"

#include "common_font_string_width.inl"
extern GlyphInfo font0_glyphs[];
extern GlyphInfo font1_glyphs[];
extern GlyphInfo font2_glyphs[];
extern GlyphInfo font3_glyphs[];

int font_string_width_gtos(int font, char *s)
{
    return common_font_string_width_body(
        font0_glyphs, font0_kerns,
        font1_glyphs, font1_kerns,
        font2_glyphs, font2_kerns,
        font3_glyphs, font3_kerns,
        font, s);
}
