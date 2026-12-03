#include "region.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

void draw_menu_icon(int, int, int, int);
void menu_font_set_color(int);
void menu_font_select(int);
void menu_font_draw_text(int, int, int, char *);

enum {
    TROPHY_RANK_GOLD = 1,
    TROPHY_RANK_SILVER = 2,
    TROPHY_RANK_BRONZE = 3
};

enum {
    TROPHY_FONT_RANK = 1
};

enum {
    EVENT_TROPHY_LIC_B = 1,
    EVENT_TROPHY_LIC_A = 2,
    EVENT_TROPHY_LIC_IA = 3
};

static void draw_trophy_or_rank(int ot, short x, short y, int rank)
{
    char buf[8];

    if (rank <= 0) {
        return;
    }
    switch (rank) {
    case TROPHY_RANK_GOLD:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 19);
#else
        draw_menu_icon(ot, x, y, 17);
#endif
        break;
    case TROPHY_RANK_SILVER:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 20);
#else
        draw_menu_icon(ot, x, y, 18);
#endif
        break;
    case TROPHY_RANK_BRONZE:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 21);
#else
        draw_menu_icon(ot, x, y, 19);
#endif
        break;
    default:
        crt_sprintf_gtos_alias(buf, "%d", rank);
        menu_font_set_color(0x00185880);
        menu_font_select(TROPHY_FONT_RANK);
        menu_font_draw_text(ot, x + 6, y + 5, buf);
        break;
    }
}

extern short g_gtmenu_event_badge_blink_timer;
int license_get_award(int);
static void draw_trophy_or_rank(int, short, short, int);

int get_race_trophy(int);

#ifdef VERSION_WEST
#define EVENT_BADGE_ICON 0x17
#else
#define EVENT_BADGE_ICON 0x15
#endif

void draw_event_trophies(int ot)
{
    short y;
    int id = g_gtmenu_cur_page_id;

    if (g_gtmenu_event_badge_blink_timer >= 60) {
        g_gtmenu_event_badge_blink_timer = 0;
    }
    g_gtmenu_event_badge_blink_timer++;

    if (id == 0x12) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 142 + PAL_Y_OFFSET;
            if (license_get_award(EVENT_TROPHY_LIC_B)) {
                draw_menu_icon(ot, 0xb7, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x13d, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x1c4, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x24b, y, EVENT_BADGE_ICON);
            }
            y += 158;
            if (license_get_award(EVENT_TROPHY_LIC_A)) {
                draw_menu_icon(ot, 0xf0, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x172, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x1f9, y, EVENT_BADGE_ICON);
            }
        }
        draw_trophy_or_rank(ot, 0x7f, 0x68 + PAL_Y_OFFSET, get_race_trophy(7));
        draw_trophy_or_rank(ot, 0x104, 0x68 + PAL_Y_OFFSET, get_race_trophy(8));
        draw_trophy_or_rank(ot, 0x18b, 0x68 + PAL_Y_OFFSET, get_race_trophy(9));
        draw_trophy_or_rank(ot, 0x211, 0x68 + PAL_Y_OFFSET, get_race_trophy(6));
        draw_trophy_or_rank(ot, 0xc1, 0x106 + PAL_Y_OFFSET, get_race_trophy(16));
        draw_trophy_or_rank(ot, 0x148, 0x106 + PAL_Y_OFFSET, get_race_trophy(17));
        draw_trophy_or_rank(ot, 0x1cd, 0x106 + PAL_Y_OFFSET, get_race_trophy(18));
    } else if (id == 0x13) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 138 + PAL_Y_OFFSET;
            if (license_get_award(EVENT_TROPHY_LIC_A)) {
                draw_menu_icon(ot, 0xda, y, EVENT_BADGE_ICON);
            }
            if (license_get_award(EVENT_TROPHY_LIC_IA)) {
                draw_menu_icon(ot, 0x176, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x212, y, EVENT_BADGE_ICON);
            }
            y += 155;
            if (license_get_award(EVENT_TROPHY_LIC_A)) {
                draw_menu_icon(ot, 0xdc, y, EVENT_BADGE_ICON);
            }
            if (license_get_award(EVENT_TROPHY_LIC_IA)) {
                draw_menu_icon(ot, 0x178, y, EVENT_BADGE_ICON);
                draw_menu_icon(ot, 0x214, y, EVENT_BADGE_ICON);
            }
        }
        draw_trophy_or_rank(ot, 0xa2, 0x60 + PAL_Y_OFFSET, get_race_trophy(15));
        draw_trophy_or_rank(ot, 0x13f, 0x60 + PAL_Y_OFFSET, get_race_trophy(19));
        draw_trophy_or_rank(ot, 0x1d9, 0x60 + PAL_Y_OFFSET, get_race_trophy(20));
        draw_trophy_or_rank(ot, 0xa2, 0xfc + PAL_Y_OFFSET, get_race_trophy(4));
        draw_trophy_or_rank(ot, 0x13e, 0xfc + PAL_Y_OFFSET, get_race_trophy(5));
        draw_trophy_or_rank(ot, 0x1da, 0xfc + PAL_Y_OFFSET, get_race_trophy(21));
    } else if (id == 0x0d) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 111 + PAL_Y_OFFSET;
            if (license_get_award(EVENT_TROPHY_LIC_B)) {
                draw_menu_icon(ot, 0x192, y, EVENT_BADGE_ICON);
            }
            if (license_get_award(EVENT_TROPHY_LIC_A)) {
                draw_menu_icon(ot, 0x233, y, EVENT_BADGE_ICON);
            }
            y += 170;
            if (license_get_award(EVENT_TROPHY_LIC_A)) {
                draw_menu_icon(ot, 0x192, y, EVENT_BADGE_ICON);
            }
            if (license_get_award(EVENT_TROPHY_LIC_IA)) {
                draw_menu_icon(ot, 0x233, y, EVENT_BADGE_ICON);
            }
        }
        draw_trophy_or_rank(ot, 0x15e, 0x3f + PAL_Y_OFFSET, get_race_trophy(0));
        draw_trophy_or_rank(ot, 0x1fc, 0x3f + PAL_Y_OFFSET, get_race_trophy(1));
        draw_trophy_or_rank(ot, 0x15d, 0xed + PAL_Y_OFFSET, get_race_trophy(2));
        draw_trophy_or_rank(ot, 0x1fc, 0xed + PAL_Y_OFFSET, get_race_trophy(3));
    }
}
