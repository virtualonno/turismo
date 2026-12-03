/* Shared Western (US/EU) replay list builder included by
 * replay_list_build_us.c and replay_list_build_eu.c with regional symbol macros. */
#include <stdio.h>
#include "replay_file.h"
#include "scroll_menu.h"

void scroll_menu_reset_gtos(struct ScrollMenu *menu);
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);

int RLB_FUNC(char *buffer, int size, int mode, int execMode, int course, int runMode)
{
    int n = 0;
    int i = 0;
    int kind = 1;
    int count, freeBlocks, blocks, total, cursor;
    ReplayDir *header;

    size = (size + 127) & -128;
    *(char *)&RLB_DELETE_MODE = 0;
    *(char *)&RLB_DELETE_TINT = 0;
    *(char *)&RLB_DIM_INELIGIBLE = 0;
    *(char *)&RLB_DELETE_CONFIRM = 0;
    RLB_DELETE_ANIM_BYTE = 0;
    RLB_WORK_BUF = buffer;
    RLB_HEADER_PTR = (struct ReplayHeader *)(buffer + 512);
    RLB_ENTRIES = (int)(buffer + 0x1e000);
    RLB_NEED_SECTORS = size / 128;
    header = (ReplayDir *)(buffer + 512);
    freeBlocks = header->total_blocks - header->used_blocks;
    count = header->count;
    for (; i < count; ++i) {
        ((struct ScrollMenuItem *)RLB_ENTRIES)[n].flags = 8;
        blocks = ((ReplayDir *)RLB_HEADER_PTR)->entries[i].blocks;
        switch (mode) {
        case 4:
            kind = (((ReplayDir *)RLB_HEADER_PTR)->entries[i].exec_mode != execMode) | (((ReplayDir *)RLB_HEADER_PTR)->entries[i].course != course) | (((ReplayDir *)RLB_HEADER_PTR)->entries[i].run_mode != runMode);
            printf(" %d : exec mode %d\n", i, ((ReplayDir *)RLB_HEADER_PTR)->entries[i].exec_mode);
            printf("      run mode %d\n", ((ReplayDir *)RLB_HEADER_PTR)->entries[i].run_mode);
            printf("      course %d\n", ((ReplayDir *)RLB_HEADER_PTR)->entries[i].course);
            break;
        case 1:
        case 2:
        case 3:
            kind = 0;
            break;
        case 0:
            total = freeBlocks + blocks;
            kind = total < RLB_NEED_SECTORS;
            break;
        }
        ((struct ScrollMenuItem *)RLB_ENTRIES)[n].param = kind;
        ++n;
    }
    cursor = n - 1;
    switch (mode) {
    case 0:
        if (n < 64) {
            ((struct ScrollMenuItem *)RLB_ENTRIES)[n].flags = 8;
            if (freeBlocks >= RLB_NEED_SECTORS) {
                kind = 2;
            } else {
                kind = 3;
            }
            ((struct ScrollMenuItem *)RLB_ENTRIES)[n++].param = kind;
            ++cursor;
        }
        break;
    case 1:
    case 2:
        if (RLB_HAS_NEW_SLOT) {
            ((struct ScrollMenuItem *)RLB_ENTRIES)[n].flags = 8;
            ((struct ScrollMenuItem *)RLB_ENTRIES)[n++].param = 5;
        }
        cursor = n;
        break;
    case 3:
    case 4:
    default:
        cursor = 0;
        break;
    }
    ((struct ScrollMenuItem *)RLB_ENTRIES)[n].flags = 8;
    ((struct ScrollMenuItem *)RLB_ENTRIES)[n++].param = 4;
    ((struct ScrollMenu *)RLB_MENU)->count = n;
    ((struct ScrollMenu *)RLB_MENU)->rows = n < 4 ? n : 3;
    ((struct ScrollMenu *)RLB_MENU)->items = (struct ScrollMenuItem *)RLB_ENTRIES;
    scroll_menu_reset_gtos((struct ScrollMenu *)RLB_MENU);
    ((struct ScrollMenu *)RLB_MENU)->selected = cursor;
    return scroll_menu_sync_previous_gtos((struct ScrollMenu *)RLB_MENU);
}
