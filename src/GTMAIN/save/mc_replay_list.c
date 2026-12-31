#include <sys/types.h>
#include <stdio.h>
#include "../keyboard_input.h"
#include "../menu_scroll.h"
#include "replay/replay_file.h"
#include "../replay_list_mode.h"
#include "../gtmain_internal.h"
#include "memcard/memcard_decls.h"
#include "memcard/mc_screen_enums.h"
#include "../gtmain_domain_decls.h"


enum {
    REPLAY_ITEM_FILE = 0,
    REPLAY_ITEM_CANCEL = 4
};

int mc_replay_save_input(unsigned short *input, ReplayFileHeader *replay_file, int replay_size)
{
    int result = MC_SEL_NONE;
    int index;
    unsigned int type;
    int sound;

    if ((*(unsigned char *)g_gtmain_replay_list_delete_timer) != 0) {
        result = MC_SEL_DELETE_MODE;
        if (--(*(unsigned char *)g_gtmain_replay_list_delete_timer) == 0) {
            printf("delete<%d>\n", replay_list_menu.selected);
            mc_replay_entry_delete(replay_file, replay_list_menu.selected);
            mc_build_replay_list((char *)replay_file, replay_size, REPLAY_LIST_SAVE, 0, 0, 0);
            (*(char *)&g_gtmain_replay_list_delete_active) = 1;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 1;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 1;
            (*(char *)&g_gtmain_replay_list_normal_select) = 0;
        }
    } else {
        if ((input[1] & REPLAY_DELETE_CHORD) == REPLAY_DELETE_CHORD) {
            (*(char *)&g_gtmain_replay_list_delete_active) = 1;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 1;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 1;
            (*(char *)&g_gtmain_replay_list_normal_select) = 0;
        } else {
            (*(char *)&g_gtmain_replay_list_delete_active) = 0;
            (*(char *)&g_gtmain_replay_list_delete_pulse) = 0;
            (*(char *)&g_gtmain_replay_list_dim_slots) = 0;
            (*(char *)&g_gtmain_replay_list_normal_select) = 1;
        }
        index = scroll_menu_input(&replay_list_menu, (unsigned short *)(input));
        switch (index) {
        case SCROLL_MENU_CANCEL:
            result = MC_SEL_CANCEL;
            break;
        case SCROLL_MENU_NONE:
            if ((*(char *)&g_gtmain_replay_list_delete_active))
                result = MC_SEL_DELETE_MODE;
            break;
        default:
            type = g_gtmain_replay_list_items_ptr[index].param;
            if ((*(char *)&g_gtmain_replay_list_delete_active)) {
                if (type < 2) {
                    (*(unsigned char *)g_gtmain_replay_list_delete_timer) = 16;
                    sound = MENU_SFX_SLIDE;
                } else if (type == REPLAY_ITEM_CANCEL) {
                    result = MC_SEL_REPLAY_ABORT;
                    break;
                } else {
                    sound = MENU_SFX_ERROR;
                }
                result = MC_SEL_DELETE_MODE;
                menu_play_sfx(sound);
            } else {
                if (type == REPLAY_ITEM_FILE) {
                    result = replay_list_menu.selected;
                    (*(short *)&g_gtmain_replay_list_selected_idx) = result;
                } else if (type == 2) {
                    result = replay_list_menu.selected;
                    (*(short *)&g_gtmain_replay_list_selected_idx) = -1;
                } else if (type == REPLAY_ITEM_CANCEL) {
                    result = MC_SEL_REPLAY_ABORT;
                } else {
                    menu_play_sfx(MENU_SFX_ERROR);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}

void replay_list_clear_dirty(void)
{
    *(char *)&g_gtmain_replay_title_edited_flag = 0;
}

int mc_replay_delete_input(unsigned short *input, ReplayFileHeader *replay_file)
{
    unsigned char *timer;
    int count;
    int one;
    int result;
    int selected;
    unsigned char kind;

    timer = (unsigned char *)g_gtmain_replay_list_delete_timer;
    count = *timer;
    one = 1;
    *(char *)&g_gtmain_replay_list_delete_active = one;
    *(char *)&g_gtmain_replay_list_delete_pulse = one;
    *(char *)&g_gtmain_replay_list_dim_slots = one;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    result = -3;
    if (count != 0) {
        count--;
        *timer = count;
        if ((count & 0xff) == 0) {
            printf("delete<%d>\n", replay_list_menu.selected);
            mc_replay_entry_delete(replay_file, replay_list_menu.selected);
            mc_build_replay_list((char *)replay_file, 0, REPLAY_LIST_DELETE, 0, 0, 0);
        }
    } else {
        selected = scroll_menu_input(&replay_list_menu, input);
        if (selected == -2) {
            result = -2;
        } else if (selected != -1) {
            kind = g_gtmain_replay_list_items_ptr[selected].param;
            if ((unsigned char)((unsigned int)kind < 2) != 0) {
                *timer = 0x10;
                *(char *)&g_gtmain_replay_title_edited_flag = one;
                menu_play_sfx(MENU_SFX_SLIDE);
            } else if (kind == 5) {
                result = 0x41;
            } else {
                result = 0x40;
            }
            printf("select %d\n", result);
        }
    }
    return result;
}

int mc_replay_rename_input(unsigned short *input, void *unused_buf)
{
    int ret = -1;
    int sel;
    unsigned char kind;

    *(char *)&g_gtmain_replay_list_delete_active = 1;
    *(char *)&g_gtmain_replay_list_delete_pulse = 1;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input(&replay_list_menu, input);
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        kind = g_gtmain_replay_list_items_ptr[sel].param;
        if (kind < 2) {
            *(short *)&g_gtmain_replay_list_selected_idx = sel;
            ret = sel;
        } else if (kind == 5) {
            ret = 0x41;
        } else {
            ret = 0x40;
        }
        printf("select %d\n", ret);
    }
    return ret;
}

int replay_load_list_input(void *input, void *unused)
{
    int ret = -1;
    int sel;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input(&replay_list_menu, (unsigned short *)(input));
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        if (g_gtmain_replay_list_items_ptr[sel].param < 2) {
            ret = sel;
        } else {
            ret = 0x40;
        }
        printf("select %d\n", ret);
    }
    return ret;
}

int mc_replay_load_input(unsigned short *input, void *unused_buf)
{
    int ret;
    int selected;
    unsigned char kind;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 0;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    ret = -1;
    selected = scroll_menu_input(&replay_list_menu, input);
    if (selected == -2) {
        ret = -2;
    } else if (selected != ret) {
        kind = g_gtmain_replay_list_items_ptr[selected].param;
        if (kind == REPLAY_ITEM_FILE) {
            ret = selected;
        } else if (kind == REPLAY_ITEM_CANCEL) {
            ret = 0x40;
        } else {
            menu_play_sfx(MENU_SFX_ERROR);
        }
        printf("select %d\n", ret);
    }
    return ret;
}

void mc_replay_name_init(void)
{
    int idx;
    gtmain_keyboard_state_init((KbState *)g_gtmain_replay_title_kb_state, 31, 256, g_gtmain_kb_text_buffer);
    idx = g_gtmain_replay_list_selected_idx;
    if (idx >= 0) {
        keyboard_set_text((KbState *)g_gtmain_replay_title_kb_state, g_gtmain_mc_replay_header_ptr + (idx * 52 + 8));
    }
}
