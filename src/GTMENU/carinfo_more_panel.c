#include "gt_crt.h"
#include "menu_event.h"
#include "page_draw.h"
#include "region.h"
#include "screen_rect.h"
#include "gtmenu_internal.h"

void page_open_carinfo(int page_id);
void car_preview_set_pitch_gtmenu(int pitch);

void carinfo_more_close(void)
{
    unsigned short return_page;

    g_gtmenu_active_event_handler = g_gtmenu_jp_carinfo_prev_handler;
    car_preview_set_pitch_gtmenu(-96);
    return_page = *(unsigned short *)&g_gtmenu_carinfo_more_ret_page;
    *(short *)&g_gtmenu_prev_page_id = *(unsigned short *)&g_gtmenu_cur_page_id;
    *(short *)&g_gtmenu_cur_page_id = return_page;
    page_open_carinfo(return_page << 0x10 >> 0x10);
}

/* Car-info page command dispatcher (URL, info pages P1/P2/P3, and INFO_BACK). */

void menu_play_sfx_gtmenu(int id);
void load_menu_page(char *page_name);
int gtmenu_strcasecmp(char *, char *);

int carinfo_more_command(void)
{
    int handled = 0;
    char *name = g_gtmenu_hovered_link_cmd;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (strcmp(name, "INFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_more_close();
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page1_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page2_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page2_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page3_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page3_htm);
    } else if (name != 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(name);
    } else {
        menu_play_sfx_gtmenu(6);
    }
#else
    if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page1_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page2_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page2_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page3_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page3_htm);
    } else if (strcmp(name, "INFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_more_close();
    } else if (name != 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(name);
    } else {
        menu_play_sfx_gtmenu(6);
    }
#endif
    return handled;
}

struct PulseState;
void pulse_box(int ot, int box, struct PulseState *state);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);
void draw_logo(int ot, int spriteX, int spriteY);

void carinfo_more_draw(int ot)
{
    PackedScreenBox rect1 = { (PackedScreenPoint){{50, 32}}, (PackedScreenPoint){{589, 190}} };
    PackedScreenBox rect2, values;

    values.p0.s.x = 546;
    values.p0.s.y = 217;
    values.p1.s.x = 617;
    values.p1.s.y = 255;
    rect2 = values;
#ifdef REGION_PAL
    rect2.p0.s.y += PAL_Y_OFFSET;
    rect1.p0.s.y += PAL_Y_OFFSET;
#endif
    draw_logo(ot, 80, 48 + PAL_Y_OFFSET);
    car_preview_set_viewport((unsigned short *)&rect1);
    car_preview_draw(0);
#ifndef VERSION_WEST
    pulse_box(ot, (int)&rect2, 0);
#endif
}

void car_preview_rotate_yaw(int yaw_delta);

void carinfo_more_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(5);
        carinfo_more_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carinfo_more_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carinfo_more_command();
        }
        break;
    }
}
