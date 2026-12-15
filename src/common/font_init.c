#include "gt_config.h"
#include "font_glyph.h"

#if GT_PROG_GTOS
extern char k_gtos_credits_font_gfx_blob[];
void font_upload_atlas(BitmapFontAtlas *font, unsigned int page, void *src);
#else
extern char k_gtmain_font_atlas_blob_jp[];
void font_upload_sheet(BitmapFontAtlas *font, unsigned int page, void *src);
#endif

void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);

/* Upload the bitmap font, then select the 8-pixel face with neutral modulation. */
void font_init_alias(int page)
{
#if GT_PROG_GTOS
    font_upload_atlas((BitmapFontAtlas *)&g_gtos_font_state, page, k_gtos_credits_font_gfx_blob);
#else
    font_upload_sheet((BitmapFontAtlas *)&g_gtmain_font_state, page, k_gtmain_font_atlas_blob_jp);
#endif
    font_set_face(1);
    font_set_mode(0);
    font_set_tint(0x808080);
}
