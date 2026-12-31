#ifndef GOURAUD_QUAD_H
#define GOURAUD_QUAD_H

#include "graphics/gt_render.h"

typedef union {
    struct GpuRgba rgba;
    struct {
        unsigned char r, g, b, cd;
    } c;
    unsigned int word;
} GpuRgbaWord;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    struct GpuRgba rgb1;
    unsigned int xy1;
    struct GpuRgba rgb2;
    unsigned int xy2;
    struct GpuRgba rgb3;
    unsigned int xy3;
} GouraudQuadPacket;

#endif
