#ifndef GT_MESH_RENDER_H
#define GT_MESH_RENDER_H

#include <sys/types.h>
#include <libgte.h>

typedef union {
    SVECTOR s;
    struct {
        unsigned int xy;
        unsigned int zp;
    } w;
} GtVec3Word;

/* Load three 8-byte vertex positions into GTE V0/V1/V2 and store V0 as two
 * 32-bit words (xy, zp) to full-width 4-byte lvalues m0/m1. Source pointer
 * arguments must be side-effect-free. */
#define GTE_LWC2_V3_SAVE0(v0, v1, v2, m0, m1) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, %2\n\t" \
    "lwc2 $1, 4+%2\n\t" \
    "lwc2 $2, %3\n\t" \
    "lwc2 $3, 4+%3\n\t" \
    "swc2 $0, %0\n\t" \
    "swc2 $1, %1\n\t" \
    "lwc2 $4, %4\n\t" \
    "lwc2 $5, 4+%4\n\t" \
    ".set reorder" \
    : "=m"(*(&(m0) + 0 * sizeof(char[(sizeof(m0) == 4) ? 1 : -1]))), \
      "=m"(*(&(m1) + 0 * sizeof(char[(sizeof(m1) == 4) ? 1 : -1]))) \
    : "m"(*(const GtVec3Word *)(v0)), \
      "m"(*(const GtVec3Word *)(v1)), \
      "m"(*(const GtVec3Word *)(v2)))

#define GTE_LWC2_V3_SAVE0_POS(v0, v1, v2, dst) \
    GTE_LWC2_V3_SAVE0((v0), (v1), (v2), (dst).w.xy, (dst).w.zp)


typedef struct {
    unsigned int tag;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned int sxy1;
    unsigned int sxy2;
} ClipPolyF3;

typedef struct {
    union {
        unsigned int tag;
        struct {
            unsigned char addr[3];
            unsigned char len;
        } hdr;
    } h;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned int sxy1;
    unsigned int sxy2;
    unsigned int sxy3;
} ClipPolyF4;

typedef struct {
    unsigned char viewport_bounds_padding[8];
    short center_x;
    short center_y;
    short proj_dist;
    unsigned char padE[4];
    short viewport_w;
    short viewport_h;
    unsigned char frustum_data_padding[54];
    int m1[5];
    int m2[5];
    short near_z;
    short far_z;
} CopyCameraSource;

typedef struct {
    CopyCameraSource *src;
    short viewport_w;
    short viewport_h;
    short near_z;
    short far_z;
    unsigned char pad0C[12];
    int screen_center_x;
    int screen_center_y;
    short proj_dist;
    unsigned char transform_gap_padding[82];
    int m1[5];
    int m2[5];
} CopyCameraTarget;


#endif
