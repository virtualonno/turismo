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
int g_gtend_credits_source_count = 296;
int g_gtend_credits_item_count = 296;
#else
#include "gtend_credits_jp.inc"
int g_gtend_credits_source_count = 270;
int g_gtend_credits_item_count = 270;
#endif
int g_gtend_credits_total_height = 0;
extern CreditItem credit_items[];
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
