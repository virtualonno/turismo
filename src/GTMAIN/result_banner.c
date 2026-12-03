#ifndef VERSION_EU
#include "screen_rect.h"
/* Result screen banner: a caption on a shaded band across the top of the screen. */

ScreenRect k_gtmain_result_banner_top_rect = { 0, 0, 320, 24 };
ScreenRect k_gtmain_result_banner_sub_rect = { 0, 24, 320, 48 };
void draw_caption();
int draw_rect_poly();

void draw_result_banner(int ot, int caption, int shade)
{
    draw_caption(ot, 0xc, 0x808080, caption);
    draw_rect_poly(ot, (int)&k_gtmain_result_banner_top_rect, shade);
    draw_rect_poly(ot, (int)&k_gtmain_result_banner_sub_rect, 0);
}
#endif
