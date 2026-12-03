#include "gtmain_internal.h"

static void draw_license_banner_jp(int ot)
{
    draw_license_title(ot);
    draw_license_examination(ot);
    draw_license_header_bars(ot);
}

void init_license_screen_jp(void)
{
    reset_license_scroll();
}
