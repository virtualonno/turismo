#ifndef GT_REPLAY_DECLS_H
#define GT_REPLAY_DECLS_H

#include "replay/replay_file.h"

/* A held replay: header fields, then the recording; its stored
   size is 0x356 + length rounded up to 4.  A 2P battle keeps one per player. */
typedef struct {
    int time;
    unsigned char header_before_mode[0x331 - 4];
    unsigned char mode;         /* game mode */
    unsigned char between_mode_and_length[0x34c - 0x332];
    unsigned short length;
    unsigned char recording_body[0x2354 - 0x34e];
} Replay;
struct GTScreenDescriptor;

extern void gtmain_replay_usage_bar_draw(unsigned int *ot, int x, int y, int alpha, int index, int saving);
extern void replay_dir_delete(ReplayFileHeader *file, int slot);
extern struct GTScreenDescriptor g_gtos_replay_theater_screen;
extern char g_gtos_replay_selected_blocks_eu[];
extern signed char g_gtmain_eu_mc_replay_max_blocks;
extern char g_gtmain_eu_mc_replay_blocks_hdr[];

#endif
