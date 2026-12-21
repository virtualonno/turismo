#ifndef MODEL_VERT_H
#define MODEL_VERT_H

/* Packed vertex/normal vector word overlay for 32-bit GTE transfers. */
typedef union {
    SVECTOR sv;
    struct {
        unsigned int xy;
        unsigned int zp;
    } w;
} ModelVert;

/* Unpacked 8-bit texture coordinate pair inside a subdivided vertex. */
typedef struct ModelUvBytePair {
    unsigned char u;
    unsigned char v;
} ModelUvBytePair;

/* Model polygon stream record layouts. */








/* PlayStation GPU primitive packets overlaid with libgpu POLY_* types. */
typedef union {
    POLY_F3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int sxy1;
        unsigned int sxy2;
    } w;
} PolyF3Pkt;

typedef union {
    POLY_F4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int sxy1;
        unsigned int sxy2;
        unsigned int sxy3;
    } w;
} PolyF4Pkt;

typedef union {
    POLY_G3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int rgb1;
        unsigned int sxy1;
        unsigned int rgb2;
        unsigned int sxy2;
    } w;
} PolyG3Pkt;

typedef union {
    POLY_G4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int rgb1;
        unsigned int sxy1;
        unsigned int rgb2;
        unsigned int sxy2;
        unsigned int rgb3;
        unsigned int sxy3;
    } w;
} PolyG4Pkt;

typedef union {
    POLY_FT3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int uv0_clut;
        unsigned int sxy1;
        unsigned int uv1_tpage;
        unsigned int sxy2;
        unsigned int uv2;
    } w;
    struct {
        unsigned char addr[3];
        unsigned char len;
    } hdr;
} PolyFT3Pkt;

typedef union {
    POLY_FT4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int uv0_clut;
        unsigned int sxy1;
        unsigned int uv1_tpage;
        unsigned int sxy2;
        unsigned int uv2;
        unsigned int sxy3;
        unsigned int uv3;
    } w;
    struct {
        unsigned char addr[3];
        unsigned char len;
    } hdr;
} PolyFT4Pkt;

typedef union {
    POLY_GT3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int uv0_clut;
        unsigned int rgb1;
        unsigned int sxy1;
        unsigned int uv1_tpage;
        unsigned int rgb2;
        unsigned int sxy2;
        unsigned int uv2;
    } w;
} PolyGT3Pkt;

typedef union {
    POLY_GT4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int sxy0;
        unsigned int uv0_clut;
        unsigned int rgb1;
        unsigned int sxy1;
        unsigned int uv1_tpage;
        unsigned int rgb2;
        unsigned int sxy2;
        unsigned int uv2;
        unsigned int rgb3;
        unsigned int sxy3;
        unsigned int uv3;
    } w;
} PolyGT4Pkt;

#endif
