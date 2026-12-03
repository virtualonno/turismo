#include "gtos_internal.h"
#include "menu_list.h"
#include "texture_sprite.h"
#include "time_record_def.h"

typedef union {
    struct { short x0, y0, x1, y1; } s;
    int words[2];
} RecordLine;

int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
void draw_time(int, int, int, unsigned char *);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
int car_display_name(int);
void font_set_tint(unsigned int rgb);
char *format_lap_time(char *dst, unsigned int time_ms);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

#ifdef VERSION_WEST
int machine_name(int car);
#endif
#if defined(VERSION_US)
extern char g_gtos_us_no_records_label[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_no_records_label[];
#else
extern char k_gtos_jp_record_none_label[];
#endif

void course_draw_record_row(int screen, int x, int y, int brightness, struct TimeRecord *record, int color)
{
    RecordLine line;
    unsigned char time[16];
    RecordLine bounds;

    font_set_tint(menu_palette_color(0, brightness));
    if (record->time == 0) {
#if defined(VERSION_US)
        draw_spaced_text(screen, x - 40, y, (int)g_gtos_us_no_records_label, 0);
#elif defined(VERSION_EU)
        draw_spaced_text(screen, x - 40, y, (int)g_gtos_eu_no_records_label, 0);
#else
        draw_spaced_text(screen, x - 40, y, (int)k_gtos_jp_record_none_label, 0);
#endif
    } else {
        int car;
        int carWidth, driverWidth, width, row, right;

        format_lap_time((char *)time, record->time);
        draw_time(screen, x - 40, y, time);
        font_set_tint(menu_gray_color(brightness));
        row = y + 10;
#ifdef VERSION_WEST
        car = machine_name(record->car);
#else
        car = car_display_name(record->car);
#endif
        carWidth = font_text_width_spaced(1, (char *)car, 0);
        driverWidth = font_text_width_spaced(1, (char *)record, 1);
        right = carWidth - 128;
        draw_spaced_text(screen, x - right, row, car, 0);
        draw_spaced_text(screen, x - 120, row, (int)record, 1);
        width = 246 - carWidth - driverWidth;
        if (width - 2 > 0) {
            short yy;
            short x0, x1;
            int offset = driverWidth - 120;
            int left = x + offset;
            x0 = left + 2;
            yy = y + 17;
            x1 = left + width - 1;
            bounds.s.x0 = x0;
            bounds.s.y0 = yy;
            bounds.s.x1 = x1;
            bounds.s.y1 = yy;
            line = bounds;
            draw_rect_outline((void *)screen, &line, color);
        }
    }
}

extern char *g_gtos_course_title_ptrs_normal[];
extern char *g_gtos_course_title_ptrs_hifi[];
extern unsigned char g_gtos_course_select_theme_color;
extern char k_gtos_jp_record_total_label[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_jp_record_fastest_lap_label[];
#endif
extern unsigned char g_gtmain_arcade_records_bss[];
extern char g_gtos_arcade_tt_records[];
extern char g_gtos_arcade_hifi_records[];

struct TimeRecord;

void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void font_set_face(int font);
void font_set_mode(int code);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void course_draw_card(int ot, int x, int y, int fade, int idx, int drawFlag, int yOff, int parity)
{
    char *base;
    char *total_record;
    char *rec;
    int color;
    char *title;

    switch (g_gtos_main_menu_dest_id) {
    case 6:
        base = g_gtos_arcade_hifi_records + idx * 180;
        total_record = base + 20;
        rec = base;
        break;
    case 1:
        base = g_gtos_arcade_tt_records + idx * 180;
        total_record = base + 20;
        rec = base;
        break;
    default:
        base = g_gtmain_arcade_records_bss + idx * 40;
        total_record = base + 20;
        rec = base;
        break;
    }

    color = menu_palette_color(g_gtos_course_select_theme_color, fade);
    font_set_tint(menu_palette_color(7, fade));
    font_set_face(1);
    font_set_mode(0);

    if (g_gtos_main_menu_dest_id != 2) {
        int lx = x - 144;
        int y1 = y + 176;
        int y2 = y + 200;
#if defined(VERSION_US) || defined(VERSION_EU)
        char *lbl = k_gtos_jp_record_total_label;
        draw_spaced_text(ot, lx, y1, (int)lbl, 0);
        draw_spaced_text(ot, lx, y2, (int)(lbl + 14), 0);
#else
        draw_spaced_text(ot, lx, y1, (int)k_gtos_jp_record_total_label, 0);
        draw_spaced_text(ot, lx, y2, (int)k_gtos_jp_record_fastest_lap_label, 0);
#endif
        course_draw_record_row(ot, x, y1, fade, (struct TimeRecord *)total_record, color);
        course_draw_record_row(ot, x, y2, fade, (struct TimeRecord *)rec, color);
    }

    font_set_face(2);
    font_set_tint(menu_gray_color(fade));
    if (g_gtos_main_menu_dest_id == 6) {
        title = g_gtos_course_title_ptrs_hifi[idx];
    } else {
        title = g_gtos_course_title_ptrs_normal[idx];
    }
    font_print_string(ot, x - (font_string_width(2, title) >> 1), y + 68, (int)title);

    if (drawFlag != 0) {
        int b = fade & 0xff;
        int col = b | (b << 8) | (b << 16) | 0x01000000;
        int dy = yOff + 88;
        int xy = ((x - 16) & 0xffff) | ((y + dy) << 16);
        unsigned sum = (unsigned)parity + idx;
        int p;
        p = (int)((unsigned)sum << 31) < 0;
        add_sprite_prim(
            (unsigned int *)(ot + 8),
            xy,
            ((p * 5) << 12) | ((((p * 16 + 896) >> 4) | 0x7dc0) << 16),
            0x005000a0,
            col);
        add_tpage_prim((unsigned int *)(ot + 8), 570);
    }
}

/* Arcade course select: draws the course list and the selected course's card and picture,
   with the course movie's frame when one is showing. */

extern struct MenuList g_gtos_course_list_normal_west;
extern struct MenuList g_gtos_course_list_hifi_west;
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);

int course_select_draw(int ot, int x, int y, int fb_y, int fade)
{
    int y_off;
    struct MenuList *list;
    TextureSprite *sprites;
    int parity;
    int mode;
    struct Info info;
    int alpha;
    int shown;
    int card_ot;

    y_off = 0;
    list = (struct MenuList *)&g_gtos_course_list_normal_west;
    sprites = (TextureSprite *)g_gtos_arcade_course_sprs;
#if defined(VERSION_US) || defined(VERSION_EU)
    parity = 36;
#else
    parity = 35;
#endif
    mode = g_gtos_main_menu_dest_id;
    if (mode != 2) {
        if (mode == 6) {
            list = (struct MenuList *)&g_gtos_course_list_hifi_west;
            sprites = (TextureSprite *)g_gtos_arcade_bonus_course_sprs;
#if defined(VERSION_US) || defined(VERSION_EU)
            parity = 44;
#else
            parity = 43;
#endif
        }
    } else {
        y_off = 16;
    }
    menu_list_draw(&info, ot, list, x + 160, y + 62, fade, 1);
    if (info.previous >= 0) {
        alpha = info.prev_alpha >> 1;
        course_draw_card(ot, info.prev_x, y, alpha, info.previous, 0, y_off, parity);
        draw_sprite(&sprites[info.previous], ot, info.prev_x - 144, y + 84 + y_off, alpha);
    }
    alpha = info.alpha >> 1;
    shown = course_movie_shown_buf();
    card_ot = ot + 4;
    course_draw_card(card_ot, info.x, y, alpha, info.current, shown < 0, y_off, parity);
    draw_sprite(&sprites[info.current], card_ot, info.x - 144, y + 84 + y_off, alpha);
    if (shown >= 0) {
        add_sprite_prim(card_ot, ((info.x - 16) & 0xffff) | ((y + 88 + y_off) << 16), ((shown << 15) & 0x8000) | 0x3ff00000, 0x5000a0, 0);
        add_tpage_prim(card_ot, 0x327);
    }
    return 0;
}
