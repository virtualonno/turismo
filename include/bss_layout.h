#ifndef BSS_LAYOUT_H
#define BSS_LAYOUT_H

/* Layout assertion helpers and shared SDK queue storage views for .bss units. */
#ifndef BSS_OFFSETOF
#define BSS_OFFSETOF(type, member) ((unsigned int)&(((type *)0)->member))
#endif
#ifndef BSS_ASSERT
#define BSS_ASSERT(cond) void bss_layout_assert(char (*)[(cond) ? 1 : -1])
#endif

/* LIBGPU 4-entry queue slot (96 bytes per entry; 4 entries = 0x180 bytes). */
struct BssGpuQueueEntry {
    unsigned char raw[96];
};

/* LIBSPU 10-halfword request queue (_spu_RQ, 20 bytes). */
struct BssSpuReqQueue {
    volatile unsigned short entries[10];
};

struct BssSpuReqQueueSlot {
    struct BssSpuReqQueue rq;
    unsigned char pad_tail[12];
};

#endif
