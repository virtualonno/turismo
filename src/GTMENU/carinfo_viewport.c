#include "rotary_car.h"
#include "carinfo.h"
#include "screen_rect.h"
#include "gtmenu_internal.h"
/* Car-info screen: set the box the car model is drawn in. */

extern struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;

void set_car_model_rect(int *box)
{
    int xy_word;
    int wh_word;

    xy_word = box[0];
    wh_word = box[1];
    ((int *)&g_gtmenu_carinfo_model_rect)[0] = xy_word;
    ((int *)&g_gtmenu_carinfo_model_rect)[1] = wh_word;
}

/* Car-info screen: whether it is showing. */

int carinfo_is_active(void)
{
    return carinfo_active;
}

/* Car-info screen: draw it each frame; the car model fills the view box. */

#if defined(VERSION_US) || defined(VERSION_EU)
int darken_box(int ot, int box, int level);
#endif
void carinfo_draw_overlay(void);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);

void carinfo_draw(int ot)
{
    PackedScreenBox view = { (PackedScreenPoint){{150, 55}}, (PackedScreenPoint){{458, 242}} };
#if defined(VERSION_US) || defined(VERSION_EU)
    PackedScreenBox more_box, values;

    values.p0.s.x = 448;
#ifdef VERSION_EU
    values.p0.s.y = 338;
    values.p1.s.x = 517;
    values.p1.s.y = 407;
#else
    values.p0.s.y = 322;
    values.p1.s.x = 517;
    values.p1.s.y = 391;
#endif
    more_box = values;
#endif
    carinfo_draw_overlay();
    car_preview_set_viewport((unsigned short *)&view);
    car_preview_draw(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (carinfo_no_more != 0) {
        darken_box(ot, (int)&more_box, 96);
    }
#endif
}
