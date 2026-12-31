#ifndef CAR_MODEL_RENDER_H
#define CAR_MODEL_RENDER_H

#include <sys/types.h>
#include <libgte.h>
#include "camera/camera_view.h"
#include "graphics/gt_render.h"
#include "render/model.h"

typedef struct Model CarMeshModel;

typedef struct {
    unsigned char pad_4[8];
    struct {
        CarMeshModel *model;
        unsigned char pad_5[4];
    } entries[4];
} CarLodTable;

typedef struct {
    CarMeshModel *model;    /* 0 (ctx+936) */
    SVECTOR *verts;         /* 4 (ctx+940) */
    SVECTOR *normals;       /* 8 (ctx+944) */
    short env_mat[10];      /* 12 (ctx+948) */
    unsigned int env_rgb3;  /* 32 (ctx+968) */
    unsigned int env_rgb4;  /* 36 (ctx+972) */
} CarModelDrawState;

typedef struct {
    unsigned char pad_6[16];
    SVECTOR pos[4];
    short front_w;
    short front_r;
    short rear_w;
    short rear_r;
} WheelSpec;

typedef struct CarBodyRenderCtx {
    int *cam_cfg;           /* 0 */
    unsigned char pad_7[36]; /* 4..39 */
    short pos_shift;        /* 40 */
    short mat_shift;        /* 42 */
    int cam_pos[3];         /* 44, 48, 52 */
    SVECTOR obj_cam;        /* 56 */
    short cam_mat[10];      /* 64 */
    int cam_trans[3];       /* 84, 88, 92 */
    short mv_mat[10];       /* 96 */
    unsigned char pad_8[68]; /* 116..183 */
    SVECTOR bbox[8];        /* 184..247 */
    short inv_mat[10];      /* 248..267 */
    int rel_pos[3];         /* 268, 272, 276 */
    SVECTOR rel_svec;       /* 280..287 */
    ScratchSubdivVert *subdiv_stk_tail[4]; /* 288..303 */
    ScratchSubdivVert subdiv_v[35]; /* 304..863 */
    ObjXform obj_xf;        /* 864..903 */
    unsigned int uv_clut_base; /* 904 */
    short flip_cull;        /* 908 */
    short env_shift;        /* 910 */
    unsigned int env_mask;  /* 912 */
    unsigned int env_clut_tp; /* 916 */
    short gte_off_x;        /* 920 */
    short gte_off_y;        /* 922 */
    short env_fade;         /* 924 */
    unsigned int *ot;       /* 928 */
    unsigned int *pkt;      /* 932 */
    union {
        CarModelDrawState ms; /* 936..975 */
        struct {
            unsigned short clut;
            unsigned short tpage;
            ObjXform obj_xf; /* 940..979 */
        } wheel;
    } pass_state;
} CarBodyRenderCtx;

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;
    short scr_h;
    unsigned short near_z;
    unsigned char pad_11[30];
    unsigned short pos_shift;   /* 40 */
    short mat_shift;            /* 42 */
    int cam_pos[3];             /* 44, 48, 52 */
    SVECTOR obj_cam;            /* 56 */
    short cam_mat[10];          /* 64 */
    int cam_trans[3];           /* 84, 88, 92 */
    short mv_mat[10];           /* 96 */
    unsigned char pad_12[132];
    short inv_mat[10];          /* 248 */
    int rel_pos[3];             /* 268, 272, 276 */
    SVECTOR rel_svec;           /* 280 */
    ScratchSubdivVert *subdiv_stk_tail[4]; /* 288..303 */
    ScratchSubdivVert subdiv_v[35];        /* 304..863 */
    ObjXform body_xf;           /* 864..903 */
    unsigned int uv_clut_base;  /* 904 */
    short flip;                 /* 908 */
    unsigned char pad_10[18];
    unsigned int *ot;           /* 928 */
    unsigned int *pkt;          /* 932 */
    unsigned short clut;        /* 936 */
    unsigned short tpage;       /* 938 */
    ObjXform obj_xf;            /* 940..979 */
} WheelMeshRenderCtx;

/* Scratchpad car body (+0x360) and wheel (+0x3ac) ObjXform pair. */
typedef struct WheelTransformCtx {
    RenderCtx render;           /* 0..155 */
    ScratchSubdivHead subdiv_hdr; /* 156..203 */
    ScratchSubdivVert *subdiv_stk[25]; /* 204..303 */
    ScratchSubdivVert subdiv_v[35];    /* 304..863 */
    ObjXform body;              /* 864..903: pos at +864, mat at +884 */
    char pad_1[36]; /* 904..939 */
    ObjXform wheel;             /* 940..979: pos at +940, mat at +960 */
} WheelTransformCtx;

/* Model set entry and header: table of LOD models followed by the shared tail block. */
struct ModelEntry {
    int id;
    void *model;
};

struct ModelSet {
    char header[56];
    void *tail;
    unsigned short count;
    struct ModelEntry entries[1];
};

/* Model set tail block: 32-byte header followed by 24-byte and 32-byte record arrays. */
typedef struct ModelTailBlock {
    unsigned short compact_record_count;
    unsigned short wide_record_count;
    char pad_2[20];
    char *compact_records;
    char *wide_records;
} ModelTailBlock;

/* World placement: 32-bit position, Euler rotation angles, and 4.12 3x3 rotation matrix. */
typedef struct PlacementTransform {
    int pos[3];
    short rot[4];
    short m[3][3];
} PlacementTransform;

#endif /* CAR_MODEL_RENDER_H */
