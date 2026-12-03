#ifndef GTOS_STATE_H
#define GTOS_STATE_H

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
#else
#define GTOS_STATE_MAGIC 0x47544f53
#endif

/* SPU RAM address where GtosSpuState is transferred across executable hand-offs. */
#define GTOS_STATE_SPU_ADDR 0x2000

/* Byte offset inside GtosSpuState.data (state+0x40 after magic) of accumulated elapsed seconds. */
#define GTOS_STATE_ELAPSED_SECONDS_OFFSET 0x3c

#if defined(VERSION_US) || defined(VERSION_EU)
#define GTOS_STATE_DATA_SIZE 0xb394
#define GTOS_STATE_PAD_SIZE 0x24
#else
#define GTOS_STATE_DATA_SIZE 0xb390
#define GTOS_STATE_PAD_SIZE 0x28
#endif

typedef struct {
    int magic;
    unsigned char data[GTOS_STATE_DATA_SIZE];
    int checksum;
    unsigned char pad[GTOS_STATE_PAD_SIZE];
} GtosSpuState;

#endif
