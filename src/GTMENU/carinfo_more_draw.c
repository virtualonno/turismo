#include "screen_rect.h"

struct PulseState;
void pulse_box(int ot, int box, struct PulseState *state);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);
void draw_logo();

void carinfo_more_draw(int ot)
{
    PackedScreenBox rect1 = { (PackedScreenPoint){{50, 32}}, (PackedScreenPoint){{589, 190}} };
    PackedScreenBox rect2, values;

    values.p0.s.x = 546;
    values.p0.s.y = 217;
    values.p1.s.x = 617;
    values.p1.s.y = 255;
    rect2 = values;

    draw_logo(ot, 80, 48);
    car_preview_set_viewport(&rect1);
    car_preview_draw(0);
    pulse_box(ot, &rect2, 0);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tcarinfo_more_draw_eu\ncarinfo_more_draw_eu = carinfo_more_draw\n");
#endif
