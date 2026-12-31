#ifndef OPTIONS_H
#define OPTIONS_H
#include "gt_config.h"

/* The settings the option screen edits; the Western builds hold two more bytes before vibration. */
struct Options {
    short view_volume;
    unsigned char pad_0[2];
    unsigned char course_map;
    unsigned char view_position;
    unsigned char chase_view;
#if GT_LOCALE_WEST
    unsigned char pad_1[7];
#else
    unsigned char pad_2[5];
#endif
    unsigned char vibration;
    unsigned char music;
    unsigned char effect;
    unsigned char pad_3[2];
    unsigned char laps;
    unsigned char pad_7[1];
    unsigned char handicap;
    unsigned char pad_4[6];
    unsigned char tire_damage;
    unsigned char pad_8[1];
    unsigned char laps_copy;
    unsigned char pad_5[2];
    unsigned char handicap_copy;
    unsigned char pad_6[6];
    unsigned char tire_damage_copy;
};

typedef struct OptionLabel {
    int type;
    char *label;
} OptionLabel;

struct OptViewVolCfgWest {
    char *labels[3];
    unsigned short fov_values[4];
    unsigned short limits[4];
};

struct OptViewVolCfgJp {
    char *labels[3];
    unsigned short fov_values[4];
    unsigned char limits[4];
};

extern OptionLabel g_gtos_opt_cfg1_items[6];
#if GT_LOCALE_EU
extern OptionLabel g_gtos_opt_bgm_items_eu[];
#endif

#endif
