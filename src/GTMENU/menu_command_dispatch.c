#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "menu_sfx.h"
#include <stdio.h>
#include "game_mode.h"
#include "gt_crt.h"
#include "special_car_link.h"
#include "gtmenu_internal.h"
#include "car_filter.h"
#include "confirm_open.h"
#include "flush_menu_frames.h"
#include "gtmenu_strcasecmp.h"
#include "item_list.h"
#include "scroll_list_draw.h"

/* Maker special-car links: a link to a maker's SPECIAL page opens that maker's special car. */

extern SpecialCarLink g_gtmenu_special_car_link_table[7];

int special_car_command(const char *command)
{
    int found;
    int i;
    SpecialCarLink *table;
    SpecialCarLink *link;

    found = 0;
    i = 0;
    table = g_gtmenu_special_car_link_table;
    while (found == 0 && i < 6) {
        link = (SpecialCarLink *)((i * sizeof(*table)) + (unsigned long)table);
        if (gtmenu_strcasecmp(command, link->page) == 0) {
            if (find_carcode_index(link->car) >= 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                carinfo_open_car(car_db_find_by_code(link->car) & 0xffff, g_gtmenu_cur_page_id);
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            }
            found = 1;
        }
        ++i;
    }
    return found;
}

int car_code_command(char *text)
{
    char buf[8];
    int i;
    int handled = 0;
    char *name = text + 2;

    if (text[0] == 'C' && text[1] == 'C') {
        crt_strcpy(buf, name);
        for (i = 0; i < 5; i++)
            buf[i] |= 0x20;
        if (find_carcode_index(buf) >= 0) {
            menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
            carinfo_open_car((unsigned short)car_db_find_by_code(buf), g_gtmenu_cur_page_id);
        } else {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
        }
        handled = 1;
    }
    return handled;
}

/* Whether the three flags a license-gated entry checks before showing NEED-CHAMP.HTM are all set. */
int get_race_trophy(int cup);

static int champ_requirement_met(void)
{
    int ret = 0;

    if (get_race_trophy(0) == 1 && get_race_trophy(1) == 1) {
        ret = get_race_trophy(2) == 1;
    }
    return ret;
}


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
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_CLUBMAN_CUP:
        ok = (license_get_award(LEAGUE_LIC_A) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_GT_CUP:
        ok = (license_get_award(LEAGUE_LIC_A) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case LEAGUE_GT_WORLD_CUP:
        ok = champ_requirement_met();
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(16, 0, g_gtmenu_cur_page_id, 2);
            break;
        }
        ok = (license_get_award(LEAGUE_LIC_IA) != 0);
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    }
    return ok;
}

static const char k_gtmenu_cmd_course8[8] = "COURSE8";
static const char k_gtmenu_cmd_coursebr[12] = "COURSEBR";
static const char k_gtmenu_cmd_coursear[12] = "COURSEAR";
static const char k_gtmenu_cmd_course9r[12] = "COURSE9R";
static const char k_gtmenu_cmd_course7r[12] = "COURSE7R";
static const char k_gtmenu_cmd_course6r[12] = "COURSE6R";
static const char k_gtmenu_cmd_course5r[12] = "COURSE5R";
static const char k_gtmenu_cmd_course4r[12] = "COURSE4R";
static const char k_gtmenu_cmd_course3r[12] = "COURSE3R";
static const char k_gtmenu_cmd_course2r[12] = "COURSE2R";
static const char k_gtmenu_cmd_course1r[12] = "COURSE1R";
static const char k_gtmenu_cmd_courseb[8] = "COURSEB";
static const char k_gtmenu_cmd_coursea[8] = "COURSEA";
static const char k_gtmenu_cmd_course9[8] = "COURSE9";
static const char k_gtmenu_cmd_course7[8] = "COURSE7";
static const char k_gtmenu_cmd_course6[8] = "COURSE6";
static const char k_gtmenu_cmd_course5[8] = "COURSE5";
static const char k_gtmenu_cmd_course4[8] = "COURSE4";
static const char k_gtmenu_cmd_course3[8] = "COURSE3";
static const char k_gtmenu_cmd_course2[8] = "COURSE2";
static const char k_gtmenu_cmd_course1[8] = "COURSE1";
static const char k_gtmenu_cmd_license_b8[12] = "LICENSE_B8";
static const char k_gtmenu_cmd_license_b7[12] = "LICENSE_B7";
static const char k_gtmenu_cmd_license_b6[12] = "LICENSE_B6";
static const char k_gtmenu_cmd_license_b5[12] = "LICENSE_B5";
static const char k_gtmenu_cmd_license_b4[12] = "LICENSE_B4";
static const char k_gtmenu_cmd_license_b3[12] = "LICENSE_B3";
static const char k_gtmenu_cmd_license_b2[12] = "LICENSE_B2";
static const char k_gtmenu_cmd_license_b1[12] = "LICENSE_B1";
static const char k_gtmenu_cmd_license_a8[12] = "LICENSE_A8";
static const char k_gtmenu_cmd_license_a7[12] = "LICENSE_A7";
static const char k_gtmenu_cmd_license_a6[12] = "LICENSE_A6";
static const char k_gtmenu_cmd_license_a5[12] = "LICENSE_A5";
static const char k_gtmenu_cmd_license_a4[12] = "LICENSE_A4";
static const char k_gtmenu_cmd_license_a3[12] = "LICENSE_A3";
static const char k_gtmenu_cmd_license_a2[12] = "LICENSE_A2";
static const char k_gtmenu_cmd_license_a1[12] = "LICENSE_A1";
static const char k_gtmenu_cmd_license_ia8[12] = "LICENSE_IA8";
static const char k_gtmenu_cmd_license_ia7[12] = "LICENSE_IA7";
static const char k_gtmenu_cmd_license_ia6[12] = "LICENSE_IA6";
static const char k_gtmenu_cmd_license_ia5[12] = "LICENSE_IA5";
static const char k_gtmenu_cmd_license_ia4[12] = "LICENSE_IA4";
static const char k_gtmenu_cmd_license_ia3[12] = "LICENSE_IA3";
static const char k_gtmenu_cmd_license_ia2[12] = "LICENSE_IA2";
static const char k_gtmenu_cmd_license_ia1[12] = "LICENSE_IA1";
static const char k_gtmenu_cmd_champ_cw[12] = "CHAMP_CW";
static const char k_gtmenu_cmd_champ_cg[12] = "CHAMP_CG";
static const char k_gtmenu_cmd_champ_cc[12] = "CHAMP_CC";
static const char k_gtmenu_cmd_champ_cs[12] = "CHAMP_CS";
const char k_gtmenu_cmd_champ_s4[12] = "CHAMP_S4";
const char k_gtmenu_cmd_champ_sfr[12] = "CHAMP_SFR";
const char k_gtmenu_cmd_champ_sff[12] = "CHAMP_SFF";
const char k_gtmenu_cmd_champ_sl[12] = "CHAMP_SL";
const char k_gtmenu_cmd_champ_st[12] = "CHAMP_ST";
const char k_gtmenu_cmd_champ_sn[12] = "CHAMP_SN";
const char k_gtmenu_cmd_special_ds[12] = "SPECIAL_DS";
const char k_gtmenu_cmd_special_hifi[16] = "SPECIAL_HIFI";
const char k_gtmenu_cmd_special_112[12] = "SPECIAL_112";
const char k_gtmenu_cmd_special_11[12] = "SPECIAL_11";
const char k_gtmenu_cmd_special_300k[16] = "SPECIAL_300K";
const char k_gtmenu_cmd_special_ba[12] = "SPECIAL_BA";
const char k_gtmenu_cmd_special_jb[12] = "SPECIAL_JB";
const char k_gtmenu_cmd_special_ja[12] = "SPECIAL_JA";
const char k_gtmenu_cmd_special_mega[16] = "SPECIAL_MEGA";
const char k_gtmenu_cmd_special_max[12] = "SPECIAL_MAX";
const char k_gtmenu_cmd_special_1000m[16] = "SPECIAL_1000";
const char k_gtmenu_cmd_special_400[12] = "SPECIAL_400";
static const char k_gtmenu_cmd_spot_deep[12] = "SPOT_DEEP";
static const char k_gtmenu_cmd_spot_trial[12] = "SPOT_TRIAL";
static const char k_gtmenu_cmd_spot_autum[12] = "SPOT_AUTUM";
static const char k_gtmenu_cmd_spot_grand[12] = "SPOT_GRAND";
static const char k_gtmenu_cmd_spot_high[12] = "SPOT_HIGH";
static const char k_gtmenu_cmd_courseh3[12] = "COURSEH3";
static const char k_gtmenu_cmd_courseh2[12] = "COURSEH2";
static const char k_gtmenu_cmd_courseh1[12] = "COURSEH1";
static const char g_spec_car_5[8] = "mgtlr";
static const char g_spec_htm_5[24] = "MITSUBISHI-SPECIAL.HTM";
static const char g_spec_car_4[8] = "afn7r";
static const char g_spec_htm_4[20] = "MAZDA-SPECIAL.HTM";
static const char g_spec_car_3[8] = "sipxr";
static const char g_spec_htm_3[20] = "SUBARU-SPECIAL.HTM";
static const char g_spec_car_2[8] = "hnslr";
static const char g_spec_htm_2[20] = "HONDA-SPECIAL.HTM";
static const char g_spec_car_1[8] = "nl33r";
static const char g_spec_htm_1[20] = "NISSAN-SPECIAL.HTM";
static const char g_spec_car_0[8] = "tsplr";
static const char g_spec_htm_0[20] = "TOYOTA-SPECIAL.HTM";


enum {
    SPECIAL_EVT_NORMAL_CAR = 0,
    SPECIAL_EVT_TUNED_CAR = 1,
    SPECIAL_EVT_LIGHTWEIGHT = 2,
    SPECIAL_EVT_FF_CHALLENGE = 3,
    SPECIAL_EVT_FR_CHALLENGE = 4,
    SPECIAL_EVT_4WD_CHALLENGE = 5
};

enum {
    SPECIAL_LIC_B = 1,
    SPECIAL_LIC_A = 2,
    SPECIAL_LIC_IA = 3
};

enum {
    SPECIAL_FILTER_DRIVETRAIN = 1,
    SPECIAL_FILTER_RACING_CAR = 2,
    SPECIAL_FILTER_LIGHTWEIGHT = 3,
    SPECIAL_FILTER_RACING_MOD = 4
};

int check_special_event_entry(int event_id)
{
    int ok = 0;
    int car;

    if (garage_get_current_car() < 0) {
        return 0;
    }
    car = garage_get_car(garage_get_current_car());
    switch (event_id) {
    case SPECIAL_EVT_NORMAL_CAR:
        ok = license_get_award(SPECIAL_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && !car_has_fitted_parts(car);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(20, 0, g_gtmenu_cur_page_id, 2);
            } else {
                ok = ok && !car_matches_race_filter(car, SPECIAL_FILTER_RACING_CAR, 0);
                if (!ok) {
                    menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                    confirm_open(20, 0, g_gtmenu_cur_page_id, 2);
                }
            }
        }
        break;
    case SPECIAL_EVT_TUNED_CAR:
        ok = license_get_award(SPECIAL_LIC_IA) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && !car_matches_race_filter(car, SPECIAL_FILTER_RACING_CAR, 0) && !car_matches_race_filter(car, SPECIAL_FILTER_RACING_MOD, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(25, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case SPECIAL_EVT_LIGHTWEIGHT:
#if GT_LOCALE_JP
        printf("lightweight\n");
#endif
        ok = license_get_award(SPECIAL_LIC_B) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && car_matches_race_filter(car, SPECIAL_FILTER_LIGHTWEIGHT, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(24, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case SPECIAL_EVT_FF_CHALLENGE:
        ok = license_get_award(SPECIAL_LIC_B) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && car_matches_race_filter(car, SPECIAL_FILTER_DRIVETRAIN, 1);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(21, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case SPECIAL_EVT_FR_CHALLENGE:
        ok = license_get_award(SPECIAL_LIC_B) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && car_matches_race_filter(car, SPECIAL_FILTER_DRIVETRAIN, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(22, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case SPECIAL_EVT_4WD_CHALLENGE:
        ok = license_get_award(SPECIAL_LIC_B);
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(5, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && car_matches_race_filter(car, SPECIAL_FILTER_DRIVETRAIN, 2);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(23, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    }
    return ok;
}

void open_machine_test_notice(void)
{
    menu_play_sfx_gtmenu(MENU_SFX_ERROR);
    confirm_open(4, 0, *(unsigned short *)&g_gtmenu_cur_page_id, 2);
}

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
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case NAT_EVT_US_VS_JP:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 0) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 1));
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(17, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_UK_VS_JP:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 0) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(18, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_UK_VS_US:
        ok = license_get_award(NAT_LIC_A) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(6, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && (car_matches_race_filter(car, NAT_FILTER_COUNTRY, 1) || car_matches_race_filter(car, NAT_FILTER_COUNTRY, 2));
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(19, 0, g_gtmenu_cur_page_id, 2);
            }
        }
        break;
    case NAT_EVT_GV300_ENDURO:
    case NAT_EVT_SSR11_ENDURO_1:
        ok = license_get_award(NAT_LIC_IA) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        }
        break;
    case NAT_EVT_SSR11_ENDURO_2:
        ok = license_get_award(NAT_LIC_IA) != 0;
        if (!ok) {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            confirm_open(7, 0, g_gtmenu_cur_page_id, 2);
        } else {
            ok = ok && !car_matches_race_filter(car, NAT_FILTER_RACING_CAR, 0) && !car_matches_race_filter(car, NAT_FILTER_RACING_MOD, 0);
            if (!ok) {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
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

#define LICENSE_TEST_COUNT      8
#define LICENSE_FINAL_TEST_IDX  7
#define LICENSE_CLASS_B         0
#define LICENSE_CLASS_A         1
#define LICENSE_CLASS_IA        2
#define RETURN_MODE_LICENSE_B   8
#define RETURN_MODE_LICENSE_A   9
#define RETURN_MODE_LICENSE_IA  10

static char *g_gtmenu_course_cmd_table[21] = {
    (void *)&k_gtmenu_cmd_course1, (void *)&k_gtmenu_cmd_course2, (void *)&k_gtmenu_cmd_course3, (void *)&k_gtmenu_cmd_course4,
    (void *)&k_gtmenu_cmd_course5, (void *)&k_gtmenu_cmd_course6, (void *)&k_gtmenu_cmd_course7, (void *)&k_gtmenu_cmd_course9,
    (void *)&k_gtmenu_cmd_coursea, (void *)&k_gtmenu_cmd_courseb, (void *)&k_gtmenu_cmd_course1r, (void *)&k_gtmenu_cmd_course2r,
    (void *)&k_gtmenu_cmd_course3r, (void *)&k_gtmenu_cmd_course4r, (void *)&k_gtmenu_cmd_course5r, (void *)&k_gtmenu_cmd_course6r,
    (void *)&k_gtmenu_cmd_course7r, (void *)&k_gtmenu_cmd_course9r, (void *)&k_gtmenu_cmd_coursear, (void *)&k_gtmenu_cmd_coursebr,
    (void *)&k_gtmenu_cmd_course8,
};

static char *g_gtmenu_license_b_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_b1, (void *)&k_gtmenu_cmd_license_b2, (void *)&k_gtmenu_cmd_license_b3, (void *)&k_gtmenu_cmd_license_b4,
    (void *)&k_gtmenu_cmd_license_b5, (void *)&k_gtmenu_cmd_license_b6, (void *)&k_gtmenu_cmd_license_b7, (void *)&k_gtmenu_cmd_license_b8,
};

static char *g_gtmenu_license_a_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_a1, (void *)&k_gtmenu_cmd_license_a2, (void *)&k_gtmenu_cmd_license_a3, (void *)&k_gtmenu_cmd_license_a4,
    (void *)&k_gtmenu_cmd_license_a5, (void *)&k_gtmenu_cmd_license_a6, (void *)&k_gtmenu_cmd_license_a7, (void *)&k_gtmenu_cmd_license_a8,
};

static char *g_gtmenu_license_ia_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_ia1, (void *)&k_gtmenu_cmd_license_ia2, (void *)&k_gtmenu_cmd_license_ia3, (void *)&k_gtmenu_cmd_license_ia4,
    (void *)&k_gtmenu_cmd_license_ia5, (void *)&k_gtmenu_cmd_license_ia6, (void *)&k_gtmenu_cmd_license_ia7, (void *)&k_gtmenu_cmd_license_ia8,
};

static char *g_gtmenu_us_eu_exit_flags[4] = {
    (void *)&k_gtmenu_cmd_champ_cs, (void *)&k_gtmenu_cmd_champ_cc, (void *)&k_gtmenu_cmd_champ_cg, (void *)&k_gtmenu_cmd_champ_cw,
};
#if GT_LOCALE_WEST
typedef struct {
    char *name;
    int id;
} EventEntry;
EventEntry g_gtmenu_special_champ_cmd_table[6] = {
    { (char *)k_gtmenu_cmd_champ_sn, 1 },
    { (char *)k_gtmenu_cmd_champ_st, 1 },
    { (char *)k_gtmenu_cmd_champ_sl, 0 },
    { (char *)k_gtmenu_cmd_champ_sff, 0 },
    { (char *)k_gtmenu_cmd_champ_sfr, 0 },
    { (char *)k_gtmenu_cmd_champ_s4, 0 },
};
EventEntry g_gtmenu_special_event_cmd_table[12] = {
    { (char *)k_gtmenu_cmd_special_400, 3 },
    { (char *)k_gtmenu_cmd_special_1000m, 3 },
    { (char *)k_gtmenu_cmd_special_max, 3 },
    { (char *)k_gtmenu_cmd_special_mega, 1 },
    { (char *)k_gtmenu_cmd_special_ja, 0 },
    { (char *)k_gtmenu_cmd_special_jb, 0 },
    { (char *)k_gtmenu_cmd_special_ba, 0 },
    { (char *)k_gtmenu_cmd_special_300k, 1 },
    { (char *)k_gtmenu_cmd_special_11, 1 },
    { (char *)k_gtmenu_cmd_special_112, 1 },
    { (char *)k_gtmenu_cmd_special_hifi, 2 },
    { (char *)k_gtmenu_cmd_special_ds, -1 },
};
#else
char *g_gtmenu_special_champ_cmd_table[6] = {
    (void *)&k_gtmenu_cmd_champ_sn, (void *)&k_gtmenu_cmd_champ_st, (void *)&k_gtmenu_cmd_champ_sl, (void *)&k_gtmenu_cmd_champ_sff,
    (void *)&k_gtmenu_cmd_champ_sfr, (void *)&k_gtmenu_cmd_champ_s4,
};

char *g_gtmenu_special_event_cmd_table[12] = {
    (void *)&k_gtmenu_cmd_special_400, (void *)&k_gtmenu_cmd_special_1000m, (void *)&k_gtmenu_cmd_special_max, (void *)&k_gtmenu_cmd_special_mega,
    (void *)&k_gtmenu_cmd_special_ja, (void *)&k_gtmenu_cmd_special_jb, (void *)&k_gtmenu_cmd_special_ba, (void *)&k_gtmenu_cmd_special_300k,
    (void *)&k_gtmenu_cmd_special_11, (void *)&k_gtmenu_cmd_special_112, (void *)&k_gtmenu_cmd_special_hifi, (void *)&k_gtmenu_cmd_special_ds,
};
#endif

static char *g_gtmenu_spot_event_cmd_table[5] = {
    (void *)&k_gtmenu_cmd_spot_high, (void *)&k_gtmenu_cmd_spot_grand, (void *)&k_gtmenu_cmd_spot_autum, (void *)&k_gtmenu_cmd_spot_trial,
    (void *)&k_gtmenu_cmd_spot_deep,
};

static char *g_gtmenu_hifi_course_cmd_table[3] = { (void *)&k_gtmenu_cmd_courseh1, (void *)&k_gtmenu_cmd_courseh2, (void *)&k_gtmenu_cmd_courseh3 };

SpecialCarLink g_gtmenu_special_car_link_table[7] = {
    { (char *)g_spec_htm_0, (char *)g_spec_car_0 },
    { (char *)g_spec_htm_1, (char *)g_spec_car_1 },
    { (char *)g_spec_htm_2, (char *)g_spec_car_2 },
    { (char *)g_spec_htm_3, (char *)g_spec_car_3 },
    { (char *)g_spec_htm_4, (char *)g_spec_car_4 },
    { (char *)g_spec_htm_5, (char *)g_spec_car_5 },
    { 0, 0 },
};
asm("\t.globl\tg_gtmenu_event_badge_blink_timer\ng_gtmenu_event_badge_blink_timer = g_gtmenu_special_car_link_table + 0x30\n"
    "\t.globl\tg_gtmenu_cursor_history_idx\ng_gtmenu_cursor_history_idx = g_gtmenu_special_car_link_table + 0x34\n");

enum {
    DISPATCH_LIC_B = 1,
    DISPATCH_LIC_A = 2,
    DISPATCH_LIC_IA = 3
};

enum {
    DISPATCH_RET_SPECIAL2 = 1,
    DISPATCH_RET_HIFI = 2,
    DISPATCH_RET_MACHINE_TEST = 3
};

/* Validates license tiers, car eligibility, and entry rules for menu race commands before setting GameState mode and return page. */
int dispatch_race_command(char *cmd)
{
    int i;
    int dispatch_result;
    int car_ok;
    int force;

    get_pad_state(0);
    force = 0;
    car_ok = garage_get_current_car();
    dispatch_result = 0;

    for (i = 0; dispatch_result == 0 && i < LICENSE_TEST_COUNT; i++) {
        if (strcmp(cmd, g_gtmenu_license_b_cmd_table[i]) == 0) {
            int err = 0;
            if (i == LICENSE_FINAL_TEST_IDX) {
                err = license_all_tests_passed(DISPATCH_LIC_B) == 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_LICENSE, LICENSE_CLASS_B, 0, 0, i);
                gtmenu_set_return_mode(RETURN_MODE_LICENSE_B);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                confirm_open(8, 0, 9, 2);
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < LICENSE_TEST_COUNT; i++) {
        if (strcmp(cmd, g_gtmenu_license_a_cmd_table[i]) == 0) {
            int err;
            if (i == LICENSE_FINAL_TEST_IDX) {
                err = (license_all_tests_passed(DISPATCH_LIC_A) == 0) ? 2 : 0;
            } else {
                err = (license_has_tier(DISPATCH_LIC_A) == 0) ? 1 : 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_LICENSE, LICENSE_CLASS_A, 0, 0, i);
                gtmenu_set_return_mode(RETURN_MODE_LICENSE_A);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                {
                    int c = 5;
                    if (err == 2) {
                        c = 8;
                    }
                    confirm_open(c, 0, 10, 2);
                }
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < LICENSE_TEST_COUNT; i++) {
        if (strcmp(cmd, g_gtmenu_license_ia_cmd_table[i]) == 0) {
            int err;
            if (i == LICENSE_FINAL_TEST_IDX) {
                err = (license_all_tests_passed(DISPATCH_LIC_IA) == 0) ? 2 : 0;
            } else {
                err = (license_has_tier(DISPATCH_LIC_IA) == 0) ? 1 : 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_LICENSE, LICENSE_CLASS_IA, 0, 0, i);
                gtmenu_set_return_mode(RETURN_MODE_LICENSE_IA);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                {
                    int c = 6;
                    if (err == 2) {
                        c = 8;
                    }
                    confirm_open(c, 0, 11, 2);
                }
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < 4; i++) {
        if (strcmp(cmd, g_gtmenu_us_eu_exit_flags[i]) == 0) {
            if (car_ok >= 0) {
                if (check_league_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                    set_game_mode(GAME_MODE_CHAMPIONSHIP, i, 0, 0, i);
                    gtmenu_set_return_mode(7);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    dispatch_result = 1;
                } else {
                    dispatch_result = -1;
                }
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
    }

#if GT_LOCALE_WEST
#define SPECIAL_CHAMP_CMD_NAME(idx) g_gtmenu_special_champ_cmd_table[idx].name
#else
#define SPECIAL_CHAMP_CMD_NAME(idx) g_gtmenu_special_champ_cmd_table[idx]
#endif
    for (i = 0; dispatch_result == 0 && i < 6; i++) {
        if (strcmp(cmd, SPECIAL_CHAMP_CMD_NAME(i)) == 0) {
            if (car_ok >= 0) {
                if (check_special_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                    set_game_mode(GAME_MODE_CHAMPIONSHIP, i + 4, 0, 0, i);
                    gtmenu_set_return_mode(13);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    dispatch_result = 1;
                } else {
                    dispatch_result = -1;
                }
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < 12; i++) {
#if GT_LOCALE_WEST
        if (strcmp(cmd, g_gtmenu_special_event_cmd_table[i].name) == 0) {
            if (car_ok >= 0) {
                if (check_nationality_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                    set_game_mode(GAME_MODE_SPECIAL_EVENT, 0, 0, 0, i);
                    switch (g_gtmenu_special_event_cmd_table[i].id) {
                    case DISPATCH_RET_MACHINE_TEST:
                        gtmenu_set_return_mode(16);
                        break;
                    case DISPATCH_RET_SPECIAL2:
                        gtmenu_set_return_mode(17);
                        break;
                    case DISPATCH_RET_HIFI:
                        gtmenu_set_return_mode(18);
                        break;
                    default:
                        gtmenu_set_return_mode(13);
                        break;
                    }
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    dispatch_result = 1;
                } else {
                    dispatch_result = -1;
                }
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
#else
        if (strcmp(cmd, g_gtmenu_special_event_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                if (check_nationality_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                    set_game_mode(GAME_MODE_SPECIAL_EVENT, 0, 0, 0, i);
                    gtmenu_set_return_mode((i < 3) ? 16 : 13);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    dispatch_result = 1;
                } else {
                    dispatch_result = -1;
                }
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
#endif
    }

    for (i = 0; dispatch_result == 0 && i < 21; i++) {
        if (strcmp(cmd, g_gtmenu_course_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_TIME_TRIAL, 0, 0, 0, i);
                gtmenu_set_return_mode(12);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < 5; i++) {
        if (strcmp(cmd, g_gtmenu_spot_event_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_CHAMPIONSHIP, i + 10, 0, 0, 0);
                gtmenu_set_return_mode(14);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
    }

    for (i = 0; dispatch_result == 0 && i < 3; i++) {
        if (gtmenu_strcasecmp(cmd, g_gtmenu_hifi_course_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
                set_game_mode(GAME_MODE_HIFI, 0, 0, 0, i);
                gtmenu_set_return_mode(13);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                dispatch_result = 1;
            } else {
                open_machine_test_notice();
                dispatch_result = -1;
            }
        }
    }

    return dispatch_result;
}
#undef LICENSE_TEST_COUNT
#undef LICENSE_FINAL_TEST_IDX
#undef LICENSE_CLASS_B
#undef LICENSE_CLASS_A
#undef LICENSE_CLASS_IA
#undef RETURN_MODE_LICENSE_B
#undef RETURN_MODE_LICENSE_A
#undef RETURN_MODE_LICENSE_IA

#if GT_LOCALE_WEST
#define MENU_BGM_SWITCH bgm_change_west
#define MENU_SETUP_RACING_MOD_PREVIEW setup_racing_mod_preview_west
#if GT_LOCALE_EU
#define MENU_ENTER_CUR_PAGE_ID g_gtmenu_eu_cur_page_id
#else
#define MENU_ENTER_CUR_PAGE_ID g_gtmenu_eu_active_event_handler
#endif
#else
#define MENU_BGM_SWITCH bgm_switch
#define MENU_SETUP_RACING_MOD_PREVIEW setup_racing_mod_preview
#define MENU_ENTER_CUR_PAGE_ID g_gtmenu_cur_page_id
#endif

void MENU_BGM_SWITCH(int idx);
void MENU_SETUP_RACING_MOD_PREVIEW(short page_id);

enum {
    ENTER_PAGE_MAP = 1,
    ENTER_PAGE_HOME = 2,
    ENTER_PAGE_LOADSAVE = 3,
    ENTER_PAGE_LICENSE = 8,
    ENTER_PAGE_GTF = 12,
    ENTER_PAGE_GTF_SPECIAL2 = 19,
    ENTER_PAGE_TEST = 40,
    ENTER_PAGE_WASH = 49,
    ENTER_PAGE_TOYOTA = 50,
    ENTER_PAGE_NISSAN = 54,
    ENTER_PAGE_HONDA = 58,
    ENTER_PAGE_SUBARU = 62,
    ENTER_PAGE_MAZDA = 66,
    ENTER_PAGE_MITSUBISHI = 70,
    ENTER_PAGE_ASTON = 74,
    ENTER_PAGE_TVR = 78,
    ENTER_PAGE_CHRYSLER = 82,
    ENTER_PAGE_CHEVROLET = 86,
    ENTER_PAGE_USED_SELL_FIRST = 100,
    ENTER_PAGE_USED_SELL_LAST = 109,
    ENTER_PAGE_BGM_STOP = 656
};

int on_menu_page_enter(char *name)
{
    int id = page_resolve_name(name);

    page_set_hifi_locked(1);
    if (id >= 165 && id <= 654) {
        prepare_shop_part_preview(id);
        MENU_SETUP_RACING_MOD_PREVIEW((short)id);
        return id;
    }

    switch (id) {
    case ENTER_PAGE_BGM_STOP:
        bgm_stop();
        break;
    case ENTER_PAGE_MAP:
        MENU_BGM_SWITCH(1);
        break;
    case ENTER_PAGE_HOME ... ENTER_PAGE_LOADSAVE:
        MENU_BGM_SWITCH(0);
        break;
    case ENTER_PAGE_LICENSE:
    case ENTER_PAGE_GTF:
    case ENTER_PAGE_TEST:
        MENU_BGM_SWITCH(MENU_TEST_PAGE_BGM);
        break;
    case ENTER_PAGE_GTF_SPECIAL2:
#if GT_LOCALE_WEST
        printf("CHECK result GT_I_CUP = %d\n", get_race_trophy(3));
#endif
        if (get_race_trophy(3) == 1) {
            page_set_hifi_locked(0);
        }
        break;
    case ENTER_PAGE_ASTON:
        MENU_BGM_SWITCH(4);
        break;
    case ENTER_PAGE_CHRYSLER:
        MENU_BGM_SWITCH(5);
        break;
    case ENTER_PAGE_TVR:
        MENU_BGM_SWITCH(7);
        break;
    case ENTER_PAGE_CHEVROLET:
        MENU_BGM_SWITCH(12);
        break;
    case ENTER_PAGE_TOYOTA:
        MENU_BGM_SWITCH(11);
        break;
    case ENTER_PAGE_NISSAN:
        MENU_BGM_SWITCH(13);
        break;
    case ENTER_PAGE_SUBARU:
        MENU_BGM_SWITCH(8);
        break;
    case ENTER_PAGE_HONDA:
        MENU_BGM_SWITCH(9);
        break;
    case ENTER_PAGE_MITSUBISHI:
        MENU_BGM_SWITCH(6);
        break;
    case ENTER_PAGE_MAZDA:
        MENU_BGM_SWITCH(10);
        break;
    case ENTER_PAGE_USED_SELL_FIRST ... ENTER_PAGE_USED_SELL_LAST:
        used_sell_open(MENU_ENTER_CUR_PAGE_ID);
        break;
    case ENTER_PAGE_WASH:
        MENU_BGM_SWITCH(MENU_WASH_PAGE_BGM);
        carwash_open();
        break;
    }
    return id;
}

#if GT_LOCALE_WEST
#include <sys/types.h>
#include <stdio.h>
#endif

int dispatch_menu_command(void)
{
    int cmd;
    unsigned int sub_id;
    int race_res;

    cmd = g_gtmenu_hovered_link_cmd;
    sub_id = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    if (cmd == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_ERROR);
        return 0;
    }
    race_res = dispatch_race_command(cmd);
    if (race_res != 0) {
        return (unsigned int)~race_res >> 0x1f;
    }
    if (strcmp(cmd, (int)"LIST_MODE1") == 0) {
        if (scroll_list_has_items_gtmenu(0) != 0) {
            menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
            scroll_list_activate_gtmenu(2);
        } else {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
        }
        return 0;
    }
    if (strcmp(cmd, (int)"LIST_MODE2") == 0) {
        if (garage_car_count() != 0) {
            menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
            scroll_list_activate_gtmenu(2);
        } else {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
        }
        return 0;
    }
    if (car_code_command(cmd) != 0 || special_car_command(cmd) != 0) {
        return 0;
    }
    if (strcmp(cmd, (int)"BUY") == 0) {
        open_buy_part_confirm();
        return 0;
    }
    if (strcmp(cmd, (int)"CARINFO_COLOR_NEXT") == 0 && sub_id == 0x19) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        toggle_racing_mod_color();
        return 0;
    }
    if (strcmp(cmd, (int)"VS") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        vs_screen_enter();
        return 0;
    }
    if (strcmp(cmd, (int)"LOAD") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        save_load_enter(0);
        return 0;
    }
    if (strcmp(cmd, (int)"SAVE") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        save_load_enter(1);
        return 0;
    }
    if (strcmp(cmd, (int)"TRADE.HTM") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        trade_enter();
        return 0;
    }
    if (strcmp(cmd, (int)"RACE_INFO") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        race_info_open(*(unsigned short *)&MENU_ENTER_CUR_PAGE_ID);
        return 0;
    }
    if (gtmenu_strcasecmp(cmd, (int)"title.htm") == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        gtmenu_set_return_mode(4);
        bgm_stop();
        g_gtmenu_exit_flags |= 0x80000001;
    } else {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        on_menu_page_enter(cmd);
        load_menu_page(cmd);
    }
#if GT_LOCALE_WEST
    printf("done    ");
#endif
    return 1;
}
