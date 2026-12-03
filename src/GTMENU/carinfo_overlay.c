#include "carinfo.h"
#include "region.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "menu_event.h"
#include "menu_overlays.h"
#include "page_draw.h"

const char k_gtmenu_drivetrain_rr_str[4] = "RR";
const char k_gtmenu_drivetrain_mr_str[4] = "MR";
const char k_gtmenu_drivetrain_4wd_str[4] = "4WD";
const char k_gtmenu_drivetrain_ff_str[4] = "FF";
const char k_gtmenu_drivetrain_fr_str[4] = "FR";
extern char *drive_type_names[];
extern int carinfo_blink_timer;
extern unsigned short g_gtmenu_carinfo_racemod_flag;
extern short g_gtmenu_carinfo_car_weight;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;
extern char *k_gtmenu_unit_kg_ptr;
extern char *k_gtmenu_unit_lb_ptr;
extern char g_gtmenu_loc_price_label[];
extern char g_gtmenu_loc_drivetrain_label[];
extern char g_gtmenu_loc_power_unit_label[];
int convert_ps_to_hp(int power);
int convert_weight_units(int weight);
static __inline__ int is_imperial_units(void)
{
    return *(unsigned char *)&g_gtmenu_lang_unit_mode == 0;
}
#endif
void draw_logo(int ot, int spriteX, int spriteY);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int get_front_ot(void);
int car_preview_get_color_gtmenu(int car_slot);
int car_preview_color_count_gtmenu(int car_slot);

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} CarInfoOverlayBox;

void carinfo_draw_overlay(void)
{
    int ot = get_front_ot();
    CarDbEntry *car = ((CarListItem *)carinfo_item)->entry.car;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *hp_unit;
    char *wt_unit;
#endif
    char buf[128];
    CarInfoOverlayBox r, box_sold, box_header, box_color;
    int x;
    int y;
    int dy = 30;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (is_imperial_units()) {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_lb_ptr;
    } else {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_kg_ptr;
    }
#endif

    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_16);

    x = 128;
    y = 98 + PAL_Y_OFFSET;
    if (g_gtmenu_carinfo_racemod_flag == 0) {
        const char *name = g_gtmenu_carinfo_color_names + (car_preview_get_color_gtmenu(0) << 6);
        if (name != 0) {
            menu_font_draw_text(ot, x, y, name);
        } else {
            menu_font_draw_text(ot, x, y, "Unknown");
        }
    }

    y = 0x114 + PAL_Y_OFFSET;
    if (((CarListItem *)carinfo_item)->not_for_sale != 0) {
        box_sold.s.x0 = 0x209;
        box_sold.s.y0 = 0x12a + PAL_Y_OFFSET;
        box_sold.s.x1 = 0x264;
        box_sold.s.y1 = 0x185 + PAL_Y_OFFSET;
        r = box_sold;
        darken_box(ot, &r, 0x60);
    } else if (carinfo_mode != 2) {
        int col = 0x80;
        if (carinfo_blink_timer >= 0x1b) {
            col = 0x8080;
        }
        menu_font_set_color(col);
        menu_font_select(MENU_FONT_16);
#if defined(VERSION_US) || defined(VERSION_EU)
        menu_font_draw_text(ot, 0x6c, y, g_gtmenu_loc_price_label);
        x = menu_font_measure_text(0, g_gtmenu_loc_price_label) + 0x7c;
#else
        menu_font_draw_text(ot, 0x6c, y, "PRICE: ");
        x = menu_font_measure_text(0, "PRICE: ") + 0x6c;
#endif
        if (((CarListItem *)carinfo_item)->price == 0) {
            font_print_amount((void *)ot, x, y, 0, (long long)(unsigned int)car->price);
        } else {
            font_print_amount((void *)ot, x, y, 0, (long long)((CarListItem *)carinfo_item)->price);
        }
    }

    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_24);
    x = 0x6c;
    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(buf, "%s %s", g_gtmenu_loc_drivetrain_label, drive_type_names[car->drivetrain]);
#else
    crt_sprintf_gtos_alias(buf, "TYPE %s", drive_type_names[car->drivetrain]);
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(car->power), hp_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(*(unsigned short *)g_gtmenu_carinfo_perf_stats), hp_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dps", car->power);
    } else {
        crt_sprintf_gtos_alias(buf, "%dps", *(unsigned short *)g_gtmenu_carinfo_perf_stats);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(car->mass), wt_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(g_gtmenu_carinfo_car_weight), wt_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dkg\n", car->mass);
    } else {
        crt_sprintf_gtos_alias(buf, "%dkg\n", g_gtmenu_carinfo_car_weight);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    if (*(unsigned char *)&carinfo_mode == 1 || *(unsigned char *)&carinfo_mode == 2) {
        box_header.s.x0 = 0x1e0;
        box_header.s.y0 = 0x3c + PAL_Y_OFFSET;
        box_header.s.x1 = 0x265;
        box_header.s.y1 = 0x5b + PAL_Y_OFFSET;
        box_sold = box_header;
        darken_box(ot, &box_sold, 0xff);
    }

    if (carinfo_mode == 0) {
        box_color.s.x0 = 0x62;
        box_color.s.y0 = 0xdb + PAL_Y_OFFSET;
        box_color.s.x1 = 0xb9;
        box_color.s.y1 = 0x10a + PAL_Y_OFFSET;
        box_header = box_color;
        if (car_preview_color_count_gtmenu(0) >= 2) {
            pulse_box(ot, &box_header, 0);
        } else {
            darken_box(ot, &box_header, 0x60);
        }
    }

    draw_logo(ot, 0x160, 0xf0 + PAL_Y_OFFSET);
    carinfo_blink_timer++;
    if (carinfo_blink_timer >= 0x38) {
        carinfo_blink_timer = 0;
    }
}

/* Car-info screen: leave for the page it was opened from. */

void menu_default_event(MenuEvent *event);
char *page_id_to_name(int id);
void load_menu_page(char *page_name);

void carinfo_close(void)
{
    short page = carinfo_return_page;
    short prev;

    g_gtmenu_active_event_handler = (int)menu_default_event;
    prev = g_gtmenu_cur_page_id;
    carinfo_active = 0;
    g_gtmenu_prev_page_id = prev;
    g_gtmenu_cur_page_id = page;
    g_gtmenu_prev_page_id = CARINFO_PAGE;
    load_menu_page(page_id_to_name(page));
}

/* Car-info screen: hand events back to the page handler without opening a page. */

void carinfo_leave(void)
{
    carinfo_active = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}

/* Car-info screen: carry out a CARINFO_* page command. */



void menu_play_sfx_gtmenu(int id);
void carinfo_close(void);
void carinfo_leave(void);
void carinfo_select_garage_car(void);
void car_preview_next_color_gtmenu(int car_slot);
void confirm_open(int kind, int subject_text, int return_page, int subject_kind);
int dispatch_menu_command(void);

int carinfo_command(void)
{
    const char *command = (const char *)g_gtmenu_hovered_link_cmd;
    int color = car_preview_get_color_gtmenu(0);
    int handled = 0;

    if (command == 0)
        return 0;
    if (strcmp(command, "CARINFO_COLOR_NEXT") == 0) {
        if (car_preview_color_count_gtmenu(0) >= 2) {
            menu_play_sfx_gtmenu(5);
            car_preview_next_color_gtmenu(0);
            handled = 1;
            (*(unsigned short *)g_gtmenu_carinfo_car_record) = ((*(unsigned short *)g_gtmenu_carinfo_car_record) & 0xfff) | (color << 12);
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (strcmp(command, "CARINFO_NEXT") == 0 ||
               strcmp(command, "CARINFO_PREV") == 0) {
        return handled;
    } else if (strcmp(command, "CARINFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        carinfo_close();
        handled = 1;
    } else if (strcmp(command, "CARINFO_MORE") == 0) {
        menu_play_sfx_gtmenu(5);
#if defined(VERSION_US) || defined(VERSION_EU)
        carinfo_more_open(g_gtmenu_carinfo_car_record, carinfo_return_page, 0);
#else
        carinfo_more_open_jp(g_gtmenu_carinfo_car_record, carinfo_return_page, 0);
#endif
        handled = 1;
    } else if (strcmp(command, "CARINFO_SPEC") == 0) {
        menu_play_sfx_gtmenu(5);
        if ((unsigned char)carinfo_mode < 2)
            car_spec_open(g_gtmenu_carinfo_car_record, g_gtmenu_carinfo_car_spec, g_gtmenu_carinfo_perf_stats, carinfo_return_page, 0);
        else
            car_spec_open(g_gtmenu_carinfo_car_record, g_gtmenu_carinfo_car_spec, g_gtmenu_carinfo_perf_stats, carinfo_return_page, 2);
        handled = 1;
    } else if (strcmp(command, "CARINFO_BUY") == 0) {
        if (((CarListItem *)carinfo_item)->not_for_sale != 0) {
            menu_play_sfx_gtmenu(6);
        } else {
            menu_play_sfx_gtmenu(5);
            confirm_open(0, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
        }
        handled = 1;
    } else if (strcmp(command, "CARINFO_CHANGE") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_select_garage_car();
        confirm_open(3, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
    } else {
        carinfo_leave();
        handled = dispatch_menu_command() != 0;
    }
    return handled;
}

/* kept: the definition takes unsigned short; that prototype compiles differently here */
void car_preview_rotate_yaw(int yaw_delta);
extern int carinfo_car_spin;
void carinfo_draw(int ot);
void draw_game_day(int ot);

void carinfo_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(*(short *)&carinfo_car_spin);
        carinfo_draw(event->param);
        draw_current_car_name(event->param);
        draw_credit_balance(event->param);
        draw_game_day(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carinfo_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carinfo_command();
        }
        break;
    }
}
