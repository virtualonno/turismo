#ifndef REPLAY_FILE_H
#define REPLAY_FILE_H

/* One saved replay in a memory-card replay file. */
typedef struct ReplayDirEntry {
    char name[32];
    unsigned short first_block;
    unsigned short blocks;
    unsigned short car_id;
    unsigned char exec_mode;
    unsigned char mode_detail;
    unsigned char run_mode;
    unsigned char course;
    short after_course_padding;
    int time;
    int edc;                    /* calc_edc() over the replay's blocks */
} ReplayDirEntry;

/* fat[block] is the next block of the same replay, -1 after its last. */
#define REPLAY_BLOCK_FREE   0x400
#define REPLAY_SECTOR_SIZE  128

typedef struct ReplayDir {
    unsigned char count;
    unsigned char after_count_padding;
    unsigned short used_blocks;
    unsigned short total_blocks;
    unsigned short after_total_blocks_padding;
    ReplayDirEntry entries[64];
    short fat[1024];
} ReplayDir;

/* Head of a memory-card replay file; the replays' 128-byte blocks follow it.
   edc is calc_edc() over the whole header, taken with edc itself 0. */
typedef struct ReplayFileHeader {
    char title_frames[0x200];   /* card title frame ("SC") and icon frames */
    ReplayDir dir;
    int edc;
    char tail_padding[0x1780 - 0x170c];
} ReplayFileHeader;

int mc_replay_get_block(ReplayFileHeader *file, int entry_idx, int step);
void replay_dir_replace(ReplayFileHeader *file, char *name, int size, int idx, int car_id,
                        int course, int run_mode, int time, int exec_mode, int mode_detail);
void replay_dir_rename(ReplayFileHeader *file, char *name, int slot);

#include "replay_row.h"

#endif
