#include "gtmenu_internal.h"

int garage_get_current_car(void);
void *garage_get_car(int slot_index);
int license_get_award(int);
int car_matches_race_filter(const unsigned short *car, int field, int value);
void menu_play_sfx_gtmenu(int);
void confirm_open(int, int, unsigned short, int);

enum {
    NAT_EVT_MEGA_SPEED = 3,
    NAT_EVT_US_VS_JP = 4,
    NAT_EVT_UK_VS_JP = 5,
    NAT_EVT_UK_VS_US = 6,
    NAT_EVT_GV300_ENDURO = 7,
    NAT_EVT_SSR11_ENDURO_1 = 8,
    NAT_EVT_SSR11_ENDURO_2 = 9
};

enum {
    NAT_LIC_A = 2,
    NAT_LIC_IA = 3
};

enum {
    NAT_FILTER_COUNTRY = 0,
    NAT_FILTER_RACING_CAR = 2,
    NAT_FILTER_RACING_MOD = 4
};

int check_nationality_event_entry(int event_id)
{
    int ok;
    int car;

    if (garage_get_current_car() < 0) {
        return 0;
    }
    car = garage_get_car(garage_get_current_car());
    switch (event_id) {
    case NAT_EVT_MEGA_SPEED:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case NAT_EVT_US_VS_JP:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 0) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 1));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(17, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_UK_VS_JP:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 0) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(18, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_UK_VS_US:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 1) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(19, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_GV300_ENDURO:
    case NAT_EVT_SSR11_ENDURO_1:
        ok = license_get_award(NAT_LIC_IA) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case NAT_EVT_SSR11_ENDURO_2:
        ok = license_get_award(NAT_LIC_IA) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && !car_matches_race_filter(car, NAT_FILTER_RACING_CAR, 0) && !car_matches_race_filter(car, NAT_FILTER_RACING_MOD, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(6);
                confirm_open(25, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    default:
        ok = 1;
        break;
    }
    return ok;
}
