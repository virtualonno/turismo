#ifndef GTOS_STATE_H
#define GTOS_STATE_H

#include "pad_mgr.h"
#include "garage_car.h"
#include "save_records.h"

#ifndef offsetof
#define offsetof(type, member) ((unsigned long)&((type *)0)->member)
#endif

#ifdef VERSION_EU
#define GTOS_STATE_FRAME_RATE 50
#else
#define GTOS_STATE_FRAME_RATE 60
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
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
    char after_magic_padding[57];
    char selected_language;
    char before_elapsed_padding[2];
    int elapsed_seconds;
    int credits;
    int game_day;
    unsigned char pad_4c[12];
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
            unsigned char pad_6b5f[4];
            char speed_unit;
            unsigned char ghost_visibility;
            unsigned char pad_6b65;
            unsigned char vibration_disabled;
            unsigned char music_volume;
            unsigned char sfx_volume;
            char after_sfx_padding[2];
            char arcade_laps;
            char before_handicap_padding[1];
            char handicap;
            char before_sim_laps_padding[8];
            char sim_laps;
            char before_sim_handicap_padding[2];
            char sim_handicap;
            char before_bindings_padding[8];
            PlayerPadBindings bindings[2];
            char before_unlock_flags_padding[0x14];
        } west;
        struct {
            unsigned char hide_minimap;
            unsigned char view_position;
            unsigned char driving_option;
            unsigned char pad_6b5f[5];
            unsigned char vibration_disabled;
            unsigned char music_volume;
            unsigned char sfx_volume;
            unsigned char pad_6b67[2];
            char jp_arcade_laps;
            char jp_mid_options_padding[10];
            char jp_sim_laps;
            char jp_options_gap_padding[11];
            PlayerPadBindings bindings[2];
            char jp_before_unlock_flags_padding[0x16];
        } jp;
    } options;
    unsigned int unlock_flags;
    unsigned short return_entry_mode;
    unsigned char pad_6bee[6];
    unsigned char ending_mode;
    unsigned char game_mode;
    unsigned char sub_mode;
    unsigned char before_event_index_padding;
    unsigned char event_index;
    unsigned char round_or_test;
    GarageCar player_cars[2];
    unsigned char before_shuffle[6];
    unsigned char shuffle_0[16];
    unsigned char shuffle_1[16];
    unsigned char tail_data[GTOS_STATE_CHECKSUM_OFFSET - 0x6ce0];
    int checksum;                                        /* +0xb394 JP / +0xb398 West */
    unsigned char pad[GTOS_STATE_PAD_SIZE];              /* -> total 0xb3c0 */
} GtosSpuState;

/* 0xB3E0-byte (46,048 B) COMMON backing buffer for the resident state block. */
typedef struct GtosSpuStateBuf {
    GtosSpuState state;
    unsigned char storage_pad[0x20];
} GtosSpuStateBuf;

#endif
