#ifndef GTMAIN_REPLAY_SESSION_STATE_H
#define GTMAIN_REPLAY_SESSION_STATE_H
#include "gt_config.h"

typedef struct {
    unsigned char id;
    unsigned char colour;
    short w[96];
} ReplayCarData;

typedef struct {
    char c[9];
} ReplayModeTag;

typedef struct {
    int flag;
    char data[400];
    short ver;
    char name[10];
    short s0;
    short s1;
    char text0[96];
    char text1[96];
    ReplayCarData car;
    ReplayModeTag tag;
    unsigned char b815;
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char carid;
    unsigned char b820;
    unsigned char b821;
    unsigned char b822;
    unsigned char b823;
} SaveHead;

typedef struct {
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char pad_2[1];
    ReplayCarData car;
#if GT_LOCALE_WEST
    char pad_0[38];
#else
    char pad_1[34];
#endif
    SaveHead save;
} GameState;

extern ReplayModeTag g_gtmain_arcade_replay_tag;
extern ReplayModeTag g_gtmain_sim_replay_tag;

#endif /* GTMAIN_REPLAY_SESSION_STATE_H */
