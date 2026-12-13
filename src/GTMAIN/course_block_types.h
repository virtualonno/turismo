#ifndef GTMAIN_COURSE_BLOCK_TYPES_H
#define GTMAIN_COURSE_BLOCK_TYPES_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "camera_view.h"
#include "gt_render.h"
#include "gt_mesh_render.h"

/* Packed PlayStation GPU packet views over <libgpu.h> POLY_* structures
 * for 32-bit GTE/UV word stores and 8-bit DMA tag length writes. */
typedef union {
    POLY_G4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned int rgb1;
        unsigned int xy1;
        unsigned int rgb2;
        unsigned int xy2;
        unsigned int rgb3;
        unsigned int xy3;
    } w;
} PktG4;

typedef union {
    POLY_FT3 p;
    struct {
        unsigned char addr_lo[3];
        unsigned char len;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned int uv0_clut;
        unsigned int xy1;
        unsigned int uv1_tpage;
        unsigned int xy2;
        unsigned int uv2_pad;
    } w;
} PktFT3;

typedef union {
    POLY_FT4 p;
    struct {
        unsigned char addr_lo[3];
        unsigned char len;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned int uv0_clut;
        unsigned int xy1;
        unsigned int uv1_tpage;
        unsigned int xy2;
        unsigned int uv2_pad;
        unsigned int xy3;
        unsigned int uv3_pad;
    } w;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned short uv0, clut;
        unsigned int xy1;
        unsigned short uv1, tpage;
        unsigned int xy2;
        unsigned short uv2, uv2_pad;
        unsigned int xy3;
        unsigned short uv3, uv3_pad;
    } h;
} PktFT4;

typedef union {
    POLY_GT3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0, xy0, uv0_clut;
        unsigned int rgb1, xy1, uv1_tpage;
        unsigned int rgb2, xy2, uv2_pad;
    } w;
} PktGT3;

typedef union {
    POLY_GT4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0, xy0, uv0_clut;
        unsigned int rgb1, xy1, uv1_tpage;
        unsigned int rgb2, xy2, uv2_pad;
        unsigned int rgb3, xy3, uv3_pad;
    } w;
} PktGT4;

/* Packed course polygon stream records (strides 12, 20, 24). */
typedef struct {
    unsigned int hdr;
    unsigned int w1;
    unsigned int rgb;
} CoursePolyFlat;

typedef struct {
    unsigned int hdr;
    unsigned int w1;
    unsigned int rgb0;
    unsigned int rgb1;
    unsigned int rgb2;
} CoursePolyG3;

typedef struct {
    unsigned int hdr;
    unsigned int w1;
    unsigned int rgb0;
    unsigned int rgb1;
    unsigned int rgb2;
    unsigned int rgb3;
} CoursePolyG4;

typedef struct {
    unsigned short area_thresh;          /* 0 */
    unsigned short after_thresh_padding; /* 2 */
    unsigned int hi[3];                  /* 4, 8, 12 */
    unsigned int lo[3];                  /* 16, 20, 24 */
    unsigned int tail_padding;           /* 28 */
} CourseTexEntry;

typedef struct {
    SVECTOR *verts;                /* 0 */
    void *polys;                   /* 4 */
    int before_flares_padding[8];  /* 8..39 */
    void *flares;                  /* 40 */
    int before_counts_padding;     /* 44 */
    unsigned short n_f3;           /* 48 */
    unsigned short n_f4;           /* 50 */
    unsigned short n_g3;           /* 52 */
    unsigned short n_g4;           /* 54 */
    unsigned short n_ft3;          /* 56 */
    unsigned short n_ft4;          /* 58 */
    unsigned short n_gt3;          /* 60 */
    unsigned short n_gt4;          /* 62 */
    unsigned short n_billboards;   /* 64 */
    unsigned short n_flares;       /* 66 */
} CourseBlockMesh;

typedef struct {
    int xz[4][2];
    int y0;
    int y1;
} CourseBox;

typedef struct {
    int lead_padding[3];                   /* 0..11 */
    int flags;                             /* 12..15 */
    unsigned char before_box_padding[52];  /* 16..67 */
    CourseBox box[2];                      /* 68..147 (0x44, 0x6c) */
    CourseBlockMesh *lod_mesh;             /* 148 (0x94) */
    int after_lod_padding[2];              /* 152..159 */
    unsigned short *vis;                   /* 160 (0xa0) */
    CourseBlockMesh main_mesh;             /* 164 (0xa4) */
} CourseBlock;

typedef struct {
    GtVec3Word pos;                  /* 0..7 */
    union {
        struct {
            short sx;
            short sy;
        } c;
        unsigned int sxy;
    } scr;                           /* 8..11 */
    short u;                         /* 12..13 */
    short v;                         /* 14..15 */
    unsigned int rgb;                /* 16..19 */
    int pad[3];                      /* 20..31 */
} CourseClipVert;

typedef struct {
    short flags;                     /* 0..1 */
    union {
        struct {
            unsigned char u;
            unsigned char v;
        } b;
        unsigned short pair;
    } uv;                            /* 2..3 */
    GtVec3Word pos;                  /* 4..11 */
    union {
        struct {
            short sx;
            short sy;
        } c;
        unsigned int sxy;
    } scr;                           /* 12..15 */
} CourseBlockSubdivVert;

typedef struct {
    CameraView *camera;              /* 0 */
    short scr_w;                     /* 4 */
    short scr_h;                     /* 6 */
    unsigned short near_z;           /* 8 */
    short pad0a[15];                 /* 10..39 */
    unsigned short pos_shift;        /* 40 */
    short mat_shift;                 /* 42 */
    int cam_pos[3];                  /* 44..55 */
    SVECTOR obj_cam;                 /* 56..63 */
    short cam_mat[10];               /* 64..83 */
    int cam_trans[3];                /* 84..95 */
    union {
        short s[10];
        int w[5];
    } mv_mat;                        /* 96..115 */
    int after_mv_mat_padding[10];    /* 116..155 */
    unsigned int clip_rgb;           /* 156 */
    unsigned int subdiv_rgb;         /* 160 */
    union {
        unsigned int word;
        struct {
            unsigned short clut;
            unsigned short tpage;
        } h;
    } clip_tex;                      /* 164 */
    unsigned int *clip_ot;           /* 168 */
    void *clip_pkt;                  /* 172 */
    void *subdiv_last;               /* 176 */
    void *clip_pkt_out;              /* 180 */
    union {
        short clip_nverts;
        int subdiv_thresh;
    } u184;
    unsigned short subdiv_max_depth; /* 188 */
    short padbe[3];                  /* 190..195 */
    signed char subdiv_idx[8];       /* 196..203 */
    CourseBlockSubdivVert *subdiv_stk[25]; /* 204..303 */
    union {
        CourseBlockSubdivVert subdiv_v[38]; /* 304..911 */
        struct {
            char pad[20];            /* 304..323 */
            CourseClipVert v[4];     /* 324..451 */
        } clip;
    } scratch;                       /* 304..911 */
    int after_subdiv_padding[3];     /* 912..923 */
    int flip_cull;                   /* 924 */
    CourseBlock *obj;                /* 928 */
    CourseBlockMesh *mesh;           /* 932 */
    SVECTOR *verts;                  /* 936 */
    unsigned short *fog_lut;         /* 940 */
    CourseTexEntry *tex_table;       /* 944 */
    unsigned int *ot;                /* 948 */
    void *pkt;                       /* 952 */
    void *poly_ptr;                  /* 956 */
    SVECTOR *save_v0;                /* 960 */
    SVECTOR *save_v1;                /* 964 */
    SVECTOR *save_v2;                /* 968 */
    int pad3cc;                      /* 972 */
    unsigned int save_hdr;           /* 976 */
    int unused_before_save_count;    /* 980 */
    int save_count;                  /* 984 */
} CourseBlockRenderCtx;

struct CourseBlockCam;
struct CourseBlockTarget;
void setup_course_block_matrix(struct CourseBlockCam *c, struct CourseBlockTarget *t);
int draw_course_light_flares(CourseBlockRenderCtx *ctx, void *poly_ptr, int count);
void draw_course_block_lod(CourseBlockRenderCtx *ctx, CourseBlock *block);

#define COURSE_LD_G3_RGB_DP(p_rec, c0, dp) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $21, %0\n\t" \
    "lwc2 $22, %1\n\t" \
    "mtc2 %2, $6\n\t" \
    "mtc2 %2, $20\n\t" \
    "mtc2 %3, $8\n\t" \
    ".set reorder" \
    : : "m"((p_rec)->rgb1), "m"((p_rec)->rgb2), "r"(c0), "r"(dp))

#endif
