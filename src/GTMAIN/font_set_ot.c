#include "gtmain_internal.h"

extern int g_gtmain_font_ot_ptr;

int font_set_ot(int ot)
{
    int tag;

    tag = font_emit_tpage((int)g_gtmain_font_state, ot);
    g_gtmain_font_ot_ptr = tag;
    return tag;
}
