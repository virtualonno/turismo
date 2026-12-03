#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "camera_view.h"
#include "gt_render.h"
#include "gt_mesh_render.h"

typedef struct {
    SVECTOR *verts;                  /* 0 */
    void *polys;                     /* 4 */
    int before_counts_padding[10];   /* 8..47 */
    unsigned short n_f3;             /* 48 */
    unsigned short n_f4;             /* 50 */
    unsigned short n_g3;             /* 52 */
    unsigned short n_g4;             /* 54 */
    unsigned short n_ft3;            /* 56 */
    unsigned short n_ft4;            /* 58 */
    unsigned short n_gt3;            /* 60 */
    unsigned short n_gt4;            /* 62 */
    unsigned short n_billboards;     /* 64 */
    unsigned short n_flares;         /* 66 */
} CourseMesh;

typedef struct {
    char before_lod_padding[148];    /* 0..147 */
    CourseMesh *lod_mesh;            /* 148 */
    char after_lod_padding[12];      /* 152..163 */
    CourseMesh main_mesh;            /* 164.. */
} CourseBlock;

typedef struct {
    unsigned short area_thresh;      /* 0 */
    unsigned short after_thresh_padding;
    unsigned int hi[3];              /* 4, 8, 12 */
    unsigned int lo[3];              /* 16, 20, 24 */
    unsigned int pad1c;              /* 28 */
} CourseTexEntry;

typedef struct {
    unsigned int hdr;                /* 0: v0[0..8], v1[9..17], v2[18..26], ot_bias[27..28], flags */
    unsigned int w1;                 /* 4: tex index / nofog(bit 27) */
    unsigned int rgb;                /* 8 */
} CoursePolyF3;

typedef struct {
    unsigned int hdr;                /* 0: v0, v1, v2, ot_bias, flags */
    unsigned int w1;                 /* 4: v3[0..8], tex index, nofog(bit 27) */
    unsigned int rgb;                /* 8 */
} CoursePolyF4;

typedef struct {
    unsigned int hdr;                /* 0 */
    unsigned int w1;                 /* 4 */
    unsigned int rgb0;               /* 8 */
    unsigned int rgb1;               /* 12 */
    unsigned int rgb2;               /* 16 */
} CoursePolyG3;

typedef struct {
    unsigned int hdr;                /* 0 */
    unsigned int w1;                 /* 4 */
    unsigned int rgb0;               /* 8 */
    unsigned int rgb1;               /* 12 */
    unsigned int rgb2;               /* 16 */
    unsigned int rgb3;               /* 20 */
} CoursePolyG4;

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
        unsigned char next[3];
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
        unsigned char next[3];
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
} PktFT4;

typedef union {
    POLY_GT3 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned int uv0_clut;
        unsigned int rgb1;
        unsigned int xy1;
        unsigned int uv1_tpage;
        unsigned int rgb2;
        unsigned int xy2;
        unsigned int uv2_pad;
    } w;
} PktGT3;

typedef union {
    POLY_GT4 p;
    struct {
        unsigned int tag;
        unsigned int rgb0;
        unsigned int xy0;
        unsigned int uv0_clut;
        unsigned int rgb1;
        unsigned int xy1;
        unsigned int uv1_tpage;
        unsigned int rgb2;
        unsigned int xy2;
        unsigned int uv2_pad;
        unsigned int rgb3;
        unsigned int xy3;
        unsigned int uv3_pad;
    } w;
} PktGT4;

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
} ClipVert;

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
} SubdivVert;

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
    } u184;                          /* 184 */
    unsigned short subdiv_max_depth; /* 188 */
    short padbe[3];                  /* 190..195 */
    signed char subdiv_idx[8];       /* 196..203 */
    SubdivVert *subdiv_stk[25];      /* 204..303 */
    union {
        SubdivVert subdiv_v[38];     /* 304..911 */
        struct {
            char pad[20];            /* 304..323 */
            ClipVert v[4];           /* 324..451 */
        } clip;
    } scratch;                       /* 304..911 */
    int after_subdiv_padding[3];     /* 912..923 */
    int flip_cull;                   /* 924 */
    CourseBlock *obj;                /* 928 */
    CourseMesh *mesh;                /* 932 */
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
} CourseRenderCtx;

void setup_course_block_matrix(CourseRenderCtx *ctx, CourseBlock *obj);
int clip_poly_flat(void *ctx);
int clip_poly_g(void *ctx);
int clip_poly_gt(void *ctx);
void *draw_course_billboards(CourseRenderCtx *ctx, void *poly_ptr, int count);
int draw_course_light_flares(CourseRenderCtx *ctx, void *poly_ptr, int count);

/* Local COP2 hardware helpers (static inline avoids duplicated macro bodies
 * across translation units while preserving exact noreorder hazard pairings). */
static __inline__ int course_clip_read_flag(void)
{
    int flg;
    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
    return flg;
}

static __inline__ void course_clip_set_ir0(int dp)
{
    __asm__ volatile ("mtc2 %0, $8" : : "r"(dp));
}

static __inline__ void course_clip_set_rgb012(unsigned int c1, unsigned int c2, unsigned int c3)
{
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $20\n\t.set reorder" : : "r"(c1));
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $21\n\t.set reorder" : : "r"(c2));
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $22\n\t.set reorder" : : "r"(c3));
}

static __inline__ void course_clip_ld_rgb_dp(const CoursePolyF3 *p_rec, int dp)
{
    __asm__ volatile (
        ".set noreorder\n\t"
        "lwc2 $6, 8(%0)\n\t"
        "mtc2 %1, $8\n\t"
        ".set reorder"
        : : "r"(p_rec), "r"(dp));
}

#define COURSE_CLIP_LD_G3_RGB_DP(p_rec, c0, dp) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $21, %0\n\t" \
    "lwc2 $22, %1\n\t" \
    "mtc2 %2, $6\n\t" \
    "mtc2 %2, $20\n\t" \
    "mtc2 %3, $8\n\t" \
    ".set reorder" \
    : : "m"((p_rec)->rgb1), "m"((p_rec)->rgb2), "r"(c0), "r"(dp))

#define COURSE_CLIP_MT_V0_READ_OPZ(v3_xy, v3_z, opz) { \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(v3_xy)); \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(v3_z)); \
    __asm__ volatile (".set noreorder\n\tmfc2 %0, $24\n\t.set reorder" : "=r"(opz)); \
}

#define COURSE_CLIP_LD_RGB_READ_FLG_SZ3(p_rec, flg, sz3) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, 8(%2)\n\t" \
    "cfc2 %0, $31\n\t" \
    "mfc2 %1, $19\n\t" \
    ".set reorder" \
    : "=r"(flg), "=r"(sz3) : "r"(p_rec))

static __inline__ void course_clip_store_v012_pos(GtVec3Word *sv0, GtVec3Word *sv1, GtVec3Word *sv2)
{
    __asm__ volatile (
        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
        "swc2 $4, %4\n\tswc2 $5, %5"
        : "=m"(sv0->w.xy), "=m"(sv0->w.zp),
          "=m"(sv1->w.xy), "=m"(sv1->w.zp),
          "=m"(sv2->w.xy), "=m"(sv2->w.zp));
}

#define COURSE_CLIP_STORE_V12_POS(sv1, sv2) __asm__ volatile ( \
    "swc2 $2, %0\n\tswc2 $3, %1\n\t" \
    "swc2 $4, %2\n\tswc2 $5, %3" \
    : "=m"((sv1).w.xy), "=m"((sv1).w.zp), \
      "=m"((sv2).w.xy), "=m"((sv2).w.zp))

#define COURSE_CLIP_LOAD_SUBDIV_POS(sv) __asm__ volatile ( \
    "lwc2 $0, %0\n\tlwc2 $1, %1" \
    : : "m"((sv).w.xy), "m"((sv).w.zp))

#define COURSE_CLIP_LOAD_SXY012(s0, s1, s2) __asm__ volatile ( \
    "lwc2 $12, %0\n\tlwc2 $13, %1\n\tlwc2 $14, %2" \
    : : "m"(s0), "m"(s1), "m"(s2))

/* Course mesh headers pack 9-bit vertex indices at byte stride 8 (shifted >>6 / >>15 & 0xff8). */
#define COURSE_CLIP_VERT_AT_OFF(verts, off) ((SVECTOR *)((unsigned char *)(verts) + (off)))

#define COURSE_CLIP_OT_LINK_CHAIN(sc) { \
    void *_ot = (sc)->clip_ot; \
    void *_p0 = (sc)->clip_pkt; \
    void *_p_end = (sc)->clip_pkt_out; \
    void *_p_last = (sc)->subdiv_last; \
    if (_p0 != _p_end) { \
        unsigned int _ot_next; \
        unsigned int _sh = (unsigned int)_p0 << 8; \
        LWL_OFF(_ot_next, _ot, 2); \
        SWL_OFF(_sh, _ot, 2); \
        SWL_OFF(_ot_next, _p_last, 2); \
    } \
}

#define CLIP_BACKFACE_TEST(ctx, va, vb, vc, out) { \
    int cx = (ctx)->obj_cam.vx; \
    int cy = (ctx)->obj_cam.vy; \
    int cz = (ctx)->obj_cam.vz; \
    int r0, r1, r2; \
    int n1, n2, n3; \
     \
    { \
        int ax = (va)->vx; \
        int ay = (va)->vy; \
        int az, b0, t, b2; \
        int c0, c2; \
        ax -= cx; \
        __asm__ volatile ("ctc2 %0, $0" : : "r"(ax)); \
        ay -= cy; \
        az = (va)->vz; \
        __asm__ volatile ("ctc2 %0, $2" : : "r"(ay)); \
        b0 = (vc)->vx; \
        az -= cz; \
        __asm__ volatile ("ctc2 %0, $4" : : "r"(az)); \
        b0 -= cx; \
        t = (vc)->vy; \
        __asm__ volatile ("mtc2 %0, $9" : : "r"(b0)); \
        b2 = (vc)->vz; \
        t -= cy; \
        __asm__ volatile ("mtc2 %0, $10" : : "r"(t)); \
        b2 -= cz; \
        __asm__ volatile ("mtc2 %0, $11" : : "r"(b2)); \
        c0 = (vb)->vx; \
        t = (vb)->vy; \
        GTE_OP0(); \
        c2 = (vb)->vz; \
        c0 -= cx; \
        t -= cy; \
        c2 -= cz; \
        __asm__ volatile ( \
            ".set noreorder\n\t" \
            "mfc2 %0, $25\n\t" \
            "mfc2 %1, $26\n\t" \
            "mfc2 %2, $27\n\t" \
            ".set reorder" \
            : "=r"(cx), "=r"(cy), "=r"(cz)); \
        __asm__ volatile ( \
            ".set noreorder\n\t" \
            "mtc2 %0, $9\n\t" \
            "mtc2 %1, $10\n\t" \
            "mtc2 %2, $11\n\t" \
            ".set reorder" \
            : : "r"(c0), "r"(t), "r"(c2)); \
    } \
    __asm__ volatile ("ctc2 %0, $16" : : "r"((cx & 0xfff) | ((cy & 0xfff) << 16))); \
    cx >>= 12; \
    cy >>= 12; \
    __asm__ volatile ("ctc2 %0, $17" : : "r"((cz & 0xfff) | ((cx & 0xfff) << 16))); \
    cz >>= 12; \
    cx >>= 12; \
    __asm__ volatile ("ctc2 %0, $18" : : "r"((cy & 0xfff) | ((cz & 0xfff) << 16))); \
    cy >>= 12; \
    cz >>= 12; \
    __asm__ volatile ("ctc2 %0, $19" : : "r"((cx & 0xffff) | (cy << 16))); \
    __asm__ volatile ("ctc2 %0, $20" : : "r"(cz)); \
    r0 = *(volatile int *)&(ctx)->mv_mat.w[0]; \
    r1 = *(volatile int *)&(ctx)->mv_mat.w[2]; \
    GTE_LCIR_SF0(); \
    r2 = (ctx)->mv_mat.w[4]; \
    __asm__ volatile ("ctc2 %0, $0" : : "r"(r0)); \
    __asm__ volatile ("ctc2 %0, $2" : : "r"(r1)); \
    __asm__ volatile ( \
        ".set noreorder\n\t" \
        "ctc2 %3, $4\n\t" \
        "mfc2 %0, $25\n\t" \
        "mfc2 %1, $26\n\t" \
        "mfc2 %2, $27\n\t" \
        ".set reorder" \
        : "=r"(n1), "=r"(n2), "=r"(n3) : "r"(r2)); \
    n1 >>= 12; \
    n2 += n1; \
    n2 >>= 12; \
    n3 += n2; \
    (out) = n3; \
    if ((ctx)->flip_cull != 0) { \
        (out) = -(out); \
    } \
}

#define BBOX3_CHECK_CORE(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject, on_span_y) { \
    int minv, x1, c2, x2; \
    int lim, span, cap; \
    { int c1, maxv; \
      minv = (sx0); x1 = (sx1); x2 = (sx2); maxv = minv; \
      c1 = x1 < minv; c2 = minv < x1; \
      if (c1) minv = x1; if (c2) maxv = x1; \
      c1 = x2 < minv; c2 = maxv < x2; \
      if (c1) minv = x2; cap = 1023; if (c2) maxv = x2; \
      lim = ctx->scr_w; span = maxv - minv; \
      if (maxv <= 0 || minv >= lim) on_reject; \
      flg |= (cap - span); } \
    { int c1, maxv; \
      minv = (sy0); x1 = (sy1); x2 = (sy2); maxv = minv; \
      c1 = x1 < minv; c2 = minv < x1; \
      if (c1) minv = x1; if (c2) maxv = x1; \
      c1 = x2 < minv; c2 = maxv < x2; \
      if (c1) minv = x2; cap = 511; if (c2) maxv = x2; \
      lim = ctx->scr_h; span = maxv - minv; \
      if (maxv <= 0 || minv >= lim) on_reject; \
      on_span_y; } \
}

#define BBOX3_CHECK(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) \
    BBOX3_CHECK_CORE(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject, (flg) |= (cap - span))

#define BBOX4_CHECK_CORE(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject, on_span_y) { \
    { \
        int minv, x1, c1, x2, maxv, c2; \
        int lim, span, cap; \
        minv = (sx0); x1 = (sx1); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; x2 = (sx2); if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; x1 = (sx3); if (c2) maxv = x2; \
        c1 = x1 < minv; c2 = maxv < x1; \
        if (c1) minv = x1; cap = 1023; if (c2) maxv = x1; \
        lim = ctx->scr_w; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        flg |= (cap - span); \
    } \
    { \
        int minv, x1, c1, x2, maxv, c2; \
        int lim, span, cap; \
        minv = (sy0); x1 = (sy1); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; x2 = (sy2); if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; x1 = (sy3); if (c2) maxv = x2; \
        c1 = x1 < minv; c2 = maxv < x1; \
        if (c1) minv = x1; cap = 511; if (c2) maxv = x1; \
        lim = ctx->scr_h; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        on_span_y; \
    } \
}

#define BBOX4_CHECK(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) \
    BBOX4_CHECK_CORE(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject, (flg) |= (cap - span))

void draw_course_block_clipped(CourseRenderCtx *ctx, CourseBlock *obj, int lod)
{
    int pass_shift_s;
    unsigned int pass_subdiv_or_hdr;
    int pass_gt4_flg;
    int pass_and_flags;
    int pass_md;
    void *pass_ot;
    int pass_count_g4_ft4;
    unsigned int pass_nofog;
    int pass_shift;
    void *pass_v1;
    int pass_flg;
    unsigned int pass_hdr;
    unsigned int pass_cur_hdr;
    unsigned int pass_hdr_nofog;
    int pass_count_flg;
    unsigned short *fog_lut_shared;
    int pool_flags_shared;
    int sy_shared;
    int sx_shared;
    unsigned int hdr_shared;
    SVECTOR *verts_shared_p;
    SVECTOR *verts_shared;
    int pass_flg_near_z;
    SVECTOR *pass_v1_v2;
    unsigned int pass_ft4_hdr_ot_bias;
    int pass_subdiv_scr_h_clut;
    int pass_ft3_flg_tpage;
    int pass_subdiv_flg_i;
    int pass_ft4_nz_scr_h;
    int pass_scr_w_gt3_flg;
    unsigned int pass_24_u;
    unsigned int *pass_ot_22;
    SVECTOR *pass_v_25;
    unsigned int pass_w1_17;
    void *pass_19_f3_ft4;
    int pass_shift_21;
    int pass_near_z_6;
    int pass_opz_first;
    pass_w1_17 = (unsigned int)(&obj->main_mesh);
    if (lod != 0) {
        pass_w1_17 = (unsigned int)(obj->lod_mesh);
    }
    ctx->obj = obj;
    ctx->verts = ((CourseMesh *)pass_w1_17)->verts;
    setup_course_block_matrix(ctx, obj);
    { void *p0 = ((CourseMesh *)pass_w1_17)->polys; ctx->poly_ptr = p0; }

    /* 1. POLY_F3 */
    {
        CoursePolyF3 *poly = (CoursePolyF3 *)ctx->poly_ptr;
        pass_count_flg = ((CourseMesh *)pass_w1_17)->n_f3;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)pass_count_flg != 0) {
            POLY_F3 *pkt = (POLY_F3 *)ctx->pkt;
            unsigned int hdr = poly->hdr;
            SVECTOR *verts = ctx->verts;
            unsigned int idx;
            SVECTOR *v1;
            idx = (hdr & 0x1ff) << 3; pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 15) & 0xff8; pass_w1_17 = (unsigned int)(COURSE_CLIP_VERT_AT_OFF(verts, idx));
            for (; pass_count_flg != 0; poly++) {
                    int near_z; int sz1, sz2, sz3, opz, cull, cmp;
                    unsigned int w1;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v1, (SVECTOR *)pass_24_u, (SVECTOR *)pass_w1_17);
                    pass_count_flg--;
                    pass_cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = poly[1].hdr;
                    w1 = poly->w1;
                    idx = (hdr & 0x1ff) << 3;
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts = ctx->verts;
                    near_z = ctx->near_z;
                    __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                    pass_shift_21 = ctx->pos_shift;
                    pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 6) & 0xff8;
                    v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 15) & 0xff8;
                    pass_w1_17 = (unsigned int)(COURSE_CLIP_VERT_AT_OFF(verts, idx));
                    pass_flg_near_z = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_19_f3_ft4 = ctx->ot;
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    pass_shift = pass_cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    pass_shift &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= near_z) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)pass_cur_hdr;
                        if (pass_flg_near_z < 0) {
                            cull = 0;
                            if ((int)pass_cur_hdr < 0) {
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            sz1 >>= pass_shift_21;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            pass_shift += sz1;
                            GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.clip.v[2].scr.sxy);
                            course_clip_ld_rgb_dp(poly, fog);
                            ot_e = (unsigned int *)pass_19_f3_ft4 + pass_shift;
                            GTE_DPCS();
                            BBOX3_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy,
                                        pass_flg_near_z, continue);
                            if (pass_flg_near_z < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_count_flg;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = (SVECTOR *)pass_24_u;
                                ctx->save_v1 = v1;
                                ctx->save_v2 = (SVECTOR *)pass_w1_17;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.clip_nverts = 3;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                clip_poly_flat(ctx);
                                pkt = (POLY_F3 *)ctx->clip_pkt_out;
                                poly = (CoursePolyF3 *)ctx->poly_ptr;
                                pass_count_flg = ctx->save_count;
                                hdr = ctx->save_hdr;
                                pass_24_u = (unsigned int)ctx->save_v0;
                                v1 = ctx->save_v1;
                                pass_w1_17 = (unsigned int)(ctx->save_v2);
                            } else {
                                pkt->tag = 0x04000000;
                                GTE_SWC2_V(22, pkt->r0);
                                GTE_SWC2_V(12, pkt->x1);
                                GTE_SWC2_V(13, pkt->x0);
                                GTE_SWC2_V(14, pkt->x2);
                                ADD_PRIM(ot_e, pkt);
                                pkt++;
                            }
                        }
                    }
            }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 2. POLY_F4 */
    pass_v_25 = (SVECTOR *)(int)((CourseMesh *)pass_w1_17)->n_f4;
    pass_24_u = (unsigned int)ctx->poly_ptr;
    ctx->mesh = (CourseMesh *)pass_w1_17;
    if ((unsigned short)(int)pass_v_25 != 0) {
        POLY_F4 *pkt = (POLY_F4 *)ctx->pkt;
        unsigned int idx;
        SVECTOR *v0;
        SVECTOR *v1;
        pass_hdr = ((CoursePolyF4 *)pass_24_u)->hdr;
        verts_shared_p = ctx->verts;
        idx = (pass_hdr & 0x1ff) << 3; v0 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
        idx = (pass_hdr >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
        idx = (pass_hdr >> 15) & 0xff8; pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
        if ((int)pass_v_25 != 0) {
            do {
                int rtps_flag, sz2, sz4, opz1, opz2, cull, cmp;
                int sz1;
                int sz3;
                int ot_bias;
                unsigned int cur_hdr;
                unsigned int v3_w0;
                unsigned int v3_w1;
                unsigned int *ot;
                unsigned int *ot_e;
                GTE_LWC2_V3_SAVE0_POS(v1, pass_v1_v2, v0, ctx->scratch.clip.v[1].pos);
                verts_shared_p = ctx->verts;
                __asm__ volatile ("" : "=r"(verts_shared_p) : "0"(verts_shared_p));
                cur_hdr = pass_hdr;
                GTE_RTPT();
                pass_w1_17 = ((CoursePolyF4 *)pass_24_u)->w1;
                pass_hdr = ((CoursePolyF4 *)pass_24_u)[1].hdr;
                {
                    unsigned int *v3 = (unsigned int *)&verts_shared_p[pass_w1_17 & 0x1ff];
                    v3_w0 = v3[0];
                    v3_w1 = v3[1];
                }
                GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                GTE_SWC2_V(12, pkt->x1);
                pass_flg = course_clip_read_flag();
                pass_flg_near_z = ctx->near_z;
                __asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));
                pass_v_25 = (SVECTOR *)((int)pass_v_25 - 1);
                GTE_NCLIP();
                idx = (pass_hdr & 0x1ff) << 3; v0 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
                idx = (pass_hdr >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
                COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_shift = ctx->pos_shift;
                fog_lut_shared = ctx->fog_lut;
                GTE_RTPS();
                cmp = sz1 < sz2;
                ot_bias = cur_hdr >> 23;
                if (cmp) sz1 = sz2;
                cmp = sz1 < sz3;
                ot_bias &= 0x30;
                if (cmp) sz1 = sz3;
                idx = (pass_hdr >> 15) & 0xff8; pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
                COURSE_CLIP_LD_RGB_READ_FLG_SZ3(((CoursePolyF4 *)pass_24_u), rtps_flag, sz4);
                pass_flg |= rtps_flag;
                cmp = sz1 < sz4;
                GTE_NCLIP();
                opz1 = -opz1;
                if (cmp) sz1 = sz4;
                { int _lt = sz1 < pass_flg_near_z; if (!_lt) {
                    pass_hdr_nofog = 0x08000000;
                    sz1 >>= pass_shift;
                    cull = (int)cur_hdr & opz1;
                    ot = ctx->ot;
                    GTE_MFC2(24, opz2);
                    cull &= opz2;
                    if (pass_flg < 0) {
                        cull = 0;
                        if ((int)cur_hdr < 0) {
                            COURSE_CLIP_STORE_V12_POS(ctx->scratch.clip.v[2].pos, ctx->scratch.clip.v[0].pos);
                            CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                        }
                    }
                    if (cull >= 0) {
                        int fog;
                        pass_hdr_nofog &= pass_w1_17;
                        if (sz1 >= 4096) sz1 = 4095;
                        fog = 0;
                        if (pass_hdr_nofog == 0) {
                            fog = fog_lut_shared[sz1];
                        }
                        ot_bias += sz1;
                        GTE_SWC2_V(12, ctx->scratch.clip.v[2].scr.sxy);
                        GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                        GTE_SWC2_V(14, ctx->scratch.clip.v[3].scr.sxy);
                        course_clip_set_ir0(fog);
                        ot_e = ot + ot_bias;
                        GTE_DPCS();
                        BBOX4_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx, ctx->scratch.clip.v[3].scr.c.sx,
                                    ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy, ctx->scratch.clip.v[3].scr.c.sy,
                                    pass_flg, continue);
                        if (pass_flg < 0) {
                            ctx->poly_ptr = (void *)pass_24_u;
                            ctx->save_count = (int)pass_v_25;
                            ctx->save_hdr = pass_hdr;
                            ctx->save_v0 = v0;
                            ctx->save_v1 = v1;
                            ctx->save_v2 = pass_v1_v2;
                            ctx->clip_ot = ot_e;
                            ctx->clip_pkt = pkt;
                            ctx->u184.clip_nverts = 4;
                            GTE_SWC2_V(22, ctx->clip_rgb);
                            course_clip_store_v012_pos(&ctx->scratch.clip.v[3].pos, &ctx->scratch.clip.v[2].pos, &ctx->scratch.clip.v[0].pos);
                            clip_poly_flat(ctx);
                            pkt = (POLY_F4 *)ctx->clip_pkt_out;
                            pass_24_u = (unsigned int)ctx->poly_ptr;
                            pass_v_25 = (SVECTOR *)ctx->save_count;
                            pass_hdr = ctx->save_hdr;
                            v0 = ctx->save_v0;
                            v1 = ctx->save_v1;
                            pass_v1_v2 = ctx->save_v2;
                        } else {
                            pkt->tag = 0x05000000;
                            GTE_SWC2_V(22, pkt->r0);
                            GTE_SWC2_V(12, pkt->x3);
                            GTE_SWC2_V(13, pkt->x0);
                            GTE_SWC2_V(14, pkt->x2);
                            ADD_PRIM(ot_e, pkt);
                            pkt++;
                        }
                    }
                }
                }
                  } while (pass_24_u = (unsigned int)((CoursePolyF4 *)pass_24_u + 1), (int)pass_v_25 != 0);       }
        pass_w1_17 = (unsigned int)(ctx->mesh);
        ctx->poly_ptr = (void *)pass_24_u;
        ctx->pkt = pkt;
    }

    /* 3. POLY_G3 */
    {
        CoursePolyG3 *poly;
        pass_count_flg = ((CourseMesh *)pass_w1_17)->n_g3;
        poly = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)pass_count_flg != 0) {
            POLY_G3 *pkt = (POLY_G3 *)ctx->pkt;
            unsigned int idx;
            SVECTOR *v1;
            pass_hdr = poly->hdr;
            verts_shared = ctx->verts;
            idx = (pass_hdr & 0x1ff) << 3; pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (pass_hdr >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (pass_hdr >> 15) & 0xff8; pass_w1_17 = (unsigned int)(COURSE_CLIP_VERT_AT_OFF(verts_shared, idx));
            for (; pass_count_flg != 0; poly++) {
                    int sz1, sz2, sz3, opz, cull, cmp;
                    unsigned int w1;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v1, (SVECTOR *)pass_24_u, (SVECTOR *)pass_w1_17);
                    pass_count_flg--;
                    pass_cur_hdr = pass_hdr;
                    GTE_RTPT();
                    pass_hdr = poly[1].hdr;
                    w1 = poly->w1;
                    idx = (pass_hdr & 0x1ff) << 3;
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts_shared = ctx->verts;
                    pass_near_z_6 = ctx->near_z;
                    pass_shift_21 = ctx->pos_shift;
                    pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (pass_hdr >> 6) & 0xff8;
                    v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (pass_hdr >> 15) & 0xff8;
                    pass_w1_17 = (unsigned int)(COURSE_CLIP_VERT_AT_OFF(verts_shared, idx));
                    pass_flg_near_z = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    pass_shift_s = pass_cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    pass_shift_s &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= pass_near_z_6) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)pass_cur_hdr;
                        if (pass_flg_near_z < 0) {
                            cull = 0;
                            if ((int)pass_cur_hdr < 0) {
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            unsigned int c0;
                            sz1 >>= pass_shift_21;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            pass_shift_s += sz1;
                            GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.clip.v[2].scr.sxy);
                            c0 = *(volatile unsigned int *)&poly->rgb0;
                            COURSE_CLIP_LD_G3_RGB_DP(poly, c0, fog);
                            ot_e = (unsigned int *)pass_ot + pass_shift_s;
                            GTE_DPCT();
                            BBOX3_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy,
                                        pass_flg_near_z, continue);
                            if (pass_flg_near_z < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_count_flg;
                                ctx->save_hdr = pass_hdr;
                                ctx->save_v0 = (SVECTOR *)pass_24_u;
                                ctx->save_v1 = v1;
                                ctx->save_v2 = (SVECTOR *)pass_w1_17;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.clip_nverts = 3;
                                GTE_SWC2_V(20, ctx->clip_rgb);
                                GTE_SWC2_V(20, ctx->scratch.clip.v[0].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[2].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                clip_poly_g(ctx);
                                pkt = (POLY_G3 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG3 *)ctx->poly_ptr;
                                pass_count_flg = ctx->save_count;
                                pass_hdr = ctx->save_hdr;
                                pass_24_u = (unsigned int)ctx->save_v0;
                                v1 = ctx->save_v1;
                                pass_w1_17 = (unsigned int)(ctx->save_v2);
                            } else {
                                pkt->tag = 0x06000000;
                                GTE_SWC2_V(20, pkt->r0);
                                GTE_SWC2_V(21, pkt->r1);
                                GTE_SWC2_V(22, pkt->r2);
                                GTE_SWC2_V(12, pkt->x1);
                                GTE_SWC2_V(13, pkt->x0);
                                GTE_SWC2_V(14, pkt->x2);
                                ADD_PRIM(ot_e, pkt);
                                pkt++;
                            }
                        }
                    }
            }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 4. POLY_G4 */
    {
        CoursePolyG4 *poly;
        pass_count_g4_ft4 = ((CourseMesh *)pass_w1_17)->n_g4;
        poly = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)pass_count_g4_ft4 != 0) {
            PktG4 *pkt = (PktG4 *)ctx->pkt;
            unsigned int idx;
            SVECTOR *v0;
            hdr_shared = poly->hdr;
            verts_shared_p = ctx->verts;
            v0 = &verts_shared_p[hdr_shared & 0x1ff];
            idx = (hdr_shared >> 6) & 0xff8; pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
            idx = (hdr_shared >> 15) & 0xff8; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
            if (pass_count_g4_ft4 != 0) {
                do {
                    int rtps_flag, sz2, sz4, opz1, opz2, cull, cmp;
                    int sz1;
                    int sz3;
                    unsigned int cur_hdr;
                    unsigned int v3_w0;
                    unsigned int v3_w1;
                    unsigned int *ot;
                    unsigned int *ot_e;
                    GTE_LWC2_V3_SAVE0_POS((SVECTOR *)pass_v1, pass_v_25, v0, ctx->scratch.clip.v[1].pos);
                    verts_shared_p = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts_shared_p) : "0"(verts_shared_p));
                    cur_hdr = hdr_shared;
                    GTE_RTPT();
                    pass_24_u = poly->w1;
                    hdr_shared = poly[1].hdr;
                    {
                        unsigned int *v3 = (unsigned int *)&verts_shared_p[pass_24_u & 0x1ff];
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                    GTE_SWC2_V(12, pkt->p.x1);
                    pass_flg = course_clip_read_flag();
                    pass_count_flg = ctx->near_z;
                    __asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));
                    pass_count_g4_ft4--;
                    GTE_NCLIP();
                    v0 = &verts_shared_p[hdr_shared & 0x1ff];
                    idx = (hdr_shared >> 6) & 0xff8; pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
                    COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, opz1);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_shift_s = ctx->pos_shift;
                    fog_lut_shared = ctx->fog_lut;
                    GTE_RTPS();
                    cmp = sz1 < sz2;
                    pass_ft4_hdr_ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    pass_ft4_hdr_ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (hdr_shared >> 15) & 0xff8; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared_p, idx);
                    COURSE_CLIP_LD_RGB_READ_FLG_SZ3(poly, rtps_flag, sz4);
                    pass_flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    GTE_NCLIP();
                    opz1 = -opz1;
                    if (cmp) sz1 = sz4;
                    { int _lt = sz1 < pass_count_flg; if (!_lt) {
                        pass_nofog = 0x08000000;
                        sz1 >>= pass_shift_s;
                        cull = (int)cur_hdr & opz1;
                        ot = ctx->ot;
                        GTE_MFC2(24, opz2);
                        cull &= opz2;
                        if (pass_flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                COURSE_CLIP_STORE_V12_POS(ctx->scratch.clip.v[2].pos, ctx->scratch.clip.v[0].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            unsigned int c0, c1, c2, c3;
                            pass_nofog &= pass_24_u;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (pass_nofog == 0) {
                                fog = fog_lut_shared[sz1];
                            }
                            pass_ft4_hdr_ot_bias += sz1;
                            GTE_SWC2_V(12, ctx->scratch.clip.v[2].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.clip.v[3].scr.sxy);
                            course_clip_set_ir0(fog);
                            ot_e = ot + pass_ft4_hdr_ot_bias;
                            GTE_DPCS();
                            c1 = poly->rgb1;
                            c2 = poly->rgb2;
                            c3 = poly->rgb3;
                            GTE_MFC2(22, c0);
                            course_clip_set_rgb012(c1, c2, c3);
                            ctx->clip_rgb = c0;
                            ctx->scratch.clip.v[0].rgb = c0;
                            GTE_DPCT();
                            pkt->w.rgb0 = c0;
                            BBOX4_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx, ctx->scratch.clip.v[3].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy, ctx->scratch.clip.v[3].scr.c.sy,
                                        pass_flg, continue);
                            if (pass_flg < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_count_g4_ft4;
                                ctx->save_hdr = hdr_shared;
                                ctx->save_v0 = v0;
                                ctx->save_v1 = (SVECTOR *)pass_v1;
                                ctx->save_v2 = pass_v_25;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.clip_nverts = 4;
                                GTE_SWC2_V(20, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[2].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[3].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[3].pos, &ctx->scratch.clip.v[2].pos, &ctx->scratch.clip.v[0].pos);
                                clip_poly_g(ctx);
                                pkt = (PktG4 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG4 *)ctx->poly_ptr;
                                pass_count_g4_ft4 = ctx->save_count;
                                hdr_shared = ctx->save_hdr;
                                v0 = ctx->save_v0;
                                pass_v1 = ctx->save_v1;
                                pass_v_25 = ctx->save_v2;
                            } else {
                                pkt->p.tag = 0x08000000;
                                GTE_SWC2_V(20, pkt->p.r1);
                                GTE_SWC2_V(21, pkt->p.r3);
                                GTE_SWC2_V(22, pkt->p.r2);
                                GTE_SWC2_V(12, pkt->p.x3);
                                GTE_SWC2_V(13, pkt->p.x0);
                                GTE_SWC2_V(14, pkt->p.x2);
                                ADD_PRIM(ot_e, pkt);
                                pkt++;
                            }
                        }
                    }
                    }
                      } while (poly++, pass_count_g4_ft4 != 0);       }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 5. POLY_FT3 */
    {
        CoursePolyF3 *poly;
        pass_24_u = ((CourseMesh *)pass_w1_17)->n_ft3;
        poly = (CoursePolyF3 *)ctx->poly_ptr;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)pass_24_u != 0) {
            PktFT3 *pkt = (PktFT3 *)ctx->pkt;
            unsigned int hdr = poly->hdr;
            unsigned int idx;
            SVECTOR *v1;
            verts_shared = ctx->verts;
            idx = (hdr & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (hdr >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (hdr >> 15) & 0xff8; pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            for (; pass_24_u != 0; poly++) {
                    int flg;
                    int sz1, sz2, sz3, cull, cmp;
                    int opz;
                    int ot_bias;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v1, pass_v_25, pass_v1_v2);
                    pass_24_u--;
                    pass_cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = poly[1].hdr;
                    pass_nofog = poly->w1;
                    idx = (hdr & 0x1ff) << 3;
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts_shared = ctx->verts;
                    pass_near_z_6 = ctx->near_z;
                    pass_shift_21 = ctx->pos_shift;
                    pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (hdr >> 6) & 0xff8;
                    v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (hdr >> 15) & 0xff8;
                    pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    flg = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    ot_bias = pass_cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= pass_near_z_6) {
                                            unsigned int nofog = 0x08000000;
                                            GTE_MFC2(24, opz);
                                            cull = opz & (int)pass_cur_hdr;
                                            if (flg < 0) {
                                                cull = 0;
                                                if ((int)pass_cur_hdr < 0) {
                                                    course_clip_store_v012_pos(&ctx->scratch.subdiv_v[1].pos, &ctx->scratch.subdiv_v[0].pos, &ctx->scratch.subdiv_v[2].pos);
                                                    CLIP_BACKFACE_TEST(ctx, &ctx->scratch.subdiv_v[0].pos.s, &ctx->scratch.subdiv_v[1].pos.s, &ctx->scratch.subdiv_v[2].pos.s, cull);
                                                }
                                            }
                                            if (cull >= 0) {
                                                int fog;
                                                CourseTexEntry *te;
                                                unsigned int *uvp;
                                                unsigned int uv0;
                                                unsigned int uv1;
                                                unsigned int uv2;
                                                CourseTexEntry *tt;
                                                sz1 >>= pass_shift_21;
                                                nofog &= pass_nofog;
                                                if (sz1 >= 4096) sz1 = 4095;
                                                fog = 0;
                                                if (nofog == 0) {
                                                    fog = ctx->fog_lut[sz1];
                                                }
                                                tt = ctx->tex_table;
                                                te = &tt[(pass_nofog << 9) >> 18];
                                                {
                                                    unsigned int ath;
                                                    if (opz < 0) opz = -opz;
                                                    ath = te->area_thresh;
                                                    __asm__ volatile ("" : "=r"(ath) : "0"(ath));
                                                    ot_bias += sz1;
                                                    uvp = te->lo;
                                                    if (ath < (unsigned int)opz) {
                                                        uvp = te->hi;
                                                    }
                                                }
                                                GTE_SWC2_V(12, ctx->scratch.subdiv_v[1].scr.sxy);
                                                GTE_SWC2_V(13, ctx->scratch.subdiv_v[0].scr.sxy);
                                                GTE_SWC2_V(14, ctx->scratch.subdiv_v[2].scr.sxy);
                                                course_clip_ld_rgb_dp(poly, fog);
                                                ot_e = (unsigned int *)pass_ot + ot_bias;
                                                GTE_DPCS();
                                                BBOX3_CHECK_CORE(
                                                    ctx->scratch.subdiv_v[0].scr.c.sx, ctx->scratch.subdiv_v[1].scr.c.sx, ctx->scratch.subdiv_v[2].scr.c.sx,
                                                    ctx->scratch.subdiv_v[0].scr.c.sy, ctx->scratch.subdiv_v[1].scr.c.sy, ctx->scratch.subdiv_v[2].scr.c.sy,
                                                    flg, continue, {
                                                        int diff;
                                                        if (opz >= 800) flg = -1;
                                                        diff = cap - span;
                                                        flg |= diff;
                                                    });
                                                uv0 = uvp[0];
                                                uv1 = uvp[1];
                                                uv2 = uvp[2];
                                                if (flg < 0) {
                                                    {
                                                        CourseRenderCtx *sc;
                                                        int th;
                                                        {
                                                            int md5 = 5;
                                                            ctx->subdiv_max_depth = md5;
                                                        }
                                                        th = 1152;
                                                        sc = ctx;
                                                        ctx->poly_ptr = poly;
                                                    ctx->save_count = pass_24_u;
                                                    ctx->save_hdr = hdr;
                                                    ctx->save_v0 = pass_v_25;
                                                    ctx->save_v1 = v1;
                                                    ctx->save_v2 = pass_v1_v2;
                                                    ctx->clip_ot = ot_e;
                                                    ctx->clip_pkt = pkt;
                                                    ctx->u184.subdiv_thresh = th;
                                                    ctx->scratch.subdiv_v[0].uv.pair = uv0;
                                                    ctx->scratch.subdiv_v[1].uv.pair = uv1;
                                                    ctx->scratch.subdiv_v[2].uv.pair = uv2;
                                                    GTE_SWC2_V(22, ctx->clip_rgb);
                                                    ctx->clip_tex.word = uv1;
                                                    SWL_OFF(uv0, ctx, 165);
                                                    course_clip_store_v012_pos(&ctx->scratch.subdiv_v[1].pos, &ctx->scratch.subdiv_v[0].pos, &ctx->scratch.subdiv_v[2].pos);
                                                    {
                        SubdivVert *vpool;
                        unsigned int subdiv_c3;
                        int depth;
                        SubdivVert **pstack;
                        int max_z;
                        int min_z;

                        COURSE_CLIP_LOAD_SUBDIV_POS(sc->scratch.subdiv_v[0].pos);
                        {                            int n;

                            pass_and_flags = 0xffff;
                            vpool = ctx->scratch.subdiv_v;
                            GTE_RTPS();
                            max_z = 0;
                            min_z = 0;
                            pass_flg_near_z = ctx->near_z;
                            pass_scr_w_gt3_flg = ctx->scr_w;
                            pass_subdiv_scr_h_clut = ctx->scr_h;
                            {
                                void *p = ctx->clip_pkt;
                                unsigned int crgb;
                                { SubdivVert *sv1 = vpool + 1; ctx->subdiv_stk[1] = sv1; { SubdivVert *sv2 = vpool + 2; ctx->subdiv_stk[2] = sv2; } }
                                crgb = ctx->clip_rgb;
                                n = 3;
                                ctx->subdiv_stk[0] = vpool;
                                ctx->subdiv_last = p;
                                ctx->clip_pkt_out = p;
                                __asm__ volatile ("" : : : "memory");
                                subdiv_c3 = 0x08000000;
                                ctx->subdiv_rgb = crgb | subdiv_c3;
                            }
                            do {                                int ir3;
                                int f, c;
                                pass_ft3_flg_tpage = course_clip_read_flag();
                                GTE_MFC2(11, ir3);
                                GTE_SWC2_V(14, vpool->scr.sxy);
                                COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                sx_shared = vpool->scr.c.sx;
                                sy_shared = vpool->scr.c.sy;
                                GTE_RTPS();
                                n--;
                                f = ir3 < pass_flg_near_z;
                                if (sx_shared < 0) f |= 2;
                                c = pass_scr_w_gt3_flg < sx_shared;
                                f |= c << 2;
                                if (sy_shared < 0) f |= 8;
                                c = pass_subdiv_scr_h_clut < sy_shared;
                                f |= c << 4;
                                if (pass_ft3_flg_tpage < 0) f |= 0x20;
                                {
                                    unsigned int sf_u;
                                    pool_flags_shared = f;
                                    vpool->flags = pool_flags_shared;
                                    sf_u = (unsigned short)pool_flags_shared;
                                    {
                                        int c1r = ir3 < min_z;
                                        if (c1r) min_z = ir3;
                                        {
                                            int c2r = max_z < ir3;
                                            pass_and_flags &= sf_u;
                                            if (c2r) max_z = ir3;
                                        }
                                    }
                                }
                                vpool++;
                            } while (n != 0);
                        }

                            pass_subdiv_or_hdr = sc->subdiv_max_depth;
                            depth = 0;
                            {
                                int chk = pass_and_flags & 0x1f;
                                if (chk == 0) {
                                    chk = max_z - min_z;
                                    pass_subdiv_or_hdr++;
                                    chk >>= pass_subdiv_or_hdr;
                                    chk = max_z - chk;
                                    if (chk >= pass_flg_near_z) {
                                    pstack = sc->subdiv_stk;
                                ft3_subdiv_loop:
                                    {
                                        SubdivVert *p0, *p1, *p2;
                                        int scr_w, scr_h, near_z, n;

                                        p0 = pstack[0];
                                        p1 = pstack[1];
                                        p2 = pstack[2];
                                        { int a = p0->pos.s.vx, b = p1->pos.s.vx, c = p2->pos.s.vx; vpool[0].pos.s.vx = (a + b) >> 1; vpool[1].pos.s.vx = (b + c) >> 1; vpool[2].pos.s.vx = (c + a) >> 1; }
                                        { int a = p0->pos.s.vy, b = p1->pos.s.vy, c = p2->pos.s.vy; vpool[0].pos.s.vy = (a + b) >> 1; vpool[1].pos.s.vy = (b + c) >> 1; vpool[2].pos.s.vy = (c + a) >> 1; }
                                        { int a = p0->pos.s.vz, b = p1->pos.s.vz, c = p2->pos.s.vz; vpool[0].pos.s.vz = (a + b) >> 1; vpool[1].pos.s.vz = (b + c) >> 1; vpool[2].pos.s.vz = (c + a) >> 1; }
                                        COURSE_CLIP_LOAD_SUBDIV_POS(vpool[0].pos);
                                        scr_w = sc->scr_w;
                                        scr_h = sc->scr_h;
                                        GTE_RTPS();
                                        { int a = p0->uv.b.u, b = p1->uv.b.u, c = p2->uv.b.u; vpool[0].uv.b.u = (a + b) >> 1; vpool[1].uv.b.u = (b + c) >> 1; vpool[2].uv.b.u = (c + a) >> 1; }
                                        { int a = p0->uv.b.v, b = p1->uv.b.v, c = p2->uv.b.v; vpool[0].uv.b.v = (a + b) >> 1; vpool[1].uv.b.v = (b + c) >> 1; vpool[2].uv.b.v = (c + a) >> 1; }
                                        near_z = sc->near_z;
                                        n = 3;
                                        do {
                                            int flg;
                                            int sz, sx_shared, sy_shared, f, cmp;
                                            flg = course_clip_read_flag();
                                            GTE_MFC2(19, sz);
                                            GTE_SWC2_V(14, vpool->scr.sxy);
                                            COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                            sx_shared = vpool->scr.c.sx;
                                            sy_shared = vpool->scr.c.sy;
                                            GTE_RTPS();
                                            n--;
                                            f = sz < near_z;
                                            if (sx_shared < 0) f |= 2;
                                            cmp = scr_w < sx_shared;
                                            f |= cmp << 2;
                                            if (sy_shared < 0) f |= 8;
                                            cmp = scr_h < sy_shared;
                                            f |= cmp << 4;
                                            if (flg < 0) f |= 0x20;
                                            vpool->flags = f;
                                            vpool++;
                                        } while (n != 0);
                                        vpool -= 3;
                                    }
                                    {
                                        PktFT3 *cp;
                                        unsigned int rgb;
                                        unsigned int clut_hi;
                                        int i;
                                        int prev;
                                        cp = (PktFT3 *)sc->clip_pkt_out;
                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                        pass_24_u = 7;
                                        rgb = sc->clip_rgb;
                                        LWL_OFF(clut_hi, sc, 165);
                                        pass_ft3_flg_tpage = sc->clip_tex.word;
                                        __asm__ volatile ("" : "=r"(pass_ft3_flg_tpage) : "0"(pass_ft3_flg_tpage));
                                        i = 2;
                                        prev = 1;
                                        do {
                                            SubdivVert *va;
                                            SubdivVert *vb;
                                            SubdivVert *vc;
                                            va = pstack[i];
                                            if (prev < 0) prev = 2;
                                            vb = &vpool[prev];
                                                                        vc = pstack[prev];
                                            i--;
                                            if (((va->flags | vb->flags | vc->flags) & 0x20) == 0) {
                                                int sub_opz;
                                                unsigned int sub_uv2;
                                                COURSE_CLIP_LOAD_SXY012(va->scr.sxy, vb->scr.sxy, vc->scr.sxy);
                                                cp->w.len = pass_24_u;
                                                LWR_NEW(sub_uv2, vc, 2);
                                                GTE_NCLIP();
                                                LWR_OFF(clut_hi, va, 2);
                                                cp->w.uv2_pad = sub_uv2;
                                                LWR_OFF(pass_ft3_flg_tpage, vb, 2);
                                                cp->w.uv0_clut = clut_hi;
                                                cp->w.uv1_tpage = pass_ft3_flg_tpage;
                                                {
                                                    PktFT3 *nxt_pkt = cp + 1;
                                                    unsigned int nxt = (unsigned int)nxt_pkt << 8;
                                                    SWL_OFF(nxt, cp, 2);
                                                    GTE_MFC2(24, sub_opz);
                                                    GTE_SWC2(12, cp->w.xy0);
                                                    GTE_SWC2(13, cp->w.xy1);
                                                    if (sub_opz != 0) {
                                                        GTE_SWC2(14, cp->w.xy2);
                                                        cp->w.rgb0 = rgb;
                                                        sc->subdiv_last = cp;
                                                        cp = nxt_pkt;
                                                    }
                                                }
                                            }
                                            prev = i - 1;
                                        } while (i >= 0);
                                        sc->clip_pkt_out = cp;
                                    }
                                    {
                                        int child = 3;
                                        int prev;
                                        do {
                                            for (;;) {
                                                prev = child - 1;
                                                if (child < 0) break;
                                                {
                                            SubdivVert *tv0;
                                            SubdivVert *tv3;
                                            SubdivVert *tv2;
                                            int f0;
                                            int f1;
                                            int f2;
                                            if (child == 3) {
                                                tv0 = &vpool[0];
                                                tv3 = &vpool[1];
                                                tv2 = &vpool[2];
                                            } else {
                                                tv0 = pstack[child];
                                                tv3 = &vpool[child];
                                                if (prev < 0) prev = 2;
                                                tv2 = &vpool[prev];
                                            }
                                            f0 = (unsigned short)tv0->flags;
                                            f1 = (unsigned short)tv3->flags;
                                            f2 = (unsigned short)tv2->flags;
                                            child--;
                                            if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                                int any_ovf;
                                                pass_md = sc->subdiv_max_depth;
                                                any_ovf = (f2 | (f0 | f1)) & 0x20;
                                                pass_and_flags = depth < pass_md;
                                                if (any_ovf != 0) {
                                                    pstack[3] = tv0;
                                                    if (pass_and_flags) {
                                                    ft3_subdiv_push:
                                                        pstack += 3;
                                                        vpool += 3;
                                                        sc->subdiv_idx[depth++] = child;
                                                        pstack[1] = tv3;
                                                        pstack[2] = tv2;
                                                        goto ft3_subdiv_loop;
                                                    }
                                                } else {
                                                    PktFT3 *cp = (PktFT3 *)sc->clip_pkt_out;
                                                    unsigned int uv0;
                                                    unsigned int uv1;
                                                    unsigned int uv2;
                                                    int sub_opz;
                                                    COURSE_CLIP_LOAD_SXY012(tv3->scr.sxy, tv0->scr.sxy, tv2->scr.sxy);
                                                    LWL_OFF(uv0, sc, 165);
                                                    uv1 = sc->clip_tex.word;
                                                    GTE_NCLIP();
                                                    {
                                                        unsigned int crgb = sc->clip_rgb;
                                                        LWR_OFF(uv0, tv3, 2);
                                                        cp->w.rgb0 = crgb;
                                                    }
                                                    LWR_OFF(uv1, tv0, 2);
                                                    cp->w.uv0_clut = uv0;
                                                    LWR_NEW(uv2, tv2, 2);
                                                    cp->w.uv1_tpage = uv1;
                                                    cp->w.uv2_pad = uv2;
                                                    {
                                                        int thresh;
                                                        GTE_MFC2(24, sub_opz);
                                                        thresh = sc->u184.subdiv_thresh;
                                                        GTE_SWC2(12, cp->w.xy0);
                                                        if (sub_opz < 0) sub_opz = -sub_opz;
                                                        thresh = thresh < sub_opz;
                                                        pstack[3] = tv0;
                                                        thresh &= pass_and_flags;
                                                        if (thresh != 0) {
                                                            goto ft3_subdiv_push;
                                                        }
                                                        GTE_SWC2_V(13, cp->w.xy1);
                                                        GTE_SWC2_V(14, cp->w.xy2);
                                                        {
                                                            unsigned int nxt;
                                                            subdiv_c3 = 7;
                                                            nxt = (unsigned int)(cp + 1);
                                                            nxt <<= 8;
                                                            cp->w.len = subdiv_c3;
                                                            SWL_OFF(nxt, cp, 2);
                                                            {
                                                                PktFT3 *np = cp + 1;
                                                                sc->subdiv_last = cp;
                                                                sc->clip_pkt_out = np;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                            }
                                            depth--;
                                            child = sc->subdiv_idx[depth];
                                            pstack -= 3;
                                            vpool -= 3;
                                        } while (depth >= 0);
                                    }
                                    COURSE_CLIP_OT_LINK_CHAIN(sc);
                                }
                            }
                        }

                        pkt = (PktFT3 *)sc->clip_pkt_out;
                    }
                                                    poly = (CoursePolyF3 *)ctx->poly_ptr;
                                                    pass_24_u = ctx->save_count;
                                                    hdr = ctx->save_hdr;
                                                    pass_v_25 = ctx->save_v0;
                                                    v1 = ctx->save_v1;
                                                    pass_v1_v2 = ctx->save_v2;
                                                    }
                                                } else {
                                                    pkt->p.tag = 0x07000000;
                                                    pkt->w.uv0_clut = uv0;
                                                    pkt->w.uv1_tpage = uv1;
                                                    pkt->w.uv2_pad = uv2;
                                                    GTE_SWC2_V(22, pkt->p.r0);
                                                    GTE_SWC2_V(12, pkt->p.x1);
                                                    GTE_SWC2_V(13, pkt->p.x0);
                                                    GTE_SWC2_V(14, pkt->p.x2);
                                                    ADD_PRIM(ot_e, pkt);
                                                    pkt++;
                                                }
                                            }
                                        }
            }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 6. POLY_FT4 */
    pass_count_g4_ft4 = ((CourseMesh *)pass_w1_17)->n_ft4;
    pass_24_u = (unsigned int)ctx->poly_ptr;
    ctx->mesh = (CourseMesh *)pass_w1_17;
    if ((unsigned short)pass_count_g4_ft4 != 0) {
        PktFT4 *pkt = (PktFT4 *)ctx->pkt;            SVECTOR *verts = ctx->verts;
        unsigned int idx;

        pass_ft4_hdr_ot_bias = ((CoursePolyF4 *)pass_24_u)->hdr;
        idx = (pass_ft4_hdr_ot_bias & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (pass_ft4_hdr_ot_bias >> 6) & 0xff8; pass_ot = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (pass_ft4_hdr_ot_bias >> 15) & 0xff8; pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        if (pass_count_g4_ft4 != 0) {
            do {
                int flg;
                int rtps_flag, sz1, sz2, sz3, sz4, cull, cmp;
                int ot_bias;
                unsigned int cur_hdr;
                unsigned int v3_w0;
                unsigned int v3_w1;
                unsigned int *ot_e;
                GTE_LWC2_V3_SAVE0_POS((SVECTOR *)pass_ot, (SVECTOR *)pass_v1, pass_v_25, ctx->scratch.subdiv_v[1].pos);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_hdr = pass_ft4_hdr_ot_bias;
                GTE_RTPT();
                pass_w1_17 = ((CoursePolyF4 *)pass_24_u)->w1;
                pass_ft4_hdr_ot_bias = ((CoursePolyF4 *)pass_24_u)[1].hdr;
                {
                    unsigned int *v3 = (unsigned int *)&verts[pass_w1_17 & 0x1ff];
                    v3_w0 = v3[0];
                    v3_w1 = v3[1];
                }
                GTE_SWC2_V(12, ctx->scratch.subdiv_v[1].scr.sxy);
                GTE_SWC2_V(12, pkt->p.x1);
                flg = course_clip_read_flag();
                pass_ft4_nz_scr_h = ctx->near_z;
                __asm__ ("" : "=r"(pass_ft4_nz_scr_h) : "0"(pass_ft4_nz_scr_h));
                pass_count_g4_ft4--;
                GTE_NCLIP();
                idx = (pass_ft4_hdr_ot_bias & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                idx = (pass_ft4_hdr_ot_bias >> 6) & 0xff8; pass_ot = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, pass_opz_first);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                pass_md = ctx->pos_shift;
                fog_lut_shared = ctx->fog_lut;
                GTE_RTPS();
                cmp = sz1 < sz2;
                ot_bias = cur_hdr >> 23;
                if (cmp) sz1 = sz2;
                cmp = sz1 < sz3;
                ot_bias &= 0x30;
                if (cmp) sz1 = sz3;
                idx = (pass_ft4_hdr_ot_bias >> 15) & 0xff8; pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                COURSE_CLIP_LD_RGB_READ_FLG_SZ3(((CoursePolyF4 *)pass_24_u), rtps_flag, sz4);
                flg |= rtps_flag;
                cmp = sz1 < sz4;
                GTE_NCLIP();
                pass_opz_first = -pass_opz_first;
                if (cmp) sz1 = sz4;
                cmp = sz1 < pass_ft4_nz_scr_h; if (!cmp) {
                                        unsigned int nofog = 0x08000000;
                                        sz1 >>= pass_md;
                                        cull = (int)cur_hdr & pass_opz_first;
                                        pass_ot_22 = ctx->ot;
                                        __asm__ volatile ("" : : : "$23");
                                        GTE_MFC2(24, pass_gt4_flg);
                                        cull &= pass_gt4_flg;
                                        if (flg < 0) {
                                            cull = 0;
                                            if ((int)cur_hdr < 0) {
                                                COURSE_CLIP_STORE_V12_POS(ctx->scratch.subdiv_v[2].pos, ctx->scratch.subdiv_v[0].pos);
                                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.subdiv_v[0].pos.s, &ctx->scratch.subdiv_v[1].pos.s, &ctx->scratch.subdiv_v[2].pos.s, cull);
                                            }
                                        }
                                        if (cull >= 0) {
                                            int fog, area;
                                            CourseTexEntry *te;
                                            unsigned int *uvp;
                                            unsigned int uv0;
                                            unsigned int uv1;
                                            unsigned int uv2;
                                            CourseTexEntry *tt;
                                            nofog &= pass_w1_17;
                                            if (sz1 >= 4096) sz1 = 4095;
                                            fog = 0;
                                            if (nofog == 0) {
                                                fog = fog_lut_shared[sz1];
                                            }
                                            ot_bias += sz1;
                                            GTE_SWC2_V(12, ctx->scratch.subdiv_v[2].scr.sxy);
                                            GTE_SWC2_V(13, ctx->scratch.subdiv_v[0].scr.sxy);
                                            GTE_SWC2_V(14, ctx->scratch.subdiv_v[3].scr.sxy);
                                            course_clip_set_ir0(fog);
                                            ot_e = pass_ot_22 + ot_bias;
                                            GTE_DPCS();
                                            {
                                                unsigned int ti;
                                                tt = ctx->tex_table;
                                                ti = pass_w1_17 << 9;
                                                if (pass_opz_first < 0) pass_opz_first = -pass_opz_first;
                                                te = &tt[ti >> 18];
                                                if (pass_gt4_flg < 0) pass_gt4_flg = -pass_gt4_flg;
                                            }
                                            area = pass_opz_first + pass_gt4_flg;
                                            uvp = te->lo;
                                            if (te->area_thresh < (unsigned int)area) {
                                                uvp = te->hi;
                                            }
                                            BBOX4_CHECK_CORE(
                                                ctx->scratch.subdiv_v[0].scr.c.sx, ctx->scratch.subdiv_v[1].scr.c.sx, ctx->scratch.subdiv_v[2].scr.c.sx, ctx->scratch.subdiv_v[3].scr.c.sx,
                                                ctx->scratch.subdiv_v[0].scr.c.sy, ctx->scratch.subdiv_v[1].scr.c.sy, ctx->scratch.subdiv_v[2].scr.c.sy, ctx->scratch.subdiv_v[3].scr.c.sy,
                                                flg, continue, {
                                                    int diff;
                                                    if (area >= 1568) flg = -1;
                                                    diff = cap - span;
                                                    flg |= diff;
                                                });
                                            uv0 = uvp[0];
                                            uv1 = uvp[1];
                                            uv2 = uvp[2];
                                            if (flg < 0) {
                                                {
                                                    CourseRenderCtx *sc;
                                                    int th;
                                                    {
                                                        int md5 = 5;
                                                        ctx->subdiv_max_depth = md5;
                                                    }
                                                    th = 2048;
                                                    sc = ctx;
                                                    ctx->poly_ptr = (void *)pass_24_u;
                                                ctx->save_count = pass_count_g4_ft4;
                                                ctx->save_hdr = pass_ft4_hdr_ot_bias;
                                                ctx->save_v0 = pass_v_25;
                                                ctx->save_v1 = (SVECTOR *)pass_ot;
                                                ctx->save_v2 = (SVECTOR *)pass_v1;
                                                ctx->clip_ot = ot_e;
                                                ctx->clip_pkt = pkt;
                                                ctx->u184.subdiv_thresh = th;
                                                GTE_SWC2_V(22, ctx->clip_rgb);
                                                ctx->clip_tex.word = uv1;
                                                SWL_OFF(uv0, ctx, 165);
                                                ctx->scratch.subdiv_v[0].uv.pair = uv0;
                                                ctx->scratch.subdiv_v[1].uv.pair = uv1;
                                                ctx->scratch.subdiv_v[2].uv.pair = uv2;
                                                SWL_OFF(uv2, ctx, 355);
                                                course_clip_store_v012_pos(&ctx->scratch.subdiv_v[3].pos, &ctx->scratch.subdiv_v[2].pos, &ctx->scratch.subdiv_v[0].pos);
                                                {
                    SubdivVert *vpool;
                    int depth;
                    SubdivVert **pstack;
                    int max_z;
                    int min_z;
                    void *subdiv_cp;
                    COURSE_CLIP_LOAD_SUBDIV_POS(sc->scratch.subdiv_v[0].pos);
                    {                            int n;

                        pass_and_flags = 0xffff;
                        vpool = ctx->scratch.subdiv_v;
                        GTE_RTPS();
                        {
                            unsigned int mask = 0xf7ffffff;
                            unsigned int srgb;
                            void *p;
                            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                            max_z = 0;
                            min_z = 0;
                            n = 4;
                            pass_subdiv_scr_h_clut = ctx->near_z;
                            pass_flg_near_z = ctx->scr_w;
                            pass_ft4_nz_scr_h = ctx->scr_h;
                            p = ctx->clip_pkt;
                            srgb = ctx->clip_rgb;
                            __asm__ volatile ("" : "=r"(p), "=r"(srgb) : "0"(p), "1"(srgb));
                            {
                                SubdivVert *sv = vpool + 1;
                                ctx->subdiv_stk[1] = sv;
                                sv = vpool + 2;
                                ctx->subdiv_stk[2] = sv;
                            }
                            {
                                SubdivVert *sv3 = vpool + 3;
                                ctx->subdiv_stk[0] = vpool;
                                ctx->subdiv_stk[3] = sv3;
                            }
                            __asm__ volatile ("" : : : "memory");
                            srgb &= mask;
                            ctx->subdiv_last = p;
                            ctx->clip_pkt_out = p;
                            ctx->subdiv_rgb = srgb;
                        }
                        do {                                int ir3;
                            int f, c;
                            pass_subdiv_flg_i = course_clip_read_flag();
                            GTE_SWC2_V(14, vpool->scr.sxy);
                            GTE_MFC2(11, ir3);
                            COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                            sx_shared = vpool->scr.c.sx;
                            sy_shared = vpool->scr.c.sy;
                            GTE_RTPS();
                            n--;
                            f = ir3 < pass_subdiv_scr_h_clut;
                            if (sx_shared < 0) f |= 2;
                            c = pass_flg_near_z < sx_shared;
                            f |= c << 2;
                            if (sy_shared < 0) f |= 8;
                            c = pass_ft4_nz_scr_h < sy_shared;
                            f |= c << 4;
                            if (pass_subdiv_flg_i < 0) f |= 0x20;
                            {
                                unsigned int sf_u;
                                pool_flags_shared = f;
                                vpool->flags = pool_flags_shared;
                                sf_u = (unsigned short)pool_flags_shared;
                                {
                                    int c1r = ir3 < min_z;
                                    if (c1r) min_z = ir3;
                                    {
                                        int c2r = max_z < ir3;
                                        pass_and_flags &= sf_u;
                                        if (c2r) max_z = ir3;
                                    }
                                }
                            }
                            vpool++;
                        } while (n != 0);
                    }

                        pass_subdiv_or_hdr = sc->subdiv_max_depth;
                        depth = 0;
                        {
                            int chk = pass_and_flags & 0x1f;
                            if (chk == 0) {
                                chk = max_z - min_z;
                                pass_subdiv_or_hdr++;
                                chk >>= pass_subdiv_or_hdr;
                                chk = max_z - chk;
                                chk = chk < pass_subdiv_scr_h_clut;
                                if (!chk) {
                                pstack = sc->subdiv_stk;
                            ft4_subdiv_loop:
                                {
                                    SubdivVert *a, *d, *b, *c;
                                    int scr_w, scr_h, near_z, n;

                                    b = pstack[1];
                                    c = pstack[2];
                                    a = pstack[0];
                                    d = pstack[3];
                                    {
                                        int vb = b->pos.s.vx, vc = c->pos.s.vx, va = a->pos.s.vx, vd = d->pos.s.vx;
                                        vpool[2].pos.s.vx = (vb + vc) >> 1; vpool[4].pos.s.vx = (vd + va) >> 1;
                                        vpool[1].pos.s.vx = (va + vb) >> 1; vpool[3].pos.s.vx = (vc + vd) >> 1;
                                        vpool[0].pos.s.vx = (va + vb + vc + vd) >> 2;
                                    }
                                    {
                                        int vb = b->pos.s.vy, vc = c->pos.s.vy, va = a->pos.s.vy, vd = d->pos.s.vy;
                                        vpool[2].pos.s.vy = (vb + vc) >> 1; vpool[4].pos.s.vy = (vd + va) >> 1;
                                        vpool[1].pos.s.vy = (va + vb) >> 1; vpool[3].pos.s.vy = (vc + vd) >> 1;
                                        vpool[0].pos.s.vy = (va + vb + vc + vd) >> 2;
                                    }
                                    {
                                        int vb = b->pos.s.vz, vc = c->pos.s.vz, va = a->pos.s.vz, vd = d->pos.s.vz;
                                        vpool[2].pos.s.vz = (vb + vc) >> 1; vpool[4].pos.s.vz = (vd + va) >> 1;
                                        vpool[1].pos.s.vz = (va + vb) >> 1; vpool[3].pos.s.vz = (vc + vd) >> 1;
                                        vpool[0].pos.s.vz = (va + vb + vc + vd) >> 2;
                                    }
                                    COURSE_CLIP_LOAD_SUBDIV_POS(vpool[0].pos);
                                    scr_w = sc->scr_w;
                                    scr_h = sc->scr_h;
                                    GTE_RTPS();
                                    {
                                        int vb = b->uv.b.u, vc = c->uv.b.u, va = a->uv.b.u, vd = d->uv.b.u;
                                        vpool[2].uv.b.u = (vb + vc) >> 1; vpool[4].uv.b.u = (vd + va) >> 1;
                                        vpool[1].uv.b.u = (va + vb) >> 1; vpool[3].uv.b.u = (vc + vd) >> 1;
                                        vpool[0].uv.b.u = (va + vb + vc + vd) >> 2;
                                    }
                                    {
                                        int vb = b->uv.b.v, vc = c->uv.b.v, va = a->uv.b.v, vd = d->uv.b.v;
                                        vpool[2].uv.b.v = (vb + vc) >> 1; vpool[4].uv.b.v = (vd + va) >> 1;
                                        vpool[1].uv.b.v = (va + vb) >> 1; vpool[3].uv.b.v = (vc + vd) >> 1;
                                        vpool[0].uv.b.v = (va + vb + vc + vd) >> 2;
                                    }
                                    near_z = sc->near_z;
                                    n = 5;
                                    do {
                                        int flg;
                                        int ir3, sx_shared, sy_shared, f, cmp;
                                        flg = course_clip_read_flag();
                                        GTE_SWC2_V(14, vpool->scr.sxy);
                                        GTE_MFC2(11, ir3);
                                        COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                        sx_shared = vpool->scr.c.sx;
                                        sy_shared = vpool->scr.c.sy;
                                        GTE_RTPS();
                                        n--;
                                        f = ir3 < near_z;
                                        if (sx_shared < 0) f |= 2;
                                        cmp = scr_w < sx_shared;
                                        f |= cmp << 2;
                                        if (sy_shared < 0) f |= 8;
                                        cmp = scr_h < sy_shared;
                                        f |= cmp << 4;
                                        if (flg < 0) f |= 0x20;
                                        vpool->flags = f;
                                        vpool++;
                                    } while (n != 0);
                                    vpool -= 5;
                                }
                                {
                                    unsigned int tpage_hi;
                                    subdiv_cp = sc->clip_pkt_out;                                        LWL_OFF(pass_subdiv_scr_h_clut, sc, 165);
                                    tpage_hi = sc->clip_tex.word;
                                    __asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));
                                    pass_subdiv_flg_i = 3;
                                    do {
                                        SubdivVert *vb;
                                        SubdivVert *va;
                                        SubdivVert *vc;
                                        vb = pstack[1];
                                        va = pstack[0];
                                        vc = &vpool[1];
                                        if (pass_subdiv_flg_i == 0) vb = pstack[-3];
                                        pass_subdiv_flg_i--;
                                        if (((va->flags | vb->flags | vc->flags) & 0x20) == 0) {
                                            int sub_opz;
                                            unsigned int sub_uv2;
                                            int ft3_words;
                                            PktFT3 *nxt_pkt;
                                            unsigned int srgb;
                                            COURSE_CLIP_LOAD_SXY012(va->scr.sxy, vb->scr.sxy, vc->scr.sxy);
                                            ft3_words = 7;
                                            nxt_pkt = (PktFT3 *)subdiv_cp + 1;
                                            GTE_NCLIP();
                                            srgb = sc->subdiv_rgb;
                                            LWR_OFF(pass_subdiv_scr_h_clut, va, 2);
                                            ((PktFT3 *)subdiv_cp)->w.rgb0 = srgb;
                                            LWR_OFF(tpage_hi, vb, 2);
                                            ((PktFT3 *)subdiv_cp)->w.uv0_clut = pass_subdiv_scr_h_clut;
                                            LWR_NEW(sub_uv2, vc, 2);
                                            ((PktFT3 *)subdiv_cp)->w.uv1_tpage = tpage_hi;
                                            ((PktFT3 *)subdiv_cp)->w.uv2_pad = sub_uv2;
                                            GTE_MFC2(24, sub_opz);
                                            GTE_SWC2(12, ((PktFT3 *)subdiv_cp)->w.xy0);
                                            GTE_SWC2(13, ((PktFT3 *)subdiv_cp)->w.xy1);
                                            if (sub_opz != 0) {
                                                unsigned int nxt;
                                                GTE_SWC2(14, ((PktFT3 *)subdiv_cp)->w.xy2);
                                                nxt = (unsigned int)nxt_pkt << 8;
                                                ((PktFT3 *)subdiv_cp)->w.len = ft3_words;
                                                SWL_OFF(nxt, (PktFT3 *)subdiv_cp, 2);
                                                sc->subdiv_last = subdiv_cp;
                                                subdiv_cp = nxt_pkt;
                                            }
                                        }
                                        vpool++;
                                        pstack++;
                                    } while (pass_subdiv_flg_i >= 0);
                                    sc->clip_pkt_out = subdiv_cp;
                                    pstack -= 4;
                                    vpool -= 4;
                                }
                                {
                                    int prev;
                                    pass_md = 3;
                                    do {
                                        for (;;) {
                                            prev = pass_md - 1;
                                            if (pass_md < 0) break;
                                            {
                                        SubdivVert *q0;
                                        SubdivVert *q1;
                                        SubdivVert *q2;
                                        SubdivVert *q3;
                                        int f0, f1, f2, f3;
                                        prev &= 3;
                                        if ((pass_md & 1) == 0) {
                                            q0 = pstack[pass_md];
                                            q1 = &vpool[pass_md + 1];
                                            q2 = &vpool[0];
                                            q3 = &vpool[prev + 1];
                                        } else {
                                            q0 = &vpool[prev + 1];
                                            q1 = pstack[pass_md];
                                            q2 = &vpool[pass_md + 1];
                                            q3 = &vpool[0];
                                        }
                                        f0 = (unsigned short)q0->flags;
                                        f1 = (unsigned short)q1->flags;
                                        f2 = (unsigned short)q2->flags;
                                        f3 = (unsigned short)q3->flags;
                                        pass_md--;
                                        if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {
                                            int md = sc->subdiv_max_depth;
                                            int any_ovf = (f0 | f1 | f2 | f3) & 0x20;
                                            md = depth < md;
                                            if (any_ovf != 0) {
                                                pstack[4] = q0;
                                                if (md) {
                                                ft4_subdiv_push:
                                                    vpool += 5;
                                                    pstack += 4;
                                                    sc->subdiv_idx[depth++] = pass_md;
                                                    pstack[1] = q1;
                                                    pstack[2] = q2;
                                                    pstack[3] = q3;
                                                    goto ft4_subdiv_loop;
                                                }
                                            } else {
                                                                                                    unsigned int uv0, uv1, uv2, uv3;
                                                int opz1;
                                                int child_opz;
                                                COURSE_CLIP_LOAD_SXY012(q1->scr.sxy, q0->scr.sxy, q2->scr.sxy);
                                                subdiv_cp = sc->clip_pkt_out;
                                                LWL_OFF(uv0, sc, 165);
                                                GTE_NCLIP();
                                                uv1 = sc->clip_tex.word;
                                                LWR_OFF(uv0, q1, 2);
                                                LWR_OFF(uv1, q0, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv0_clut = uv0;
                                                LWR_NEW(uv2, q2, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv1_tpage = uv1;
                                                LWR_NEW(uv3, q3, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv2_pad = uv2;
                                                {
                                                    unsigned int rgb;
                                                    unsigned int xy1;
                                                    PktFT4 *nxt_pkt;
                                                    int thresh;
                                                    GTE_MFC2(24, opz1);
                                                    GTE_LWC2(12, q3->scr.sxy);
                                                    ((PktFT4 *)subdiv_cp)->w.uv3_pad = uv3;
                                                    rgb = sc->clip_rgb;
                                                    xy1 = q1->scr.sxy;
                                                    GTE_NCLIP();
                                                    ((PktFT4 *)subdiv_cp)->w.xy0 = xy1;
                                                    ((PktFT4 *)subdiv_cp)->w.rgb0 = rgb;
                                                    __asm__ volatile ("" : : : "memory");
                                                    {
                                                        unsigned int nxt = 9;
                                                        nxt_pkt = (PktFT4 *)subdiv_cp + 1;
                                                        ((PktFT4 *)subdiv_cp)->w.len = nxt;
                                                        nxt = (unsigned int)nxt_pkt << 8;
                                                        SWL_OFF(nxt, (PktFT4 *)subdiv_cp, 2);
                                                    }
                                                    thresh = sc->u184.subdiv_thresh;
                                                    GTE_MFC2(24, child_opz);
                                                    GTE_SWC2(12, ((PktFT4 *)subdiv_cp)->w.xy3);
                                                    opz1 -= child_opz;
                                                    GTE_SWC2(13, ((PktFT4 *)subdiv_cp)->w.xy1);
                                                    if (opz1 < 0) opz1 = -opz1;
                                                    GTE_SWC2(14, ((PktFT4 *)subdiv_cp)->w.xy2);
                                                    thresh = thresh < opz1;
                                                    pstack[4] = q0;
                                                    thresh &= md;
                                                    if (thresh != 0) {
                                                        goto ft4_subdiv_push;
                                                    }
                                                    sc->subdiv_last = subdiv_cp;
                                                    sc->clip_pkt_out = nxt_pkt;
                                                }
                                            }
                                        }
                                    }
                                        }
                                        depth--;
                                        pass_md = sc->subdiv_idx[depth];
                                        pstack -= 4;
                                        vpool -= 5;
                                    } while (depth >= 0);
                                }
                                COURSE_CLIP_OT_LINK_CHAIN(sc);
                            }
                        }
                    }

                    pkt = (PktFT4 *)sc->clip_pkt_out;
                }
                                                pass_24_u = (unsigned int)ctx->poly_ptr;
                                                pass_count_g4_ft4 = ctx->save_count;
                                                pass_ft4_hdr_ot_bias = ctx->save_hdr;
                                                pass_v_25 = ctx->save_v0;
                                                pass_ot = ctx->save_v1;
                                                pass_v1 = ctx->save_v2;
                                                }
                                            } else {
                                                pkt->p.tag = 0x09000000;
                                                pkt->w.uv0_clut = uv0;
                                                pkt->w.uv1_tpage = uv1;
                                                pkt->w.uv3_pad = uv2;
                                                SWL_OFF(uv2, pkt, 29);
                                                GTE_SWC2_V(22, pkt->p.r0);
                                                GTE_SWC2_V(12, pkt->p.x3);
                                                GTE_SWC2_V(13, pkt->p.x0);
                                                GTE_SWC2_V(14, pkt->p.x2);
                                                ADD_PRIM(ot_e, pkt);
                                                pkt++;
                                            }
                                        }
                                    }
                   } while (pass_24_u = (unsigned int)((CoursePolyF4 *)pass_24_u + 1), pass_count_g4_ft4 != 0);      }
        pass_w1_17 = (unsigned int)(ctx->mesh);
        ctx->poly_ptr = (void *)pass_24_u;
        ctx->pkt = pkt;
    }
    /* 7. POLY_GT3 */
    {
        CoursePolyG3 *poly;
        pass_24_u = ((CourseMesh *)pass_w1_17)->n_gt3;
        poly = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)pass_24_u != 0) {
            PktGT3 *pkt = (PktGT3 *)ctx->pkt;
            unsigned int idx;
            hdr_shared = poly->hdr;
            verts_shared = ctx->verts;
            idx = (hdr_shared & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (hdr_shared >> 6) & 0xff8; pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            idx = (hdr_shared >> 15) & 0xff8; pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
            for (; pass_24_u != 0; poly++) {                    int near_z; int sz1, sz2, sz3, cull, cmp;
                    int opz;
                    int ot_bias;
                    int shift;
                    unsigned int *ot_e;
                    GTE_LOAD_V012((SVECTOR *)pass_v1, pass_v_25, pass_v1_v2);
                    pass_24_u--;
                    pass_cur_hdr = hdr_shared;
                    GTE_RTPT();
                    hdr_shared = poly[1].hdr;
                    pass_w1_17 = poly->w1;
                    idx = (hdr_shared & 0x1ff) << 3;
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts_shared = ctx->verts;
                    near_z = ctx->near_z;
                    shift = ctx->pos_shift;
                    pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (hdr_shared >> 6) & 0xff8;
                    pass_v1 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    idx = (hdr_shared >> 15) & 0xff8;
                    pass_v1_v2 = COURSE_CLIP_VERT_AT_OFF(verts_shared, idx);
                    pass_scr_w_gt3_flg = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    ot_bias = pass_cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= near_z) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)pass_cur_hdr;
                        if (pass_scr_w_gt3_flg < 0) {
                            cull = 0;
                            if ((int)pass_cur_hdr < 0) {
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            CourseTexEntry *te;
                            unsigned int *uvp;
                            unsigned int c0;
                            unsigned int uv0, uv1, uv2;
                            CourseTexEntry *tt;
                            sz1 >>= shift;
                            nofog &= pass_w1_17;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            tt = ctx->tex_table;
                            te = &tt[(pass_w1_17 << 9) >> 18];
                            {
                                unsigned int ath;
                                if (opz < 0) opz = -opz;
                                ath = te->area_thresh;
                                __asm__ volatile ("" : "=r"(ath) : "0"(ath));
                                ot_bias += sz1;
                                uvp = te->lo;
                                if (ath < (unsigned int)opz) {
                                    uvp = te->hi;
                                }
                            }
                            GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.clip.v[2].scr.sxy);
                            c0 = *(volatile unsigned int *)&poly->rgb0;
                            COURSE_CLIP_LD_G3_RGB_DP(poly, c0, fog);
                            ot_e = (unsigned int *)pass_ot + ot_bias;
                            GTE_DPCT();
                            BBOX3_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy,
                                        pass_scr_w_gt3_flg, continue);
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            uv2 = uvp[2];
                            if (pass_scr_w_gt3_flg < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_24_u;
                                ctx->save_hdr = hdr_shared;
                                ctx->save_v0 = pass_v_25;
                                ctx->save_v1 = (SVECTOR *)pass_v1;
                                ctx->save_v2 = pass_v1_v2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.clip_nverts = 3;
                                ctx->clip_tex.word = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                ctx->scratch.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                                GTE_SWC2_V(20, ctx->clip_rgb);
                                GTE_SWC2_V(20, ctx->scratch.clip.v[0].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[2].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                clip_poly_gt(ctx);
                                pkt = (PktGT3 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG3 *)ctx->poly_ptr;
                                pass_24_u = ctx->save_count;
                                hdr_shared = ctx->save_hdr;
                                pass_v_25 = ctx->save_v0;
                                pass_v1 = ctx->save_v1;
                                pass_v1_v2 = ctx->save_v2;
                            } else {
                                pkt->p.tag = 0x09000000;
                                pkt->w.uv0_clut = uv0;
                                pkt->w.uv1_tpage = uv1;
                                pkt->w.uv2_pad = uv2;
                                GTE_SWC2_V(20, pkt->p.r0);
                                GTE_SWC2_V(21, pkt->p.r1);
                                GTE_SWC2_V(22, pkt->p.r2);
                                GTE_SWC2_V(12, pkt->p.x1);
                                GTE_SWC2_V(13, pkt->p.x0);
                                GTE_SWC2_V(14, pkt->p.x2);
                                ADD_PRIM(ot_e, pkt);
                                pkt++;
                            }
                        }
                    }
            }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 8. POLY_GT4 */
    {
        CoursePolyG4 *poly;
        int count;
        count = ((CourseMesh *)pass_w1_17)->n_gt4;
        poly = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseMesh *)pass_w1_17;
        if ((unsigned short)count != 0) {
            PktGT4 *pkt = (PktGT4 *)ctx->pkt;
            SVECTOR *verts = ctx->verts;
            unsigned int idx;
            SVECTOR *v1;
            pass_hdr_nofog = poly->hdr;
            idx = (pass_hdr_nofog & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (pass_hdr_nofog >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (pass_hdr_nofog >> 15) & 0xff8; pass_19_f3_ft4 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            if (count != 0) {
                do {
                    int sz2;
                    int rtps_flag, sz1, sz3, sz4, cull, cmp;
                    int near_z;
                    int ot_bias;
                                        unsigned int v3_w0;
                    unsigned int v3_w1;
                    unsigned int *ot_e;
                    GTE_LWC2_V3_SAVE0_POS(v1, (SVECTOR *)pass_19_f3_ft4, pass_v_25, ctx->scratch.clip.v[1].pos);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    pass_subdiv_or_hdr = pass_hdr_nofog;
                    GTE_RTPT();
                    pass_24_u = poly->w1;
                    pass_hdr_nofog = poly[1].hdr;
                    {
                        unsigned int *v3 = (unsigned int *)&verts[pass_24_u & 0x1ff];
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                    GTE_SWC2_V(12, pkt->p.x1);
                    pass_gt4_flg = course_clip_read_flag();
                    near_z = ctx->near_z;
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    idx = (pass_hdr_nofog & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (pass_hdr_nofog >> 6) & 0xff8; v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, pass_opz_first);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_md = ctx->pos_shift;
                    fog_lut_shared = ctx->fog_lut;
                    GTE_RTPS();
                    cmp = sz1 < sz2;
                    ot_bias = pass_subdiv_or_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (pass_hdr_nofog >> 15) & 0xff8; pass_19_f3_ft4 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    COURSE_CLIP_LD_RGB_READ_FLG_SZ3(poly, rtps_flag, sz4);
                    pass_gt4_flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    GTE_NCLIP();
                    pass_opz_first = -pass_opz_first;
                    if (cmp) sz1 = sz4;
                    if (sz1 >= near_z) {
                        unsigned int nofog = 0x08000000;
                        sz1 >>= pass_md;
                        cull = (int)pass_subdiv_or_hdr & pass_opz_first;
                        pass_ot_22 = ctx->ot;
                        GTE_MFC2(24, near_z);
                        cull &= near_z;
                        if (pass_gt4_flg < 0) {
                            cull = 0;
                            if ((int)pass_subdiv_or_hdr < 0) {
                                COURSE_CLIP_STORE_V12_POS(ctx->scratch.clip.v[2].pos, ctx->scratch.clip.v[0].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            CourseTexEntry *te;
                            unsigned int *uvp;
                            unsigned int c0, c1, c2, c3;
                            unsigned int uv2;
                            unsigned int uv0;
                            unsigned int uv1;
                            CourseTexEntry *tt;
                            nofog &= pass_24_u;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = fog_lut_shared[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, ctx->scratch.clip.v[2].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.clip.v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.clip.v[3].scr.sxy);
                            course_clip_set_ir0(fog);
                            ot_e = pass_ot_22 + ot_bias;
                            GTE_DPCS();
                            {
                                unsigned int ti;
                                tt = ctx->tex_table;
                                ti = pass_24_u << 9;
                                if (pass_opz_first < 0) pass_opz_first = -pass_opz_first;
                                te = &tt[ti >> 18];
                                if (near_z < 0) near_z = -near_z;
                            }
                            {
                                unsigned int ath;
                                ath = te->area_thresh;
                                __asm__ volatile ("" : "=r"(ath) : "0"(ath));
                                sz2 = pass_opz_first + near_z;
                                uvp = te->lo;
                                if (ath < (unsigned int)sz2) {
                                    uvp = te->hi;
                                }
                            }
                            c1 = poly->rgb1;
                            c2 = poly->rgb2;
                            c3 = poly->rgb3;
                            GTE_MFC2(22, c0);
                            course_clip_set_rgb012(c1, c2, c3);
                            ctx->clip_rgb = c0;
                            ctx->scratch.clip.v[0].rgb = c0;
                            GTE_DPCT();
                            pkt->w.rgb0 = c0;
                            BBOX4_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx, ctx->scratch.clip.v[3].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy, ctx->scratch.clip.v[3].scr.c.sy,
                                        pass_gt4_flg, continue);
                            uv2 = uvp[2];
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            if (pass_gt4_flg < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = count;
                                ctx->save_hdr = pass_hdr_nofog;
                                ctx->save_v0 = pass_v_25;
                                ctx->save_v1 = v1;
                                ctx->save_v2 = (SVECTOR *)pass_19_f3_ft4;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.clip_nverts = 4;
                                ctx->clip_tex.word = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                ctx->scratch.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                                uv2 >>= 16;
                                ctx->scratch.clip.v[3].u = ((uv2 << 7) & 0x7f80) | 0x40;
                                ctx->scratch.clip.v[3].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                                GTE_SWC2_V(20, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[2].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[3].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[3].pos, &ctx->scratch.clip.v[2].pos, &ctx->scratch.clip.v[0].pos);
                                clip_poly_gt(ctx);
                                pkt = (PktGT4 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG4 *)ctx->poly_ptr;
                                count = ctx->save_count;
                                pass_hdr_nofog = ctx->save_hdr;
                                pass_v_25 = ctx->save_v0;
                                v1 = ctx->save_v1;
                                pass_19_f3_ft4 = ctx->save_v2;
                            } else {
                                pkt->p.tag = 0x0c000000;
                                pkt->w.uv0_clut = uv0;
                                pkt->w.uv1_tpage = uv1;
                                pkt->w.uv3_pad = uv2;
                                SWL_OFF(uv2, pkt, 37);
                                GTE_SWC2_V(20, pkt->p.r1);
                                GTE_SWC2_V(21, pkt->p.r3);
                                GTE_SWC2_V(22, pkt->p.r2);
                                GTE_SWC2_V(12, pkt->p.x3);
                                GTE_SWC2_V(13, pkt->p.x0);
                                GTE_SWC2_V(14, pkt->p.x2);
                                ADD_PRIM(ot_e, pkt);
                                pkt++;
                            }
                        }
                    }
                       } while (poly++, count != 0);      }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    {
        void *p = draw_course_billboards(ctx, ctx->poly_ptr, ((CourseMesh *)pass_w1_17)->n_billboards);
        draw_course_light_flares(ctx, p, ((CourseMesh *)pass_w1_17)->n_flares);
    }
}
