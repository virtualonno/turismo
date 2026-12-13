#ifndef WHEEL_MESH_H
#define WHEEL_MESH_H

typedef struct {
    short x, y, z;
    unsigned char u, v;
} WheelVertex;

/* The GTE takes each vertex as two words: XY and ZUV. */
typedef union {
    WheelVertex v[4];
    unsigned int words[8];
} WheelQuad;

/* The renderer reads a signed halfword count at the start of every LOD. */
#define WHEEL_MESH_TYPE(name, count) \
    typedef struct { \
        short quad_count; \
        short pad; \
        WheelQuad quads[count]; \
    } name

WHEEL_MESH_TYPE(WheelMesh, 0);
WHEEL_MESH_TYPE(WheelMeshFinest, 31);
WHEEL_MESH_TYPE(WheelMeshFine, 23);
WHEEL_MESH_TYPE(WheelMeshMedium, 15);
WHEEL_MESH_TYPE(WheelMeshCoarse, 11);
WHEEL_MESH_TYPE(WheelMeshBillboard, 1);
#undef WHEEL_MESH_TYPE

#endif
