/* Car-info screen: carry out a CARINFO_* page command. */
#include "carinfo.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

#include "menu_overlays.h"
#include "page_draw.h"

#include "menu_event.h"

void menu_play_sfx_gtmenu(int id);
void carinfo_close(void);
void carinfo_leave(void);
void carinfo_select_garage_car(void);
int car_preview_get_color_gtmenu(int car_slot);
int car_preview_color_count_gtmenu(int car_slot);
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
