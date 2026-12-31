#ifndef SCENE_MESH_DRAW_H
#define SCENE_MESH_DRAW_H

#include "math/vec.h"

typedef struct CourseMesh {
    Vec3Word *verts;         /* 0 */
    void *polys;             /* 4 */
    unsigned char pad_0[40]; /* 8..47 */
    unsigned short n_f3;     /* 48 */
    unsigned short n_f4;     /* 50 */
    unsigned short n_g3;     /* 52 */
    unsigned short n_g4;     /* 54 */
    unsigned short n_ft3;    /* 56 */
    unsigned short n_ft4;    /* 58 */
    unsigned short n_gt3;    /* 60 */
    unsigned short n_gt4;    /* 62 */
} CourseMesh;

#endif
