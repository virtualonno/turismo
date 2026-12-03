/* Draws the credits lines now on screen, each in its type's colour, the colours
   dimming as the ending fades out. */
#include "ot_layer.h"
#include "credits.h"
#include "gtend_internal.h"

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
