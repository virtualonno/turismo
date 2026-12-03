#include "gtmain_internal.h"


void begin_split_screen_frame(void)
{
    int split;

    split = g_gtmain_split_screen_flag;
    if (split != 0) {
        ot_clear_pool(0);
        prim_buf_select(0);
    }
}
