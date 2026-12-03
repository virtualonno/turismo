/* Draws a black box behind each credits line on screen and scrolls the roll; once
   the last line is up it holds, then fades the ending out. */
#include "ot_layer.h"
#include "credits.h"
#include "screen_rect.h"
#include "gtend_internal.h"

extern CreditItem credit_items[];

void credits_roll(OtLayer *layer)
{
    int i;
    unsigned long *ot;
    int y;
    ScreenRect r;
    ot = layer->ot;
    i = (credits_first <= 0) ? 0 : credits_first - 1;
    for (; i < g_gtend_credits_item_count; i++) {
        int sy = credits_scroll;
        y = credit_items[i].y - sy + 484;
        if (y >= 481) {
            break;
        }
        {
            ScreenRect item_box;
            item_box.x0 = credit_items[i].x;
            item_box.y0 = y;
            item_box.x1 = credit_items[i].x + credit_items[i].w - 1;
            item_box.y1 = y + credit_items[i].h - 1;
            r = item_box;
        }
        add_flat_rect(ot, &r, 0);
    }
    if (credits_scroll < g_gtend_credits_total_height + 240) {
        credits_scroll += 2;
    } else {
        switch (credits_phase) {
        case CREDITS_SCROLL:
            credits_phase = CREDITS_HOLD;
#ifdef VERSION_EU
            credits_hold = 75;
#elif defined(VERSION_US)
            credits_hold = 90;
#else
            credits_hold = 150;
#endif
            break;
        case CREDITS_HOLD:
            if (--credits_hold == 0) {
                credits_phase = CREDITS_FADE;
            }
            break;
        }
    }
    if (credits_phase == CREDITS_FADE) {
#ifdef VERSION_EU
        if (credits_fade < 250) {
#else
        if (credits_fade < 300) {
#endif
            credits_fade += 3;
        }
    }
}
