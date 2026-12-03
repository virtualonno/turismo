#ifndef GTMAIN_RACE_CAR_RENDER_PASS_H
#define GTMAIN_RACE_CAR_RENDER_PASS_H

/* Scratchpad draw pass header shared by race and rear-view mirror car rendering. */
typedef struct RaceCarRenderPass {
    char lead_padding[0x38c];
    short image;
    short pad38e;
    int count;
    char before_base_padding[0xc];
    int base;
} RaceCarRenderPass;

#endif /* GTMAIN_RACE_CAR_RENDER_PASS_H */
