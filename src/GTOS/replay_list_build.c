#include "mc_screen_enums.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "gtos_internal.h"

#ifndef VERSION_US
#ifndef VERSION_EU
#include <stdio.h>

extern char g_gtos_replay_list_menu_state[];
extern struct ScrollMenuItem *g_gtos_replay_list_items;
extern short g_gtos_replay_need_sectors;
extern signed char g_gtos_replay_list_dirty;
extern signed char g_gtos_replay_delete_chord;
extern int g_gtos_replay_delete_tint;
extern int g_gtos_replay_normal_mode;
extern int g_gtos_replay_delete_filter;
extern char g_gtos_replay_delete_anim[];
extern char *g_gtos_replay_header_ptr, *g_gtos_replay_card_buf_ptr;
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);

int replay_list_build(char *buffer, int size, int mode, int execMode, int course, int runMode)
{
    int n = 0;
    int i = 0;
    int kind = REPLAY_ROW_ENTRY_DISABLED;
    int count, freeBlocks, blocks, total, cursor;
    ReplayDir *header;

    size = (size + 127) & -128;
    g_gtos_replay_delete_chord = 0;
    *(char *)&g_gtos_replay_delete_tint = 0;
    *(char *)&g_gtos_replay_delete_filter = 0;
    *(char *)&g_gtos_replay_normal_mode = 0;
    g_gtos_replay_delete_anim[0] = 0;
    g_gtos_replay_card_buf_ptr = buffer;
    g_gtos_replay_header_ptr = buffer + 512;
    g_gtos_replay_list_items = (struct ScrollMenuItem *)(buffer + 0x1e000);
    g_gtos_replay_need_sectors = size / 128;
    header = (ReplayDir *)(buffer + 512);
    freeBlocks = header->total_blocks - header->used_blocks;
    count = header->count;
    for (; i < count; ++i) {
        g_gtos_replay_list_items[n].flags = 8;
        blocks = ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].blocks;
        switch (mode) {
        case MC_REPLAY_OP_LOAD_GHOST:
            kind = (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].exec_mode != execMode) | (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].course != course) | (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].run_mode != runMode);
            printf(" %d : exec mode %d\n", i, ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].exec_mode);
            printf("      run mode %d\n", ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].run_mode);
            printf("      course %d\n", ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].course);
            break;
        case MC_REPLAY_OP_DELETE:
        case MC_REPLAY_OP_RENAME:
        case MC_REPLAY_OP_LOAD:
            kind = REPLAY_ROW_ENTRY_OK;
            break;
        case MC_REPLAY_OP_SAVE:
            total = freeBlocks + blocks;
            kind = total < g_gtos_replay_need_sectors;
            break;
        }
        g_gtos_replay_list_items[n].param = kind;
        ++n;
    }
    cursor = n - 1;
    switch (mode) {
    case MC_REPLAY_OP_SAVE:
        if (n < 64) {
            g_gtos_replay_list_items[n].flags = 8;
            if (freeBlocks >= g_gtos_replay_need_sectors) {
                kind = REPLAY_ROW_NEW_FILE;
            } else {
                kind = REPLAY_ROW_NEW_FILE_FULL;
            }
            g_gtos_replay_list_items[n++].param = kind;
            ++cursor;
        }
        break;
    case MC_REPLAY_OP_DELETE:
    case MC_REPLAY_OP_RENAME:
        if (g_gtos_replay_list_dirty) {
            g_gtos_replay_list_items[n].flags = 8;
            g_gtos_replay_list_items[n++].param = REPLAY_ROW_OK;
        }
        cursor = n;
        break;
    case MC_REPLAY_OP_LOAD:
    case MC_REPLAY_OP_LOAD_GHOST:
    default:
        cursor = 0;
        break;
    }
    g_gtos_replay_list_items[n].flags = 8;
    g_gtos_replay_list_items[n++].param = REPLAY_ROW_EXIT;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->count = n;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->rows = n < 4 ? n : 3;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->items = g_gtos_replay_list_items;
    scroll_menu_reset_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected = cursor;
    return scroll_menu_sync_previous_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
}
#endif
#endif
