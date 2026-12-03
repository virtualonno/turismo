#include "menu_context.h"
#include "scroll_menu.h"
#include "gtos_internal.h"

void arcade_xa_poll(void);
void draw_menu_background(int ot, int x, int y, int r, int g, int b);

void arcade_mc_bg_draw(int ot, int x, int y, int shade)
{
    int g = shade >> 2;
    int r, b;
    if (g_gtos_mc_bg_tint_mode == 0) {
        r = g;
        b = (shade >> 1) - (shade >> 3);
    } else {
        r = (shade >> 1) - (shade >> 3);
        b = g;
    }
    arcade_xa_poll();
    draw_menu_background(ot, x, y, r, g, b);
}

struct MenuHdr;
extern struct MenuHdr g_gtos_quick_arcade_menu;
extern char g_gtos_arcade_difficulty_screen[];
extern char g_gtos_2p_machine_select_screen[];
extern char g_gtos_mc_screen_desc[];
extern void *k_gtos_clear_info_screen_desc[];
struct ScrollMenu;
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void arcade_xa_stop(void);
void menu_play_sfx(int);
void arcade_set_screen_colors(int);
void mc_setup_game_data(int, void (*)(void), void (*)(int, int, int, int));

enum {
    ARCADE_TOP_SINGLE_RACE = 0,
    ARCADE_TOP_TIME_TRIAL = 1,
    ARCADE_TOP_2P_BATTLE = 2,
    ARCADE_TOP_CLEAR_INFO = 3,
    ARCADE_TOP_LOAD_GAME = 4,
    ARCADE_TOP_SAVE_GAME = 5
};

int arcade_top_update(void)
{
    int r = 0;
    signed char *p = g_gtos_active_menu_ctx;

    arcade_xa_poll();
    if (*p != 0) {
        int v = scroll_menu_input((struct ScrollMenu *)&g_gtos_quick_arcade_menu, (unsigned short *)(p + 2));
        switch (v) {
        case SCROLL_MENU_CANCEL:
            arcade_xa_stop();
            menu_play_sfx(2);
            r = 1;
            break;
        case ARCADE_TOP_SINGLE_RACE:
            menu_play_sfx(4);
            g_gtos_main_menu_dest_id = 0;
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_arcade_difficulty_screen);
            arcade_set_screen_colors(0);
            g_gtos_arcade_exit_action = v;
            r = 3;
            break;
        case ARCADE_TOP_TIME_TRIAL:
            menu_play_sfx(4);
            g_gtos_main_menu_dest_id = 1;
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_maker_select_screen);
            arcade_set_screen_colors(1);
            g_gtos_arcade_exit_action = v;
            r = 3;
            break;
        case ARCADE_TOP_2P_BATTLE:
            menu_play_sfx(4);
            g_gtos_main_menu_dest_id = 2;
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_2p_machine_select_screen);
            arcade_set_screen_colors(2);
            g_gtos_arcade_exit_action = v;
            r = 3;
            break;
        case ARCADE_TOP_LOAD_GAME:
            menu_play_sfx(4);
            g_gtos_mc_bg_tint_mode = 0;
            mc_setup_game_data(1, arcade_xa_poll, arcade_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_mc_screen_desc);
            r = 3;
            break;
        case ARCADE_TOP_SAVE_GAME:
            g_gtos_mc_bg_tint_mode = 1;
            menu_play_sfx(4);
            mc_setup_game_data(0, arcade_xa_poll, arcade_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_mc_screen_desc);
            r = 3;
            break;
        case ARCADE_TOP_CLEAR_INFO:
            menu_play_sfx(4);
            g_gtos_main_menu_dest_id = 6;
            menu_stack_push((struct GTScreenDescriptor *)k_gtos_clear_info_screen_desc);
            g_gtos_arcade_exit_action = v;
            r = 3;
            break;
        case SCROLL_MENU_NONE:
            break;
        default:
            menu_play_sfx(6);
            break;
        }
    }
    return r;
}

void draw_color_swatch(int ot, int x, int y, int palette_idx, int shade);

int arcade_top_draw(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    unsigned char *color;

    scroll_menu_draw(ot + 4, (struct ScrollMenu *)&g_gtos_quick_arcade_menu, x + 160, y + 56, state, brightness, 1, &layout);
    color = k_gtos_arcade_mode_palette_ids;
    for (i = 0; ; i++) {
        int c;
        if (layout.idx[i] < 0)
            break;
        c = *color;
        draw_color_swatch(ot, x + 48, layout.y[i] + 5, c, brightness);
        color++;
    }
    brightness >>= 1;
    draw_menu_background(ot + 8, x, y, brightness, brightness, brightness);
    return 0;
}

void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int arcade_top_enter(void)
{
    arcade_xa_start();
    scroll_menu_reset_gtos((struct ScrollMenu *)&g_gtos_quick_arcade_menu);
    return 0;
}

int arcade_top_return(void)
{
    int action;

    action = *(char *)&g_gtos_arcade_exit_action;
    if (action != 0 && action >= 0) {
        if ((unsigned char)(action < 3) != 0) {
        arcade_xa_start();
    }
    }
    return -1;
}

/* Arcade difficulty screen: a chosen level opens the maker select screen, cancel backs out. */

extern struct MenuHdr g_gtos_arcade_difficulty_menu;
extern signed char g_gtos_menu_cmd_selection;

int arcade_level_update(void)
{
    struct MenuContext *ctx = (struct MenuContext *)g_gtos_active_menu_ctx;
    int r = 0;
    arcade_xa_poll();
    if (ctx->active[0] != 0) {
        int choice = scroll_menu_input((struct ScrollMenu *)&g_gtos_arcade_difficulty_menu, &ctx->pad[0]);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx(2);
            r = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx(4);
            g_gtos_menu_cmd_selection = choice;
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_maker_select_screen);
            r = 3;
        }
    }
    return r;
}

/* Arcade difficulty screen: draw handler for the difficulty menu over a dimmed background. */
struct ScrollMenuLayout;
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, struct ScrollMenuLayout *layout);

int arcade_level_draw(int ot, int x, int y, int state, int brightness)
{
    int layout[38];

    scroll_menu_draw(ot + 4, (struct ScrollMenu *)&g_gtos_arcade_difficulty_menu, x + 160, y + 88, state, brightness, 1, (struct ScrollMenuLayout *)layout);
    brightness >>= 1;
    draw_menu_background(ot + 8, x, y, brightness, brightness, brightness);
    return 0;
}
