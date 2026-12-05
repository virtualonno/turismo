#include <sys/types.h>
#include <libcd.h>
#include <libspu.h>
#include "credits.h"
#include "gt_crt.h"
#include "gtos_state.h"
#include "ot_layer.h"
#include "screen_rect.h"
#include "system_dat_def.h"
#include "gtend_internal.h"

/* Starts the credits roll at its top, with no fade and the hold after the last
   line set to its full length. */


void credits_reset(void)
{
    credits_scroll = 0;
    credits_phase = CREDITS_SCROLL;
    credits_first = 0;
    credits_fade = 0;
#if defined(VERSION_EU)
    credits_hold = 75;
#elif defined(VERSION_US)
    credits_hold = 90;
#else
    credits_hold = 150;
#endif
}

/* Draws the credits lines now on screen, each in its type's colour, the colours
   dimming as the ending fades out. */

enum {
    CREDIT_ITEM_HEADING = 0,
    CREDIT_ITEM_ROLE = 1,
    CREDIT_ITEM_PERSON = 2,
    CREDIT_ITEM_SUBITEM = 3,
    CREDIT_ITEM_TITLE_LARGE_RIGHT = 4,
    CREDIT_ITEM_TITLE_SMALL_RIGHT = 5,
    CREDIT_ITEM_TITLE_LARGE_CENTER = 6,
    CREDIT_ITEM_TITLE_SMALL_CENTER = 7,
    CREDIT_ITEM_SPACER = 8,
    CREDIT_ITEM_END = 9
};

extern CreditItem credit_items[];
extern int g_gtend_credits_color_titles;
extern int g_gtend_credits_color_heading;
extern int g_gtend_credits_color_person;
extern int g_gtend_credits_color_role;
extern int g_gtend_credits_color_subitem;
#define RGB(r,g,b) (((r)&0xff) | (((g)&0xff)<<8) | (((b)&0xff)<<16))

void credits_draw_text(OtLayer *layer)
{
    unsigned long *ot = layer->ot;
    int v = 128 - credits_fade;
    int lo, hi;

    if (v < 0) {
        v = 0;
    }
    lo = (v * 48) / 128;
    hi = (v * 80) / 128;
    g_gtend_credits_color_titles = RGB(hi, hi, hi);
    g_gtend_credits_color_heading = RGB(hi, lo, lo);
    g_gtend_credits_color_person = RGB(hi, hi, hi);
    g_gtend_credits_color_role = RGB(lo, lo, hi);
    g_gtend_credits_color_subitem = RGB(hi, hi, hi);
    while (credit_items[credits_first].y < credits_scroll - 510) {
        credits_first++;
    }
    for (v = credits_first; v < g_gtend_credits_item_count; v++) {
        int y;
        font_select(credit_items[v].font);
        {
            int top = credits_scroll - 480;
            y = credit_items[v].y - top;
        }
        if (y >= 481) {
            break;
        }
        switch (credit_items[v].type) {
        case CREDIT_ITEM_HEADING: font_set_color(g_gtend_credits_color_heading); break;
        case CREDIT_ITEM_ROLE: font_set_color(g_gtend_credits_color_role); break;
        case CREDIT_ITEM_PERSON: font_set_color(g_gtend_credits_color_person); break;
        case CREDIT_ITEM_SUBITEM: font_set_color(g_gtend_credits_color_subitem); break;
        case CREDIT_ITEM_TITLE_LARGE_RIGHT:
        case CREDIT_ITEM_TITLE_SMALL_RIGHT:
        case CREDIT_ITEM_TITLE_LARGE_CENTER:
        case CREDIT_ITEM_TITLE_SMALL_CENTER:
            font_set_color(g_gtend_credits_color_titles);
            break;
        case CREDIT_ITEM_SPACER:
        case CREDIT_ITEM_END:
            break;
        }
        font_draw_string(ot, credit_items[v].x, y, credit_items[v].str);
    }
}

/* Draws a black box behind each credits line on screen and scrolls the roll; once
   the last line is up it holds, then fades the ending out. */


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

int credits_remaining_scroll(void)
{
    int cur = credits_scroll - 240;
    int v = g_gtend_credits_total_height - cur;

    if (v < 0) {
        v = 0;
    }
    return v;
}
#undef RGB
