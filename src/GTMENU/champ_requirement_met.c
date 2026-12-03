#include "gtmenu_internal.h"
/* Whether the three flags a license-gated entry checks before showing NEED-CHAMP.HTM are all set. */
int get_race_trophy(int);

int champ_requirement_met(void)
{
    int ret = 0;

    if (get_race_trophy(0) == 1 && get_race_trophy(1) == 1) {
        ret = get_race_trophy(2) == 1;
    }
    return ret;
}

int garage_get_current_car(void);
void *garage_get_car(int slot_index);
int license_get_award(int);
void menu_play_sfx_gtmenu(int);
void confirm_open(int, int, unsigned short, int);

enum {
    LEAGUE_SUNDAY_CUP = 0,
    LEAGUE_CLUBMAN_CUP = 1,
    LEAGUE_GT_CUP = 2,
    LEAGUE_GT_WORLD_CUP = 3
};

enum {
    LEAGUE_LIC_B = 1,
    LEAGUE_LIC_A = 2,
    LEAGUE_LIC_IA = 3
};

int check_league_entry(int league_id)
{
    int ok = 0;

    if (garage_get_current_car() < 0) {
        return 0;
    }
    garage_get_car(garage_get_current_car());
    switch (league_id) {
    case LEAGUE_SUNDAY_CUP:
        ok = (license_get_award(LEAGUE_LIC_B) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_CLUBMAN_CUP:
        ok = (license_get_award(LEAGUE_LIC_A) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_GT_CUP:
        ok = (license_get_award(LEAGUE_LIC_A) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_GT_WORLD_CUP:
        ok = champ_requirement_met();
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(16, 0, g_gtmenu_cur_page_id, 2);
            break;
        }
        ok = (license_get_award(LEAGUE_LIC_IA) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(6);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    }
    return ok;
}
