#include "car_db.h"
#include "font_glyph.h"
#include "gt_crt.h"
#include "menu_overlays.h"
#include "region.h"
#include "screen_rect.h"
#include "gtmenu_internal.h"

void draw_menu_icon(int ot, int x, int y, int icon);
void menu_font_set_color(int color);
void menu_font_select(int id);
void menu_font_draw_text(int ot, int x, int y, char *str_in);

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
int license_get_award(int idx);

int get_race_trophy(int cup);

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

#ifdef VERSION_US
int credits_get(void);
#else
#endif

void draw_credit_balance(int ot)
{
    long long credits;
    MenuTextPosition pos;

#ifdef VERSION_US
    credits = (long long)credits_get() * 100;
#else
    credits = (long long)credits_get() * 100;
#endif
    pos.s.x = 310;
    pos.s.y = 416;
#ifdef VERSION_EU
    pos.s.y += 16;
#endif
    menu_font_set_color(credits < 0 ? 0x80 : 0x8080);
    menu_font_select(MENU_FONT_16);
    font_print_amount(ot, pos.s.x, pos.s.y, 1, credits);
}

int garage_get_current_car(void);
void *garage_get_car(int slot_index);
unsigned char *string_table_nth(unsigned char *p, int count);

void draw_current_car_name(int ot)
{
    struct CarDb *db = car_db_get_table(13);
    CarDbEntry *entries = db->entries;

    if (garage_get_current_car() >= 0) {
        unsigned short *car = garage_get_car(garage_get_current_car());
        MenuTextPosition pos;
        unsigned int model_name;

        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_16);
        pos.s.x = 400;
        pos.s.y = 416;
#ifdef VERSION_EU
        pos.s.y += 16;
#endif
        model_name = entries[*car & 0xfff].model_name;
        menu_font_draw_text(ot, pos.s.x, pos.s.y,
                      (char *)string_table_nth(db->names->tab[model_name >> 16], model_name & 0xffff) + 1);
    }
}

/* The game day label at the foot of a menu page. */

#ifdef VERSION_EU
extern char g_gtmenu_eu_loc_day_fmt[];
#define DAY_FMT g_gtmenu_eu_loc_day_fmt
#elif defined(VERSION_US)
extern char g_gtmenu_us_loc_day_fmt[];
#define DAY_FMT g_gtmenu_us_loc_day_fmt
#else
extern char k_gtmenu_jp_str_day_suffix[];
#endif
int game_day_get(void);
int menu_font_measure_text(int unused_mode, char *text);

void draw_game_day(int ot)
{
    int day;
    int text[8];

    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_16);
    day = game_day_get();
#ifdef VERSION_WEST
    crt_sprintf_gtos_alias((char *)text, DAY_FMT, day);
    menu_font_draw_text(ot, 0x18, 0x1a0 + PAL_Y_OFFSET, (char *)text);
#else
    crt_sprintf_gtos_alias((char *)text, "%ld%s", day, k_gtmenu_jp_str_day_suffix);
    menu_font_draw_text(ot, 0x6e - menu_font_measure_text(0, (char *)text), 0x1a0, (char *)text);
#endif
}

char *license_get_results(int idx);

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmenu_intl_license_times[];
int license_get_award(int);
void menu_font_select(int);
void menu_font_set_color(int);
void menu_font_draw_text(int, int, int, char *);
char *format_lap_time_us(char *, unsigned int);
#endif

enum {
    LIC_PAGE_B = 9,
    LIC_PAGE_A = 10,
    LIC_PAGE_IA = 11
};

enum {
    LIC_RES_TIER_B = 1,
    LIC_RES_TIER_A = 2,
    LIC_RES_TIER_IA = 3
};

enum {
    LIC_RES_FONT_TIME = 0
};

void draw_license_results(int ot)
{
    int count = 0;
    char *results = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    int total_time = 0;
    int license_idx = 0;
    int cleared = 0;
    char show_times = 1;
    unsigned char *records = g_gtmenu_intl_license_times;
#endif
    int x, y;
    int i;

    switch (g_gtmenu_cur_page_id) {
    case LIC_PAGE_B:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(LIC_RES_TIER_B);
#endif
        results = license_get_results(LIC_RES_TIER_B);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 0;
#endif
        count = 8;
        break;
    case LIC_PAGE_A:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(LIC_RES_TIER_A);
#endif
        results = license_get_results(LIC_RES_TIER_A);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 1;
#endif
        count = 8;
        break;
    case LIC_PAGE_IA:
#if defined(VERSION_US) || defined(VERSION_EU)
        cleared = license_get_award(LIC_RES_TIER_IA);
#endif
        results = license_get_results(LIC_RES_TIER_IA);
#if defined(VERSION_US) || defined(VERSION_EU)
        license_idx = 2;
#endif
        count = 8;
        break;
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    if (show_times) {
        y = 58;
        x = 138;
    } else {
        y = 75;
        x = 267;
    }
#ifdef VERSION_EU
    y += 16;
#endif
    for (i = 0; i < count; i++) {
        char grade = results[i];
        int idx = 3 - grade;
        if (show_times) {
            char buf[16];
            if (grade != 0) {
                int *entry;
                draw_menu_icon(ot, (short)x, (short)y, idx + 19);
                entry = (int *)(records + (idx * 28 + i * 224 + license_idx * 1792));
                format_lap_time_us(buf, entry[9]);
                total_time += entry[9];
            } else {
                format_lap_time_us(buf, 0);
            }
            menu_font_set_color(0x808080);
            menu_font_select(LIC_RES_FONT_TIME);
            menu_font_draw_text(ot, 500, y + 6, buf);
        }
        if (results[i] != 0) {
            draw_menu_icon(ot, (short)x, (short)y, idx + 19);
        }
        y += 38;
    }
    if (show_times && count != 0) {
        char buf[16];
        menu_font_set_color(0x808080);
        menu_font_select(LIC_RES_FONT_TIME);
        if (cleared != 0) {
            format_lap_time_us(buf, total_time);
        } else {
            format_lap_time_us(buf, 0);
        }
        menu_font_draw_text(ot, 500, y + 6, buf);
    }
#else
    x = 267;
    y = 75;
    for (i = 0; i < count; i++) {
        if (results[i] != 0) {
            draw_menu_icon(ot, (short)x, (short)y, 20 - results[i]);
        }
        y += 38;
    }
#endif

    if (g_gtmenu_cur_page_id != 0x297) {
#if defined(VERSION_US) || defined(VERSION_EU)
        x = 110;
#ifdef VERSION_EU
        y = 436;
#else
        y = 412;
#endif
#else
        x = 127;
        y = 410;
#endif
        if (g_gtmenu_cur_page_sub_id == 54) {
            draw_menu_icon(ot, (short)x, (short)y, 0);
        } else if (g_gtmenu_cur_page_sub_id == 55) {
            draw_menu_icon(ot, (short)x, (short)y, 1);
        } else if (g_gtmenu_cur_page_sub_id == 56) {
            draw_menu_icon(ot, (short)x, (short)y, 2);
        }
    }
    draw_event_trophies(ot);
}

void draw_menu_page_pulse(int ot)
{
#ifdef VERSION_EU
    PackedScreenRect short_rect = ({ PackedScreenRect r; r.s.x0 = 546; r.s.y0 = 58 + 16; r.s.x1 = 615; r.s.y1 = 93 + 16; r; });
    PackedScreenRect tall_rect = ({ PackedScreenRect r; r.s.x0 = 546; r.s.y0 = 58 + 16; r.s.x1 = 615; r.s.y1 = 129 + 16; r; });
#else
    PackedScreenRect short_rect = ({ PackedScreenRect r; r.s.x0 = 546; r.s.y0 = 58; r.s.x1 = 615; r.s.y1 = 93; r; });
    PackedScreenRect tall_rect = ({ PackedScreenRect r; r.s.x0 = 546; r.s.y0 = 58; r.s.x1 = 615; r.s.y1 = 129; r; });
#endif
    int page_id = g_gtmenu_cur_page_id;

    if (g_gtmenu_cur_page_sub_id == 50 || g_gtmenu_cur_page_sub_id == 51 || page_id == 18) {
        pulse_box(ot, &short_rect, 0);
    }
    if (page_id == 19) {
        pulse_box(ot, &tall_rect, 0);
    }
}

#define MAKE_MENU_RECT(x0_, y0_, x1_, y1_) ({ \
    ScreenRect _r; \
    _r.x0 = (x0_); \
    _r.y0 = (y0_); \
    _r.x1 = (x1_); \
    _r.y1 = (y1_); \
    _r; \
})

void draw_hifi_overlay(int ot, int mode)
{
    ScreenRect steady = MAKE_MENU_RECT(546, 90 + PAL_Y_OFFSET, 611, 122 + PAL_Y_OFFSET);
    ScreenRect pulse = MAKE_MENU_RECT(549, 60 + PAL_Y_OFFSET, 610, 90 + PAL_Y_OFFSET);

    if (mode == 0) {
        darken_box(ot, &steady, 0xff);
    } else if (mode == 2) {
        pulse_box(ot, &pulse, 0);
    }
}
