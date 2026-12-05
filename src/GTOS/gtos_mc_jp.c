/* Memory-card menu screens, state transitions, and prompt handlers. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
#define GTOS_MC_JOINED
#include "gtos_mc_strings_jp.inc"
#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "choice.h"
#include "gt_screen_descriptor.h"
#include "memory_card_state.h"

const char k_gtos_mc_prompt_empty_hdr_jp[8] = "";
#ifndef GTOS_MC_JOINED
extern char k_gtos_mc_jp_str_slot1[];
extern char k_gtos_mc_jp_str_slot2[];
extern char k_gtos_mc_jp_str_slot_change[];
extern char k_gtos_mc_jp_str_exit[];
extern char k_gtos_mc_jp_str_yes[];
extern char k_gtos_mc_jp_str_no[];
extern char k_gtos_mc_jp_str_mc_slot1[];
extern char k_gtos_mc_jp_str_mc_slot2[];
extern char k_gtos_mc_jp_str_select_other_slot[];
extern char k_gtos_mc_jp_str_format_action[];
extern char k_gtos_mc_jp_str_retry_save[];
extern char k_gtos_mc_jp_str_cancel[];
extern char k_gtos_mc_jp_str_load_action[];
extern char k_gtos_mc_jp_str_retry_load[];
extern char k_gtos_mc_jp_str_finish[];
extern char k_gtos_mc_jp_str_retry[];
extern char k_gtos_mc_jp_str_overwrite[];
#endif
extern char k_gtmain_mc_save_game_label[];
extern unsigned short g_mc_port_state;
extern char g_gtmain_mc_slot_change_active;
extern struct MemoryCardState g_gtos_mc_op_ctx;
int mc_screen_update(void);
int mc_screen_draw(unsigned int *ot, int x, int y, int state, int bright);
int mc_screen_enter_us(void);

static struct GTScreenDescriptor s_mc_screen_desc = {
    0x200, k_gtmain_mc_save_game_label, mc_screen_update, mc_screen_draw,
    mc_screen_enter_us, mc_screen_enter_us, 5,
};
Choice g_gtmain_mc_dialog_choices_0 = { (char *)k_gtos_mc_prompt_empty_hdr_jp, { k_gtos_mc_jp_str_slot1, k_gtos_mc_jp_str_slot2 }, 0, 0 };
static char *mc_slot_help[2] = { k_gtos_mc_jp_str_mc_slot1, k_gtos_mc_jp_str_mc_slot2 };
Choice g_gtmain_mc_dialog_choices_1 = { (char *)k_gtos_mc_prompt_empty_hdr_jp, { k_gtos_mc_jp_str_slot_change, k_gtos_mc_jp_str_exit }, 0, 0 };
static char *mc_slot_change_cancel_help[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_cancel };
Choice g_gtmain_mc_dialog_choices_2 = { (char *)k_gtos_mc_prompt_empty_hdr_jp, { k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_slot_change }, 0, 0 };
static char *mc_overwrite_help[2] = { k_gtos_mc_jp_str_overwrite, k_gtos_mc_jp_str_select_other_slot };
static char *mc_slot_change_end_help[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_finish };
static char *mc_resave_help[2] = { k_gtos_mc_jp_str_retry_save, k_gtos_mc_jp_str_select_other_slot };
static char *mc_load_help[2] = { k_gtos_mc_jp_str_load_action, k_gtos_mc_jp_str_select_other_slot };
Choice g_gtmain_mc_choice_yes_no = { (char *)k_gtos_mc_prompt_empty_hdr_jp, { k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_no }, 0, 0 };
static char *mc_format_help[2] = { k_gtos_mc_jp_str_format_action, k_gtos_mc_jp_str_select_other_slot };
static char *mc_reload_help[2] = { k_gtos_mc_jp_str_retry_load, k_gtos_mc_jp_str_select_other_slot };
static char *mc_retry_help[2] = { k_gtos_mc_jp_str_retry, k_gtos_mc_jp_str_select_other_slot };
asm(
    "\t.globl\tg_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = s_mc_screen_desc\n"
    "\t.globl\tg_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = s_mc_screen_desc + 1\n"
    "\t.globl\tg_gtos_mc_screen_title_ptr\ng_gtos_mc_screen_title_ptr = s_mc_screen_desc + 4\n"
    "\t.globl\tg_gtos_mc_screen_mode_id\ng_gtos_mc_screen_mode_id = s_mc_screen_desc + 24\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_0\ng_gtmain_mc_dialog_sel_0 = g_gtmain_mc_dialog_choices_0 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_1\ng_gtmain_mc_dialog_sel_1 = g_gtmain_mc_dialog_choices_1 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_2\ng_gtmain_mc_dialog_sel_2 = g_gtmain_mc_dialog_choices_2 + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_3\ng_gtmain_mc_dialog_sel_3 = g_gtmain_mc_choice_yes_no + 12\n"
);

void menu_play_sfx(int);
void choice_open_first_gtos(Choice *);
void choice_open_second_gtos(Choice *);
void setting_load_list_init(char *);
void setting_save_list_build(char *);
void setting_name_open(char *, int);
int replay_list_build(char *, int, int, int, int, int);
void replay_blocks_init(char *, int);
void replay_name_open(void);
int mc_step(void);

enum {
    MC_SCR_JP_SELECT_SLOT = 0x00,
    MC_SCR_JP_CHECK_CARD = 0x01,
    MC_SCR_JP_NO_CARD = 0x02,
    MC_SCR_JP_CARD_ERROR = 0x03,
    MC_SCR_JP_NO_SPACE = 0x04,
    MC_SCR_JP_FORMAT_CONFIRM = 0x05,
    MC_SCR_JP_UNFORMATTED_LOAD = 0x06,
    MC_SCR_JP_FORMAT_ERROR = 0x09,
    MC_SCR_JP_OVERWRITE_CONFIRM = 0x0a,
    MC_SCR_JP_SAVE_DONE = 0x0d,
    MC_SCR_JP_SAVE_ERROR = 0x0e,
    MC_SCR_JP_LOAD_CONFIRM = 0x0f,
    MC_SCR_JP_LOAD_DONE = 0x13,
    MC_SCR_JP_LOAD_READ_ERROR = 0x14,
    MC_SCR_JP_LOAD_DATA_ERROR = 0x15,
    MC_SCR_JP_NO_FILE = 0x16,
    MC_SCR_JP_SETTING_READ_ERROR = 0x19,
    MC_SCR_JP_SETTING_CORRUPT_OVERWRITE = 0x1a,
    MC_SCR_JP_SETTING_SAVE_LIST = 0x1b,
    MC_SCR_JP_SETTING_NAME_INPUT = 0x1c,
    MC_SCR_JP_SETTING_SAVE_DONE = 0x1f,
    MC_SCR_JP_SETTING_SAVE_ERROR = 0x20,
    MC_SCR_JP_SETTING_LOAD_LIST = 0x23,
    MC_SCR_JP_SLOT_INCOMPATIBLE = 0x24,
    MC_SCR_JP_REPLAY_SELECT_BLOCKS = 0x25,
    MC_SCR_JP_REPLAY_LIST = 0x26,
    MC_SCR_JP_REPLAY_NAME_INPUT = 0x27,
    MC_SCR_JP_REPLAY_WRITE_PREPARE = 0x28,
    MC_SCR_JP_REPLAY_WRITE_EXEC = 0x29,
    MC_SCR_JP_REPLAY_DIR_READ_PREPARE = 0x2a,
    MC_SCR_JP_REPLAY_DIR_READ_EXEC = 0x2b,
    MC_SCR_JP_REPLAY_CORRUPT_OVERWRITE = 0x2c,
    MC_SCR_JP_REPLAY_DELETE_PREPARE = 0x2d,
    MC_SCR_JP_REPLAY_DELETE_EXEC = 0x2e,
    MC_SCR_JP_REPLAY_SAVE_ERROR = 0x2f,
    MC_SCR_JP_REPLAY_SAVE_DONE = 0x30,
    MC_SCR_JP_REPLAY_LOAD_EXEC = 0x32
};

enum {
    MC_PORT_JP_BUSY = 0,
    MC_PORT_JP_OK = 1,
    MC_PORT_JP_ERROR = 2,
    MC_PORT_JP_NO_CARD = 3,
    MC_PORT_JP_NEW_CARD = 4,
    MC_PORT_JP_UNFORMATTED = 5
};

void mc_enter_state(int state)
{
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;

    mc->state = state;
    switch (state) {
    case MC_SCR_JP_SELECT_SLOT:
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_0);
        mc->help_msgs = mc_slot_help;
        break;
    case MC_SCR_JP_CHECK_CARD:
        mc->wait_cnt = 8;
        mc->status = MC_PORT_JP_BUSY;
        break;
    case MC_SCR_JP_NO_SPACE:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
    case MC_SCR_JP_CARD_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
        break;
    case MC_SCR_JP_NO_CARD:
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
        break;
    case MC_SCR_JP_FORMAT_CONFIRM:
        choice_open_second_gtos(&g_gtmain_mc_choice_yes_no);
        mc->help_msgs = mc_format_help;
        break;
    case MC_SCR_JP_UNFORMATTED_LOAD:
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
        break;
    case MC_SCR_JP_FORMAT_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
        break;
    case MC_SCR_JP_SAVE_DONE:
    case MC_SCR_JP_SETTING_SAVE_DONE:
    case MC_SCR_JP_REPLAY_SAVE_DONE:
        g_gtmain_mc_slot_change_active = 1;
        choice_open_second_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_end_help;
        break;
    case MC_SCR_JP_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_resave_help;
        break;
    case MC_SCR_JP_LOAD_CONFIRM:
        choice_open_second_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_load_help;
        break;
    case MC_SCR_JP_LOAD_DONE:
        g_gtmain_mc_slot_change_active = 1;
        choice_open_second_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_end_help;
        break;
    case MC_SCR_JP_LOAD_READ_ERROR:
    case MC_SCR_JP_LOAD_DATA_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_reload_help;
        break;
    case MC_SCR_JP_NO_FILE:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_cancel_help;
        break;
    case MC_SCR_JP_SETTING_LOAD_LIST:
        setting_load_list_init(mc->buf);
        break;
    case MC_SCR_JP_SLOT_INCOMPATIBLE:
        choice_open_second_gtos(&g_gtmain_mc_dialog_choices_1);
        mc->help_msgs = mc_slot_change_end_help;
        break;
    case MC_SCR_JP_SETTING_SAVE_LIST:
        setting_save_list_build(mc->buf);
        break;
    case MC_SCR_JP_SETTING_NAME_INPUT:
        setting_name_open(mc->buf, mc->replay_size_or_slot);
        break;
    case MC_SCR_JP_SETTING_READ_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_retry_help;
        break;
    case MC_SCR_JP_SETTING_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_resave_help;
        break;
    case MC_SCR_JP_REPLAY_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_resave_help;
        break;
    case MC_SCR_JP_REPLAY_SELECT_BLOCKS:
        mc->has_existing_file = 1;
        replay_blocks_init(mc->buf, mc->free_blocks);
        break;
    case MC_SCR_JP_REPLAY_LIST:
        replay_list_build(
            mc->buf,
            mc->replay_size_or_slot,
            mc->replay_op,
            mc->exec_mode,
            mc->course,
            mc->run_mode);
        break;
    case MC_SCR_JP_REPLAY_NAME_INPUT:
        replay_name_open();
        break;
    case MC_SCR_JP_REPLAY_WRITE_PREPARE:
    case MC_SCR_JP_REPLAY_WRITE_EXEC:
    case MC_SCR_JP_REPLAY_DIR_READ_PREPARE:
    case MC_SCR_JP_REPLAY_DIR_READ_EXEC:
    case MC_SCR_JP_REPLAY_DELETE_PREPARE:
    case MC_SCR_JP_REPLAY_DELETE_EXEC:
        mc->save_progress = -1;
        break;
    case MC_SCR_JP_SETTING_CORRUPT_OVERWRITE:
    case MC_SCR_JP_REPLAY_CORRUPT_OVERWRITE:
        menu_play_sfx(6);
    case MC_SCR_JP_OVERWRITE_CONFIRM:
        choice_open_second_gtos(&g_gtmain_mc_dialog_choices_2);
        mc->help_msgs = mc_overwrite_help;
        break;
    case MC_SCR_JP_REPLAY_LOAD_EXEC:
        break;
    }
}

void mc_update_status(void)
{
    int status;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;

    mc_step();
    status = g_mc_port_state;
    switch (status) {
    case MC_PORT_JP_BUSY: break;
    case MC_PORT_JP_OK: mc->status = status; break;
    case MC_PORT_JP_ERROR: mc->status = status; break;
    case MC_PORT_JP_NO_CARD: mc->status = status; break;
    case MC_PORT_JP_NEW_CARD: mc->status = status; break;
    case MC_PORT_JP_UNFORMATTED: mc->status = status; break;
    }
}
#endif

#include "prompt_answer.c"
#include "mc_screen.c"
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "mc_file_setup.inc"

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
extern char g_gtmain_mc_replay_submode;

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
    g_gtmain_mc_replay_submode = MC_REPLAY_OP_LOAD;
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
#endif
