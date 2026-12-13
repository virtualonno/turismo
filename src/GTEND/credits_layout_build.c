#include "credits.h"
#include "gtend_internal.h"
#include "credit_entry_heading.h"

enum {
    CREDIT_SRC_HEADING = 0,
    CREDIT_SRC_ROLE = 1,
    CREDIT_SRC_PERSON = 2,
    CREDIT_SRC_SUBITEM = 3,
    CREDIT_SRC_TITLE_LARGE_RIGHT = 4,
    CREDIT_SRC_TITLE_SMALL_RIGHT = 5,
    CREDIT_SRC_TITLE_LARGE_CENTER = 6,
    CREDIT_SRC_TITLE_SMALL_CENTER = 7,
    CREDIT_SRC_SPACER = 8,
    CREDIT_SRC_END = 9
};

enum {
    CREDIT_FONT_SMALL = 2,
    CREDIT_FONT_LARGE = 3
};

#if defined(VERSION_US) || defined(VERSION_EU)
#include "gtend_credits_west.inc"
#define GTEND_CREDIT_ITEM_COUNT 296
int g_gtend_credits_source_count = 296;
int g_gtend_credits_item_count = 296;
#else
#include "gtend_credits_jp.inc"
#define GTEND_CREDIT_ITEM_COUNT 270
int g_gtend_credits_source_count = 270;
int g_gtend_credits_item_count = 270;
#endif
int g_gtend_credits_total_height = 0;
static CreditItem credit_items[GTEND_CREDIT_ITEM_COUNT];
static int credits_first;
static int credits_scroll;
static int credits_hold;
int font_string_width(int font, char *s);

void credits_layout_build(void)
{
    int i;
    g_gtend_credits_item_count = 0;
    g_gtend_credits_total_height = 0;
    for (i = 0; i < g_gtend_credits_source_count; i++) {
        if (k_gtend_credits_source_table[i].type == CREDIT_SRC_END) {
            break;
        }
        if (k_gtend_credits_source_table[i].type == CREDIT_SRC_SPACER) {
#if defined(VERSION_EU)
            g_gtend_credits_total_height += 62;
#elif defined(VERSION_US)
            g_gtend_credits_total_height += 82;
#else
            g_gtend_credits_total_height += 104;
#endif
            continue;
        }
        credit_items[g_gtend_credits_item_count].type = k_gtend_credits_source_table[i].type;
        credit_items[g_gtend_credits_item_count].str = (char *)k_gtend_credits_source_table[i].text;
        switch (k_gtend_credits_source_table[i].type) {
#if defined(VERSION_EU)
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 210; credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_ROLE: g_gtend_credits_total_height += 58;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_PERSON: g_gtend_credits_total_height += 14;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_SUBITEM: g_gtend_credits_total_height += 2;   credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
        case CREDIT_SRC_TITLE_LARGE_RIGHT:
        case CREDIT_SRC_TITLE_LARGE_CENTER: g_gtend_credits_total_height += 60;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_TITLE_SMALL_RIGHT:
        case CREDIT_SRC_TITLE_SMALL_CENTER: g_gtend_credits_total_height += 14;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
#elif defined(VERSION_US)
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 240; credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_ROLE: g_gtend_credits_total_height += 76;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_PERSON: g_gtend_credits_total_height += 20;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_SUBITEM: g_gtend_credits_total_height += 4;   credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
        case CREDIT_SRC_TITLE_LARGE_RIGHT:
        case CREDIT_SRC_TITLE_LARGE_CENTER: g_gtend_credits_total_height += 84;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_TITLE_SMALL_RIGHT:
        case CREDIT_SRC_TITLE_SMALL_CENTER: g_gtend_credits_total_height += 20;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
#else
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 500; credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_ROLE: g_gtend_credits_total_height += 104; credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_PERSON: g_gtend_credits_total_height += 26;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_SUBITEM: g_gtend_credits_total_height += 6;   credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
        case CREDIT_SRC_TITLE_LARGE_RIGHT:
        case CREDIT_SRC_TITLE_LARGE_CENTER: g_gtend_credits_total_height += 104; credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_LARGE; break;
        case CREDIT_SRC_TITLE_SMALL_RIGHT:
        case CREDIT_SRC_TITLE_SMALL_CENTER: g_gtend_credits_total_height += 26;  credit_items[g_gtend_credits_item_count].font = CREDIT_FONT_SMALL; break;
#endif
        }
        switch (credit_items[g_gtend_credits_item_count].font) {
        case CREDIT_FONT_SMALL:
#if defined(VERSION_US) || defined(VERSION_EU)
            credit_items[g_gtend_credits_item_count].h = 20;
#else
            credit_items[g_gtend_credits_item_count].h = 19;
#endif
            break;
        case CREDIT_FONT_LARGE:
            credit_items[g_gtend_credits_item_count].h = 26;
            break;
        default:
#if defined(VERSION_US) || defined(VERSION_EU)
            credit_items[g_gtend_credits_item_count].h = 20;
#else
            credit_items[g_gtend_credits_item_count].h = 19;
#endif
            break;
        }
        credit_items[g_gtend_credits_item_count].y = g_gtend_credits_total_height;
        credit_items[g_gtend_credits_item_count].w = font_string_width(credit_items[g_gtend_credits_item_count].font, credit_items[g_gtend_credits_item_count].str);
        credit_items[g_gtend_credits_item_count].x = 608 - credit_items[g_gtend_credits_item_count].w;
        switch (k_gtend_credits_source_table[i].type) {
#if defined(VERSION_EU)
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 88; break;
        case CREDIT_SRC_ROLE: case CREDIT_SRC_PERSON: case CREDIT_SRC_TITLE_LARGE_RIGHT: g_gtend_credits_total_height += 26; break;
        case CREDIT_SRC_TITLE_LARGE_CENTER:
            g_gtend_credits_total_height += 26;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case CREDIT_SRC_SUBITEM: case CREDIT_SRC_TITLE_SMALL_RIGHT: g_gtend_credits_total_height += 12; break;
        case CREDIT_SRC_TITLE_SMALL_CENTER:
            g_gtend_credits_total_height += 12;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#elif defined(VERSION_US)
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 100; break;
        case CREDIT_SRC_ROLE: case CREDIT_SRC_PERSON: case CREDIT_SRC_TITLE_LARGE_RIGHT: g_gtend_credits_total_height += 26; break;
        case CREDIT_SRC_TITLE_LARGE_CENTER:
            g_gtend_credits_total_height += 26;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case CREDIT_SRC_SUBITEM: case CREDIT_SRC_TITLE_SMALL_RIGHT: g_gtend_credits_total_height += 12; break;
        case CREDIT_SRC_TITLE_SMALL_CENTER:
            g_gtend_credits_total_height += 12;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#else
        case CREDIT_SRC_HEADING: g_gtend_credits_total_height += 100; break;
        case CREDIT_SRC_ROLE: case CREDIT_SRC_PERSON: case CREDIT_SRC_TITLE_LARGE_RIGHT: g_gtend_credits_total_height += 25; break;
        case CREDIT_SRC_TITLE_LARGE_CENTER:
            g_gtend_credits_total_height += 25;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
        case CREDIT_SRC_SUBITEM: case CREDIT_SRC_TITLE_SMALL_RIGHT: g_gtend_credits_total_height += 13; break;
        case CREDIT_SRC_TITLE_SMALL_CENTER:
            g_gtend_credits_total_height += 13;
            credit_items[g_gtend_credits_item_count].x = 320 - credit_items[g_gtend_credits_item_count].w / 2;
            break;
#endif
        }
        g_gtend_credits_item_count++;
    }
}

#include <sys/types.h>
#include <libcd.h>
#include <libspu.h>
#include "gt_crt.h"
#include "gtos_state.h"
#include "ot_layer.h"
#include "screen_rect.h"
#include "system_dat_def.h"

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
