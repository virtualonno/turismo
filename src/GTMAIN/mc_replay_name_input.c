#include <stdio.h>
#include "keyboard_input.h"
#include "gtmain_internal.h"
#include "replay_file.h"
#include "gt_crt.h"
#include "gt_render.h"

enum {
    REPLAY_KB_CANCEL = -2,
    REPLAY_KB_ACTIVE = -1,
    REPLAY_KB_CONFIRM = 0
};

static int mc_replay_name_input(int pad)
{
    int r = REPLAY_KB_ACTIVE;
    switch (keyboard_input((KbState *)g_gtmain_replay_title_kb_state, (unsigned short *)pad)) {
    case REPLAY_KB_CANCEL:
        r = REPLAY_KB_CANCEL;
        break;
    case REPLAY_KB_CONFIRM:
        g_gtmain_replay_title_edited_flag = 1;
        r = REPLAY_KB_CONFIRM;
        break;
    }
    return r;
}
asm("\t.globl\treplay_name_input\nreplay_name_input = mc_replay_name_input\n");

/* Memory-card replay file: the first free block from block on, -1 when none is. */

int mc_replay_find_free_block(ReplayFileHeader *file, int block)
{
    ReplayDir *dir = &file->dir;

    for (; block < 1024; block++) {
        if (dir->fat[block] == REPLAY_BLOCK_FREE) {
            return block;
        }
    }
    return -1;
}

/* Replay directory in the memory-card buffer: fills in the entry for one slot. */


void mc_replay_entry_set(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode,
                         int course, int time, int exec_mode, int mode_detail, int edc)
{
    char *dir = card_buf + 512;
    int off = slot * 52;
    ReplayDirEntry *entry = (ReplayDirEntry *)(dir + off + 8);

    entry->first_block = first_block;
    entry->blocks = blocks;
    entry->car_id = car_id;
    entry->run_mode = run_mode;
    entry->course = course;
    entry->time = time;
    entry->exec_mode = exec_mode;
    entry->mode_detail = mode_detail;
    entry->edc = edc;
    crt_strcpy(dir + (off + 8), name);
}

/* Sets the name of one replay in a memory-card replay file's directory. */


void mc_replay_entry_rename(ReplayFileHeader *file, int index, char *name)
{
    ReplayDir *dir = &file->dir;

    crt_strcpy(dir->entries[index].name, name);
}

/* Inserts a replay of size bytes into the memory-card replay directory at idx: shifts the later
 * entries up, chains free blocks for it, saves the replay and stores its EDC checksum. */

extern void mc_replay_entry_set(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode,
                                int course, int time, int exec_mode, int mode_detail, int edc);
void mc_replay_entry_insert(char *card_buf, int size, char *name, int p_idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    int idx = p_idx;
    ReplayDir *dir = &((ReplayFileHeader *)card_buf)->dir;
    int blocks;
    int i;
    int first, cur, rem;

    blocks = ((size + 127) & -128) / 128;
    i = dir->count;
    if (i > idx) {
        int prev = i;
        do {
            i = prev - 1;
            mc_replay_entry_set(card_buf, prev,
                                dir->entries[i].first_block, dir->entries[i].blocks,
                                dir->entries[prev - 1].name,
                                dir->entries[i].car_id, dir->entries[i].run_mode,
                                dir->entries[i].course, dir->entries[i].time,
                                dir->entries[i].exec_mode, dir->entries[i].mode_detail,
                                dir->entries[i].edc);
            prev = i;
        } while (prev > idx);
    }
    first = mc_replay_find_free_block((ReplayFileHeader *)card_buf, 0);
    cur = first;
    rem = blocks;
    if (blocks > 0) {
        do {
            int next = mc_replay_find_free_block((ReplayFileHeader *)card_buf, cur + 1);
            printf("next found %d\n", next);
            if (rem == 1) {
                dir->fat[cur] = -1;
            } else {
                dir->fat[cur] = next;
            }
            cur = next;
            rem--;
        } while (rem > 0);
    }
    mc_replay_entry_set(card_buf, idx, first, blocks, name, car_id, run_mode, course, time, exec_mode, mode_detail, 0);
    dir->count += 1;
    dir->used_blocks += blocks;
    i = (int)(card_buf + sizeof(ReplayFileHeader));
    save_replay_buffer((char *)i);
    dir->entries[idx].edc = compute_edc_checksum((unsigned char *)i, blocks << 7);
}

/* Replay directory: deletes one replay, freeing its blocks and moving the later entries down. */


void mc_replay_entry_delete(ReplayFileHeader *file, int slot)
{
    int count;
    ReplayDir *dir;
    int block;
    unsigned short blocks;
    int next;

    count = file->dir.count;
    dir = &file->dir;
    if (slot < count) {
        block = dir->entries[slot].first_block;
        blocks = dir->entries[slot].blocks;
        next = dir->fat[block];
        dir->fat[block] = REPLAY_BLOCK_FREE;
        while (next != -1) {
            block = next;
            next = dir->fat[block];
            dir->fat[block] = REPLAY_BLOCK_FREE;
        }
        if (slot < count - 1) {
            int last = count - 1;
            do {
                mc_replay_entry_set(
                    file,
                    slot,
                    dir->entries[slot + 1].first_block,
                    dir->entries[slot + 1].blocks,
                    dir->entries[slot + 1].name,
                    dir->entries[slot + 1].car_id,
                    dir->entries[slot + 1].run_mode,
                    dir->entries[slot + 1].course,
                    dir->entries[slot + 1].time,
                    dir->entries[slot + 1].exec_mode,
                    dir->entries[slot + 1].mode_detail,
                    dir->entries[slot + 1].edc
                );
                slot++;
            } while (slot < last);
        }
        dir->count--;
        dir->used_blocks -= blocks;
    }
}

static void mc_replay_entry_replace(int card_buf, int name, int size, int idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    mc_replay_entry_delete(card_buf, idx);
    mc_replay_entry_insert(card_buf, size, name, idx, car_id, course, run_mode, time, exec_mode, mode_detail);
}
asm("\t.globl\treplay_dir_replace\nreplay_dir_replace = mc_replay_entry_replace\n");

int mc_replay_get_block(char *buf, int entry_idx, int block_idx)
{
    struct Sub *p = (struct Sub *)(buf + 512);
    int cur = p->items[entry_idx].next;
    int i;
    for (i = 0; i < block_idx; i++) {
        cur = p->tbl[cur];
        if (cur == -1) {
            return -1;
        }
    }
    return cur;
}
asm("\t.globl\treplay_fat_nth_sector\nreplay_fat_nth_sector = mc_replay_get_block\n");

/* Renames a replay in a memory-card replay file, taking the name before the index. */


static void mc_replay_rename_slot(ReplayFileHeader *file, char *name, int index)
{
    mc_replay_entry_rename(file, index, name);
}
asm("\t.globl\treplay_dir_rename\nreplay_dir_rename = mc_replay_rename_slot\n");
