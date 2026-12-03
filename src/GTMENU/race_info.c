#include "gt_crt.h"
#include "menu_event.h"
#include "page_draw.h"
#include "gtmenu_internal.h"

int g_gtmenu_race_info_page_id = 0;
char *page_id_to_name(int id);
void load_menu_page(char *page_name);

void race_info_close(void)
{
    unsigned short return_page;
    unsigned short v2;
    int v3;
    char *v4;

    return_page = *(unsigned short *)&g_gtmenu_race_info_page_id;
    v2 = *(unsigned short *)&g_gtmenu_cur_page_id;
    v3 = g_gtmenu_race_info_prev_handler;
    *(short *)&g_gtmenu_prev_page_id = v2;
    *(short *)&g_gtmenu_cur_page_id = return_page;
    g_gtmenu_active_event_handler = v3;
    v4 = page_id_to_name(return_page << 0x10 >> 0x10);
    load_menu_page(v4);
}

void race_info_restore_handler(void)
{
    g_gtmenu_active_event_handler = g_gtmenu_race_info_prev_handler;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char k_gtmenu_race_info_rank_6th[8] = "6th.";
const char k_gtmenu_race_info_rank_5th[8] = "5th.";
const char k_gtmenu_race_info_rank_4th[8] = "4th.";
const char k_gtmenu_race_info_rank_3rd[8] = "3rd.";
const char k_gtmenu_race_info_rank_2nd[8] = "2nd.";
const char k_gtmenu_race_info_rank_1st[8] = "1st.";
const char k_gtmenu_race_info_rank_pole[8] = "P.P.";
#endif

void menu_play_sfx_gtmenu(int id);
int dispatch_menu_command(void);

int race_info_command(void)
{
    int cmd;
    int v2;

    cmd = g_gtmenu_hovered_link_cmd;
    v2 = 0;
    if (strcmp(cmd, (int)"CARSPEC_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        v2 = 1;
        race_info_close();
    } else if (dispatch_menu_command() != 0) {
        v2 = 1;
        race_info_restore_handler();
    } else {
        menu_play_sfx_gtmenu(6);
    }
    return v2;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_str_buf[];
char *k_gtmenu_prize_rank_labels[7] = {
    g_gtmenu_us_loc_str_buf + 0x9b, g_gtmenu_us_loc_str_buf + 0xa0, g_gtmenu_us_loc_str_buf + 0xa5, g_gtmenu_us_loc_str_buf + 0xaa,
    g_gtmenu_us_loc_str_buf + 0xaf, g_gtmenu_us_loc_str_buf + 0xb4, g_gtmenu_us_loc_str_buf + 0xb9,
};
#else
extern const char k_gtmenu_race_info_rank_6th[];
extern const char k_gtmenu_race_info_rank_5th[];
extern const char k_gtmenu_race_info_rank_4th[];
extern const char k_gtmenu_race_info_rank_3rd[];
extern const char k_gtmenu_race_info_rank_2nd[];
extern const char k_gtmenu_race_info_rank_1st[];
extern const char k_gtmenu_race_info_rank_pole[];
char *k_gtmenu_prize_rank_labels[7] = {
    (char *)k_gtmenu_race_info_rank_pole, (char *)k_gtmenu_race_info_rank_1st, (char *)k_gtmenu_race_info_rank_2nd, (char *)k_gtmenu_race_info_rank_3rd,
    (char *)k_gtmenu_race_info_rank_4th, (char *)k_gtmenu_race_info_rank_5th, (char *)k_gtmenu_race_info_rank_6th,
};
#endif
static int k_gtmenu_prize_sunday_cup[8] = { 150000, 300000, 100000, 50000, 40000, 30000, 20000, 1500000 };
static int k_gtmenu_prize_clubman_cup[8] = { 250000, 700000, 500000, 200000, 100000, 70000, 50000, 2000000 };
static int k_gtmenu_prize_gt_cup[8] = { 500000, 1000000, 700000, 300000, 200000, 100000, 50000, 2500000 };
static int k_gtmenu_prize_gt_world_cup[8] = { 1000000, 2000000, 1000000, 500000, 300000, 200000, 100000, 5000000 };
static int k_gtmenu_prize_ff_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_fr_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_4wd_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_tuned_speed[8] = { 1000000, 5000000, 3000000, 2000000, 1000000, 500000, 100000, 10000000 };
static int k_gtmenu_prize_normal_speed[8] = { 1000000, 5000000, 1000000, 500000, 400000, 200000, 50000, 10000000 };
static int k_gtmenu_prize_lightweight_cup[8] = { 200000, 500000, 300000, 250000, 200000, 100000, 50000, 1000000 };
static int k_gtmenu_prize_regional_cups[8] = { 300000, 1000000, 700000, 500000, 200000, 100000, 50000, 2000000 };
static int k_gtmenu_prize_megaspeed_cup[8] = { 500000, 1500000, 1000000, 500000, 200000, 100000, 50000, 3000000 };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_loc_champ_info_heading[];
#endif

void menu_font_select(int id);
void menu_font_set_color(int color);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
void font_print_amount(void *ot, int x, int y, int align, long long amount);

#ifdef VERSION_EU
#define Y_BASE 16
#else
#define Y_BASE 0
#endif

enum {
    RACE_INFO_SUNDAY_CUP = 0,
    RACE_INFO_CLUBMAN_CUP = 1,
    RACE_INFO_GT_CUP = 2,
    RACE_INFO_GT_WORLD_CUP = 3,
    RACE_INFO_NORMAL_SPEED = 6,
    RACE_INFO_TUNED_SPEED = 7,
    RACE_INFO_LIGHTWEIGHT_CUP = 8,
    RACE_INFO_FF_CHALLENGE = 9,
    RACE_INFO_FR_CHALLENGE = 10,
    RACE_INFO_4WD_CHALLENGE = 11,
    RACE_INFO_MEGASPEED_CUP = 12,
    RACE_INFO_US_VS_JP = 13,
    RACE_INFO_UK_VS_JP = 14,
    RACE_INFO_UK_VS_US = 15
};

enum {
    RACE_INFO_FONT_BODY = 0,
    RACE_INFO_FONT_HEADING = 1
};

void race_info_draw(int ot)
{
    int *prize = 0;
    char *courses = 0;
    char *course_names[22] = {
        "AutumnRing Mini",
        "AutumnRing",
        "Grand Valley East",
        "Grand Valley SpeedWay",
        "Trial Mountain",
        "Deep Forest Racing Way",
        "High Speed Ring",
        "Special Stage Route 5",
        "Special Stage Route 11",
        "Clubman Stage Route 5",
        "Test Course",
        "AutumnRing Mini II",
        "AutumnRing II",
        "Grand Valley East II",
        "Grand Valley SpeedWay II",
        "Trial Mountain II",
        "Deep Forest Racing Way II",
        "High Speed Ring II",
        "Special Stage Route 5 II",
        "Special Stage Route 11 II",
        "Clubman Stage Route 5 II",
        "Test Course II",
    };
    char c0[] = { 0, 6, 2, -1 };
    char c1[] = { 1, 9, 4, -1 };
    char c2[] = { 3, 5, 7, 4, -1 };
    char c3[] = { 6, 4, 3, 7, 5, 8, -1 };
    char c6[] = { 11, 13, 20, 16, 8, -1 };
    char c7[] = { 17, 14, 20, 12, 19, -1 };
    char c8[] = { 11, 9, 16, -1 };
    char c11[] = { 15, 3, 18, -1 };
    char c9[] = { 16, 2, 8, -1 };
    char c10[] = { 13, 5, 14, -1 };
    char c13[] = { 15, 7, 6, 13, 8, -1 };
    char c12[] = { 6, 10, 17, -1 };
    char buf[64];
    char num_buf[8];
    char *title;
    int x;
    int y;
    int dx;
    int i;

    switch ((short)(*(unsigned short *)&g_gtmenu_race_info_page_id - 14)) {
    case RACE_INFO_SUNDAY_CUP:
        prize = k_gtmenu_prize_sunday_cup;
        courses = c0;
        break;
    case RACE_INFO_CLUBMAN_CUP:
        prize = k_gtmenu_prize_clubman_cup;
        courses = c1;
        break;
    case RACE_INFO_GT_CUP:
        prize = k_gtmenu_prize_gt_cup;
        courses = c2;
        break;
    case RACE_INFO_GT_WORLD_CUP:
        prize = k_gtmenu_prize_gt_world_cup;
        courses = c3;
        break;
    case RACE_INFO_NORMAL_SPEED:
        prize = k_gtmenu_prize_normal_speed;
        courses = c6;
        break;
    case RACE_INFO_TUNED_SPEED:
        prize = k_gtmenu_prize_tuned_speed;
        courses = c7;
        break;
    case RACE_INFO_LIGHTWEIGHT_CUP:
        prize = k_gtmenu_prize_lightweight_cup;
        courses = c8;
        break;
    case RACE_INFO_FF_CHALLENGE:
        prize = k_gtmenu_prize_ff_challenge;
        courses = c9;
        break;
    case RACE_INFO_FR_CHALLENGE:
        prize = k_gtmenu_prize_fr_challenge;
        courses = c10;
        break;
    case RACE_INFO_4WD_CHALLENGE:
        prize = k_gtmenu_prize_4wd_challenge;
        courses = c11;
        break;
    case RACE_INFO_MEGASPEED_CUP:
        prize = k_gtmenu_prize_megaspeed_cup;
        courses = c12;
        break;
    case RACE_INFO_US_VS_JP:
    case RACE_INFO_UK_VS_JP:
    case RACE_INFO_UK_VS_US:
        courses = c13;
        prize = k_gtmenu_prize_regional_cups;
        break;
    }

    menu_font_set_color(0x808080);
    menu_font_select(RACE_INFO_FONT_HEADING);
#if defined(VERSION_US) || defined(VERSION_EU)
    title = g_gtmenu_loc_champ_info_heading;
#else
    title = "CHAMPIONSHIP INFORMATION";
#endif
    menu_font_draw_text(ot, (640 - menu_font_measure_text(1, title)) / 2, 86 + Y_BASE, title);

    x = 82;
    menu_font_set_color(0x6580);
    menu_font_select(RACE_INFO_FONT_BODY);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 150 + Y_BASE, g_gtmenu_loc_champ_info_heading + 28);
#else
    menu_font_draw_text(ot, x, 150 + Y_BASE, "- Courses -");
#endif
    y = 170 + Y_BASE;
    menu_font_set_color(0x808080);
    menu_font_select(RACE_INFO_FONT_BODY);
    for (i = 0; courses[i] != -1; i++) {
        crt_sprintf_gtos_alias(num_buf, "%d.", i + 1);
        crt_sprintf_gtos_alias(buf, "%s", course_names[(int)courses[i]]);
        menu_font_draw_text(ot, x, y, num_buf);
        menu_font_draw_text(ot, x + 30, y, buf);
        y += 20;
    }

    dx = 200;
    x = 402;
    menu_font_set_color(0x6580);
    menu_font_select(RACE_INFO_FONT_BODY);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 150 + Y_BASE, g_gtmenu_loc_champ_info_heading + 45);
#else
    menu_font_draw_text(ot, x, 150 + Y_BASE, "- P.P. Bonus -");
#endif
    menu_font_set_color(0x808080);
    menu_font_select(RACE_INFO_FONT_BODY);
    font_print_amount((void *)ot, x + dx, 170 + Y_BASE, 1, (unsigned int)prize[0]);

    menu_font_set_color(0x6580);
    menu_font_select(RACE_INFO_FONT_BODY);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 190 + Y_BASE, g_gtmenu_loc_champ_info_heading + 67);
#else
    menu_font_draw_text(ot, x, 190 + Y_BASE, "- Champion Bonus -");
#endif
    menu_font_set_color(0x808080);
    menu_font_select(RACE_INFO_FONT_BODY);
    font_print_amount((void *)ot, x + dx, 210 + Y_BASE, 1, (unsigned int)prize[7]);

    menu_font_set_color(0x6580);
    menu_font_select(RACE_INFO_FONT_BODY);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 230 + Y_BASE, g_gtmenu_loc_champ_info_heading + 89);
#else
    menu_font_draw_text(ot, x, 230 + Y_BASE, "- Race Bonus -");
#endif
    y = 250 + Y_BASE;
    for (i = 1; i < 7; i++) {
        menu_font_set_color(0x808080);
        menu_font_select(RACE_INFO_FONT_BODY);
        menu_font_draw_text(ot, x, y, k_gtmenu_prize_rank_labels[i]);
        menu_font_set_color(0x808080);
        menu_font_select(RACE_INFO_FONT_BODY);
        font_print_amount((void *)ot, x + dx, y, 1, (unsigned int)prize[i]);
        y += 20;
    }

    menu_font_draw_text(ot, 0, 0, "");
}

/* The race-info screen's event handler: draw, or close on triangle/square and act on circle/cross. */



void race_info_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        race_info_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            race_info_close();
        } else if ((event->buttons & 0x6000) != 0) {
            race_info_command();
        }
        break;
    }
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
static const char s_race_info_htm[16] = "RACE-INFO.HTM";
char k_gtmenu_jp_str_purchase[8] = "\x8dw\x93\xfc";
char k_gtmenu_jp_str_information[20] = "\x83" "C\x83\x93\x83t\x83H\x83\x81\x81[\x83V\x83\x87\x83\x93";
char k_gtmenu_jp_str_drive[8] = "\x82\xcc\x82\xe9";
char k_gtmenu_jp_str_cancel[8] = "\x82\xe2\x82\xdf\x82\xe9";
char k_gtmenu_jp_str_day_suffix[8] = "\x93\xfa\x96\xda";
static const char s_jp_spec_0[12] = "LENGTH=%dmm";
static const char s_jp_spec_1[12] = "WIDTH=%dmm";
static const char s_jp_spec_2[12] = "HEIGHT=%dmm";
static const char s_jp_spec_3[12] = "TRED.F=%dmm";
static const char s_jp_spec_4[12] = "TRED.R=%dmm";
static const char s_jp_spec_5[16] = "WHEELBASE=%dmm";
static const char s_jp_spec_6[12] = "MASS=%dkg";
static const char s_jp_spec_7[20] = "OUTPUT=%dps/%drpm";
static const char s_jp_spec_8[24] = "TORQUE=%3.2tkg-m/%drpm";
static const char s_jp_spec_9[16] = "SUS.STR.F=%s";
static const char s_jp_spec_10[16] = "SUS.STR.R=%s";
static const char s_jp_spec_11[16] = "TIRE.F=%dinch";
static const char s_jp_spec_12[16] = "TIRE.R=%dinch";
static const char s_jp_spec_13[20] = "DISPLACEMENT=%dcc";
static const char s_jp_spec_14[16] = "ENGINETYPE=%s";
static const char s_jp_spec_15[16] = "ASPIRATION=%s";
static const char s_jp_spec_16[16] = "ASPIRATION=NA";
static const char s_jp_spec_17[16] = "*** RESULTS ***";
static const char s_jp_spec_18[16] = "0-400=00:00:00";
static const char s_jp_spec_19[16] = "0-1000=00:00:00";
static const char s_jp_spec_20[20] = "MAX.SPEED=0000km/h";
static const char s_jp_spec_21[24] = "POWERWEIGHT.RATIO=%2.2t";
const char *k_gtmenu_jp_spec_fmt_table[22] = {
    s_jp_spec_0, s_jp_spec_1, s_jp_spec_2, s_jp_spec_3, s_jp_spec_4, s_jp_spec_5,
    s_jp_spec_6, s_jp_spec_7, s_jp_spec_8, s_jp_spec_9, s_jp_spec_10, s_jp_spec_11,
    s_jp_spec_12, s_jp_spec_13, s_jp_spec_14, s_jp_spec_15, s_jp_spec_16, s_jp_spec_17,
    s_jp_spec_18, s_jp_spec_19, s_jp_spec_20, s_jp_spec_21,
};
#endif


void race_info_open(int page_id)
{
    struct CallbackSlot { int callback; } *v1;
    int v2;
    unsigned short v3;

    v1 = (struct CallbackSlot *)&g_gtmenu_active_event_handler;
    v2 = v1->callback;
    *(short *)&g_gtmenu_race_info_page_id = page_id;
    g_gtmenu_race_info_prev_handler = v2;
    page_set_carspec2_hidden(1);
    v3 = *(unsigned short *)&g_gtmenu_cur_page_id;
    v1->callback = (int)race_info_event;
    *(short *)&g_gtmenu_cur_page_id = 0x297;
    *(short *)&g_gtmenu_prev_page_id = v3;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    load_menu_page((char *)s_race_info_htm);
#else
    load_menu_page("RACE-INFO.HTM");
#endif
}
