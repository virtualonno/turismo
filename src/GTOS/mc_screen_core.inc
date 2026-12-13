#include "menu_sfx.h"
/* The memory-card screen: the save, load and replay-directory state machine run each frame,
   its drawing and its entry for the chosen file category. */
#include <stdio.h>

#include "choice.h"
#include "replay_file.h"
#include "gt_screen_descriptor.h"
#include "mc_screen_enums.h"
#include "memory_card_state.h"
#include "mc_screen_state.h"
#include "menu_context.h"
#include "menu_pulse.h"
#include "screen_rect.h"
#include "gt_crt.h"

typedef struct McDirFrame McDirFrame;
struct DIRENTRY;
struct MenuInput;
struct SettingData;

typedef struct {
    unsigned char packet_pool[0x10000];
    short save_magic;
    unsigned char save_icon_flag;
    unsigned char save_blocks;
} McGpuPool1WithSave;

extern char k_gtmain_mc_delete_setting_title[];
extern char k_gtmain_mc_save_setting_title[];
extern char k_gtmain_mc_load_setting_title[];
#ifdef VERSION_US
#define replay_load_list_input replay_load_list_input
#define mc_replay_rename_input mc_replay_rename_input
#define setting_load_list_input setting_load_list_input
#define MC_DRAW_27 setting_save_list_draw_us
#define MC_DRAW_28 setting_name_draw_us
#define MC_DRAW_35 mc_setting_list_draw_us
#elif defined(VERSION_EU)
#define replay_load_list_input replay_load_list_input
#define mc_replay_rename_input mc_replay_rename_input
#define mc_replay_save_input mc_replay_save_input
#define setting_load_list_input setting_load_list_input
#define MC_DRAW_27 setting_save_list_draw_us
#define MC_DRAW_28 setting_name_draw_eu
#define MC_DRAW_35 mc_setting_list_draw_eu
#endif

int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void mc_call_draw_callback(void (*draw)(int, int, int, int), int ot, int x, int y, int shade);
void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade, int highlight, int from_left, int below);
void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_usage);
void mc_edit_field_draw(int ot, int x, int y, int state, int shade);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);

#if defined(VERSION_US) || defined(VERSION_EU)
#define MC_STR(off) (k_gtos_mc_title_save_replay_jp + (off))
extern char k_gtos_mc_title_save_replay_jp[];
extern char k_gtmain_mc_delete_replay_title[];
extern char k_gtmain_mc_edit_replay_title[];
extern char k_gtos_mc_title_load_replay_jp[];
extern char k_gtos_mc_title_load_ghost_jp[];
void apply_volume(void);
void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
int kanji_string_width(unsigned char *text);
void mc_draw_notice(int ot, int x, int y, int text, int fade);
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second, int fade);
void MC_DRAW_27(struct SettingData *file, int ot, int x, int y, int state, int bright);
void MC_DRAW_28(int ot, int x, int y, int state, int shade);
void MC_DRAW_35(int ot, int x, int y, int state, int brightness);
void mc_draw_replay_blocks(int ot, int x, int y, int fb_y, int fade);
#else
#ifndef GTOS_MC_JOINED
#include "gtos_mc_strings_jp.inc"
#endif
#ifdef GTMAIN_EXTERNAL_MC_STRINGS
asm("\t.extern\tk_gtmain_mc_delete_replay_title, 16\n"
    "\t.extern\tk_gtmain_mc_edit_replay_title, 20\n"
    "\t.extern\tk_gtos_mc_title_load_replay_jp, 12\n"
    "\t.extern\tk_gtos_mc_title_load_ghost_jp, 12\n"
    "\t.extern\tk_gtos_mc_jp_str_card2, 20\n");
#endif
void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
int kanji_string_width(unsigned char *text);
void mc_draw_notice(void *ot, int x, int y, unsigned char *text);
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second);
void setting_load_list_draw(int ot, int x, int y, int state, int bright);
void setting_save_list_draw_us(struct SettingData *file, int ot, int x, int y, int state, int bright);
void mc_replay_blocks_draw(int ot, int x, int y, int screen_state, int fade);
void replay_name_draw(int ot, int x, int y, int state, int shade);
#endif
extern char g_gtos_mc_screen_flags_hi;
extern Choice g_gtmain_mc_dialog_choices_0;
extern Choice g_gtmain_mc_dialog_choices_1;
extern Choice g_gtmain_mc_dialog_choices_2;
extern Choice g_gtmain_mc_choice_yes_no;
extern char g_gtmain_mc_file_category;
extern char g_gtmain_mc_load_mode_flag;
extern char g_gtmain_mc_replay_submode;

int game_data_unpack(int);
void replay_header_set_edc(ReplayFileHeader *header);
int replay_header_verify_edc(ReplayFileHeader *header);
int menu_stack_push(struct GTScreenDescriptor *screen);
void menu_set_fade_speed(int);
void kanji_enable(void);
void mc_clear_save_buffer(void);
void mc_init_save_header(void);
void mc_disable_cancel(void);
void mc_enable_cancel(void);
int mc_choice_input(unsigned short *pad, Choice *choice);
void mc_enter_state(int);
void mc_update_status(void);
int mc_handle_prompt_answer(int answer, int cancel_state, int cancel_sound, int first_state, int first_sound, int second_state, int second_sound);
void setting_store_slot(struct SettingData *settings, int slot);
int setting_slot_valid(int item);
int setting_load_slot(struct SettingData *settings, int index);
void setting_update_edc(struct SettingData *settings);
int setting_verify_edc(struct SettingData *);
int setting_load_list_input(struct MenuInput *input);
int setting_save_list_input(char *buffer, unsigned short *pad);
int setting_name_input(int buttons);
int load_replay(int file, int index, int as_ghost);
int mc_select_replay_blocks(PadState *pad);
int mc_replay_save_input(unsigned short *input, int replay_buf, int replay_size);
void replay_list_clear_dirty(void);
int mc_replay_delete_input(int input, int replay_buf);
int mc_replay_rename_input(int input, void *unused_buf);
int replay_load_list_input(void *input, void *unused_dir);
int mc_replay_load_input(int input, void *unused_buf);
void mc_select_port(int);
int mc_step(void);
int mc_list_files(struct DIRENTRY *entries);
int mc_read_frames(int port, char *name, void *buf, int frame, int count);
int mc_delete_file(int slot, int name);
int mc_read_dir_frames(char *dst);
int mc_write_blocks(int, char *, void *, int);
int mc_resolve_sector(McDirFrame *dir, char *name, int sector);
int mc_write_raw_sector(int block, int buf);
int mc_write_frames(int port, char *name, void *buf, int frame, int count);
int mc_read_sector(int, int);
int mc_read_blocks(int, const char *, void *, int);
int mc_format_card(int);

static inline void mc_set_setting_title(struct GTScreenDescriptor *desc, int deleting)
{
    struct GTScreenDescriptor *screen = desc;
    char **title = &screen->title;

    if (deleting) {
        *title = k_gtmain_mc_delete_setting_title;
    } else {
#ifdef VERSION_WEST
        *title = k_gtmain_mc_delete_setting_title + 23;
#else
        *title = k_gtmain_mc_save_setting_title;
#endif
    }
}

int mc_screen_update(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;
    int expected;
    int r;
    int i;
    int st;

    if (menu->active[0] == 0) {
        return 0;
    }

    kanji_enable();
    mc_enable_cancel();

    switch (mc->state) {
    case MC_STATE_SELECT_SLOT:
        r = mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_0);
        if (r == MC_SEL_CANCEL) {
            menu_play_sfx(MENU_SFX_BACK);
            break;
        }
        if (r == MC_SEL_NONE) {
            return 0;
        }
        menu_play_sfx(MENU_SFX_CONFIRM);
        mc_enter_state(MC_STATE_CHECK_CARD);
        if (r == MC_SEL_SLOT_0) {
            mc->port = 0;
        } else {
            mc->port = 4;
        }
        mc_select_port(mc->port);
        mc_step();
        goto stay_on_screen;

    case MC_STATE_CHECK_CARD:
        mc_update_status();
        switch (mc->status) {
        case MC_STATUS_ERROR:
            menu_play_sfx(MENU_SFX_BACK);
            mc_enter_state(MC_STATE_CARD_ERROR);
            return 0;
        case MC_STATUS_NO_CARD:
            mc_enter_state(MC_STATE_NO_CARD);
            return 0;
        case MC_STATUS_UNFORMATTED:
            if (mc->is_load == 0) {
                mc_enter_state(MC_STATE_FORMAT_CONFIRM);
                return 0;
            }
            mc_enter_state(MC_STATE_UNFORMATTED_LOAD);
            return 0;
        case MC_STATUS_OK:
            mc->num_files = mc_list_files((struct DIRENTRY *)mc->entries);
            if (mc->is_load == 0) {
                int used = 0;
                int existing_blocks = -1;
                int found = 0;

                for (i = 0; i < mc->num_files; i++) {
                    if (strcmp(mc->filename, mc->entries[i].name) != 0) {
                        used += (mc->entries[i].size + 8191) / 8192;
                        printf("       %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    } else {
                        existing_blocks = (mc->entries[i].size + 8191) / 8192;
                        found = 1;
                        printf("    -- %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    }
                }
                mc->free_blocks = 15 - used;
                printf("rest = %d\n", mc->free_blocks);

                switch (mc->mode) {
                case MC_MODE_GAME:
                    if ((unsigned int)mc->free_blocks < mc->blocks) {
                        mc_enter_state(MC_STATE_NO_SPACE);
                        return 0;
                    }
                    if (found == 1) {
                        mc_enter_state(MC_STATE_OVERWRITE_CONFIRM);
                        return 0;
                    }
                    mc_enter_state(MC_STATE_SAVE_PREPARE);
                    return 0;
                case MC_MODE_REPLAY:
                    if (existing_blocks > 0) {
                        mc->blocks = existing_blocks;
                    }
                    mc->has_existing_file = 0;
                    mc_init_save_header();
                    switch (mc->replay_op) {
                    case MC_REPLAY_OP_SAVE:
                        if (found == 1) {
                            mc_enter_state(MC_STATE_REPLAY_DIR_READ_PREPARE);
                            return 0;
                        }
                        if (mc->free_blocks >= 2) {
                            mc_enter_state(MC_STATE_REPLAY_SELECT_BLOCKS);
                            return 0;
                        }
                        mc_enter_state(MC_STATE_NO_SPACE);
                        return 0;
                    case MC_REPLAY_OP_DELETE:
                    case MC_REPLAY_OP_RENAME:
                        if (found == 1) {
                            replay_list_clear_dirty();
                            mc_enter_state(MC_STATE_REPLAY_DIR_READ_PREPARE);
                            return 0;
                        }
                        mc_enter_state(MC_STATE_NO_FILE);
                        return 0;
                    }
                    return 0;
                case MC_MODE_SETTING:
                default:
                    mc_init_save_header();
                    mc->has_existing_file = 0;
                    if (found == 1) {
                        mc_enter_state(MC_STATE_SETTING_READ_PREPARE);
                        return 0;
                    }
                    if ((unsigned int)mc->free_blocks < mc->blocks) {
                        mc_enter_state(MC_STATE_NO_SPACE);
                        return 0;
                    }
                    mc->replay_size_or_slot = MC_SLOT_UNSET;
                    mc_enter_state(MC_STATE_SETTING_NAME_INPUT);
                    return 0;
                }
            } else {
                for (i = 0; i < mc->num_files; i++) {
                    printf("     %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                    if (strcmp(mc->filename, mc->entries[i].name) == 0) {
                        printf("  file found.\n");
                        mc->blocks = (mc->entries[i].size + 8191) / 8192;
                        switch (mc->mode) {
                        case MC_MODE_REPLAY:
                            mc->has_existing_file = 0;
                            mc_enter_state(MC_STATE_LOAD_PREPARE);
                            return 0;
                        case MC_MODE_SETTING:
                            mc_enter_state(MC_STATE_LOAD_PREPARE);
                            return 0;
                        case MC_MODE_GAME:
                        default:
                            mc_enter_state(MC_STATE_LOAD_CONFIRM);
                            return 0;
                        }
                    }
                }
                printf("  file not found.\n");
                mc_enter_state(MC_STATE_NO_FILE);
                return 0;
            }
        }
        return 0;

    case MC_STATE_CARD_ERROR:
        expected = MC_STATUS_ERROR;
        goto check_card_status;

    case MC_STATE_NO_SPACE:
    case MC_STATE_NO_FILE:
        expected = MC_STATUS_OK;
        goto check_card_status;

    case MC_STATE_NO_CARD:
        expected = MC_STATUS_NO_CARD;
        goto check_card_status;

    case MC_STATE_UNFORMATTED_LOAD:
        expected = MC_STATUS_UNFORMATTED;
        goto check_card_status;

    case MC_STATE_REPLAY_DIR_READ_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_REPLAY_DIR_READ_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_DIR_READ_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_read_frames(mc->port, mc->filename, mc->buf, 0, 47) == 0) {
            mc_enter_state(MC_STATE_SETTING_READ_ERROR);
            return 0;
        }
        if (replay_header_verify_edc((ReplayFileHeader *)mc->buf) != 0) {
            mc_enter_state(MC_STATE_REPLAY_CORRUPT_OVERWRITE);
            return 0;
        }
        mc_enter_state(MC_STATE_REPLAY_LIST);
        return 0;

    case MC_STATE_REPLAY_CORRUPT_OVERWRITE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                        0, MENU_SFX_CANCEL, 45, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
                break;
            }
            return 0;
        }
        menu_play_sfx(MENU_SFX_ERROR);
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_DELETE_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_REPLAY_DELETE_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_DELETE_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        printf("delete setting file\n");
        mc_delete_file(mc->port, mc->filename);
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_SELECT_BLOCKS: {
        int sel;
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        sel = mc_select_replay_blocks(&menu->pad[0]);
        if (sel == MC_SEL_CANCEL) {
            menu_play_sfx(MENU_SFX_CANCEL);
            mc_enter_state(MC_STATE_SELECT_SLOT);
            return 0;
        }
        if (sel == MC_SEL_NONE) {
            return 0;
        }
        mc->blocks = sel;
        menu_play_sfx(MENU_SFX_CONFIRM);
        ((McGpuPool1WithSave *)g_gtos_gpu_pkt_pool1)->save_blocks = mc->blocks;
        mc_enter_state(MC_STATE_REPLAY_LIST);
        return 0;
    }

    case MC_STATE_REPLAY_LIST: {
        int sel;
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            switch (mc->replay_op) {
            case MC_REPLAY_OP_LOAD_GHOST:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_load_ghost_jp;
                sel = mc_replay_load_input((int)&menu->pad[0], mc->buf);
                break;
            case MC_REPLAY_OP_LOAD:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_load_replay_jp;
                sel = replay_load_list_input(&menu->pad[0], mc->buf);
                break;
            case MC_REPLAY_OP_RENAME:
                g_gtos_mc_screen_desc.title = k_gtmain_mc_edit_replay_title;
                sel = mc_replay_rename_input((int)&menu->pad[0], mc->buf);
                break;
            case MC_REPLAY_OP_DELETE:
                g_gtos_mc_screen_desc.title = k_gtmain_mc_delete_replay_title;
                sel = mc_replay_delete_input((int)&menu->pad[0], (int)mc->buf);
                break;
            case MC_REPLAY_OP_SAVE:
            default:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_save_replay_jp;
                sel = mc_replay_save_input((unsigned short *)&menu->pad[0], (int)mc->buf, mc->replay_size_or_slot);
                break;
            }
            switch (sel) {
            case MC_SEL_NONE:
                return 0;
            case MC_SEL_DELETE_MODE:
                g_gtos_mc_screen_desc.title = k_gtmain_mc_delete_replay_title;
                goto stay_on_screen;
            case MC_SEL_CANCEL:
                menu_play_sfx(MENU_SFX_CANCEL);
                if (mc->has_existing_file != 0) {
                    mc_enter_state(MC_STATE_REPLAY_SELECT_BLOCKS);
                    return 0;
                }
                mc_enter_state(MC_STATE_SELECT_SLOT);
                return 0;
            case MC_SEL_REPLAY_ABORT:
                menu_play_sfx(MENU_SFX_CONFIRM);
                mc_enter_state(MC_STATE_SLOT_INCOMPATIBLE);
                return 0;
            case MC_SEL_REPLAY_COMMIT:
                menu_play_sfx(MENU_SFX_CONFIRM);
                mc_enter_state(MC_STATE_REPLAY_WRITE_PREPARE);
                return 0;
            default:
                mc->replay_index = sel;
                menu_play_sfx(MENU_SFX_CONFIRM);
                switch (mc->replay_op) {
                case MC_REPLAY_OP_LOAD:
                case MC_REPLAY_OP_LOAD_GHOST:
                    mc_enter_state(MC_STATE_REPLAY_LOAD_PREPARE);
                    return 0;
                default:
                    mc_enter_state(MC_STATE_REPLAY_NAME_INPUT);
                    return 0;
                }
            }
        } else {
            switch (mc->replay_op) {
            case MC_REPLAY_OP_LOAD_GHOST:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_load_ghost_jp;
                break;
            case MC_REPLAY_OP_LOAD:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_load_replay_jp;
                break;
            case MC_REPLAY_OP_RENAME:
                g_gtos_mc_screen_desc.title = k_gtmain_mc_edit_replay_title;
                break;
            case MC_REPLAY_OP_DELETE:
                g_gtos_mc_screen_desc.title = k_gtmain_mc_delete_replay_title;
                break;
            case MC_REPLAY_OP_SAVE:
            default:
                g_gtos_mc_screen_desc.title = k_gtos_mc_title_save_replay_jp;
                break;
            }
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
    }

    case MC_STATE_REPLAY_NAME_INPUT: {
        int sel;
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        sel = replay_name_input((unsigned short *)&menu->pad[0]);
        switch (sel) {
        case MC_SEL_CANCEL:
            menu_play_sfx(MENU_SFX_CANCEL);
            if (mc->has_existing_file != 0) {
                mc_enter_state(MC_STATE_REPLAY_SELECT_BLOCKS);
                return 0;
            }
            mc_enter_state(MC_STATE_REPLAY_LIST);
            return 0;
        case MC_SEL_NONE:
            return 0;
        default:
            if (mc->replay_op == MC_REPLAY_OP_SAVE) {
                menu_play_sfx(MENU_SFX_CONFIRM);
                mc_enter_state(MC_STATE_REPLAY_WRITE_PREPARE);
                replay_dir_replace((ReplayFileHeader *)mc->buf, name_input_buffer(), mc->replay_size_or_slot, mc->replay_index,
                    mc->car_id, mc->course, mc->run_mode, mc->time,
                    mc->exec_mode, mc->mode_detail);
                goto stay_on_screen;
            }
            menu_play_sfx(MENU_SFX_CONFIRM);
            replay_dir_rename((ReplayFileHeader *)mc->buf, name_input_buffer(), mc->replay_index);
            mc_enter_state(MC_STATE_REPLAY_LIST);
            return 0;
        }
    }

    case MC_STATE_REPLAY_WRITE_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_REPLAY_WRITE_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_WRITE_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        printf("read mem card dirent.\n");
        if (mc_read_dir_frames(mc->dirent_buf) == 0) {
            mc_enter_state(MC_STATE_REPLAY_SAVE_ERROR);
            return 0;
        }
        printf("mem card dirent ok.\n");
        if (mc->replay_op == MC_REPLAY_OP_SAVE) {
            if (mc->save_progress == -1) {
                int ok;
                if (mc->has_existing_file != 0) {
                    printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
                    ok = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
                    printf("saved block %d\n", ((McGpuPool1WithSave *)g_gtos_gpu_pkt_pool1)->save_blocks);
                } else {
                    ok = 1;
                }
                if (ok == 0) {
                    mc_enter_state(MC_STATE_REPLAY_SAVE_ERROR);
                    return 0;
                }
                mc->save_progress++;
                goto stay_on_screen;
            }
            {
                int sec_i;
                for (sec_i = 0; ; sec_i++) {
                    int fat = mc_replay_get_block((ReplayFileHeader *)mc->buf, mc->replay_index, sec_i);
                    int sec;
                    if (fat < 0) {
                        break;
                    }
                    sec = fat + 47;
                    printf("write to FAT %d (%d)\n", fat, sec);
                    if (mc_write_raw_sector(mc_resolve_sector(mc->dirent_buf, mc->filename, sec),
                            mc->buf + 0x1780 + sec_i * 0x80) == 0) {
                        goto enter_state_47;
                    }
                }
            }
            printf("replay save\n");
        }
        replay_header_set_edc((ReplayFileHeader *)mc->buf);
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_frames(mc->port, mc->filename, mc->buf, 0, 47);
        printf("saved block %d\n", ((McGpuPool1WithSave *)g_gtos_gpu_pkt_pool1)->save_blocks);
        if (!r) {
            mc_enter_state(MC_STATE_REPLAY_SAVE_ERROR);
            return 0;
        }
        mc_enter_state(MC_STATE_REPLAY_SAVE_DONE);
        return 0;

    case MC_STATE_REPLAY_SAVE_DONE:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    case MC_STATE_REPLAY_SAVE_ERROR:
        mc_update_status();
        st = mc->status;
        if (st != MC_STATUS_OK) {
        if (st == MC_STATUS_NO_CARD) {
                menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
            }
            return 0;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 40, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_REPLAY_LOAD_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_REPLAY_LOAD_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_REPLAY_LOAD_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            goto return_to_card_poll;
        }
        printf("read mem card dirent.\n");
        if (mc_read_dir_frames(mc->dirent_buf) == 0) {
            mc_enter_state(MC_STATE_LOAD_READ_ERROR);
            return 0;
        }
        printf("mem card dirent ok.\n");
        {
            int sec_i;
            for (sec_i = 0; ; sec_i++) {
                int fat = mc_replay_get_block((ReplayFileHeader *)mc->buf, mc->replay_index, sec_i);
                int sec;
                if (fat < 0) {
                    break;
                }
                sec = fat + 47;
                printf("read from FAT %d (%d)\n", fat, sec);
                if (mc_read_sector(mc_resolve_sector(mc->dirent_buf, mc->filename, sec),
                        mc->buf + 0x1780 + sec_i * 0x80) == 0) {
                    goto enter_state_20;
                }
            }
        }
        printf("replay load\n");
        if (load_replay(mc->buf, mc->replay_index, mc->replay_op == MC_REPLAY_OP_LOAD_GHOST) != 0) {
            mc_enter_state(MC_STATE_LOAD_DATA_ERROR);
            return 0;
        }
        if (mc->replay_op == MC_REPLAY_OP_LOAD_GHOST) {
            mc_enter_state(MC_STATE_LOAD_DONE);
            return 0;
        }
        goto launch_replay;

    case MC_STATE_SETTING_READ_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_SETTING_READ_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_SETTING_READ_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_read_blocks(mc->port, mc->filename, mc->buf, mc->blocks) == 0) {
            mc_enter_state(MC_STATE_SETTING_READ_ERROR);
            return 0;
        }
        if (setting_verify_edc(mc->buf) != 0) {
            mc_enter_state(MC_STATE_SETTING_CORRUPT_OVERWRITE);
            return 0;
        }
        mc_enter_state(MC_STATE_SETTING_SAVE_LIST);
        return 0;

    case MC_STATE_SETTING_CORRUPT_OVERWRITE:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 33, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SETTING_READ_ERROR:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 1, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SETTING_INIT_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_SETTING_INIT_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_SETTING_INIT_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        printf("MAKE new setting file\n");
        mc_init_save_header();
        mc->replay_size_or_slot = MC_SLOT_UNSET;
        mc->has_existing_file = 0;
        mc_enter_state(MC_STATE_SETTING_NAME_INPUT);
        return 0;

    case MC_STATE_SETTING_SAVE_LIST: {
        struct GTScreenDescriptor *screen = &g_gtos_mc_screen_desc;

        mc_update_status();
        mc_set_setting_title(screen, 0);
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        r = setting_save_list_input(mc->buf, (unsigned short *)&menu->pad[0]);
        switch (r) {
        case MC_SEL_DELETE_MODE:
            mc_set_setting_title(screen, 1);
            goto stay_on_screen;
        case MC_SEL_CANCEL:
            menu_play_sfx(MENU_SFX_CANCEL);
            mc_enter_state(MC_STATE_SELECT_SLOT);
            return 0;
        case MC_SEL_NONE:
            return 0;
        default:
            menu_play_sfx(MENU_SFX_CONFIRM);
            mc->replay_size_or_slot = r;
            mc->has_existing_file = 1;
            if (setting_slot_valid(r) != 0) {
                mc_enter_state(MC_STATE_SETTING_NAME_INPUT);
                return 0;
            }
            mc_enter_state(MC_STATE_SLOT_INCOMPATIBLE);
            return 0;
        }
    }

    case MC_STATE_SETTING_NAME_INPUT: {
        int sel;
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        menu_set_fade_speed(20);
        sel = setting_name_input((int)&menu->pad[0]);
        switch (sel) {
        case MC_SEL_CANCEL:
            menu_play_sfx(MENU_SFX_CANCEL);
            if (mc->has_existing_file == 1) {
                mc_enter_state(MC_STATE_SETTING_SAVE_LIST);
                return 0;
            }
            mc_enter_state(MC_STATE_SELECT_SLOT);
            return 0;
        case MC_SEL_NONE:
            return 0;
        default:
            menu_play_sfx(MENU_SFX_CONFIRM);
            setting_store_slot(mc->buf, mc->replay_size_or_slot);
            mc_enter_state(MC_STATE_SETTING_WRITE_PREPARE);
            return 0;
        }
    }

    case MC_STATE_SETTING_WRITE_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_SETTING_WRITE_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_SETTING_WRITE_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        setting_update_edc(mc->buf);
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        printf("saved block %d\n", ((McGpuPool1WithSave *)g_gtos_gpu_pkt_pool1)->save_blocks);
        if (!r) {
            mc_enter_state(MC_STATE_SETTING_SAVE_ERROR);
            return 0;
        }
        mc_enter_state(MC_STATE_SETTING_SAVE_DONE);
        return 0;

    case MC_STATE_SETTING_SAVE_DONE:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SETTING_SAVE_ERROR:
        mc_update_status();
        st = mc->status;
        if (st != MC_STATUS_OK) {
            if (st == MC_STATUS_NO_CARD) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
            }
            return 0;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 29, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SETTING_LOAD_LIST:
        mc_update_status();
        r = setting_load_list_input((struct MenuInput *)&menu->pad[0]);
        if (r == MC_SEL_CANCEL) {
            menu_play_sfx(MENU_SFX_CANCEL);
            mc_enter_state(MC_STATE_SELECT_SLOT);
            return 0;
        }
        if (r == MC_SEL_NONE) {
            return 0;
        }
        menu_play_sfx(MENU_SFX_CONFIRM);
        if (setting_load_slot((struct SettingData *)mc->buf, r) == 1) {
            mc_enter_state(MC_STATE_LOAD_DONE);
            return 0;
        }
        mc_enter_state(MC_STATE_SLOT_INCOMPATIBLE);
        return 0;

    case MC_STATE_SLOT_INCOMPATIBLE:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    case MC_STATE_LOAD_CONFIRM:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 16, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_LOAD_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_LOAD_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_LOAD_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        mc_clear_save_buffer();
        if (mc->mode == MC_MODE_REPLAY) {
            r = mc_read_frames(mc->port, mc->filename, mc->buf, 0, 47);
        } else {
            r = mc_read_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        }
        if (!r) {
            mc_enter_state(MC_STATE_LOAD_READ_ERROR);
            return 0;
        }
        switch (mc->mode) {
        case MC_MODE_REPLAY:
            printf("replay load\n");
            if (replay_header_verify_edc((ReplayFileHeader *)mc->buf) != 0) {
                mc_enter_state(MC_STATE_LOAD_DATA_ERROR);
                return 0;
            }
            mc_enter_state(MC_STATE_LOAD_DISPATCH);
            return 0;
        case MC_MODE_SETTING:
            printf("setting load\n");
            if (setting_verify_edc(mc->buf) != 0) {
                mc_enter_state(MC_STATE_LOAD_DATA_ERROR);
                return 0;
            }
            mc_enter_state(MC_STATE_LOAD_DISPATCH);
            return 0;
        case MC_MODE_GAME:
        default:
            printf("game load\n");
            if (game_data_unpack(mc->buf + 0x200) == 0) {
                mc_enter_state(MC_STATE_LOAD_DATA_ERROR);
                return 0;
            }
            mc_enter_state(MC_STATE_LOAD_DISPATCH);
#if defined(VERSION_US) || defined(VERSION_EU)
            apply_volume();
            goto stay_on_screen;
#else
            return 0;
#endif
        }

    case MC_STATE_LOAD_DISPATCH:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        switch (mc->mode) {
        case MC_MODE_REPLAY:
            mc_enter_state(MC_STATE_REPLAY_LIST);
            return 0;
        case MC_MODE_SETTING:
            mc_enter_state(MC_STATE_SETTING_LOAD_LIST);
            return 0;
        case MC_MODE_GAME:
        default:
            mc_enter_state(MC_STATE_LOAD_DONE);
            return 0;
        }

    case MC_STATE_LOAD_DONE:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    case MC_STATE_LOAD_READ_ERROR:
    case MC_STATE_LOAD_DATA_ERROR:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 1, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_OVERWRITE_CONFIRM:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 11, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SAVE_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_OK) {
            mc_enter_state(MC_STATE_SAVE_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_SAVE_EXEC:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        printf("stat id<%d> name<%s> block<%d>\n", mc->port, mc->filename, mc->blocks);
        r = mc_write_blocks(mc->port, mc->filename, mc->buf, mc->blocks);
        printf("saved block %d\n", ((McGpuPool1WithSave *)g_gtos_gpu_pkt_pool1)->save_blocks);
        if (!r) {
            mc_enter_state(MC_STATE_SAVE_ERROR);
            return 0;
        }
        mc_enter_state(MC_STATE_SAVE_DONE);
        return 0;

    case MC_STATE_SAVE_DONE:
        mc_update_status();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    case MC_STATE_SAVE_ERROR:
        mc_update_status();
        if (mc->status != MC_STATUS_OK) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        mc_disable_cancel();
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_2),
                                    0, MENU_SFX_CANCEL, 1, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_FORMAT_CONFIRM:
        mc_update_status();
        if (mc->status != MC_STATUS_UNFORMATTED) {
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_choice_yes_no),
                                    0, MENU_SFX_CANCEL, 7, MENU_SFX_CONFIRM, 0, MENU_SFX_CONFIRM) < 0) {
            break;
        }
        return 0;

    case MC_STATE_FORMAT_PREPARE:
        mc_update_status();
        if (mc->status == MC_STATUS_UNFORMATTED) {
            mc_enter_state(MC_STATE_FORMAT_EXEC);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_FORMAT_EXEC:
        mc_update_status();
        if (mc->status == MC_STATUS_UNFORMATTED && mc_format_card(mc->port) == 0) {
            mc_enter_state(MC_STATE_FORMAT_ERROR);
            return 0;
        }
        mc_enter_state(MC_STATE_CHECK_CARD);
        return 0;

    case MC_STATE_FORMAT_ERROR:
        mc_update_status();
        if (mc->status != MC_STATUS_UNFORMATTED) {
            menu_play_sfx(MENU_SFX_ERROR);
            mc_enter_state(MC_STATE_CHECK_CARD);
            return 0;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    check_card_status:
        mc_update_status();
        if (mc->status != expected) {
            goto return_to_card_poll;
        }
        if (mc_handle_prompt_answer(mc_choice_input(&menu->pad[0], &g_gtmain_mc_dialog_choices_1),
                                    0, MENU_SFX_CANCEL, 0, MENU_SFX_CONFIRM, -1, MENU_SFX_SELECT) < 0) {
            break;
        }
        return 0;

    enter_state_47:
        mc_enter_state(MC_STATE_REPLAY_SAVE_ERROR);
        return 0;

    enter_state_20:
        mc_enter_state(MC_STATE_LOAD_READ_ERROR);
        return 0;

    return_to_card_poll:
        mc_enter_state(MC_STATE_CHECK_CARD);
    stay_on_screen:
        return 0;

    default:
        break;
    }
    return 1;
launch_replay:
    menu_stack_push((struct GTScreenDescriptor *)k_gtos_replay_launch_screen_desc);
    return 3;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#define MC_DRAW_LINE(ot, x, y, msg, bright)             mc_draw_notice((int)(ot), (x), (y), (int)(msg), (bright))
#define MC_DRAW_TWO_LINES(ot, x, y, m1, m2, bright)     mc_draw_two_line_notice((void *)(ot), (x), (y), (unsigned char *)(m1), (unsigned char *)(m2), (bright))
#define MC_CHOICE_SEL(n)                                (g_gtmain_mc_dialog_choices_##n.selected)
#define MC_MSG_SELECT_SLOT              MC_STR(0xcc)
#define MC_MSG_SEARCHING                MC_STR(0x131)
#define MC_MSG_CARD_CORRUPTED           MC_STR(0x169)
#define MC_MSG_NO_CARD                  MC_STR(0x147)
#define MC_MSG_INSUFFICIENT_BLOCKS      MC_STR(0x206)
#define MC_MSG_GAME_DATA_EXISTS         MC_STR(0x26e)
#define MC_MSG_OVERWRITE_CONFIRM        MC_STR(0x28d)
#define MC_MSG_SAVING                   MC_STR(0x2a5)
#define MC_MSG_DO_NOT_REMOVE_CARD       MC_STR(0x49e)
#define MC_MSG_SAVE_COMPLETE            MC_STR(0x2c0)
#define MC_MSG_SAVE_FAILED              MC_STR(0x22d)
#define MC_MSG_SAVE_AGAIN_CONFIRM       MC_STR(0x251)
#define MC_MSG_NO_REPLAY_DATA           MC_STR(0x339)
#define MC_MSG_NO_SETTING_DATA          MC_STR(0x357)
#define MC_MSG_NO_GAME_DATA             MC_STR(0x379)
#define MC_MSG_LOAD_CONFIRM             MC_STR(0x31b)
#define MC_MSG_LOADING                  MC_STR(0x430)
#define MC_MSG_CHECKING_CARD            MC_STR(0x47e)
#define MC_MSG_LOAD_COMPLETE            MC_STR(0x447)
#define MC_MSG_LOAD_FAILED              MC_STR(0x394)
#define MC_MSG_LOAD_AGAIN_CONFIRM       MC_STR(0x417)
#define MC_MSG_REPLAY_DATA_INVALID      MC_STR(0x3b4)
#define MC_MSG_SETTING_DATA_INVALID     MC_STR(0x3d8)
#define MC_MSG_GAME_DATA_INVALID        MC_STR(0x3fb)
#define MC_MSG_FORMATTING               MC_STR(0x1c7)
#define MC_MSG_FORMAT_FAILED            MC_STR(0x1de)
#define MC_MSG_CARD_UNFORMATTED         MC_STR(0x186)
#define MC_MSG_FORMAT_CONFIRM           MC_STR(0x1ab)
#define MC_MSG_CHECKING_DATA            MC_STR(0x4c7)
#define MC_MSG_SETTING_DATA_CORRUPT     MC_STR(0x568)
#define MC_MSG_OVERWRITE_AS_NEW_CONFIRM MC_STR(0x5a6)
#define MC_MSG_REPLAY_DATA_ERROR        MC_STR(0x4de)
#define MC_MSG_SETTING_DATA_ERROR       MC_STR(0x4f9)
#define MC_MSG_GAME_DATA_ERROR          MC_STR(0x51c)
#define MC_MSG_RECHECK_CONFIRM          MC_STR(0x538)
#define MC_MSG_CANCELLED                MC_STR(0x472)
#define MC_MSG_RENAMING                 MC_STR(0x61b)
#define MC_MSG_DELETING                 MC_STR(0x603)
#define MC_MSG_RENAME_COMPLETE          MC_STR(0x2d8)
#define MC_MSG_DELETE_COMPLETE          MC_STR(0x2f1)
#define MC_MSG_REPLAY_DATA_CORRUPT      MC_STR(0x58b)
#define MC_MSG_DELETING_CORRUPT_DATA    MC_STR(0x5df)
#else
#define MC_DRAW_LINE(ot, x, y, msg, bright)             mc_draw_notice((void *)(ot), (x), (y), (unsigned char *)(msg))
#define MC_DRAW_TWO_LINES(ot, x, y, m1, m2, bright)     mc_draw_two_line_notice((void *)(ot), (x), (y), (unsigned char *)(m1), (unsigned char *)(m2))
#define MC_CHOICE_SEL(n)                                (g_gtmain_mc_dialog_choices_##n.selected)
#define MC_MSG_SELECT_SLOT              k_gtos_mc_jp_str_select_slot_prompt
#define MC_MSG_SEARCHING                k_gtos_mc_jp_str_searching
#define MC_MSG_CARD_CORRUPTED           k_gtos_mc_jp_str_card_corrupted
#define MC_MSG_NO_CARD                  k_gtos_mc_jp_str_no_card
#define MC_MSG_INSUFFICIENT_BLOCKS      k_gtos_mc_jp_str_insufficient_blocks
#define MC_MSG_GAME_DATA_EXISTS         k_gtos_mc_jp_str_game_data_exists
#define MC_MSG_OVERWRITE_CONFIRM        k_gtos_mc_jp_str_overwrite_confirm
#define MC_MSG_SAVING                   k_gtos_mc_jp_str_saving
#define MC_MSG_DO_NOT_REMOVE_CARD       k_gtos_mc_jp_str_do_not_remove_card
#define MC_MSG_SAVE_COMPLETE            k_gtos_mc_jp_str_save_complete
#define MC_MSG_SAVE_FAILED              k_gtos_mc_jp_str_save_failed
#define MC_MSG_SAVE_AGAIN_CONFIRM       k_gtos_mc_jp_str_save_again_confirm
#define MC_MSG_NO_REPLAY_DATA           k_gtos_mc_jp_str_no_replay_data
#define MC_MSG_NO_SETTING_DATA          k_gtos_mc_jp_str_no_setting_data
#define MC_MSG_NO_GAME_DATA             k_gtos_mc_jp_str_no_game_data
#define MC_MSG_LOAD_CONFIRM             k_gtos_mc_jp_str_load_confirm
#define MC_MSG_LOADING                  k_gtos_mc_jp_str_loading
#define MC_MSG_CHECKING_CARD            k_gtos_mc_jp_str_checking_card
#define MC_MSG_LOAD_COMPLETE            k_gtos_mc_jp_str_load_complete
#define MC_MSG_LOAD_FAILED              k_gtos_mc_jp_str_load_failed
#define MC_MSG_LOAD_AGAIN_CONFIRM       k_gtos_mc_jp_str_load_again_confirm
#define MC_MSG_REPLAY_DATA_INVALID      k_gtos_mc_jp_str_replay_data_invalid
#define MC_MSG_SETTING_DATA_INVALID     k_gtos_mc_jp_str_setting_data_invalid
#define MC_MSG_GAME_DATA_INVALID        k_gtos_mc_jp_str_game_data_invalid
#define MC_MSG_FORMATTING               k_gtos_mc_jp_str_formatting
#define MC_MSG_FORMAT_FAILED            k_gtos_mc_jp_str_format_failed
#define MC_MSG_CARD_UNFORMATTED         k_gtos_mc_jp_str_card_unformatted
#define MC_MSG_FORMAT_CONFIRM           k_gtos_mc_jp_str_format_confirm
#define MC_MSG_CHECKING_DATA            k_gtos_mc_jp_str_checking_data
#define MC_MSG_SETTING_DATA_CORRUPT     k_gtos_mc_jp_str_setting_data_corrupt
#define MC_MSG_OVERWRITE_AS_NEW_CONFIRM k_gtos_mc_jp_str_overwrite_as_new_confirm
#define MC_MSG_REPLAY_DATA_ERROR        k_gtos_mc_jp_str_replay_data_error
#define MC_MSG_SETTING_DATA_ERROR       k_gtos_mc_jp_str_setting_data_error
#define MC_MSG_GAME_DATA_ERROR          k_gtos_mc_jp_str_game_data_error
#define MC_MSG_RECHECK_CONFIRM          k_gtos_mc_jp_str_recheck_confirm
#define MC_MSG_CANCELLED                k_gtos_mc_jp_str_cancelled
#define MC_MSG_RENAMING                 k_gtos_mc_jp_str_renaming
#define MC_MSG_DELETING                 k_gtos_mc_jp_str_deleting
#define MC_MSG_RENAME_COMPLETE          k_gtos_mc_rename_complete_status_jp
#define MC_MSG_DELETE_COMPLETE          k_gtos_mc_jp_str_delete_complete
#define MC_MSG_REPLAY_DATA_CORRUPT      k_gtos_mc_jp_str_replay_data_corrupt
#define MC_MSG_DELETING_CORRUPT_DATA    k_gtos_mc_jp_str_deleting_corrupt_data
#endif

int mc_screen_draw(unsigned int *ot, int x, int y, int state, int bright)
{
    struct MemoryCardState *mc = &g_gtos_mc_op_ctx;
    ScreenRect rect;
    int help_color = 0;
    int title_x = 160;
    int title_y = 74;
    int show_slot = 1;
    int help_idx = -1;
    int fade = bright;
    int w;

    switch (mc->state) {
    case MC_STATE_SELECT_SLOT:
        MC_DRAW_LINE(ot, x, y, MC_MSG_SELECT_SLOT, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_0, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(0);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        show_slot = 0;
        break;
    case MC_STATE_CHECK_CARD:
        if (mc->wait_cnt > 0) {
            mc->wait_cnt--;
            break;
        }
        MC_DRAW_LINE(ot, x, y, MC_MSG_SEARCHING, bright);
        break;
    case MC_STATE_CARD_ERROR:
        MC_DRAW_LINE(ot, x, y, MC_MSG_CARD_CORRUPTED, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_NO_CARD:
        MC_DRAW_LINE(ot, x, y, MC_MSG_NO_CARD, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_NO_SPACE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_INSUFFICIENT_BLOCKS, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_OVERWRITE_CONFIRM:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_GAME_DATA_EXISTS, MC_MSG_OVERWRITE_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_SAVE_PREPARE:
    case MC_STATE_SAVE_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_SAVING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
#if defined(VERSION_US) || defined(VERSION_EU)
    case MC_STATE_SAVE_DONE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_SAVE_COMPLETE, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
#endif
    case MC_STATE_SAVE_ERROR:
    case MC_STATE_SETTING_SAVE_ERROR:
    case MC_STATE_REPLAY_SAVE_ERROR:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_SAVE_FAILED, MC_MSG_SAVE_AGAIN_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_NO_FILE: {
        char *msg;
        switch (mc->mode) {
        case MC_MODE_REPLAY:
            msg = MC_MSG_NO_REPLAY_DATA;
            break;
        case MC_MODE_SETTING:
            msg = MC_MSG_NO_SETTING_DATA;
            break;
        default:
            msg = MC_MSG_NO_GAME_DATA;
            break;
        }
        MC_DRAW_LINE(ot, x, y, msg, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    }
    case MC_STATE_LOAD_CONFIRM:
        MC_DRAW_LINE(ot, x, y, MC_MSG_LOAD_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_LOAD_PREPARE:
    case MC_STATE_LOAD_EXEC:
    case MC_STATE_LOAD_DISPATCH:
        if (mc->mode == MC_MODE_GAME) {
            MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_LOADING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        } else {
            MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_CHECKING_CARD, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        }
        break;
    case MC_STATE_LOAD_DONE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_LOAD_COMPLETE, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_LOAD_READ_ERROR:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_LOAD_FAILED, MC_MSG_LOAD_AGAIN_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_LOAD_DATA_ERROR: {
        char *msg;
        switch (mc->mode) {
        case MC_MODE_REPLAY:
            msg = MC_MSG_REPLAY_DATA_INVALID;
            break;
        case MC_MODE_SETTING:
            msg = MC_MSG_SETTING_DATA_INVALID;
            break;
        default:
            msg = MC_MSG_GAME_DATA_INVALID;
            break;
        }
        MC_DRAW_TWO_LINES(ot, x, y, msg, MC_MSG_LOAD_AGAIN_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    }
    case MC_STATE_FORMAT_PREPARE:
    case MC_STATE_FORMAT_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_FORMATTING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
    case MC_STATE_FORMAT_ERROR:
        MC_DRAW_LINE(ot, x, y, MC_MSG_FORMAT_FAILED, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_FORMAT_CONFIRM:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_CARD_UNFORMATTED, MC_MSG_FORMAT_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_choice_yes_no, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = g_gtmain_mc_choice_yes_no.selected;
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_UNFORMATTED_LOAD:
        MC_DRAW_LINE(ot, x, y, MC_MSG_CARD_UNFORMATTED, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_SETTING_WRITE_PREPARE:
    case MC_STATE_SETTING_WRITE_EXEC:
    case MC_STATE_SETTING_INIT_PREPARE:
    case MC_STATE_SETTING_INIT_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_SAVING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
    case MC_STATE_SETTING_READ_PREPARE:
    case MC_STATE_SETTING_READ_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_CHECKING_DATA, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
    case MC_STATE_SETTING_CORRUPT_OVERWRITE:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_SETTING_DATA_CORRUPT, MC_MSG_OVERWRITE_AS_NEW_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_SETTING_READ_ERROR: {
        char *msg;
        switch (mc->mode) {
        case MC_MODE_REPLAY:
            msg = MC_MSG_REPLAY_DATA_ERROR;
            break;
        case MC_MODE_SETTING:
            msg = MC_MSG_SETTING_DATA_ERROR;
            break;
        default:
            msg = MC_MSG_GAME_DATA_ERROR;
            break;
        }
        MC_DRAW_TWO_LINES(ot, x, y, msg, MC_MSG_RECHECK_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    case MC_STATE_SETTING_SAVE_DONE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_SAVE_COMPLETE, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_SETTING_SAVE_LIST:
        title_x = 160;
        title_y = -32;
        MC_DRAW_27((struct SettingData *)mc->buf, (int)ot, x, y, state, bright);
        break;
    case MC_STATE_SETTING_NAME_INPUT:
        title_x = 160;
        title_y = -32;
        MC_DRAW_28((int)ot, x, y, state, bright);
        break;
    case MC_STATE_SETTING_LOAD_LIST:
        title_x = 256;
        title_y = 28;
        MC_DRAW_35((int)ot, x, y, state, bright);
        break;
#else
    case MC_STATE_SETTING_SAVE_LIST:
        title_x = 256;
        title_y = 28;
        setting_save_list_draw_us((struct SettingData *)mc->buf, (int)ot, x, y, state, bright);
        break;
    case MC_STATE_SETTING_NAME_INPUT:
        title_x = 256;
        title_y = 28;
        mc_edit_field_draw((int)ot, x, y, state, bright);
        break;
    case MC_STATE_SETTING_LOAD_LIST:
        title_x = 256;
        title_y = 28;
        setting_load_list_draw((int)ot, x, y, state, bright);
        break;
#endif
    case MC_STATE_SLOT_INCOMPATIBLE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_CANCELLED, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
    case MC_STATE_REPLAY_LOAD_PREPARE:
    case MC_STATE_REPLAY_LOAD_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_LOADING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
    case MC_STATE_REPLAY_DIR_READ_PREPARE:
    case MC_STATE_REPLAY_DIR_READ_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_CHECKING_DATA, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
#if defined(VERSION_US) || defined(VERSION_EU)
    case MC_STATE_REPLAY_SELECT_BLOCKS:
        mc_draw_replay_blocks((int)(ot + 1), x, y, state, bright);
        break;
    case MC_STATE_REPLAY_LIST:
        title_x = 160;
        title_y = -32;
        replay_list_draw((int)(ot + 1), x, y, state, bright, mc->replay_op, 1);
        break;
    case MC_STATE_REPLAY_NAME_INPUT:
        title_x = 160;
        title_y = -32;
        mc_edit_field_draw((int)(ot + 1), x, y, state, bright);
        break;
#else
    case MC_STATE_REPLAY_SELECT_BLOCKS:
        mc_replay_blocks_draw((int)(ot + 1), x, y, state, bright);
        break;
    case MC_STATE_REPLAY_LIST:
        title_x = 256;
        title_y = 42;
        replay_list_draw((int)(ot + 1), x, y, state, bright, mc->replay_op, 1);
        break;
    case MC_STATE_REPLAY_NAME_INPUT:
        title_x = 256;
        title_y = 42;
        replay_name_draw((int)(ot + 1), x, y, state, bright);
        break;
#endif
    case MC_STATE_REPLAY_WRITE_PREPARE:
    case MC_STATE_REPLAY_WRITE_EXEC:
        switch (mc->replay_op) {
        case MC_REPLAY_OP_RENAME:
            MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_RENAMING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
            break;
        case MC_REPLAY_OP_DELETE:
            MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_DELETING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
            break;
        default:
            MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_SAVING, MC_MSG_DO_NOT_REMOVE_CARD, bright);
            if (mc->save_progress >= 0) {
                char buf[256];
                int w;
                font_set_tint(menu_gray_color(bright >> 1));
                font_set_face(1);
                font_set_mode(0);
                crt_sprintf_gtos_alias(buf, "%d sector saved.\n", mc->save_progress + 1);
                w = font_text_width_spaced(1, buf, 0);
                w = (w >> 1) - 160;
                draw_spaced_text((int)ot, x - w, y + 194, (int)buf, 0);
            }
            break;
        }
        break;
    case MC_STATE_REPLAY_SAVE_DONE:
        switch (mc->replay_op) {
        case MC_REPLAY_OP_RENAME:
            MC_DRAW_LINE(ot, x, y, MC_MSG_RENAME_COMPLETE, bright);
            break;
        case MC_REPLAY_OP_DELETE:
            MC_DRAW_LINE(ot, x, y, MC_MSG_DELETE_COMPLETE, bright);
            break;
        default:
            MC_DRAW_LINE(ot, x, y, MC_MSG_SAVE_COMPLETE, bright);
            break;
        }
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    case MC_STATE_SAVE_DONE:
    case MC_STATE_SETTING_SAVE_DONE:
        MC_DRAW_LINE(ot, x, y, MC_MSG_SAVE_COMPLETE, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_1, x + 160, y + 190, bright, 1, 0, 0);
        help_idx = MC_CHOICE_SEL(1);
        help_color = (menu_pulse_channel(PULSE_CH_R, fade) & 0xff) << 16;
        break;
#endif
    case MC_STATE_REPLAY_CORRUPT_OVERWRITE:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_REPLAY_DATA_CORRUPT, MC_MSG_OVERWRITE_AS_NEW_CONFIRM, bright);
        choice_draw(ot, &g_gtmain_mc_dialog_choices_2, x + 160, y + 190, bright, 0, 0, 0);
        help_idx = MC_CHOICE_SEL(2);
        help_color = menu_pulse_channel(PULSE_CH_R, fade) & 0xff;
        break;
    case MC_STATE_REPLAY_DELETE_PREPARE:
    case MC_STATE_REPLAY_DELETE_EXEC:
        MC_DRAW_TWO_LINES(ot, x, y, MC_MSG_DELETING_CORRUPT_DATA, MC_MSG_DO_NOT_REMOVE_CARD, bright);
        break;
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    if (show_slot) {
        char *slot_str = MC_STR(0xb7);
        if (mc->port == 0) {
            slot_str = MC_STR(0xa2);
        }
        font_set_face(2);
        font_set_mode(2);
        font_set_tint(menu_gray_color(bright >> 1));
        w = kanji_string_width((int)slot_str);
        draw_kanji_string((int)ot, x + title_x - (w >> 1), y + title_y, (int)slot_str);
    }

    if (help_idx >= 0) {
        int off;
        int hx;
        font_set_face(2);
        font_set_mode(2);
        font_set_tint(menu_gray_color(bright >> 1));
        w = kanji_string_width((int)mc->help_msgs[help_idx]);
        off = (w >> 1) - 160;
        hx = x - off;
        draw_kanji_string((int)ot, hx, y + 171, (int)mc->help_msgs[help_idx]);
        rect = screen_rect_init(hx, y + 175, hx + w - 1, y + 187);
        draw_rect_poly(ot, (unsigned int *)&rect, help_color | 0x02000000);
        add_tpage_prim(ot, 512);
    }
#else
    if (show_slot) {
        char *slot_str = k_gtos_mc_jp_str_card2;
        if (mc->port == 0) {
            slot_str = k_gtos_mc_jp_str_card1;
        }
        w = kanji_string_width((unsigned char *)slot_str);
        draw_kanji_string(ot, x + title_x - (w >> 1), y + title_y, (unsigned char *)slot_str);
    }

    if (help_idx >= 0) {
        int off;
        int hx;
        w = kanji_string_width((unsigned char *)mc->help_msgs[help_idx]);
        off = (w >> 1) - 160;
        hx = x - off;
        draw_kanji_string(ot, hx, y + 176, (unsigned char *)mc->help_msgs[help_idx]);
        rect = screen_rect_init(hx, y + 176, hx + w - 1, y + 187);
        draw_rect_poly(ot, (unsigned int *)&rect, help_color | 0x02000000);
        add_tpage_prim(ot, 512);
    }
#endif

    mc_call_draw_callback((void (*)(int, int, int, int))mc->draw_func, (int)(ot + 4), x, y, bright);
    {
        int r = 63;
        int g = 12;
        int b = 0;
        if (mc->is_load == 1) {
            r = 0;
            g = 36;
            b = 95;
        }
        draw_gradient_rect((int)(ot + 4000), x, y, 320, 240, bright, 0, 0, 0, r, g, b);
    }
    return 0;
}

int mc_screen_enter_us(void)
{
    g_gtmain_mc_slot_change_active = 0;
    mc_init_save_header();
    if (g_gtmain_mc_load_mode_flag == 0) {
        printf("===SAVE==================================================================\n");
        switch (g_gtmain_mc_file_category) {
        case MC_MODE_SETTING:
            printf("---- setting ----\n");
            g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_save_setting_title;
            g_gtos_mc_screen_flags_hi = 0;
            g_gtos_mc_screen_mode_id[0] = 5;
            break;
        case MC_MODE_REPLAY:
            printf("---- replay ----\n");
            switch (g_gtmain_mc_replay_submode) {
            case MC_REPLAY_OP_RENAME:
                g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_edit_replay_title;
                break;
            case MC_REPLAY_OP_DELETE:
                g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_delete_replay_title;
                break;
            case MC_REPLAY_OP_SAVE:
                g_gtos_mc_screen_title_ptr[0] = k_gtos_mc_title_save_replay_jp;
                break;
            }
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id[0] = 15;
            break;
        case MC_MODE_GAME:
        default:
            printf("---- game ----\n");
            g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_save_game_label;
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id[0] = 5;
            break;
        }
    } else {
        printf("===LOAD===================================================================\n");
        switch (g_gtmain_mc_file_category) {
        case MC_MODE_REPLAY:
            switch (g_gtmain_mc_replay_submode) {
            case MC_REPLAY_OP_LOAD_GHOST:
                printf("---- replay ----\n");
                g_gtos_mc_screen_title_ptr[0] = k_gtos_mc_title_load_ghost_jp;
                g_gtos_mc_screen_flags_hi = 2;
                g_gtos_mc_screen_mode_id[0] = 15;
                break;
            case MC_REPLAY_OP_LOAD:
            default:
                printf("---- replay ----\n");
                g_gtos_mc_screen_title_ptr[0] = k_gtos_mc_title_load_replay_jp;
                g_gtos_mc_screen_flags_hi = 2;
                g_gtos_mc_screen_mode_id[0] = 15;
                break;
            }
            break;
        case MC_MODE_SETTING:
            printf("---- setting ----\n");
            g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_load_setting_title;
            g_gtos_mc_screen_flags_hi = 0;
            g_gtos_mc_screen_mode_id[0] = 5;
            break;
        case MC_MODE_GAME:
        default:
            printf("---- game ----\n");
            g_gtos_mc_screen_title_ptr[0] = k_gtmain_mc_load_game_label;
            g_gtos_mc_screen_flags_hi = 2;
            g_gtos_mc_screen_mode_id[0] = 5;
            break;
        }
    }
    mc_enter_state(MC_STATE_SELECT_SLOT);
    return 0;
}

