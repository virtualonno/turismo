#include "gt_config.h"
#include "gtmain_internal.h"
#include "frame_loop.h"
#include "menu_context.h"
#include "player_pad.h"
#include "race_menu_root.h"
/* Menu runner: makes a menu context current, registering its ordering table with the OT pool and resetting both pads. */

void player_pad_init(PadState *pad);

static void menu_context_init_gtmain(struct MenuContext *ctx)
{
    ctx->ot_node.prio = 0;
    ctx->ot_node.len = 0x1001;
    ot_register(&ctx->ot_node);
    player_pad_init(&ctx->controllers[0]);
    player_pad_init(&ctx->controllers[1]);
    ctx->exiting = 0;
    ctx->slide = MENU_SCREEN_SLIDE_NONE;
    g_gtmain_menu_runner_ptr = (struct PadInput *)ctx;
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
extern short g_gtmain_pit_dialog_width;
extern short g_gtmain_pit_dialog_height;
extern short g_gtmain_pit_dialog_margin_y;
extern short g_gtmain_pit_dialog_row_step;
extern char g_gtmain_pit_dialog_scroll_pos;

void pit_menu_open(struct MenuContext *menu, struct GTScreenDescriptor *screen)
{
    struct GTScreenDescriptor **root_slot;

    menu_call_callback(screen->init);
    *(char *)&g_gtmain_pit_dialog_open_flag = 0;
    root_slot = &menu->screens[0];
    *root_slot = screen;
    g_gtmain_pit_dialog_width = 0x140;
    g_gtmain_pit_dialog_height = 0xd0;
    g_gtmain_pit_dialog_margin_y = 0x14;
    g_gtmain_pit_dialog_scroll_pos = 0;
    g_gtmain_pit_dialog_row_step = 0xd;
}

#if GT_LOCALE_EU
extern char g_gtmain_eu_menu_root_state[];
void race_menu_loop_setup_eu(FrameLoop *loop);
#else
void race_menu_loop_setup(FrameLoop *loop);
#endif
static void menu_context_init_gtmain(struct MenuContext *ctx);

int race_menu_run_loop(void)
{
    int loop_ctx[10];

#if GT_LOCALE_EU
    *(char *)&g_gtmain_eu_xa_poll_state = 0;
    race_menu_loop_setup_eu((FrameLoop *)&loop_ctx);
    menu_context_init_gtmain((struct MenuContext *)g_gtmain_eu_menu_root_state);
#else
    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    race_menu_loop_setup((FrameLoop *)&loop_ctx);
    menu_context_init_gtmain((struct MenuContext *)g_gtmain_menu_root_ctx);
#endif
    return 0 - (unsigned char)((run_frame_loop((FrameLoop *)&loop_ctx) ^ 2) == 0);
}
