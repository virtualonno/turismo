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
