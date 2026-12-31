#ifndef SKY_MODEL_H
#define SKY_MODEL_H

#include <sys/types.h>
#include <libgte.h>
#include "render/shadow.h"
#include "camera/camera_view.h"

/* @(#)GT-SKY header. The loader sets the vertex and polygon-list pointers. */
typedef struct {
    char magic[12];
    unsigned char pad_0[4];
    unsigned int fill_colors[2]; /* Packed GPU RGB and command words. */
    SVECTOR *verts;
    unsigned char *lists[2];
    int num_verts;
    unsigned short num_f3;
    unsigned short num_f4;
    unsigned short num_g3;
    unsigned short num_g4;
    unsigned short num_ft3;
    unsigned short num_ft4;
    unsigned short num_gt3;
    unsigned short num_gt4;
} SkyModel;

extern SkyModel *g_gtmain_active_sky_model;

/* The line nx * x + ny * y (1.0 = 4096) + d = 0. */
typedef struct Plane2D {
    short nx;
    short ny;
    short d;
} Plane2D;

typedef struct SkyMeshScratch {
    short scr_x;
    short scr_y;
    short scr_w;
    short scr_h;
    unsigned char pad_10[56];
    short cam_mat[10];
    unsigned char pad_11[72];
    unsigned int clip_rgb;
    unsigned char pad_12[4];
    unsigned int clip_clut_tp;
    void *clip_ot;
    unsigned int *clip_pkt;
    unsigned char pad_13[4];
    unsigned int *clip_pkt_out;
    short clip_nverts;
    unsigned char pad_4[138];
    ClipVert clip_v[4];
    ClipVert extra_clip_v[10];
    union {
        unsigned int *ot;
        int drawBuf;
    } output;
    SVECTOR *verts;
    unsigned int *pkt;
} RenderScratch;

typedef struct SkyPktF3 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    int xy1;
    int xy2;
} SkyPktF3;

typedef struct SkyF3 {
    unsigned int w0;
    unsigned int w1;
    SkyPktF3 pkt;
} SkyF3;

typedef struct SkyPktF4 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    int xy1;
    int xy2;
    int xy3;
} SkyPktF4;

typedef struct SkyF4 {
    unsigned int w0;
    unsigned int w1;
    SkyPktF4 pkt;
} SkyF4;

typedef struct SkyPktG3 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int rgb1;
    int xy1;
    unsigned int rgb2;
    int xy2;
} SkyPktG3;

typedef struct SkyG3 {
    unsigned int w0;
    unsigned int w1;
    SkyPktG3 pkt;
} SkyG3;

typedef struct SkyPktG4 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int rgb1;
    int xy1;
    unsigned int rgb2;
    int xy2;
    unsigned int rgb3;
    int xy3;
} SkyPktG4;

typedef struct SkyG4 {
    unsigned int w0;
    unsigned int w1;
    SkyPktG4 pkt;
} SkyG4;

typedef struct SkyPktFT3 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int uv0;
    int xy1;
    unsigned int uv1;
    int xy2;
    unsigned int uv2;
} SkyPktFT3;

typedef struct SkyFT3 {
    unsigned int w0;
    unsigned int w1;
    SkyPktFT3 pkt;
} SkyFT3;

typedef struct SkyPktFT4 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int uv0;
    int xy1;
    unsigned int uv1;
    int xy2;
    unsigned int uv2;
    int xy3;
    unsigned int uv3;
} SkyPktFT4;

typedef struct SkyFT4 {
    unsigned int w0;
    unsigned int w1;
    SkyPktFT4 pkt;
} SkyFT4;

typedef struct SkyPktGT3 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int uv0;
    unsigned int rgb1;
    int xy1;
    unsigned int uv1;
    unsigned int rgb2;
    int xy2;
    unsigned int uv2;
} SkyPktGT3;

typedef struct SkyGT3 {
    unsigned int w0;
    unsigned int w1;
    SkyPktGT3 pkt;
} SkyGT3;

typedef struct SkyPktGT4 {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int uv0;
    unsigned int rgb1;
    int xy1;
    unsigned int uv1;
    unsigned int rgb2;
    int xy2;
    unsigned int uv2;
    unsigned int rgb3;
    int xy3;
    unsigned int uv3;
} SkyPktGT4;

typedef struct SkyGT4 {
    unsigned int w0;
    unsigned int w1;
    SkyPktGT4 pkt;
} SkyGT4;

typedef struct SkyClipVerts {
    unsigned char pad_15[8];
    unsigned int v[8];
} SkyClipVerts;

typedef struct SkyClipBox {
    unsigned char pad_0[36];
    SkyClipVerts sub;
} SkyClipBox;

typedef struct SkyBackdropScratch {
    SkyClipBox *box;
    unsigned char pad_1[0x3e];
    short nx;
    unsigned char pad_2[4];
    short ny;
    unsigned char pad_3[4];
    short d;
    short cam_mat_tail[2];
    int cam_trans[3];
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
    ScratchSubdivHead subdiv_hdr;
    ScratchSubdivVert *subdiv_stk[25];
    ScratchSubdivVert subdiv_v[29];
    unsigned char pad_4[4];
    unsigned int *ot;
    unsigned char pad_5[8];
    Plane2D plane;
} SkyBackdropScratch;

typedef struct SkyBackdropPolyF3 {
    unsigned char pad_6[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
} SkyBackdropPolyF3;

typedef struct SkyBackdropPolyF4 {
    unsigned char pad_7[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
    unsigned int xy3;
} SkyBackdropPolyF4;

typedef union TexturePageUV {
    struct TexturePageUVBits {
        unsigned int coords : 16;
        unsigned int pageBase : 5;
        unsigned int blendMode : 2;
        unsigned int depth : 2;
    } bits;
    struct TexturePageUVBytes {
        unsigned char u, v;
        unsigned short tpage;
    } uv;
} TexturePageUV;

typedef struct TexturedTriangle {
    unsigned int header[5];
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_uv_gap;
} TexturedTriangle;

typedef struct TexturedFace {
    TexturedTriangle tri;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_uv_gap;
} TexturedFace;

typedef struct ShadedFace {
    unsigned int header[5];
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int rgb1;
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int rgb2;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_vertex_uv_gap;
    unsigned int rgb3;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_vertex_uv_gap;
} ShadedFace;

#endif
