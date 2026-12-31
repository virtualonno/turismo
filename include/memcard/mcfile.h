#ifndef MCFILE_H
#define MCFILE_H

#include "memcard/memory_card_state.h"

struct mc_file {
    char *buf;
    int blocks;
    char mode; /* 0 game data, 1 replay, 2 setting */
    char is_load;
    char *filename;
    char title[64];
    char pad_0[2];
    short replay_size;
    char pad_1[4];
    char replay_op;
    char exec_mode;
    char mode_detail;
    char course;
    short car_id;
    int best_time;
    char run_mode;
    struct McDirEntry entries[15];
    short num_files;
    short free_blocks;
    char dirent_buf[0x1e0];
    char state;
    char wait_cnt;
    char port;
    char status;
    char **help_msgs;
    int draw_func;
};

#endif
