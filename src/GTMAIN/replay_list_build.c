#include <stdio.h>
#include "replay_file.h"
#include "scroll_menu.h"
#include "gtmain_internal.h"
#include "replay_list_mode.h"

extern int g_gtmain_mc_replay_list_visible;
extern int g_gtmain_mc_replay_list_items_ptr;
extern short g_gtmain_replay_need_sectors;

struct ScrollMenu;
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

int mc_build_replay_list(char *buf, int size, int mode, int exec_mode, int course, int run_mode)
{
    int count = 0;
    int i = 0;
    int status = REPLAY_ROW_ENTRY_DISABLED;
    int free_sectors;
    int n;
    int selected;
    int visible;
    ReplayDir *directory;

    size = (size + 127) & ~127;
    g_gtmain_replay_list_delete_active = 0;
    *(signed char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(signed char *)&g_gtmain_replay_list_dim_slots = 0;
    *(signed char *)&g_gtmain_replay_list_normal_select = 0;
    g_gtmain_replay_list_delete_timer[0] = 0;
    g_gtmain_mc_replay_buf_ptr = buf;
    g_gtmain_mc_replay_header_ptr = buf + 512;
    g_gtmain_replay_list_items_ptr = (struct ScrollMenuItem *)(buf + 0x1e000);
    g_gtmain_replay_need_sectors = size / 128;

    directory = (ReplayDir *)(buf + 512);
    free_sectors = directory->total_blocks - directory->used_blocks;
    n = directory->count;

    for (; i < n; i++) {
        int sectors;

        g_gtmain_replay_list_items_ptr[count].flags = 8;
        sectors = ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].blocks;
        switch (mode) {
        case REPLAY_LIST_GHOST:
            status = (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].exec_mode != exec_mode) |
                     (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].course != course) |
                     (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].run_mode != run_mode);
            printf(" %d : exec mode %d\n", i, ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].exec_mode);
            printf("      run mode %d\n", ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].run_mode);
            printf("      course %d\n", ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].course);
            break;
        case REPLAY_LIST_DELETE:
        case REPLAY_LIST_EDIT:
        case REPLAY_LIST_LOAD:
            status = REPLAY_ROW_ENTRY_OK;
            break;
        case REPLAY_LIST_SAVE:
            if (free_sectors + sectors < g_gtmain_replay_need_sectors) {
                status = REPLAY_ROW_ENTRY_DISABLED;
            } else {
                status = REPLAY_ROW_ENTRY_OK;
            }
            break;
        }
        g_gtmain_replay_list_items_ptr[count].param = status;
        count++;
    }

    selected = count - 1;
    switch (mode) {
    case REPLAY_LIST_SAVE:
        if (count < 64) {
            g_gtmain_replay_list_items_ptr[count].flags = 8;
            status = REPLAY_ROW_NEW_FILE_FULL;
            if (free_sectors >= g_gtmain_replay_need_sectors) {
                status = REPLAY_ROW_NEW_FILE;
            }
            g_gtmain_replay_list_items_ptr[count].param = status;
            count++;
            selected++;
        }
        break;
    case REPLAY_LIST_DELETE:
    case REPLAY_LIST_EDIT:
        if (*(signed char *)&g_gtmain_replay_title_edited_flag) {
            g_gtmain_replay_list_items_ptr[count].flags = 8;
            g_gtmain_replay_list_items_ptr[count].param = REPLAY_ROW_OK;
            count++;
        }
        selected = count;
        break;
    case REPLAY_LIST_LOAD:
    case REPLAY_LIST_GHOST:
    default:
        selected = 0;
        break;
    }

    g_gtmain_replay_list_items_ptr[count].flags = 8;
    g_gtmain_replay_list_items_ptr[count].param = REPLAY_ROW_EXIT;
    count++;
    g_gtmain_mc_replay_list_menu[0] = count;
    visible = count;
    if (visible >= 4) {
        visible = 3;
    }
    *(signed char *)&g_gtmain_mc_replay_list_visible = visible;
    g_gtmain_mc_replay_list_items_ptr = (int)g_gtmain_replay_list_items_ptr;
    scroll_menu_reset_gtmain(g_gtmain_mc_replay_list_menu);
    g_gtmain_mc_replay_list_cursor[0] = selected;
    return scroll_menu_sync_previous_gtmain(g_gtmain_mc_replay_list_menu);
}
