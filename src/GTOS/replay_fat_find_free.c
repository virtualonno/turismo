#include "gtos_internal.h"
#include "gt_crt.h"
#include "replay_file.h"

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
    char *dir = card_buf + 512;
    int off = slot * 52;
    struct ReplayDirEntry *entry = (struct ReplayDirEntry *)(dir + off + 8);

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
