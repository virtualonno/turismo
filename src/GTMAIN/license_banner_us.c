#include "gtmain_internal.h"

static int draw_license_banner_us(int ot)
{
    draw_license_title(ot);
    draw_license_examination(ot);
    return draw_license_header_bars(ot);
}
