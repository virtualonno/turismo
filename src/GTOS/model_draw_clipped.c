#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gte_inline.h"
#include "gt_render.h"
#include "model.h"
#include "gtos_internal.h"
#include "model_vert.h"

#include "clip_poly_ctx.h"

typedef struct {
    unsigned short clip_flags; /* 0 */
    union {
        struct {
            unsigned char u;   /* 2 */
            unsigned char v;   /* 3 */
        } b;
        unsigned short uv;     /* 2 */
    } tex;
    ModelVert pos;             /* 4 */
    union {
        unsigned int sxy;
        struct { short sx, sy; } s;
    } sc;                      /* 12 */
} ClippedSubVert; /* 16 bytes */

typedef struct {
    ModelVert pos;             /* 0 */
    union {
        unsigned int sxy;
        struct { short sx, sy; } s;
    } sc;                      /* 8 */
    short u;                   /* 12 */
    short v;                   /* 14 */
    unsigned int rgb;          /* 16 */
    unsigned char pad_0[12];                /* 20..31 */
} ModelClipVert; /* 32 bytes */

typedef struct ModelClippedRenderCtx {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;               /* 4 */
    short scr_h;               /* 6 */
    unsigned short near_z;     /* 8 */
    unsigned char pad_1[30];
    unsigned short pos_shift;  /* 40 */
    short mat_shift;           /* 42 */
    int cam_pos[3];            /* 44..55 */
    SVECTOR obj_cam;           /* 56..63 */
    short cam_mat[10];         /* 64..83 */
    int cam_trans[3];          /* 84..95 */
    union {
        short m[10];
        int w[5];
    } mv_mat;                  /* 96..115 */
    unsigned char pad_2[40]; /* 116..155 */
    unsigned int clip_rgb;     /* 156 (sub_rgb0) */
    unsigned int sub_rgb1;     /* 160 */
    union {
        unsigned int clut_tp;
        struct { unsigned short clut, tpage; } s;
    } sub_ct;                  /* 164 */
    unsigned int *clip_ot;     /* 168 (sub_ot) */
    void *clip_pkt;            /* 172 (sub_head) */
    void *sub_tail;            /* 176 */
    void *clip_pkt_out;        /* 180 (sub_cur) */
    union {
        int sub_thresh;
        short clip_nverts;
    } clip_or_subdiv;
    unsigned short sub_max_d;  /* 188 */
    unsigned char pad_3[6]; /* 190..195 */
    signed char sub_idx[8];    /* 196..203 */
    ClippedSubVert *sub_stack[25];    /* 204..303 */
    union {
        ClippedSubVert sub_verts[29]; /* 304..767 */
        struct {
            unsigned char pad_4[20];        /* 304..323 */
            ModelClipVert v[4];     /* 324..451 */
        } clip;
    } vbuf;                    /* 304..767 */
    unsigned char pad_5[4];  /* 768..771 */
    ModelVert env_v[4];        /* 772..803 */
    unsigned char pad_6[100]; /* 804..903 */
    unsigned int uv_clut_base; /* 904 */
    short flip_cull;           /* 908 */
    unsigned int env_mask;     /* 912 */
    unsigned int env_clut_tp;  /* 916 */
    short gte_off_x;           /* 920 */
    short gte_off_y;           /* 922 */
    unsigned char pad_7[4]; /* 924 */
    unsigned int *ot;          /* 928 */
    void *pkt;                 /* 932 */
    struct Model *model;       /* 936 */
    ModelVert *verts;          /* 940 */
    ModelVert *normals;        /* 944 */
    unsigned int gte_llm[5];   /* 948..967 */
    unsigned int env_rgb3;     /* 968 */
    unsigned int env_rgb4;     /* 972 */
    ModelVert *save_v0;        /* 976 */
    ModelVert *save_v1;        /* 980 */
    ModelVert *save_v2;        /* 984 */
    unsigned char pad_8[4]; /* 988 */
    void *poly_ptr;            /* 992 */
    int save_count;            /* 996 */
    unsigned int save_w0;      /* 1000 */
    unsigned int saved_quad_sxy;    /* 1004 */
} ModelClippedRenderCtx;

static inline int clip_backface_test(ModelClippedRenderCtx *ctx)
{
    int cx = ctx->obj_cam.vx;
    int cy = ctx->obj_cam.vy;
    int cz = ctx->obj_cam.vz;
    int r0, r1, r2;
    {
        int ax = ctx->vbuf.clip.v[1].pos.sv.vx;
        int ay = ctx->vbuf.clip.v[1].pos.sv.vy;
        int az, dx, t, dz;
        int bx, bz;
        ax -= cx;
        GTE_CTC2(0, ax);
        ay -= cy;
        az = ctx->vbuf.clip.v[1].pos.sv.vz;
        GTE_CTC2(2, ay);
        dx = ctx->vbuf.clip.v[2].pos.sv.vx;
        az -= cz;
        GTE_CTC2(4, az);
        dx -= cx;
        t = ctx->vbuf.clip.v[2].pos.sv.vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(dx));
        dz = ctx->vbuf.clip.v[2].pos.sv.vz;
        t -= cy;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(t));
        dz -= cz;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(dz));
        bx = ctx->vbuf.clip.v[0].pos.sv.vx;
        t = ctx->vbuf.clip.v[0].pos.sv.vy;
        GTE_OP0();
        bz = ctx->vbuf.clip.v[0].pos.sv.vz;
        bx -= cx;
        t -= cy;
        bz -= cz;
        __asm__ volatile (
            ".set noreorder\n\t"
            "mfc2 %0, $25\n\t"
            "mfc2 %1, $26\n\t"
            "mfc2 %2, $27\n\t"
            ".set reorder"
            : "=r"(cx), "=r"(cy), "=r"(cz));
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $9\n\t"
            "mtc2 %1, $10\n\t"
            "mtc2 %2, $11\n\t"
            ".set reorder"
            : : "r"(bx), "r"(t), "r"(bz));
    }
    GTE_CTC2(16, (cx & 0xfff) | ((cy & 0xfff) << 16));
    cx >>= 12;
    cy >>= 12;
    GTE_CTC2(17, (cz & 0xfff) | ((cx & 0xfff) << 16));
    cz >>= 12;
    cx >>= 12;
    GTE_CTC2(18, (cy & 0xfff) | ((cz & 0xfff) << 16));
    cy >>= 12;
    cz >>= 12;
    GTE_CTC2(19, (cx & 0xffff) | (cy << 16));
    GTE_CTC2(20, cz);
    r0 = ctx->mv_mat.w[0];
    r1 = ctx->mv_mat.w[2];
    GTE_LCIR_SF0();
    r2 = ctx->mv_mat.w[4];
    __asm__ volatile (
        ".set noreorder\n\t"
        "ctc2 %3, $0\n\t"
        "ctc2 %4, $2\n\t"
        "ctc2 %5, $4\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        ".set reorder"
        : "=r"(r0), "=r"(r2), "=r"(r1)
        : "r"(r0), "r"(r1), "r"(r2));
    r0 >>= 12;
    r2 += r0;
    r2 >>= 12;
    r1 += r2;
    return r1;
}

static inline void restore_gte_env(ModelClippedRenderCtx *ctx)
{
    int ox = ctx->gte_off_x;
    int oy = ctx->gte_off_y;
    unsigned int odd, even;
    GTE_CTC2(13, ox);
    GTE_CTC2(14, oy);
    even = ctx->gte_llm[0];
    odd = ctx->gte_llm[1];
    GTE_CTC2_MEM(8, even);
    even = ctx->gte_llm[2];
    GTE_CTC2(9, odd);
    odd = ctx->gte_llm[3];
    GTE_CTC2(10, even);
    even = ctx->gte_llm[4];
    GTE_CTC2(11, odd);
    __asm__ volatile (".set noreorder\n\tctc2 %0, $12\n\t.set reorder" : : "r"(even));
}

#define SAVE_V012_CLIP(ctx) { \
    GTE_SWC2_V(0, (ctx)->vbuf.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->vbuf.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->vbuf.clip.v[1].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->vbuf.clip.v[1].pos.w.zp); \
    GTE_SWC2_V(4, (ctx)->vbuf.clip.v[0].pos.w.xy); \
    GTE_SWC2_V(5, (ctx)->vbuf.clip.v[0].pos.w.zp); \
}

#define SAVE_V012_QUAD_CLIP(ctx) { \
    GTE_SWC2_V(0, (ctx)->vbuf.clip.v[3].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->vbuf.clip.v[3].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->vbuf.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->vbuf.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(4, (ctx)->vbuf.clip.v[0].pos.w.xy); \
    GTE_SWC2_V(5, (ctx)->vbuf.clip.v[0].pos.w.zp); \
}

#define CHECK_SCREEN_TRI(span_limit, ctx, flag) { \
    int _min; \
    int _a; \
    int _b; \
    int _max; \
    int _c2; \
    int _lim, _span; \
    GTE_SWC2_V(12, (ctx)->vbuf.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->vbuf.clip.v[1].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->vbuf.clip.v[0].sc.sxy); \
    _min = (ctx)->vbuf.clip.v[0].sc.s.sx; \
    _a = (ctx)->vbuf.clip.v[1].sc.s.sx; \
    _b = (ctx)->vbuf.clip.v[2].sc.s.sx; \
    _max = _min; \
    _span = _a < _min; _c2 = _min < _a; \
    if (_span) _min = _a; \
    if (_c2) _max = _a; \
    _span = _b < _min; _c2 = _max < _b; \
    if (_span) _min = _b; \
    if (_c2) _max = _b; \
    span_limit = 1023; \
    _lim = (ctx)->scr_w; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) continue; \
    _min = span_limit - _span; (flag) |= _min; \
    _min = (ctx)->vbuf.clip.v[0].sc.s.sy; \
    _a = (ctx)->vbuf.clip.v[1].sc.s.sy; \
    _b = (ctx)->vbuf.clip.v[2].sc.s.sy; \
    _max = _min; \
    _span = _a < _min; _c2 = _min < _a; \
    if (_span) _min = _a; \
    if (_c2) _max = _a; \
    _span = _b < _min; _c2 = _max < _b; \
    if (_span) _min = _b; \
    if (_c2) _max = _b; \
    span_limit = 511; \
    _lim = (ctx)->scr_h; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) continue; \
    _min = span_limit - _span; (flag) |= _min; \
}

#define CHECK_SCREEN_QUAD(ctx, flag) { \
    GTE_SWC2_V(12, (ctx)->vbuf.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->vbuf.clip.v[0].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->vbuf.clip.v[3].sc.sxy); \
    CHECK_SCREEN_QUAD_NOSWC(ctx, flag); \
}
#define CHECK_SCREEN_QUAD_NOSWC(ctx, flag) { \
    int _min; \
    int _a; \
    int _b; \
    int _max; \
    int _c1; \
    int _cx2a, _cx2b, _cy2a, _cy2b; \
    int _lim, _span, _cap; \
    _min = (ctx)->vbuf.clip.v[0].sc.s.sx; \
    _a = (ctx)->vbuf.clip.v[1].sc.s.sx; \
    _max = _min; \
    _c1 = _a < _min; _cx2a = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->vbuf.clip.v[2].sc.s.sx; \
    if (_cx2a) _max = _a; \
    _c1 = _b < _min; _cx2b = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->vbuf.clip.v[3].sc.s.sx; \
    if (_cx2b) _max = _b; \
    _c1 = _a < _min; _cx2a = _max < _a; \
    if (_c1) _min = _a; \
    if (_cx2a) _max = _a; \
    _cap = 1023; \
    _lim = (ctx)->scr_w; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) continue; \
    (flag) |= _cap - _span; \
    _min = (ctx)->vbuf.clip.v[0].sc.s.sy; \
    _a = (ctx)->vbuf.clip.v[1].sc.s.sy; \
    _max = _min; \
    _c1 = _a < _min; _cy2a = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->vbuf.clip.v[2].sc.s.sy; \
    if (_cy2a) _max = _a; \
    _c1 = _b < _min; _cy2b = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->vbuf.clip.v[3].sc.s.sy; \
    if (_cy2b) _max = _b; \
    _c1 = _a < _min; _cy2a = _max < _a; \
    if (_c1) _min = _a; \
    if (_cy2a) _max = _a; \
    _cap = 511; \
    _lim = (ctx)->scr_h; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) continue; \
    (flag) |= _cap - _span; \
}

#define ENV_PASS_TRI(_u1, _v1, ctx, pkt, ot, poly, w1, flag, count, w0, restore_lbl, after_clip_extra, after_unclip_extra) do { \
    void *_p; \
    ModelVert *_norms; \
    ModelVert *_np; \
    unsigned int _w2; \
    unsigned int _rgb; \
    unsigned int _ct; \
    unsigned int _ct_hi; \
    int _u0; \
    int _u2; \
    int _v2; \
    GTE_SWC2_V(0, (ctx)->vbuf.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->vbuf.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->vbuf.clip.v[1].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->vbuf.clip.v[1].pos.w.zp); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, (ctx)->vbuf.clip.v[0].pos.w.xy); \
        GTE_SWC2_V(5, (ctx)->vbuf.clip.v[0].pos.w.zp); \
        GTE_SWC2_V(0, (ctx)->env_v[2].w.xy); \
        GTE_SWC2_V(1, (ctx)->env_v[2].w.zp); \
        GTE_SWC2_V(2, (ctx)->env_v[1].w.xy); \
        GTE_SWC2_V(3, (ctx)->env_v[1].w.zp); \
        GTE_SWC2_V(4, (ctx)->env_v[0].w.xy); \
        GTE_SWC2_V(5, (ctx)->env_v[0].w.zp); \
    } \
    _p = (pkt); \
    _norms = (ctx)->normals; \
    _w2 = (poly)->nidx1; \
    GTE_LOAD_V0(&_norms[((w1) >> 9) & 0x3ff]); \
    ot_off_shared = (w1) >> 16; ot_off_shared &= 0x1ff8; _np = (ModelVert *)((char *)_norms + ot_off_shared); \
    GTE_LLV0BK(); \
    _rgb = (ctx)->env_rgb3; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u0); GTE_MFC2(10, f4_pkt); \
    ((PolyFT3Pkt *)(pkt))->p.u0 = _u0; ((PolyFT3Pkt *)(pkt))->p.v0 = (int)f4_pkt; \
    GTE_LLV1BK(); \
    GTE_LOAD_V0(&_norms[_w2 & 0x3ff]); \
    GTE_MFC2(9, _u1); GTE_MFC2(10, _v1); \
    ((PolyFT3Pkt *)(pkt))->p.u1 = _u1; ((PolyFT3Pkt *)(pkt))->p.v1 = _v1; \
    GTE_LLV0BK(); \
    _ct = (ctx)->env_clut_tp; \
    _ct_hi = _ct >> 16; \
    if ((flag) < 0) { \
        int _env_clip_val; \
        _env_clip_val = 3; (ctx)->clip_or_subdiv.clip_nverts = _env_clip_val; \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->vbuf.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (((int)f4_pkt) << 7) | 0x40; (ctx)->vbuf.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->vbuf.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        (ctx)->clip_rgb = _rgb; \
        (ctx)->sub_ct.s.clut = _ct; \
        (ctx)->sub_ct.s.tpage = _ct_hi; \
        (ctx)->vbuf.clip.v[1].v = _env_clip_val; \
    } else { \
        ((PolyFT3Pkt *)_p)->w.tag = 0x07000000; \
        ((PolyFT3Pkt *)_p)->w.rgb0 = _rgb; \
        ((PolyFT3Pkt *)_p)->p.clut = _ct; \
        ((PolyFT3Pkt *)_p)->p.tpage = _ct_hi; \
    } \
    GTE_MFC2(9, _u2); GTE_MFC2(10, _v2); \
    ((PolyFT3Pkt *)_p)->p.u2 = _u2; ((PolyFT3Pkt *)_p)->p.v2 = _v2; \
    if ((flag) < 0) { \
        int _ret; \
        (ctx)->vbuf.clip.v[2].u = (_u2 << 7) | 0x40; \
        (ctx)->vbuf.clip.v[2].v = (_v2 << 7) | 0x40; \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        _ret = clip_poly_ft((ClipPolyCtx *)ctx); \
        (pkt) = (ctx)->clip_pkt_out; \
        (count) = (ctx)->save_count; \
        (w0) = (ctx)->save_w0; \
        if (_ret == 0) goto restore_lbl; \
        (flag) = -1; \
        GTE_LWC2(0, (ctx)->env_v[2].w.xy); \
        GTE_LWC2(1, (ctx)->env_v[2].w.zp); \
        GTE_LWC2(2, (ctx)->env_v[1].w.xy); \
        GTE_LWC2(3, (ctx)->env_v[1].w.zp); \
        GTE_LWC2(4, (ctx)->env_v[0].w.xy); \
        GTE_LWC2(5, (ctx)->env_v[0].w.zp); \
        after_clip_extra \
    } else { \
        GTE_SWC2_V(12, ((PolyFT3Pkt *)_p)->w.sxy2); \
        GTE_SWC2_V(13, ((PolyFT3Pkt *)_p)->w.sxy1); \
        GTE_SWC2_V(14, ((PolyFT3Pkt *)_p)->w.sxy0); \
        ADD_PRIM(ot, _p); \
        (pkt) = (PolyFT3Pkt *)_p + 1; \
        after_unclip_extra \
    } \
} while (0)

#define ENV_PASS_QUAD(normal_offset, ctx, pkt, ot, poly, w2_expr, w1, flag, count, w0, v0p, v1p, v2p, restore_lbl, after_clip_extra, after_unclip_extra) { \
    void *_p; \
    ModelVert *_norms; \
    ModelVert *_np; \
    unsigned int _ct; \
    unsigned int _ct_hi; \
    int _u0; \
    int _v0; \
    int _u1; \
    int _v1; \
    int _u2; \
    int _v2; \
    int _u3; \
    int _v3; \
    GTE_SWC2_V(0, (ctx)->vbuf.clip.v[3].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->vbuf.clip.v[3].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->vbuf.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->vbuf.clip.v[2].pos.w.zp); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, (ctx)->vbuf.clip.v[0].pos.w.xy); \
        GTE_SWC2_V(5, (ctx)->vbuf.clip.v[0].pos.w.zp); \
        GTE_SWC2_V(0, (ctx)->env_v[3].w.xy); \
        GTE_SWC2_V(1, (ctx)->env_v[3].w.zp); \
        GTE_SWC2_V(2, (ctx)->env_v[2].w.xy); \
        GTE_SWC2_V(3, (ctx)->env_v[2].w.zp); \
        GTE_SWC2_V(4, (ctx)->env_v[0].w.xy); \
        GTE_SWC2_V(5, (ctx)->env_v[0].w.zp); \
        (ctx)->env_v[1].w.xy = (ctx)->vbuf.clip.v[1].pos.w.xy; \
        (ctx)->env_v[1].w.zp = (ctx)->vbuf.clip.v[1].pos.w.zp; \
    } \
    _p = (pkt); \
    _norms = (ctx)->normals; \
    env_normals = (w2_expr); \
    GTE_LOAD_V0(&_norms[((w1) >> 9) & 0x3ff]); \
    normal_offset = ((w1) >> 16) & 0x1ff8; _np = (ModelVert *)((char *)_norms + normal_offset); \
    GTE_LLV0BK(); \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u0); GTE_MFC2(10, _v0); \
    ((PolyFT4Pkt *)(pkt))->p.u0 = _u0; ((PolyFT4Pkt *)(pkt))->p.v0 = _v0; \
    GTE_LLV1BK(); \
    GTE_LOAD_V0(&_norms[env_normals & 0x3ff]); \
    GTE_MFC2(9, _u1); GTE_MFC2(10, _v1); \
    ((PolyFT4Pkt *)(pkt))->p.u1 = _u1; ((PolyFT4Pkt *)(pkt))->p.v1 = _v1; \
    GTE_LLV0BK(); \
    env_normals = ((unsigned int)env_normals >> 7) & 0x1ff8; GTE_LOAD_V1((ModelVert *)((char *)_norms + env_normals)); \
    GTE_MFC2(9, _u2); GTE_MFC2(10, _v2); \
    ((PolyFT4Pkt *)(pkt))->p.u3 = _u2; ((PolyFT4Pkt *)(pkt))->p.v3 = _v2; \
    GTE_LLV1BK(); \
    _ct = (ctx)->env_clut_tp; \
    tri_pkt = (void *)(unsigned long)(ctx)->env_rgb4; \
    _ct_hi = _ct >> 16; \
    if ((flag) < 0) { \
        int _env_clip_val; \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->vbuf.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (_v0 << 7) | 0x40; (ctx)->vbuf.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->vbuf.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; (ctx)->vbuf.clip.v[1].v = _env_clip_val; \
        _env_clip_val = (_u2 << 7) | 0x40; (ctx)->vbuf.clip.v[2].u = _env_clip_val; \
        _env_clip_val = (_v2 << 7) | 0x40; (ctx)->vbuf.clip.v[2].v = _env_clip_val; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        _env_clip_val = 4; (ctx)->clip_or_subdiv.clip_nverts = _env_clip_val; \
        (ctx)->clip_rgb = (unsigned int)tri_pkt; \
        (ctx)->sub_ct.s.clut = _ct; \
        (ctx)->sub_ct.s.tpage = _ct_hi; \
    } else { \
        ((PolyFT4Pkt *)_p)->w.rgb0 = (unsigned int)tri_pkt; \
        ((PolyFT4Pkt *)_p)->w.tag = 0x09000000; \
        ((PolyFT4Pkt *)_p)->p.tpage = _ct_hi; \
        ((PolyFT4Pkt *)_p)->p.clut = _ct; \
    } \
    GTE_MFC2(9, _u3); GTE_MFC2(10, _v3); \
    ((PolyFT4Pkt *)_p)->p.u2 = _u3; ((PolyFT4Pkt *)_p)->p.v2 = _v3; \
    if ((flag) < 0) { \
        int _ret; \
        (ctx)->vbuf.clip.v[3].u = (_u3 << 7) | 0x40; \
        (ctx)->vbuf.clip.v[3].v = (_v3 << 7) | 0x40; \
        (ctx)->poly_ptr = (poly); \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        (ctx)->save_v0 = (v0p); \
        (ctx)->save_v1 = (v1p); \
        (ctx)->save_v2 = (v2p); \
        _ret = clip_poly_ft((ClipPolyCtx *)ctx); \
        (pkt) = (ctx)->clip_pkt_out; \
        (poly) = (ctx)->poly_ptr; \
        (count) = (ctx)->save_count; \
        (w0) = (ctx)->save_w0; \
        (v0p) = (ctx)->save_v0; \
        (v1p) = (ctx)->save_v1; \
        (v2p) = (ctx)->save_v2; \
        if (_ret == 0) goto restore_lbl; \
        (flag) = -1; \
        GTE_LWC2(0, (ctx)->env_v[3].w.xy); \
        GTE_LWC2(1, (ctx)->env_v[3].w.zp); \
        GTE_LWC2(2, (ctx)->env_v[2].w.xy); \
        GTE_LWC2(3, (ctx)->env_v[2].w.zp); \
        GTE_LWC2(4, (ctx)->env_v[0].w.xy); \
        GTE_LWC2(5, (ctx)->env_v[0].w.zp); \
        { \
            int _s0 = (ctx)->env_v[1].w.xy; \
            int _s1 = (ctx)->env_v[1].w.zp; \
            after_clip_extra \
            (ctx)->vbuf.clip.v[1].pos.w.xy = _s0; \
            (ctx)->vbuf.clip.v[1].pos.w.zp = _s1; \
        } \
    } else { \
        unsigned int env_sxy = (ctx)->saved_quad_sxy; \
        GTE_SWC2_V(12, ((PolyFT4Pkt *)_p)->w.sxy3); \
        GTE_SWC2_V(13, ((PolyFT4Pkt *)_p)->w.sxy0); \
        GTE_SWC2_V(14, ((PolyFT4Pkt *)_p)->w.sxy2); \
        ((PolyFT4Pkt *)_p)->w.sxy1 = env_sxy; \
        ADD_PRIM(ot, _p); \
        (pkt) = (PolyFT4Pkt *)_p + 1; \
        after_unclip_extra \
    } \
}

void model_draw_clipped(struct Model *model, ModelClippedRenderCtx *ctx)
{
    void *quad_pkt;
    void *tri_pkt;
    void *f4_pkt;
    int pass_opz;
    ModelVert *quad_vertices;
    void *sh_12_poly;
    int sh_10_ti_shift;
    int reverse_cull;
    unsigned int tri_cur_w0;
    int pass_all_and;
    int pass_cull_area;
    int env_normals;
    int sub_vz;
    int pass_zmin_shift;
    unsigned int ot_off_shared;
    int pass_ei_near_z;
    unsigned int tri_normals;
    unsigned int poly_count;
    unsigned int normal_indices;
    void *sh_17_ptr;
    ModelPolyGT3 *gt3_poly;
    ModelVert *sh_22_v0_area;
    ModelVert *sh_vert_a;
    ModelVert *sh_vert_b;
    void *sh_ot_poly;
    {
        unsigned char *p0;
        p0 = (unsigned char *)model->prims[0];
        ctx->poly_ptr = p0;
    }

    /* Loop 1: F3 */
    {
        ModelPolyF3 *poly;
        int count;
        count = model->prim_count[0];
        poly = (ModelPolyF3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned int w0;
            ModelVert *verts;
            w0 = poly->vidx;
            tri_pkt = ctx->pkt;
            verts = ctx->verts;
            sh_22_v0_area = &verts[w0 & 0x1ff];
            sh_vert_a = &verts[(w0 >> 9) & 0x1ff];
            sh_vert_b = &verts[(w0 >> 18) & 0x1ff];
            if (count != 0) {
                do {
                unsigned int env_flag;
                int shift;
                int flag;
                int sz1;
                int sz2;
                int sz3;
                int max_z;
                int zval;
                int c1;
                int c2;

                GTE_LOAD_V012(sh_vert_b, sh_vert_a, sh_22_v0_area);
                verts = ctx->verts;
                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                __asm__ volatile ("" : : : "memory");
                tri_cur_w0 = w0;
                GTE_RTPT();
                w0 = poly[1].vidx;
                tri_normals = poly->nidx0;
                sh_22_v0_area = &verts[w0 & 0x1ff];
                sh_vert_a = &verts[(w0 >> 9) & 0x1ff];
                sh_vert_b = &verts[(w0 >> 18) & 0x1ff];
                /* kept: clobbers $s7 ($23) across GTE pass boundary to match GCC 2.7.2 global-alloc coloring. */
                __asm__ volatile ("" : : : "memory", "$23");
                sh_17_ptr = ctx->ot;
                shift = ctx->pos_shift;
                GTE_GET_CTRL(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_ei_near_z = ctx->near_z;
                reverse_cull = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, pass_opz);
                if (reverse_cull != 0) pass_opz = -pass_opz;
                {
                    int z_mode;
                    c1 = max_z < pass_ei_near_z;
                    z_mode = tri_normals >> 31;
                    if (c1) continue;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                max_z = pass_opz & (int)tri_cur_w0;
                if (flag < 0) {
                    max_z = 0;
                    if ((int)tri_cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        max_z = clip_backface_test(ctx) ^ reverse_cull;
                    }
                }
                if (max_z < 0) continue;
                zval >>= 13;
                env_flag = ctx->env_mask;
                c1 = zval < 4096;
                env_flag &= tri_cur_w0;
                if (!c1) zval = 4095;
                sh_17_ptr = &((unsigned int *)sh_17_ptr)[zval];
                CHECK_SCREEN_TRI(zval, ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, (unsigned int *)sh_17_ptr, poly, tri_normals, flag, count, w0, f3_restore, ;, ;);
                }
                GTE_LWC2(6, poly->rgb);
                if (flag < 0) {
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = (unsigned int *)sh_17_ptr;
                    ctx->clip_pkt = tri_pkt;
                    ctx->clip_or_subdiv.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    clip_poly_flat((ClipPolyCtx *)ctx);
                    tri_pkt = ctx->clip_pkt_out;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                f3_restore:
                    restore_gte_env(ctx);
                } else {
                    ((PolyF3Pkt *)tri_pkt)->w.tag = 0x04000000;
                    GTE_SWC2_V(14, ((PolyF3Pkt *)tri_pkt)->w.sxy0);
                    GTE_SWC2_V(13, ((PolyF3Pkt *)tri_pkt)->w.sxy1);
                    GTE_SWC2_V(12, ((PolyF3Pkt *)tri_pkt)->w.sxy2);
                    GTE_SWC2_V(6, ((PolyF3Pkt *)tri_pkt)->w.rgb0);
                    ADD_PRIM((unsigned int *)sh_17_ptr, tri_pkt);
                    tri_pkt = (PolyF3Pkt *)tri_pkt + 1;
                }
                } while (poly++, count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = tri_pkt;
        }
    }

    /* Loop 2: F4 */
    poly_count = model->prim_count[1];
    sh_17_ptr = ctx->poly_ptr;
    if ((unsigned short)poly_count != 0) {
        int flip;
        unsigned int poly_w0;
        ModelVert *vert0;
        ModelVert *vert2;
        f4_pkt = ctx->pkt;
        poly_w0 = ((ModelPolyF4 *)sh_17_ptr)->vidx;
        quad_vertices = ctx->verts;
        vert0 = &quad_vertices[poly_w0 & 0x1ff];
        sh_vert_b = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
        vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
        if (poly_count != 0) {
            do {
            unsigned int cur_w0;
            unsigned int v3_0;
            unsigned int v3_1;
            unsigned int env_flag;
            unsigned int *ot;
            ModelVert *vert3;
            int flag;
            int rtps_flag;
            int opz1;
            int sz1;
            int sz2;
            int sz3;
            int sz4;
            int max_z;
            int zval;
            int c1;
            int c2;

            GTE_LOAD_V0(sh_vert_b);
            GTE_LOAD_V1(vert2);
            GTE_SWC2_V(0, ctx->vbuf.clip.v[1].pos.w.xy);
            GTE_SWC2_V(1, ctx->vbuf.clip.v[1].pos.w.zp);
            GTE_LOAD_V2(vert0);
            quad_vertices = ctx->verts;
            /* kept: clobbers $s7 ($23) across GTE pass boundary to match GCC 2.7.2 global-alloc coloring. */
            __asm__ volatile ("" : : : "memory", "$23");
            cur_w0 = poly_w0;
            GTE_RTPT();
            normal_indices = ((ModelPolyF4 *)sh_17_ptr)->nidx0;
            poly_w0 = ((ModelPolyF4 *)sh_17_ptr)[1].vidx;
            vert3 = &quad_vertices[normal_indices & 0x1ff];
            v3_0 = vert3->w.xy;
            v3_1 = vert3->w.zp;
            GTE_SWC2_V(12, ctx->saved_quad_sxy);
            GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sc.sxy);
            GTE_GET_CTRL(31, flag);
            flip = ctx->flip_cull;
            ot = ctx->ot;
            GTE_NCLIP();
            vert0 = &quad_vertices[poly_w0 & 0x1ff];
            sh_vert_b = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
            GTE_MFC2(24, opz1);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_opz = ctx->near_z;
            pass_ei_near_z = ctx->pos_shift;
            GTE_RTPS();
            vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
            if (flip == 0) opz1 = -opz1;
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            poly_count--;
            if (c2) max_z = sz3;
            GTE_GET_CTRL(31, rtps_flag);
            GTE_MFC2(19, sz4);
            flag |= rtps_flag;
            c1 = max_z < sz4;
            GTE_NCLIP();
            {
                int c4;
                int z_mode;
                c4 = sz4 < sz1;
                if (c1) max_z = sz4;
                if (c4) sz1 = sz4;
                c1 = max_z < pass_opz;
                z_mode = normal_indices >> 31;
                if (c1) continue;
                zval = sz1 << pass_ei_near_z;
                if (z_mode != 0) zval = max_z << pass_ei_near_z;
            }
            GTE_MFC2(24, pass_opz);
            max_z = (int)cur_w0 & opz1;
            if (flip != 0) pass_opz = -pass_opz;
            max_z &= pass_opz;
            if (flag < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    GTE_SWC2_V(2, ctx->vbuf.clip.v[2].pos.w.xy);
                    GTE_SWC2_V(3, ctx->vbuf.clip.v[2].pos.w.zp);
                    GTE_SWC2_V(4, ctx->vbuf.clip.v[0].pos.w.xy);
                    GTE_SWC2_V(5, ctx->vbuf.clip.v[0].pos.w.zp);
                    max_z = clip_backface_test(ctx) ^ flip;
                }
            }
            if (max_z < 0) continue;
            zval >>= 13;
            {
                int zok;
                env_flag = ctx->env_mask;
                zok = zval < 4096;
                env_flag &= cur_w0;
                if (!zok) zval = 4095;
                ot_off_shared = zval << 2;
                sh_ot_poly = (unsigned int *)((char *)ot + ot_off_shared);
            }
            CHECK_SCREEN_QUAD(ctx, flag);
            if (env_flag != 0) {
                ENV_PASS_QUAD(ot_off_shared, ctx, f4_pkt, ((unsigned int *)sh_ot_poly), sh_17_ptr, ((ModelPolyF4 *)sh_17_ptr)->nidx1, normal_indices, flag, poly_count, poly_w0, vert0, sh_vert_b, vert2, f4_restore, ;, ;);
            }
            GTE_LWC2(6, ((ModelPolyF4 *)sh_17_ptr)->rgb);
            if (flag < 0) {
                ctx->poly_ptr = sh_17_ptr;
                ctx->save_count = poly_count;
                ctx->save_w0 = poly_w0;
                ctx->save_v0 = vert0;
                ctx->save_v1 = sh_vert_b;
                ctx->save_v2 = vert2;
                ctx->clip_ot = ((unsigned int *)sh_ot_poly);
                ctx->clip_pkt = f4_pkt;
                ctx->clip_or_subdiv.clip_nverts = 4;
                SAVE_V012_QUAD_CLIP(ctx);
                GTE_SWC2_V(6, ctx->clip_rgb);
                clip_poly_flat((ClipPolyCtx *)ctx);
                f4_pkt = ctx->clip_pkt_out;
                sh_17_ptr = ctx->poly_ptr;
                poly_count = ctx->save_count;
                poly_w0 = ctx->save_w0;
                vert0 = ctx->save_v0;
                sh_vert_b = ctx->save_v1;
                vert2 = ctx->save_v2;
            f4_restore:
                restore_gte_env(ctx);
            } else {
                unsigned int quad_sxy;
                ((PolyF4Pkt *)f4_pkt)->w.tag = 0x05000000;
                quad_sxy = ctx->saved_quad_sxy;
                GTE_SWC2_V(12, ((PolyF4Pkt *)f4_pkt)->w.sxy3);
                GTE_SWC2_V(13, ((PolyF4Pkt *)f4_pkt)->w.sxy0);
                GTE_SWC2_V(14, ((PolyF4Pkt *)f4_pkt)->w.sxy2);
                ((PolyF4Pkt *)f4_pkt)->w.sxy1 = quad_sxy;
                GTE_SWC2_V(6, ((PolyF4Pkt *)f4_pkt)->w.rgb0);
                ADD_PRIM(((unsigned int *)sh_ot_poly), f4_pkt);
                f4_pkt = (PolyF4Pkt *)f4_pkt + 1;
            }
            } while (sh_17_ptr = (ModelPolyF4 *)sh_17_ptr + 1, poly_count != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = sh_17_ptr;
        ctx->pkt = f4_pkt;
    }

    /* Loop 3: G3 */
    poly_count = model->prim_count[2];
    sh_ot_poly = (ModelPolyG3 *)ctx->poly_ptr;
    if ((unsigned short)poly_count != 0) {
        unsigned int cur_w0;
        unsigned int w0;
        ModelVert *verts;
        ModelVert *vert0;
        ModelVert *vert1;
        ModelVert *vert2;
        w0 = ((ModelPolyG3 *)sh_ot_poly)->vidx;
        tri_pkt = ctx->pkt;
        verts = ctx->verts;
        vert0 = &verts[w0 & 0x1ff];
        vert1 = &verts[(w0 >> 9) & 0x1ff];
        vert2 = &verts[(w0 >> 18) & 0x1ff];
        if (poly_count != 0) {
            do {
            unsigned int env_flag;
            int shift;
            int flag;
            int sz1;
            int sz2;
            int sz3;
            int max_z;
            int zval;
            int c1;
            int c2;

            GTE_LOAD_V012(vert2, vert1, vert0);
            verts = ctx->verts;
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : : : "memory");
            cur_w0 = w0;
            GTE_RTPT();
            w0 = ((ModelPolyG3 *)sh_ot_poly)[1].vidx;
            normal_indices = ((ModelPolyG3 *)sh_ot_poly)->nidx0;
            vert0 = &verts[w0 & 0x1ff];
            vert1 = &verts[(w0 >> 9) & 0x1ff];
            vert2 = &verts[(w0 >> 18) & 0x1ff];
            /* kept: clobbers $s7 ($23) across GTE pass boundary to match GCC 2.7.2 global-alloc coloring. */
            __asm__ volatile ("" : : : "memory", "$23");
            sh_17_ptr = (ctx->ot);
            shift = ctx->pos_shift;
            GTE_GET_CTRL(31, flag);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_ei_near_z = ctx->near_z;
            reverse_cull = ctx->flip_cull;
            GTE_NCLIP();
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            poly_count--;
            if (c2) max_z = sz3;
            GTE_MFC2(24, pass_opz);
            if (reverse_cull != 0) pass_opz = -pass_opz;
            {
                int z_mode;
                c1 = max_z < pass_ei_near_z;
                z_mode = normal_indices >> 31;
                if (c1) continue;
                zval = sz1 << shift;
                if (z_mode != 0) zval = max_z << shift;
            }
            max_z = pass_opz & (int)cur_w0;
            if (flag < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    SAVE_V012_CLIP(ctx);
                    max_z = clip_backface_test(ctx) ^ reverse_cull;
                }
            }
            if (max_z < 0) continue;
            zval >>= 13;
            env_flag = ctx->env_mask;
            c1 = zval < 4096;
            env_flag &= cur_w0;
            if (!c1) zval = 4095;
            sh_17_ptr = (&((unsigned int *)sh_17_ptr)[zval]);
            CHECK_SCREEN_TRI(zval, ctx, flag);
            if (env_flag != 0) {
                ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ((unsigned int *)sh_17_ptr), ((ModelPolyG3 *)sh_ot_poly), normal_indices, flag, poly_count, w0, g3_restore, ;, ;);
            }
            GTE_LWC2(6, ((ModelPolyG3 *)sh_ot_poly)->rgb0);
            GTE_LWC2(20, ((ModelPolyG3 *)sh_ot_poly)->rgb1);
            GTE_LWC2(21, ((ModelPolyG3 *)sh_ot_poly)->rgb2);
            if (flag < 0) {
                ctx->save_count = poly_count;
                ctx->save_w0 = w0;
                ctx->clip_ot = ((unsigned int *)sh_17_ptr);
                ctx->clip_pkt = tri_pkt;
                ctx->clip_or_subdiv.clip_nverts = 3;
                SAVE_V012_CLIP(ctx);
                GTE_SWC2_V(6, ctx->clip_rgb);
                GTE_SWC2_V(6, ctx->vbuf.clip.v[0].rgb);
                GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                clip_poly_g((ClipPolyCtx *)ctx);
                tri_pkt = ctx->clip_pkt_out;
                poly_count = ctx->save_count;
                w0 = ctx->save_w0;
            g3_restore:
                restore_gte_env(ctx);
            } else {
                ((PolyG3Pkt *)tri_pkt)->w.tag = 0x06000000;
                GTE_SWC2_V(14, ((PolyG3Pkt *)tri_pkt)->w.sxy0);
                GTE_SWC2_V(13, ((PolyG3Pkt *)tri_pkt)->w.sxy1);
                GTE_SWC2_V(12, ((PolyG3Pkt *)tri_pkt)->w.sxy2);
                GTE_SWC2_V(6, ((PolyG3Pkt *)tri_pkt)->w.rgb0);
                GTE_SWC2_V(20, ((PolyG3Pkt *)tri_pkt)->w.rgb1);
                GTE_SWC2_V(21, ((PolyG3Pkt *)tri_pkt)->w.rgb2);
                ADD_PRIM(((unsigned int *)sh_17_ptr), tri_pkt);
                tri_pkt = (PolyG3Pkt *)tri_pkt + 1;
            }
            } while (sh_ot_poly = ((ModelPolyG3 *)sh_ot_poly) + 1, poly_count != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = sh_ot_poly;
        ctx->pkt = tri_pkt;
    }

    /* Loop 4: G4 */
    {
        int flip;
        unsigned int poly_w0;
        ModelPolyG4 *poly;
        poly_count = model->prim_count[3];
        poly = (ModelPolyG4 *)ctx->poly_ptr;
        if ((unsigned short)poly_count != 0) {
            ModelVert *vert0;
            ModelVert *vert2;
            quad_pkt = ctx->pkt;
            poly_w0 = poly->vidx;
            quad_vertices = ctx->verts;
            vert0 = &quad_vertices[poly_w0 & 0x1ff];
            sh_vert_b = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
            vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
            if (poly_count != 0) {
                do {
                unsigned int cur_w0;
                unsigned int v3_0;
                unsigned int v3_1;
                unsigned int env_flag;
                unsigned int *ot;
                ModelVert *vert3;
                int flag;
                int rtps_flag;
                int opz1;
                int sz1;
                int sz2;
                int sz3;
                int sz4;
                int near_opz;
                int max_z;
                int zval;
                int c1;
                int c2;

                GTE_LOAD_V0(sh_vert_b);
                GTE_LOAD_V1(vert2);
                GTE_SWC2_V(0, ctx->vbuf.clip.v[1].pos.w.xy);
                GTE_SWC2_V(1, ctx->vbuf.clip.v[1].pos.w.zp);
                GTE_LOAD_V2(vert0);
                quad_vertices = ctx->verts;
                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                __asm__ volatile ("" : : : "memory");
                cur_w0 = poly_w0;
                GTE_RTPT();
                normal_indices = poly->nidx0;
                poly_w0 = poly[1].vidx;
                vert3 = &quad_vertices[normal_indices & 0x1ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sc.sxy);
                GTE_GET_CTRL(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                vert0 = &quad_vertices[poly_w0 & 0x1ff];
                sh_vert_b = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_opz = ctx->near_z;
                sh_10_ti_shift = ctx->pos_shift;
                GTE_RTPS();
                vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                poly_count--;
                if (c2) max_z = sz3;
                GTE_GET_CTRL(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    int c4;
                    int z_mode;
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    c1 = max_z < near_opz;
                    z_mode = normal_indices >> 31;
                    if (c1) continue;
                    zval = sz1 << sh_10_ti_shift;
                    if (z_mode != 0) zval = max_z << sh_10_ti_shift;
                }
                GTE_MFC2(24, near_opz);
                max_z = (int)cur_w0 & opz1;
                if (flip != 0) near_opz = -near_opz;
                max_z &= near_opz;
                if (flag < 0) {
                    max_z = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, ctx->vbuf.clip.v[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->vbuf.clip.v[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->vbuf.clip.v[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->vbuf.clip.v[0].pos.w.zp);
                        max_z = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (max_z < 0) continue;
                zval >>= 13;
                {
                    int zok;
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off_shared = zval << 2;
                    sh_ot_poly = (unsigned int *)((char *)ot + ot_off_shared);
                }
                CHECK_SCREEN_QUAD(ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ((unsigned int *)sh_ot_poly), poly, poly->nidx1, normal_indices, flag, poly_count, poly_w0, vert0, sh_vert_b, vert2, g4_restore, ;, ;);
                }
                GTE_LWC2(6, poly->rgb0);
                GTE_LWC2(20, poly->rgb1);
                GTE_LWC2(21, poly->rgb2);
                GTE_LWC2(22, poly->rgb3);
                if (flag < 0) {
                    ctx->poly_ptr = poly;
                    ctx->save_count = poly_count;
                    ctx->save_w0 = poly_w0;
                    ctx->save_v0 = vert0;
                    ctx->save_v1 = sh_vert_b;
                    ctx->save_v2 = vert2;
                    ctx->clip_ot = ((unsigned int *)sh_ot_poly);
                    ctx->clip_pkt = quad_pkt;
                    ctx->clip_or_subdiv.clip_nverts = 4;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->vbuf.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                    GTE_SWC2_V(22, ctx->vbuf.clip.v[3].rgb);
                    clip_poly_g((ClipPolyCtx *)ctx);
                    quad_pkt = ctx->clip_pkt_out;
                    poly = (ModelPolyG4 *)ctx->poly_ptr;
                    poly_count = ctx->save_count;
                    poly_w0 = ctx->save_w0;
                    vert0 = ctx->save_v0;
                    sh_vert_b = ctx->save_v1;
                    vert2 = ctx->save_v2;
                g4_restore:
                    restore_gte_env(ctx);
                } else {
                    unsigned int quad_sxy;
                    ((PolyG4Pkt *)quad_pkt)->w.tag = 0x08000000;
                    quad_sxy = ctx->saved_quad_sxy;
                    GTE_SWC2_V(12, ((PolyG4Pkt *)quad_pkt)->w.sxy3);
                    GTE_SWC2_V(13, ((PolyG4Pkt *)quad_pkt)->w.sxy0);
                    GTE_SWC2_V(14, ((PolyG4Pkt *)quad_pkt)->w.sxy2);
                    ((PolyG4Pkt *)quad_pkt)->w.sxy1 = quad_sxy;
                    GTE_SWC2_V(6, ((PolyG4Pkt *)quad_pkt)->w.rgb0);
                    GTE_SWC2_V(20, ((PolyG4Pkt *)quad_pkt)->w.rgb1);
                    GTE_SWC2_V(21, ((PolyG4Pkt *)quad_pkt)->w.rgb3);
                    GTE_SWC2_V(22, ((PolyG4Pkt *)quad_pkt)->w.rgb2);
                    ADD_PRIM(((unsigned int *)sh_ot_poly), quad_pkt);
                    quad_pkt = (PolyG4Pkt *)quad_pkt + 1;
                }
                } while (poly++, poly_count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = quad_pkt;
        }
    }

    /* Loop 5: FT3 with clipped subdivision */
    {
        ModelPolyFT3 *poly;
        int count;
        count = model->prim_count[4];
        poly = (ModelPolyFT3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned int w0;
            ModelVert *verts;
            ModelVert *vert0;
            ModelVert *vert1;
            ModelVert *vert2;
            w0 = poly->vidx;
            tri_pkt = ctx->pkt;
            verts = ctx->verts;
            vert0 = &verts[w0 & 0x1ff];
            vert1 = &verts[(w0 >> 9) & 0x1ff];
            vert2 = &verts[(w0 >> 18) & 0x1ff];
            if (count != 0) {
                do {
                unsigned int env_flag;
                int shift;
                int flag;
                int sz1;
                int sz2;
                int max_z;
                int opz;
                int zval;
                int c1;
                int c2;
                GTE_LOAD_V012(vert2, vert1, vert0);
                verts = ctx->verts;
                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                __asm__ volatile ("" : : : "memory");
                tri_cur_w0 = w0;
                GTE_RTPT();
                w0 = poly[1].vidx;
                tri_normals = poly->nidx0;
                vert0 = &verts[w0 & 0x1ff];
                vert1 = &verts[(w0 >> 9) & 0x1ff];
                vert2 = &verts[(w0 >> 18) & 0x1ff];
                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                __asm__ volatile ("" : : : "memory");
                sh_17_ptr = (ctx->ot);
                shift = ctx->pos_shift;
                GTE_GET_CTRL(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, pass_all_and);
                pass_ei_near_z = ctx->near_z;
                pass_opz = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = pass_all_and < sz1; c2 = max_z < pass_all_and;
                if (c1) sz1 = pass_all_and;
                count--;
                if (c2) max_z = pass_all_and;
                GTE_MFC2(24, opz);
                if (pass_opz != 0) opz = -opz;
                {
                    int z_mode;
                    c1 = max_z < pass_ei_near_z;
                    z_mode = tri_normals >> 31;
                    if (c1) continue;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                pass_cull_area = opz & (int)tri_cur_w0;
                if (flag < 0) {
                    pass_cull_area = 0;
                    if ((int)tri_cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        pass_cull_area = clip_backface_test(ctx) ^ pass_opz;
                    }
                }
                if (pass_cull_area < 0) continue;
                zval >>= 13;
                env_flag = ctx->env_mask;
                c1 = zval < 4096;
                if (opz < 0) opz = -opz;
                env_flag &= tri_cur_w0;
                if (!c1) zval = 4095;
                sh_17_ptr = (&((unsigned int *)sh_17_ptr)[zval]);
                CHECK_SCREEN_TRI(zval, ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ((unsigned int *)sh_17_ptr), poly, tri_normals, flag, count, w0, ft3_restore,
                        opz = 800;,
                        GTE_LWC2(0, ctx->vbuf.clip.v[2].pos.w.xy);
                        GTE_LWC2(1, ctx->vbuf.clip.v[2].pos.w.zp);
                        GTE_LWC2(2, ctx->vbuf.clip.v[1].pos.w.xy);
                        GTE_LWC2(3, ctx->vbuf.clip.v[1].pos.w.zp););
                }
                {
                    unsigned int r_uv0;
                    unsigned int r_base;
                    unsigned int r_uv1;
                    unsigned int r_uv2;
                    int small;
                    GTE_LWC2(6, poly->rgb0);
                    r_uv0 = poly->uv0_clut;
                    r_base = ctx->uv_clut_base;
                    r_uv1 = poly->uv1_tpage;
                    r_uv2 = poly->uv2;
                    r_uv0 += r_base;
                    small = opz < 800;
                    if (!small) flag = -1;
                    if (flag < 0) {
                        int depth;
                        int i;
                        ClippedSubVert *vp;
                        ClippedSubVert *c0;
                        ClippedSubVert *c1p;
                        ClippedSubVert *c2p;
                        ctx->sub_max_d = 5;
                        ctx->save_count = count;
                        ctx->save_w0 = w0;
                        ctx->clip_ot = ((unsigned int *)sh_17_ptr);
                        ctx->clip_pkt = tri_pkt;
                        ctx->clip_or_subdiv.sub_thresh = 1152;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        GTE_SWC2_V(0, ctx->vbuf.sub_verts[2].pos.w.xy);
                        GTE_SWC2_V(1, ctx->vbuf.sub_verts[2].pos.w.zp);
                        GTE_SWC2_V(2, ctx->vbuf.sub_verts[1].pos.w.xy);
                        GTE_SWC2_V(3, ctx->vbuf.sub_verts[1].pos.w.zp);
                        GTE_SWC2_V(4, ctx->vbuf.sub_verts[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->vbuf.sub_verts[0].pos.w.zp);
                        ctx->vbuf.sub_verts[0].tex.uv = r_uv0;
                        ctx->vbuf.sub_verts[1].tex.uv = r_uv1;
                        ctx->vbuf.sub_verts[2].tex.uv = r_uv2;

                        {
                            int cz1;
                            int zmax;
                            int n_near;
                            int sw;

                            int j;
                            GTE_LWC2(0, ctx->vbuf.sub_verts[0].pos.w.xy);
                            GTE_LWC2(1, ctx->vbuf.sub_verts[0].pos.w.zp);
                            pass_all_and = 0xffff;
                            vp = &ctx->vbuf.sub_verts[0];
                            GTE_RTPS();
                            zmax = 0;
                            pass_zmin_shift = 0;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            flag = ctx->scr_h;
                            {
                                void *hd = ctx->clip_pkt;
                                ctx->sub_stack[1] = &ctx->vbuf.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->vbuf.sub_verts[2];
                                ctx->sub_stack[0] = vp;
                                ctx->sub_tail = hd;
                                ctx->clip_pkt_out = hd;
                                ctx->sub_rgb1 = ctx->clip_rgb | 0x08000000;
                            }
                            j = 3;
                            do {
                                int gflag;
                                int sx;
                                int sy;
                                int cf;
                                int c;

                                GTE_GET_CTRL(31, gflag);
                                GTE_MFC2(11, sub_vz);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_LWC2(0, vp[1].pos.w.xy);
                                GTE_LWC2(1, vp[1].pos.w.zp);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (sub_vz < n_near);
                                if (sx < 0) cf |= 2;
                                c = sw < sx;
                                cf |= c << 2;
                                if (sy < 0) cf |= 8;
                                c = flag < sy;
                                cf |= c << 4;
                                if (gflag < 0) cf |= 0x20;
                                {
                                    unsigned short cfs;
                                    cfs = cf;
                                    vp->clip_flags = cfs;
                                    cf = cfs;
                                }
                                {
                                    int cz2;
                                    cz1 = sub_vz < pass_zmin_shift;
                                    if (cz1) pass_zmin_shift = sub_vz;
                                    cz2 = zmax < sub_vz;
                                    pass_all_and &= cf;
                                    if (cz2) zmax = sub_vz;
                                }
                                vp++;
                            } while (j != 0);
                            {
                                int md;
                                md = ctx->sub_max_d;
                                depth = 0;
                                                cz1 = pass_all_and & 0x1f;
                                                if (cz1 == 0) {
                                                cz1 = zmax - pass_zmin_shift;
                                                md += 1;
                                                cz1 >>= md;
                                                cz1 = zmax - cz1;
                                                cz1 = cz1 < n_near;
                                                if (cz1 == 0) {
                                    sh_12_poly = ctx->sub_stack;

                                ft3_sub_top:
                                    {
                                        ClippedSubVert *p0;
                                        ClippedSubVert *p1;
                                        ClippedSubVert *p2;
                                        int sub_sw;
                                        int sub_sh;
                                        int sub_near;

                                        p0 = ((ClippedSubVert **)sh_12_poly)[0];
                                        p1 = ((ClippedSubVert **)sh_12_poly)[1];
                                        p2 = ((ClippedSubVert **)sh_12_poly)[2];
                                        { int a = p0->pos.sv.vx, b = p1->pos.sv.vx, c = p2->pos.sv.vx; vp[0].pos.sv.vx = (a + b) >> 1; vp[1].pos.sv.vx = (b + c) >> 1; vp[2].pos.sv.vx = (c + a) >> 1; }
                                        { int a = p0->pos.sv.vy, b = p1->pos.sv.vy, c = p2->pos.sv.vy; vp[0].pos.sv.vy = (a + b) >> 1; vp[1].pos.sv.vy = (b + c) >> 1; vp[2].pos.sv.vy = (c + a) >> 1; }
                                        { int a = p0->pos.sv.vz, b = p1->pos.sv.vz, c = p2->pos.sv.vz; vp[0].pos.sv.vz = (a + b) >> 1; vp[1].pos.sv.vz = (b + c) >> 1; vp[2].pos.sv.vz = (c + a) >> 1; }
                                        GTE_LWC2(0, vp[0].pos.w.xy);
                                        GTE_LWC2(1, vp[0].pos.w.zp);
                                        sub_sw = ctx->scr_w;
                                        sub_sh = ctx->scr_h;
                                        GTE_RTPS();
                                        { int a = p0->tex.b.u, b = p1->tex.b.u, c = p2->tex.b.u; vp[0].tex.b.u = (a + b) >> 1; vp[1].tex.b.u = (b + c) >> 1; vp[2].tex.b.u = (c + a) >> 1; }
                                        { int a = p0->tex.b.v, b = p1->tex.b.v, c = p2->tex.b.v; vp[0].tex.b.v = (a + b) >> 1; vp[1].tex.b.v = (b + c) >> 1; vp[2].tex.b.v = (c + a) >> 1; }
                                        sub_near = ctx->near_z;
                                        md = 3;
                                        do {
                                            int gflag;
                                            int sz;
                                            int sx;
                                            int sy;
                                            int cf;
                                            int bx;
                                            int by;
                                            GTE_GET_CTRL(31, gflag);
                                            GTE_MFC2(19, sz);
                                            GTE_SWC2_V(14, vp->sc.sxy);
                                            GTE_LWC2(0, vp[1].pos.w.xy);
                                            GTE_LWC2(1, vp[1].pos.w.zp);
                                            sx = vp->sc.s.sx;
                                            sy = vp->sc.s.sy;
                                            GTE_RTPS();
                                            md--;
                                            cf = (sz < sub_near);
                                            if (sx < 0) cf |= 2;
                                            bx = sub_sw < sx;
                                            cf |= bx << 2;
                                            if (sy < 0) cf |= 8;
                                            by = sub_sh < sy;
                                            cf |= by << 4;
                                            if (gflag < 0) cf |= 0x20;
                                            vp->clip_flags = cf;
                                            vp++;
                                        } while (md != 0);
                                        vp -= 3;
                                    }
                                    {
                                        int subpacket_rgb;
                                        void *cp;
                                        int ft3_words;
                                        unsigned int tpage;
                                        unsigned int clut;
                                        int prev;
                                        cp = ctx->clip_pkt_out;
                                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                        ft3_words = 7;
                                        subpacket_rgb = ctx->clip_rgb;
                                        LWL_OFF(clut, ctx, 165);
                                        tpage = ctx->sub_ct.clut_tp;
                                        /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                                        __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                        sh_10_ti_shift = 2;
                                        prev = 1;
                                        do {
                                            ClippedSubVert *vm, *vb;
                                            tri_pkt = ((ClippedSubVert **)sh_12_poly)[sh_10_ti_shift];
                                            if (prev < 0) prev = 2;
                                            vm = &vp[prev];
                                            vb = ((ClippedSubVert **)sh_12_poly)[prev];
                                            sh_10_ti_shift--;
                                            if (((((ClippedSubVert *)tri_pkt)->clip_flags | vm->clip_flags | vb->clip_flags) & 0x20) == 0) {
                                                int area;
                                                unsigned int uv_c, nsh;
                                                void *np;
                                                GTE_LWC2(12, ((ClippedSubVert *)tri_pkt)->sc.sxy);
                                                GTE_LWC2(13, vm->sc.sxy);
                                                GTE_LWC2(14, vb->sc.sxy);
                                                ((PolyFT3Pkt *)cp)->hdr.len = ft3_words;
                                                LWR_NEW(uv_c, vb, 2);
                                                GTE_NCLIP();
                                                LWR_OFF(clut, ((ClippedSubVert *)tri_pkt), 2);
                                                ((PolyFT3Pkt *)cp)->w.uv2 = uv_c;
                                                LWR_OFF(tpage, vm, 2);
                                                ((PolyFT3Pkt *)cp)->w.uv0_clut = clut;
                                                ((PolyFT3Pkt *)cp)->w.uv1_tpage = tpage;
                                                np = (PolyFT3Pkt *)cp + 1;
                                                nsh = (unsigned int)((unsigned long)np << 8);
                                                SWL_OFF(nsh, cp, 2);
                                                GTE_MFC2(24, area);
                                                GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                                GTE_SWC2(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                                if (area != 0) {
                                                    GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                    ((PolyFT3Pkt *)cp)->w.rgb0 = subpacket_rgb;
                                                    ctx->sub_tail = cp;
                                                    cp = np;
                                                }
                                            }
                                            prev = sh_10_ti_shift - 1;
                                        } while (sh_10_ti_shift >= 0);
                                        ctx->clip_pkt_out = cp;
                                    }
                                    i = 3;
                                do {
                                    {
                                        int prev;
                                        prev = i - 1;
                                        while (i >= 0) {
                                            int f0;
                                            int f1;
                                            int f2;
                                            int can_sub;
                                            int child = 3; /* center triangle */
                                            if (i == child) {
                                                c0 = &vp[0]; c1p = &vp[1]; c2p = &vp[2];
                                            } else {
                                                child = i;
                                                c0 = ((ClippedSubVert **)sh_12_poly)[child];
                                                c1p = &vp[child];
                                                if (prev < 0) prev = 2;
                                                c2p = &vp[prev];
                                            }
                                            f0 = c0->clip_flags;
                                            f1 = c1p->clip_flags;
                                            f2 = c2p->clip_flags;
                                            i--;
                                            if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                                int has_clip;
                                                can_sub = ctx->sub_max_d;
                                                has_clip = (f2 | (f0 | f1)) & 0x20;
                                                can_sub = depth < can_sub;
                                                if (has_clip) {
                                                    ((ClippedSubVert **)sh_12_poly)[3] = c0;
                                                    if (can_sub) {
                                                    ft3_sub_push:
                                                        sh_12_poly = (ClippedSubVert **)sh_12_poly + 3;
                                                        vp += 3;
                                                        ctx->sub_idx[depth] = i;
                                                        depth++;
                                                        ((ClippedSubVert **)sh_12_poly)[1] = c1p;
                                                        ((ClippedSubVert **)sh_12_poly)[2] = c2p;
                                                        goto ft3_sub_top;
                                                    }
                                                } else {
                                                    void *cp;
                                                    unsigned int clut;
                                                    unsigned int tpage;
                                                    int area;
                                                    int thresh;
                                                    unsigned int rgb0, uvc;
                                                    cp = ctx->clip_pkt_out;
                                                    GTE_LWC2(12, c1p->sc.sxy);
                                                    GTE_LWC2(13, c0->sc.sxy);
                                                    GTE_LWC2(14, c2p->sc.sxy);
                                                    LWL_OFF(clut, ctx, 165);
                                                    tpage = ctx->sub_ct.clut_tp;
                                                    GTE_NCLIP();
                                                    rgb0 = ctx->clip_rgb;
                                                    LWR_OFF(clut, c1p, 2);
                                                    ((PolyFT3Pkt *)cp)->w.rgb0 = rgb0;
                                                    LWR_OFF(tpage, c0, 2);
                                                    ((PolyFT3Pkt *)cp)->w.uv0_clut = clut;
                                                    LWR_NEW(uvc, c2p, 2);
                                                    ((PolyFT3Pkt *)cp)->w.uv1_tpage = tpage;
                                                    ((PolyFT3Pkt *)cp)->w.uv2 = uvc;
                                                    GTE_MFC2(24, area);
                                                    thresh = ctx->clip_or_subdiv.sub_thresh;
                                                    GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                                    if (area < 0) area = -area;
                                                    thresh = thresh < area;
                                                    thresh &= can_sub;
                                                    ((ClippedSubVert **)sh_12_poly)[3] = c0;
                                                    if (thresh != 0) goto ft3_sub_push;
                                                    GTE_SWC2_V(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                                    GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                    {

                                                        unsigned int nsh;
                                                        thresh = 7;
                                                        nsh = (unsigned int)((unsigned long)((PolyFT3Pkt *)cp + 1) << 8);
                                                        ((PolyFT3Pkt *)cp)->hdr.len = thresh;
                                                        SWL_OFF(nsh, cp, 2);
                                                        {
                                                            void *np2;
                                                            np2 = (PolyFT3Pkt *)cp + 1;
                                                            ctx->sub_tail = cp;
                                                            ctx->clip_pkt_out = np2;
                                                        }
                                                    }
                                                }
                                            }
                                            prev = i - 1;
                                        }
                                    }
                                    depth--;
                                    i = ctx->sub_idx[depth];
                                    sh_12_poly = (ClippedSubVert **)sh_12_poly - 3;
                                    vp -= 3;
                                    } while (depth >= 0);
                                    {
                                        unsigned int *sot = ctx->clip_ot;
                                        void *hd = ctx->clip_pkt;
                                        void *cur = ctx->clip_pkt_out;
                                        void *tail = ctx->sub_tail;
                                        if (hd != cur) {
                                            unsigned int hsh = (unsigned int)((unsigned long)hd << 8);
                                            unsigned int old;
                                            LWL_OFF(old, sot, 2);
                                            SWL_OFF(hsh, sot, 2);
                                            SWL_OFF(old, tail, 2);
                                        }
                                    }
                                                }
                                                }
                            }
                        }
                        tri_pkt = ctx->clip_pkt_out;
                        count = ctx->save_count;
                        w0 = ctx->save_w0;
                    ft3_restore:
                        restore_gte_env(ctx);
                    } else {
                        ((PolyFT3Pkt *)tri_pkt)->w.tag = 0x07000000;
                        ((PolyFT3Pkt *)tri_pkt)->w.uv0_clut = r_uv0;
                        ((PolyFT3Pkt *)tri_pkt)->w.uv1_tpage = r_uv1;
                        ((PolyFT3Pkt *)tri_pkt)->w.uv2 = r_uv2;
                        GTE_SWC2_V(14, ((PolyFT3Pkt *)tri_pkt)->w.sxy0);
                        GTE_SWC2_V(13, ((PolyFT3Pkt *)tri_pkt)->w.sxy1);
                        GTE_SWC2_V(12, ((PolyFT3Pkt *)tri_pkt)->w.sxy2);
                        GTE_SWC2_V(6, ((PolyFT3Pkt *)tri_pkt)->w.rgb0);
                        ADD_PRIM(((unsigned int *)sh_17_ptr), tri_pkt);
                        tri_pkt = (PolyFT3Pkt *)tri_pkt + 1;
                    }
                }
                } while (poly++, count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = tri_pkt;
        }
    }

    /* Loop 6: FT4 with clipped subdivision */
    {
        int flip;
        unsigned int poly_w0;
        ModelPolyFT4 *poly;
        poly_count = model->prim_count[5];
        poly = (ModelPolyFT4 *)ctx->poly_ptr;
        if ((unsigned short)poly_count != 0) {
            ModelVert *vert1;
            ModelVert *vert2;
            quad_pkt = ctx->pkt;
            poly_w0 = poly->vidx;
            quad_vertices = ctx->verts;
            sh_vert_a = &quad_vertices[poly_w0 & 0x1ff];
            vert1 = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
            vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
            if (poly_count != 0) {
                do {
                int rtps_flag;
                unsigned int cur_w0;
                unsigned int v3_0;
                unsigned int v3_1;
                unsigned int env_flag;
                unsigned int *ot;
                ModelVert *vert3;
                int flag;
                int opz1;
                int opz2;
                int sz1;
                int sz2;
                int sz3;
                int sz4;
                int max_z;
                int cull;
                int c1;
                int c2;
                GTE_LOAD_V0(vert1);
                GTE_LOAD_V1(vert2);
                GTE_SWC2_V(0, ctx->vbuf.clip.v[1].pos.w.xy);
                GTE_SWC2_V(1, ctx->vbuf.clip.v[1].pos.w.zp);
                GTE_LOAD_V2(sh_vert_a);
                quad_vertices = ctx->verts;
                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                __asm__ volatile ("" : : : "memory");
                cur_w0 = poly_w0;
                GTE_RTPT();
                normal_indices = poly->nidx0;
                poly_w0 = poly[1].vidx;
                vert3 = &quad_vertices[normal_indices & 0x1ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sc.sxy);
                GTE_GET_CTRL(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                sh_vert_a = &quad_vertices[poly_w0 & 0x1ff];
                vert1 = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_opz = ctx->near_z;
                pass_zmin_shift = ctx->pos_shift;
                GTE_RTPS();
                vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                poly_count--;
                if (c2) max_z = sz3;
                GTE_GET_CTRL(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    int c4;
                    int z_mode;
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    c1 = max_z < pass_opz;
                    z_mode = normal_indices >> 31;
                    if (c1) continue;
                    pass_opz = sz1 << pass_zmin_shift;
                    if (z_mode != 0) pass_opz = max_z << pass_zmin_shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, ctx->vbuf.clip.v[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->vbuf.clip.v[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->vbuf.clip.v[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->vbuf.clip.v[0].pos.w.zp);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) continue;
                pass_opz >>= 13;
                {
                    int zok;
                    env_flag = ctx->env_mask;
                    zok = pass_opz < 4096;
                    env_flag &= cur_w0;
                    if (!zok) pass_opz = 4095;
                    ot_off_shared = pass_opz << 2;
                    sh_ot_poly = (unsigned int *)((char *)ot + ot_off_shared);
                }
                GTE_SWC2_V(12, ctx->vbuf.clip.v[2].sc.sxy);
                if (opz1 < 0) opz1 = -opz1;
                GTE_SWC2_V(13, ctx->vbuf.clip.v[0].sc.sxy);
                if (opz2 < 0) opz2 = -opz2;
                GTE_SWC2_V(14, ctx->vbuf.clip.v[3].sc.sxy);
                sh_22_v0_area = (ModelVert *)(opz1 + opz2);
                CHECK_SCREEN_QUAD_NOSWC(ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ((unsigned int *)sh_ot_poly), poly, poly->nidx1, normal_indices, flag, poly_count, poly_w0, sh_vert_a, vert1, vert2, ft4_restore,
                        sh_22_v0_area = (ModelVert *)1568;,
                        GTE_LWC2(0, ctx->vbuf.clip.v[3].pos.w.xy);
                        GTE_LWC2(1, ctx->vbuf.clip.v[3].pos.w.zp);
                        GTE_LWC2(2, ctx->vbuf.clip.v[2].pos.w.xy);
                        GTE_LWC2(3, ctx->vbuf.clip.v[2].pos.w.zp););
                }
                {
                    unsigned int r_uv0;
                    unsigned int r_base;
                    unsigned int r_uv1;
                    unsigned int r_uv2;
                    GTE_LWC2(6, poly->rgb0);
                    r_uv0 = poly->uv0_clut;
                    r_base = ctx->uv_clut_base;
                    r_uv1 = poly->uv1_tpage;
                    r_uv2 = poly->uv2_uv3;
                    r_uv0 += r_base;
                    if ((int)sh_22_v0_area >= 1568) flag = -1;
                    if (flag < 0) {
                        int depth;
                        int i;
                        ClippedSubVert **stk;
                        ClippedSubVert *vp;
                        ClippedSubVert *c0;
                        ClippedSubVert *c1p;
                        ClippedSubVert *c2p;
                        ClippedSubVert *c3p;
                        int sv1_0 = ctx->vbuf.clip.v[1].pos.w.xy;
                        int sv1_1 = ctx->vbuf.clip.v[1].pos.w.zp;
                        ctx->sub_max_d = 5;
                        ctx->poly_ptr = poly;
                        ctx->save_count = poly_count;
                        ctx->save_w0 = poly_w0;
                        ctx->save_v0 = sh_vert_a;
                        ctx->save_v1 = vert1;
                        ctx->save_v2 = vert2;
                        ctx->clip_ot = ((unsigned int *)sh_ot_poly);
                        ctx->clip_pkt = quad_pkt;
                        ctx->clip_or_subdiv.sub_thresh = 2048;
                        ctx->vbuf.sub_verts[1].pos.w.xy = sv1_0;
                        ctx->vbuf.sub_verts[1].pos.w.zp = sv1_1;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        ctx->vbuf.sub_verts[0].tex.uv = r_uv0;
                        ctx->vbuf.sub_verts[1].tex.uv = r_uv1;
                        ctx->vbuf.sub_verts[2].tex.uv = r_uv2;
                        SWL_OFF(r_uv2, ctx, 355);
                        GTE_SWC2_V(0, ctx->vbuf.sub_verts[3].pos.w.xy);
                        GTE_SWC2_V(1, ctx->vbuf.sub_verts[3].pos.w.zp);
                        GTE_SWC2_V(2, ctx->vbuf.sub_verts[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->vbuf.sub_verts[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->vbuf.sub_verts[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->vbuf.sub_verts[0].pos.w.zp);

                        {
                            int c;
                            int zmax;
                            int zmin;
                            int j;
                            int n_near;
                            int sw;

                            GTE_LWC2(0, ctx->vbuf.sub_verts[0].pos.w.xy);
                            GTE_LWC2(1, ctx->vbuf.sub_verts[0].pos.w.zp);
                            pass_all_and = 0xffff;
                            vp = &ctx->vbuf.sub_verts[0];
                            GTE_RTPS();
                            sub_vz = (int)0xf7ffffff;
                            zmax = 0;
                            zmin = 0;
                            j = 4;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            opz1 = ctx->scr_h;
                            {
                                void *hd = ctx->clip_pkt;
                                unsigned int r0 = ctx->clip_rgb;
                                ctx->sub_stack[1] = &ctx->vbuf.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->vbuf.sub_verts[2];
                                ctx->sub_stack[0] = vp;
                                ctx->sub_stack[3] = &ctx->vbuf.sub_verts[3];
                                ctx->sub_tail = hd;
                                ctx->clip_pkt_out = hd;
                                ctx->sub_rgb1 = r0 & (unsigned int)sub_vz;
                            }
                            do {
                                int gflag;
                                int sx;
                                int sy;
                                int cf;

                                GTE_GET_CTRL(31, gflag);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_MFC2(11, sub_vz);
                                GTE_LWC2(0, vp[1].pos.w.xy);
                                GTE_LWC2(1, vp[1].pos.w.zp);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (sub_vz < n_near);
                                if (sx < 0) cf |= 2;
                                c = sw < sx;
                                cf |= c << 2;
                                if (sy < 0) cf |= 8;
                                c = opz1 < sy;
                                cf |= c << 4;
                                if (gflag < 0) cf |= 0x20;
                                {
                                    unsigned short cfs;
                                    cfs = cf;
                                    vp->clip_flags = cfs;
                                    cf = cfs;
                                }
                                {
                                    int cz1;
                                    int cz2;
                                    cz1 = sub_vz < zmin;
                                    if (cz1) zmin = sub_vz;
                                    cz2 = zmax < sub_vz;
                                    pass_all_and &= cf;
                                    if (cz2) zmax = sub_vz;
                                }
                                vp++;
                            } while (j != 0);
                            j = ctx->sub_max_d;
                            depth = 0;
                                            c = pass_all_and & 0x1f;
                                            if (c == 0) {
                                            c = zmax - zmin;
                                            j += 1;
                                            c >>= j;
                                            c = zmax - c;
                                            c = c < n_near;
                                            if (c == 0) {
                                stk = ctx->sub_stack;

                            ft4_sub_top:
                                {
                                    ClippedSubVert *p1;
                                    ClippedSubVert *p2;
                                    ClippedSubVert *p0;
                                    ClippedSubVert *p3;
                                    int sub_sw;
                                    int sub_sh;
                                    int sub_near;
                                    int sub_j;
                                    p1 = stk[1]; p2 = stk[2]; p0 = stk[0]; p3 = stk[3];
                                    { int x1 = p1->pos.sv.vx, x2 = p2->pos.sv.vx, x0 = p0->pos.sv.vx, x3 = p3->pos.sv.vx; vp[2].pos.sv.vx = (x1 + x2) >> 1; vp[4].pos.sv.vx = (x3 + x0) >> 1; vp[1].pos.sv.vx = (x0 + x1) >> 1; vp[3].pos.sv.vx = (x2 + x3) >> 1; vp[0].pos.sv.vx = (x0 + x1 + x2 + x3) >> 2; }
                                    { int y1 = p1->pos.sv.vy, y2 = p2->pos.sv.vy, y0 = p0->pos.sv.vy, y3 = p3->pos.sv.vy; vp[2].pos.sv.vy = (y1 + y2) >> 1; vp[4].pos.sv.vy = (y3 + y0) >> 1; vp[1].pos.sv.vy = (y0 + y1) >> 1; vp[3].pos.sv.vy = (y2 + y3) >> 1; vp[0].pos.sv.vy = (y0 + y1 + y2 + y3) >> 2; }
                                    { int z1 = p1->pos.sv.vz, z2 = p2->pos.sv.vz, z0 = p0->pos.sv.vz, z3 = p3->pos.sv.vz; vp[2].pos.sv.vz = (z1 + z2) >> 1; vp[4].pos.sv.vz = (z3 + z0) >> 1; vp[1].pos.sv.vz = (z0 + z1) >> 1; vp[3].pos.sv.vz = (z2 + z3) >> 1; vp[0].pos.sv.vz = (z0 + z1 + z2 + z3) >> 2; }
                                    GTE_LWC2(0, vp[0].pos.w.xy);
                                    GTE_LWC2(1, vp[0].pos.w.zp);
                                    sub_sw = ctx->scr_w;
                                    sub_sh = ctx->scr_h;
                                    GTE_RTPS();
                                    { int u1 = p1->tex.b.u, u2 = p2->tex.b.u, u0 = p0->tex.b.u, u3 = p3->tex.b.u; vp[2].tex.b.u = (u1 + u2) >> 1; vp[4].tex.b.u = (u3 + u0) >> 1; vp[1].tex.b.u = (u0 + u1) >> 1; vp[3].tex.b.u = (u2 + u3) >> 1; vp[0].tex.b.u = (u0 + u1 + u2 + u3) >> 2; }
                                    { int tv1 = p1->tex.b.v, tv2 = p2->tex.b.v, tv0 = p0->tex.b.v, tv3 = p3->tex.b.v; vp[2].tex.b.v = (tv1 + tv2) >> 1; vp[4].tex.b.v = (tv3 + tv0) >> 1; vp[1].tex.b.v = (tv0 + tv1) >> 1; vp[3].tex.b.v = (tv2 + tv3) >> 1; vp[0].tex.b.v = (tv0 + tv1 + tv2 + tv3) >> 2; }
                                    sub_near = ctx->near_z;
                                    sub_j = 5;
                                    do {
                                        int gflag;
                                        int vz;
                                        int sx;
                                        int sy;
                                        int cf;
                                        int bx;
                                        int by;
                                        GTE_GET_CTRL(31, gflag);
                                        GTE_SWC2_V(14, vp->sc.sxy);
                                        GTE_MFC2(11, vz);
                                        GTE_LWC2(0, vp[1].pos.w.xy);
                                        GTE_LWC2(1, vp[1].pos.w.zp);
                                        sx = vp->sc.s.sx;
                                        sy = vp->sc.s.sy;
                                        GTE_RTPS();
                                        sub_j--;
                                        cf = (vz < sub_near);
                                        if (sx < 0) cf |= 2;
                                        bx = sub_sw < sx;
                                        cf |= bx << 2;
                                        if (sy < 0) cf |= 8;
                                        by = sub_sh < sy;
                                        cf |= by << 4;
                                        if (gflag < 0) cf |= 0x20;
                                        vp->clip_flags = cf;
                                        vp++;
                                    } while (sub_j != 0);
                                    vp -= 5;
                                }
                                {
                                    void *cp;
                                    unsigned int tpage;
                                    unsigned int clut;
                                    cp = ctx->clip_pkt_out;
                                    LWL_OFF(clut, ctx, 165);
                                    tpage = ctx->sub_ct.clut_tp;
                                    /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                                    __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                    pass_ei_near_z = 3;
                                    do {
                                        ClippedSubVert *vb;
                                        ClippedSubVert *va;
                                        vb = stk[1];
                                        va = stk[0];
                                        tri_pkt = &vp[1];
                                        if (pass_ei_near_z == 0) vb = stk[-3];
                                        pass_ei_near_z--;
                                        if (((va->clip_flags | vb->clip_flags | ((ClippedSubVert *)tri_pkt)->clip_flags) & 0x20) == 0) {
                                            int ft3_words;
                                            void *np;
                                            unsigned int uv_m, rgb1;
                                            int area;
                                            GTE_LWC2(12, va->sc.sxy);
                                            GTE_LWC2(13, vb->sc.sxy);
                                            GTE_LWC2(14, ((ClippedSubVert *)tri_pkt)->sc.sxy);
                                            ft3_words = 7;
                                            np = (PolyFT3Pkt *)cp + 1;
                                            GTE_NCLIP();
                                            rgb1 = ctx->sub_rgb1;
                                            LWR_OFF(clut, va, 2);
                                            ((PolyFT3Pkt *)cp)->w.rgb0 = rgb1;
                                            LWR_OFF(tpage, vb, 2);
                                            ((PolyFT3Pkt *)cp)->w.uv0_clut = clut;
                                            LWR_NEW(uv_m, ((ClippedSubVert *)tri_pkt), 2);
                                            ((PolyFT3Pkt *)cp)->w.uv1_tpage = tpage;
                                            ((PolyFT3Pkt *)cp)->w.uv2 = uv_m;
                                            GTE_MFC2(24, area);
                                            GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                            GTE_SWC2(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                            if (area != 0) {
                                                unsigned int nsh;
                                                GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                nsh = (unsigned int)((unsigned long)np << 8);
                                                ((PolyFT3Pkt *)cp)->hdr.len = ft3_words;
                                                SWL_OFF(nsh, cp, 2);
                                                ctx->sub_tail = cp;
                                                cp = np;
                                            }
                                        }
                                        vp++;
                                        stk++;
                                    } while (pass_ei_near_z >= 0);
                                    ctx->clip_pkt_out = cp;
                                    stk -= 4;
                                    vp -= 4;
                                }
                                i = 3;
                            do {
                                {
                                    int prev;
                                    prev = i - 1;
                                    while (i >= 0) {
                                        int f0;
                                        int f1;
                                        int f2;
                                        int f3;
                                        int can_sub;
                                        {
                                            int odd = i & 1;
                                            prev &= 3;
                                            if (odd == 0) {
                                                c0 = stk[i];
                                                c1p = &vp[i + 1];
                                                c2p = &vp[0];
                                                c3p = &vp[prev + 1];
                                            } else {
                                                c0 = &vp[prev + 1];
                                                c1p = stk[i];
                                                c2p = &vp[i + 1];
                                                c3p = &vp[0];
                                            }
                                        }
                                        f0 = c0->clip_flags;
                                        f1 = c1p->clip_flags;
                                        f2 = c2p->clip_flags;
                                        f3 = c3p->clip_flags;
                                        i--;
                                        if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {

                                            int has_clip;
                                            sz3 = ctx->sub_max_d;
                                            has_clip = (f0 | f1 | f2 | f3) & 0x20;
                                            can_sub = depth < sz3;
                                            if (has_clip) {
                                                stk[4] = c0;
                                                if (can_sub) {
                                                ft4_sub_push:
                                                    vp += 5;
                                                    stk += 4;
                                                    ctx->sub_idx[depth] = i;
                                                    depth++;
                                                    stk[1] = c1p;
                                                    stk[2] = c2p;
                                                    stk[3] = c3p;
                                                    goto ft4_sub_top;
                                                }
                                            } else {
                                                void *cp;
                                                unsigned int clut;
                                                unsigned int tpage;
                                                unsigned int rgb0;
                                                unsigned int quad_sxy;
                                                void *np;
                                                int thresh;
                                                int quad_half_area;
                                                unsigned int uvc, uvd;
                                                GTE_LWC2(12, c1p->sc.sxy);
                                                GTE_LWC2(13, c0->sc.sxy);
                                                GTE_LWC2(14, c2p->sc.sxy);
                                                cp = ctx->clip_pkt_out;
                                                LWL_OFF(clut, ctx, 165);
                                                GTE_NCLIP();
                                                tpage = ctx->sub_ct.clut_tp;
                                                LWR_OFF(clut, c1p, 2);
                                                LWR_OFF(tpage, c0, 2);
                                                ((PolyFT4Pkt *)cp)->w.uv0_clut = clut;
                                                LWR_NEW(uvc, c2p, 2);
                                                ((PolyFT4Pkt *)cp)->w.uv1_tpage = tpage;
                                                LWR_NEW(uvd, c3p, 2);
                                                ((PolyFT4Pkt *)cp)->w.uv2 = uvc;
                                                GTE_MFC2(24, pass_cull_area);
                                                GTE_LWC2(12, c3p->sc.sxy);
                                                ((PolyFT4Pkt *)cp)->w.uv3 = uvd;
                                                rgb0 = ctx->clip_rgb;
                                                quad_sxy = c1p->sc.sxy;
                                                GTE_NCLIP();
                                                ((PolyFT4Pkt *)cp)->w.sxy0 = quad_sxy;
                                                ((PolyFT4Pkt *)cp)->w.rgb0 = rgb0;
                                                /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                                                __asm__ volatile ("");
                                                {
                                                    unsigned int nsh;
                                                    rtps_flag = 9;
                                                    np = (PolyFT4Pkt *)cp + 1;
                                                    ((PolyFT4Pkt *)cp)->hdr.len = rtps_flag;
                                                    nsh = (unsigned int)((unsigned long)np << 8);
                                                    SWL_OFF(nsh, cp, 2);
                                                    thresh = ctx->clip_or_subdiv.sub_thresh;
                                                    GTE_MFC2(24, quad_half_area);
                                                    GTE_SWC2(12, ((PolyFT4Pkt *)cp)->w.sxy3);
                                                    pass_cull_area -= quad_half_area;
                                                    GTE_SWC2(13, ((PolyFT4Pkt *)cp)->w.sxy1);
                                                    if (pass_cull_area < 0) pass_cull_area = -pass_cull_area;
                                                    GTE_SWC2_V(14, ((PolyFT4Pkt *)cp)->w.sxy2);
                                                    thresh = thresh < pass_cull_area;
                                                    thresh &= can_sub;
                                                    stk[4] = c0;
                                                    if (thresh != 0) goto ft4_sub_push;
                                                    ctx->sub_tail = cp;
                                                    ctx->clip_pkt_out = np;
                                                }
                                            }
                                        }
                                        prev = i - 1;
                                    }
                                }
                                depth--;
                                i = ctx->sub_idx[depth];
                                stk -= 4;
                                vp -= 5;
                                } while (depth >= 0);
                                {
                                    unsigned int *sot = ctx->clip_ot;
                                    void *hd = ctx->clip_pkt;
                                    void *cur = ctx->clip_pkt_out;
                                    void *tail = ctx->sub_tail;
                                    if (hd != cur) {
                                        unsigned int hsh = (unsigned int)((unsigned long)hd << 8);
                                        unsigned int old;
                                        LWL_OFF(old, sot, 2);
                                        SWL_OFF(hsh, sot, 2);
                                        SWL_OFF(old, tail, 2);
                                    }
                                }
                                            }
                                            }
                        }
                        quad_pkt = ctx->clip_pkt_out;
                        poly = (ModelPolyFT4 *)ctx->poly_ptr;
                        poly_count = ctx->save_count;
                        poly_w0 = ctx->save_w0;
                        sh_vert_a = ctx->save_v0;
                        vert1 = ctx->save_v1;
                        vert2 = ctx->save_v2;
                    ft4_restore:
                        restore_gte_env(ctx);
                    } else {
                        unsigned int quad_sxy;
                        ((PolyFT4Pkt *)quad_pkt)->w.tag = 0x09000000;
                        ((PolyFT4Pkt *)quad_pkt)->w.uv0_clut = r_uv0;
                        ((PolyFT4Pkt *)quad_pkt)->w.uv1_tpage = r_uv1;
                        ((PolyFT4Pkt *)quad_pkt)->w.uv3 = r_uv2;
                        SWL_OFF(r_uv2, quad_pkt, 29);
                        quad_sxy = ctx->saved_quad_sxy;
                        GTE_SWC2_V(12, ((PolyFT4Pkt *)quad_pkt)->w.sxy3);
                        GTE_SWC2_V(13, ((PolyFT4Pkt *)quad_pkt)->w.sxy0);
                        GTE_SWC2_V(14, ((PolyFT4Pkt *)quad_pkt)->w.sxy2);
                        ((PolyFT4Pkt *)quad_pkt)->w.sxy1 = quad_sxy;
                        GTE_SWC2_V(6, ((PolyFT4Pkt *)quad_pkt)->w.rgb0);
                        ADD_PRIM(((unsigned int *)sh_ot_poly), quad_pkt);
                        quad_pkt = (PolyFT4Pkt *)quad_pkt + 1;
                    }
                }
                } while (poly++, poly_count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = quad_pkt;
        }
    }

    /* Loop 7: GT3 */
    poly_count = model->prim_count[6];
    gt3_poly = ctx->poly_ptr;
    if ((unsigned short)poly_count != 0) {
        unsigned int w0;
        ModelVert *verts;
        ModelVert *vert0;
        ModelVert *vert1;
        ModelVert *vert2;
        w0 = gt3_poly->vidx;
        tri_pkt = ctx->pkt;
        verts = ctx->verts;
        vert0 = &verts[w0 & 0x1ff];
        vert1 = &verts[(w0 >> 9) & 0x1ff];
        vert2 = &verts[(w0 >> 18) & 0x1ff];
        if (poly_count != 0) {
            do {
            unsigned int cur_w0;
            unsigned int env_flag;
            int shift;
            int flag;
            int sz1;
            int sz2;
            int sz3;
            int max_z;
            int zval;
            int c1;
            int c2;
            unsigned int uv0, uv1, uv2;
            GTE_LOAD_V012(vert2, vert1, vert0);
            verts = ctx->verts;
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : : : "memory");
            cur_w0 = w0;
            GTE_RTPT();
            w0 = gt3_poly[1].vidx;
            normal_indices = gt3_poly->nidx0;
            vert0 = &verts[w0 & 0x1ff];
            vert1 = &verts[(w0 >> 9) & 0x1ff];
            vert2 = &verts[(w0 >> 18) & 0x1ff];
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : : : "memory");
            sh_ot_poly = ctx->ot;
            shift = ctx->pos_shift;
            GTE_GET_CTRL(31, flag);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_ei_near_z = ctx->near_z;
            reverse_cull = ctx->flip_cull;
            GTE_NCLIP();
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            poly_count--;
            if (c2) max_z = sz3;
            GTE_MFC2(24, pass_opz);
            if (reverse_cull != 0) pass_opz = -pass_opz;
            {
                int z_mode;
                c1 = max_z < pass_ei_near_z;
                z_mode = normal_indices >> 31;
                if (c1) continue;
                zval = sz1 << shift;
                if (z_mode != 0) zval = max_z << shift;
            }
            max_z = pass_opz & (int)cur_w0;
            if (flag < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    SAVE_V012_CLIP(ctx);
                    max_z = clip_backface_test(ctx) ^ reverse_cull;
                }
            }
            if (max_z < 0) continue;
            zval >>= 13;
            env_flag = ctx->env_mask;
            c1 = zval < 4096;
            env_flag &= cur_w0;
            if (!c1) zval = 4095;
            sh_ot_poly = &((unsigned int *)sh_ot_poly)[zval];
            CHECK_SCREEN_TRI(zval, ctx, flag);
            if (env_flag != 0) {
                ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ((unsigned int *)sh_ot_poly), gt3_poly, normal_indices, flag, poly_count, w0, gt3_restore, ;, ;);
            }
            GTE_LWC2(6, gt3_poly->rgb0);
            GTE_LWC2(20, gt3_poly->rgb1);
            GTE_LWC2(21, gt3_poly->rgb2);
            uv0 = gt3_poly->uv0_clut + ctx->uv_clut_base;
            uv1 = gt3_poly->uv1_tpage;
            uv2 = gt3_poly->uv2;
            if (flag < 0) {
                ctx->save_count = poly_count;
                ctx->save_w0 = w0;
                ctx->clip_ot = ((unsigned int *)sh_ot_poly);
                ctx->clip_pkt = tri_pkt;
                ctx->clip_or_subdiv.clip_nverts = 3;
                SAVE_V012_CLIP(ctx);
                ctx->sub_ct.clut_tp = uv1;
                SWL_OFF(uv0, ctx, 165);
                ctx->vbuf.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                ctx->vbuf.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                ctx->vbuf.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                ctx->vbuf.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                ctx->vbuf.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                ctx->vbuf.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                GTE_SWC2_V(6, ctx->clip_rgb);
                GTE_SWC2_V(6, ctx->vbuf.clip.v[0].rgb);
                GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                clip_poly_gt((ClipPolyCtx *)ctx);
                tri_pkt = ctx->clip_pkt_out;
                poly_count = ctx->save_count;
                w0 = ctx->save_w0;
            gt3_restore:
                restore_gte_env(ctx);
            } else {
                ((PolyGT3Pkt *)tri_pkt)->w.tag = 0x09000000;
                ((PolyGT3Pkt *)tri_pkt)->w.uv0_clut = uv0;
                ((PolyGT3Pkt *)tri_pkt)->w.uv1_tpage = uv1;
                ((PolyGT3Pkt *)tri_pkt)->w.uv2 = uv2;
                GTE_SWC2_V(14, ((PolyGT3Pkt *)tri_pkt)->w.sxy0);
                GTE_SWC2_V(13, ((PolyGT3Pkt *)tri_pkt)->w.sxy1);
                GTE_SWC2_V(12, ((PolyGT3Pkt *)tri_pkt)->w.sxy2);
                GTE_SWC2_V(6, ((PolyGT3Pkt *)tri_pkt)->w.rgb0);
                GTE_SWC2_V(20, ((PolyGT3Pkt *)tri_pkt)->w.rgb1);
                GTE_SWC2_V(21, ((PolyGT3Pkt *)tri_pkt)->w.rgb2);
                ADD_PRIM(((unsigned int *)sh_ot_poly), tri_pkt);
                tri_pkt = (PolyGT3Pkt *)tri_pkt + 1;
            }
            } while (gt3_poly++, poly_count != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = gt3_poly;
        ctx->pkt = tri_pkt;
    }

    /* Loop 8: GT4 */
    poly_count = model->prim_count[7];
    sh_12_poly = ctx->poly_ptr;
    if ((unsigned short)poly_count != 0) {
        unsigned int poly_w0;
        ModelVert *vert1;
        ModelVert *vert2;
        quad_pkt = ctx->pkt;
        poly_w0 = ((ModelPolyGT4 *)sh_12_poly)->vidx;
        quad_vertices = ctx->verts;
        sh_vert_a = &quad_vertices[poly_w0 & 0x1ff];
        vert1 = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
        vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
        if (poly_count != 0) {
            do {
            int gt4_flags;
            unsigned int cur_w0;
            unsigned int v3_0;
            unsigned int v3_1;
            unsigned int env_flag;
            unsigned int *ot;
            ModelVert *vert3;
            int rtps_flag;
            int opz1;
            int sz1;
            int sz2;
            int sz3;
            int sz4;
            int near_opz;
            int max_z;
            int zval;
            int c1;
            int c2;

            GTE_LOAD_V0(vert1);
            GTE_LOAD_V1(vert2);
            GTE_SWC2_V(0, ctx->vbuf.clip.v[1].pos.w.xy);
            GTE_SWC2_V(1, ctx->vbuf.clip.v[1].pos.w.zp);
            GTE_LOAD_V2(sh_vert_a);
            quad_vertices = ctx->verts;
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : : : "memory");
            cur_w0 = poly_w0;
            GTE_RTPT();
            normal_indices = ((ModelPolyGT4 *)sh_12_poly)->nidx0;
            poly_w0 = ((ModelPolyGT4 *)sh_12_poly)[1].vidx;
            vert3 = &quad_vertices[normal_indices & 0x1ff];
            v3_0 = vert3->w.xy;
            v3_1 = vert3->w.zp;
            GTE_SWC2_V(12, ctx->saved_quad_sxy);
            GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sc.sxy);
            GTE_GET_CTRL(31, gt4_flags);
            reverse_cull = ctx->flip_cull;
            ot = ctx->ot;
            GTE_NCLIP();
            sh_vert_a = &quad_vertices[poly_w0 & 0x1ff];
            vert1 = &quad_vertices[(poly_w0 >> 9) & 0x1ff];
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
            GTE_MFC2(24, opz1);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            near_opz = ctx->near_z;
            sh_10_ti_shift = ctx->pos_shift;
            GTE_RTPS();
            vert2 = &quad_vertices[(poly_w0 >> 18) & 0x1ff];
            if (reverse_cull == 0) opz1 = -opz1;
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            poly_count--;
            if (c2) max_z = sz3;
            GTE_GET_CTRL(31, rtps_flag);
            GTE_MFC2(19, sz4);
            gt4_flags |= rtps_flag;
            c1 = max_z < sz4;
            GTE_NCLIP();
            {
                int c4;
                int z_mode;
                c4 = sz4 < sz1;
                if (c1) max_z = sz4;
                if (c4) sz1 = sz4;
                c1 = max_z < near_opz;
                z_mode = normal_indices >> 31;
                if (c1) continue;
                zval = sz1 << sh_10_ti_shift;
                if (z_mode != 0) zval = max_z << sh_10_ti_shift;
            }
            GTE_MFC2(24, near_opz);
            max_z = (int)cur_w0 & opz1;
            if (reverse_cull != 0) near_opz = -near_opz;
            max_z &= near_opz;
            if (gt4_flags < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    GTE_SWC2_V(2, ctx->vbuf.clip.v[2].pos.w.xy);
                    GTE_SWC2_V(3, ctx->vbuf.clip.v[2].pos.w.zp);
                    GTE_SWC2_V(4, ctx->vbuf.clip.v[0].pos.w.xy);
                    GTE_SWC2_V(5, ctx->vbuf.clip.v[0].pos.w.zp);
                    max_z = clip_backface_test(ctx) ^ reverse_cull;
                }
            }
            if (max_z < 0) continue;
            zval >>= 13;
            {
                int zok;
                env_flag = ctx->env_mask;
                zok = zval < 4096;
                env_flag &= cur_w0;
                if (!zok) zval = 4095;
                ot_off_shared = zval << 2;
                sh_ot_poly = (unsigned int *)((char *)ot + ot_off_shared);
            }
            CHECK_SCREEN_QUAD(ctx, gt4_flags);
            if (env_flag != 0) {
                ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ((unsigned int *)sh_ot_poly), sh_12_poly, ((ModelPolyGT4 *)sh_12_poly)->nidx1, normal_indices, gt4_flags, poly_count, poly_w0, sh_vert_a, vert1, vert2, gt4_restore, ;, ;);
            }
            GTE_LWC2(6, ((ModelPolyGT4 *)sh_12_poly)->rgb0);
            GTE_LWC2(20, ((ModelPolyGT4 *)sh_12_poly)->rgb1);
            GTE_LWC2(21, ((ModelPolyGT4 *)sh_12_poly)->rgb2);
            GTE_LWC2(22, ((ModelPolyGT4 *)sh_12_poly)->rgb3);
            {
                unsigned int r_uv0;
                unsigned int r_base;
                unsigned int r_uv2;
                unsigned int r_uv1;
                r_uv0 = ((ModelPolyGT4 *)sh_12_poly)->uv0_clut;
                r_base = ctx->uv_clut_base;
                r_uv2 = ((ModelPolyGT4 *)sh_12_poly)->uv2_uv3;
                r_uv1 = ((ModelPolyGT4 *)sh_12_poly)->uv1_tpage;
                r_uv0 += r_base;
                if (gt4_flags < 0) {
                    unsigned int clip_uv;
                    ctx->poly_ptr = sh_12_poly;
                    ctx->save_count = poly_count;
                    ctx->save_w0 = poly_w0;
                    ctx->save_v0 = sh_vert_a;
                    ctx->save_v1 = vert1;
                    ctx->save_v2 = vert2;
                    ctx->clip_ot = ((unsigned int *)sh_ot_poly);
                    ctx->clip_pkt = quad_pkt;
                    ctx->clip_or_subdiv.clip_nverts = 4;
                    ctx->sub_ct.clut_tp = r_uv1;
                    SWL_OFF(r_uv0, ctx, 165);
                    c2 = r_uv2 << 7;
                    pass_cull_area = r_uv2 >> 1;
                    r_uv2 >>= 16;
                    clip_uv = ((r_uv0 << 7) & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[0].u = clip_uv;
                    clip_uv = ((r_uv0 >> 1) & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[0].v = clip_uv;
                    clip_uv = ((r_uv1 << 7) & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[1].u = clip_uv;
                    clip_uv = ((r_uv1 >> 1) & 0x7f80) | 0x40;
                    c2 = (c2 & 0x7f80) | 0x40;
                    pass_cull_area = (pass_cull_area & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[1].v = clip_uv;
                    clip_uv = ((r_uv2 << 7) & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[3].u = clip_uv;
                    clip_uv = ((r_uv2 >> 1) & 0x7f80) | 0x40;
                    ctx->vbuf.clip.v[2].u = c2;
                    ctx->vbuf.clip.v[2].v = pass_cull_area;
                    ctx->vbuf.clip.v[3].v = clip_uv;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->vbuf.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                    GTE_SWC2_V(22, ctx->vbuf.clip.v[3].rgb);
                    clip_poly_gt((ClipPolyCtx *)ctx);
                    quad_pkt = ctx->clip_pkt_out;
                    sh_12_poly = ctx->poly_ptr;
                    poly_count = ctx->save_count;
                    poly_w0 = ctx->save_w0;
                    sh_vert_a = ctx->save_v0;
                    vert1 = ctx->save_v1;
                    vert2 = ctx->save_v2;
                gt4_restore:
                    restore_gte_env(ctx);
                } else {
                    unsigned int quad_sxy;
                    ((PolyGT4Pkt *)quad_pkt)->w.tag = 0x0c000000;
                    ((PolyGT4Pkt *)quad_pkt)->w.uv0_clut = r_uv0;
                    ((PolyGT4Pkt *)quad_pkt)->w.uv1_tpage = r_uv1;
                    ((PolyGT4Pkt *)quad_pkt)->w.uv3 = r_uv2;
                    SWL_OFF(r_uv2, quad_pkt, 37);
                    quad_sxy = ctx->saved_quad_sxy;
                    GTE_SWC2_V(12, ((PolyGT4Pkt *)quad_pkt)->w.sxy3);
                    GTE_SWC2_V(13, ((PolyGT4Pkt *)quad_pkt)->w.sxy0);
                    GTE_SWC2_V(14, ((PolyGT4Pkt *)quad_pkt)->w.sxy2);
                    ((PolyGT4Pkt *)quad_pkt)->w.sxy1 = quad_sxy;
                    GTE_SWC2_V(6, ((PolyGT4Pkt *)quad_pkt)->w.rgb0);
                    GTE_SWC2_V(20, ((PolyGT4Pkt *)quad_pkt)->w.rgb1);
                    GTE_SWC2_V(21, ((PolyGT4Pkt *)quad_pkt)->w.rgb3);
                    GTE_SWC2_V(22, ((PolyGT4Pkt *)quad_pkt)->w.rgb2);
                    ADD_PRIM(((unsigned int *)sh_ot_poly), quad_pkt);
                    quad_pkt = (PolyGT4Pkt *)quad_pkt + 1;
                }
            }
            } while (sh_12_poly = (ModelPolyGT4 *)sh_12_poly + 1, poly_count != 0);
        }
        ctx->poly_ptr = sh_12_poly;
        ctx->pkt = quad_pkt;
    }
}
