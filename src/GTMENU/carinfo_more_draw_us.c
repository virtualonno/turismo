#include "screen_rect.h"

#ifdef VERSION_US
void car_preview_set_viewport();
int car_preview_draw();
void draw_logo();

void carinfo_more_draw_us(int ot)
{
    PackedScreenBox box = { (PackedScreenPoint){ { 50, 32 } }, (PackedScreenPoint){ { 589, 190 } } };
    PackedScreenRect rect = packed_screen_rect_make(546, 217, 617, 255);

    draw_logo(ot, 0x50, 0x30);
    car_preview_set_viewport(&box);
    car_preview_draw(0);
}
asm("\t.globl\tcarinfo_more_draw_eu\ncarinfo_more_draw_eu = carinfo_more_draw_us\n");
#endif

#ifdef VERSION_EU
void car_preview_set_viewport();
int car_preview_draw();
void draw_logo();

void draw_logo(int, int, int);

void carinfo_more_draw_eu(int ot)
{
    PackedScreenBox first = { (PackedScreenPoint) {{50, 32}}, (PackedScreenPoint) {{589, 190}} };
    ScreenRect second = ({
        ScreenRect rect;
        rect.x0 = 546;
        rect.y0 = 217;
        rect.x1 = 617;
        rect.y1 = 255;
        rect;
    });

    second.y0 += 16;
    first.p0.s.y += 16;
    draw_logo(ot, 80, 64);
    car_preview_set_viewport(&first);
    car_preview_draw(0);
}
#endif
