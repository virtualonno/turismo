#include "font_glyph.h"
#include "gtos_internal.h"

extern char k_gtos_credits_font_gfx_blob[];
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
void font_upload_atlas(BitmapFontAtlas *font, unsigned int page, void *src);

void font_init_alias(int page)
{
    font_upload_atlas((BitmapFontAtlas *)&g_gtos_font_state, page, k_gtos_credits_font_gfx_blob);
    font_set_face(1);
    font_set_mode(0);
    font_set_tint(0x808080);
}
