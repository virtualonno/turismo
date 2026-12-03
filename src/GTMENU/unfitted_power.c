#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "car_list.h"
#include "region.h"

int garage_get_current_car();
void menu_font_set_color();
void menu_font_draw_text(int ot, int x, int y, char *str_in);

#if defined(VERSION_US) || defined(VERSION_EU)
char dash_text[8] = "- - - -";
void menu_font_set_color(int);
int menu_font_measure_text(int, const char *);

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    short x0 = *x;

    if ((unsigned short)(item - 0x1a) < 0x10) {
        int w;

        menu_font_set_color(0x808080);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x -= w;
        menu_font_draw_text(ot, *x, *y, dash_text);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x = x0 - w;
        menu_font_draw_text(ot, *x, *y, dash_text);
    }
}
#else
static const char dash_text[8] = "- - - -";
const char ps_format[8] = "%dps";

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    int text[4];
    int dst;
    int y0;
    int x0;
    int y1;
    int x1;

    if ((unsigned char)((unsigned int)(item - 0x1a & 0xffff) < 0x10) != 0) {
        menu_font_set_color(0x808080);
        *x += 0x42;
        if (garage_get_current_car() < 0) {
            crt_strcpy((int)&text, (int)dash_text);
            dst = ot;
        } else {
            crt_sprintf_gtos_alias((int)&text, (int)ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
            dst = ot;
        }
        y0 = *(unsigned short *)y + 0x1e;
        *y = y0;
        x0 = *x;
        menu_font_draw_text(dst, x0, y0 << 0x10 >> 0x10, (int)&text);
        y1 = *(unsigned short *)y + 0x1e;
        *y = y1;
        x1 = *x;
        menu_font_draw_text(ot, x1, y1 << 0x10 >> 0x10, (int)dash_text);
    }
}
#endif

#ifndef VERSION_WEST
extern const char ps_format[];
extern char g_gtmenu_part_preview_car_visible;
extern int g_gtmenu_part_preview_car_spin;
#define SHOP_PREVIEW_VISIBLE g_gtmenu_part_preview_car_visible
#define SHOP_PREVIEW_SPIN g_gtmenu_part_preview_car_spin
#else
extern char dash_text[];
extern char g_gtmenu_tune_preview_visible;
extern int g_gtmenu_tune_preview_rot_step;
extern char g_gtmenu_loc_already_owned_label[];
extern char g_gtmenu_loc_power_unit_label[];
int menu_font_measure_text();
int convert_ps_to_hp(int power);
#define SHOP_PREVIEW_VISIBLE g_gtmenu_tune_preview_visible
#define SHOP_PREVIEW_SPIN g_gtmenu_tune_preview_rot_step
#endif
void menu_font_select();
int insert_commas(char *dst, char *src);
int darken_box();
void pulse_box();
void car_preview_rotate_yaw(int yaw_delta);
void car_preview_set_viewport();
int car_preview_draw();
#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_menu_icon();
#endif

typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ShopPartScreenPoint;

typedef struct {
    ShopPartScreenPoint tl;
    ShopPartScreenPoint br;
} ShopPartScreenBox;

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} ShopPartRect;

void draw_shop_part_info(int ot)
{
    short sel = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *unit = g_gtmenu_loc_power_unit_label;
#endif
    int val = 0;
    char buf1[128];
    char buf2[128];
    ShopPartRect r, box_rect;
    struct { short x, y; } pos;
    ShopPartRect pulse_rect, pulse_src;

#if defined(VERSION_US) || defined(VERSION_EU)
    pos.x = 0x1fe;
#else
    pos.x = 0x17e;
#endif
    pos.y = 0x130;
    if (sel >= 0x2a && sel <= 0x31) {
        pos.y = 0x14c;
    } else if (sel >= 1 && sel <= 0x15) {
        pos.y = 0x162;
    } else if (sel >= 0x16 && sel <= 0x19) {
        pos.y = 0x16d;
    }
#ifdef VERSION_EU
    pos.y += 16;
#endif

    if (g_gtmenu_cur_page_id >= 0xa5 && g_gtmenu_cur_page_id < 0x28f) {
#if !defined(VERSION_US) && !defined(VERSION_EU)
        int bx, by;
#endif
        if (g_gtmenu_tune_selected_part_ptr != 0) {
            val = part_get_price(g_gtmenu_tune_selected_part_ptr);
        }
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_16);

#if defined(VERSION_US) || defined(VERSION_EU)
        box_rect.s.x0 = 0x209;
        box_rect.s.y0 = 0x12b + PAL_Y_OFFSET;
        box_rect.s.x1 = 0x264;
        box_rect.s.y1 = 0x186 + PAL_Y_OFFSET;
        r = box_rect;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, dash_text);
            menu_font_draw_text(ot, pos.x, pos.y, dash_text);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, g_gtmenu_loc_already_owned_label);
            menu_font_draw_text(ot, pos.x, pos.y, g_gtmenu_loc_already_owned_label);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else {
            val = (unsigned int)val / 100;
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            pos.x = 0x1fe - menu_font_measure_text(0, buf2);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_before), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_after), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                pulse_src.s.x0 = 0x62;
                pulse_src.s.y0 = 0xdb + PAL_Y_OFFSET;
                pulse_src.s.x1 = 0xb9;
                pulse_src.s.y1 = 0x10a + PAL_Y_OFFSET;
                pulse_rect = pulse_src;
                pulse_box(ot, &pulse_rect, 0);
            }
        }
#else
        bx = 0x209;
        by = 0x12b;
        box_rect.s.x0 = bx;
        box_rect.s.y0 = by;
        box_rect.s.x1 = 0x262;
        box_rect.s.y1 = 0x184;
        r = box_rect;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Nothing");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Already");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            draw_menu_icon(ot, bx, by, 0x16);
        } else {
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.x += 0x42;
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_after);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                pulse_src.s.x0 = 0x62;
                pulse_src.s.y0 = 0xdb;
                pulse_src.s.x1 = 0xb9;
                pulse_src.s.y1 = 0x10a;
                pulse_rect = pulse_src;
                pulse_box(ot, &pulse_rect, 0);
            }
        }
#endif
        if (*(unsigned char *)&SHOP_PREVIEW_VISIBLE != 0) {
            *(ShopPartScreenBox *)&box_rect = (ShopPartScreenBox){
                (ShopPartScreenPoint){ { 0xa0, 0x37 + PAL_Y_OFFSET } },
                (ShopPartScreenPoint){ { 0x1ca, 0xf2 } }
            };
            car_preview_rotate_yaw(*(short *)&SHOP_PREVIEW_SPIN);
            car_preview_set_viewport(&box_rect);
            car_preview_draw(0);
        }
    }
}
