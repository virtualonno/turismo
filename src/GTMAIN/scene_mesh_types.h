#ifndef GTMAIN_SCENE_MESH_TYPES_H
#define GTMAIN_SCENE_MESH_TYPES_H

#include <sys/types.h>
#include <libgte.h>
#include "camera_view.h"
#include "vec.h"
#include "scene_mesh_draw.h"

typedef union {
    struct {
        unsigned short uv;
        unsigned short attr;
    } h;
    unsigned int w;
} TexWord;

typedef union {
    struct {
        short sx;
        short sy;
    } s;
    unsigned int w;
} SxyWord;

typedef struct {
    short flags;             /* 0 */
    UvHalf uv;               /* 2..3 */
    Vec3Word pos;            /* 4..11 */
    unsigned int sxy;        /* 12..15 */
} SceneSubVert;

typedef struct SceneMeshRenderCtx {
    CameraView *camera;       /* 0 */
    short scr_w;              /* 4 */
    short scr_h;              /* 6 */
    unsigned short near_z;    /* 8 */
    unsigned char pad_0[30];          /* 10..39 */
    unsigned short pos_shift; /* 40 */
    short mat_shift;          /* 42 */
    unsigned char pad_1[112];            /* 44..155 */
    unsigned int clip_rgb;    /* 156 */
    unsigned int subdiv_rgb;  /* 160 */
    TexWord clip_tex;         /* 164 (clut at 164..165, tpage at 166..167) */
    void *clip_ot;            /* 168 */
    void *clip_pkt;           /* 172 */
    void *subdiv_last;        /* 176 */
    void *clip_pkt_out;       /* 180 */
    int subdiv_thresh;        /* 184 */
    unsigned short subdiv_max_depth; /* 188 */
    unsigned char pad_2[6];           /* 190..195 */
    signed char subdiv_idx[8];/* 196..203 */
    SceneSubVert *subdiv_stk[25];  /* 204..303 */
    SceneSubVert subdiv_v[38];     /* 304..911 */
    CourseMesh *mesh;         /* 912 */
    Vec3Word *verts;          /* 916 */
    unsigned short *fog_lut;  /* 920 */
    unsigned int *ot;         /* 924 */
    void *pkt;                /* 928 */
    void *poly_ptr;           /* 932 */
    Vec3Word *save_v0;        /* 936 */
    Vec3Word *save_v1;        /* 940 */
    Vec3Word *save_v2;        /* 944 */
    unsigned char pad_3[4]; /* 948 */
    unsigned int save_hdr;    /* 952 */
    unsigned char pad_4[4];               /* 956 */
    int save_count;           /* 960 */
} SceneMeshRenderCtx;

typedef struct {
    Vec3Word pos;     /* 0..7 */
    SxyWord sxy;      /* 8..11 */
    short u, v;       /* 12..15 */
    unsigned int rgb; /* 16..19 */
    unsigned char pad_5[12];       /* 20..31 */
} SceneClipVert;

typedef struct {
    short flags;      /* 0..1 */
    UvHalf uv;        /* 2..3 */
    Vec3Word pos;     /* 4..11 */
    SxyWord sxy;      /* 12..15 */
} SceneSubdivVert;

typedef struct SceneMeshClippedCtx {
    CameraView *camera;           /* 0 */
    short scr_w;                  /* 4 */
    short scr_h;                  /* 6 */
    unsigned short near_z;        /* 8 */
    unsigned char pad_6[30];              /* 10..39 */
    unsigned short pos_shift;     /* 40 */
    short mat_shift;              /* 42 */
    int cam_pos[3];               /* 44, 48, 52 */
    SVECTOR obj_cam;              /* 56 */
    short cam_mat[10];            /* 64 */
    int cam_trans[3];             /* 84, 88, 92 */
    union {
        short s[10];
        int w[5];
    } mv_mat;                     /* 96..115 */
    unsigned char pad_7[40]; /* 116..155 */
    unsigned int clip_rgb;        /* 156 */
    unsigned int subdiv_rgb;      /* 160 */
    unsigned int clip_tex;        /* 164 */
    void *clip_ot;                /* 168 */
    void *clip_pkt;               /* 172 */
    void *subdiv_last;            /* 176 */
    void *clip_pkt_out;           /* 180 */
    union {
        short clip_nverts;
        int subdiv_thresh;
    } clip_or_subdiv;
    unsigned short subdiv_max_depth; /* 188 */
    unsigned char pad_8[6];               /* 190..195 */
    signed char subdiv_idx[8];    /* 196..203 */
    SceneSubdivVert *subdiv_stk[25];   /* 204..303 */
    union {
        SceneSubdivVert subdiv_v[38];  /* 304..911 */
        struct {
            unsigned char pad_9[20];           /* 304..323 (+20 bytes) */
            SceneClipVert v[18];       /* 324..899 */
        } clip;
    } vbuf;
    CourseMesh *mesh;             /* 912 */
    union {
        Vec3Word *v;
        unsigned char *b;
    } verts;                      /* 916 */
    unsigned short *fog_lut;      /* 920 */
    union {
        unsigned int *w;
        unsigned char *b;
    } ot;                         /* 924 */
    void *pkt;                    /* 928 */
    void *poly_ptr;               /* 932 */
    void *save_v0;                /* 936 */
    void *save_v1;                /* 940 */
    void *save_v2;                /* 944 */
    unsigned char pad_10[4];   /* 948 */
    unsigned int save_hdr;        /* 952 */
    unsigned char pad_11[4];                   /* 956 */
    int save_count;               /* 960 */
} SceneMeshClippedCtx;

typedef struct GpuPolyFT3 {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    TexWord uv0;
    unsigned int xy1;
    TexWord uv1;
    unsigned int xy2;
    TexWord uv2;
} GpuPolyFT3;

typedef struct GpuPolyFT4 {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    TexWord uv0;
    unsigned int xy1;
    TexWord uv1;
    unsigned int xy2;
    TexWord uv2;
    unsigned int xy3;
    TexWord uv3;
} GpuPolyFT4;

typedef struct GpuPolyG4 {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    unsigned int rgb1;
    unsigned int xy1;
    unsigned int rgb2;
    unsigned int xy2;
    unsigned int rgb3;
    unsigned int xy3;
} GpuPolyG4;

typedef struct ClipGpuPolyFT3 {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    unsigned int uv0;
    unsigned int xy1;
    unsigned int uv1;
    unsigned int xy2;
    unsigned int uv2;
} ClipGpuPolyFT3;

typedef struct ClipGpuPolyFT4 {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    unsigned int uv0;
    unsigned int xy1;
    unsigned int uv1;
    unsigned int xy2;
    unsigned int uv2;
    unsigned int xy3;
    unsigned int uv3;
} ClipGpuPolyFT4;

#endif
