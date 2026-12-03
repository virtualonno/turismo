#include "screen_rect.h"

void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_pal_letterbox(int ot)
{
    ScreenRect r;
    ScreenRect top_bar;
    ScreenRect bot_bar;

    top_bar.x0 = 0;
    top_bar.y0 = 0;
    top_bar.x1 = 639;
    top_bar.y1 = 15;
    r = top_bar;
    draw_filled_rect((unsigned int *)ot, (unsigned int *)&r, 0);
    bot_bar.x0 = 0;
    bot_bar.y0 = 496;
    bot_bar.x1 = 639;
    bot_bar.y1 = 511;
    r = bot_bar;
    draw_filled_rect((unsigned int *)ot, (unsigned int *)&r, 0);
}
