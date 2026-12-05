#include "menu_list.h"
#include "menu_command.h"
#include "menu_input.h"
#include "choice.h"

char g_gtos_2p_car_items_p1[48] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
};
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern signed char g_gtos_car_sel_color_count[];
extern char g_gtos_car_sel_p2_stats[];
extern signed char g_gtos_car_sel_img_slot[];
extern signed char g_gtos_car_sel_p2_img_slot;
extern char g_gtos_car_sel_p1_stats[];
struct MenuList g_gtos_2p_car_list_p1 = { 4, 0, 128, 24, 0, g_gtos_2p_car_items_p1, 0, 0, 0, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
char *g_gtos_handling_choice_p1[4] = {
    g_gtos_loc_strings_buf + 0x1c02, g_gtos_loc_strings_buf + 0x1c1d, g_gtos_loc_strings_buf + 0x1c13, 0,
};
char *g_gtos_gear_choice_p1[4] = {
    g_gtos_loc_strings_buf + 0x1c26, g_gtos_loc_strings_buf + 0x1c35, g_gtos_loc_strings_buf + 0x1c42, 0,
};
#else
extern char g_gtos_strings_jp[];
char *g_gtos_handling_choice_p1[4] = {
    g_gtos_strings_jp + 0x1448, g_gtos_strings_jp + 0x1460, g_gtos_strings_jp + 0x1458, 0,
};
char *g_gtos_gear_choice_p1[4] = {
    g_gtos_strings_jp + 0x1468, g_gtos_strings_jp + 0x1474, g_gtos_strings_jp + 0x1478, 0,
};
#endif
char g_gtos_2p_car_items_p2[48] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
};
struct MenuList g_gtos_2p_car_list_p2 = { 4, 0, 128, 24, 0, g_gtos_2p_car_items_p2, 0, 0, 0, 0 };

struct Ent;
int arcade_car_color_count(int maker_index, int car_slot);
void machine_load_image(int car, int selected, int slot);

struct BannerSlot;
void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner);
void machine_init_maker_stats(unsigned char *dst, int maker);
int machine_default_color(int color_count, int color_idx, int from_start);
void carcade_queue_player_load(int bank);
void menu_list_reset(struct MenuList *list);

void battle_2p_init_player_cars(int player)
{
    signed char count;

    switch (player) {
    case 0:
        menu_list_reset(&g_gtos_2p_car_list_p1);
        machine_init_maker_stats((unsigned char *)g_gtos_car_sel_p1_stats, g_gtos_menu_cmd.maker[0]);
        g_gtos_car_sel_img_slot[0] = 0;
        machine_load_image(g_gtos_menu_cmd.maker[0], g_gtos_2p_car_list_p1.selected, 0);
        machine_bind_banner_slot((struct BannerSlot *)g_gtos_2p_car_items_p1, g_gtos_car_sel_p1_stats, g_gtos_2p_car_list_p1.selected, g_gtos_car_sel_img_slot[0]);
        break;
    case 1:
        menu_list_reset(&g_gtos_2p_car_list_p2);
        machine_init_maker_stats((unsigned char *)g_gtos_car_sel_p2_stats, g_gtos_menu_cmd.maker[1]);
        g_gtos_car_sel_p2_img_slot = 2;
        machine_load_image(g_gtos_menu_cmd.maker[1], g_gtos_2p_car_list_p2.selected, 2);
        machine_bind_banner_slot((struct BannerSlot *)g_gtos_2p_car_items_p2, g_gtos_car_sel_p2_stats, g_gtos_2p_car_list_p2.selected, g_gtos_car_sel_p2_img_slot);
        break;
    }
    carcade_queue_player_load(player);
    g_gtos_car_sel_rot_angle[player] = 0xe00;
    count = arcade_car_color_count(g_gtos_menu_cmd.maker[player], 0);
    g_gtos_car_sel_color_count[player] = count;
    g_gtos_car_sel_color_idx[player] = machine_default_color(count, 0, player);
}
asm(
    "\t.globl\tg_gtos_2p_car_selected_p1\ng_gtos_2p_car_selected_p1 = g_gtos_2p_car_list_p1 + 1\n"
    "\t.globl\tg_gtos_2p_car_selected_p2\ng_gtos_2p_car_selected_p2 = g_gtos_2p_car_list_p2 + 1\n"
);
extern signed char g_gtos_menu_cmd_maker_p1[];
extern signed char g_gtos_menu_cmd_model_p1[];
extern signed char g_gtos_menu_cmd_color_p1[];
extern signed char g_gtos_menu_cmd_setting_p1[];
extern signed char g_gtos_menu_cmd_gear_p1[];
extern signed char g_gtos_car_sel_step_p1[];
extern unsigned char k_gtos_arcade_maker_car_counts[];
int carcade_poll_player_load(int player);
void carcade_upload_car_step(int maker, int car_slot, int player);

struct ScrollMenu;
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void menu_play_sfx(int index);

struct MenuInput;
int menu_list_update(struct MenuList *list, struct MenuInput *input);
void carcade_cancel_player_load(int player);
void carcade_select_car_slot(int car, int slot);
void choice_open_first_gtos(Choice *choice);
int choice_input_gtos(signed char *state, unsigned short *pad);
void choice_restart_slide(char *choice);

static int battle_2p_update_player(int player, char *input, char *maker_menu, signed char *car_list, char *banner_dst, char *banner_src, char *setting_choice, char *gear_choice)
{
    int r = 0;
    int pad_sp[2];

    carcade_poll_player_load(player);
    carcade_upload_car_step(g_gtos_menu_cmd_maker_p1[player], car_list[1], player);
    switch (g_gtos_car_sel_step_p1[player]) {
    case 0:
    {
        int v = scroll_menu_input(maker_menu, input);
        if (v == -2) {
            r = -1;
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_menu_cmd.maker[player] = v;
            car_list[0] = k_gtos_arcade_maker_car_counts[v];
            g_gtos_car_sel_step_p1[player] = 1;
            battle_2p_init_player_cars(player);
        }
        break;
    }
    case 1:
    {
        int v = menu_list_update(car_list, input);
        switch (v) {
        case -2:
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[player] = 0;
            carcade_cancel_player_load(player);
            break;
        case -1:
        {
            unsigned short btn = ((struct MenuInput *)input)->pressed;
            int c = g_gtos_car_sel_color_idx[player];
            signed char *p_c;
            if (btn & 0x10) {
                c--;
                if (c < 0) {
                    c = g_gtos_car_sel_color_count[player] - 1;
                }
            }
            if (btn & 0x40) {
                c++;
                if (c >= g_gtos_car_sel_color_count[player]) {
                    c = 0;
                }
            }
            p_c = &g_gtos_car_sel_color_idx[player];
            if (c != *p_c) {
                menu_play_sfx(0);
            }
            *p_c = c;
            break;
        }
        case -3:
        {
            signed char *p_tr = &g_gtos_car_sel_img_slot[player];
            signed char *p_car = &g_gtos_menu_cmd_maker_p1[player];
            *p_tr ^= 1;
            machine_load_image(*p_car, car_list[1], *p_tr);
            machine_bind_banner_slot(banner_dst, banner_src, car_list[1], *p_tr);
            carcade_select_car_slot(car_list[1], player);
            g_gtos_car_sel_color_count[player] = arcade_car_color_count(*p_car, car_list[1]);
            g_gtos_car_sel_color_idx[player] = machine_default_color(g_gtos_car_sel_color_count[player], car_list[1], player);
            g_gtos_car_sel_rot_angle[player] = 3584;
            break;
        }
        default:
            menu_play_sfx(5);
            g_gtos_menu_cmd_model_p1[player] = v;
            g_gtos_car_sel_step_p1[player] = 2;
            g_gtos_menu_cmd_color_p1[player] = g_gtos_car_sel_color_idx[player];
            choice_open_first_gtos(setting_choice);
            break;
        }
        break;
    }
    case 2:
    {
        int v = choice_input_gtos(setting_choice, input);
        if (v == -2) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[player] = 1;
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_menu_cmd_setting_p1[player] = v;
            g_gtos_car_sel_step_p1[player] = 24;
            choice_open_first_gtos(gear_choice);
        }
        break;
    }
    case 24:
    {
        int v = choice_input_gtos(gear_choice, input);
        if (v == -2) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[player] = 2;
            choice_restart_slide(setting_choice);
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_car_sel_step_p1[player] = 25;
            g_gtos_menu_cmd_gear_p1[player] = v;
            r = 1;
        }
        break;
    }
    case 25:
        if (((struct MenuInput *)input)->pressed & 0x9000) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[player] = 24;
            choice_restart_slide(gear_choice);
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 4:
        g_gtos_car_sel_step_p1[player] = 24;
        choice_open_first_gtos(gear_choice);
        break;
    default:
    {
        signed char *p = &g_gtos_car_sel_step_p1[player];
        (*p)++;
        break;
    }
    }
    return r;
}

extern struct MenuContext *g_gtos_active_menu_ctx;
extern char *g_gtos_handling_choice_p1[];
extern char *g_gtos_gear_choice_p1[];
extern char g_gtos_course_select_screen[];
extern signed char g_gtos_car_sel_step_p2;
extern struct ScrollMenu g_gtos_2p_maker_menu_p1;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2;
#if defined(VERSION_US) || defined(VERSION_EU)
char *g_gtos_handling_choice_p2[4] = {
    g_gtos_loc_strings_buf + 0x1c02, g_gtos_loc_strings_buf + 0x1c1d, g_gtos_loc_strings_buf + 0x1c13, 0,
};
char *g_gtos_gear_choice_p2[4] = {
    g_gtos_loc_strings_buf + 0x1c26, g_gtos_loc_strings_buf + 0x1c35, g_gtos_loc_strings_buf + 0x1c42, 0,
};
#else
char *g_gtos_handling_choice_p2[4] = {
    g_gtos_strings_jp + 0x1448, g_gtos_strings_jp + 0x1460, g_gtos_strings_jp + 0x1458, 0,
};
char *g_gtos_gear_choice_p2[4] = {
    g_gtos_strings_jp + 0x1468, g_gtos_strings_jp + 0x1474, g_gtos_strings_jp + 0x1478, 0,
};
#endif
void arcade_cursor_anim_tick(void);
void carcade_cancel_all_loads(void);
void arcade_midi_stop(void);
struct GTScreenDescriptor;
int menu_stack_push(struct GTScreenDescriptor *screen);
enum {
    BATTLE_2P_UPDATE_STEP_READY = 3
};

int battle_2p_update(void)
{
    char *p = (char *)g_gtos_active_menu_ctx;
    int r = 0;

    arcade_cursor_anim_tick();
    if (*p != 0) {
        int r0 = battle_2p_update_player(0, p + 2, (char *)&g_gtos_2p_maker_menu_p1, (char *)&g_gtos_2p_car_list_p1, g_gtos_2p_car_items_p1, g_gtos_car_sel_p1_stats, (char *)g_gtos_handling_choice_p1, (char *)g_gtos_gear_choice_p1);
        int r1 = battle_2p_update_player(1, p + 76, (char *)&g_gtos_2p_maker_menu_p2, (char *)&g_gtos_2p_car_list_p2, g_gtos_2p_car_items_p2, g_gtos_car_sel_p2_stats, (char *)g_gtos_handling_choice_p2, (char *)g_gtos_gear_choice_p2);
        if ((r0 < 0) | (r1 < 0)) {
            menu_play_sfx(2);
            carcade_cancel_all_loads();
            carcade_cancel_player_load(0);
            carcade_cancel_player_load(1);
            arcade_midi_stop();
            r = 1;
        }
        if ((r0 > 0) & (r1 > 0)) {
            menu_play_sfx(4);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_course_select_screen);
            g_gtos_car_sel_step_p1[0] = BATTLE_2P_UPDATE_STEP_READY;
            g_gtos_car_sel_step_p2 = BATTLE_2P_UPDATE_STEP_READY;
            r = 3;
        }
    }
    return r;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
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
#else
#include "texture_sprite.h"
#include "menu_pulse.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "scroll_menu.h"

extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
extern unsigned char g_gtos_us_selected_language;
int menu_pulse_channel(int, int);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);

void battle_2p_maker_draw(struct ScrollMenu *menu, int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, menu, x, y, state, brightness, 1, &layout);
    if (g_gtos_us_selected_language == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int scale = menu->items[1].param;
                int left = (g_gtos_arcade_maker_sprites_us[0].w * scale) >> 7;
                int right = (g_gtos_arcade_maker_sprites_us[11].w * scale) >> 7;
                int alpha = layout.alpha[i];

                if (menu->selected == 1)
                    alpha = menu_pulse_channel(PULSE_CH_R, alpha);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[0], (char *)(ot + 4), layout.x[i] - ((left + right) >> 1), layout.y[i], alpha,
                              menu->items[1].param);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[11], (char *)(ot + 4), layout.x[i] - ((right - left) >> 1), layout.y[i], alpha,
                              menu->items[1].param);
            }
            idx = layout.idx[++i];
        }
    }
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include "choice.h"
#include "menu_list.h"
#include "screen_rect.h"
#include "scroll_menu.h"

extern struct ScrollMenu g_gtos_2p_maker_menu_p1;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2;
extern struct MenuList g_gtos_2p_car_list_p1;
extern char *g_gtos_handling_choice_p1[];
extern char *g_gtos_gear_choice_p1[];
extern struct MenuList g_gtos_2p_car_list_p2;
extern char *g_gtos_handling_choice_p2[];
extern char *g_gtos_gear_choice_p2[];
extern char g_gtos_us_versus_player_labels[][16];
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern char g_gtos_car_sel_p2_stats[];
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1[];
extern signed char g_gtos_car_sel_step_p2;

void draw_player_car(int, int, int, int, int, int, int, int);
int menu_gray_color(int);
void draw_machine_card_overlay(int ot, struct Info *info, int stats_buf, int player, int show_badge, int badge_x, int badge_y, int spec_x, int spec_y, int small, int label_x, int label_y, int bars_x, int bars_y);
void battle_2p_maker_draw(struct ScrollMenu *menu, int ot, int x, int y, int state, int brightness);
void menu_list_draw(struct Info *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade, int highlight, int from_left, int below);
void *add_tpage_prim(unsigned int *, unsigned short);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);
int font_string_width(int, char *);
int font_print_string(int ot, int x, int y, int str);

enum {
    BATTLE_2P_STEP_MAKER = 0,
    BATTLE_2P_STEP_CAR = 1,
    BATTLE_2P_STEP_HANDLING = 2,
    BATTLE_2P_STEP_GEAR = 24
};

int battle_2p_select_draw(int ot, int x, int y, int fb_y, int fade)
{
    short info[8];
    ScreenRect rect;
    int w;

    w = font_string_width(2, g_gtos_us_versus_player_labels[1]);
    font_set_tint(menu_gray_color(fade >> 2));
    font_set_face(2);
    font_set_mode(0);
    font_print_string(ot, x + 16, y + 16, (int)g_gtos_us_versus_player_labels[0]);
    {
        int dx = w - 303;
        font_print_string(ot, x - dx, y + 208, (int)g_gtos_us_versus_player_labels[1]);
    }

    switch (g_gtos_car_sel_step_p1[0]) {
    case BATTLE_2P_STEP_MAKER:
        battle_2p_maker_draw(&g_gtos_2p_maker_menu_p1, ot, x + 198, y + 34, fb_y, fade);
        break;
    case BATTLE_2P_STEP_CAR:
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
        battle_2p_maker_draw(&g_gtos_2p_maker_menu_p2, ot, x + 122, y + 152, fb_y, fade);
        break;
    case BATTLE_2P_STEP_CAR:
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

/* Entry handler for the 2P BATTLE screen. */
#include "arcade_bonus.h"

#ifdef VERSION_WEST
#include "scroll_menu.h"

extern struct ScrollMenu g_gtos_2p_maker_menu_p1_us;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2_us;
extern signed char g_gtos_car_sel_step_p1[];
extern signed char g_gtos_us_versus_p2_ready_flag;
extern unsigned char g_gtos_us_selected_language;
void arcade_midi_start(int track_index);
void carcade_select_car_slot(int car, int slot);
void carcade_cancel_player_load(int player);
void carcade_cancel_all_loads(void);
void arcade_xa_stop(void);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int battle_2p_enter(void)
{
    int count;
    struct ScrollMenu *list0;
    struct ScrollMenu *list1;

    if (g_gtos_us_selected_language == 0) {
        g_gtos_2p_maker_menu_p1_us.items[1].flags = 8;
    }
    count = arcade_bonus_maker_count() + 6;
    list0 = &g_gtos_2p_maker_menu_p1_us;
    list1 = &g_gtos_2p_maker_menu_p2_us;
    list0->count = count;
    list1->count = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_car_sel_step_p1[0] = 0;
    g_gtos_us_versus_p2_ready_flag = 0;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
#endif
#endif

#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"
extern signed char g_gtos_2p_car_selected_p1;
extern signed char g_gtos_2p_car_selected_p2;

int battle_2p_return(void)
{
    printf("2p ret ok\n");
    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    carcade_queue_player_load(1);
    carcade_select_car_slot(g_gtos_2p_car_selected_p1, 0);
    carcade_select_car_slot(g_gtos_2p_car_selected_p2, 1);
    return 0;
}
