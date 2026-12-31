#include "gt_config.h"
#include "font/font_glyph.h"

#if GT_PROG_GTOS
extern char k_gtos_credits_font_gfx_blob[];
void font_upload_atlas(BitmapFontAtlas *font, unsigned int page, void *src);
#else
extern char k_gtmain_font_atlas_blob_jp[];
#endif


/* Upload the bitmap font, then select the 8-pixel face with neutral modulation. */
void font_init_alias(int page)
{
#if GT_PROG_GTOS
    font_upload_atlas((BitmapFontAtlas *)&g_gtos_font_state, page, k_gtos_credits_font_gfx_blob);
#else
    font_upload_sheet((BitmapFontAtlas *)&g_gtmain_font_state, page, k_gtmain_font_atlas_blob_jp);
#endif
    font_set_face(FONT_FACE_8);
    font_set_mode(0);
    font_set_tint(0x808080);
}
