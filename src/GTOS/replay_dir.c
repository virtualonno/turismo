#include <sys/types.h>
#include <stdio.h>
#include "gtos_state.h"
#include "gt_crt.h"
#include "gt_render.h"
#include "replay_file.h"
#include "gtos_internal.h"

int replay_fat_find_free(ReplayFileHeader *buf, int sector)
{
    ReplayDir *dir = &buf->dir;
    for (; sector < 1024; sector++) {
        if (dir->fat[sector] == REPLAY_BLOCK_FREE) {
            return sector;
        }
    }
    return -1;
}

/* Replay directory in the memory-card buffer: fills in the entry for one slot. */

void replay_dir_set_entry(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode,
                          int course, int time, int exec_mode, int mode_detail, int edc)
{
    char *dir = (char *)&((ReplayFileHeader *)card_buf)->dir;
    int off = slot * sizeof(ReplayDirEntry);
    ReplayDirEntry *entry = (ReplayDirEntry *)(dir + off + offsetof(ReplayDir, entries));

    entry->first_block = first_block;
    entry->blocks = blocks;
    entry->car_id = car_id;
    entry->run_mode = run_mode;
    entry->course = course;
    entry->time = time;
    entry->exec_mode = exec_mode;
    entry->mode_detail = mode_detail;
    entry->edc = edc;
    crt_strcpy(dir + (off + offsetof(ReplayDir, entries)), name);
}

/* Replay directory: sets one replay's name. */

void replay_dir_set_name(ReplayFileHeader *file, int slot, char *name)
{
    ReplayDir *dir = &file->dir;

    crt_strcpy(dir->entries[slot].name, name);
}

/* Replay directory: inserts a replay at one slot, chaining free blocks for its data. */

void replay_dir_set_entry(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode, int course, int time, int exec_mode, int mode_detail, int edc);
void replay_copy_out(char *buf);
unsigned int calc_edc(const unsigned char *buf, unsigned int len);

void replay_dir_insert(char *card_buf, int size, char *name, int p_slot, int car_id, int course, int run_mode,
                       int time, int exec_mode, int mode_detail)
{
    int slot = p_slot;
    ReplayDir *dir = &((ReplayFileHeader *)card_buf)->dir;
    int blocks;
    int i;
    int first, cur, rem;

    blocks = ((size + 127) & -128) / 128;
    i = dir->count;
    if (i > slot) {
        int prev = i;
        do {
            i = prev - 1;
            replay_dir_set_entry(card_buf, prev, dir->entries[i].first_block, dir->entries[i].blocks,
                                 dir->entries[prev - 1].name, dir->entries[i].car_id, dir->entries[i].run_mode,
                                 dir->entries[i].course, dir->entries[i].time, dir->entries[i].exec_mode,
                                 dir->entries[i].mode_detail, dir->entries[i].edc);
            prev = i;
        } while (prev > slot);
    }
    first = replay_fat_find_free((ReplayFileHeader *)card_buf, 0);
    cur = first;
    rem = blocks;
    if (blocks > 0) {
        do {
            int next = replay_fat_find_free((ReplayFileHeader *)card_buf, cur + 1);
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
    replay_dir_set_entry(card_buf, slot, first, blocks, name, car_id, run_mode, course, time, exec_mode,
                         mode_detail, 0);
    dir->count += 1;
    dir->used_blocks += blocks;
    i = (int)(card_buf + sizeof(ReplayFileHeader));
    replay_copy_out((char *)i);
    dir->entries[slot].edc = calc_edc((char *)i, blocks << 7);
}

/* Replay directory: deletes one replay, freeing its blocks and moving the later entries down. */

void replay_dir_delete(ReplayFileHeader *file, int slot)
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
                replay_dir_set_entry(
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

/* Replay data and directory staging in the memory-card buffer. */

void replay_dir_replace(int card_buf, int name, int size, int idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    replay_dir_delete(card_buf, idx);
    replay_dir_insert(card_buf, size, name, idx, car_id, course, run_mode, time, exec_mode, mode_detail);
}

int mc_replay_get_block(char *buf, int entry_idx, int step)
{
    ReplayDir *p = &((ReplayFileHeader *)buf)->dir;
    int cur = p->entries[entry_idx].first_block;
    int i;
    for (i = 0; i < step; i++) {
        cur = p->fat[cur];
        if (cur == -1) {
            return -1;
        }
    }
    return cur;
}

/* Replay directory: renames one replay. */

void replay_dir_rename(ReplayFileHeader *file, char *name, int slot)
{
    replay_dir_set_name(file, slot, name);
}

/* Replay file header check: the EDC over the header, kept in the header. */

void replay_header_set_edc(ReplayFileHeader *header)
{
    int edc;

    printf("---- replay file set edc ----\n");
    header->edc = 0;
    edc = calc_edc(header, sizeof(ReplayFileHeader));
    header->edc = edc;
    printf("    header edc<%x>\n", edc);
}

int replay_header_verify_edc(ReplayFileHeader *header)
{
    int edc;
    int result;

    printf("---- replay file all load ----\n");
    edc = header->edc;
    header->edc = 0;
    if (edc == calc_edc(header, sizeof(ReplayFileHeader))) {
        header->edc = edc;
        printf("    header edc<%x>\n", edc);
        result = 0;
    } else {
        printf("    header edc error.\n");
        result = -1;
    }
    return result;
}

#if defined(VERSION_US) || defined(VERSION_EU)
char *k_gtos_course_id_strs_normal[9] = {
    "testline", "mountain", "short", "shortway", "autumn", "test_in2", "highway", "circuit", 0
};
char *k_gtos_course_id_strs_hifi[4] = {
    "hifi_shortway", "hifi_highway", "hifi_outbahn", 0
};
#endif
