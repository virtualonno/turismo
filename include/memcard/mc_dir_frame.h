#ifndef MC_DIR_FRAME_H
#define MC_DIR_FRAME_H

/* Head of a memory card directory frame: sectors 1..15 describe blocks 1..15 (64 sectors each). */
typedef struct McDirFrame {
    int state;      /* 0x51: first block of a file */
    int size;
    short next;     /* next block of the file, -1 after its last */
    char name[22];
} McDirFrame;

/* Operations on raw memory-card directory frame tables (15 blocks) and sectors. */
extern int heap_largest_free(McDirFrame *dir, char *name);
int mc_find_dir_entry(McDirFrame *entries, const char *name);
int mc_read_dir_frames(McDirFrame *dir);
int mc_resolve_sector(McDirFrame *dir, char *name, int sector);
int mc_read_sector(long sector, unsigned char *buf);
int mc_write_raw_sector(long sector, unsigned char *buf);

#endif
