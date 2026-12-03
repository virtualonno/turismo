#include "menu_scroll.h"
#include <sys/types.h>
#include <stdio.h>
#include "gtmain_internal.h"
#include "replay_file.h"

/* Held two-button chord (in PadState.held, input[1]) that enables delete mode. */
#define REPLAY_DELETE_CHORD 0x0c00

typedef struct {
    unsigned char lead_reserved;
    unsigned char entry_kind;
    unsigned char tail_reserved[6];
} ReplayListItemEntry;

int mc_build_replay_list(char *buf, int size, int mode, int exec_mode, int course, int run_mode);
void mc_replay_entry_delete(ReplayFileHeader *file, int slot);


int mc_replay_save_input(unsigned short *input, int replay_file, int replay_size)
{
    int result = -1;
    int index;
    unsigned int type;
    int sound;

    if ((*(unsigned char *)g_gtmain_replay_list_delete_timer) != 0) {
        result = -3;
        if (--(*(unsigned char *)g_gtmain_replay_list_delete_timer) == 0) {
            printf("delete<%d>\n", g_gtmain_mc_replay_list_cursor[0]);
            mc_replay_entry_delete(replay_file, g_gtmain_mc_replay_list_cursor[0]);
            mc_build_replay_list(replay_file, replay_size, 0, 0, 0, 0);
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
        index = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
        switch (index) {
        case -2:
            result = -2;
            break;
        case -1:
            if ((*(char *)&g_gtmain_replay_list_delete_active))
                result = -3;
            break;
        default:
            type = ((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[index].entry_kind;
            if ((*(char *)&g_gtmain_replay_list_delete_active)) {
                if (type < 2) {
                    (*(unsigned char *)g_gtmain_replay_list_delete_timer) = 16;
                    sound = 1;
                } else if (type == 4) {
                    result = 0x40;
                    break;
                } else {
                    sound = 6;
                }
                result = -3;
                menu_play_sfx_gtmain(sound);
            } else {
                if (type == 0) {
                    result = g_gtmain_mc_replay_list_cursor[0];
                    (*(short *)&g_gtmain_replay_list_selected_idx) = result;
                } else if (type == 2) {
                    result = g_gtmain_mc_replay_list_cursor[0];
                    (*(short *)&g_gtmain_replay_list_selected_idx) = -1;
                } else if (type == 4) {
                    result = 0x40;
                } else {
                    menu_play_sfx_gtmain(6);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}


static void mc_replay_clear_modified(void)
{
    *(char *)&g_gtmain_replay_title_edited_flag = 0;
}
asm("\t.globl\treplay_list_clear_dirty\nreplay_list_clear_dirty = mc_replay_clear_modified\n");


int mc_replay_delete_input(int input, int replay_file)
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
            printf((int)"delete<%d>\n", g_gtmain_mc_replay_list_cursor[0]);
            mc_replay_entry_delete(replay_file, g_gtmain_mc_replay_list_cursor[0]);
            mc_build_replay_list(replay_file, 0, 1, 0, 0, 0);
        }
    } else {
        selected = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
        if (selected == -2) {
            result = -2;
        } else if (selected != -1) {
            kind = ((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[selected].entry_kind;
            if ((unsigned char)((unsigned int)kind < 2) != 0) {
                *timer = 0x10;
                *(char *)&g_gtmain_replay_title_edited_flag = one;
                menu_play_sfx_gtmain(1);
            } else if (kind == 5) {
                result = 0x41;
            } else {
                result = 0x40;
            }
            printf((int)"select %d\n", result);
        }
    }
    return result;
}


int mc_replay_rename_input(int input)
{
    int ret = -1;
    int sel;
    unsigned char kind;

    *(char *)&g_gtmain_replay_list_delete_active = 1;
    *(char *)&g_gtmain_replay_list_delete_pulse = 1;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        kind = ((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[sel].entry_kind;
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


int mc_replay_select_input(int input)
{
    int ret = -1;
    int sel;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 1;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    sel = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (sel == -2) {
        ret = -2;
    } else if (sel != -1) {
        if (((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[sel].entry_kind < 2) {
            ret = sel;
        } else {
            ret = 0x40;
        }
        printf("select %d\n", ret);
    }
    return ret;
}


int mc_replay_load_input(int input)
{
    int ret;
    int selected;
    unsigned char kind;

    *(char *)&g_gtmain_replay_list_delete_active = 0;
    *(char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(char *)&g_gtmain_replay_list_dim_slots = 0;
    *(char *)&g_gtmain_replay_list_normal_select = 0;
    ret = -1;
    selected = scroll_menu_input((struct ScrollMenu *)g_gtmain_mc_replay_list_menu, (unsigned short *)(input));
    if (selected == -2) {
        ret = -2;
    } else if (selected != ret) {
        kind = ((ReplayListItemEntry *)g_gtmain_replay_list_items_ptr)[selected].entry_kind;
        if (kind == 0) {
            ret = selected;
        } else if (kind == 4) {
            ret = 0x40;
        } else {
            menu_play_sfx_gtmain(6);
        }
        printf((int)"select %d\n", ret);
    }
    return ret;
}

#ifdef VERSION_US
asm("\t.globl\treplay_save_list_input\nreplay_save_list_input = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input_us\nreplay_rename_list_input_us = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input_us\nreplay_load_list_input_us = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#elif defined(VERSION_EU)
asm("\t.globl\treplay_save_list_input_eu\nreplay_save_list_input_eu = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input_eu\nreplay_rename_list_input_eu = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input_eu\nreplay_load_list_input_eu = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#else
asm("\t.globl\treplay_save_list_input\nreplay_save_list_input = mc_replay_save_input\n"
    "\t.globl\treplay_delete_list_input\nreplay_delete_list_input = mc_replay_delete_input\n"
    "\t.globl\treplay_rename_list_input\nreplay_rename_list_input = mc_replay_rename_input\n"
    "\t.globl\treplay_load_list_input\nreplay_load_list_input = mc_replay_select_input\n"
    "\t.globl\treplay_ghost_list_input\nreplay_ghost_list_input = mc_replay_load_input\n");
#endif
