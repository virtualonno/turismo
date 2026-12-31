#ifndef STEP_SCRATCH_H
#define STEP_SCRATCH_H

#include "hw/psx_hw.h"

/* Collision resolution reuses the first two (x, y, z, yaw) deltas for the pair. */
typedef struct {
    char before_delta[0xb4];
    int delta[6][4];
} StepScratch;

#define STEP_SCRATCH ((StepScratch *)PSX_SCRATCHPAD_ADDR)

#endif
