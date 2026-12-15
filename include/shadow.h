#ifndef SHADOW_H
#define SHADOW_H

typedef struct ShadowMesh {
    unsigned short num_tris;
    unsigned short num_quads;
    unsigned short shift;
    unsigned char pad_0[2];
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    unsigned int *verts;
} ShadowMesh;

typedef struct {
    SVECTOR pos;
    short sx, sy;
    unsigned char pad_1[20];
} ClipVert;

#endif
