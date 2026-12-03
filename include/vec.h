#ifndef VEC_H
#define VEC_H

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

typedef struct {
    unsigned int hdr;
    unsigned int w1;
    CVECTOR rgb;
} ScenePolyF4;

typedef struct {
    unsigned int hdr;
    unsigned int flags;
    CVECTOR rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
} ScenePolyFT3;

typedef struct {
    unsigned int hdr;
    unsigned int w1;
    CVECTOR rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv23;
} ScenePolyFT4;

#endif
