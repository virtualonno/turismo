#include "gt_config.h"
#include "../gtmain_data_externs.h"
#include "../gtmain_internal.h"

void font_set_spacing(int spacing)
{
#if GT_LOCALE_WEST
    xa_repeat = spacing;
#else
    *(short *)&g_gtmain_font_glyph_width = spacing;
#endif
}
