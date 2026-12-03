#include "choice.h"
#include "gt_screen_descriptor.h"
#include "memory_card_state.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gtmain_mc_save_game_label[];
int mc_screen_update(void);
int mc_screen_draw(unsigned int *ot, int x, int y, int state, int bright);
int mc_screen_enter_us(void);
struct GTScreenDescriptor memcard_screen = {
    0x200, k_gtmain_mc_save_game_label, mc_screen_update, mc_screen_draw, mc_screen_enter_us, mc_screen_enter_us, 5,
};
asm("\t.globl g_gtos_memcard_screen_desc\ng_gtos_memcard_screen_desc = memcard_screen\n"
    "\t.globl g_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = memcard_screen\n"
    "\t.globl g_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = memcard_screen + 1\n"
    "\t.globl g_gtos_mc_screen_title_ptr\ng_gtos_mc_screen_title_ptr = memcard_screen + 4\n"
    "\t.globl g_gtos_mc_screen_mode_id\ng_gtos_mc_screen_mode_id = memcard_screen + 24\n");
#endif

#if defined(VERSION_US)
extern const char k_gtmain_us_mc_dialog_empty_hdr[];
extern char g_gtmain_us_mc_opt_slot_1[];
extern char g_gtmain_us_mc_opt_slot_2[];
extern char g_gtmain_us_mc_opt_change_slot[];
extern char g_gtmain_us_mc_opt_exit[];
extern char g_gtmain_us_mc_opt_yes[];
extern char g_gtmain_us_mc_opt_no[];
extern char g_gtmain_us_mc_prompt_slot_1[];
extern char g_gtmain_us_mc_prompt_slot_2[];
extern char g_gtmain_us_mc_str_choose_other_slot[];
extern char g_gtmain_us_mc_str_format[];
extern char g_gtmain_us_mc_str_save_again[];
extern char g_gtmain_us_mc_str_cancel[];
extern char g_gtmain_us_mc_str_load[];
extern char g_gtmain_us_mc_str_load_again[];
extern char g_gtmain_us_mc_str_complete[];
extern char g_gtmain_us_mc_str_try_again[];
extern char g_gtmain_us_mc_str_overwrite[];
Choice g_gtmain_us_memcard_opt_slot = { (char *)k_gtmain_us_mc_dialog_empty_hdr, { g_gtmain_us_mc_opt_slot_1, g_gtmain_us_mc_opt_slot_2 }, 0, 0 };
char *g_gtmain_us_memcard_prompt_slot[2] = { g_gtmain_us_mc_prompt_slot_1, g_gtmain_us_mc_prompt_slot_2 };
Choice g_gtmain_us_memcard_opt_retry = { (char *)k_gtmain_us_mc_dialog_empty_hdr, { g_gtmain_us_mc_opt_change_slot, g_gtmain_us_mc_opt_exit }, 0, 0 };
char *g_gtmain_us_memcard_prompt_error[2] = { g_gtmain_us_mc_str_choose_other_slot, g_gtmain_us_mc_str_cancel };
Choice g_gtmain_us_memcard_opt_confirm = { (char *)k_gtmain_us_mc_dialog_empty_hdr, { g_gtmain_us_mc_opt_yes, g_gtmain_us_mc_opt_change_slot }, 0, 0 };
char *g_gtmain_us_memcard_prompt_delete[2] = { g_gtmain_us_mc_str_overwrite, g_gtmain_us_mc_str_choose_other_slot };
char *g_gtmain_us_memcard_prompt_done[2] = { g_gtmain_us_mc_str_choose_other_slot, g_gtmain_us_mc_str_complete };
char *g_gtmain_us_memcard_prompt_io_fail[2] = { g_gtmain_us_mc_str_save_again, g_gtmain_us_mc_str_choose_other_slot };
char *g_gtmain_us_memcard_prompt_overwrite[2] = { g_gtmain_us_mc_str_load, g_gtmain_us_mc_str_choose_other_slot };
Choice g_gtmain_us_memcard_opt_format = { (char *)k_gtmain_us_mc_dialog_empty_hdr, { g_gtmain_us_mc_opt_yes, g_gtmain_us_mc_opt_no }, 0, 0 };
char *g_gtmain_us_memcard_prompt_format[2] = { g_gtmain_us_mc_str_format, g_gtmain_us_mc_str_choose_other_slot };
char *g_gtmain_us_memcard_prompt_no_space[2] = { g_gtmain_us_mc_str_load_again, g_gtmain_us_mc_str_choose_other_slot };
char *g_gtmain_us_memcard_prompt_mismatch[2] = { g_gtmain_us_mc_str_try_again, g_gtmain_us_mc_str_choose_other_slot };
#define MC_OPT_0 (&g_gtmain_us_memcard_opt_slot)
#define MC_MSG_0 g_gtmain_us_memcard_prompt_slot
#define MC_OPT_1 (&g_gtmain_us_memcard_opt_retry)
#define MC_MSG_1 g_gtmain_us_memcard_prompt_error
#define MC_OPT_2 (&g_gtmain_us_memcard_opt_confirm)
#define MC_MSG_2 g_gtmain_us_memcard_prompt_delete
#define MC_MSG_3 g_gtmain_us_memcard_prompt_done
#define MC_MSG_4 g_gtmain_us_memcard_prompt_io_fail
#define MC_MSG_5 g_gtmain_us_memcard_prompt_overwrite
#define MC_OPT_3 (&g_gtmain_us_memcard_opt_format)
#define MC_MSG_6 g_gtmain_us_memcard_prompt_format
#define MC_MSG_7 g_gtmain_us_memcard_prompt_no_space
#define MC_MSG_8 g_gtmain_us_memcard_prompt_mismatch
#elif defined(VERSION_EU)
extern const char k_gtmain_eu_mc_dialog_empty_hdr[];
extern char g_gtmain_eu_mc_opt0_choice_a[];
extern char g_gtmain_eu_mc_opt0_choice_b[];
extern char g_gtmain_eu_mc_opt1_choice_a[];
extern char g_gtmain_eu_mc_opt1_choice_b[];
extern char g_gtmain_eu_mc_opt2_choice_a[];
extern char g_gtmain_eu_mc_opt3_choice_b[];
extern char g_gtmain_eu_mc_prompt0_line_a[];
extern char g_gtmain_eu_mc_prompt0_line_b[];
extern char g_gtmain_eu_mc_str_choose_other_slot[];
extern char g_gtmain_eu_mc_str_format[];
extern char g_gtmain_eu_mc_str_save_again[];
extern char g_gtmain_eu_mc_str_cancel[];
extern char g_gtmain_eu_mc_str_load[];
extern char g_gtmain_eu_mc_str_load_again[];
extern char g_gtmain_eu_mc_str_complete[];
extern char g_gtmain_eu_mc_str_try_again[];
extern char g_gtmain_eu_mc_str_overwrite[];
Choice g_gtmain_eu_memcard_opt_slot = { (char *)k_gtmain_eu_mc_dialog_empty_hdr, { g_gtmain_eu_mc_opt0_choice_a, g_gtmain_eu_mc_opt0_choice_b }, 0, 0 };
char *g_gtmain_eu_memcard_prompt_slot[2] = { g_gtmain_eu_mc_prompt0_line_a, g_gtmain_eu_mc_prompt0_line_b };
Choice g_gtmain_eu_memcard_opt_retry = { (char *)k_gtmain_eu_mc_dialog_empty_hdr, { g_gtmain_eu_mc_opt1_choice_a, g_gtmain_eu_mc_opt1_choice_b }, 0, 0 };
char *g_gtmain_eu_memcard_prompt_error[2] = { g_gtmain_eu_mc_str_choose_other_slot, g_gtmain_eu_mc_str_cancel };
Choice g_gtmain_eu_memcard_opt_confirm = { (char *)k_gtmain_eu_mc_dialog_empty_hdr, { g_gtmain_eu_mc_opt2_choice_a, g_gtmain_eu_mc_opt1_choice_a }, 0, 0 };
char *g_gtmain_eu_memcard_prompt_delete[2] = { g_gtmain_eu_mc_str_overwrite, g_gtmain_eu_mc_str_choose_other_slot };
char *g_gtmain_eu_memcard_prompt_done[2] = { g_gtmain_eu_mc_str_choose_other_slot, g_gtmain_eu_mc_str_complete };
char *g_gtmain_eu_mc_save_retry_choices[2] = { g_gtmain_eu_mc_str_save_again, g_gtmain_eu_mc_str_choose_other_slot };
char *g_gtmain_eu_memcard_prompt_overwrite[2] = { g_gtmain_eu_mc_str_load, g_gtmain_eu_mc_str_choose_other_slot };
Choice g_gtmain_eu_memcard_opt_format = { (char *)k_gtmain_eu_mc_dialog_empty_hdr, { g_gtmain_eu_mc_opt2_choice_a, g_gtmain_eu_mc_opt3_choice_b }, 0, 0 };
char *g_gtmain_eu_memcard_prompt_format[2] = { g_gtmain_eu_mc_str_format, g_gtmain_eu_mc_str_choose_other_slot };
char *g_gtmain_eu_memcard_prompt_no_space[2] = { g_gtmain_eu_mc_str_load_again, g_gtmain_eu_mc_str_choose_other_slot };
char *g_gtmain_eu_memcard_prompt_mismatch[2] = { g_gtmain_eu_mc_str_try_again, g_gtmain_eu_mc_str_choose_other_slot };
#define MC_OPT_0 (&g_gtmain_eu_memcard_opt_slot)
#define MC_MSG_0 g_gtmain_eu_memcard_prompt_slot
#define MC_OPT_1 (&g_gtmain_eu_memcard_opt_retry)
#define MC_MSG_1 g_gtmain_eu_memcard_prompt_error
#define MC_OPT_2 (&g_gtmain_eu_memcard_opt_confirm)
#define MC_MSG_2 g_gtmain_eu_memcard_prompt_delete
#define MC_MSG_3 g_gtmain_eu_memcard_prompt_done
#define MC_MSG_4 g_gtmain_eu_mc_save_retry_choices
#define MC_MSG_5 g_gtmain_eu_memcard_prompt_overwrite
#define MC_OPT_3 (&g_gtmain_eu_memcard_opt_format)
#define MC_MSG_6 g_gtmain_eu_memcard_prompt_format
#define MC_MSG_7 g_gtmain_eu_memcard_prompt_no_space
#define MC_MSG_8 g_gtmain_eu_memcard_prompt_mismatch
#else
const char k_gtmain_mc_dialog_empty_hdr[8] = "";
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
Choice g_gtmain_mc_choice_slot_select = { (char *)k_gtmain_mc_dialog_empty_hdr, { k_gtos_mc_jp_str_slot1, k_gtos_mc_jp_str_slot2 }, 0, 0 };
char *k_gtmain_mc_help_slot_select[2] = { k_gtos_mc_jp_str_mc_slot1, k_gtos_mc_jp_str_mc_slot2 };
Choice g_gtmain_mc_choice_slot_change_exit = { (char *)k_gtmain_mc_dialog_empty_hdr, { k_gtos_mc_jp_str_slot_change, k_gtos_mc_jp_str_exit }, 0, 0 };
char *k_gtmain_mc_help_slot_change_abort[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_cancel };
Choice g_gtmain_mc_choice_yes_slot_change = { (char *)k_gtmain_mc_dialog_empty_hdr, { k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_slot_change }, 0, 0 };
char *k_gtmain_mc_help_overwrite_or_slot[2] = { k_gtos_mc_jp_str_overwrite, k_gtos_mc_jp_str_select_other_slot };
char *k_gtmain_mc_help_slot_or_finish[2] = { k_gtos_mc_jp_str_select_other_slot, k_gtos_mc_jp_str_finish };
char *k_gtmain_mc_help_retry_save_or_slot[2] = { k_gtos_mc_jp_str_retry_save, k_gtos_mc_jp_str_select_other_slot };
char *k_gtmain_mc_help_load_or_slot[2] = { k_gtos_mc_jp_str_load_action, k_gtos_mc_jp_str_select_other_slot };
Choice g_gtmain_mc_choice_yes_no = { (char *)k_gtmain_mc_dialog_empty_hdr, { k_gtos_mc_jp_str_yes, k_gtos_mc_jp_str_no }, 0, 0 };
char *k_gtmain_mc_help_format_or_slot[2] = { k_gtos_mc_jp_str_format_action, k_gtos_mc_jp_str_select_other_slot };
char *k_gtmain_mc_help_retry_load_or_slot[2] = { k_gtos_mc_jp_str_retry_load, k_gtos_mc_jp_str_select_other_slot };
char *k_gtmain_mc_help_retry_or_slot[2] = { k_gtos_mc_jp_str_retry, k_gtos_mc_jp_str_select_other_slot };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_mc_choice_slot_select\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_0\ng_gtmain_mc_dialog_sel_0 = g_gtmain_mc_choice_slot_select + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_mc_choice_slot_change_exit\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_1\ng_gtmain_mc_dialog_sel_1 = g_gtmain_mc_choice_slot_change_exit + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_mc_choice_yes_slot_change\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_2\ng_gtmain_mc_dialog_sel_2 = g_gtmain_mc_choice_yes_slot_change + 12\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_mc_choice_yes_no\n"
    "\t.globl\tg_gtmain_mc_dialog_sel_3\ng_gtmain_mc_dialog_sel_3 = g_gtmain_mc_choice_yes_no + 12\n");
#define MC_OPT_0 (&g_gtmain_mc_choice_slot_select)
#define MC_MSG_0 k_gtmain_mc_help_slot_select
#define MC_OPT_1 (&g_gtmain_mc_choice_slot_change_exit)
#define MC_MSG_1 k_gtmain_mc_help_slot_change_abort
#define MC_OPT_2 (&g_gtmain_mc_choice_yes_slot_change)
#define MC_MSG_2 k_gtmain_mc_help_overwrite_or_slot
#define MC_MSG_3 k_gtmain_mc_help_slot_or_finish
#define MC_MSG_4 k_gtmain_mc_help_retry_save_or_slot
#define MC_MSG_5 k_gtmain_mc_help_load_or_slot
#define MC_OPT_3 (&g_gtmain_mc_choice_yes_no)
#define MC_MSG_6 k_gtmain_mc_help_format_or_slot
#define MC_MSG_7 k_gtmain_mc_help_retry_load_or_slot
#define MC_MSG_8 k_gtmain_mc_help_retry_or_slot
#endif

extern unsigned short g_gtmain_mc_last_status;

void menu_play_sfx_gtmain(int);
void mc_setting_name_init(char *, int);
int mc_build_replay_list();
void mc_init_replay_blocks(char *, int);
void mc_replay_name_init(void);
int mc_step(void);

enum {
    MC_FSM_SELECT_SLOT = 0,
    MC_FSM_WAIT_CHECK = 1,
    MC_FSM_NO_CARD = 2,
    MC_FSM_CARD_IO_ERROR = 3,
    MC_FSM_CARD_READ_ERROR = 4,
    MC_FSM_CONFIRM_FORMAT = 5,
    MC_FSM_NO_DATA = 6,
    MC_FSM_NO_FREE_BLOCKS = 9,
    MC_FSM_CONFIRM_OVERWRITE = 0xa,
    MC_FSM_SAVE_COMPLETE = 0xd,
    MC_FSM_SAVE_FAILED = 0xe,
    MC_FSM_CONFIRM_LOAD = 0xf,
    MC_FSM_LOAD_COMPLETE = 0x13,
    MC_FSM_LOAD_FAILED = 0x14,
    MC_FSM_DATA_CORRUPT = 0x15,
    MC_FSM_FORMAT_FAILED = 0x16,
    MC_FSM_WRONG_DATA_TYPE = 0x19,
    MC_FSM_CONFIRM_DELETE = 0x1a,
    MC_FSM_SETTING_SAVE_LIST = 0x1b,
    MC_FSM_SETTING_NAME_ENTRY = 0x1c,
    MC_FSM_SETTING_SAVE_DONE = 0x1f,
    MC_FSM_SETTING_SAVE_FAILED = 0x20,
    MC_FSM_SETTING_LOAD_LIST = 0x23,
    MC_FSM_SETTING_LOAD_DONE = 0x24,
    MC_FSM_REPLAY_BLOCKS_INIT = 0x25,
    MC_FSM_REPLAY_LIST_BUILD = 0x26,
    MC_FSM_REPLAY_NAME_ENTRY = 0x27,
    MC_FSM_WRITE_GAME = 0x28,
    MC_FSM_READ_GAME = 0x29,
    MC_FSM_WRITE_REPLAY = 0x2a,
    MC_FSM_READ_REPLAY = 0x2b,
    MC_FSM_CONFIRM_REPLAY_OVERWRITE = 0x2c,
    MC_FSM_WRITE_SETTING = 0x2d,
    MC_FSM_READ_SETTING = 0x2e,
    MC_FSM_REPLAY_SAVE_FAILED = 0x2f,
    MC_FSM_REPLAY_SAVE_DONE = 0x30,
    MC_FSM_EXIT = 0x32
};

enum {
    MC_POLL_BUSY = 0,
    MC_POLL_OK = 1,
    MC_POLL_NO_CARD = 2,
    MC_POLL_UNFORMATTED = 3,
    MC_POLL_ERROR = 4,
    MC_POLL_NEW_CARD = 5
};

void mc_enter_state(int state)
{
    struct MemoryCardState *mc = (struct MemoryCardState *)g_gtmain_mc_screen_state;

    mc->state = state;
    switch (state) {
    case MC_FSM_SELECT_SLOT:
        choice_open_first(MC_OPT_0);
        mc->help_msgs = MC_MSG_0;
        break;
    case MC_FSM_WAIT_CHECK:
        mc->wait_cnt = 8;
        mc->status = MC_POLL_BUSY;
        break;
    case MC_FSM_CARD_READ_ERROR:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
    case MC_FSM_CARD_IO_ERROR:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
        break;
    case MC_FSM_NO_CARD:
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
        break;
    case MC_FSM_CONFIRM_FORMAT:
        choice_open_second(MC_OPT_3);
        mc->help_msgs = MC_MSG_6;
        break;
    case MC_FSM_NO_DATA:
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
        break;
    case MC_FSM_NO_FREE_BLOCKS:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
        break;
    case MC_FSM_SAVE_COMPLETE:
    case MC_FSM_SETTING_SAVE_DONE:
    case MC_FSM_REPLAY_SAVE_DONE:
        *(char *)&g_gtmain_mc_prompt_active_flag = 1;
        choice_open_second(MC_OPT_1);
        mc->help_msgs = MC_MSG_3;
        break;
    case MC_FSM_SAVE_FAILED:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_2);
        mc->help_msgs = MC_MSG_4;
        break;
    case MC_FSM_CONFIRM_LOAD:
        choice_open_second(MC_OPT_2);
        mc->help_msgs = MC_MSG_5;
        break;
    case MC_FSM_LOAD_COMPLETE:
        *(char *)&g_gtmain_mc_prompt_active_flag = 1;
        choice_open_second(MC_OPT_1);
        mc->help_msgs = MC_MSG_3;
        break;
    case MC_FSM_LOAD_FAILED:
    case MC_FSM_DATA_CORRUPT:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_2);
        mc->help_msgs = MC_MSG_7;
        break;
    case MC_FSM_FORMAT_FAILED:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_1);
        mc->help_msgs = MC_MSG_1;
        break;
    case MC_FSM_SETTING_LOAD_LIST:
        mc_setting_load_list_build(mc->buf);
        break;
    case MC_FSM_SETTING_LOAD_DONE:
        choice_open_second(MC_OPT_1);
        mc->help_msgs = MC_MSG_3;
        break;
    case MC_FSM_SETTING_SAVE_LIST:
        mc_setting_save_list_build(mc->buf);
        break;
    case MC_FSM_SETTING_NAME_ENTRY:
        mc_setting_name_init(mc->buf, mc->replay_size_or_slot);
        break;
    case MC_FSM_WRONG_DATA_TYPE:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_2);
        mc->help_msgs = MC_MSG_8;
        break;
    case MC_FSM_SETTING_SAVE_FAILED:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_2);
        mc->help_msgs = MC_MSG_4;
        break;
    case MC_FSM_REPLAY_SAVE_FAILED:
        menu_play_sfx_gtmain(6);
        choice_open_first(MC_OPT_2);
        mc->help_msgs = MC_MSG_4;
        break;
    case MC_FSM_REPLAY_BLOCKS_INIT:
        mc->has_existing_file = 1;
        mc_init_replay_blocks(mc->buf, mc->free_blocks);
        break;
    case MC_FSM_REPLAY_LIST_BUILD:
        mc_build_replay_list(
            mc->buf,
            mc->replay_size_or_slot,
            mc->replay_op,
            mc->exec_mode,
            mc->course,
            mc->run_mode);
        break;
    case MC_FSM_REPLAY_NAME_ENTRY:
        mc_replay_name_init();
        break;
    case MC_FSM_WRITE_GAME:
    case MC_FSM_READ_GAME:
    case MC_FSM_WRITE_REPLAY:
    case MC_FSM_READ_REPLAY:
    case MC_FSM_WRITE_SETTING:
    case MC_FSM_READ_SETTING:
        mc->save_progress = -1;
        break;
    case MC_FSM_CONFIRM_DELETE:
    case MC_FSM_CONFIRM_REPLAY_OVERWRITE:
        menu_play_sfx_gtmain(6);
    case MC_FSM_CONFIRM_OVERWRITE:
        choice_open_second(MC_OPT_2);
        mc->help_msgs = MC_MSG_2;
        break;
    case MC_FSM_EXIT:
        break;
    }
}

static void mc_poll_status(void)
{
    int status;
    struct MemoryCardState *state = (struct MemoryCardState *)g_gtmain_mc_screen_state;

    mc_step();
    status = g_gtmain_mc_last_status;
    switch (status) {
    case MC_POLL_BUSY: break;
    case MC_POLL_OK: state->status = status; break;
    case MC_POLL_NO_CARD: state->status = status; break;
    case MC_POLL_UNFORMATTED: state->status = status; break;
    case MC_POLL_ERROR: state->status = status; break;
    case MC_POLL_NEW_CARD: state->status = status; break;
    }
}
asm("\t.globl\tmc_set_state\nmc_set_state = mc_enter_state\n");
asm("\t.globl\tmc_update_status\nmc_update_status = mc_poll_status\n");

#ifdef VERSION_US
asm("\t.globl g_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_us_memcard_opt_slot\n"
    "\t.globl g_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_us_memcard_opt_retry\n"
    "\t.globl g_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_us_memcard_opt_confirm\n"
    "\t.globl g_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_us_memcard_opt_format\n");
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtmain_eu_memcard_opt_slot\n"
    "\t.globl g_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtmain_eu_memcard_opt_retry\n"
    "\t.globl g_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtmain_eu_memcard_opt_confirm\n"
    "\t.globl g_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtmain_eu_memcard_opt_format\n");
#endif
