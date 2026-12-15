#include "gt_config.h"
#if GT_LOCALE_WEST
#if GT_LOCALE_EU
#define FONT_GLYPH_SPACING g_gtmain_eu_font_glyph_spacing
#else
#define FONT_GLYPH_SPACING g_gtmain_us_font_glyph_spacing
#endif
extern int FONT_GLYPH_SPACING;

void font_set_spacing_west(int spacing)
{
    *(short *)&FONT_GLYPH_SPACING = spacing;
}
#endif
