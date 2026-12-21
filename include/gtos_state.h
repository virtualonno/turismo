#ifndef GTOS_STATE_H
#define GTOS_STATE_H
#include "gt_config.h"

#include "pad_mgr.h"
#include "garage_car.h"
#include "save_records.h"

#ifndef offsetof
#define offsetof(type, member) ((unsigned long)&((type *)0)->member)
#endif

#if GT_LOCALE_EU
#define GTOS_STATE_FRAME_RATE 50
#else
#define GTOS_STATE_FRAME_RATE 60
#endif

#if GT_LOCALE_WEST
#define GTOS_STATE_MAGIC 0x47546f73
#define GTOS_STATE_CHECKSUM_OFFSET 0xb398
#define GTOS_STATE_PAD_SIZE 0x24
#else
#define GTOS_STATE_MAGIC 0x47544f53
#define GTOS_STATE_CHECKSUM_OFFSET 0xb394
#define GTOS_STATE_PAD_SIZE 0x28
#endif

/* SPU RAM address where GtosSpuState is transferred across executable hand-offs. */
#define GTOS_STATE_SPU_ADDR 0x2000

/* Authoritative 0xB3C0-byte cross-executable state transferred through SPU RAM 0x2000. */
typedef struct GtosSpuState {
    int magic;
    char pad_0[57];
    char selected_language;
    char pad_1[2];
    int elapsed_seconds;
    int credits;
    int game_day;
    unsigned char pad_2[12];
    short current_car;
    short garage_count;
    int car_prices[100];
    GarageCar garage[100];
    unsigned char owned_parts[0x428];
    SaveRecords records;
    short view_volume;
    short view_scale;
    union {
        struct {
            unsigned char hide_minimap;
            char view_position;
            unsigned char driving_option;
            unsigned char pad_3[4];
            char speed_unit;
            unsigned char ghost_visibility;
            unsigned char pad_17[1];
            unsigned char vibration_disabled;
            unsigned char music_volume;
            unsigned char sfx_volume;
            char pad_4[2];
            char arcade_laps;
            char pad_5[1];
            char handicap;
            char pad_6[8];
            char sim_laps;
            char pad_7[2];
            char sim_handicap;
            char pad_8[8];
            PlayerPadBindings bindings[2];
            char pad_9[0x14];
        } west;
        struct {
            unsigned char hide_minimap;
            unsigned char view_position;
            unsigned char driving_option;
            unsigned char pad_10[5];
            unsigned char vibration_disabled;
            unsigned char music_volume;
            unsigned char sfx_volume;
            unsigned char pad_11[2];
            char jp_arcade_laps;
            char pad_12[10];
            char jp_sim_laps;
            char pad_13[11];
            PlayerPadBindings bindings[2];
            char pad_14[0x16];
        } jp;
    } options;
    unsigned int unlock_flags;
    unsigned short return_entry_mode;
    unsigned char pad_15[6];
    unsigned char ending_mode;
    unsigned char game_mode;
    unsigned char sub_mode;
    unsigned char pad_18[1];
    unsigned char event_index;
    unsigned char round_or_test;
    GarageCar player_cars[2];
    unsigned char before_shuffle[6];
    unsigned char shuffle_0[16];
    unsigned char shuffle_1[16];
    unsigned char tail_data[GTOS_STATE_CHECKSUM_OFFSET - 0x6ce0];
    int checksum;                                        /* +0xb394 JP / +0xb398 West */
    unsigned char pad_16[GTOS_STATE_PAD_SIZE];              /* -> total 0xb3c0 */
} GtosSpuState;

/* 0xB3E0-byte (46,048 B) COMMON backing buffer for the resident state block. */
typedef struct GtosSpuStateBuf {
    GtosSpuState state;
    unsigned char storage_pad[0x20];
} GtosSpuStateBuf;

extern GtosSpuState gtos_state;

#endif
