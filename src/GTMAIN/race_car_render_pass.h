#ifndef GTMAIN_RACE_CAR_RENDER_PASS_H
#define GTMAIN_RACE_CAR_RENDER_PASS_H

/* Scratchpad draw pass header shared by race and rear-view mirror car rendering. */
typedef struct RaceCarRenderPass {
    char pad_0[0x38c];
    short image;
    int count;
    char pad_1[0xc];
    int base;
} RaceCarRenderPass;

#endif /* GTMAIN_RACE_CAR_RENDER_PASS_H */
