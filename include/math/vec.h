#ifndef VEC_H
#define VEC_H
#include <sys/types.h>
#include <libgte.h>

typedef union {
    SVECTOR s;
    struct {
        unsigned int xy;
        unsigned int zp;
    } w;
} Vec3Word;

typedef union {
    struct {
        unsigned char u;
        unsigned char v;
    } b;
    unsigned short w;
} UvHalf;

typedef struct {
    unsigned int hdr;
    unsigned int flags;
    CVECTOR rgb;
} ScenePolyF3;

typedef ScenePolyF3 ScenePolyF4;

typedef struct {
    unsigned int hdr;
    unsigned int flags;
    CVECTOR rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
} ScenePolyFT3;

typedef ScenePolyFT3 ScenePolyFT4;

extern void matrix_to_rot(SVECTOR *rot, MATRIX *mat);
extern int vec2_normalize_q12(DVECTOR *dst, DVECTOR *src);
extern VECTOR *vec_sub(VECTOR *dst, VECTOR *a, VECTOR *b);


extern void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in);
void matrix_scale(short *dst, int *src, int scale);

#endif
