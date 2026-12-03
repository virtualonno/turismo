#if defined(VERSION_US) || defined(VERSION_EU)
#include "choice.h"
#include "memory_card_state.h"

extern struct MemoryCardState g_gtos_mc_op_ctx;
#ifdef VERSION_US
const char k_gtos_mc_prompt_empty_hdr_us[8] = "";
extern char g_gtos_loc_str_mc_slot1_us[];
extern char g_gtos_loc_str_mc_slot2_us[];
extern char g_gtos_loc_str_mc_slot_change_us[];
extern char g_gtos_loc_str_mc_exit_us[];
extern char g_gtos_loc_str_mc_yes_us[];
extern char g_gtos_loc_str_mc_no_us[];
extern char g_gtos_loc_str_mc_slot1_help_us[];
extern char g_gtos_us_mc_slot2_desc_str[];
extern char g_gtos_us_mc_choose_other_slot_str[];
extern char g_gtos_us_mc_format_choice_str[];
extern char g_gtos_us_mc_save_again_choice_str[];
extern char g_gtos_us_mc_cancel_choice_str[];
extern char g_gtos_us_mc_load_choice_str[];
extern char g_gtos_us_mc_load_again_choice_str[];
extern char k_gtmain_eu_mc_overwrite_txt[];
extern char g_gtos_us_mc_try_again_choice_str[];
extern char g_gtos_us_mc_overwrite_choice_str[];
extern char k_gtmain_mc_save_game_label[];
extern char g_gtmain_mc_slot_change_active;
int mc_screen_update(void);
int mc_screen_draw(unsigned int *, int, int, int, int);
int mc_screen_enter_us(void);

void *g_gtos_mc_screen_title_ptr[5] = {
    k_gtmain_mc_save_game_label, (void *)mc_screen_update, (void *)mc_screen_draw, (void *)mc_screen_enter_us, (void *)mc_screen_enter_us
};
int g_gtos_mc_screen_mode_id = 5;
Choice g_gtos_mc_slot_choices_us = { (void *)k_gtos_mc_prompt_empty_hdr_us, { g_gtos_loc_str_mc_slot1_us, g_gtos_loc_str_mc_slot2_us }, 0, 0 };
static char *g_gtos_mc_slot_help_us[2] = { g_gtos_loc_str_mc_slot1_help_us, g_gtos_us_mc_slot2_desc_str };
Choice g_gtos_mc_slot_change_choices_us = { (void *)k_gtos_mc_prompt_empty_hdr_us, { g_gtos_loc_str_mc_slot_change_us, g_gtos_loc_str_mc_exit_us }, 0, 0 };
static char *g_gtos_mc_slot_change_cancel_help_us[2] = { g_gtos_us_mc_choose_other_slot_str, g_gtos_us_mc_cancel_choice_str };
Choice g_gtos_mc_overwrite_choices_us = { (void *)k_gtos_mc_prompt_empty_hdr_us, { g_gtos_loc_str_mc_yes_us, g_gtos_loc_str_mc_slot_change_us }, 0, 0 };
static char *g_gtos_mc_overwrite_help_us[2] = { g_gtos_us_mc_overwrite_choice_str, g_gtos_us_mc_choose_other_slot_str };
static char *g_gtos_mc_slot_change_end_help_us[2] = { g_gtos_us_mc_choose_other_slot_str, g_gtos_us_mc_load_again_choice_str + 95 };
static char *g_gtos_mc_resave_help_us[2] = { g_gtos_us_mc_save_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
static char *g_gtos_mc_load_help_us[2] = { g_gtos_us_mc_load_choice_str, g_gtos_us_mc_choose_other_slot_str };
Choice g_gtos_mc_confirm_yesno_choices_us = { (void *)k_gtos_mc_prompt_empty_hdr_us, { g_gtos_loc_str_mc_yes_us, g_gtos_loc_str_mc_no_us }, 0, 0 };
static char *g_gtos_mc_format_help_us[2] = { g_gtos_us_mc_format_choice_str, g_gtos_us_mc_choose_other_slot_str };
static char *g_gtos_mc_reload_help_us[2] = { g_gtos_us_mc_load_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
static char *g_gtos_mc_retry_help_us[2] = { g_gtos_us_mc_try_again_choice_str, g_gtos_us_mc_choose_other_slot_str };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtos_mc_slot_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtos_mc_slot_change_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtos_mc_overwrite_choices_us\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtos_mc_confirm_yesno_choices_us\n");

void setting_load_list_build_us(char *);
void setting_save_list_build_us(char *);
#define MENU_0 (&g_gtos_mc_slot_choices_us)
#define MSG_0 g_gtos_mc_slot_help_us
#define MENU_1 (&g_gtos_mc_slot_change_choices_us)
#define MSG_1 g_gtos_mc_slot_change_cancel_help_us
#define MENU_2 (&g_gtos_mc_overwrite_choices_us)
#define MSG_2 g_gtos_mc_overwrite_help_us
#define MSG_3 g_gtos_mc_slot_change_end_help_us
#define MSG_4 g_gtos_mc_resave_help_us
#define MSG_5 g_gtos_mc_load_help_us
#define MENU_3 (&g_gtos_mc_confirm_yesno_choices_us)
#define MSG_6 g_gtos_mc_format_help_us
#define MSG_7 g_gtos_mc_reload_help_us
#define MSG_8 g_gtos_mc_retry_help_us
#define FLAG_MC g_gtmain_mc_slot_change_active
#define INIT_LIST_A setting_load_list_build_us
#define INIT_LIST_B setting_save_list_build_us
#else
const char k_gtos_mc_prompt_empty_hdr_eu[8] = "";
extern char k_gtmain_mc_save_game_label[];
int mc_screen_update(void);
int mc_screen_draw(unsigned int *, int, int, int, int);
int mc_screen_enter_us(void);
extern char g_gtos_eu_mc_slot1_choice_str[];
extern char g_gtos_eu_mc_slot2_choice_str[];
extern char g_gtos_eu_mc_change_slot_choice_str[];
extern char g_gtos_eu_mc_exit_choice_str[];
extern char g_gtos_eu_mc_yes_choice_str[];
extern char g_gtos_eu_mc_no_choice_str[];
extern char g_gtos_eu_mc_slot1_desc_str[];
extern char g_gtos_eu_mc_slot2_desc_str[];
extern char g_gtos_eu_mc_choose_other_slot_str[];
extern char g_gtos_eu_mc_format_choice_str[];
extern char g_gtos_eu_mc_save_again_choice_str[];
extern char g_gtos_eu_mc_cancel_choice_str[];
extern char g_gtos_eu_mc_load_choice_str[];
extern char g_gtos_eu_mc_load_again_choice_str[];
extern char g_gtos_eu_mc_complete_choice_str[];
extern char g_gtos_eu_mc_try_again_choice_str[];
extern char g_gtos_eu_mc_overwrite_choice_str[];
extern char g_gtos_mc_dirty_flag_eu;

void *g_gtos_mc_screen_title_ptr[5] = {
    k_gtmain_mc_save_game_label, (void *)mc_screen_update, (void *)mc_screen_draw, (void *)mc_screen_enter_us, (void *)mc_screen_enter_us
};
int g_gtos_mc_screen_mode_id = 5;
Choice g_gtos_mc_slot_choices_eu = { (void *)k_gtos_mc_prompt_empty_hdr_eu, { g_gtos_eu_mc_slot1_choice_str, g_gtos_eu_mc_slot2_choice_str }, 0, 0 };
static char *g_gtos_mc_slot_help_eu[2] = { g_gtos_eu_mc_slot1_desc_str, g_gtos_eu_mc_slot2_desc_str };
Choice g_gtos_mc_slot_change_choices_eu = { (void *)k_gtos_mc_prompt_empty_hdr_eu, { g_gtos_eu_mc_change_slot_choice_str, g_gtos_eu_mc_exit_choice_str }, 0, 0 };
static char *g_gtos_mc_slot_change_cancel_help_eu[2] = { g_gtos_eu_mc_choose_other_slot_str, g_gtos_eu_mc_cancel_choice_str };
Choice g_gtos_mc_overwrite_choices_eu = { (void *)k_gtos_mc_prompt_empty_hdr_eu, { g_gtos_eu_mc_yes_choice_str, g_gtos_eu_mc_change_slot_choice_str }, 0, 0 };
static char *g_gtos_mc_overwrite_help_eu[2] = { g_gtos_eu_mc_overwrite_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static char *g_gtos_mc_slot_change_end_help_eu[2] = { g_gtos_eu_mc_choose_other_slot_str, g_gtos_eu_mc_complete_choice_str };
static char *g_gtos_mc_resave_help_eu[2] = { g_gtos_eu_mc_save_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static char *g_gtos_mc_load_help_eu[2] = { g_gtos_eu_mc_load_choice_str, g_gtos_eu_mc_choose_other_slot_str };
Choice g_gtos_mc_confirm_yesno_choices_eu = { (void *)k_gtos_mc_prompt_empty_hdr_eu, { g_gtos_eu_mc_yes_choice_str, g_gtos_eu_mc_no_choice_str }, 0, 0 };
static char *g_gtos_mc_format_help_eu[2] = { g_gtos_eu_mc_format_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static char *g_gtos_mc_reload_help_eu[2] = { g_gtos_eu_mc_load_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
static char *g_gtos_mc_retry_help_eu[2] = { g_gtos_eu_mc_try_again_choice_str, g_gtos_eu_mc_choose_other_slot_str };
asm("\t.globl\tg_gtmain_mc_dialog_choices_0\ng_gtmain_mc_dialog_choices_0 = g_gtos_mc_slot_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_1\ng_gtmain_mc_dialog_choices_1 = g_gtos_mc_slot_change_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_2\ng_gtmain_mc_dialog_choices_2 = g_gtos_mc_overwrite_choices_eu\n"
    "\t.globl\tg_gtmain_mc_dialog_choices_3\ng_gtmain_mc_dialog_choices_3 = g_gtos_mc_confirm_yesno_choices_eu\n");

void setting_load_list_build_eu(char *);
void setting_save_list_build_eu(char *);
#define MENU_0 (&g_gtos_mc_slot_choices_eu)
#define MSG_0 g_gtos_mc_slot_help_eu
#define MENU_1 (&g_gtos_mc_slot_change_choices_eu)
#define MSG_1 g_gtos_mc_slot_change_cancel_help_eu
#define MENU_2 (&g_gtos_mc_overwrite_choices_eu)
#define MSG_2 g_gtos_mc_overwrite_help_eu
#define MSG_3 g_gtos_mc_slot_change_end_help_eu
#define MSG_4 g_gtos_mc_resave_help_eu
#define MSG_5 g_gtos_mc_load_help_eu
#define MENU_3 (&g_gtos_mc_confirm_yesno_choices_eu)
#define MSG_6 g_gtos_mc_format_help_eu
#define MSG_7 g_gtos_mc_reload_help_eu
#define MSG_8 g_gtos_mc_retry_help_eu
#define FLAG_MC g_gtos_mc_dirty_flag_eu
#define INIT_LIST_A setting_load_list_build_eu
#define INIT_LIST_B setting_save_list_build_eu
#endif

extern unsigned short g_mc_port_state;
void menu_play_sfx(int);
void choice_open_first_gtos(Choice *);
void choice_open_second_gtos(int arg);
void setting_name_open(char *, int);
int replay_list_build(char *, int, int, int, int, int);
void replay_blocks_init(char *, int);
void replay_name_open(void);
int mc_io_poll(void);

enum {
    MC_SCR_WEST_SELECT_SLOT = 0x00,
    MC_SCR_WEST_CHECK_CARD = 0x01,
    MC_SCR_WEST_NO_CARD = 0x02,
    MC_SCR_WEST_CARD_ERROR = 0x03,
    MC_SCR_WEST_NO_SPACE = 0x04,
    MC_SCR_WEST_FORMAT_CONFIRM = 0x05,
    MC_SCR_WEST_UNFORMATTED_LOAD = 0x06,
    MC_SCR_WEST_FORMAT_ERROR = 0x09,
    MC_SCR_WEST_OVERWRITE_CONFIRM = 0x0a,
    MC_SCR_WEST_SAVE_DONE = 0x0d,
    MC_SCR_WEST_SAVE_ERROR = 0x0e,
    MC_SCR_WEST_LOAD_CONFIRM = 0x0f,
    MC_SCR_WEST_LOAD_DONE = 0x13,
    MC_SCR_WEST_LOAD_READ_ERROR = 0x14,
    MC_SCR_WEST_LOAD_DATA_ERROR = 0x15,
    MC_SCR_WEST_NO_FILE = 0x16,
    MC_SCR_WEST_SETTING_READ_ERROR = 0x19,
    MC_SCR_WEST_SETTING_CORRUPT_OVERWRITE = 0x1a,
    MC_SCR_WEST_SETTING_SAVE_LIST = 0x1b,
    MC_SCR_WEST_SETTING_NAME_INPUT = 0x1c,
    MC_SCR_WEST_SETTING_SAVE_DONE = 0x1f,
    MC_SCR_WEST_SETTING_SAVE_ERROR = 0x20,
    MC_SCR_WEST_SETTING_LOAD_LIST = 0x23,
    MC_SCR_WEST_SLOT_INCOMPATIBLE = 0x24,
    MC_SCR_WEST_REPLAY_SELECT_BLOCKS = 0x25,
    MC_SCR_WEST_REPLAY_LIST = 0x26,
    MC_SCR_WEST_REPLAY_NAME_INPUT = 0x27,
    MC_SCR_WEST_REPLAY_WRITE_PREPARE = 0x28,
    MC_SCR_WEST_REPLAY_WRITE_EXEC = 0x29,
    MC_SCR_WEST_REPLAY_DIR_READ_PREPARE = 0x2a,
    MC_SCR_WEST_REPLAY_DIR_READ_EXEC = 0x2b,
    MC_SCR_WEST_REPLAY_CORRUPT_OVERWRITE = 0x2c,
    MC_SCR_WEST_REPLAY_DELETE_PREPARE = 0x2d,
    MC_SCR_WEST_REPLAY_DELETE_EXEC = 0x2e,
    MC_SCR_WEST_REPLAY_SAVE_ERROR = 0x2f,
    MC_SCR_WEST_REPLAY_SAVE_DONE = 0x30,
    MC_SCR_WEST_REPLAY_LOAD_EXEC = 0x32
};

enum {
    MC_PORT_WEST_BUSY = 0,
    MC_PORT_WEST_OK = 1,
    MC_PORT_WEST_ERROR = 2,
    MC_PORT_WEST_NO_CARD = 3,
    MC_PORT_WEST_NEW_CARD = 4,
    MC_PORT_WEST_UNFORMATTED = 5
};

void mc_set_state(int state)
{
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;

    mc->state = state;
    switch (state) {
    case MC_SCR_WEST_SELECT_SLOT:
        choice_open_first_gtos(MENU_0);
        mc->help_msgs = MSG_0;
        break;
    case MC_SCR_WEST_CHECK_CARD:
        mc->wait_cnt = 8;
        mc->status = MC_PORT_WEST_BUSY;
        break;
    case MC_SCR_WEST_NO_SPACE:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
    case MC_SCR_WEST_CARD_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
        break;
    case MC_SCR_WEST_NO_CARD:
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
        break;
    case MC_SCR_WEST_FORMAT_CONFIRM:
        choice_open_second_gtos(MENU_3);
        mc->help_msgs = MSG_6;
        break;
    case MC_SCR_WEST_UNFORMATTED_LOAD:
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
        break;
    case MC_SCR_WEST_FORMAT_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
        break;
    case MC_SCR_WEST_SAVE_DONE:
    case MC_SCR_WEST_SETTING_SAVE_DONE:
    case MC_SCR_WEST_REPLAY_SAVE_DONE:
        FLAG_MC = 1;
        choice_open_second_gtos(MENU_1);
        mc->help_msgs = MSG_3;
        break;
    case MC_SCR_WEST_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_2);
        mc->help_msgs = MSG_4;
        break;
    case MC_SCR_WEST_LOAD_CONFIRM:
        choice_open_second_gtos(MENU_2);
        mc->help_msgs = MSG_5;
        break;
    case MC_SCR_WEST_LOAD_DONE:
        FLAG_MC = 1;
        choice_open_second_gtos(MENU_1);
        mc->help_msgs = MSG_3;
        break;
    case MC_SCR_WEST_LOAD_READ_ERROR:
    case MC_SCR_WEST_LOAD_DATA_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_2);
        mc->help_msgs = MSG_7;
        break;
    case MC_SCR_WEST_NO_FILE:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_1);
        mc->help_msgs = MSG_1;
        break;
    case MC_SCR_WEST_SETTING_LOAD_LIST:
        INIT_LIST_A(mc->buf);
        break;
    case MC_SCR_WEST_SLOT_INCOMPATIBLE:
        choice_open_second_gtos(MENU_1);
        mc->help_msgs = MSG_3;
        break;
    case MC_SCR_WEST_SETTING_SAVE_LIST:
        INIT_LIST_B(mc->buf);
        break;
    case MC_SCR_WEST_SETTING_NAME_INPUT:
        setting_name_open(mc->buf, mc->replay_size_or_slot);
        break;
    case MC_SCR_WEST_SETTING_READ_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_2);
        mc->help_msgs = MSG_8;
        break;
    case MC_SCR_WEST_SETTING_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_2);
        mc->help_msgs = MSG_4;
        break;
    case MC_SCR_WEST_REPLAY_SAVE_ERROR:
        menu_play_sfx(6);
        choice_open_first_gtos(MENU_2);
        mc->help_msgs = MSG_4;
        break;
    case MC_SCR_WEST_REPLAY_SELECT_BLOCKS:
        mc->has_existing_file = 1;
        replay_blocks_init(mc->buf, mc->free_blocks);
        break;
    case MC_SCR_WEST_REPLAY_LIST:
        replay_list_build(
            mc->buf,
            mc->replay_size_or_slot,
            mc->replay_op,
            mc->exec_mode,
            mc->course,
            mc->run_mode);
        break;
    case MC_SCR_WEST_REPLAY_NAME_INPUT:
        replay_name_open();
        break;
    case MC_SCR_WEST_REPLAY_WRITE_PREPARE:
    case MC_SCR_WEST_REPLAY_WRITE_EXEC:
    case MC_SCR_WEST_REPLAY_DIR_READ_PREPARE:
    case MC_SCR_WEST_REPLAY_DIR_READ_EXEC:
    case MC_SCR_WEST_REPLAY_DELETE_PREPARE:
    case MC_SCR_WEST_REPLAY_DELETE_EXEC:
        mc->save_progress = -1;
        break;
    case MC_SCR_WEST_SETTING_CORRUPT_OVERWRITE:
    case MC_SCR_WEST_REPLAY_CORRUPT_OVERWRITE:
        menu_play_sfx(6);
    case MC_SCR_WEST_OVERWRITE_CONFIRM:
        choice_open_second_gtos(MENU_2);
        mc->help_msgs = MSG_2;
        break;
    case MC_SCR_WEST_REPLAY_LOAD_EXEC:
        break;
    }
}

void mc_update_status(void)
{
    int status;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;

    mc_io_poll();
    status = g_mc_port_state;
    switch (status) {
    case MC_PORT_WEST_BUSY: break;
    case MC_PORT_WEST_OK: mc->status = status; break;
    case MC_PORT_WEST_ERROR: mc->status = status; break;
    case MC_PORT_WEST_NO_CARD: mc->status = status; break;
    case MC_PORT_WEST_NEW_CARD: mc->status = status; break;
    case MC_PORT_WEST_UNFORMATTED: mc->status = status; break;
    }
}
#endif
