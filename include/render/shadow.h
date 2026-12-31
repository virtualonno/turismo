#ifndef SHADOW_H
#define SHADOW_H
#include <sys/types.h>
#include <libgte.h>

typedef struct ShadowMesh {
    unsigned short num_tris;
    unsigned short num_quads;
    unsigned short shift;
    unsigned char pad_0[2];
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    unsigned int *verts;
} ShadowMesh;

typedef struct ClipVert {
    SVECTOR pos;
    short sx, sy;
    short u, v;
    unsigned int rgb;
    unsigned char pad_1[12];
} ClipVert;


struct ShadowRenderCtx;
extern void car_shadow_render(struct ShadowRenderCtx *ctx, struct ShadowMesh *mesh_arg);

#endif
