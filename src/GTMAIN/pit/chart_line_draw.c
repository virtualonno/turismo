#include "parts/gear_chart.h"
#include "graphics/screen_rect.h"
#include "../gtmain_internal.h"

void chart_line_draw(int ot, int x, int y, int x0, int y0, int x1, int y1, struct ChartScale *scale, int palette, int shade)
{
    ScreenRect r;
    ScreenRect line_rect;
    line_rect.x0 = x + (x0 * scale->sx) / scale->dx;
    line_rect.y0 = y - (y0 * scale->sy) / scale->dy;
    line_rect.x1 = x + (x1 * scale->sx) / scale->dx;
    line_rect.y1 = y - (y1 * scale->sy) / scale->dy;
    r = line_rect;
    draw_line_f2(ot, &r, menu_palette_color(palette, shade) | 0x02000000);
}
