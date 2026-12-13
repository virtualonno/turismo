#include "gtmain_internal.h"
#include "frame_loop.h"
#include "menu_context.h"
#include "player_pad.h"
#include "race_menu_root.h"
/* Menu runner: makes a menu context current, registering its ordering table with the OT pool and resetting both pads. */

void player_pad_init(PadState *pad);

void menu_context_init_gtmain(int menu)
{
    struct MenuContext *ctx = (struct MenuContext *)menu;

    ctx->ot_node.prio = 0;
    ctx->ot_node.len = 0x1001;
    ot_register(&ctx->ot_node);
    player_pad_init(&ctx->pad[0]);
    player_pad_init(&ctx->pad[1]);
    ctx->exiting = 0;
    ctx->slide = MENU_SCREEN_SLIDE_NONE;
    g_gtmain_menu_runner_ptr = menu;
}

/* Root screen setup for the full-height race menus. */

int menu_call_callback(int (*fn)(void));

void race_menu_set_root(struct MenuContext *menu, struct GTScreenDescriptor *screen)
{
    menu_call_callback(screen->init);
    menu->use_bmp_header = 1;
    menu->width = 0x140;
    menu->height = 0xf0;
    menu->step_x = 0x1b;
    menu->depth = 0;
    menu->screens[0] = screen;
    menu->step_y = 0xc;
}

extern int g_gtmain_pit_dialog_open_flag;
extern int g_gtmain_pit_dialog_width;
extern int g_gtmain_pit_dialog_height;
extern int g_gtmain_pit_dialog_margin_y;
extern int g_gtmain_pit_dialog_row_step;
extern int g_gtmain_pit_dialog_scroll_pos;

void pit_menu_open(struct MenuContext *menu, struct GTScreenDescriptor *screen)
{
    int *root_slot;

    menu_call_callback(screen->init);
    *(char *)&g_gtmain_pit_dialog_open_flag = 0;
    root_slot = (int *)&menu->screens[0];
    *root_slot = (int)screen;
    *(short *)&g_gtmain_pit_dialog_width = 0x140;
    *(short *)&g_gtmain_pit_dialog_height = 0xd0;
    *(short *)&g_gtmain_pit_dialog_margin_y = 0x14;
    *(char *)&g_gtmain_pit_dialog_scroll_pos = 0;
    *(short *)&g_gtmain_pit_dialog_row_step = 0xd;
}

#ifndef VERSION_EU
void race_menu_loop_setup(FrameLoop *loop);
void menu_context_init_gtmain(int menu);

int race_menu_run_loop(void)
{
    int loop_ctx[10];

    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    race_menu_loop_setup((FrameLoop *)&loop_ctx);
    menu_context_init_gtmain((int)g_gtmain_menu_root_ctx);
    return 0 - (unsigned char)((run_frame_loop((FrameLoop *)&loop_ctx) ^ 2) == 0);
}
#endif

#ifdef VERSION_EU
extern char g_gtmain_eu_menu_root_state[];
void menu_context_init_gtmain(int menu);
void race_menu_loop_setup_eu(FrameLoop *loop);

int race_menu_run_loop_eu(void)
{
    int loop_ctx[10];

    *(char *)&g_gtmain_eu_xa_poll_state = 0;
    race_menu_loop_setup_eu((FrameLoop *)&loop_ctx);
    menu_context_init_gtmain((int)g_gtmain_eu_menu_root_state);
    return 0 - (unsigned char)((run_frame_loop((FrameLoop *)&loop_ctx) ^ 2) == 0);
}
#endif
