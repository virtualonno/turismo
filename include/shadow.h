#ifndef SHADOW_H
#define SHADOW_H

typedef struct ShadowMesh {
    unsigned short num_tris;
    unsigned short num_quads;
    unsigned short shift;
    unsigned short after_shift_padding;
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    unsigned int *verts;
} ShadowMesh;

typedef struct {
    SVECTOR pos;
    short sx, sy;
    int pad[5];
} ClipVert;

#endif
