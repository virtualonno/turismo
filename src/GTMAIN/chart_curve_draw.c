#include "gtmain_internal.h"

void chart_curve_draw(int ot, int x, int y, int shade, int count, unsigned short *xs, unsigned short *ys, int scale, int palette)
{
    int i;
    for (i = 0; i < count; i++) {
        chart_line_draw(ot, x, y, xs[i], ys[i], xs[i + 1], ys[i + 1], scale, palette, shade);
    }
}
