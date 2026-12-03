/* Menu start-up: making a menu current, giving it its first screen, and running the menu loop. */
#include "menu_context.h"
#include "frame_loop.h"
#include "gtos_internal.h"

int ot_pool_insert(struct OtNode *);
void player_pad_init(PadState *);
int invoke_callback(int (*)());

static void menu_activate(struct MenuContext *menu)
{
    menu->ot_node.prio = 0;
    menu->ot_node.len = 0x1001;
    ot_pool_insert(&menu->ot_node);
    player_pad_init(&menu->pad[0]);
    player_pad_init(&menu->pad[1]);
    menu->exiting = 0;
    menu->slide = MENU_SCREEN_SLIDE_NONE;
    g_gtos_active_menu_ctx = menu;
}

void menu_first_screen(int menu_addr, int screen_addr)
{
    struct MenuContext *menu = (struct MenuContext *)menu_addr;
    struct GTScreenDescriptor *screen = (struct GTScreenDescriptor *)screen_addr;

    invoke_callback(screen->init);
    menu->use_bmp_header = 1;
    menu->width = 320;
    menu->height = 240;
    menu->step_x = 27;
    menu->depth = 0;
    menu->screens[0] = screen;
    menu->step_y = 12;
}

extern char g_gtos_menu_stack_depth[1];
extern short g_gtos_menu_viewport_w[1];
extern short g_gtos_menu_viewport_h[1];
extern short g_gtos_menu_grid_cols[1];
extern short g_gtos_menu_grid_rows[1];
extern char g_gtos_menu_bg_scroll_flag[1];
extern char g_gtos_menu_xa_bgm_active;

static void menu_first_screen_compact(struct MenuContext *menu, struct GTScreenDescriptor *screen)
{
    invoke_callback(screen->init);
    g_gtos_menu_stack_depth[0] = 0;
    menu->screens[0] = screen;
    g_gtos_menu_viewport_w[0] = 320;
    g_gtos_menu_viewport_h[0] = 208;
    g_gtos_menu_grid_cols[0] = 20;
    g_gtos_menu_bg_scroll_flag[0] = 0;
    g_gtos_menu_grid_rows[0] = 13;
}

void menu_init(FrameLoop *);

int menu_run(void)
{
    FrameLoop loop;

    g_gtos_menu_xa_bgm_active = 0;
    menu_init(&loop);
    menu_activate((struct MenuContext *)g_gtos_menu_ctx_storage);
    return -(frame_loop_exec(&loop) == 2);
}
