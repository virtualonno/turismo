#include "gtmenu_internal.h"

void gtmenu_cleanup(void)
{
    page_layout_free();
    page_invalidate_hit_rects();
    page_widgets_free();
    bgm_stop();
}
