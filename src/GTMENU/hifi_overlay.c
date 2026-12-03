#include "menu_overlays.h"
#include "region.h"
#include "screen_rect.h"
#include "gtmenu_internal.h"

#define MAKE_MENU_RECT(x0_, y0_, x1_, y1_) ({ \
    ScreenRect _r; \
    _r.x0 = (x0_); \
    _r.y0 = (y0_); \
    _r.x1 = (x1_); \
    _r.y1 = (y1_); \
    _r; \
})


void draw_hifi_overlay(int ot, int mode)
{
    ScreenRect steady = MAKE_MENU_RECT(546, 90 + PAL_Y_OFFSET, 611, 122 + PAL_Y_OFFSET);
    ScreenRect pulse = MAKE_MENU_RECT(549, 60 + PAL_Y_OFFSET, 610, 90 + PAL_Y_OFFSET);

    if (mode == 0) {
        darken_box(ot, &steady, 0xff);
    } else if (mode == 2) {
        pulse_box(ot, &pulse, 0);
    }
}
