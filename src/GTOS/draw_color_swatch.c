#include "screen_rect.h"
#include "gtos_internal.h"

int menu_palette_color(int, int);
void *add_rect_f4(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_color_swatch(int ot, int x, int y, int palette_idx, int shade)
{
    PackedScreenRect r;
    PackedScreenRect *rp = &r;
    r = packed_screen_rect_make(x + 1, y + 1, x + 12, y + 12);
    add_rect_f4(ot, rp, menu_palette_color(palette_idx, shade));
    r = packed_screen_rect_make(x, y, x + 13, y + 13);
    add_rect_f4(ot, rp, 0);
}
