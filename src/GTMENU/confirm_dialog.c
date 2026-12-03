#include <strings.h>
#include "font_glyph.h"
#include "garage_car.h"
#include "gt_crt.h"
#include "menu_event.h"
#include "menu_overlays.h"
#include "page_draw.h"
#include "gtmenu_internal.h"

/* Confirm dialog: close it, restoring the screen's handler and page ids, and return to its page. */

extern int confirm_active;
extern short confirm_return_page;
extern unsigned short g_gtmenu_confirm_saved_item_id;
extern void (*g_gtmenu_confirm_prev_handler)(MenuEvent *);
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;

void page_open_carinfo(int page_id);

void confirm_close(void)
{
    confirm_active = 0;
    g_gtmenu_active_event_handler = g_gtmenu_confirm_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = confirm_return_page;
    g_gtmenu_cur_page_sub_id = g_gtmenu_confirm_saved_item_id;
    page_open_carinfo(confirm_return_page);
}

enum {
    BUY_RESULT_OK_EQUIP = 0,
    BUY_RESULT_OK = 1,
    BUY_RESULT_NO_CREDITS = 2,
    BUY_RESULT_GARAGE_FULL = 3,
    BUY_RESULT_NEED_STAGE1 = 4,
    BUY_RESULT_NEED_STAGE2 = 5,
    BUY_RESULT_NEED_STAGE3 = 6,
    BUY_RESULT_ALREADY_RACING = 7,
    BUY_RESULT_ALREADY_OWNED = 8
};

const char k_gtmenu_confirm_htm_false_racing[20] = "FALSE-RACING.HTM";
const char k_gtmenu_confirm_htm_need_lightweight[24] = "NEED-LIGHTWEIGHT.HTM";
const char k_gtmenu_confirm_htm_need_4wd[16] = "NEED-4WD.HTM";
const char k_gtmenu_confirm_htm_need_fr[12] = "NEED-FR.HTM";
const char k_gtmenu_confirm_htm_need_ff[12] = "NEED-FF.HTM";
const char k_gtmenu_confirm_htm_need_normal[16] = "NEED-NORMAL.HTM";
const char k_gtmenu_confirm_htm_need_ba[12] = "NEED-BA.HTM";
const char k_gtmenu_confirm_htm_need_jb[12] = "NEED-JB.HTM";
const char k_gtmenu_confirm_htm_need_ja[12] = "NEED-JA.HTM";
const char k_gtmenu_confirm_htm_need_champ[16] = "NEED-CHAMP.HTM";
const char k_gtmenu_confirm_htm_more_money[16] = "MORE-MONEY.HTM";
const char k_gtmenu_confirm_htm_save_complete[20] = "save-complete.htm";
const char k_gtmenu_confirm_htm_empty[4] = "";
const char k_gtmenu_confirm_htm_regulation[16] = "REGURATION.HTM";
const char k_gtmenu_confirm_htm_get_license[16] = "GET-LICENSE.HTM";
const char k_gtmenu_confirm_htm_need_ia[12] = "NEED-IA.HTM";
const char k_gtmenu_confirm_htm_need_a[12] = "NEED-A.HTM";
const char k_gtmenu_confirm_htm_need_b[12] = "NEED-B.HTM";
const char k_gtmenu_confirm_htm_machine[12] = "MACHINE.HTM";
const char k_gtmenu_confirm_htm_change[12] = "CHANGE.HTM";
const char k_gtmenu_confirm_htm_sell_confirm[20] = "SELL-CONFIRM.HTM";
const char k_gtmenu_confirm_htm_buy_parts_conf2[20] = "buy-parts-conf2.htm";
const char k_gtmenu_confirm_htm_buy_confirm[16] = "BUY-CONFIRM.HTM";

int confirm_active = 0;
short confirm_return_page = 0;
unsigned short g_gtmenu_confirm_saved_item_id = 0;
int g_gtmenu_confirm_subject_text = 0;
char g_gtmenu_confirm_subject_kind = 0;
char confirm_kind = 0;
char g_gtmenu_confirm_show_power_diff = 0;
void menu_font_select(int id);
void menu_font_set_color(int color);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int darken_box(int ot, int box, int level);
int get_power_before_part(void);
int get_power_after_part(void);
int get_front_ot(void);
void draw_logo(int ot, int spriteX, int spriteY);
void draw_game_day(int ot);
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_loc_power_unit_label[];
#endif


void confirm_draw(void)
{
    int ot;
    short subject_kind;
    int subject_text;
    int show_power_diff;
    int power_before;
    int power_after;
    int power_text[8];
    union {
        struct {
            short x0;
            short y0;
            short x1;
            short y1;
        } s;
        int w[2];
    } rect, mask_bounds;
    int kind;
#if defined(VERSION_US) || defined(VERSION_EU)
    int y;
    int hp_before;
    int hp_after;
    char *unit;
    int draw_y1;
    int draw_y2;
#endif

    ot = get_front_ot();
    subject_kind = g_gtmenu_confirm_subject_kind;
    subject_text = g_gtmenu_confirm_subject_text;
    if (subject_kind == 0) {
#ifdef VERSION_EU
        draw_logo(ot, 0xc0, 0xb0);
#else
        draw_logo(ot, 0xc0, 0xa0);
#endif
    } else if (g_gtmenu_confirm_subject_kind == 1) {
        menu_font_select(MENU_FONT_16);
        menu_font_set_color(0x808080);
        if (subject_text != 0) {
            int rem = 0x280 - menu_font_measure_text(0, (char *)subject_text);
#ifdef VERSION_EU
            menu_font_draw_text(ot, (short)(rem / 2), 0xc4, (char *)subject_text);
#else
            menu_font_draw_text(ot, (short)(rem / 2), 0xb4, (char *)subject_text);
#endif
        }
    }
    show_power_diff = g_gtmenu_confirm_show_power_diff;
    if (show_power_diff != 0) {
        power_before = get_power_before_part();
        power_after = get_power_after_part();
#if defined(VERSION_US) || defined(VERSION_EU)
        /* kept: prevents GCC from scheduling power_before/power_after compare across y setup in US/EU */
        __asm__ volatile ("");
#ifdef VERSION_EU
        y = 0x130;
#else
        y = 0x120;
#endif
        if (power_before == power_after) {
#ifdef VERSION_EU
            mask_bounds.s.y0 = 0x122;
#else
            mask_bounds.s.y0 = 0x112;
#endif
            mask_bounds.s.x1 = 0x27f;
            mask_bounds.s.x0 = 0;
#ifdef VERSION_EU
            mask_bounds.s.y1 = 0x152;
#else
            mask_bounds.s.y1 = 0x142;
#endif
            rect = mask_bounds;
            darken_box(ot, (int)&rect, 0xff);
        } else {
            unit = g_gtmenu_loc_power_unit_label;
            hp_before = power_before * 1000 / 1014;
            hp_after = power_after * 1000 / 1014;
            /* preserves branch test ordering after hp_before/hp_after division */
            if (power_before != power_after) {
                crt_sprintf_gtos_alias((char *)&power_text, "%d%s", hp_before, unit);
                menu_font_set_color(0x347500);
                menu_font_select(MENU_FONT_24);
                draw_y1 = y;
                menu_font_draw_text(ot, 0xe5, draw_y1, (char *)&power_text);
                crt_sprintf_gtos_alias((char *)&power_text, "%d%s", hp_after, unit);
                menu_font_set_color(0x8080);
                menu_font_select(MENU_FONT_24);
                unit = (char *)&power_text;
                menu_font_draw_text(ot, 0x160, draw_y1, unit);
            } else {
                crt_sprintf_gtos_alias((char *)&power_text, "%d%s", hp_before, unit);
                menu_font_set_color(0x347500);
                menu_font_select(MENU_FONT_24);
                draw_y2 = y;
                menu_font_draw_text(ot, 0xe5, draw_y2, (char *)&power_text);
                crt_sprintf_gtos_alias((char *)&power_text, "%d%s", hp_after, unit);
                menu_font_set_color(0x8080);
                menu_font_select(MENU_FONT_24);
                unit = (char *)&power_text;
                menu_font_draw_text(ot, 0x160, draw_y2, unit);
            }
            /* zero-clear preserves register liveness across the power diff block */
            draw_y1 = 0;
            draw_y2 = 0;
        }
#else
        if (power_before == power_after) {
            mask_bounds.s.y0 = 0x112;
            mask_bounds.s.x1 = 0x27f;
            mask_bounds.s.x0 = 0;
            mask_bounds.s.y1 = 0x12f;
            rect = mask_bounds;
            darken_box(ot, (int)&rect, 0xff);
        } else {
            crt_sprintf_gtos_alias((char *)&power_text, "%dps", power_before);
            menu_font_set_color(0x347500);
            menu_font_select(MENU_FONT_24);
            menu_font_draw_text(ot, 0xc0, 0x116, (char *)&power_text);
            crt_sprintf_gtos_alias((char *)&power_text, "%dps", power_after);
            menu_font_set_color(0x8080);
            menu_font_select(MENU_FONT_24);
            menu_font_draw_text(ot, 0x150, 0x116, (char *)&power_text);
        }
#endif
    }
    kind = confirm_kind;
    if (kind == 0xe) {
        draw_current_car_name(ot);
        draw_credit_balance(ot);
#ifdef VERSION_US
        draw_game_day(ot);
#elif defined(VERSION_EU)
        draw_game_day(ot);
#else
        draw_game_day(ot);
#endif
    }
}


extern char *g_gtmenu_hovered_link_cmd;

int garage_car_count(void);
void *garage_get_car(int slot_index);
void garage_set_current_car(int garage_index);
int garage_get_current_car(void);
void bgm_stop(void);
void bgm_start_fade(int ms);
void menu_play_sfx_gtmenu(int id);
int carinfo_buy_car(void);
void load_menu_page(char *page_name);
int buy_part(void);
void put_on_part(GarageCar *car);
void compute_car_spec_summary(void *garage_car);
int used_sell_car(void);

static void confirm_accept_close(void)
{
    menu_play_sfx_gtmenu(5);
    confirm_close();
}

static void confirm_cancel_close(void)
{
    menu_play_sfx_gtmenu(3);
    confirm_close();
}

int confirm_command(void)
{
    int ret = 0;
    char *cmd = g_gtmenu_hovered_link_cmd;

    if (strcmp(cmd, "SELL_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        if (used_sell_car() == 0) {
            menu_play_sfx_gtmenu(6);
        } else {
            load_menu_page("SELL.HTM");
            bgm_stop();
            menu_play_sfx_gtmenu(10);
        }
    } else if (strcmp(cmd, "BUY_OK") == 0) {
        if (g_gtmenu_confirm_subject_kind == 0) {
            switch (carinfo_buy_car()) {
            case BUY_RESULT_OK_EQUIP:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY-CAR-CONF.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case BUY_RESULT_OK:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case BUY_RESULT_NO_CREDITS:
                menu_play_sfx_gtmenu(6);
                load_menu_page(k_gtmenu_confirm_htm_more_money);
                break;
            case BUY_RESULT_GARAGE_FULL:
                menu_play_sfx_gtmenu(6);
                load_menu_page("MORE-LAND.HTM");
                break;
            }
        } else if (g_gtmenu_confirm_subject_kind == 1) {
            switch (buy_part()) {
            case BUY_RESULT_OK_EQUIP:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY-PARTS-CONF.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case BUY_RESULT_OK:
                menu_play_sfx_gtmenu(5);
                load_menu_page("BUY.HTM");
                bgm_stop();
                menu_play_sfx_gtmenu(8);
                break;
            case BUY_RESULT_NO_CREDITS:
                menu_play_sfx_gtmenu(6);
                load_menu_page(k_gtmenu_confirm_htm_more_money);
                break;
            case BUY_RESULT_ALREADY_OWNED:
                menu_play_sfx_gtmenu(6);
                load_menu_page("ALREADY.HTM");
                break;
            case BUY_RESULT_ALREADY_RACING:
                menu_play_sfx_gtmenu(6);
                load_menu_page("ALREADYOFRACE.HTM");
                break;
            case BUY_RESULT_NEED_STAGE1:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST1.HTM");
                break;
            case BUY_RESULT_NEED_STAGE2:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST2.HTM");
                break;
            case BUY_RESULT_NEED_STAGE3:
                menu_play_sfx_gtmenu(6);
                load_menu_page("NEEDST3.HTM");
                break;
            }
        }
    } else if (strcmp(cmd, "DO_OK") == 0) {
        switch (buy_part()) {
        case BUY_RESULT_OK_EQUIP:
        case BUY_RESULT_OK:
            menu_play_sfx_gtmenu(5);
            g_gtmenu_confirm_show_power_diff = 1;
            load_menu_page("puton2.HTM");
            bgm_stop();
            menu_play_sfx_gtmenu(8);
            break;
        case BUY_RESULT_NO_CREDITS:
            menu_play_sfx_gtmenu(6);
            load_menu_page(k_gtmenu_confirm_htm_more_money);
            break;
        case BUY_RESULT_ALREADY_OWNED:
            menu_play_sfx_gtmenu(6);
            load_menu_page("ALREADY.HTM");
            break;
        case BUY_RESULT_ALREADY_RACING:
            menu_play_sfx_gtmenu(6);
            load_menu_page("ALREADYOFRACE.HTM");
            break;
        case BUY_RESULT_NEED_STAGE1:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST1.HTM");
            break;
        case BUY_RESULT_NEED_STAGE2:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST2.HTM");
            break;
        case BUY_RESULT_NEED_STAGE3:
            menu_play_sfx_gtmenu(6);
            load_menu_page("NEEDST3.HTM");
            break;
        }
    } else if (strcmp(cmd, "OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        if (g_gtmenu_confirm_show_power_diff != 0) {
            compute_car_spec_summary(garage_get_car(garage_get_current_car()));
        }
        confirm_close();
    } else if (strcmp(cmd, "CANCEL") == 0) {
        menu_play_sfx_gtmenu(3);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 0;
        confirm_close();
        ret = 0;
    } else if (strcmp(cmd, "BUY_CHANGE_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 0;
        garage_set_current_car(garage_car_count() - 1);
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x292;
        load_menu_page(k_gtmenu_confirm_htm_change);
    } else if (strcmp(cmd, "BUY_PUTON_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        bgm_start_fade(5000);
        g_gtmenu_confirm_show_power_diff = 1;
        put_on_part(garage_get_car(garage_get_current_car()));
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 0x292;
        load_menu_page("puton.htm");
    } else if (strcmp(cmd, "POOR_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "LAND_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "ALREADY_OK") == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "MACHINE_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_B_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_A_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "NEED_IA_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "GET_LICENSE_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "REGURATION_OK") == 0) {
        confirm_cancel_close();
    } else if (strcmp(cmd, "ALREADYOFRACE_OK") == 0) {
        confirm_accept_close();
    } else if (strncmp(cmd, "NEEDST", 6) == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "NEED_CHAMP") == 0) {
        confirm_accept_close();
    } else if (strcmp(cmd, "SAVEDONE_OK") == 0) {
        menu_play_sfx_gtmenu(5);
        confirm_active = 0;
        g_gtmenu_active_event_handler = g_gtmenu_confirm_prev_handler;
        g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 3;
        load_menu_page("LOADSAVE.HTM");
    } else if (confirm_kind != 14) {
        menu_play_sfx_gtmenu(6);
    }

    return ret;
}

/* Confirm dialog event handler: draw the dialog, and on circle or cross run the clicked command. */

void confirm_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        confirm_draw();
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x6000) != 0) {
            confirm_command();
        }
        break;
    }
}

/* Confirm dialog: whether it is open. */

int confirm_is_open(void)
{
    return confirm_active;
}
