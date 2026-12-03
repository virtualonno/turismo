/* File parameters for saving or loading the game data on a memory card. */
#include "mc_screen_enums.h"
#include "memory_card_state.h"
#include "gt_crt.h"
#include "gtos_internal.h"

/* Memory-card state for loading a replay file as a ghost, with the target exec mode, run mode and course. */
#include <sys/types.h>
#include <stdio.h>

extern char mc_game_data_title[];
enum {
    MC_GAME_SETUP_MODE_GAME = 0
};

void mc_setup_game_data(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    card->buf = g_gtos_mc_save_area;
    card->blocks = 5;
    card->is_load = is_load;
    card->mode = MC_GAME_SETUP_MODE_GAME;
    card->filename = "BISCPS-10045GT";
    crt_strcpy(card->title, mc_game_data_title);
    g_gtos_mc_draw_cb = (int)draw_func;
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "gt_crt.h"
#include "memory_card_state.h"

extern char mc_setting_title[];
extern int g_gtos_mc_busy_vsync_cb;
extern char g_gtos_mc_save_area[];
extern struct MemoryCardState g_gtos_mc_op_ctx;
extern int g_gtos_mc_draw_cb;
int menu_screen_noop(void);

enum {
    MC_SETTING_SETUP_MODE_SETTING = 2
};

void mc_setup_setting(void (*vsync_func)(void), int is_load)
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    card->buf = g_gtos_mc_save_area;
    card->blocks = 2;
    card->mode = MC_SETTING_SETUP_MODE_SETTING;
    card->is_load = is_load;
    card->filename = "BISCPS-10045CS";
    crt_strcpy(card->title, mc_setting_title);
    g_gtos_mc_draw_cb = (int)menu_screen_noop;
}
#endif

const char mc_replay_filename[] = "BISCPS-10045RT";
#if defined(VERSION_US) || defined(VERSION_EU)
char mc_replay_title[20] = {
    163, 199, 163, 212, 165, 234, 165, 215, 165, 236, 165, 164, 165, 199, 161, 188, 165, 191, 0,
    0,
};
#else
extern char mc_replay_title[];
#endif

static void mc_setup_ghost_load(void (*vsync_func)(void), void (*draw_func)(int, int, int, int), int exec_mode,
                   int course, int run_mode)
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;
    const char *rule = "==================================================================\n";

    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    g_gtos_mc_draw_cb = (int)draw_func;
    card->buf = g_gtos_mc_save_area;
    card->mode = MC_MODE_REPLAY;
    card->is_load = 1;
    card->filename = mc_replay_filename;
    crt_strcpy(card->title, mc_replay_title);
    card->blocks = 0;
    card->replay_op = MC_REPLAY_OP_LOAD_GHOST;
    card->replay_size_or_slot = MC_SLOT_UNSET;
    card->course = course;
    card->exec_mode = exec_mode;
    card->run_mode = run_mode;
    printf(rule);
    printf(" ---- GHOST LOAD ----\n");
    printf(" target exec mode : %d\n", exec_mode);
    printf(" target run mode  : %d\n", run_mode);
    printf(" target course    : %d\n", course);
    printf(rule);
}
/* Memory-card state for loading a replay. */
extern int g_gtos_mc_op_replay_size;
extern int g_gtmain_mc_replay_submode;

void mc_setup_replay_load(void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    g_gtos_mc_draw_cb = (int)draw_func;
    *(int *)&g_gtos_mc_op_ctx = (int)g_gtos_mc_save_area;
    ((struct MemoryCardState *)&g_gtos_mc_op_ctx)->mode = MC_MODE_REPLAY;
    ((struct MemoryCardState *)&g_gtos_mc_op_ctx)->is_load = 1;
    ((struct MemoryCardState *)&g_gtos_mc_op_ctx)->filename = mc_replay_filename;
    crt_strcpy(((struct MemoryCardState *)&g_gtos_mc_op_ctx)->title, mc_replay_title);
    ((struct MemoryCardState *)&g_gtos_mc_op_ctx)->blocks = 0;
    *(char *)&g_gtmain_mc_replay_submode = MC_REPLAY_OP_LOAD;
    *(short *)&g_gtos_mc_op_replay_size = MC_SLOT_UNSET;
}
extern char mc_replay_title[20];
extern int g_gtos_mc_op_exec_mode;
extern int g_gtos_mc_op_mode_detail;
extern int g_gtos_mc_op_course_id;
extern int g_gtos_mc_op_car_id;
extern int g_gtos_mc_op_best_time;
extern int g_gtos_mc_op_run_mode;
#if !defined(VERSION_US) && !defined(VERSION_EU)
void mc_setup_replay_save(int size, int replay_op, int car_id, int course, volatile int run_mode_arg,
                          volatile int exec_mode_arg, volatile int mode_detail_arg, volatile int time_arg,
                          void (*volatile vsync_func)(void), void (*volatile draw_func)(int, int, int, int))
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;
    /* copying volatile parameters into locals preserves stack load order */
    int run_mode, exec_mode, mode_detail, time, vsync, draw;

    card->buf = g_gtos_mc_save_area;
    run_mode = run_mode_arg;
    exec_mode = exec_mode_arg;
    mode_detail = mode_detail_arg;
    time = time_arg;
    vsync = (int)vsync_func;
    draw = (int)draw_func;
    card->mode = MC_MODE_REPLAY;
    card->is_load = 0;
    card->filename = mc_replay_filename;
    card->draw_func = draw;
    g_gtos_mc_busy_vsync_cb = vsync;
    crt_strcpy(card->title, mc_replay_title);
    card->blocks = 1;
    *(short *)&g_gtos_mc_op_replay_size = size;
    *(char *)&g_gtmain_mc_replay_submode = replay_op;
    *(char *)&g_gtos_mc_op_exec_mode = exec_mode;
    *(char *)&g_gtos_mc_op_mode_detail = mode_detail;
    *(short *)&g_gtos_mc_op_car_id = car_id;
    *(char *)&g_gtos_mc_op_course_id = course;
    *(char *)&g_gtos_mc_op_run_mode = run_mode;
    g_gtos_mc_op_best_time = time;
}
#endif
