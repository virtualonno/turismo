#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "region.h"
#include <sys/types.h>
#include <libetc.h>
#include "frame_loop.h"
#include "gt_crt.h"
#include "ordering_table.h"
#include "player_pad.h"
#include "gtos_internal.h"
#include "title_items.h"
#include "title_screen.h"

int title_screen_done(void)
{
    return g_gtos_title_exit_flag;
}

extern int g_gtos_title_cursor_index;
extern KeyRepeat g_key_repeat_default;
static struct OtNode g_gtos_title_ot_node;
extern char g_gtos_title_next_action;

#if GT_LOCALE_WEST
void play_opening_movie(void);
#endif
void ot_init_buffers(u_long *ot0, u_long *ot1, unsigned int limit);

void title_screen_run(void)
{
    int state[10];

#if GT_LOCALE_WEST
retry:
#endif
    g_key_repeat_default.delay = 30;
    g_key_repeat_default.repeat = 10;
    ot_init_buffers((u_long *)g_gtos_ot_double_buf, &((u_long *)g_gtos_ot_double_buf)[0x1400], 0x1400);
    prim_buf_init((char *)g_gtos_gpu_pkt_pool0, g_gtos_gpu_pkt_pool1, 0x10000);
    disp_init_mode(TITLE_DISP_VIDEO_MODE);
    crt_memset(state, 0, sizeof(state));
    state[4] = (int)title_blink_cursor;
    state[2] = (int)title_screen_update;
    state[3] = (int)title_screen_done;
    disp_set_vsync(1);
    g_gtos_title_ot_node.prio = 0;
    g_gtos_title_ot_node.len = 0x20;
    ot_pool_insert(&g_gtos_title_ot_node);
    VSync(0);
    disp_set_mask(0);
    title_load_graphics();
    reset_pad();
    g_gtos_title_cursor_index = 0;
    g_gtos_title_cursor_blink_frame = 0;
    g_gtos_title_idle_demo_timer = TITLE_IDLE_DEMO_SECONDS * FPS_FULL;
    g_gtos_title_exit_flag = 0;
    g_gtos_title_next_action = 0;
    frame_loop_exec((FrameLoop *)state);
#if GT_LOCALE_WEST
    if (g_gtos_title_idle_demo_timer == 0) {
        start_demo();
        play_opening_movie();
        goto retry;
    }
#else
    if (g_gtos_title_idle_demo_timer == 0) {
        start_demo();
    }
#endif
}

/* Display blanking: turns the display off after the next vertical blank. */

static void display_mask_off(void)
{
    VSync(0);
    disp_set_mask(0);
}

#if GT_LOCALE_US
extern unsigned char g_gtos_us_boot_resume_target;
extern char g_gtos_us_menu_entered_flag;
#define g_gtos_title_next_action g_gtos_us_boot_resume_target
#define g_gtos_exec_launch_kind g_gtos_us_menu_entered_flag
#define g_gtos_title_cursor_index g_gtos_title_cursor_index
#define REGION_MODE g_gtos_us_selected_language
#elif GT_LOCALE_EU
extern unsigned char g_gtos_eu_boot_resume_target;
extern char g_gtos_eu_menu_entered_flag;
#define g_gtos_title_next_action g_gtos_eu_boot_resume_target
#define g_gtos_exec_launch_kind g_gtos_eu_menu_entered_flag
#define g_gtos_title_cursor_index g_gtos_title_cursor_index
#define REGION_MODE g_gtos_eu_selected_language
#else
extern char g_gtos_exec_launch_kind;
#endif

#if GT_LOCALE_WEST
void disp_init_mode(int);
void disp_apply_envs(void);
int language_select(int);
#endif

enum {
    TITLE_RESUME_NONE = 0,
    TITLE_RESUME_ARCADE = 1,
    TITLE_RESUME_REPLAY = 2
};

enum {
    TITLE_ITEM_ARCADE = 0,
    TITLE_ITEM_REPLAY = 1,
    TITLE_ITEM_SIMULATION = 2,
    TITLE_ITEM_OPTIONS = 3
};

void gtos_main_loop(void)
{
#if GT_LOCALE_WEST
    if (REGION_MODE == 6) {
        disp_init_mode(1);
        VSync(0);
        disp_set_mask(0);
        disp_apply_envs();
#if GT_LOCALE_US
        REGION_MODE = 0;
        language_select(1);
#else
        REGION_MODE = 1;
        REGION_MODE = language_select(0);
#endif
    }
#endif
    switch ((unsigned char)g_gtos_title_next_action) {
    case TITLE_RESUME_ARCADE:
        goto menu;
    case TITLE_RESUME_REPLAY:
        goto replay;
    }

    for (;;) {
        title_screen_run();
        switch (g_gtos_title_cursor_index) {
        case TITLE_ITEM_ARCADE:
menu:
            display_mask_off();
            g_gtos_title_next_action = TITLE_RESUME_ARCADE;
            g_gtos_exec_launch_kind = 1;
            switch (arcade_mode_run()) {
            case 0:
                exec_program(0);
                break;
            case 1:
                exec_program(3);
                break;
            }
            break;
        case TITLE_ITEM_SIMULATION:
            exec_program(1);
            break;
        case TITLE_ITEM_REPLAY:
replay:
            display_mask_off();
            g_gtos_title_next_action = TITLE_RESUME_REPLAY;
            replay_screen();
            break;
        case TITLE_ITEM_OPTIONS:
            display_mask_off();
            option_screen_run();
            break;
        }
    }
}
