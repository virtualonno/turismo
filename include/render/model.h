#ifndef MODEL_H
#define MODEL_H

#include <sys/types.h>
#include <libgte.h>
#include "hw/psx_intrinsics.h"

/* The 80-byte header of a model; relocation turns its counts into pointers
   to the vertex, normal and primitive-group arrays that follow it.
   Primitive groups 4-7 are the textured ones. */
struct Model {
    SVECTOR *verts;
    SVECTOR *normals;
    char *prims[8];
    unsigned short vert_count;
    unsigned short normal_count;
    unsigned short prim_count[8];
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    short shift;
};

/* A textured primitive's CLUT field. */
struct TexturedPrim {
    char pad_0[20];
    unsigned int lo : 16;
    unsigned int clut : 5;
    unsigned int hi : 11;
};

static inline void link_prim_ot(unsigned int *ot, void *p)
{
    unsigned int ot_next;
    unsigned int sh = (unsigned int)((unsigned long)p << 8);
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(sh, ot, 2);
    SWL_OFF(ot_next, p, 2);
}

#endif
