#ifndef GTOS_STATE_H
#define GTOS_STATE_H

#include "pad_mgr.h"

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
    char before_records_padding[0x2b94 - 0x44];
    char default_records[0x6b58 - 0x2b94];
    short view_volume;
    short view_scale;
    union {
        struct {
            char after_camera_padding[1];
            char view_position;
            char mid_options_padding[5];
            char speed_unit;
            char options_gap_padding[3];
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
            char before_ending_mode_padding[0x20];
        } west;
        struct {
            char jp_after_camera_padding[13];
            char jp_arcade_laps;
            char jp_mid_options_padding[10];
            char jp_sim_laps;
            char jp_options_gap_padding[11];
            PlayerPadBindings bindings[2];
            char jp_before_ending_mode_padding[0x22];
        } jp;
    } options;
    unsigned char ending_mode;
    unsigned char after_ending_mode_padding[0x6cc0 - 0x6bf5];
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
