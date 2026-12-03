/* Unpacks the credits font into texture page `page`, then selects font 1 with no
   sprite flags in neutral grey. */
#include "gtend_internal.h"
#include "font.h"

enum {
    GTEND_INIT_FONT_8PX = 1
};

extern char k_gtend_credits_gfx_blob[];
void font_load_atlas(FontState *font, unsigned int page, void *src);

void font_init_alias(int page)
{
    font_load_atlas((FontState *)&g_gtend_font, page, k_gtend_credits_gfx_blob);
    font_select(GTEND_INIT_FONT_8PX);
    font_set_prim_flags(0);
    font_set_color(0x808080);
}
