#include "arcade_bonus.h"
#include "scroll_menu.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "choice.h"
#include "menu_list.h"
#include "screen_rect.h"

struct ScrollMenu;
extern struct ScrollMenu g_gtos_2p_maker_menu_p1;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2;
extern char k_gtos_jp_select_1p_label[];
extern char k_gtos_jp_select_2p_label[];
extern struct MenuList g_gtos_2p_car_list_p1;
extern char *g_gtos_handling_choice_p1[];
extern char *g_gtos_gear_choice_p1[];
extern struct MenuList g_gtos_2p_car_list_p2;
extern char *g_gtos_handling_choice_p2[];
extern char *g_gtos_gear_choice_p2[];
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern char g_gtos_car_sel_p2_stats[];
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1[];
extern signed char g_gtos_car_sel_step_p2;

enum {
    BATTLE_2P_STEP_MAKER = 0,
    BATTLE_2P_STEP_MODEL = 1,
    BATTLE_2P_STEP_HANDLING = 2,
    BATTLE_2P_STEP_GEAR = 24
};

void draw_player_car(int, int, int, int, int, int, int, int);
int menu_gray_color(int);
void draw_machine_card_overlay(int ot, struct Info *info, int stats_buf, int player, int show_badge, int badge_x, int badge_y, int spec_x, int spec_y, int small, int label_x, int label_y, int bars_x, int bars_y);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);
void menu_list_draw(struct Info *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade, int highlight, int from_left, int below);
void *add_tpage_prim(unsigned int *, unsigned short);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);
int font_string_width(int, char *);
int font_print_string(int ot, int x, int y, int str);

int battle_2p_draw(int ot, int x, int y, int state, int fade)
{
    short info[8];
    ScreenRect rect;
    int w;

    w = font_string_width(2, k_gtos_jp_select_2p_label);
    font_set_tint(menu_gray_color(fade >> 2));
    font_set_face(2);
    font_set_mode(0);
    font_print_string(ot, x + 16, y + 16, k_gtos_jp_select_1p_label);
    {
        int dx = w - 303;
        font_print_string(ot, x - dx, y + 208, k_gtos_jp_select_2p_label);
    }

    switch (g_gtos_car_sel_step_p1[0]) {
    case BATTLE_2P_STEP_MAKER:
        scroll_menu_draw(ot, &g_gtos_2p_maker_menu_p1, x + 198, y + 34, state, fade, 0, 0);
        break;
    case BATTLE_2P_STEP_MODEL:
        menu_list_draw((struct Info *)info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 1);
        goto p1_draw;
    case BATTLE_2P_STEP_HANDLING:
        menu_list_draw((struct Info *)info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 0);
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_handling_choice_p1, x + 204, y + 86, fade, 1, 1, 0);
        goto p1_draw;
    case BATTLE_2P_STEP_GEAR:
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_gear_choice_p1, x + 204, y + 86, fade, 0, 1, 0);
    default:
        menu_list_draw((struct Info *)info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 0);
    p1_draw:
        draw_machine_card_overlay(ot, (struct Info *)info, (int)g_gtos_car_sel_p1_stats, 0, 0, 0, 0, 150, y + 86, 1, 54, y + 93, -76, y + 76);
        draw_player_car(ot, info[1] + 134, y + 48, 0, g_gtos_car_sel_color_idx[0], g_gtos_car_sel_rot_angle[0], 470, 6);
        g_gtos_car_sel_rot_angle[0] += 10;
        if (g_gtos_car_sel_rot_angle[0] >= 4096) {
            g_gtos_car_sel_rot_angle[0] = 0;
        }
        break;
    }

    switch (g_gtos_car_sel_step_p2) {
    case BATTLE_2P_STEP_MAKER:
        scroll_menu_draw(ot, &g_gtos_2p_maker_menu_p2, x + 122, y + 152, state, fade, 0, 0);
        break;
    case BATTLE_2P_STEP_MODEL:
        menu_list_draw((struct Info *)info, ot, &g_gtos_2p_car_list_p2, x + 224, y + 188, fade, 1);
        goto p2_draw;
    case BATTLE_2P_STEP_HANDLING:
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_handling_choice_p2, x + 116, y + 143, fade, 1, 0, 1);
        goto p2_list;
    case BATTLE_2P_STEP_GEAR:
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_gear_choice_p2, x + 116, y + 143, fade, 0, 0, 1);
    default:
    p2_list:
        menu_list_draw((struct Info *)info, ot, &g_gtos_2p_car_list_p2, x + 224, y + 188, fade, 0);
    p2_draw:
        draw_machine_card_overlay(ot, (struct Info *)info, (int)g_gtos_car_sel_p2_stats, 1, 0, 0, 0, -102, y + 143, 1, -198, y + 150, -39, y + 144);
        draw_player_car(ot, info[1] - 134, y + 186, 1, g_gtos_car_sel_color_idx[1], g_gtos_car_sel_rot_angle[1], 470, 6);
        g_gtos_car_sel_rot_angle[1] += 10;
        if (g_gtos_car_sel_rot_angle[1] >= 4096) {
            g_gtos_car_sel_rot_angle[1] = 0;
        }
        break;
    }

    {
        short x0 = x;
        short y0 = y;
        short x1 = x + 319;
        short y1 = y + 239;
        ScreenRect t = { x0, y0, x1, y1 };
        rect = t;
    }
    draw_rect_poly((unsigned int *)(ot + 0x1000), (unsigned int *)&rect, 0x02000000);
    add_tpage_prim((unsigned int *)(ot + 0x1000), 0x200);
    return 0;
}
#endif

void arcade_xa_stop(void);
void arcade_midi_start(int track_index);
void carcade_cancel_all_loads(void);
void carcade_cancel_player_load(int player);
void carcade_select_car_slot(int car, int slot);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
enum {
    BATTLE_2P_ENTER_STEP_MAKER = 0
};

int battle_2p_enter(void)
{
    int count;
    struct ScrollMenu *list0;
    struct ScrollMenu *list1;

    count = arcade_bonus_maker_count() + 6;
    list0 = &g_gtos_2p_maker_menu_p1;
    list1 = &g_gtos_2p_maker_menu_p2;
    list0->count = count;
    list1->count = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_car_sel_step_p1[0] = BATTLE_2P_ENTER_STEP_MAKER;
    g_gtos_car_sel_step_p2 = BATTLE_2P_ENTER_STEP_MAKER;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
