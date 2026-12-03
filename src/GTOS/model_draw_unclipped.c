#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gte_inline.h"
#include "gt_render.h"
#include "model.h"
#include "gtos_internal.h"

/* Local GTE data transfer helpers. */
#define MODEL_SCHED_LOAD(x) __asm__ volatile ("" : : : "memory")
#define MODEL_SCHED_VAL(x) __asm__ volatile ("" : "=r"(x) : "0"(x))

#define GTE_LOAD_V01(v0, v1) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%0)\n\t" \
    "lwc2 $1, 4(%0)\n\t" \
    "lwc2 $2, 0(%1)\n\t" \
    "lwc2 $3, 4(%1)\n\t" \
    ".set reorder" \
    : : "r"(v0), "r"(v1))

#define GTE_LOAD_RGB12(rgb1_off, rgb2_off, ptr) \
    __asm__ volatile ( \
        "lwc2 $20, " #rgb1_off "(%0)\n\t" \
        "lwc2 $21, " #rgb2_off "(%0)" \
        : : "r"(ptr))

#define GTE_LOAD_V0_WORDS_AND_OPZ(w0, w1, opz) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %1, $0\n\t" \
    "mtc2 %2, $1\n\t" \
    "mfc2 %0, $24\n\t" \
    ".set reorder" \
    : "=r"(opz) : "r"(w0), "r"(w1))

#define GTE_SAVE_V012(v2, v1, v0) __asm__ volatile ( \
    "swc2 $0, %0\n\tswc2 $1, %1\n\t" \
    "swc2 $2, %2\n\tswc2 $3, %3\n\t" \
    "swc2 $4, %4\n\tswc2 $5, %5" \
    : "=m"((v2).w.xy), "=m"((v2).w.zp), \
      "=m"((v1).w.xy), "=m"((v1).w.zp), \
      "=m"((v0).w.xy), "=m"((v0).w.zp))

static inline void link_prim_ot(unsigned int *ot, void *p)
{
    unsigned int ot_next;
    unsigned int sh = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
}

/* Packed vertex/normal vector word overlay for 32-bit GTE transfers. */
typedef union {
    SVECTOR sv;
    struct {
        unsigned int xy;
        unsigned int zp;
    } w;
} ModelVert;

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

typedef struct {
    unsigned short pad;     /* 0 */
    union {
        struct {
            unsigned char u; /* 2 */
            unsigned char v; /* 3 */
        } b;
        unsigned short uv;   /* 2 */
    } tex;
    ModelVert pos;          /* 4 */
    unsigned int sxy;       /* 12 */
} SubVert; /* 16 bytes */

typedef struct {
    short lead_padding[20];
    unsigned short pos_shift;   /* 40 */
    short after_pos_shift_padding[57];
    unsigned int sub_rgb0;      /* 156 */
    unsigned int sub_rgb1;      /* 160 */
    unsigned int sub_clut_tp;   /* 164 */
    unsigned int *sub_ot;       /* 168 */
    void *sub_head;    /* 172 */
    void *sub_tail;    /* 176 */
    void *sub_cur;     /* 180 */
    int sub_thresh;             /* 184 */
    unsigned short sub_max_d;   /* 188 */
    unsigned short after_sub_max_d_padding[3];
    signed char sub_idx[8];     /* 196 */
    SubVert *sub_stack[25];     /* 204..303 */
    SubVert sub_verts[36];      /* 304..879 */
    unsigned int after_sub_verts_padding[6];
    unsigned int uv_clut_base;  /* 904 */
    short flip_cull;            /* 908 */
    short after_flip_cull_padding;
    unsigned int env_mask;      /* 912 */
    unsigned int env_clut_tp;   /* 916 */
    unsigned int after_env_clut_tp_padding[2];
    unsigned int *ot;           /* 928 */
    unsigned char *pkt;         /* 932 */
    struct Model *model;        /* 936 */
    ModelVert *verts;           /* 940 */
    ModelVert *normals;         /* 944 */
    unsigned int unused_after_normals[5];
    unsigned int env_rgb3;      /* 968 */
    unsigned int env_rgb4;      /* 972 */
    unsigned int unused_after_env_rgb[4];
    void *poly_ptr;             /* 992 */
} ModelRenderCtx;

#define MODEL_V0(verts, w0) (&(verts)[(w0) & 0x1ff])
#define MODEL_V1(verts, w0) (&(verts)[((w0) >> 9) & 0x1ff])
#define MODEL_V2(verts, w0) (&(verts)[((w0) >> 18) & 0x1ff])

/* Environment-mapped normal indices are 10-bit fields packed in w1[18:9], w1[28:19], w2[9:0], w2[19:10]. */
#define MODEL_ENV_N0_IDX(w1) (((w1) >> 9) & 0x3ff)
#define MODEL_ENV_N1_IDX(w1) (((w1) >> 19) & 0x3ff)
#define MODEL_ENV_N2_IDX(w2) ((w2) & 0x3ff)
#define MODEL_ENV_N3_IDX(w2) (((w2) >> 10) & 0x3ff)

#define MODEL_ENV_TRI_LOCAL_V(ctx, pkt, ot_e, w1, w2, tag_val) { \
    int _u, _v; \
    MODEL_ENV_TRI_BODY(ctx, pkt, ot_e, w1, w2, tag_val, _u, _v) \
}
#define MODEL_ENV_TRI(ctx, pkt, ot_e, w1, w2, tag_val, _v) { \
    int _u; \
    MODEL_ENV_TRI_BODY(ctx, pkt, ot_e, w1, w2, tag_val, _u, _v) \
}
#define MODEL_ENV_TRI_BODY(ctx, pkt, ot_e, w1, w2, tag_val, _u, _v) \
    ModelVert *_norms; \
    ModelVert *_np; \
    unsigned int _rgb, _ct, _sh, _tmp; \
    GTE_SWC2_V(12, ((PolyFT3Pkt *)(pkt))->w.sxy2); \
    GTE_SWC2_V(13, ((PolyFT3Pkt *)(pkt))->w.sxy1); \
    GTE_SWC2_V(14, ((PolyFT3Pkt *)(pkt))->w.sxy0); \
    _norms = (ctx)->normals; \
    _np = &_norms[MODEL_ENV_N0_IDX(w1)]; \
    GTE_LOAD_V0(_np); \
    _np = &_norms[MODEL_ENV_N1_IDX(w1)]; \
    GTE_LLV0BK(); \
    _rgb = (ctx)->env_rgb3; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT3Pkt *)(pkt))->p.u0 = _u; \
    ((PolyFT3Pkt *)(pkt))->p.v0 = _v; \
    GTE_LLV1BK(); \
    _norms += MODEL_ENV_N2_IDX(w2); \
    GTE_LOAD_V2(_norms); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT3Pkt *)(pkt))->p.u1 = _u; \
    ((PolyFT3Pkt *)(pkt))->p.v1 = _v; \
    GTE_LLV2BK(); \
    _ct = (ctx)->env_clut_tp; \
    ((PolyFT3Pkt *)(pkt))->w.tag = (tag_val); \
    ((PolyFT3Pkt *)(pkt))->p.clut = _ct; \
    ((PolyFT3Pkt *)(pkt))->w.rgb0 = _rgb; \
    ((PolyFT3Pkt *)(pkt))->p.tpage = _ct >> 16; \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT3Pkt *)(pkt))->p.u2 = _u; \
    _sh = (unsigned int)(pkt) << 8; \
    ((PolyFT3Pkt *)(pkt))->p.v2 = _v; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot_e)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
    (pkt) += sizeof(POLY_FT3);

#define MODEL_ENV_QUAD(ctx, pkt, ot_e, w1, w2) { \
    ModelVert *_norms; \
    ModelVert *_np; \
    unsigned int _sxy1 = (ctx)->sub_verts[1].sxy; \
    unsigned int _rgb, _ct, _sh, _tmp; \
    int _u, _v; \
    GTE_SWC2_V(12, ((PolyFT4Pkt *)(pkt))->w.sxy3); \
    GTE_SWC2_V(13, ((PolyFT4Pkt *)(pkt))->w.sxy0); \
    GTE_SWC2_V(14, ((PolyFT4Pkt *)(pkt))->w.sxy2); \
    ((PolyFT4Pkt *)(pkt))->w.sxy1 = _sxy1; \
    _norms = (ctx)->normals; \
    _np = &_norms[MODEL_ENV_N0_IDX(w1)]; \
    GTE_LOAD_V0(_np); \
    _np = &_norms[MODEL_ENV_N1_IDX(w1)]; \
    GTE_LLV0BK(); \
    _rgb = (ctx)->env_rgb4; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT4Pkt *)(pkt))->p.u0 = _u; \
    ((PolyFT4Pkt *)(pkt))->p.v0 = _v; \
    GTE_LLV1BK(); \
    _np = &_norms[MODEL_ENV_N2_IDX(w2)]; \
    GTE_LOAD_V2(_np); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT4Pkt *)(pkt))->p.u1 = _u; \
    ((PolyFT4Pkt *)(pkt))->p.v1 = _v; \
    GTE_LLV2BK(); \
    _norms += MODEL_ENV_N3_IDX(w2); \
    GTE_LOAD_V0(_norms); \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT4Pkt *)(pkt))->p.u3 = _u; \
    ((PolyFT4Pkt *)(pkt))->p.v3 = _v; \
    GTE_LLV0BK(); \
    _ct = (ctx)->env_clut_tp; \
    ((PolyFT4Pkt *)(pkt))->w.tag = 0x09000000; \
    ((PolyFT4Pkt *)(pkt))->p.clut = _ct; \
    ((PolyFT4Pkt *)(pkt))->w.rgb0 = _rgb; \
    ((PolyFT4Pkt *)(pkt))->p.tpage = _ct >> 16; \
    GTE_MFC2(9, _u); \
    GTE_MFC2(10, _v); \
    ((PolyFT4Pkt *)(pkt))->p.u2 = _u; \
    _sh = (unsigned int)(pkt) << 8; \
    ((PolyFT4Pkt *)(pkt))->p.v2 = _v; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot_e)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
    (pkt) = (void *)((PolyFT4Pkt *)(pkt) + 1); \
}

void model_draw_unclipped(struct Model *model, ModelRenderCtx *ctx_arg)
{
    ModelRenderCtx *ctx = ctx_arg;
    void *stream = model->prims[0];
    int count;
    unsigned int cur_w0;
    unsigned int quad_cur_w0;
    unsigned int *quad_ot;
    unsigned int pass_env_flag;
    ModelVert *pass_v2;
    int pass_ei;
    unsigned int quad_v3_1;
    unsigned int sh_w0_g3poly;
    void *sh_v1_ot;
    unsigned int sh_g4_ft3_w0;
    ModelVert *sh_f4sh_ft3v;
    unsigned int sh_14_w0;
    int sh_15_cur;
    void *pass_ot_or_vert;
    SubVert *sh_p2;
    SubVert *sh_p1;
    int sh_depth_shift;
    ctx->poly_ptr = stream;

    /* Pass 1: Flat triangles (F3) */
    count = model->prim_count[0];
    if ((unsigned short)count != 0) {
        ModelPolyF3 *poly = (ModelPolyF3 *)stream;
        unsigned char *pkt;
        ModelVert *verts;
        unsigned int *ot;
        int shift;
        int flip;
        unsigned int env_mask;
        ModelVert *v0;
        unsigned int v2_off;
        sh_w0_g3poly = poly->vidx;
        pkt = ctx->pkt;
        verts = ctx->verts;
        ot = ctx->ot;
        shift = ctx->pos_shift;
        flip = ctx->flip_cull;
        env_mask = ctx->env_mask;
        v0 = MODEL_V0(verts, sh_w0_g3poly);
        sh_v1_ot = MODEL_V1(verts, sh_w0_g3poly);
        v2_off = (sh_w0_g3poly >> 15) & 0xff8;
        pass_v2 = (ModelVert *)((char *)verts + v2_off);
        if (count != 0) {
            unsigned int env_tag = 0x07000000;
            unsigned int f3_tag = 0x04000000;
            do {
                unsigned int w1;
                unsigned int w2;
                int z_mode;
                int opz;
                int sz1, sz2, sz3;
                int cmp;
                int cull;
                unsigned int *ot_e;
                GTE_LOAD_V012(pass_v2, ((ModelVert *)sh_v1_ot), v0);
                count--;
                cur_w0 = sh_w0_g3poly;
                GTE_RTPT();
                sh_w0_g3poly = poly[1].vidx;
                w1 = poly->nidx0;
                w2 = poly->nidx1;
                v0 = MODEL_V0(verts, sh_w0_g3poly);
                sh_v1_ot = MODEL_V1(verts, sh_w0_g3poly);
                z_mode = w1 >> 31;
                GTE_NCLIP();
                v2_off = (sh_w0_g3poly >> 15) & 0xff8;
                pass_v2 = (ModelVert *)((char *)verts + v2_off);
                GTE_LOAD_RGB_AND_OPZ(poly->rgb, opz);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                if (flip != 0) opz = -opz;
                cmp = sz1 < sz2;
                cull = opz & (int)cur_w0;
                if (cmp == z_mode) sz1 = sz2;
                if (cull >= 0) {
                    cull = cur_w0 & env_mask;
                    cmp = sz1 < sz3;
                    if (cmp == z_mode) sz1 = sz3;
                    sz1 = (sz1 << shift) >> 13;
                    cmp = sz1 < 4096;
                    if (!cmp) sz1 = 4095;
                    ot_e = &ot[sz1];
                    if (cull != 0) {
                        MODEL_ENV_TRI(ctx, pkt, ot_e, w1, w2, env_tag, cull);
                    }
                    ((PolyF3Pkt *)pkt)->w.tag = f3_tag;
                    link_prim_ot(ot_e, pkt);
                    GTE_SWC2_V(12, ((PolyF3Pkt *)pkt)->w.sxy2);
                    GTE_SWC2_V(13, ((PolyF3Pkt *)pkt)->w.sxy1);
                    GTE_SWC2_V(14, ((PolyF3Pkt *)pkt)->w.sxy0);
                    GTE_SWC2_V(6, ((PolyF3Pkt *)pkt)->w.rgb0);
                    pkt += sizeof(POLY_F3);
                }
                poly++;
            } while (count != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = poly;
        ctx->pkt = pkt;
    }

    /* Pass 2: Flat quads (F4) */
    {
        ModelPolyF4 *poly = (ModelPolyF4 *)ctx->poly_ptr;
        pass_v2 = (ModelVert *)(int)model->prim_count[1];
        if ((unsigned short)(int)pass_v2 != 0) {
            unsigned char *pkt = ctx->pkt;
            ModelVert *pre_verts = ctx->verts;
            int flip = ctx->flip_cull;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            sh_14_w0 = poly->vidx;
            v0 = MODEL_V0(pre_verts, sh_14_w0);
            v1 = MODEL_V1(pre_verts, sh_14_w0);
            v2 = MODEL_V2(pre_verts, sh_14_w0);
            if ((int)pass_v2 != 0) {
                do {
                    unsigned int w1;
                    unsigned int v3_0;
                    int opz1;
                    int sz1, sz2, sz3;
                    int sz4;
                    int z_opz;
                    int cmp;
                    unsigned int env_flag;
                    ModelVert *verts;
                    ModelVert *v3;
                    GTE_LOAD_V012(v1, v2, v0);
                    verts = ctx->verts;
                    MODEL_SCHED_LOAD(verts);
                    sh_15_cur = sh_14_w0;
                    GTE_RTPT();
                    w1 = poly->nidx0;
                    sh_14_w0 = poly[1].vidx;
                    v3 = &verts[w1 & 0x1ff];
                    v3_0 = *(volatile unsigned int *)&v3->w.xy;
                    quad_v3_1 = *(volatile unsigned int *)&v3->w.zp;
                    GTE_NCLIP();
                    v0 = MODEL_V0(verts, sh_14_w0);
                    v1 = MODEL_V1(verts, sh_14_w0);
                    GTE_LOAD_V0_WORDS_AND_OPZ(v3_0, quad_v3_1, opz1);
                    GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    sh_v1_ot = ctx->ot;
                    sh_f4sh_ft3v = (ModelVert *)(int)ctx->pos_shift;
                    GTE_RTPS();
                    sh_g4_ft3_w0 = poly->nidx1;
                    MODEL_SCHED_LOAD(sh_g4_ft3_w0);
                    v2 = MODEL_V2(verts, sh_14_w0);
                    GTE_LWC2(6, poly->rgb);
                    z_opz = w1 >> 31;
                    GTE_MFC2(19, sz4);
                    env_flag = ctx->env_mask;
                    MODEL_SCHED_LOAD(env_flag);
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    pass_v2 = (ModelVert *)((int)pass_v2 - 1);
                    if (cmp == z_opz) sz1 = sz2;
                    env_flag &= sh_15_cur;
                    cmp = sz1 < sz3;
                    if (cmp == z_opz) sz1 = sz3;
                    opz1 = -opz1;
                    cmp = sz1 < sz4;
                    if (cmp == z_opz) sz1 = sz4;
                    GTE_MFC2(24, z_opz);
                    sz1 <<= (int)sh_f4sh_ft3v;
                    if (flip != 0) {
                        opz1 = -opz1;
                        z_opz = -z_opz;
                    }
                    cmp = (z_opz & opz1) & (int)sh_15_cur;
                    if (cmp >= 0) {
                        unsigned int *ot_e;
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &((unsigned int *)sh_v1_ot)[sz1];
                        if (env_flag != 0) {
                            MODEL_ENV_QUAD(ctx, pkt, ot_e, w1, sh_g4_ft3_w0);
                        }
                        ((PolyF4Pkt *)pkt)->w.tag = 0x05000000;
                        link_prim_ot(ot_e, pkt);
                        {
                            unsigned int quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, ((PolyF4Pkt *)pkt)->w.sxy3);
                            GTE_SWC2_V(13, ((PolyF4Pkt *)pkt)->w.sxy0);
                            GTE_SWC2_V(14, ((PolyF4Pkt *)pkt)->w.sxy2);
                            ((PolyF4Pkt *)pkt)->w.sxy1 = quad_sxy;
                            GTE_SWC2_V(6, ((PolyF4Pkt *)pkt)->w.rgb0);
                        }
                        pkt += sizeof(POLY_F4);
                    }
                    poly++;
                } while ((int)pass_v2 != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Pass 3: Gouraud triangles (G3) */
    count = model->prim_count[2];
    sh_w0_g3poly = (unsigned int)ctx->poly_ptr;
    if ((unsigned short)count != 0) {
        unsigned int w0 = ((ModelPolyG3 *)sh_w0_g3poly)->vidx;
        unsigned char *pkt = ctx->pkt;
        ModelVert *verts = ctx->verts;
        unsigned int *ot = ctx->ot;
        int shift = ctx->pos_shift;
        int flip = ctx->flip_cull;
        unsigned int env_mask = ctx->env_mask;
        ModelVert *v0 = MODEL_V0(verts, w0);
        unsigned int v2_off;
        pass_ot_or_vert = MODEL_V1(verts, w0);
        v2_off = (w0 >> 15) & 0xff8;
        pass_v2 = (ModelVert *)((char *)verts + v2_off);
        if (count != 0) {
            unsigned int env_tag = 0x07000000;
            do {
                unsigned int w1;
                unsigned int w2;
                int z_mode;
                int opz;
                int sz1, sz2, sz3;
                int cmp;
                int cull;
                unsigned int *ot_e;
                GTE_LOAD_V012(pass_v2, (ModelVert *)pass_ot_or_vert, v0);
                count--;
                cur_w0 = w0;
                GTE_RTPT();
                w0 = ((ModelPolyG3 *)sh_w0_g3poly)[1].vidx;
                w1 = ((ModelPolyG3 *)sh_w0_g3poly)->nidx0;
                w2 = ((ModelPolyG3 *)sh_w0_g3poly)->nidx1;
                v0 = MODEL_V0(verts, w0);
                pass_ot_or_vert = MODEL_V1(verts, w0);
                z_mode = w1 >> 31;
                GTE_NCLIP();
                v2_off = (w0 >> 15) & 0xff8;
                pass_v2 = (ModelVert *)((char *)verts + v2_off);
                GTE_LOAD_RGB_AND_OPZ(((ModelPolyG3 *)sh_w0_g3poly)->rgb0, opz);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                if (flip != 0) opz = -opz;
                cmp = sz1 < sz2;
                cull = opz & (int)cur_w0;
                if (cmp == z_mode) sz1 = sz2;
                if (cull >= 0) {
                    cull = cur_w0 & env_mask;
                    cmp = sz1 < sz3;
                    if (cmp == z_mode) sz1 = sz3;
                    sz1 = (sz1 << shift) >> 13;
                    cmp = sz1 < 4096;
                    if (!cmp) sz1 = 4095;
                    ot_e = &ot[sz1];
                    if (cull != 0) {
                        MODEL_ENV_TRI(ctx, pkt, ot_e, w1, w2, env_tag, cull);
                    }
                    GTE_LOAD_RGB12(16, 20, (ModelPolyG3 *)sh_w0_g3poly);
                    ((PolyG3Pkt *)pkt)->w.tag = 0x06000000;
                    link_prim_ot(ot_e, pkt);
                    GTE_SWC2_V(12, ((PolyG3Pkt *)pkt)->w.sxy2);
                    GTE_SWC2_V(13, ((PolyG3Pkt *)pkt)->w.sxy1);
                    GTE_SWC2_V(14, ((PolyG3Pkt *)pkt)->w.sxy0);
                    GTE_SWC2_V(6, ((PolyG3Pkt *)pkt)->w.rgb0);
                    GTE_SWC2_V(20, ((PolyG3Pkt *)pkt)->w.rgb1);
                    GTE_SWC2_V(21, ((PolyG3Pkt *)pkt)->w.rgb2);
                    pkt += sizeof(POLY_G3);
                }
                sh_w0_g3poly = (unsigned int)((ModelPolyG3 *)sh_w0_g3poly + 1);
            } while (count != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = (void *)sh_w0_g3poly;
        ctx->pkt = pkt;
    }

    /* Pass 4: Gouraud quads (G4) */
    {
        int count = model->prim_count[3];
        ModelPolyG4 *poly = (ModelPolyG4 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned char *pkt;
            ModelVert *pre_verts;
            int flip;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            sh_g4_ft3_w0 = poly->vidx;
            pkt = ctx->pkt;
            pre_verts = ctx->verts;
            flip = ctx->flip_cull;
            v0 = MODEL_V0(pre_verts, sh_g4_ft3_w0);
            v1 = MODEL_V1(pre_verts, sh_g4_ft3_w0);
            v2 = MODEL_V2(pre_verts, sh_g4_ft3_w0);
            if (count != 0) {
                do {
                    unsigned int w1;
                    unsigned int v3_0;
                    int opz1;
                    int sz1, sz2, sz4;
                    int sz3;
                    int z_opz;
                    int cmp;
                    unsigned int *ot_e;
                    unsigned int env_flag;
                    ModelVert *verts;
                    ModelVert *v3;
                    GTE_LOAD_V012(v1, v2, v0);
                    verts = ctx->verts;
                    MODEL_SCHED_LOAD(verts);
                    quad_cur_w0 = sh_g4_ft3_w0;
                    GTE_RTPT();
                    w1 = poly->nidx0;
                    sh_g4_ft3_w0 = poly[1].vidx;
                    v3 = &verts[w1 & 0x1ff];
                    v3_0 = *(volatile unsigned int *)&v3->w.xy;
                    quad_v3_1 = *(volatile unsigned int *)&v3->w.zp;
                    GTE_NCLIP();
                    v0 = MODEL_V0(verts, sh_g4_ft3_w0);
                    v1 = MODEL_V1(verts, sh_g4_ft3_w0);
                    GTE_LOAD_V0_WORDS_AND_OPZ(v3_0, quad_v3_1, opz1);
                    GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    quad_ot = ctx->ot;
                    sh_14_w0 = ctx->pos_shift;
                    GTE_RTPS();
                    sh_v1_ot = (void *)poly->nidx1;
                    MODEL_SCHED_LOAD(sh_v1_ot);
                    v2 = MODEL_V2(verts, sh_g4_ft3_w0);
                    GTE_LWC2(6, poly->rgb0);
                    z_opz = w1 >> 31;
                    GTE_MFC2(19, sz4);
                    env_flag = ctx->env_mask;
                    MODEL_SCHED_LOAD(env_flag);
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    count--;
                    if (cmp == z_opz) sz1 = sz2;
                    env_flag &= quad_cur_w0;
                    cmp = sz1 < sz3;
                    if (cmp == z_opz) sz1 = sz3;
                    opz1 = -opz1;
                    cmp = sz1 < sz4;
                    if (cmp == z_opz) sz1 = sz4;
                    GTE_MFC2(24, z_opz);
                    sz1 <<= sh_14_w0;
                    if (flip != 0) {
                        opz1 = -opz1;
                        z_opz = -z_opz;
                    }
                    cmp = (z_opz & opz1) & (int)quad_cur_w0;
                    if (cmp >= 0) {
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &quad_ot[sz1];
                        if (env_flag != 0) {
                            MODEL_ENV_QUAD(ctx, pkt, ot_e, w1, (unsigned int)sh_v1_ot);
                        }
                        GTE_LWC2(20, poly->rgb1);
                        GTE_LWC2(21, poly->rgb2);
                        GTE_LWC2(22, poly->rgb3);
                        ((PolyG4Pkt *)pkt)->w.tag = 0x08000000;
                        link_prim_ot(ot_e, pkt);
                        {
                            unsigned int quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, ((PolyG4Pkt *)pkt)->w.sxy3);
                            GTE_SWC2_V(13, ((PolyG4Pkt *)pkt)->w.sxy0);
                            GTE_SWC2_V(14, ((PolyG4Pkt *)pkt)->w.sxy2);
                            ((PolyG4Pkt *)pkt)->w.sxy1 = quad_sxy;
                            GTE_SWC2_V(6, ((PolyG4Pkt *)pkt)->w.rgb0);
                            GTE_SWC2_V(20, ((PolyG4Pkt *)pkt)->w.rgb1);
                            GTE_SWC2_V(21, ((PolyG4Pkt *)pkt)->w.rgb3);
                            GTE_SWC2_V(22, ((PolyG4Pkt *)pkt)->w.rgb2);
                        }
                        pkt += sizeof(POLY_G4);
                    }
                    poly++;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Pass 5: Flat-textured triangles with subdivision (FT3) */
    {
        ModelPolyFT3 *poly;
        pass_v2 = (ModelVert *)(int)model->prim_count[4];
        poly = (ModelPolyFT3 *)ctx->poly_ptr;
        if ((unsigned short)(int)pass_v2 != 0) {
            unsigned char *pkt = ctx->pkt;
            int shift;
            int flip;
            unsigned int env_mask;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            pass_ot_or_vert = ctx->ot;
            sh_f4sh_ft3v = ctx->verts;
            shift = ctx->pos_shift;
            flip = ctx->flip_cull;
            sh_g4_ft3_w0 = poly->vidx;
            env_mask = ctx->env_mask;
            v0 = MODEL_V0(sh_f4sh_ft3v, sh_g4_ft3_w0);
            v1 = MODEL_V1(sh_f4sh_ft3v, sh_g4_ft3_w0);
            v2 = MODEL_V2(sh_f4sh_ft3v, sh_g4_ft3_w0);
            if ((int)pass_v2 != 0) {
                unsigned int ft3_tag = 0x07000000;
                do {
                    unsigned int w1;
                    unsigned int env_flag;
                    int z_mode;
                    int opz;
                    int sz1, sz2, sz3;
                    int cmp;
                    int cull;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v2, v1, v0);
                    pass_v2 = (ModelVert *)((int)pass_v2 - 1);
                    cur_w0 = sh_g4_ft3_w0;
                    GTE_RTPT();
                    sh_g4_ft3_w0 = poly[1].vidx;
                    w1 = *(volatile unsigned int *)&poly->nidx0;
                    sh_14_w0 = *(volatile unsigned int *)&poly->nidx1;
                    v0 = MODEL_V0(sh_f4sh_ft3v, sh_g4_ft3_w0);
                    v1 = MODEL_V1(sh_f4sh_ft3v, sh_g4_ft3_w0);
                    z_mode = w1 >> 31;
                    GTE_NCLIP();
                    v2 = MODEL_V2(sh_f4sh_ft3v, sh_g4_ft3_w0);
                    GTE_LOAD_RGB_AND_OPZ(poly->rgb0, opz);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    if (flip != 0) opz = -opz;
                    cmp = sz1 < sz2;
                    cull = opz & (int)cur_w0;
                    if (cmp == z_mode) sz1 = sz2;
                    if (cull >= 0) {
                        cmp = sz1 < sz3;
                        env_flag = cur_w0 & env_mask;
                        if (cmp == z_mode) sz1 = sz3;
                        sz1 <<= shift;
                        if (opz < 0) opz = -opz;
                        sz1 >>= 13;
                        cmp = sz1 < 4096;
                        if (!cmp) sz1 = 4095;
                        ot_e = &((unsigned int *)pass_ot_or_vert)[sz1];
                        if (env_flag != 0) {
                            GTE_SAVE_V012(ctx->sub_verts[2].pos, ctx->sub_verts[1].pos, ctx->sub_verts[0].pos);
                            MODEL_ENV_TRI_LOCAL_V(ctx, pkt, ot_e, w1, sh_14_w0, ft3_tag);
                        }
                        {
                            unsigned int uv0 = poly->uv0_clut;
                            unsigned int base = ctx->uv_clut_base;
                            unsigned int uv1 = poly->uv1_tpage;
                            unsigned int uv2 = poly->uv2;
                            int small;
                            uv0 += base;
                            small = opz < 800;
                            if (!small) {
                                SubVert **stk;
                                SubVert *vp;
                                SubVert *c0;
                                SubVert *c1;
                                ctx->sub_max_d = 5;
                                ctx->sub_ot = ot_e;
                                ctx->sub_head = pkt;
                                ctx->sub_thresh = 1152;
                                ctx->sub_verts[0].tex.uv = uv0;
                                ctx->sub_verts[1].tex.uv = uv1;
                                ctx->sub_verts[2].tex.uv = uv2;
                                if (env_flag == 0) {
                                    GTE_SAVE_V012(ctx->sub_verts[2].pos, ctx->sub_verts[1].pos, ctx->sub_verts[0].pos);
                                }
                                GTE_SWC2_V(6, ctx->sub_rgb0);
                                ctx->sub_clut_tp = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                GTE_SWC2_V(12, ctx->sub_verts[2].sxy);
                                GTE_SWC2_V(13, ctx->sub_verts[1].sxy);
                                GTE_SWC2_V(14, ctx->sub_verts[0].sxy);

                                sh_depth_shift = 0;
                                stk = ctx->sub_stack;
                                {
                                    void *hd = ctx->sub_head;
                                    stk[0] = &ctx->sub_verts[0];
                                    stk[1] = &ctx->sub_verts[1];
                                    stk[2] = &ctx->sub_verts[2];
                                    vp = &ctx->sub_verts[3];
                                    ctx->sub_tail = hd;
                                    ctx->sub_cur = hd;
                                }
                                ctx->sub_rgb1 = ctx->sub_rgb0 | 0x08000000;

                            tri_top:
                                {
                                    SubVert *p0 = stk[0];
                                    sh_p1 = stk[1];
                                    sh_p2 = stk[2];
                                    
                                    { int a = p0->pos.sv.vx, b = sh_p1->pos.sv.vx, c = sh_p2->pos.sv.vx; vp[0].pos.sv.vx = (a + b) >> 1; vp[1].pos.sv.vx = (b + c) >> 1; vp[2].pos.sv.vx = (c + a) >> 1; }
                                    { int a = p0->pos.sv.vy, b = sh_p1->pos.sv.vy, c = sh_p2->pos.sv.vy; vp[0].pos.sv.vy = (a + b) >> 1; vp[1].pos.sv.vy = (b + c) >> 1; vp[2].pos.sv.vy = (c + a) >> 1; }
                                    { int a = p0->pos.sv.vz, b = sh_p1->pos.sv.vz, c = sh_p2->pos.sv.vz; vp[0].pos.sv.vz = (a + b) >> 1; vp[1].pos.sv.vz = (b + c) >> 1; vp[2].pos.sv.vz = (c + a) >> 1; }
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $0, 4(%0)\n\t"
                                        "lwc2 $1, 8(%0)\n\t"
                                        "lwc2 $2, 20(%0)\n\t"
                                        "lwc2 $3, 24(%0)\n\t"
                                        "lwc2 $4, 36(%0)\n\t"
                                        "lwc2 $5, 40(%0)\n\t"
                                        ".set reorder"
                                        : : "r"(vp));
                                    {
                                        int a = p0->tex.b.u, b = sh_p1->tex.b.u, c;
                                        GTE_RTPT();
                                        c = sh_p2->tex.b.u;
                                        vp[0].tex.b.u = (a + b) >> 1; vp[1].tex.b.u = (b + c) >> 1; vp[2].tex.b.u = (c + a) >> 1;
                                    }
                                    { int a = p0->tex.b.v, b = sh_p1->tex.b.v, c = sh_p2->tex.b.v; vp[0].tex.b.v = (a + b) >> 1; vp[1].tex.b.v = (b + c) >> 1; vp[2].tex.b.v = (c + a) >> 1; }
                                    GTE_SWC2_V(12, vp[0].sxy);
                                    GTE_SWC2_V(13, vp[1].sxy);
                                    GTE_SWC2_V(14, vp[2].sxy);
                                }

                                {
                                    PolyFT3Pkt *cp = (PolyFT3Pkt *)ctx->sub_cur;
                                    unsigned int rgb;
                                    unsigned int clut;
                                    MODEL_SCHED_LOAD(cp);
                                    env_flag = 7;
                                    rgb = ctx->sub_rgb0;
                                    LWL_OFF(clut, ctx, 165);
                                    sh_p1 = (SubVert *)ctx->sub_clut_tp;
                                    MODEL_SCHED_VAL(sh_p1);
                                    pass_ei = 2;
                                    {
                                        int prev = 1;
                                        do {
                                            SubVert *va = stk[pass_ei];
                                            SubVert *vm;
                                            SubVert *vb;
                                            unsigned int uv_c, next_sh;
                                            int area;
                                            if (prev < 0) prev = 2;
                                            vm = &vp[prev];
                                            vb = stk[prev];
                                            GTE_LWC2(12, va->sxy);
                                            GTE_LWC2(13, vm->sxy);
                                            GTE_LWC2(14, vb->sxy);
                                            cp->hdr.len = env_flag;
                                            LWR_NEW(uv_c, vb, 2);
                                            GTE_NCLIP();
                                            LWR_OFF(clut, va, 2);
                                            cp->w.uv2 = uv_c;
                                            LWR_OFF(sh_p1, vm, 2);
                                            cp->w.uv0_clut = clut;
                                            cp->w.uv1_tpage = (unsigned int)sh_p1;
                                            next_sh = (unsigned int)(cp + 1) << 8;
                                            SWL_OFF(next_sh, cp, 2);
                                            GTE_MFC2(24, area);
                                            GTE_SWC2(12, cp->w.sxy0);
                                            GTE_SWC2(13, cp->w.sxy1);
                                            if (area != 0) {
                                                GTE_SWC2_V(14, cp->w.sxy2);
                                                cp->w.rgb0 = rgb;
                                                ctx->sub_tail = cp;
                                                cp++;
                                            }
                                            pass_ei--;
                                            prev = pass_ei - 1;
                                        } while (pass_ei >= 0);
                                    }
                                    ctx->sub_cur = cp;
                                }

                                pass_ei = 3;
                            tri_pop:
                                {
                                    {
                                        int prev;
                                        env_flag = 3;
                                        prev = pass_ei - 1;
                                        if (pass_ei >= 0) {
                                            do {
                                                PolyFT3Pkt *cp;
                                                unsigned int clut, tpage;
                                                int area, max_can, thr_lt;
                                                if (pass_ei == env_flag) {
                                                    c0 = &vp[0];
                                                    c1 = &vp[1];
                                                    sh_p1 = &vp[2];
                                                } else {
                                                    c0 = stk[pass_ei];
                                                    c1 = &vp[pass_ei];
                                                    if (prev < 0) prev = 2;
                                                    sh_p1 = &vp[prev];
                                                }
                                                pass_ei--;
                                                GTE_LWC2(12, c1->sxy);
                                                GTE_LWC2(13, c0->sxy);
                                                GTE_LWC2(14, sh_p1->sxy);
                                                max_can = ctx->sub_max_d;
                                                thr_lt = ctx->sub_thresh;
                                                GTE_NCLIP();
                                                cp = (PolyFT3Pkt *)ctx->sub_cur;
                                                max_can = sh_depth_shift < max_can;
                                                LWL_OFF(clut, ctx, 165);
                                                tpage = ctx->sub_clut_tp;
                                                LWR_OFF(clut, c1, 2);
                                                LWR_OFF(tpage, c0, 2);
                                                cp->w.uv0_clut = clut;
                                                cp->w.uv1_tpage = tpage;
                                                GTE_MFC2(24, area);
                                                GTE_SWC2(12, cp->w.sxy0);
                                                GTE_SWC2(13, cp->w.sxy1);
                                                if (area < 0) area = -area;
                                                thr_lt = area < thr_lt;
                                                GTE_SWC2_V(14, cp->w.sxy2);
                                                if (!thr_lt && max_can) {
                                                    goto tri_push;
                                                }
                                                {
                                                    unsigned int val = ctx->sub_rgb0;
                                                    PolyFT3Pkt *np;
                                                    unsigned int nsh;
                                                    LWR_OFF(tpage, sh_p1, 2);
                                                    *(volatile unsigned int *)&cp->w.rgb0 = val;
                                                    val = 7;
                                                    *(volatile unsigned int *)&cp->w.uv2 = tpage;
                                                    np = cp + 1;
                                                    cp->hdr.len = val;
                                                    nsh = (unsigned int)np << 8;
                                                    SWL_OFF(nsh, cp, 2);
                                                    prev = pass_ei - 1;
                                                    ctx->sub_tail = cp;
                                                    ctx->sub_cur = np;
                                                }
                                            } while (pass_ei >= 0);
                                        }
                                    }
                                    sh_depth_shift--;
                                    pass_ei = ctx->sub_idx[sh_depth_shift];
                                    stk -= 3;
                                    vp -= 3;
                                }
                                if (sh_depth_shift >= 0) goto tri_pop;
                                {
                                    unsigned int hsh = (unsigned int)ctx->sub_head << 8;
                                    unsigned int *sot = ctx->sub_ot;
                                    unsigned char *tail = ctx->sub_tail;
                                    unsigned int old;
                                    LWL_OFF(old, sot, 2);
                                    SWL_OFF(hsh, sot, 2);
                                    SWL_OFF(old, tail, 2);
                                }
                                pkt = ctx->sub_cur;
                                pass_ot_or_vert = ctx->ot;
                                sh_f4sh_ft3v = ctx->verts;
                                shift = ctx->pos_shift;
                                flip = ctx->flip_cull;
                                env_mask = ctx->env_mask;
                                goto tri_done;
                            tri_push:
                                ctx->sub_idx[sh_depth_shift] = pass_ei;
                                stk += 3;
                                stk[0] = c0;
                                stk[1] = c1;
                                stk[2] = sh_p1;
                                vp += 3;
                                sh_depth_shift++;
                                goto tri_top;
                            tri_done:;
                            } else {
                                ((PolyFT3Pkt *)pkt)->w.tag = ft3_tag;
                                link_prim_ot(ot_e, pkt);
                                ((PolyFT3Pkt *)pkt)->w.uv0_clut = uv0;
                                ((PolyFT3Pkt *)pkt)->w.uv1_tpage = uv1;
                                ((PolyFT3Pkt *)pkt)->w.uv2 = uv2;
                                GTE_SWC2_V(12, ((PolyFT3Pkt *)pkt)->w.sxy2);
                                GTE_SWC2_V(13, ((PolyFT3Pkt *)pkt)->w.sxy1);
                                GTE_SWC2_V(14, ((PolyFT3Pkt *)pkt)->w.sxy0);
                                GTE_SWC2_V(6, ((PolyFT3Pkt *)pkt)->w.rgb0);
                                pkt += sizeof(POLY_FT3);
                            }
                        }
                    }
                    poly++;
                } while ((int)pass_v2 != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Pass 6: Flat-textured quads with subdivision (FT4) */
    {
        int count = model->prim_count[5];
        ModelPolyFT4 *poly = (ModelPolyFT4 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned char *pkt;
            ModelVert *pre_verts;
            int flip;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            pass_v2 = (ModelVert *)poly->vidx;
            pkt = ctx->pkt;
            pre_verts = ctx->verts;
            flip = ctx->flip_cull;
            v0 = MODEL_V0(pre_verts, (unsigned int)pass_v2);
            v1 = MODEL_V1(pre_verts, (unsigned int)pass_v2);
            v2 = MODEL_V2(pre_verts, (unsigned int)pass_v2);
            if (count != 0) {
                do {
                    unsigned int cur_w0;
                    unsigned int w1;
                    unsigned int w2;
                    unsigned int v3_0;
                    int opz1;
                    int opz2;
                    int abs_area;
                    int sz1, sz2, sz3, sz4;
                    int z_mode;
                    int shift;
                    int cmp;
                    unsigned int *ot_e;
                    ModelVert *verts;
                    ModelVert *v3;
                    GTE_LOAD_V01(v1, v2);
                    GTE_SWC2_V(0, ctx->sub_verts[1].pos.w.xy);
                    GTE_SWC2_V(1, ctx->sub_verts[1].pos.w.zp);
                    GTE_LOAD_V2(v0);
                    verts = ctx->verts;
                    MODEL_SCHED_LOAD(verts);
                    cur_w0 = (unsigned int)pass_v2;
                    GTE_RTPT();
                    w1 = poly->nidx0;
                    pass_v2 = (ModelVert *)poly[1].vidx;
                    v3 = &verts[w1 & 0x1ff];
                    v3_0 = *(volatile unsigned int *)&v3->w.xy;
                    quad_v3_1 = *(volatile unsigned int *)&v3->w.zp;
                    GTE_NCLIP();
                    v0 = MODEL_V0(verts, (unsigned int)pass_v2);
                    v1 = MODEL_V1(verts, (unsigned int)pass_v2);
                    GTE_LOAD_V0_WORDS_AND_OPZ(v3_0, quad_v3_1, opz1);
                    GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    quad_ot = ctx->ot;
                    shift = ctx->pos_shift;
                    GTE_RTPS();
                    w2 = poly->nidx1;
                    MODEL_SCHED_LOAD(w2);
                    v2 = MODEL_V2(verts, (unsigned int)pass_v2);
                    GTE_LWC2(6, poly->rgb0);
                    z_mode = w1 >> 31;
                    GTE_MFC2(19, sz4);
                    pass_env_flag = ctx->env_mask;
                    MODEL_SCHED_LOAD(pass_env_flag);
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    count--;
                    if (cmp == z_mode) sz1 = sz2;
                    pass_env_flag &= cur_w0;
                    cmp = sz1 < sz3;
                    if (cmp == z_mode) sz1 = sz3;
                    opz1 = -opz1;
                    cmp = sz1 < sz4;
                    if (cmp == z_mode) sz1 = sz4;
                    GTE_MFC2(24, opz2);
                    sz1 <<= shift;
                    if (flip != 0) {
                        opz1 = -opz1;
                        opz2 = -opz2;
                    }
                    {
                        int cull = opz2 & opz1;
                        if (opz1 < 0) opz1 = -opz1;
                        cull &= (int)cur_w0;
                        if (cull >= 0) {
                            sz1 >>= 13;
                            cmp = sz1 < 4096;
                            if (opz2 < 0) opz2 = -opz2;
                            abs_area = opz1 + opz2;
                            if (!cmp) sz1 = 4095;
                            ot_e = &quad_ot[sz1];
                            if (pass_env_flag != 0) {
                                GTE_SAVE_V012(ctx->sub_verts[3].pos, ctx->sub_verts[2].pos, ctx->sub_verts[0].pos);
                                MODEL_ENV_QUAD(ctx, pkt, ot_e, w1, w2);
                            }
                            {
                                unsigned int uv0 = poly->uv0_clut;
                                unsigned int base = ctx->uv_clut_base;
                                unsigned int uv23 = poly->uv2_uv3;
                                unsigned int uv1;
                                int small;
                                uv0 += base;
                                small = abs_area < 1568;
                                uv1 = poly->uv1_tpage;
                                if (!small) {
                                    SubVert **stk;
                                    SubVert *vp;
                                    SubVert *c0;
                                    SubVert *c2;
                                    SubVert *c3;
                                    int i;
                                    ctx->sub_max_d = 5;
                                    ctx->sub_ot = ot_e;
                                    ctx->sub_head = pkt;
                                    ctx->sub_thresh = 2048;
                                    ctx->sub_verts[0].tex.uv = uv0;
                                    ctx->sub_verts[1].tex.uv = uv1;
                                    ctx->sub_verts[2].tex.uv = uv23;
                                    SWL_OFF(uv23, ctx, 355);
                                    if (pass_env_flag == 0) {
                                        GTE_SAVE_V012(ctx->sub_verts[3].pos, ctx->sub_verts[2].pos, ctx->sub_verts[0].pos);
                                    }
                                    GTE_SWC2_V(6, ctx->sub_rgb0);
                                    ctx->sub_clut_tp = uv1;
                                    SWL_OFF(uv0, ctx, 165);
                                    GTE_SWC2_V(12, ctx->sub_verts[2].sxy);
                                    GTE_SWC2_V(13, ctx->sub_verts[0].sxy);
                                    GTE_SWC2_V(14, ctx->sub_verts[3].sxy);

                                    uv0 = 0xf7ffffffU;
                                    sh_15_cur = 0;
                                    stk = ctx->sub_stack;
                                    vp = &ctx->sub_verts[4];
                                    {
                                        void *hd = *(void * volatile *)&ctx->sub_head;
                                        unsigned int r0 = *(volatile unsigned int *)&ctx->sub_rgb0;
                                        stk[0] = &ctx->sub_verts[0];
                                        stk[1] = &ctx->sub_verts[1];
                                        stk[2] = &ctx->sub_verts[2];
                                        stk[3] = &ctx->sub_verts[3];
                                        r0 &= uv0;
                                        ctx->sub_tail = hd;
                                        ctx->sub_cur = hd;
                                        ctx->sub_rgb1 = r0;
                                    }

                                quad_top:
                                    {
                                        SubVert *p0 = stk[0], *p1 = stk[1], *p2 = stk[2], *p3 = stk[3];
                                        {
                                            int x1 = p1->pos.sv.vx, x2 = p2->pos.sv.vx, x0 = p0->pos.sv.vx, x3 = p3->pos.sv.vx;
                                            vp[2].pos.sv.vx = (x1 + x2) >> 1;
                                            vp[4].pos.sv.vx = (x3 + x0) >> 1;
                                            vp[1].pos.sv.vx = (x0 + x1) >> 1;
                                            vp[3].pos.sv.vx = (x2 + x3) >> 1;
                                            vp[0].pos.sv.vx = (x0 + x1 + x2 + x3) >> 2;
                                        }
                                        {
                                            int y1 = p1->pos.sv.vy, y2 = p2->pos.sv.vy, y0 = p0->pos.sv.vy, y3 = p3->pos.sv.vy;
                                            vp[2].pos.sv.vy = (y1 + y2) >> 1;
                                            vp[4].pos.sv.vy = (y3 + y0) >> 1;
                                            vp[1].pos.sv.vy = (y0 + y1) >> 1;
                                            vp[3].pos.sv.vy = (y2 + y3) >> 1;
                                            vp[0].pos.sv.vy = (y0 + y1 + y2 + y3) >> 2;
                                        }
                                        {
                                            int z1 = p1->pos.sv.vz, z2 = p2->pos.sv.vz, z0 = p0->pos.sv.vz, z3 = p3->pos.sv.vz;
                                            vp[2].pos.sv.vz = (z1 + z2) >> 1;
                                            vp[4].pos.sv.vz = (z3 + z0) >> 1;
                                            vp[1].pos.sv.vz = (z0 + z1) >> 1;
                                            vp[3].pos.sv.vz = (z2 + z3) >> 1;
                                            vp[0].pos.sv.vz = (z0 + z1 + z2 + z3) >> 2;
                                        }
                                        __asm__ volatile (
                                            ".set noreorder\n\t"
                                            "lwc2 $0, 4(%0)\n\t"
                                            "lwc2 $1, 8(%0)\n\t"
                                            "lwc2 $2, 20(%0)\n\t"
                                            "lwc2 $3, 24(%0)\n\t"
                                            "lwc2 $4, 36(%0)\n\t"
                                            "lwc2 $5, 40(%0)\n\t"
                                            ".set reorder"
                                            : : "r"(vp));
                                        {
                                            int u0 = p0->tex.b.u, u1 = p1->tex.b.u, u2, u3;
                                            GTE_RTPT();
                                            u2 = p2->tex.b.u; u3 = p3->tex.b.u;
                                            vp[2].tex.b.u = (u1 + u2) >> 1;
                                            *(volatile unsigned char *)&vp[4].tex.b.u = (u3 + u0) >> 1;
                                            *(volatile unsigned char *)&vp[1].tex.b.u = (u0 + u1) >> 1;
                                            vp[3].tex.b.u = (u2 + u3) >> 1;
                                            vp[0].tex.b.u = (u0 + u1 + u2 + u3) >> 2;
                                        }
                                        GTE_SWC2_V(12, vp[0].sxy);
                                        GTE_SWC2_V(13, vp[1].sxy);
                                        GTE_SWC2_V(14, vp[2].sxy);
                                        __asm__ volatile (
                                            ".set noreorder\n\t"
                                            "lwc2 $2, 52(%0)\n\t"
                                            "lwc2 $3, 56(%0)\n\t"
                                            "lwc2 $4, 68(%0)\n\t"
                                            "lwc2 $5, 72(%0)\n\t"
                                            ".set reorder"
                                            : : "r"(vp));
                                        {
                                            int v0_ = p0->tex.b.v, v1_ = p1->tex.b.v, v2_, v3_;
                                            GTE_RTPT();
                                            v2_ = p2->tex.b.v; v3_ = p3->tex.b.v;
                                            vp[2].tex.b.v = (v1_ + v2_) >> 1;
                                            *(volatile unsigned char *)&vp[4].tex.b.v = (v3_ + v0_) >> 1;
                                            *(volatile unsigned char *)&vp[1].tex.b.v = (v0_ + v1_) >> 1;
                                            vp[3].tex.b.v = (v2_ + v3_) >> 1;
                                            vp[0].tex.b.v = (v0_ + v1_ + v2_ + v3_) >> 2;
                                        }
                                        GTE_SWC2_V(13, vp[3].sxy);
                                        GTE_SWC2_V(14, vp[4].sxy);
                                    }

                                    {
                                        PolyFT3Pkt *cp = (PolyFT3Pkt *)ctx->sub_cur;
                                        unsigned int clut;
                                        MODEL_SCHED_LOAD(cp);
                                        shift = 7;
                                        LWL_OFF(clut, ctx, 165);
                                        sh_p1 = (SubVert *)ctx->sub_clut_tp;
                                        MODEL_SCHED_VAL(sh_p1);
                                        pass_ei = 3;
                                        do {
                                            SubVert *vb = stk[1];
                                            SubVert *vm = &vp[1];
                                            unsigned int uv_m;
                                            int area;
                                            opz1 = (int)stk[0];
                                            if (pass_ei == 0) vb = stk[-3];
                                            GTE_LWC2(12, ((SubVert *)opz1)->sxy);
                                            GTE_LWC2(13, vb->sxy);
                                            GTE_LWC2(14, vm->sxy);
                                            pass_ei--;
                                            stk++;
                                            GTE_NCLIP();
                                            {
                                                unsigned int rgb1 = ctx->sub_rgb1;
                                                LWR_OFF(clut, (SubVert *)opz1, 2);
                                                cp->w.rgb0 = rgb1;
                                            }
                                            LWR_OFF(sh_p1, vb, 2);
                                            cp->w.uv0_clut = clut;
                                            LWR_NEW(uv_m, vm, 2);
                                            cp->w.uv1_tpage = (unsigned int)sh_p1;
                                            cp->w.uv2 = uv_m;
                                            GTE_MFC2(24, area);
                                            GTE_SWC2_V(12, cp->w.sxy0);
                                            GTE_SWC2(13, cp->w.sxy1);
                                            if (area != 0) {
                                                PolyFT3Pkt *np;
                                                unsigned int nsh;
                                                GTE_SWC2_V(14, cp->w.sxy2);
                                                np = cp + 1;
                                                nsh = (unsigned int)np << 8;
                                                cp->hdr.len = shift;
                                                SWL_OFF(nsh, cp, 2);
                                                ctx->sub_tail = cp;
                                                cp = np;
                                            }
                                            vp++;
                                        } while (pass_ei >= 0);
                                        ctx->sub_cur = cp;
                                        stk -= 4;
                                        vp -= 4;
                                    }

                                    i = 3;
                                    do {
                                        {
                                            int prev = i - 1;
                                            if (i >= 0) {
                                                do {
                                                    unsigned int w9;
                                                    int odd = i & 1;
                                                    PolyFT4Pkt *cp;
                                                    unsigned int clut;
                                                    unsigned int tpage;
                                                    int area1;
                                                    int area2, thresh, max_d, diff;
                                                    prev &= 3;
                                                    if (odd == 0) {
                                                        c0 = stk[i];
                                                        sh_p1 = &vp[i + 1];
                                                        c2 = &vp[0];
                                                        c3 = &vp[prev + 1];
                                                    } else {
                                                        c0 = &vp[prev + 1];
                                                        sh_p1 = stk[i];
                                                        w9 = (unsigned int)(i << 4) + 16;
                                                        c2 = (SubVert *)((char *)vp + w9);
                                                        c3 = &vp[0];
                                                    }
                                                    i--;
                                                    GTE_LWC2(12, sh_p1->sxy);
                                                    GTE_LWC2(13, c0->sxy);
                                                    GTE_LWC2(14, c2->sxy);
                                                    cp = (PolyFT4Pkt *)ctx->sub_cur;
                                                    {
                                                        unsigned int rgb0 = ctx->sub_rgb0;
                                                        GTE_NCLIP();
                                                        cp->w.rgb0 = rgb0;
                                                    }
                                                    LWL_OFF(clut, ctx, 165);
                                                    tpage = ctx->sub_clut_tp;
                                                    LWR_OFF(clut, sh_p1, 2);
                                                    LWR_OFF(tpage, c0, 2);
                                                    cp->w.uv0_clut = clut;
                                                    cp->w.uv1_tpage = tpage;
                                                    LWR_OFF(clut, c2, 2);
                                                    GTE_MFC2(24, area1);
                                                    GTE_LWC2(12, c3->sxy);
                                                    LWR_OFF(tpage, c3, 2);
                                                    cp->w.uv2 = clut;
                                                    w9 = sh_p1->sxy;
                                                    GTE_NCLIP();
                                                    cp->w.uv3 = tpage;
                                                    cp->w.sxy0 = w9;
                                                    w9 = 9;
                                                    cp->hdr.len = w9;
                                                    w9 = (unsigned int)(cp + 1) << 8;
                                                    SWL_OFF(w9, cp, 2);
                                                    max_d = ctx->sub_max_d;
                                                    GTE_MFC2(24, area2);
                                                    thresh = ctx->sub_thresh;
                                                    MODEL_SCHED_LOAD(thresh);
                                                    diff = area1 - area2;
                                                    GTE_SWC2(13, cp->w.sxy1);
                                                    if (diff < 0) diff = -diff;
                                                    if (diff >= thresh) {
                                                        max_d = sh_15_cur < max_d;
                                                        if (max_d) goto quad_push;
                                                    }
                                                    GTE_SWC2_V(14, cp->w.sxy2);
                                                    GTE_SWC2_V(12, cp->w.sxy3);
                                                    prev = i - 1;
                                                    {
                                                        PolyFT4Pkt *np = cp + 1;
                                                        ctx->sub_tail = cp;
                                                        ctx->sub_cur = np;
                                                    }
                                                } while (i >= 0);
                                            }
                                        }
                                        sh_15_cur--;
                                        i = ctx->sub_idx[sh_15_cur];
                                        stk -= 4;
                                        vp -= 5;
                                    } while (sh_15_cur >= 0);
                                    {
                                        unsigned int hsh = (unsigned int)ctx->sub_head << 8;
                                        unsigned int *sot = ctx->sub_ot;
                                        unsigned char *tail = ctx->sub_tail;
                                        unsigned int old;
                                        LWL_OFF(old, sot, 2);
                                        SWL_OFF(hsh, sot, 2);
                                        SWL_OFF(old, tail, 2);
                                    }
                                    pkt = ctx->sub_cur;
                                    goto quad_done;
                                quad_push:
                                    ctx->sub_idx[sh_15_cur] = i;
                                    stk += 4;
                                    stk[0] = c0;
                                    stk[1] = sh_p1;
                                    stk[2] = c2;
                                    stk[3] = c3;
                                    vp += 5;
                                    sh_15_cur++;
                                    goto quad_top;
                                quad_done:;
                                } else {
                                    unsigned int quad_sxy;
                                    ((PolyFT4Pkt *)pkt)->w.tag = 0x09000000;
                                    link_prim_ot(ot_e, pkt);
                                    ((PolyFT4Pkt *)pkt)->w.uv0_clut = uv0;
                                    ((PolyFT4Pkt *)pkt)->w.uv1_tpage = uv1;
                                    ((PolyFT4Pkt *)pkt)->w.uv3 = uv23;
                                    SWL_OFF(uv23, pkt, 29);
                                    quad_sxy = ctx->sub_verts[1].sxy;
                                    GTE_SWC2_V(12, ((PolyFT4Pkt *)pkt)->w.sxy3);
                                    GTE_SWC2_V(13, ((PolyFT4Pkt *)pkt)->w.sxy0);
                                    GTE_SWC2_V(14, ((PolyFT4Pkt *)pkt)->w.sxy2);
                                    ((PolyFT4Pkt *)pkt)->w.sxy1 = quad_sxy;
                                    GTE_SWC2_V(6, ((PolyFT4Pkt *)pkt)->w.rgb0);
                                    pkt += sizeof(POLY_FT4);
                                }
                            }
                        }
                    }
                    poly++;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Pass 7: Gouraud-textured triangles (GT3) */
    {
        ModelPolyGT3 *poly;
        count = model->prim_count[6];
        poly = (ModelPolyGT3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned char *pkt;
            ModelVert *verts;
            unsigned int *ot;
            int shift;
            int flip;
            unsigned int env_mask;
            ModelVert *v0;
            ModelVert *v1;
            unsigned int v2_off;
            pass_env_flag = poly->vidx;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flip = ctx->flip_cull;
            env_mask = ctx->env_mask;
            v0 = MODEL_V0(verts, pass_env_flag);
            v1 = MODEL_V1(verts, pass_env_flag);
            v2_off = (pass_env_flag >> 15) & 0xff8;
            pass_v2 = (ModelVert *)((char *)verts + v2_off);
            if (count != 0) {
                do {
                    unsigned int w1;
                    unsigned int w2;
                    int z_mode;
                    int opz;
                    int sz1, sz2, sz3;
                    int cmp;
                    int cull;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(pass_v2, v1, v0);
                    count--;
                    cur_w0 = pass_env_flag;
                    GTE_RTPT();
                    pass_env_flag = poly[1].vidx;
                    w1 = poly->nidx0;
                    w2 = poly->nidx1;
                    v0 = MODEL_V0(verts, pass_env_flag);
                    v1 = MODEL_V1(verts, pass_env_flag);
                    z_mode = w1 >> 31;
                    GTE_NCLIP();
                    v2_off = (pass_env_flag >> 15) & 0xff8;
                    pass_v2 = (ModelVert *)((char *)verts + v2_off);
                    GTE_LOAD_RGB_AND_OPZ(poly->rgb0, opz);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    if (flip != 0) opz = -opz;
                    cmp = sz1 < sz2;
                    cull = opz & (int)cur_w0;
                    if (cmp == z_mode) sz1 = sz2;
                    if (cull >= 0) {
                        cull = cur_w0 & env_mask;
                        cmp = sz1 < sz3;
                        if (cmp == z_mode) sz1 = sz3;
                        sz1 = (sz1 << shift) >> 13;
                        cmp = sz1 < 4096;
                        if (!cmp) sz1 = 4095;
                        ot_e = &ot[sz1];
                        if (cull != 0) {
                            MODEL_ENV_TRI(ctx, pkt, ot_e, w1, w2, 0x07000000, cull);
                        }
                        GTE_LOAD_RGB12(28, 32, poly);
                        {
                            unsigned int uv0 = poly->uv0_clut;
                            unsigned int base = ctx->uv_clut_base;
                            unsigned int uv1 = poly->uv1_tpage;
                            unsigned int uv2 = poly->uv2;
                            ((PolyGT3Pkt *)pkt)->w.tag = 0x09000000;
                            {
                                unsigned int _sh = (unsigned int)pkt << 8;
                                unsigned int ot_next;
                                uv0 += base;
                                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                            }
                            ((PolyGT3Pkt *)pkt)->w.uv0_clut = uv0;
                            ((PolyGT3Pkt *)pkt)->w.uv1_tpage = uv1;
                            ((PolyGT3Pkt *)pkt)->w.uv2 = uv2;
                            GTE_SWC2_V(12, ((PolyGT3Pkt *)pkt)->w.sxy2);
                            GTE_SWC2_V(13, ((PolyGT3Pkt *)pkt)->w.sxy1);
                            GTE_SWC2_V(14, ((PolyGT3Pkt *)pkt)->w.sxy0);
                            GTE_SWC2_V(6, ((PolyGT3Pkt *)pkt)->w.rgb0);
                            GTE_SWC2_V(20, ((PolyGT3Pkt *)pkt)->w.rgb1);
                            GTE_SWC2_V(21, ((PolyGT3Pkt *)pkt)->w.rgb2);
                        }
                        pkt += sizeof(POLY_GT3);
                    }
                    poly++;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Pass 8: Gouraud-textured quads (GT4) */
    {
        int count = model->prim_count[7];
        ModelPolyGT4 *poly = (ModelPolyGT4 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            ModelVert *pre_verts = ctx->verts;
            int flip = ctx->flip_cull;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            sh_p2 = (SubVert *)ctx->pkt;
            sh_g4_ft3_w0 = poly->vidx;
            v0 = MODEL_V0(pre_verts, sh_g4_ft3_w0);
            v1 = MODEL_V1(pre_verts, sh_g4_ft3_w0);
            v2 = MODEL_V2(pre_verts, sh_g4_ft3_w0);
            if (count != 0) {
                do {
                    unsigned int w1;
                    unsigned int v3_0;
                    int opz1;
                    int sz1, sz3, sz4;
                    int sz2;
                    int z_opz;
                    int cmp;
                    unsigned int *ot_e;
                    unsigned int env_flag;
                    ModelVert *verts;
                    ModelVert *v3;
                    GTE_LOAD_V012(v1, v2, v0);
                    verts = ctx->verts;
                    MODEL_SCHED_LOAD(verts);
                    quad_cur_w0 = sh_g4_ft3_w0;
                    GTE_RTPT();
                    w1 = poly->nidx0;
                    sh_g4_ft3_w0 = poly[1].vidx;
                    v3 = &verts[w1 & 0x1ff];
                    v3_0 = *(volatile unsigned int *)&v3->w.xy;
                    quad_v3_1 = *(volatile unsigned int *)&v3->w.zp;
                    GTE_NCLIP();
                    v0 = MODEL_V0(verts, sh_g4_ft3_w0);
                    v1 = MODEL_V1(verts, sh_g4_ft3_w0);
                    GTE_LOAD_V0_WORDS_AND_OPZ(v3_0, quad_v3_1, opz1);
                    GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    quad_ot = ctx->ot;
                    sh_depth_shift = ctx->pos_shift;
                    GTE_RTPS();
                    sh_v1_ot = (void *)poly->nidx1;
                    MODEL_SCHED_LOAD(sh_v1_ot);
                    v2 = MODEL_V2(verts, sh_g4_ft3_w0);
                    GTE_LWC2(6, poly->rgb0);
                    z_opz = w1 >> 31;
                    GTE_MFC2(19, sz4);
                    env_flag = ctx->env_mask;
                    MODEL_SCHED_LOAD(env_flag);
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    count--;
                    if (cmp == z_opz) sz1 = sz2;
                    env_flag &= quad_cur_w0;
                    cmp = sz1 < sz3;
                    if (cmp == z_opz) sz1 = sz3;
                    opz1 = -opz1;
                    cmp = sz1 < sz4;
                    if (cmp == z_opz) sz1 = sz4;
                    GTE_MFC2(24, z_opz);
                    sz1 <<= sh_depth_shift;
                    if (flip != 0) {
                        opz1 = -opz1;
                        z_opz = -z_opz;
                    }
                    cmp = (z_opz & opz1) & (int)quad_cur_w0;
                    if (cmp >= 0) {
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &quad_ot[sz1];
                        if (env_flag != 0) {
                            MODEL_ENV_QUAD(ctx, sh_p2, ot_e, w1, (unsigned int)sh_v1_ot);
                        }
                        GTE_LWC2(20, poly->rgb1);
                        GTE_LWC2(21, poly->rgb2);
                        GTE_LWC2(22, poly->rgb3);
                        {
                            unsigned int uv0 = poly->uv0_clut;
                            unsigned int base = ctx->uv_clut_base;
                            unsigned int uv1 = poly->uv1_tpage;
                            unsigned int uv23 = poly->uv2_uv3;
                            unsigned int quad_sxy;
                            ((PolyGT4Pkt *)sh_p2)->w.tag = 0x0c000000;
                            {
                                unsigned int _sh = (unsigned int)sh_p2 << 8;
                                unsigned int ot_next;
                                uv0 += base;
                                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(sh_p2) : "memory");
                            }
                            ((PolyGT4Pkt *)sh_p2)->w.uv0_clut = uv0;
                            ((PolyGT4Pkt *)sh_p2)->w.uv1_tpage = uv1;
                            ((PolyGT4Pkt *)sh_p2)->w.uv3 = uv23;
                            SWL_OFF(uv23, sh_p2, 37);
                            quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, ((PolyGT4Pkt *)sh_p2)->w.sxy3);
                            GTE_SWC2_V(13, ((PolyGT4Pkt *)sh_p2)->w.sxy0);
                            GTE_SWC2_V(14, ((PolyGT4Pkt *)sh_p2)->w.sxy2);
                            ((PolyGT4Pkt *)sh_p2)->w.sxy1 = quad_sxy;
                            GTE_SWC2_V(6, ((PolyGT4Pkt *)sh_p2)->w.rgb0);
                            GTE_SWC2_V(20, ((PolyGT4Pkt *)sh_p2)->w.rgb1);
                            GTE_SWC2_V(21, ((PolyGT4Pkt *)sh_p2)->w.rgb3);
                            GTE_SWC2_V(22, ((PolyGT4Pkt *)sh_p2)->w.rgb2);
                        }
                        sh_p2 = (void *)((PolyGT4Pkt *)sh_p2 + 1);
                    }
                    poly++;
                } while (count != 0);
            }
            ctx->poly_ptr = poly;
            ctx->pkt = (unsigned char *)sh_p2;
        }
    }
}
