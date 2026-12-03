#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gte_inline.h"
#include "gt_render.h"
#include "model.h"
#include "gtos_internal.h"

int clip_poly_flat(void *);
int clip_poly_ft(void *);
int clip_poly_g(void *);
int clip_poly_gt(void *);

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
} SubVert; /* 16 bytes */

typedef struct {
    ModelVert pos;             /* 0 */
    union {
        unsigned int sxy;
        struct { short sx, sy; } s;
    } sc;                      /* 8 */
    short u;                   /* 12 */
    short v;                   /* 14 */
    unsigned int rgb;          /* 16 */
    int pad[3];                /* 20..31 */
} ClipVert; /* 32 bytes */

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;               /* 4 */
    short scr_h;               /* 6 */
    unsigned short near_z;     /* 8 */
    short after_near_z_padding[15];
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
    int after_mv_mat_padding[10]; /* 116..155 */
    unsigned int clip_rgb;     /* 156 (sub_rgb0) */
    unsigned int sub_rgb1;     /* 160 */
    union {
        unsigned int clut_tp;
        struct { unsigned short clut, tpage; } s;
    } sub_ct;                  /* 164 */
    unsigned int *clip_ot;     /* 168 (sub_ot) */
    unsigned char *clip_pkt;   /* 172 (sub_head) */
    unsigned char *sub_tail;   /* 176 */
    unsigned char *clip_pkt_out; /* 180 (sub_cur) */
    union {
        int sub_thresh;
        short clip_nverts;
    } u184;
    unsigned short sub_max_d;  /* 188 */
    unsigned short after_sub_max_d_padding[3]; /* 190..195 */
    signed char sub_idx[8];    /* 196..203 */
    SubVert *sub_stack[25];    /* 204..303 */
    union {
        SubVert sub_verts[29]; /* 304..767 */
        struct {
            int pad[5];        /* 304..323 */
            ClipVert v[4];     /* 324..451 */
        } clip;
    } u304;                    /* 304..767 */
    int before_env_v_padding;  /* 768..771 */
    ModelVert env_v[4];        /* 772..803 */
    int after_env_v_padding[25]; /* 804..903 */
    unsigned int uv_clut_base; /* 904 */
    short flip_cull;           /* 908 */
    short after_flip_cull_padding; /* 910 */
    unsigned int env_mask;     /* 912 */
    unsigned int env_clut_tp;  /* 916 */
    short gte_off_x;           /* 920 */
    short gte_off_y;           /* 922 */
    int after_gte_off_padding; /* 924 */
    unsigned int *ot;          /* 928 */
    unsigned char *pkt;        /* 932 */
    struct Model *model;       /* 936 */
    ModelVert *verts;          /* 940 */
    ModelVert *normals;        /* 944 */
    unsigned int gte_llm[5];   /* 948..967 */
    unsigned int env_rgb3;     /* 968 */
    unsigned int env_rgb4;     /* 972 */
    ModelVert *save_v0;        /* 976 */
    ModelVert *save_v1;        /* 980 */
    ModelVert *save_v2;        /* 984 */
    int after_saved_verts_padding; /* 988 */
    void *poly_ptr;            /* 992 */
    int save_count;            /* 996 */
    unsigned int save_w0;      /* 1000 */
    unsigned int saved_quad_sxy;    /* 1004 */
} RenderCtx;

#define GTE_CFC2(reg, dst) __asm__ volatile ("cfc2 %0, $" #reg : "=r"(dst))
#define GTE_CTC2(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val))

static inline int clip_backface_test(RenderCtx *ctx)
{
    int cx = ctx->obj_cam.vx;
    int cy = ctx->obj_cam.vy;
    int cz = ctx->obj_cam.vz;
    int r0, r1, r2;
    {
        int ax = ctx->u304.clip.v[1].pos.sv.vx;
        int ay = ctx->u304.clip.v[1].pos.sv.vy;
        int az, dx, t, dz;
        int bx, bz;
        ax -= cx;
        GTE_CTC2(0, ax);
        ay -= cy;
        az = ctx->u304.clip.v[1].pos.sv.vz;
        GTE_CTC2(2, ay);
        dx = ctx->u304.clip.v[2].pos.sv.vx;
        az -= cz;
        GTE_CTC2(4, az);
        dx -= cx;
        t = ctx->u304.clip.v[2].pos.sv.vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(dx));
        dz = ctx->u304.clip.v[2].pos.sv.vz;
        t -= cy;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(t));
        dz -= cz;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(dz));
        bx = ctx->u304.clip.v[0].pos.sv.vx;
        t = ctx->u304.clip.v[0].pos.sv.vy;
        GTE_OP0();
        bz = ctx->u304.clip.v[0].pos.sv.vz;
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

static inline void restore_gte_env(RenderCtx *ctx)
{
    int ox = ctx->gte_off_x;
    int oy = ctx->gte_off_y;
    unsigned int l0, l1;
    GTE_CTC2(13, ox);
    GTE_CTC2(14, oy);
    l1 = *(volatile unsigned int *)&ctx->gte_llm[0];
    l0 = *(volatile unsigned int *)&ctx->gte_llm[1];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(l1));
    l1 = *(volatile unsigned int *)&ctx->gte_llm[2];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(l0));
    l0 = *(volatile unsigned int *)&ctx->gte_llm[3];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(l1));
    l1 = *(volatile unsigned int *)&ctx->gte_llm[4];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(l0));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $12\n\t.set reorder" : : "r"(l1));
}

#define SAVE_V012_CLIP(ctx) { \
    GTE_SWC2_V(0, (ctx)->u304.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->u304.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->u304.clip.v[1].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->u304.clip.v[1].pos.w.zp); \
    GTE_SWC2_V(4, (ctx)->u304.clip.v[0].pos.w.xy); \
    GTE_SWC2_V(5, (ctx)->u304.clip.v[0].pos.w.zp); \
}

#define SAVE_V012_QUAD_CLIP(ctx) { \
    GTE_SWC2_V(0, (ctx)->u304.clip.v[3].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->u304.clip.v[3].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->u304.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->u304.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(4, (ctx)->u304.clip.v[0].pos.w.xy); \
    GTE_SWC2_V(5, (ctx)->u304.clip.v[0].pos.w.zp); \
}

#define CHECK_SCREEN_TRI(span_limit, ctx, flag) { \
    int _min; \
    int _a; \
    int _b; \
    int _max; \
    int _c2; \
    int _lim, _span; \
    GTE_SWC2_V(12, (ctx)->u304.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->u304.clip.v[1].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->u304.clip.v[0].sc.sxy); \
    _min = (ctx)->u304.clip.v[0].sc.s.sx; \
    _a = (ctx)->u304.clip.v[1].sc.s.sx; \
    _b = (ctx)->u304.clip.v[2].sc.s.sx; \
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
    _min = (ctx)->u304.clip.v[0].sc.s.sy; \
    _a = (ctx)->u304.clip.v[1].sc.s.sy; \
    _b = (ctx)->u304.clip.v[2].sc.s.sy; \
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
    GTE_SWC2_V(12, (ctx)->u304.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->u304.clip.v[0].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->u304.clip.v[3].sc.sxy); \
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
    _min = (ctx)->u304.clip.v[0].sc.s.sx; \
    _a = (ctx)->u304.clip.v[1].sc.s.sx; \
    _max = _min; \
    _c1 = _a < _min; _cx2a = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->u304.clip.v[2].sc.s.sx; \
    if (_cx2a) _max = _a; \
    _c1 = _b < _min; _cx2b = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->u304.clip.v[3].sc.s.sx; \
    if (_cx2b) _max = _b; \
    _c1 = _a < _min; _cx2a = _max < _a; \
    if (_c1) _min = _a; \
    if (_cx2a) _max = _a; \
    _cap = 1023; \
    _lim = (ctx)->scr_w; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) continue; \
    (flag) |= _cap - _span; \
    _min = (ctx)->u304.clip.v[0].sc.s.sy; \
    _a = (ctx)->u304.clip.v[1].sc.s.sy; \
    _max = _min; \
    _c1 = _a < _min; _cy2a = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->u304.clip.v[2].sc.s.sy; \
    if (_cy2a) _max = _a; \
    _c1 = _b < _min; _cy2b = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->u304.clip.v[3].sc.s.sy; \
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
    unsigned char *_p; \
    ModelVert *_norms; \
    ModelVert *_np; \
    unsigned int _w2; \
    unsigned int _rgb; \
    unsigned int _ct; \
    unsigned int _ct_hi; \
    int _u0; \
    int _u2; \
    int _v2; \
    GTE_SWC2_V(0, (ctx)->u304.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->u304.clip.v[2].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->u304.clip.v[1].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->u304.clip.v[1].pos.w.zp); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, (ctx)->u304.clip.v[0].pos.w.xy); \
        GTE_SWC2_V(5, (ctx)->u304.clip.v[0].pos.w.zp); \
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
        _env_clip_val = 3; (ctx)->u184.clip_nverts = _env_clip_val; \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->u304.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (((int)f4_pkt) << 7) | 0x40; (ctx)->u304.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->u304.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        (ctx)->clip_rgb = _rgb; \
        (ctx)->sub_ct.s.clut = _ct; \
        (ctx)->sub_ct.s.tpage = _ct_hi; \
        (ctx)->u304.clip.v[1].v = _env_clip_val; \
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
        RenderCtx *_arg; \
        _arg = (ctx); \
        __asm__ volatile ("" : "=r"(_arg) : "0"(_arg) : "$23"); \
        { int _env_clip_val; _env_clip_val = (_u2 << 7) | 0x40; (ctx)->u304.clip.v[2].u = _env_clip_val; _env_clip_val = (_v2 << 7) | 0x40; (ctx)->u304.clip.v[2].v = _env_clip_val; } \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        _ret = clip_poly_ft(_arg); \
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
        (pkt) = _p + sizeof(POLY_FT3); \
        after_unclip_extra \
    } \
} while (0)

#define ENV_PASS_QUAD(normal_offset, ctx, pkt, ot, poly, w1, flag, count, w0, v0p, v1p, v2p, restore_lbl, after_clip_extra, after_unclip_extra) { \
    unsigned char *_p; \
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
    GTE_SWC2_V(0, (ctx)->u304.clip.v[3].pos.w.xy); \
    GTE_SWC2_V(1, (ctx)->u304.clip.v[3].pos.w.zp); \
    GTE_SWC2_V(2, (ctx)->u304.clip.v[2].pos.w.xy); \
    GTE_SWC2_V(3, (ctx)->u304.clip.v[2].pos.w.zp); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, (ctx)->u304.clip.v[0].pos.w.xy); \
        GTE_SWC2_V(5, (ctx)->u304.clip.v[0].pos.w.zp); \
        GTE_SWC2_V(0, (ctx)->env_v[3].w.xy); \
        GTE_SWC2_V(1, (ctx)->env_v[3].w.zp); \
        GTE_SWC2_V(2, (ctx)->env_v[2].w.xy); \
        GTE_SWC2_V(3, (ctx)->env_v[2].w.zp); \
        GTE_SWC2_V(4, (ctx)->env_v[0].w.xy); \
        GTE_SWC2_V(5, (ctx)->env_v[0].w.zp); \
        (ctx)->env_v[1].w.xy = (ctx)->u304.clip.v[1].pos.w.xy; \
        (ctx)->env_v[1].w.zp = (ctx)->u304.clip.v[1].pos.w.zp; \
    } \
    _p = (pkt); \
    _norms = (ctx)->normals; \
    pass_cull_area = (poly)->nidx1; \
    GTE_LOAD_V0(&_norms[((w1) >> 9) & 0x3ff]); \
    normal_offset = ((w1) >> 16) & 0x1ff8; _np = (ModelVert *)((char *)_norms + normal_offset); \
    GTE_LLV0BK(); \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u0); GTE_MFC2(10, _v0); \
    ((PolyFT4Pkt *)(pkt))->p.u0 = _u0; ((PolyFT4Pkt *)(pkt))->p.v0 = _v0; \
    GTE_LLV1BK(); \
    GTE_LOAD_V0(&_norms[pass_cull_area & 0x3ff]); \
    GTE_MFC2(9, _u1); GTE_MFC2(10, _v1); \
    ((PolyFT4Pkt *)(pkt))->p.u1 = _u1; ((PolyFT4Pkt *)(pkt))->p.v1 = _v1; \
    GTE_LLV0BK(); \
    pass_cull_area = ((unsigned int)pass_cull_area >> 7) & 0x1ff8; GTE_LOAD_V1((ModelVert *)((char *)_norms + pass_cull_area)); \
    GTE_MFC2(9, _u2); GTE_MFC2(10, _v2); \
    ((PolyFT4Pkt *)(pkt))->p.u3 = _u2; ((PolyFT4Pkt *)(pkt))->p.v3 = _v2; \
    GTE_LLV1BK(); \
    _ct = (ctx)->env_clut_tp; \
    tri_pkt = (unsigned char *)(ctx)->env_rgb4; \
    _ct_hi = _ct >> 16; \
    if ((flag) < 0) { \
        int _env_clip_val; \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->u304.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (_v0 << 7) | 0x40; (ctx)->u304.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->u304.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; (ctx)->u304.clip.v[1].v = _env_clip_val; \
        _env_clip_val = (_u2 << 7) | 0x40; (ctx)->u304.clip.v[2].u = _env_clip_val; \
        _env_clip_val = (_v2 << 7) | 0x40; (ctx)->u304.clip.v[2].v = _env_clip_val; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        _env_clip_val = 4; (ctx)->u184.clip_nverts = _env_clip_val; \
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
        RenderCtx *_arg; \
        _arg = (ctx); \
        __asm__ volatile ("" : "=r"(_arg) : "0"(_arg) : "$23"); \
        { int _env_clip_val; _env_clip_val = (_u3 << 7) | 0x40; (ctx)->u304.clip.v[3].u = _env_clip_val; _env_clip_val = (_v3 << 7) | 0x40; (ctx)->u304.clip.v[3].v = _env_clip_val; } \
        (ctx)->poly_ptr = (poly); \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        (ctx)->save_v0 = (v0p); \
        (ctx)->save_v1 = (v1p); \
        (ctx)->save_v2 = (v2p); \
        _ret = clip_poly_ft(_arg); \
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
            (ctx)->u304.clip.v[1].pos.w.xy = _s0; \
            (ctx)->u304.clip.v[1].pos.w.zp = _s1; \
        } \
    } else { \
        unsigned int env_sxy = (ctx)->saved_quad_sxy; \
        GTE_SWC2_V(12, ((PolyFT4Pkt *)_p)->w.sxy3); \
        GTE_SWC2_V(13, ((PolyFT4Pkt *)_p)->w.sxy0); \
        GTE_SWC2_V(14, ((PolyFT4Pkt *)_p)->w.sxy2); \
        ((PolyFT4Pkt *)_p)->w.sxy1 = env_sxy; \
        ADD_PRIM(ot, _p); \
        (pkt) = _p + sizeof(POLY_FT4); \
        after_unclip_extra \
    } \
}

void model_draw_clipped(struct Model *model, RenderCtx *ctx)
{
    unsigned char *quad_pkt;
    unsigned char *tri_pkt;
    unsigned char *f4_pkt;
    int pass_opz;
    ModelVert *sh_quad_verts;
    ModelPolyGT4 *sh_12_poly;
    int sh_10_ti_shift;
    int pass_flip_cull;
    unsigned int tri_cur_w0;
    int quad_flip;
    int pass_all_and;
    int pass_cull_area;
    int sub_vz;
    int pass_zmin_shift;
    unsigned int ot_off_shared;
    int pass_ei_near_z;
    unsigned int poly_w0;
    unsigned int sh_24;
    unsigned int sh_25;
    unsigned int sh_quad_w0;
    int sh_gt4flag_rgb;
    ModelPolyF4 *sh_17_ptr;
    ModelVert *sh_22_v0_area;
    {
        unsigned char *p0;
        p0 = (unsigned char *)model->prims[0];
        ctx->poly_ptr = p0;
    }

    /* Loop 1: F3 */
    {
        int count;
        ModelPolyF3 *poly;
        count = model->prim_count[0];
        poly = (ModelPolyF3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned int w0;
            ModelVert *verts;
            ModelVert *v1;
            ModelVert *v2;
            w0 = poly->vidx;
            tri_pkt = ctx->pkt;
            verts = ctx->verts;
            sh_22_v0_area = &verts[w0 & 0x1ff];
            v1 = &verts[(w0 >> 9) & 0x1ff];
            v2 = &verts[(w0 >> 18) & 0x1ff];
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

                GTE_LOAD_V012(v2, v1, sh_22_v0_area);
                verts = ctx->verts;
                __asm__ volatile ("" : : : "memory");
                tri_cur_w0 = w0;
                GTE_RTPT();
                w0 = poly[1].vidx;
                sh_24 = poly->nidx0;
                sh_22_v0_area = &verts[w0 & 0x1ff];
                v1 = &verts[(w0 >> 9) & 0x1ff];
                v2 = &verts[(w0 >> 18) & 0x1ff];
                __asm__ volatile ("" : : : "memory", "$23");
                sh_17_ptr = (ModelPolyF4 *)ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_ei_near_z = ctx->near_z;
                pass_flip_cull = ctx->flip_cull;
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
                if (pass_flip_cull != 0) pass_opz = -pass_opz;
                {
                    int z_mode;
                    c1 = max_z < pass_ei_near_z;
                    z_mode = sh_24 >> 31;
                    if (c1) continue;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                max_z = pass_opz & (int)tri_cur_w0;
                if (flag < 0) {
                    max_z = 0;
                    if ((int)tri_cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        max_z = clip_backface_test(ctx) ^ pass_flip_cull;
                    }
                }
                if (max_z < 0) continue;
                zval >>= 13;
                env_flag = ctx->env_mask;
                c1 = zval < 4096;
                env_flag &= tri_cur_w0;
                if (!c1) zval = 4095;
                sh_17_ptr = (ModelPolyF4 *)&((unsigned int *)sh_17_ptr)[zval];
                CHECK_SCREEN_TRI(zval, ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, (unsigned int *)sh_17_ptr, poly, sh_24, flag, count, w0, f3_restore, ;, ;);
                }
                GTE_LWC2(6, poly->rgb);
                if (flag < 0) {
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = (unsigned int *)sh_17_ptr;
                    ctx->clip_pkt = tri_pkt;
                    ctx->u184.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    clip_poly_flat(ctx);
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
                    tri_pkt += sizeof(POLY_F3);
                }
                } while (poly++, count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = tri_pkt;
        }
    }

    /* Loop 2: F4 */
    sh_24 = model->prim_count[1];
    sh_17_ptr = (ModelPolyF4 *)ctx->poly_ptr;
    if ((unsigned short)sh_24 != 0) {
        ModelVert *v0;
        ModelVert *v1;
        ModelVert *v2;
        f4_pkt = ctx->pkt;
        poly_w0 = sh_17_ptr->vidx;
        sh_quad_verts = ctx->verts;
        v0 = &sh_quad_verts[poly_w0 & 0x1ff];
        v1 = &sh_quad_verts[(poly_w0 >> 9) & 0x1ff];
        v2 = &sh_quad_verts[(poly_w0 >> 18) & 0x1ff];
        if (sh_24 != 0) {
            do {
            unsigned int cur_w0;
            unsigned int v3_0;
            unsigned int v3_1;
            unsigned int env_flag;
            unsigned int *ot;
            unsigned int *ot_e;
            ModelVert *v3;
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


            GTE_LOAD_V0(v1);
            GTE_LOAD_V1(v2);
            GTE_SWC2_V(0, ctx->u304.clip.v[1].pos.w.xy);
            GTE_SWC2_V(1, ctx->u304.clip.v[1].pos.w.zp);
            GTE_LOAD_V2(v0);
            sh_quad_verts = ctx->verts;
            __asm__ volatile ("" : : : "memory", "$23");
            cur_w0 = poly_w0;
            GTE_RTPT();
            sh_25 = sh_17_ptr->nidx0;
            poly_w0 = sh_17_ptr[1].vidx;
            v3 = &sh_quad_verts[sh_25 & 0x1ff];
            v3_0 = v3->w.xy;
            v3_1 = v3->w.zp;
            GTE_SWC2_V(12, ctx->saved_quad_sxy);
            GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
            GTE_CFC2(31, flag);
            quad_flip = ctx->flip_cull;
            ot = ctx->ot;
            GTE_NCLIP();
            v0 = &sh_quad_verts[poly_w0 & 0x1ff];
            v1 = &sh_quad_verts[(poly_w0 >> 9) & 0x1ff];
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
            GTE_MFC2(24, opz1);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_opz = ctx->near_z;
            pass_ei_near_z = ctx->pos_shift;
            GTE_RTPS();
            v2 = &sh_quad_verts[(poly_w0 >> 18) & 0x1ff];
            if (quad_flip == 0) opz1 = -opz1;
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            sh_24--;
            if (c2) max_z = sz3;
            GTE_CFC2(31, rtps_flag);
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
                z_mode = sh_25 >> 31;
                if (c1) continue;
                zval = sz1 << pass_ei_near_z;
                if (z_mode != 0) zval = max_z << pass_ei_near_z;
            }
            GTE_MFC2(24, pass_opz);
            max_z = (int)cur_w0 & opz1;
            if (quad_flip != 0) pass_opz = -pass_opz;
            max_z &= pass_opz;
            if (flag < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    GTE_SWC2_V(2, ctx->u304.clip.v[2].pos.w.xy);
                    GTE_SWC2_V(3, ctx->u304.clip.v[2].pos.w.zp);
                    GTE_SWC2_V(4, ctx->u304.clip.v[0].pos.w.xy);
                    GTE_SWC2_V(5, ctx->u304.clip.v[0].pos.w.zp);
                    max_z = clip_backface_test(ctx) ^ quad_flip;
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
                ot_e = (unsigned int *)((char *)ot + ot_off_shared);
            }
            CHECK_SCREEN_QUAD(ctx, flag);
            if (env_flag != 0) {
                ENV_PASS_QUAD(ot_off_shared, ctx, f4_pkt, ot_e, sh_17_ptr, sh_25, flag, sh_24, poly_w0, v0, v1, v2, f4_restore, ;, ;);
            }
            GTE_LWC2(6, sh_17_ptr->rgb);
            if (flag < 0) {
                ctx->poly_ptr = sh_17_ptr;
                ctx->save_count = sh_24;
                ctx->save_w0 = poly_w0;
                ctx->save_v0 = v0;
                ctx->save_v1 = v1;
                ctx->save_v2 = v2;
                ctx->clip_ot = ot_e;
                ctx->clip_pkt = f4_pkt;
                ctx->u184.clip_nverts = 4;
                SAVE_V012_QUAD_CLIP(ctx);
                GTE_SWC2_V(6, ctx->clip_rgb);
                clip_poly_flat(ctx);
                f4_pkt = ctx->clip_pkt_out;
                sh_17_ptr = (ModelPolyF4 *)ctx->poly_ptr;
                sh_24 = ctx->save_count;
                poly_w0 = ctx->save_w0;
                v0 = ctx->save_v0;
                v1 = ctx->save_v1;
                v2 = ctx->save_v2;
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
                ADD_PRIM(ot_e, f4_pkt);
                f4_pkt += sizeof(POLY_F4);
            }
            } while (sh_17_ptr++, sh_24 != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = sh_17_ptr;
        ctx->pkt = f4_pkt;
    }

    /* Loop 3: G3 */
    {
        ModelPolyG3 *poly;
        sh_24 = model->prim_count[2];
        poly = (ModelPolyG3 *)ctx->poly_ptr;
        if ((unsigned short)sh_24 != 0) {
            unsigned int w0;
            ModelVert *verts;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            w0 = poly->vidx;
            tri_pkt = ctx->pkt;
            verts = ctx->verts;
            v0 = &verts[w0 & 0x1ff];
            v1 = &verts[(w0 >> 9) & 0x1ff];
            v2 = &verts[(w0 >> 18) & 0x1ff];
            if (sh_24 != 0) {
                do {
                unsigned int env_flag;
                unsigned int *ot;
                int shift;
                int flag;
                int sz1;
                int sz2;
                int sz3;
                int max_z;
                int zval;
                int c1;
                int c2;

                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : : : "memory");
                poly_w0 = w0;
                GTE_RTPT();
                w0 = poly[1].vidx;
                sh_25 = poly->nidx0;
                v0 = &verts[w0 & 0x1ff];
                v1 = &verts[(w0 >> 9) & 0x1ff];
                v2 = &verts[(w0 >> 18) & 0x1ff];
                __asm__ volatile ("" : : : "memory", "$23");
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_ei_near_z = ctx->near_z;
                pass_flip_cull = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                sh_24--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, pass_opz);
                if (pass_flip_cull != 0) pass_opz = -pass_opz;
                {
                    int z_mode;
                    c1 = max_z < pass_ei_near_z;
                    z_mode = sh_25 >> 31;
                    if (c1) continue;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                max_z = pass_opz & (int)poly_w0;
                if (flag < 0) {
                    max_z = 0;
                    if ((int)poly_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        max_z = clip_backface_test(ctx) ^ pass_flip_cull;
                    }
                }
                if (max_z < 0) continue;
                zval >>= 13;
                env_flag = ctx->env_mask;
                c1 = zval < 4096;
                env_flag &= poly_w0;
                if (!c1) zval = 4095;
                ot = &ot[zval];
                CHECK_SCREEN_TRI(zval, ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ot, poly, sh_25, flag, sh_24, w0, g3_restore, ;, ;);
                }
                GTE_LWC2(6, poly->rgb0);
                GTE_LWC2(20, poly->rgb1);
                GTE_LWC2(21, poly->rgb2);
                if (flag < 0) {
                    ctx->save_count = sh_24;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = ot;
                    ctx->clip_pkt = tri_pkt;
                    ctx->u184.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    clip_poly_g(ctx);
                    tri_pkt = ctx->clip_pkt_out;
                    sh_24 = ctx->save_count;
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
                    ADD_PRIM(ot, tri_pkt);
                    tri_pkt += sizeof(POLY_G3);
                }
                } while (poly++, sh_24 != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = tri_pkt;
        }
    }

    /* Loop 4: G4 */
    {
        ModelPolyG4 *poly;
        sh_24 = model->prim_count[3];
        poly = (ModelPolyG4 *)ctx->poly_ptr;
        if ((unsigned short)sh_24 != 0) {
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            quad_pkt = ctx->pkt;
            sh_quad_w0 = poly->vidx;
            sh_quad_verts = ctx->verts;
            v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
            v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
            v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
            if (sh_24 != 0) {
                do {
                unsigned int cur_w0;
                unsigned int v3_0;
                unsigned int v3_1;
                unsigned int env_flag;
                unsigned int *ot;
                unsigned int *ot_e;
                ModelVert *v3;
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


                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, ctx->u304.clip.v[1].pos.w.xy);
                GTE_SWC2_V(1, ctx->u304.clip.v[1].pos.w.zp);
                GTE_LOAD_V2(v0);
                sh_quad_verts = ctx->verts;
                __asm__ volatile ("" : : : "memory");
                cur_w0 = sh_quad_w0;
                GTE_RTPT();
                sh_25 = poly->nidx0;
                sh_quad_w0 = poly[1].vidx;
                v3 = &sh_quad_verts[sh_25 & 0x1ff];
                v3_0 = v3->w.xy;
                v3_1 = v3->w.zp;
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                quad_flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
                v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_opz = ctx->near_z;
                sh_10_ti_shift = ctx->pos_shift;
                GTE_RTPS();
                v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
                if (quad_flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                sh_24--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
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
                    z_mode = sh_25 >> 31;
                    if (c1) continue;
                    zval = sz1 << sh_10_ti_shift;
                    if (z_mode != 0) zval = max_z << sh_10_ti_shift;
                }
                GTE_MFC2(24, near_opz);
                max_z = (int)cur_w0 & opz1;
                if (quad_flip != 0) near_opz = -near_opz;
                max_z &= near_opz;
                if (flag < 0) {
                    max_z = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, ctx->u304.clip.v[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->u304.clip.v[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->u304.clip.v[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->u304.clip.v[0].pos.w.zp);
                        max_z = clip_backface_test(ctx) ^ quad_flip;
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
                    ot_e = (unsigned int *)((char *)ot + ot_off_shared);
                }
                CHECK_SCREEN_QUAD(ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ot_e, poly, sh_25, flag, sh_24, sh_quad_w0, v0, v1, v2, g4_restore, ;, ;);
                }
                GTE_LWC2(6, poly->rgb0);
                GTE_LWC2(20, poly->rgb1);
                GTE_LWC2(21, poly->rgb2);
                GTE_LWC2(22, poly->rgb3);
                if (flag < 0) {
                    ctx->poly_ptr = poly;
                    ctx->save_count = sh_24;
                    ctx->save_w0 = sh_quad_w0;
                    ctx->save_v0 = v0;
                    ctx->save_v1 = v1;
                    ctx->save_v2 = v2;
                    ctx->clip_ot = ot_e;
                    ctx->clip_pkt = quad_pkt;
                    ctx->u184.clip_nverts = 4;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    GTE_SWC2_V(22, ctx->u304.clip.v[3].rgb);
                    clip_poly_g(ctx);
                    quad_pkt = ctx->clip_pkt_out;
                    poly = (ModelPolyG4 *)ctx->poly_ptr;
                    sh_24 = ctx->save_count;
                    sh_quad_w0 = ctx->save_w0;
                    v0 = ctx->save_v0;
                    v1 = ctx->save_v1;
                    v2 = ctx->save_v2;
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
                    ADD_PRIM(ot_e, quad_pkt);
                    quad_pkt += sizeof(POLY_G4);
                }
                } while (poly++, sh_24 != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = quad_pkt;
        }
    }

    /* Loop 5: FT3 with clipped subdivision */
    {
        int count;
        ModelPolyFT3 *poly;
        count = model->prim_count[4];
        poly = (ModelPolyFT3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            unsigned int w0;
            ModelVert *verts;
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            w0 = poly->vidx;
            tri_pkt = ctx->pkt;
            verts = ctx->verts;
            v0 = &verts[w0 & 0x1ff];
            v1 = &verts[(w0 >> 9) & 0x1ff];
            v2 = &verts[(w0 >> 18) & 0x1ff];
            if (count != 0) {
                do {
                unsigned int env_flag;
                unsigned int *ot;
                int shift;
                int flag;
                int sz1;
                int sz2;
                int max_z;
                int opz;
                int zval;
                int c1;
                int c2;
                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : : : "memory");
                tri_cur_w0 = w0;
                GTE_RTPT();
                w0 = poly[1].vidx;
                sh_24 = poly->nidx0;
                v0 = &verts[w0 & 0x1ff];
                v1 = &verts[(w0 >> 9) & 0x1ff];
                v2 = &verts[(w0 >> 18) & 0x1ff];
                __asm__ volatile ("" : : : "memory");
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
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
                    z_mode = sh_24 >> 31;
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
                ot = &ot[zval];
                CHECK_SCREEN_TRI(zval, ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ot, poly, sh_24, flag, count, w0, ft3_restore,
                        opz = 800;,
                        GTE_LWC2(0, ctx->u304.clip.v[2].pos.w.xy);
                        GTE_LWC2(1, ctx->u304.clip.v[2].pos.w.zp);
                        GTE_LWC2(2, ctx->u304.clip.v[1].pos.w.xy);
                        GTE_LWC2(3, ctx->u304.clip.v[1].pos.w.zp););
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
                        SubVert *vp;
                        SubVert *c0;
                        SubVert *c1p;
                        SubVert *c2p;
                        ctx->sub_max_d = 5;
                        ctx->save_count = count;
                        ctx->save_w0 = w0;
                        ctx->clip_ot = ot;
                        ctx->clip_pkt = tri_pkt;
                        ctx->u184.sub_thresh = 1152;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        GTE_SWC2_V(0, ctx->u304.sub_verts[2].pos.w.xy);
                        GTE_SWC2_V(1, ctx->u304.sub_verts[2].pos.w.zp);
                        GTE_SWC2_V(2, ctx->u304.sub_verts[1].pos.w.xy);
                        GTE_SWC2_V(3, ctx->u304.sub_verts[1].pos.w.zp);
                        GTE_SWC2_V(4, ctx->u304.sub_verts[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->u304.sub_verts[0].pos.w.zp);
                        ctx->u304.sub_verts[0].tex.uv = r_uv0;
                        ctx->u304.sub_verts[1].tex.uv = r_uv1;
                        ctx->u304.sub_verts[2].tex.uv = r_uv2;

                        {
                            int cz1;
                            int zmax;
                            int n_near;
                            int sw;

                            int j;
                            GTE_LWC2(0, ctx->u304.sub_verts[0].pos.w.xy);
                            GTE_LWC2(1, ctx->u304.sub_verts[0].pos.w.zp);
                            pass_all_and = 0xffff;
                            vp = &ctx->u304.sub_verts[0];
                            GTE_RTPS();
                            zmax = 0;
                            pass_zmin_shift = 0;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            flag = ctx->scr_h;
                            {
                                unsigned char *hd = ctx->clip_pkt;
                                ctx->sub_stack[1] = &ctx->u304.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->u304.sub_verts[2];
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

                                GTE_CFC2(31, gflag);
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
                                    sh_12_poly = (ModelPolyGT4 *) ctx->sub_stack;

                                ft3_sub_top:
                                    {
                                        SubVert *p0;
                                        SubVert *p1;
                                        SubVert *p2;
                                        int sw;
                                        int sh;
                                        int n_near;

                                        p0 = ((SubVert **)sh_12_poly)[0];
                                        p1 = ((SubVert **)sh_12_poly)[1];
                                        p2 = ((SubVert **)sh_12_poly)[2];
                                        { int a = p0->pos.sv.vx, b = p1->pos.sv.vx, c = p2->pos.sv.vx; vp[0].pos.sv.vx = (a + b) >> 1; vp[1].pos.sv.vx = (b + c) >> 1; vp[2].pos.sv.vx = (c + a) >> 1; }
                                        { int a = p0->pos.sv.vy, b = p1->pos.sv.vy, c = p2->pos.sv.vy; vp[0].pos.sv.vy = (a + b) >> 1; vp[1].pos.sv.vy = (b + c) >> 1; vp[2].pos.sv.vy = (c + a) >> 1; }
                                        { int a = p0->pos.sv.vz, b = p1->pos.sv.vz, c = p2->pos.sv.vz; vp[0].pos.sv.vz = (a + b) >> 1; vp[1].pos.sv.vz = (b + c) >> 1; vp[2].pos.sv.vz = (c + a) >> 1; }
                                        GTE_LWC2(0, vp[0].pos.w.xy);
                                        GTE_LWC2(1, vp[0].pos.w.zp);
                                        sw = ctx->scr_w;
                                        sh = ctx->scr_h;
                                        GTE_RTPS();
                                        { int a = p0->tex.b.u, b = p1->tex.b.u, c = p2->tex.b.u; vp[0].tex.b.u = (a + b) >> 1; vp[1].tex.b.u = (b + c) >> 1; vp[2].tex.b.u = (c + a) >> 1; }
                                        { int a = p0->tex.b.v, b = p1->tex.b.v, c = p2->tex.b.v; vp[0].tex.b.v = (a + b) >> 1; vp[1].tex.b.v = (b + c) >> 1; vp[2].tex.b.v = (c + a) >> 1; }
                                        n_near = ctx->near_z;
                                        md = 3;
                                        do {
                                            int gflag;
                                            int sz;
                                            int sx;
                                            int sy;
                                            int cf;
                                            int bx;
                                            int by;
                                            GTE_CFC2(31, gflag);
                                            GTE_MFC2(19, sz);
                                            GTE_SWC2_V(14, vp->sc.sxy);
                                            GTE_LWC2(0, vp[1].pos.w.xy);
                                            GTE_LWC2(1, vp[1].pos.w.zp);
                                            sx = vp->sc.s.sx;
                                            sy = vp->sc.s.sy;
                                            GTE_RTPS();
                                            md--;
                                            cf = (sz < n_near);
                                            if (sx < 0) cf |= 2;
                                            bx = sw < sx;
                                            cf |= bx << 2;
                                            if (sy < 0) cf |= 8;
                                            by = sh < sy;
                                            cf |= by << 4;
                                            if (gflag < 0) cf |= 0x20;
                                            vp->clip_flags = cf;
                                            vp++;
                                        } while (md != 0);
                                        vp -= 3;
                                    }
                                    {
                                        unsigned char *cp;
                                        int ft3_words;
                                        unsigned int clut;
                                        unsigned int tpage;
                                        int prev;
                                        cp = ctx->clip_pkt_out;
                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                        ft3_words = 7;
                                        sh_gt4flag_rgb = ctx->clip_rgb;
                                        LWL_OFF(clut, ctx, 165);
                                        tpage = ctx->sub_ct.clut_tp;
                                        __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                        sh_10_ti_shift = 2;
                                        prev = 1;
                                        do {
                                            SubVert *vm, *vb;
                                            tri_pkt = (unsigned char *)(((SubVert **)sh_12_poly)[sh_10_ti_shift]);
                                            if (prev < 0) prev = 2;
                                            vm = &vp[prev];
                                            vb = ((SubVert **)sh_12_poly)[prev];
                                            sh_10_ti_shift--;
                                            if (((((SubVert *)tri_pkt)->clip_flags | vm->clip_flags | vb->clip_flags) & 0x20) == 0) {
                                                int area;
                                                unsigned int uv_c, nsh;
                                                unsigned char *np;
                                                GTE_LWC2(12, ((SubVert *)tri_pkt)->sc.sxy);
                                                GTE_LWC2(13, vm->sc.sxy);
                                                GTE_LWC2(14, vb->sc.sxy);
                                                ((PolyFT3Pkt *)cp)->hdr.len = ft3_words;
                                                LWR_NEW(uv_c, vb, 2);
                                                GTE_NCLIP();
                                                LWR_OFF(clut, ((SubVert *)tri_pkt), 2);
                                                ((PolyFT3Pkt *)cp)->w.uv2 = uv_c;
                                                LWR_OFF(tpage, vm, 2);
                                                ((PolyFT3Pkt *)cp)->w.uv0_clut = clut;
                                                ((PolyFT3Pkt *)cp)->w.uv1_tpage = tpage;
                                                np = cp + 32;
                                                nsh = (unsigned int)np << 8;
                                                SWL_OFF(nsh, cp, 2);
                                                GTE_MFC2(24, area);
                                                GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                                GTE_SWC2(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                                if (area != 0) {
                                                    GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                    ((PolyFT3Pkt *)cp)->w.rgb0 = sh_gt4flag_rgb;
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
                                            if (i == 3) {
                                                c0 = &vp[0]; c1p = &vp[1]; c2p = &vp[2];
                                            } else {
                                                c0 = ((SubVert **)sh_12_poly)[i];
                                                c1p = &vp[i];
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
                                                    ((SubVert **)sh_12_poly)[3] = c0;
                                                    if (can_sub) {
                                                    ft3_sub_push:
                                                        sh_12_poly = (ModelPolyGT4 *)((SubVert **)sh_12_poly + 3);
                                                        vp += 3;
                                                        ctx->sub_idx[depth] = i;
                                                        depth++;
                                                        ((SubVert **)sh_12_poly)[1] = c1p;
                                                        ((SubVert **)sh_12_poly)[2] = c2p;
                                                        goto ft3_sub_top;
                                                    }
                                                } else {
                                                    unsigned char *cp;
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
                                                    thresh = ctx->u184.sub_thresh;
                                                    GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                                    if (area < 0) area = -area;
                                                    thresh = thresh < area;
                                                    thresh &= can_sub;
                                                    ((SubVert **)sh_12_poly)[3] = c0;
                                                    if (thresh != 0) goto ft3_sub_push;
                                                    GTE_SWC2_V(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                                    GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                    {

                                                        unsigned int nsh;
                                                        thresh = 7;
                                                        nsh = (unsigned int)(cp + 32) << 8;
                                                        ((PolyFT3Pkt *)cp)->hdr.len = thresh;
                                                        SWL_OFF(nsh, cp, 2);
                                                        {
                                                            unsigned char *np2;
                                                            np2 = cp + 32;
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
                                    sh_12_poly = (ModelPolyGT4 *)((SubVert **)sh_12_poly - 3);
                                    vp -= 3;
                                    } while (depth >= 0);
                                    {
                                        unsigned int *sot = ctx->clip_ot;
                                        unsigned char *hd = ctx->clip_pkt;
                                        unsigned char *cur = ctx->clip_pkt_out;
                                        unsigned char *tail = ctx->sub_tail;
                                        if (hd != cur) {
                                            unsigned int hsh = (unsigned int)hd << 8;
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
                        ADD_PRIM(ot, tri_pkt);
                        tri_pkt += sizeof(POLY_FT3);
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
        ModelPolyFT4 *poly;
        sh_24 = model->prim_count[5];
        poly = (ModelPolyFT4 *)ctx->poly_ptr;
        if ((unsigned short)sh_24 != 0) {
            ModelVert *v0;
            ModelVert *v1;
            ModelVert *v2;
            quad_pkt = ctx->pkt;
            sh_quad_w0 = poly->vidx;
            sh_quad_verts = ctx->verts;
            v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
            v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
            v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
            if (sh_24 != 0) {
                do {
                int rtps_flag;
                unsigned int cur_w0;
                unsigned int v3_0;
                unsigned int v3_1;
                unsigned int env_flag;
                unsigned int *ot;
                unsigned int *ot_e;
                ModelVert *v3;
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
                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, ctx->u304.clip.v[1].pos.w.xy);
                GTE_SWC2_V(1, ctx->u304.clip.v[1].pos.w.zp);
                GTE_LOAD_V2(v0);
                sh_quad_verts = ctx->verts;
                __asm__ volatile ("" : : : "memory");
                cur_w0 = sh_quad_w0;
                GTE_RTPT();
                sh_25 = poly->nidx0;
                sh_quad_w0 = poly[1].vidx;
                v3 = &sh_quad_verts[sh_25 & 0x1ff];
                v3_0 = v3->w.xy;
                v3_1 = v3->w.zp;
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                quad_flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
                v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_opz = ctx->near_z;
                pass_zmin_shift = ctx->pos_shift;
                GTE_RTPS();
                v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
                if (quad_flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                sh_24--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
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
                    z_mode = sh_25 >> 31;
                    if (c1) continue;
                    pass_opz = sz1 << pass_zmin_shift;
                    if (z_mode != 0) pass_opz = max_z << pass_zmin_shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (quad_flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, ctx->u304.clip.v[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->u304.clip.v[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->u304.clip.v[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->u304.clip.v[0].pos.w.zp);
                        cull = clip_backface_test(ctx) ^ quad_flip;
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
                    ot_e = (unsigned int *)((char *)ot + ot_off_shared);
                }
                GTE_SWC2_V(12, ctx->u304.clip.v[2].sc.sxy);
                if (opz1 < 0) opz1 = -opz1;
                GTE_SWC2_V(13, ctx->u304.clip.v[0].sc.sxy);
                if (opz2 < 0) opz2 = -opz2;
                GTE_SWC2_V(14, ctx->u304.clip.v[3].sc.sxy);
                sh_22_v0_area = (ModelVert *)(opz1 + opz2);
                CHECK_SCREEN_QUAD_NOSWC(ctx, flag);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ot_e, poly, sh_25, flag, sh_24, sh_quad_w0, v0, v1, v2, ft4_restore,
                        sh_22_v0_area = (ModelVert *)1568;,
                        GTE_LWC2(0, ctx->u304.clip.v[3].pos.w.xy);
                        GTE_LWC2(1, ctx->u304.clip.v[3].pos.w.zp);
                        GTE_LWC2(2, ctx->u304.clip.v[2].pos.w.xy);
                        GTE_LWC2(3, ctx->u304.clip.v[2].pos.w.zp););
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
                        SubVert **stk;
                        SubVert *vp;
                        SubVert *c0;
                        SubVert *c1p;
                        SubVert *c2p;
                        SubVert *c3p;
                        int sv1_0 = ctx->u304.clip.v[1].pos.w.xy;
                        int sv1_1 = ctx->u304.clip.v[1].pos.w.zp;
                        ctx->sub_max_d = 5;
                        ctx->poly_ptr = poly;
                        ctx->save_count = sh_24;
                        ctx->save_w0 = sh_quad_w0;
                        ctx->save_v0 = v0;
                        ctx->save_v1 = v1;
                        ctx->save_v2 = v2;
                        ctx->clip_ot = ot_e;
                        ctx->clip_pkt = quad_pkt;
                        ctx->u184.sub_thresh = 2048;
                        ctx->u304.sub_verts[1].pos.w.xy = sv1_0;
                        ctx->u304.sub_verts[1].pos.w.zp = sv1_1;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        ctx->u304.sub_verts[0].tex.uv = r_uv0;
                        ctx->u304.sub_verts[1].tex.uv = r_uv1;
                        ctx->u304.sub_verts[2].tex.uv = r_uv2;
                        SWL_OFF(r_uv2, ctx, 355);
                        GTE_SWC2_V(0, ctx->u304.sub_verts[3].pos.w.xy);
                        GTE_SWC2_V(1, ctx->u304.sub_verts[3].pos.w.zp);
                        GTE_SWC2_V(2, ctx->u304.sub_verts[2].pos.w.xy);
                        GTE_SWC2_V(3, ctx->u304.sub_verts[2].pos.w.zp);
                        GTE_SWC2_V(4, ctx->u304.sub_verts[0].pos.w.xy);
                        GTE_SWC2_V(5, ctx->u304.sub_verts[0].pos.w.zp);

                        {
                            int c;
                            int zmax;
                            int zmin;
                            int j;
                            int n_near;
                            int sw;

                            GTE_LWC2(0, ctx->u304.sub_verts[0].pos.w.xy);
                            GTE_LWC2(1, ctx->u304.sub_verts[0].pos.w.zp);
                            pass_all_and = 0xffff;
                            vp = &ctx->u304.sub_verts[0];
                            GTE_RTPS();
                            sub_vz = (int)0xf7ffffff;
                            zmax = 0;
                            zmin = 0;
                            j = 4;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            opz1 = ctx->scr_h;
                            {
                                unsigned char *hd = ctx->clip_pkt;
                                unsigned int r0 = ctx->clip_rgb;
                                ctx->sub_stack[1] = &ctx->u304.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->u304.sub_verts[2];
                                ctx->sub_stack[0] = vp;
                                ctx->sub_stack[3] = &ctx->u304.sub_verts[3];
                                ctx->sub_tail = hd;
                                ctx->clip_pkt_out = hd;
                                ctx->sub_rgb1 = r0 & (unsigned int)sub_vz;
                            }
                            do {
                                int gflag;
                                int sx;
                                int sy;
                                int cf;

                                GTE_CFC2(31, gflag);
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
                                    SubVert *p1;
                                    SubVert *p2;
                                    SubVert *p0;
                                    SubVert *p3;
                                    int sw;
                                    int sh;
                                    int n_near;
                                    int j;
                                    p1 = stk[1]; p2 = stk[2]; p0 = stk[0]; p3 = stk[3];
                                    { int x1 = p1->pos.sv.vx, x2 = p2->pos.sv.vx, x0 = p0->pos.sv.vx, x3 = p3->pos.sv.vx; vp[2].pos.sv.vx = (x1 + x2) >> 1; vp[4].pos.sv.vx = (x3 + x0) >> 1; vp[1].pos.sv.vx = (x0 + x1) >> 1; vp[3].pos.sv.vx = (x2 + x3) >> 1; vp[0].pos.sv.vx = (x0 + x1 + x2 + x3) >> 2; }
                                    { int y1 = p1->pos.sv.vy, y2 = p2->pos.sv.vy, y0 = p0->pos.sv.vy, y3 = p3->pos.sv.vy; vp[2].pos.sv.vy = (y1 + y2) >> 1; vp[4].pos.sv.vy = (y3 + y0) >> 1; vp[1].pos.sv.vy = (y0 + y1) >> 1; vp[3].pos.sv.vy = (y2 + y3) >> 1; vp[0].pos.sv.vy = (y0 + y1 + y2 + y3) >> 2; }
                                    { int z1 = p1->pos.sv.vz, z2 = p2->pos.sv.vz, z0 = p0->pos.sv.vz, z3 = p3->pos.sv.vz; vp[2].pos.sv.vz = (z1 + z2) >> 1; vp[4].pos.sv.vz = (z3 + z0) >> 1; vp[1].pos.sv.vz = (z0 + z1) >> 1; vp[3].pos.sv.vz = (z2 + z3) >> 1; vp[0].pos.sv.vz = (z0 + z1 + z2 + z3) >> 2; }
                                    GTE_LWC2(0, vp[0].pos.w.xy);
                                    GTE_LWC2(1, vp[0].pos.w.zp);
                                    sw = ctx->scr_w;
                                    sh = ctx->scr_h;
                                    GTE_RTPS();
                                    { int u1 = p1->tex.b.u, u2 = p2->tex.b.u, u0 = p0->tex.b.u, u3 = p3->tex.b.u; vp[2].tex.b.u = (u1 + u2) >> 1; vp[4].tex.b.u = (u3 + u0) >> 1; vp[1].tex.b.u = (u0 + u1) >> 1; vp[3].tex.b.u = (u2 + u3) >> 1; vp[0].tex.b.u = (u0 + u1 + u2 + u3) >> 2; }
                                    { int tv1 = p1->tex.b.v, tv2 = p2->tex.b.v, tv0 = p0->tex.b.v, tv3 = p3->tex.b.v; vp[2].tex.b.v = (tv1 + tv2) >> 1; vp[4].tex.b.v = (tv3 + tv0) >> 1; vp[1].tex.b.v = (tv0 + tv1) >> 1; vp[3].tex.b.v = (tv2 + tv3) >> 1; vp[0].tex.b.v = (tv0 + tv1 + tv2 + tv3) >> 2; }
                                    n_near = ctx->near_z;
                                    j = 5;
                                    do {
                                        int gflag;
                                        int vz;
                                        int sx;
                                        int sy;
                                        int cf;
                                        int bx;
                                        int by;
                                        GTE_CFC2(31, gflag);
                                        GTE_SWC2_V(14, vp->sc.sxy);
                                        GTE_MFC2(11, vz);
                                        GTE_LWC2(0, vp[1].pos.w.xy);
                                        GTE_LWC2(1, vp[1].pos.w.zp);
                                        sx = vp->sc.s.sx;
                                        sy = vp->sc.s.sy;
                                        GTE_RTPS();
                                        j--;
                                        cf = (vz < n_near);
                                        if (sx < 0) cf |= 2;
                                        bx = sw < sx;
                                        cf |= bx << 2;
                                        if (sy < 0) cf |= 8;
                                        by = sh < sy;
                                        cf |= by << 4;
                                        if (gflag < 0) cf |= 0x20;
                                        vp->clip_flags = cf;
                                        vp++;
                                    } while (j != 0);
                                    vp -= 5;
                                }
                                {
                                    unsigned char *cp;
                                    unsigned int clut;
                                    unsigned int tpage;
                                    cp = ctx->clip_pkt_out;
                                    LWL_OFF(clut, ctx, 165);
                                    tpage = ctx->sub_ct.clut_tp;
                                    __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                    pass_ei_near_z = 3;
                                    do {
                                        SubVert *vb;
                                        SubVert *va;
                                        vb = stk[1];
                                        va = stk[0];
                                        tri_pkt = (unsigned char *)(&vp[1]);
                                        if (pass_ei_near_z == 0) vb = stk[-3];
                                        pass_ei_near_z--;
                                        if (((va->clip_flags | vb->clip_flags | ((SubVert *)tri_pkt)->clip_flags) & 0x20) == 0) {
                                            int ft3_words;
                                            unsigned char *np;
                                            unsigned int uv_m, rgb1;
                                            int area;
                                            GTE_LWC2(12, va->sc.sxy);
                                            GTE_LWC2(13, vb->sc.sxy);
                                            GTE_LWC2(14, ((SubVert *)tri_pkt)->sc.sxy);
                                            ft3_words = 7;
                                            np = cp + 32;
                                            GTE_NCLIP();
                                            rgb1 = ctx->sub_rgb1;
                                            LWR_OFF(clut, va, 2);
                                            ((PolyFT3Pkt *)cp)->w.rgb0 = rgb1;
                                            LWR_OFF(tpage, vb, 2);
                                            ((PolyFT3Pkt *)cp)->w.uv0_clut = clut;
                                            LWR_NEW(uv_m, ((SubVert *)tri_pkt), 2);
                                            ((PolyFT3Pkt *)cp)->w.uv1_tpage = tpage;
                                            ((PolyFT3Pkt *)cp)->w.uv2 = uv_m;
                                            GTE_MFC2(24, area);
                                            GTE_SWC2(12, ((PolyFT3Pkt *)cp)->w.sxy0);
                                            GTE_SWC2(13, ((PolyFT3Pkt *)cp)->w.sxy1);
                                            if (area != 0) {
                                                unsigned int nsh;
                                                GTE_SWC2_V(14, ((PolyFT3Pkt *)cp)->w.sxy2);
                                                nsh = (unsigned int)np << 8;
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
                                                unsigned char *cp;
                                                unsigned int clut;
                                                unsigned int tpage;
                                                unsigned int rgb0;
                                                unsigned int quad_sxy;
                                                unsigned char *np;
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
                                                __asm__ volatile ("");
                                                {
                                                    unsigned int nsh;
                                                    rtps_flag = 9;
                                                    np = cp + 40;
                                                    ((PolyFT4Pkt *)cp)->hdr.len = rtps_flag;
                                                    nsh = (unsigned int)np << 8;
                                                    SWL_OFF(nsh, cp, 2);
                                                    thresh = ctx->u184.sub_thresh;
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
                                    unsigned char *hd = ctx->clip_pkt;
                                    unsigned char *cur = ctx->clip_pkt_out;
                                    unsigned char *tail = ctx->sub_tail;
                                    if (hd != cur) {
                                        unsigned int hsh = (unsigned int)hd << 8;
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
                        sh_24 = ctx->save_count;
                        sh_quad_w0 = ctx->save_w0;
                        v0 = ctx->save_v0;
                        v1 = ctx->save_v1;
                        v2 = ctx->save_v2;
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
                        ADD_PRIM(ot_e, quad_pkt);
                        quad_pkt += sizeof(POLY_FT4);
                    }
                }
                } while (poly++, sh_24 != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = quad_pkt;
        }
    }

    /* Loop 7: GT3 */
    sh_24 = model->prim_count[6];
    sh_17_ptr = (ModelPolyF4 *)ctx->poly_ptr;
    if ((unsigned short)sh_24 != 0) {
        unsigned int w0;
        ModelVert *verts;
        ModelVert *v0;
        ModelVert *v1;
        ModelVert *v2;
        w0 = ((ModelPolyGT3 *)sh_17_ptr)->vidx;
        tri_pkt = ctx->pkt;
        verts = ctx->verts;
        v0 = &verts[w0 & 0x1ff];
        v1 = &verts[(w0 >> 9) & 0x1ff];
        v2 = &verts[(w0 >> 18) & 0x1ff];
        if (sh_24 != 0) {
            do {
            unsigned int cur_w0;
            unsigned int env_flag;
            unsigned int *ot;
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
            GTE_LOAD_V012(v2, v1, v0);
            verts = ctx->verts;
            __asm__ volatile ("" : : : "memory");
            cur_w0 = w0;
            GTE_RTPT();
            w0 = ((ModelPolyGT3 *)sh_17_ptr)[1].vidx;
            sh_25 = ((ModelPolyGT3 *)sh_17_ptr)->nidx0;
            v0 = &verts[w0 & 0x1ff];
            v1 = &verts[(w0 >> 9) & 0x1ff];
            v2 = &verts[(w0 >> 18) & 0x1ff];
            __asm__ volatile ("" : : : "memory");
            ot = ctx->ot;
            shift = ctx->pos_shift;
            GTE_CFC2(31, flag);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_ei_near_z = ctx->near_z;
            pass_flip_cull = ctx->flip_cull;
            GTE_NCLIP();
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            sh_24--;
            if (c2) max_z = sz3;
            GTE_MFC2(24, pass_opz);
            if (pass_flip_cull != 0) pass_opz = -pass_opz;
            {
                int z_mode;
                c1 = max_z < pass_ei_near_z;
                z_mode = sh_25 >> 31;
                if (c1) continue;
                zval = sz1 << shift;
                if (z_mode != 0) zval = max_z << shift;
            }
            max_z = pass_opz & (int)cur_w0;
            if (flag < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    SAVE_V012_CLIP(ctx);
                    max_z = clip_backface_test(ctx) ^ pass_flip_cull;
                }
            }
            if (max_z < 0) continue;
            zval >>= 13;
            env_flag = ctx->env_mask;
            c1 = zval < 4096;
            env_flag &= cur_w0;
            if (!c1) zval = 4095;
            ot = &ot[zval];
            CHECK_SCREEN_TRI(zval, ctx, flag);
            if (env_flag != 0) {
                ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ot, ((ModelPolyGT3 *)sh_17_ptr), sh_25, flag, sh_24, w0, gt3_restore, ;, ;);
            }
            GTE_LWC2(6, ((ModelPolyGT3 *)sh_17_ptr)->rgb0);
            GTE_LWC2(20, ((ModelPolyGT3 *)sh_17_ptr)->rgb1);
            GTE_LWC2(21, ((ModelPolyGT3 *)sh_17_ptr)->rgb2);
            uv0 = ((ModelPolyGT3 *)sh_17_ptr)->uv0_clut + ctx->uv_clut_base;
            uv1 = ((ModelPolyGT3 *)sh_17_ptr)->uv1_tpage;
            uv2 = ((ModelPolyGT3 *)sh_17_ptr)->uv2;
            if (flag < 0) {
                ctx->save_count = sh_24;
                ctx->save_w0 = w0;
                ctx->clip_ot = ot;
                ctx->clip_pkt = tri_pkt;
                ctx->u184.clip_nverts = 3;
                SAVE_V012_CLIP(ctx);
                ctx->sub_ct.clut_tp = uv1;
                SWL_OFF(uv0, ctx, 165);
                ctx->u304.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                ctx->u304.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                ctx->u304.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                ctx->u304.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                ctx->u304.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                ctx->u304.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                GTE_SWC2_V(6, ctx->clip_rgb);
                GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                clip_poly_gt(ctx);
                tri_pkt = ctx->clip_pkt_out;
                sh_24 = ctx->save_count;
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
                ADD_PRIM(ot, tri_pkt);
                tri_pkt += sizeof(POLY_GT3);
            }
            } while (sh_17_ptr = (ModelPolyF4 *)((ModelPolyGT3 *)sh_17_ptr + 1), sh_24 != 0);
        }
        model = ctx->model;
        ctx->poly_ptr = sh_17_ptr;
        ctx->pkt = tri_pkt;
    }

    /* Loop 8: GT4 */
    sh_24 = model->prim_count[7];
    sh_12_poly = (ModelPolyGT4 *)ctx->poly_ptr;
    if ((unsigned short)sh_24 != 0) {
        ModelVert *v0;
        ModelVert *v1;
        ModelVert *v2;
        quad_pkt = ctx->pkt;
        sh_quad_w0 = sh_12_poly->vidx;
        sh_quad_verts = ctx->verts;
        v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
        v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
        v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
        if (sh_24 != 0) {
            do {
            unsigned int cur_w0;
            unsigned int v3_0;
            unsigned int v3_1;
            unsigned int env_flag;
            unsigned int *ot;
            unsigned int *ot_e;
            ModelVert *v3;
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

            GTE_LOAD_V0(v1);
            GTE_LOAD_V1(v2);
            GTE_SWC2_V(0, ctx->u304.clip.v[1].pos.w.xy);
            GTE_SWC2_V(1, ctx->u304.clip.v[1].pos.w.zp);
            GTE_LOAD_V2(v0);
            sh_quad_verts = ctx->verts;
            __asm__ volatile ("" : : : "memory");
            cur_w0 = sh_quad_w0;
            GTE_RTPT();
            sh_25 = sh_12_poly->nidx0;
            sh_quad_w0 = sh_12_poly[1].vidx;
            v3 = &sh_quad_verts[sh_25 & 0x1ff];
            v3_0 = v3->w.xy;
            v3_1 = v3->w.zp;
            GTE_SWC2_V(12, ctx->saved_quad_sxy);
            GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
            GTE_CFC2(31, sh_gt4flag_rgb);
            pass_flip_cull = ctx->flip_cull;
            ot = ctx->ot;
            GTE_NCLIP();
            v0 = &sh_quad_verts[sh_quad_w0 & 0x1ff];
            v1 = &sh_quad_verts[(sh_quad_w0 >> 9) & 0x1ff];
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_0)); __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_1));
            GTE_MFC2(24, opz1);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            near_opz = ctx->near_z;
            sh_10_ti_shift = ctx->pos_shift;
            GTE_RTPS();
            v2 = &sh_quad_verts[(sh_quad_w0 >> 18) & 0x1ff];
            if (pass_flip_cull == 0) opz1 = -opz1;
            max_z = sz1;
            c1 = sz2 < max_z; c2 = max_z < sz2;
            if (c1) sz1 = sz2;
            if (c2) max_z = sz2;
            c1 = sz3 < sz1; c2 = max_z < sz3;
            if (c1) sz1 = sz3;
            sh_24--;
            if (c2) max_z = sz3;
            GTE_CFC2(31, rtps_flag);
            GTE_MFC2(19, sz4);
            sh_gt4flag_rgb |= rtps_flag;
            c1 = max_z < sz4;
            GTE_NCLIP();
            {
                int c4;
                int z_mode;
                c4 = sz4 < sz1;
                if (c1) max_z = sz4;
                if (c4) sz1 = sz4;
                c1 = max_z < near_opz;
                z_mode = sh_25 >> 31;
                if (c1) continue;
                zval = sz1 << sh_10_ti_shift;
                if (z_mode != 0) zval = max_z << sh_10_ti_shift;
            }
            GTE_MFC2(24, near_opz);
            max_z = (int)cur_w0 & opz1;
            if (pass_flip_cull != 0) near_opz = -near_opz;
            max_z &= near_opz;
            if (sh_gt4flag_rgb < 0) {
                max_z = 0;
                if ((int)cur_w0 < 0) {
                    GTE_SWC2_V(2, ctx->u304.clip.v[2].pos.w.xy);
                    GTE_SWC2_V(3, ctx->u304.clip.v[2].pos.w.zp);
                    GTE_SWC2_V(4, ctx->u304.clip.v[0].pos.w.xy);
                    GTE_SWC2_V(5, ctx->u304.clip.v[0].pos.w.zp);
                    max_z = clip_backface_test(ctx) ^ pass_flip_cull;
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
                ot_e = (unsigned int *)((char *)ot + ot_off_shared);
            }
            CHECK_SCREEN_QUAD(ctx, sh_gt4flag_rgb);
            if (env_flag != 0) {
                ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ot_e, sh_12_poly, sh_25, sh_gt4flag_rgb, sh_24, sh_quad_w0, v0, v1, v2, gt4_restore, ;, ;);
            }
            GTE_LWC2(6, sh_12_poly->rgb0);
            GTE_LWC2(20, sh_12_poly->rgb1);
            GTE_LWC2(21, sh_12_poly->rgb2);
            GTE_LWC2(22, sh_12_poly->rgb3);
            {
                unsigned int r_uv0;
                unsigned int r_base;
                unsigned int r_uv2;
                unsigned int r_uv1;
                r_uv0 = sh_12_poly->uv0_clut;
                r_base = ctx->uv_clut_base;
                r_uv2 = sh_12_poly->uv2_uv3;
                r_uv1 = sh_12_poly->uv1_tpage;
                r_uv0 += r_base;
                if (sh_gt4flag_rgb < 0) {
                    unsigned int clip_uv;
                    ctx->poly_ptr = sh_12_poly;
                    ctx->save_count = sh_24;
                    ctx->save_w0 = sh_quad_w0;
                    ctx->save_v0 = v0;
                    ctx->save_v1 = v1;
                    ctx->save_v2 = v2;
                    ctx->clip_ot = ot_e;
                    ctx->clip_pkt = quad_pkt;
                    ctx->u184.clip_nverts = 4;
                    ctx->sub_ct.clut_tp = r_uv1;
                    SWL_OFF(r_uv0, ctx, 165);
                    c2 = r_uv2 << 7;
                    pass_cull_area = r_uv2 >> 1;
                    r_uv2 >>= 16;
                    clip_uv = ((r_uv0 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[0].u = clip_uv;
                    clip_uv = ((r_uv0 >> 1) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[0].v = clip_uv;
                    clip_uv = ((r_uv1 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[1].u = clip_uv;
                    clip_uv = ((r_uv1 >> 1) & 0x7f80) | 0x40;
                    c2 = (c2 & 0x7f80) | 0x40;
                    pass_cull_area = (pass_cull_area & 0x7f80) | 0x40;
                    ctx->u304.clip.v[1].v = clip_uv;
                    clip_uv = ((r_uv2 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[3].u = clip_uv;
                    clip_uv = ((r_uv2 >> 1) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[2].u = c2;
                    ctx->u304.clip.v[2].v = pass_cull_area;
                    ctx->u304.clip.v[3].v = clip_uv;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    GTE_SWC2_V(22, ctx->u304.clip.v[3].rgb);
                    clip_poly_gt(ctx);
                    quad_pkt = ctx->clip_pkt_out;
                    sh_12_poly = (ModelPolyGT4 *)ctx->poly_ptr;
                    sh_24 = ctx->save_count;
                    sh_quad_w0 = ctx->save_w0;
                    v0 = ctx->save_v0;
                    v1 = ctx->save_v1;
                    v2 = ctx->save_v2;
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
                    ADD_PRIM(ot_e, quad_pkt);
                    quad_pkt += sizeof(POLY_GT4);
                }
            }
            } while (sh_12_poly++, sh_24 != 0);
        }
        ctx->poly_ptr = sh_12_poly;
        ctx->pkt = quad_pkt;
    }
}
