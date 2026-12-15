#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "camera_view.h"
#include "gte_inline.h"
#include "gt_render.h"
#include "gt_mesh_render.h"
#include "gtmain_internal.h"
#include "scene_mesh_types.h"

#include "clip_poly_ctx.h"

typedef struct {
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

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    unsigned int uv0;
    unsigned int xy1;
    unsigned int uv1;
    unsigned int xy2;
    unsigned int uv2;
} ClipGpuPolyFT3;

typedef struct {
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

#define SMC_CFC2_FLAG(dst) __asm__ volatile ("cfc2 %0, $31" : "=r"(dst))

static inline int smc_ld_v0_rd_opz(unsigned int w0, unsigned int w1)
{
    int opz;
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\t.set reorder" : : "r"(w0));
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %1, $1\n\t"
        "mfc2 %0, $24\n\t"
        ".set reorder"
        : "=r"(opz) : "r"(w1));
    return opz;
}

static inline void smc_ld_rgb_ir0(const void *rgb, int ir0)
{
    __asm__ volatile (
        ".set noreorder\n\t"
        "lwc2 $6, %0\n\t"
        "mtc2 %1, $8\n\t"
        ".set reorder"
        : : "m"(*(const unsigned int *)rgb), "r"(ir0));
}

#define SMC_SWC2_AFTER(reg, mem, dep) \
    __asm__ ("swc2 $" #reg ", %0" : "=m"(mem) : "r"(dep))

static inline void smc_ld_rgb_fifo(unsigned int c1, unsigned int c2, unsigned int c3)
{
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $20\n\t"
        "mtc2 %1, $21\n\t"
        "mtc2 %2, $22\n\t"
        ".set reorder"
        : : "r"(c1), "r"(c2), "r"(c3));
}

static inline void smc_st_clip_v210(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
        "swc2 $4, %4\n\tswc2 $5, %5"
        : "=m"(ctx->vbuf.clip.v[2].pos.w.xy), "=m"(ctx->vbuf.clip.v[2].pos.w.zp),
          "=m"(ctx->vbuf.clip.v[1].pos.w.xy), "=m"(ctx->vbuf.clip.v[1].pos.w.zp),
          "=m"(ctx->vbuf.clip.v[0].pos.w.xy), "=m"(ctx->vbuf.clip.v[0].pos.w.zp));
}

static inline void smc_st_clip_v320(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
        "swc2 $4, %4\n\tswc2 $5, %5"
        : "=m"(ctx->vbuf.clip.v[3].pos.w.xy), "=m"(ctx->vbuf.clip.v[3].pos.w.zp),
          "=m"(ctx->vbuf.clip.v[2].pos.w.xy), "=m"(ctx->vbuf.clip.v[2].pos.w.zp),
          "=m"(ctx->vbuf.clip.v[0].pos.w.xy), "=m"(ctx->vbuf.clip.v[0].pos.w.zp));
}

static inline void smc_st_clip_v20(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
        "swc2 $4, %2\n\tswc2 $5, %3"
        : "=m"(ctx->vbuf.clip.v[2].pos.w.xy), "=m"(ctx->vbuf.clip.v[2].pos.w.zp),
          "=m"(ctx->vbuf.clip.v[0].pos.w.xy), "=m"(ctx->vbuf.clip.v[0].pos.w.zp));
}

static inline void smc_st_subdiv_v210(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
        "swc2 $4, %4\n\tswc2 $5, %5"
        : "=m"(ctx->vbuf.subdiv_v[2].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[2].pos.w.zp),
          "=m"(ctx->vbuf.subdiv_v[1].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[1].pos.w.zp),
          "=m"(ctx->vbuf.subdiv_v[0].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[0].pos.w.zp));
}

static inline void smc_st_subdiv_v320(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
        "swc2 $4, %4\n\tswc2 $5, %5"
        : "=m"(ctx->vbuf.subdiv_v[3].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[3].pos.w.zp),
          "=m"(ctx->vbuf.subdiv_v[2].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[2].pos.w.zp),
          "=m"(ctx->vbuf.subdiv_v[0].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[0].pos.w.zp));
}

static inline void smc_st_subdiv_v20(SceneMeshClippedCtx *ctx)
{
    __asm__ volatile (
        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
        "swc2 $4, %2\n\tswc2 $5, %3"
        : "=m"(ctx->vbuf.subdiv_v[2].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[2].pos.w.zp),
          "=m"(ctx->vbuf.subdiv_v[0].pos.w.xy), "=m"(ctx->vbuf.subdiv_v[0].pos.w.zp));
}

#define SMC_LD_V0_MEM(v) __asm__ volatile ( \
    "lwc2 $0, %0\n\t" \
    "lwc2 $1, %1" \
    : : "m"((v).w.xy), "m"((v).w.zp))

#define SMC_LD_SXY012(xy0, xy1, xy2) __asm__ volatile ( \
    "lwc2 $12, %0\n\t" \
    "lwc2 $13, %1\n\t" \
    "lwc2 $14, %2" \
    : : "m"(xy0), "m"(xy1), "m"(xy2))

static inline int clip_backface_test(SceneMeshClippedCtx *ctx, const SVECTOR *va,
                                     const SVECTOR *vb, const SVECTOR *vc)
{
    int cx = ctx->obj_cam.vx;
    int cy = ctx->obj_cam.vy;
    int cz = ctx->obj_cam.vz;
    int r0, r1, r2;
    {
        int ax = va->vx;
        int ay = va->vy;
        int az, dx, t, dz;
        int bx, bz;
        ax -= cx;
        __asm__ volatile ("ctc2 %0, $0" : : "r"(ax));
        ay -= cy;
        az = va->vz;
        __asm__ volatile ("ctc2 %0, $2" : : "r"(ay));
        dx = vc->vx;
        az -= cz;
        __asm__ volatile ("ctc2 %0, $4" : : "r"(az));
        dx -= cx;
        t = vc->vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(dx));
        dz = vc->vz;
        t -= cy;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(t));
        dz -= cz;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(dz));
        bx = vb->vx;
        t = vb->vy;
        GTE_OP0();
        bz = vb->vz;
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
    __asm__ volatile ("ctc2 %0, $16" : : "r"((cx & 0xfff) | ((cy & 0xfff) << 16)));
    cx >>= 12;
    cy >>= 12;
    __asm__ volatile ("ctc2 %0, $17" : : "r"((cz & 0xfff) | ((cx & 0xfff) << 16)));
    cz >>= 12;
    cx >>= 12;
    __asm__ volatile ("ctc2 %0, $18" : : "r"((cy & 0xfff) | ((cz & 0xfff) << 16)));
    cy >>= 12;
    cz >>= 12;
    __asm__ volatile ("ctc2 %0, $19" : : "r"((cx & 0xffff) | (cy << 16)));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(cz));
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

#define SMC_TRI_MINMAX_Z(minz, maxz, z1, z2, nofog, w1) { \
    int _c1, _c2; \
    maxz = minz; \
    _c1 = (z1) < minz; _c2 = minz < (z1); \
    if (_c1) minz = (z1); \
    if (_c2) maxz = (z1); \
    _c1 = (z2) < minz; _c2 = maxz < (z2); \
    if (_c1) minz = (z2); \
    (nofog) = (w1) & 0x400; \
    if (_c2) maxz = (z2); \
}

#define SMC_QUAD_MINMAX_Z_B(minz, maxz, z1, z2, neg_var) { \
    int _c1, _c2; \
    maxz = minz; \
    _c1 = (z1) < minz; _c2 = minz < (z1); \
    if (_c1) minz = (z1); \
    if (_c2) maxz = (z1); \
    _c1 = (z2) < minz; _c2 = maxz < (z2); \
    if (_c1) minz = (z2); \
    neg_var = -(neg_var); \
    if (_c2) maxz = (z2); \
}

#define SMC_QUAD_MINMAX_Z(minz, maxz, z1, z2, neg_var) do { \
    int _c1, _c2; \
    maxz = minz; \
    _c1 = (z1) < minz; _c2 = minz < (z1); \
    if (_c1) minz = (z1); \
    if (_c2) maxz = (z1); \
    _c1 = (z2) < minz; _c2 = maxz < (z2); \
    if (_c1) minz = (z2); \
    neg_var = -(neg_var); \
    if (_c2) maxz = (z2); \
} while (0)

#define SMC_BBOX3_CHECK_CAP(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, cx, cy, on_reject) { \
    int cur_val, cmp_val, c2, x2; \
    { \
        int minv, maxv; \
        minv = (sx0); cur_val = (sx1); x2 = (sx2); \
        maxv = minv; \
        cmp_val = cur_val < minv; c2 = minv < cur_val; \
        if (cmp_val) minv = cur_val; if (c2) maxv = cur_val; \
        cmp_val = x2 < minv; c2 = maxv < x2; \
        if (cmp_val) minv = x2; (cx) = 1023; if (c2) maxv = x2; \
        { \
            int lim = (ctx)->scr_w; \
            int span = maxv - minv; \
            if (maxv <= 0) on_reject; \
            { int _ok = minv < lim; if (!_ok) on_reject; } \
            { int _d = (cx) - span; flg |= _d; } \
        } \
    } \
    { \
        int c1, maxv, lim, span; \
        cur_val = (sy0); cmp_val = (sy1); x2 = (sy2); \
        maxv = cur_val; \
        c1 = cmp_val < cur_val; c2 = cur_val < cmp_val; \
        if (c1) cur_val = cmp_val; if (c2) maxv = cmp_val; \
        c1 = x2 < cur_val; c2 = maxv < x2; \
        if (c1) cur_val = x2; (cy) = 511; if (c2) maxv = x2; \
        lim = (ctx)->scr_h; span = maxv - cur_val; \
        if (maxv <= 0 || cur_val >= lim) on_reject; \
        flg |= ((cy) - span); \
    } \
}

#define SMC_BBOX3_CHECK(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) { int _cap; SMC_BBOX3_CHECK_CAP(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, _cap, _cap, on_reject); }
#define SMC_BBOX3_CHECK_SPLIT(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) { int _cx, _cy; SMC_BBOX3_CHECK_CAP(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, _cx, _cy, on_reject); }

#define SMC_BBOX3_CHECK_FT3(ctx, sx0, sx1, sx2, sy0, sy1, sy2, flg, opz_abs, on_reject) { \
    int minv, x1, c2, x2; \
    int lim, span, cap; \
    { int c1, maxv; \
      minv = (sx0); x1 = (sx1); x2 = (sx2); maxv = minv; \
      c1 = x1 < minv; c2 = minv < x1; \
      if (c1) minv = x1; if (c2) maxv = x1; \
      c1 = x2 < minv; c2 = maxv < x2; \
      if (c1) minv = x2; cap = 1023; if (c2) maxv = x2; \
      lim = (ctx)->scr_w; span = maxv - minv; \
      if (maxv <= 0 || minv >= lim) on_reject; \
      flg |= (cap - span); } \
    { int c1, maxv; \
      minv = (sy0); x1 = (sy1); x2 = (sy2); maxv = minv; \
      c1 = x1 < minv; c2 = minv < x1; \
      if (c1) minv = x1; if (c2) maxv = x1; \
      c1 = x2 < minv; c2 = maxv < x2; \
      if (c1) minv = x2; cap = 511; if (c2) maxv = x2; \
      lim = (ctx)->scr_h; span = maxv - minv; \
      if (maxv <= 0 || minv >= lim) on_reject; \
      minv = (opz_abs) < 800; \
      if (!minv) flg = -1; \
      flg |= (cap - span); } \
}

#define SMC_BBOX4_CHECK_Y(ctx, sy0, sy1, sy2, sy3, flg, on_reject) { \
    int _bmin, _bx1, _bc1, _bx2, _bmax, _bc2; \
    int _blim, _bspan, _bcap; \
    _bmin = (sy0); _bx1 = (sy1); _bmax = _bmin; \
    _bc1 = _bx1 < _bmin; _bc2 = _bmin < _bx1; \
    if (_bc1) _bmin = _bx1; \
    _bx2 = (sy2); \
    if (_bc2) _bmax = _bx1; \
    _bc1 = _bx2 < _bmin; _bc2 = _bmax < _bx2; \
    if (_bc1) _bmin = _bx2; \
    _bx1 = (sy3); \
    if (_bc2) _bmax = _bx2; \
    _bc1 = _bx1 < _bmin; _bc2 = _bmax < _bx1; \
    if (_bc1) _bmin = _bx1; \
    _bcap = 511; \
    if (_bc2) _bmax = _bx1; \
    _blim = (ctx)->scr_h; _bspan = _bmax - _bmin; \
    if (_bmax <= 0 || _bmin >= _blim) on_reject; \
    flg |= (_bcap - _bspan); \
}

#define SMC_BBOX4_CHECK(ctx, sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) { \
    { \
        int _bmin, _bx1, _bc1, _bx2, _bmax, _bc2; \
        int _blim, _bspan, _bcap; \
        _bmin = (sx0); _bx1 = (sx1); _bmax = _bmin; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmin < _bx1; \
        if (_bc1) _bmin = _bx1; \
        _bx2 = (sx2); \
        if (_bc2) _bmax = _bx1; \
        _bc1 = _bx2 < _bmin; _bc2 = _bmax < _bx2; \
        if (_bc1) _bmin = _bx2; \
        _bx1 = (sx3); \
        if (_bc2) _bmax = _bx2; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmax < _bx1; \
        if (_bc1) _bmin = _bx1; \
        _bcap = 1023; \
        if (_bc2) _bmax = _bx1; \
        _blim = (ctx)->scr_w; _bspan = _bmax - _bmin; \
        if (_bmax <= 0 || _bmin >= _blim) on_reject; \
        flg |= (_bcap - _bspan); \
    } \
    SMC_BBOX4_CHECK_Y(ctx, sy0, sy1, sy2, sy3, flg, on_reject); \
}

/* Per-vertex subdivision flag set when GTE RTPS overflow/error flag (sflg) < 0. */
#define SUBDIV_VERT_PROJ_OVERFLOW 0x20

static inline void subdiv_ft4_clipped(SceneMeshClippedCtx *ctx)
{
    int max_z;
    SceneSubdivVert *vpool;
    int depth;
    SceneSubdivVert **pstack;
    int and_flags;
    int min_z;
    int near_z0;
    int n;
    int sflg_i;
    ClipGpuPolyFT4 *spkt;

    SMC_LD_V0_MEM(ctx->vbuf.subdiv_v[0].pos);
    {
        int scr_w;
        int scr_h;
        int ir3;
        unsigned int srgb;
        void *p;
        and_flags = 0xffff;
        vpool = ctx->vbuf.subdiv_v;
        GTE_RTPS();
        ir3 = (int)0xf7ffffff;
        max_z = 0;
        min_z = 0;
        n = 4;
        near_z0 = ctx->near_z;
        scr_w = ctx->scr_w;
        scr_h = ctx->scr_h;
        p = ctx->clip_pkt;
        srgb = ctx->clip_rgb;
        ctx->subdiv_stk[1] = vpool + 1;
        ctx->subdiv_stk[2] = vpool + 2;
        ctx->subdiv_stk[0] = vpool;
        ctx->subdiv_stk[3] = vpool + 3;
        ctx->subdiv_last = p;
        ctx->clip_pkt_out = p;
        ctx->subdiv_rgb = srgb & (unsigned int)ir3;
        do {
            int sx, sy, f, c;
            SMC_CFC2_FLAG(sflg_i);
            GTE_SWC2_V(14, vpool->sxy.w);
            GTE_MFC2(11, ir3);
            SMC_LD_V0_MEM(vpool[1].pos);
            sx = vpool->sxy.s.sx;
            sy = vpool->sxy.s.sy;
            GTE_RTPS();
            n--;
            f = ir3 < near_z0;
            if (sx < 0) f |= 2;
            c = scr_w < sx;
            f |= c << 2;
            if (sy < 0) f |= 8;
            c = scr_h < sy;
            f |= c << 4;
            if (sflg_i < 0) f |= SUBDIV_VERT_PROJ_OVERFLOW;
            {
                int c_max;
                unsigned int fm;
                c_max = f;
                vpool->flags = c_max;
                fm = c_max & 0xffff;
                {
                    int c_min = ir3 < min_z;
                    if (c_min) min_z = ir3;
                }
                {
                    c_max = max_z < ir3;
                    and_flags &= fm;
                    if (c_max) max_z = ir3;
                }
            }
            vpool++;
        } while (n != 0);
    }
    {
        int chk;
        n = ctx->subdiv_max_depth;
        depth = 0;
        chk = and_flags & 0x1f;
        if (chk == 0) {
            chk = max_z - min_z;
            n++;
            chk >>= n;
            chk = max_z - chk;
            pstack = ctx->subdiv_stk;
            if (chk >= near_z0) {
            ft4_subdiv_top:
                {
                    SceneSubdivVert *a, *d, *b, *c;
                    int sub_w, sub_h, near_z2, sub_n;
                    b = pstack[1]; c = pstack[2]; a = pstack[0]; d = pstack[3];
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
                    SMC_LD_V0_MEM(vpool[0].pos);
                    sub_w = ctx->scr_w;
                    sub_h = ctx->scr_h;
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
                    near_z2 = ctx->near_z;
                    sub_n = 5;
                    do {
                        int sflg, sz, sx, sy, f, cmp;
                        SMC_CFC2_FLAG(sflg);
                        GTE_SWC2_V(14, vpool->sxy.w);
                        GTE_MFC2(11, sz);
                        SMC_LD_V0_MEM(vpool[1].pos);
                        sx = vpool->sxy.s.sx;
                        sy = vpool->sxy.s.sy;
                        GTE_RTPS();
                        sub_n--;
                        f = sz < near_z2;
                        if (sx < 0) f |= 2;
                        cmp = sub_w < sx;
                        f |= cmp << 2;
                        if (sy < 0) f |= 8;
                        cmp = sub_h < sy;
                        f |= cmp << 4;
                        if (sflg < 0) f |= SUBDIV_VERT_PROJ_OVERFLOW;
                        vpool->flags = f;
                        vpool++;
                    } while (sub_n != 0);
                    vpool -= 5;
                }
                {
                    unsigned int tpage_hi, clut_hi;
                    spkt = (ClipGpuPolyFT4 *)ctx->clip_pkt_out;
                    LOAD_SUBDIV_TEX(tpage_hi, clut_hi, ctx->clip_tex);
                    sflg_i = 3;
                    do {
                        SceneSubdivVert *vb = pstack[1];
                        SceneSubdivVert *va = pstack[0];
                        SceneSubdivVert *vc = &vpool[1];
                        if (sflg_i == 0) vb = pstack[-3];
                        sflg_i--;
                        if (((va->flags | vb->flags | vc->flags) & SUBDIV_VERT_PROJ_OVERFLOW) == 0) {
                            int sopz;
                            unsigned int sub_uv_tail;
                            int pkt_len_ft;
                            ClipGpuPolyFT3 *nxt_pkt;
                            unsigned int srgb;
                            SMC_LD_SXY012(va->sxy.w, vb->sxy.w, vc->sxy.w);
                            pkt_len_ft = 7;
                            nxt_pkt = ((ClipGpuPolyFT3 *)spkt) + 1;
                            GTE_NCLIP();
                            srgb = ctx->subdiv_rgb;
                            LWR_OFF(clut_hi, va, 2);
                            spkt->rgb0 = srgb;
                            LWR_OFF(tpage_hi, vb, 2);
                            spkt->uv0 = clut_hi;
                            LWR_NEW(sub_uv_tail, vc, 2);
                            spkt->uv1 = tpage_hi;
                            spkt->uv2 = sub_uv_tail;
                            GTE_MFC2(24, sopz);
                            GTE_SWC2(12, spkt->xy0);
                            GTE_SWC2(13, spkt->xy1);
                            if (sopz != 0) {
                                unsigned int nxt;
                                GTE_SWC2(14, spkt->xy2);
                                nxt = (unsigned int)nxt_pkt << 8;
                                setlen(spkt, pkt_len_ft);
                                SWL_OFF(nxt, spkt, 2);
                                ctx->subdiv_last = spkt;
                                spkt = (ClipGpuPolyFT4 *)nxt_pkt;
                            }
                        }
                        vpool++;
                        pstack++;
                    } while (sflg_i >= 0);
                    ctx->clip_pkt_out = spkt;
                    pstack -= 4;
                    vpool -= 4;
                }
                {
                    int prev;
                    and_flags = 3;
                    goto ft4_subdiv_next_child;
                ft4_subdiv_child_loop:
                    {
                        SceneSubdivVert *q0, *q1, *q2, *q3;
                        int f0, f1, f2, f3;
                        prev &= 3;
                        if ((and_flags & 1) == 0) {
                            q0 = pstack[and_flags];
                            q1 = &vpool[and_flags + 1];
                            q2 = &vpool[0];
                            q3 = &vpool[prev + 1];
                        } else {
                            q0 = &vpool[prev + 1];
                            q1 = pstack[and_flags];
                            q2 = &vpool[and_flags + 1];
                            q3 = &vpool[0];
                        }
                        f0 = (unsigned short)q0->flags;
                        f1 = (unsigned short)q1->flags;
                        f2 = (unsigned short)q2->flags;
                        f3 = (unsigned short)q3->flags;
                        and_flags--;
                        if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {
                            int any_ovf;
                            int can_sub;
                            max_z = ctx->subdiv_max_depth;
                            any_ovf = (f0 | f1 | f2 | f3) & SUBDIV_VERT_PROJ_OVERFLOW;
                            can_sub = depth < max_z;
                            if (any_ovf != 0) {
                                pstack[4] = q0;
                                if (can_sub) {
                                ft4_subdiv_push:
                                    vpool += 5;
                                    pstack += 4;
                                    ctx->subdiv_idx[depth++] = and_flags;
                                    pstack[1] = q1;
                                    pstack[2] = q2;
                                    pstack[3] = q3;
                                    goto ft4_subdiv_top;
                                }
                            } else {
                                unsigned int uv0, uv1, uv2, uv3;
                                int sopz1;
                                int sopz2;
                                SMC_LD_SXY012(q1->sxy.w, q0->sxy.w, q2->sxy.w);
                                spkt = (ClipGpuPolyFT4 *)ctx->clip_pkt_out;
                                LWL_OFF(uv0, ctx, 165);
                                GTE_NCLIP();
                                uv1 = ctx->clip_tex;
                                LWR_OFF(uv0, q1, 2);
                                LWR_OFF(uv1, q0, 2);
                                spkt->uv0 = uv0;
                                LWR_NEW(uv2, q2, 2);
                                spkt->uv1 = uv1;
                                LWR_NEW(uv3, q3, 2);
                                spkt->uv2 = uv2;
                                {
                                    unsigned int rgb;
                                    unsigned int xy1;
                                    ClipGpuPolyFT4 *nxt_pkt;
                                    int thresh;
                                    GTE_MFC2(24, sopz1);
                                    GTE_LWC2(12, q3->sxy.w);
                                    spkt->uv3 = uv3;
                                    rgb = ctx->clip_rgb;
                                    xy1 = q1->sxy.w;
                                    GTE_NCLIP();
                                    spkt->xy0 = xy1;
                                    spkt->rgb0 = rgb;
                                    /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                                    __asm__ volatile ("" : : : "memory");
                                    {
                                        int pkt_len_quad = 9;
                                        nxt_pkt = spkt + 1;
                                        setlen(spkt, pkt_len_quad);
                                    }
                                    {
                                        unsigned int nxt = (unsigned int)nxt_pkt << 8;
                                        SWL_OFF(nxt, spkt, 2);
                                    }
                                    thresh = ctx->clip_or_subdiv.subdiv_thresh;
                                    GTE_MFC2(24, sopz2);
                                    GTE_SWC2(12, spkt->xy3);
                                    sopz1 -= sopz2;
                                    GTE_SWC2(13, spkt->xy1);
                                    if (sopz1 < 0) sopz1 = -sopz1;
                                    GTE_SWC2_V(14, spkt->xy2);
                                    thresh = thresh < sopz1;
                                    pstack[4] = q0;
                                    thresh &= can_sub;
                                    if (thresh != 0)
                                        goto ft4_subdiv_push;
                                    ctx->subdiv_last = spkt;
                                    ctx->clip_pkt_out = nxt_pkt;
                                }
                            }
                        }
                    }
                ft4_subdiv_next_child:
                    prev = and_flags - 1;
                    if (and_flags >= 0) goto ft4_subdiv_child_loop;
                    depth--;
                    and_flags = ctx->subdiv_idx[depth];
                    pstack -= 4;
                    vpool -= 5;
                    if (depth >= 0) goto ft4_subdiv_next_child;
                }
                {
                    unsigned int *sot = (unsigned int *)ctx->clip_ot;
                    void *head = ctx->clip_pkt;
                    void *end = ctx->clip_pkt_out;
                    void *last = ctx->subdiv_last;
                    if (head != end) {
                        unsigned int hsh = (unsigned int)head << 8;
                        unsigned int ot_val;
                        LWL_OFF(ot_val, sot, 2);
                        SWL_OFF(hsh, sot, 2);
                        SWL_OFF(ot_val, last, 2);
                    }
                }
            }
        }
    }
}

CourseMesh *draw_scene_mesh_clipped(SceneMeshClippedCtx *ctx, CourseMesh *mesh)
{
    int nofog_spill;
    unsigned int first_vertex_offset;
    unsigned int *quad_ot;
    Vec3Word *textured_v2;
    Vec3Word *textured_v1;
    Vec3Word *textured_v0;
    int pass_z;
    int tri_depth;
    unsigned short *quad_fog_lut;
    int pass_r10;
    ScenePolyGT3 *gt3_poly;
    int pass_flg;
    unsigned char *ot_shared;
    int pass_flg_shift;
    unsigned int tri_w1;
    int pass_v3_w1;
    int pass_r25;
    int pass_r24;
    int pass_poly_cnt;
    int quad_rtpt_flags;
    unsigned int pass_cur_hdr_slot;
    int pass_r8;
    int pass_r7;
    int pass_r6;
    int pass_r12;
    unsigned char *quad_cursor;
    unsigned int pass_r14;
    unsigned int quad_rgb3;
    int quad_depth3;

    /* 1. POLY_F3 */
    {
        unsigned char *packet;
        unsigned char *vertex_bytes;
        unsigned int ot_offset;
        ScenePolyF3 *poly = (ScenePolyF3 *)ctx->poly_ptr;
        pass_r24 = mesh->n_f3;
        if ((unsigned short)pass_r24 != 0) {
            unsigned int hdr;
            unsigned char *vert0;
            unsigned char *vert1;
            packet = (unsigned char *)ctx->pkt;
            hdr = poly->hdr;
            vertex_bytes = ctx->verts.b;
            vert0 = vertex_bytes + ((hdr & 0x3ff) << 3);
            vert1 = vertex_bytes + ((hdr >> 7) & 0x1ff8);
            {
                unsigned int o2 = (hdr >> 17) & 0x1ff8;
                pass_r25 = (int)vertex_bytes + o2;
            }
            for (; pass_r24 != 0; poly++) {
                int minz, sz2, sz3, cull, ot_bias;
                int maxz;
                int hdr_sh;
                unsigned int cur_hdr;
                unsigned int nofog;
                GTE_LOAD_V012(((unsigned char *)pass_r25), vert1, vert0);
                pass_r24--;
                cur_hdr = hdr;
                GTE_RTPT();
                hdr = poly[1].hdr;
                tri_w1 = poly->flags;
                {
                    unsigned int o2;
                    first_vertex_offset = (hdr & 0x3ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(first_vertex_offset) : "0"(first_vertex_offset));
                    hdr_sh = (int)(cur_hdr << 1);
                    vertex_bytes = ctx->verts.b;
                    pass_r10 = ctx->near_z;
                    vert0 = vertex_bytes + first_vertex_offset;
                    vert1 = vertex_bytes + ((hdr >> 7) & 0x1ff8);
                    o2 = (hdr >> 17) & 0x1ff8;
                    pass_r25 = (int)vertex_bytes + o2;
                }
                SMC_CFC2_FLAG(pass_flg_shift);
                GTE_MFC2(17, minz);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot_bias = (hdr_sh >> 31) & 0x60;
                GTE_NCLIP();
                SMC_TRI_MINMAX_Z(minz, maxz, sz2, sz3, nofog, tri_w1);
                GTE_MFC2(24, cull);
                {
                    int lt = maxz < pass_r10;
                    SMC_SWC2_AFTER(12, ctx->vbuf.clip.v[2].sxy.w, lt);
                    if (!lt) {
                        cull &= (int)cur_hdr;
                        if (pass_flg_shift < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                smc_st_clip_v210(ctx);
                                cull = clip_backface_test(ctx,
                                                          &ctx->vbuf.clip.v[1].pos.s,
                                                          &ctx->vbuf.clip.v[0].pos.s,
                                                          &ctx->vbuf.clip.v[2].pos.s);
                            }
                        }
                        GTE_SWC2(13, ctx->vbuf.clip.v[1].sxy.w);
                        if (cull >= 0) {
                            int sh = ctx->pos_shift;
                            int fog;
                            tri_depth = maxz << sh;
                            if (hdr_sh >= 0) tri_depth = minz << sh;
                            tri_depth >>= 13;
                            {
                                int lt4k = tri_depth < 4096;
                                SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[0].sxy.w, lt4k);
                                if (!lt4k) tri_depth = 4095;
                            }
                            fog = 0;
                            if (nofog == 0)
                                fog = ctx->fog_lut[tri_depth];
                            smc_ld_rgb_ir0(&poly->rgb, fog);
                            ot_shared = ctx->ot.b;
                            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                            __asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));
                            ot_bias += tri_depth;
                            GTE_DPCS();
                            ot_offset = (unsigned int)ot_bias << 2;
                            pass_r10 = (int)(ot_shared + ot_offset);
                            SMC_BBOX3_CHECK(ctx,
                                        ctx->vbuf.clip.v[0].sxy.s.sx,
                                        ctx->vbuf.clip.v[1].sxy.s.sx,
                                        ctx->vbuf.clip.v[2].sxy.s.sx,
                                        ctx->vbuf.clip.v[0].sxy.s.sy,
                                        ctx->vbuf.clip.v[1].sxy.s.sy,
                                        ctx->vbuf.clip.v[2].sxy.s.sy,
                                        pass_flg_shift, continue);
                            if (pass_flg_shift < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_r24;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = vert0;
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = ((unsigned char *)pass_r25);
                                ctx->clip_ot = ((void *)pass_r10);
                                ctx->clip_pkt = ((POLY_F3 *)packet);
                                ctx->clip_or_subdiv.clip_nverts = 3;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                smc_st_clip_v210(ctx);
                                clip_poly_flat(ctx);
                                packet = (unsigned char *)ctx->clip_pkt_out;
                                poly = (ScenePolyF3 *)ctx->poly_ptr;
                                pass_r24 = ctx->save_count;
                                hdr = ctx->save_hdr;
                                vert0 = ctx->save_v0;
                                vert1 = ctx->save_v1;
                                pass_r25 = (int)ctx->save_v2;
                            } else {
                                ((POLY_F3 *)packet)->tag = 0x04000000;
                                ADD_PRIM(((void *)pass_r10), ((POLY_F3 *)packet));
                                GTE_SWC2_V(12, ((POLY_F3 *)packet)->x2);
                                GTE_SWC2_V(13, ((POLY_F3 *)packet)->x1);
                                GTE_SWC2_V(14, ((POLY_F3 *)packet)->x0);
                                GTE_SWC2_V(22, ((POLY_F3 *)packet)->r0);
                                packet += sizeof(POLY_F3);
                            }
                        }
                    }
                }
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = ((POLY_F3 *)packet);
        }
    }

    /* 2. POLY_F4 */
    {
        ScenePolyF4 *poly = (ScenePolyF4 *)ctx->poly_ptr;
        pass_r25 = mesh->n_f4;
        if ((unsigned short)pass_r25 != 0) {
            unsigned int hdr;
            Vec3Word *verts, *vert0, *vert1;
            pass_cur_hdr_slot = (unsigned int)ctx->pkt;
            hdr = poly->hdr;
            verts = ctx->verts.v;
            vert0 = &verts[hdr & 0x3ff];
            vert1 = &verts[(hdr >> 10) & 0x3ff];
            pass_poly_cnt = (int)&verts[(hdr >> 20) & 0x3ff];
            for (; pass_r25 != 0; poly++) {
                /* kept: GCC 2.7.2 global-alloc reassigns $s1 across 386 insns when unpinned. */
                register int rtpt_flag __asm__("$17");
                int rtps_flag;
                int minz;
                int maxz;
                unsigned int cur_hdr, nofog;
                unsigned int w1;
                unsigned short *fog_lut;
                void *ot_e;
                int opz1, opz2, sz4, cull;
                Vec3Word *vert3;
                GTE_LWC2_V3_SAVE0(vert1, ((Vec3Word *)pass_poly_cnt), vert0, ctx->vbuf.clip.v[1].pos.w.xy, ctx->vbuf.clip.v[1].pos.w.zp);
                verts = ctx->verts.v;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_hdr = hdr;
                GTE_RTPT();
                w1 = poly->w1;
                hdr = poly[1].hdr;
                vert3 = &verts[w1 & 0x3ff];
                pass_z = vert3->w.xy;
                pass_v3_w1 = vert3->w.zp;
                GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sxy.w);
                GTE_SWC2_V(12, ((POLY_F4 *)pass_cur_hdr_slot)->x1);
                SMC_CFC2_FLAG(rtpt_flag);
                pass_flg = ctx->near_z;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ volatile ("" : "=r"(pass_flg) : "0"(pass_flg));
                pass_r25--;
                GTE_NCLIP();
                vert0 = &verts[hdr & 0x3ff];
                vert1 = &verts[(hdr >> 10) & 0x3ff];
                opz1 = smc_ld_v0_rd_opz(pass_z, pass_v3_w1);
                GTE_MFC2(17, minz);
                GTE_MFC2(18, pass_v3_w1);
                GTE_MFC2(19, quad_depth3);
                pass_r24 = (int)(cur_hdr << 1);
                nofog = w1 & 0x400;
                GTE_RTPS();
                pass_poly_cnt = (int)&verts[(hdr >> 20) & 0x3ff];
                SMC_QUAD_MINMAX_Z(minz, maxz, pass_v3_w1, quad_depth3, opz1);
                SMC_CFC2_FLAG(rtps_flag);
                GTE_MFC2(19, sz4);
                pass_flg_shift = ctx->pos_shift;
                fog_lut = ctx->fog_lut;
                GTE_NCLIP();
                if (maxz < sz4) maxz = sz4;
                if (sz4 < minz) minz = sz4;
                {
                    int lt = maxz < pass_flg;
                    pass_flg = rtpt_flag | rtps_flag;
                    if (!lt) {
                        GTE_MFC2(24, opz2);
                        GTE_SWC2_V(12, ctx->vbuf.clip.v[2].sxy.w);
                        opz1 &= opz2;
                        cull = opz1 & (int)cur_hdr;
                        if (pass_flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                smc_st_clip_v20(ctx);
                                cull = clip_backface_test(ctx,
                                                          &ctx->vbuf.clip.v[1].pos.s,
                                                          &ctx->vbuf.clip.v[0].pos.s,
                                                          &ctx->vbuf.clip.v[2].pos.s);
                            }
                        }
                        GTE_SWC2(13, ctx->vbuf.clip.v[0].sxy.w);
                        if (cull >= 0) {
                            int z = maxz << pass_flg_shift;
                            int fog, lt4k;
                            int ot_bias;
                            if (pass_r24 >= 0) z = minz << pass_flg_shift;
                            z >>= 13;
                            lt4k = z < 4096;
                            SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[3].sxy.w, lt4k);
                            if (!lt4k) z = 4095;
                            fog = 0;
                            if (nofog == 0)
                                fog = fog_lut[z];
                            smc_ld_rgb_ir0(&poly->rgb, fog);
                            ot_bias = (pass_r24 >> 31) & 0x60;
                            GTE_DPCS();
                            ot_bias = (ot_bias + z) << 2;
                            ot_shared = ctx->ot.b;
                            {
                                int c1, x2, maxv, c2, lim, span, cap;
                                pass_z = ctx->vbuf.clip.v[0].sxy.s.sx;
                                ot_e = ot_shared + ot_bias;
                                ot_bias = ctx->vbuf.clip.v[1].sxy.s.sx; maxv = pass_z;
                                c1 = ot_bias < pass_z; c2 = pass_z < ot_bias;
                                if (c1) pass_z = ot_bias; x2 = ctx->vbuf.clip.v[2].sxy.s.sx; if (c2) maxv = ot_bias;
                                c1 = x2 < pass_z; c2 = maxv < x2;
                                if (c1) pass_z = x2; ot_bias = ctx->vbuf.clip.v[3].sxy.s.sx; if (c2) maxv = x2;
                                c1 = ot_bias < pass_z; c2 = maxv < ot_bias;
                                if (c1) pass_z = ot_bias; cap = 1023; if (c2) maxv = ot_bias;
                                lim = ctx->scr_w; span = maxv - pass_z;
                                if (maxv <= 0 || pass_z >= lim) continue;
                                pass_flg |= (cap - span);
                                SMC_BBOX4_CHECK_Y(ctx,
                                    ctx->vbuf.clip.v[0].sxy.s.sy,
                                    ctx->vbuf.clip.v[1].sxy.s.sy,
                                    ctx->vbuf.clip.v[2].sxy.s.sy,
                                    ctx->vbuf.clip.v[3].sxy.s.sy,
                                    pass_flg, continue);
                            }
                            if (pass_flg < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_r25;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = vert0;
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = (Vec3Word *)pass_poly_cnt;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = ((POLY_F4 *)pass_cur_hdr_slot);
                                ctx->clip_or_subdiv.clip_nverts = 4;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                smc_st_clip_v320(ctx);
                                clip_poly_flat(ctx);
                                pass_cur_hdr_slot = (unsigned int)ctx->clip_pkt_out;
                                poly = (ScenePolyF4 *)ctx->poly_ptr;
                                pass_r25 = ctx->save_count;
                                hdr = ctx->save_hdr;
                                vert0 = ctx->save_v0;
                                vert1 = ctx->save_v1;
                                pass_poly_cnt = (int)ctx->save_v2;
                            } else {
                                ((POLY_F4 *)pass_cur_hdr_slot)->tag = 0x05000000;
                                ADD_PRIM(ot_e, ((POLY_F4 *)pass_cur_hdr_slot));
                                GTE_SWC2_V(12, ((POLY_F4 *)pass_cur_hdr_slot)->x3);
                                GTE_SWC2_V(13, ((POLY_F4 *)pass_cur_hdr_slot)->x0);
                                GTE_SWC2_V(14, ((POLY_F4 *)pass_cur_hdr_slot)->x2);
                                GTE_SWC2_V(22, ((POLY_F4 *)pass_cur_hdr_slot)->r0);
                                pass_cur_hdr_slot += sizeof(POLY_F4);
                            }
                        }
                    }
                }
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = ((POLY_F4 *)pass_cur_hdr_slot);
        }
    }

    /* 3. POLY_G3 */
    {
        unsigned char *packet;
        unsigned char *vertex_bytes;
        unsigned int vertex_offset;
        unsigned int ot_offset;
        ScenePolyG3 *poly = (ScenePolyG3 *)ctx->poly_ptr;
        pass_r24 = mesh->n_g3;
        if ((unsigned short)pass_r24 != 0) {
            unsigned int hdr;
            unsigned char *vert1, *vert2;
            packet = (unsigned char *)ctx->pkt;
            hdr = poly->hdr;
            vertex_bytes = ctx->verts.b;
            first_vertex_offset = (hdr & 0x3ff) << 3;
            pass_r25 = (int)vertex_bytes + first_vertex_offset;
            vert1 = vertex_bytes + ((hdr >> 7) & 0x1ff8);
            vert2 = vertex_bytes + ((hdr >> 17) & 0x1ff8);
            for (; pass_r24 != 0; poly++) {
                int minz, sz2, sz3, cull, ot_bias;
                int maxz;
                int hdr_sh;
                unsigned int cur_hdr;
                unsigned int nofog;
                GTE_LOAD_V012(vert2, vert1, ((unsigned char *)pass_r25));
                pass_r24--;
                cur_hdr = hdr;
                GTE_RTPT();
                hdr = poly[1].hdr;
                tri_w1 = poly->flags;
                vertex_offset = (hdr & 0x3ff) << 3;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ volatile ("" : "=r"(vertex_offset) : "0"(vertex_offset));
                hdr_sh = (int)(cur_hdr << 1);
                vertex_bytes = ctx->verts.b;
                pass_r10 = ctx->near_z;
                pass_r25 = (int)vertex_bytes + vertex_offset;
                vert1 = vertex_bytes + ((hdr >> 7) & 0x1ff8);
                vert2 = vertex_bytes + ((hdr >> 17) & 0x1ff8);
                SMC_CFC2_FLAG(pass_flg_shift);
                GTE_MFC2(17, minz);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot_bias = (hdr_sh >> 31) & 0x60;
                GTE_NCLIP();
                SMC_TRI_MINMAX_Z(minz, maxz, sz2, sz3, nofog, tri_w1);
                GTE_MFC2(24, cull);
                {
                    int lt = maxz < pass_r10;
                    SMC_SWC2_AFTER(12, ctx->vbuf.clip.v[2].sxy.w, lt);
                    if (!lt) {
                        cull &= (int)cur_hdr;
                        if (pass_flg_shift < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                smc_st_clip_v210(ctx);
                                cull = clip_backface_test(ctx,
                                                          &ctx->vbuf.clip.v[1].pos.s,
                                                          &ctx->vbuf.clip.v[0].pos.s,
                                                          &ctx->vbuf.clip.v[2].pos.s);
                            }
                        }
                        GTE_SWC2(13, ctx->vbuf.clip.v[1].sxy.w);
                        if (cull >= 0) {
                            int sh = ctx->pos_shift;
                            int fog, lt4k;
                            unsigned int c0;
                            tri_depth = maxz << sh;
                            if (hdr_sh >= 0) tri_depth = minz << sh;
                            tri_depth >>= 13;
                            lt4k = tri_depth < 4096;
                            SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[0].sxy.w, lt4k);
                            if (!lt4k) tri_depth = 4095;
                            fog = 0;
                            if (nofog == 0)
                                fog = ctx->fog_lut[tri_depth];
                            c0 = poly->rgb[0];
                            GTE_LD_GOURAUD_DP(c0, poly->rgb[1], poly->rgb[2], fog);
                            ot_shared = ctx->ot.b;
                            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                            __asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));
                            ot_bias += tri_depth;
                            GTE_DPCT();
                            ot_offset = (unsigned int)ot_bias << 2;
                            pass_r10 = (int)(ot_shared + ot_offset);
                            SMC_BBOX3_CHECK(ctx,
                                        ctx->vbuf.clip.v[0].sxy.s.sx,
                                        ctx->vbuf.clip.v[1].sxy.s.sx,
                                        ctx->vbuf.clip.v[2].sxy.s.sx,
                                        ctx->vbuf.clip.v[0].sxy.s.sy,
                                        ctx->vbuf.clip.v[1].sxy.s.sy,
                                        ctx->vbuf.clip.v[2].sxy.s.sy,
                                        pass_flg_shift, continue);
                            if (pass_flg_shift < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_r24;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = ((unsigned char *)pass_r25);
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = vert2;
                                ctx->clip_ot = ((void *)pass_r10);
                                ctx->clip_pkt = ((POLY_G3 *)packet);
                                ctx->clip_or_subdiv.clip_nverts = 3;
                                GTE_SWC2_V(20, ctx->clip_rgb);
                                GTE_SWC2_V(20, ctx->vbuf.clip.v[0].rgb);
                                GTE_SWC2_V(21, ctx->vbuf.clip.v[1].rgb);
                                GTE_SWC2_V(22, ctx->vbuf.clip.v[2].rgb);
                                smc_st_clip_v210(ctx);
                                clip_poly_g(ctx);
                                packet = (unsigned char *)ctx->clip_pkt_out;
                                poly = (ScenePolyG3 *)ctx->poly_ptr;
                                pass_r24 = ctx->save_count;
                                hdr = ctx->save_hdr;
                                pass_r25 = (int)ctx->save_v0;
                                vert1 = ctx->save_v1;
                                vert2 = ctx->save_v2;
                            } else {
                                ((POLY_G3 *)packet)->tag = 0x06000000;
                                ADD_PRIM(((void *)pass_r10), ((POLY_G3 *)packet));
                                GTE_SWC2_V(12, ((POLY_G3 *)packet)->x2);
                                GTE_SWC2_V(13, ((POLY_G3 *)packet)->x1);
                                GTE_SWC2_V(14, ((POLY_G3 *)packet)->x0);
                                GTE_SWC2_V(20, ((POLY_G3 *)packet)->r0);
                                GTE_SWC2_V(21, ((POLY_G3 *)packet)->r1);
                                GTE_SWC2_V(22, ((POLY_G3 *)packet)->r2);
                                packet += sizeof(POLY_G3);
                            }
                        }
                    }
                }
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = ((POLY_G3 *)packet);
        }
    }

    /* 4. POLY_G4 */
    pass_r25 = mesh->n_g4;
    quad_cursor = ctx->poly_ptr;
    if ((unsigned short)pass_r25 != 0) {
        GpuPolyG4 *g4_packet;
        unsigned int hdr;
        Vec3Word *verts, *vert0, *vert1, *vert2;
        g4_packet = ctx->pkt;
        hdr = ((ScenePolyG4 *)quad_cursor)->hdr;
        verts = ctx->verts.v;
        vert0 = &verts[hdr & 0x3ff];
        vert1 = &verts[(hdr >> 10) & 0x3ff];
        vert2 = &verts[(hdr >> 20) & 0x3ff];
        for (; pass_r25 != 0; quad_cursor += sizeof(ScenePolyG4)) {
            int sz4;
            int opz2;
            int rtpt_flag;
            int rtps_flag;
            int minz;
            int maxz;
            unsigned int nofog;
            unsigned int w1;
            unsigned short *fog_lut;
            unsigned int *ot_e;
            int opz1, sz3, cull;
            Vec3Word *vert3;
            GTE_LWC2_V3_SAVE0(vert1, vert2, vert0, ctx->vbuf.clip.v[1].pos.w.xy, ctx->vbuf.clip.v[1].pos.w.zp);
            verts = ctx->verts.v;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(verts) : "0"(verts));
            pass_cur_hdr_slot = hdr;
            GTE_RTPT();
            w1 = ((ScenePolyG4 *)quad_cursor)->w1;
            hdr = ((ScenePolyG4 *)quad_cursor)[1].hdr;
            vert3 = &verts[w1 & 0x3ff];
            pass_z = vert3->w.xy;
            pass_v3_w1 = vert3->w.zp;
            GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sxy.w);
            GTE_SWC2_V(12, g4_packet->xy1);
            SMC_CFC2_FLAG(rtpt_flag);
            pass_r14 = ctx->near_z;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));
            pass_r25--;
            GTE_NCLIP();
            vert0 = &verts[hdr & 0x3ff];
            vert1 = &verts[(hdr >> 10) & 0x3ff];
            opz1 = smc_ld_v0_rd_opz(pass_z, pass_v3_w1);
            GTE_MFC2(17, minz);
            GTE_MFC2(18, pass_v3_w1);
            GTE_MFC2(19, sz3);
            pass_r24 = (int)(pass_cur_hdr_slot << 1);
            nofog = w1 & 0x400;
            GTE_RTPS();
            vert2 = &verts[(hdr >> 20) & 0x3ff];
            SMC_QUAD_MINMAX_Z(minz, maxz, pass_v3_w1, sz3, opz1);
            SMC_CFC2_FLAG(rtps_flag);
            GTE_MFC2(19, sz4);
            pass_flg_shift = ctx->pos_shift;
            fog_lut = ctx->fog_lut;
            GTE_NCLIP();
            if (maxz < sz4) maxz = sz4;
            if (sz4 < minz) minz = sz4;
            {
                int lt = maxz < (int)pass_r14;
                pass_r14 = rtpt_flag | rtps_flag;
                if (!lt) {
                    GTE_MFC2(24, opz2);
                    GTE_SWC2_V(12, ctx->vbuf.clip.v[2].sxy.w);
                    opz1 &= opz2;
                    cull = opz1 & (int)pass_cur_hdr_slot;
                    if ((int)pass_r14 < 0) {
                        cull = 0;
                        if ((int)pass_cur_hdr_slot < 0) {
                            smc_st_clip_v20(ctx);
                            cull = clip_backface_test(ctx,
                                                      &ctx->vbuf.clip.v[1].pos.s,
                                                      &ctx->vbuf.clip.v[0].pos.s,
                                                      &ctx->vbuf.clip.v[2].pos.s);
                        }
                    }
                    GTE_SWC2(13, ctx->vbuf.clip.v[0].sxy.w);
                    if (cull >= 0) {
                        int fog, lt4k;
                        unsigned int c0, c1;
                        sz4 = maxz << pass_flg_shift;
                        if (pass_r24 >= 0) sz4 = minz << pass_flg_shift;
                        sz4 >>= 13;
                        lt4k = sz4 < 4096;
                        SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[3].sxy.w, lt4k);
                        if (!lt4k) sz4 = 4095;
                        fog = 0;
                        if (nofog == 0)
                            fog = fog_lut[sz4];
                        smc_ld_rgb_ir0(&((ScenePolyG4 *)quad_cursor)->rgb[0], fog);
                        opz2 = (pass_r24 >> 31) & 0x60;
                        GTE_DPCS();
                        opz2 += sz4;
                        quad_ot = ctx->ot.w;
                        pass_z = (int)((ScenePolyG4 *)quad_cursor)->rgb[2];
                        quad_rgb3 = ((ScenePolyG4 *)quad_cursor)->rgb[3];
                        ot_e = quad_ot + opz2;
                        c1 = ((ScenePolyG4 *)quad_cursor)->rgb[1];
                        GTE_MFC2(22, c0);
                        smc_ld_rgb_fifo(c1, (unsigned int)pass_z, quad_rgb3);
                        ctx->clip_rgb = c0;
                        ctx->vbuf.clip.v[0].rgb = c0;
                        GTE_DPCT();
                        g4_packet->rgb0 = c0;
                        SMC_BBOX4_CHECK(ctx,
                                    ctx->vbuf.clip.v[0].sxy.s.sx,
                                    ctx->vbuf.clip.v[1].sxy.s.sx,
                                    ctx->vbuf.clip.v[2].sxy.s.sx,
                                    ctx->vbuf.clip.v[3].sxy.s.sx,
                                    ctx->vbuf.clip.v[0].sxy.s.sy,
                                    ctx->vbuf.clip.v[1].sxy.s.sy,
                                    ctx->vbuf.clip.v[2].sxy.s.sy,
                                    ctx->vbuf.clip.v[3].sxy.s.sy,
                                    pass_r14, continue);
                        if ((int)pass_r14 < 0) {
                            ctx->poly_ptr = quad_cursor;
                            ctx->save_count = pass_r25;
                            ctx->save_hdr = hdr;
                            ctx->save_v0 = vert0;
                            ctx->save_v1 = vert1;
                            ctx->save_v2 = vert2;
                            ctx->clip_ot = ot_e;
                            ctx->clip_pkt = g4_packet;
                            ctx->clip_or_subdiv.clip_nverts = 4;
                            GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                            GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                            GTE_SWC2_V(22, ctx->vbuf.clip.v[3].rgb);
                            smc_st_clip_v320(ctx);
                            clip_poly_g(ctx);
                            g4_packet = ctx->clip_pkt_out;
                            quad_cursor = ctx->poly_ptr;
                            pass_r25 = ctx->save_count;
                            hdr = ctx->save_hdr;
                            vert0 = ctx->save_v0;
                            vert1 = ctx->save_v1;
                            vert2 = ctx->save_v2;
                        } else {
                            g4_packet->tag = 0x08000000;
                            ADD_PRIM(ot_e, g4_packet);
                            GTE_SWC2_V(12, g4_packet->xy3);
                            GTE_SWC2_V(13, g4_packet->xy0);
                            GTE_SWC2_V(14, g4_packet->xy2);
                            GTE_SWC2_V(20, g4_packet->rgb1);
                            GTE_SWC2_V(21, g4_packet->rgb3);
                            GTE_SWC2_V(22, g4_packet->rgb2);
                            g4_packet++;
                        }
                    }
                }
            }
        }
        mesh = ctx->mesh;
        ctx->poly_ptr = quad_cursor;
        ctx->pkt = g4_packet;
    }

    /* 5. POLY_FT3 */
            pass_r25 = mesh->n_ft3;
            pass_r10 = (int)ctx->poly_ptr;
            if ((unsigned short)pass_r25 != 0) {
                int ot_depth;
                unsigned char *packet;
                unsigned int vertex_offset;
                unsigned char *verts, *vert0, *vert1, *vert2;
                packet = (unsigned char *)ctx->pkt;
                pass_r14 = ((ScenePolyFT3 *)pass_r10)->hdr;
                verts = ctx->verts.b;
                vert0 = verts + ((pass_r14 & 0x3ff) << 3);
                vert1 = verts + ((pass_r14 >> 7) & 0x1ff8);
                vert2 = verts + ((pass_r14 >> 17) & 0x1ff8);
                for (; pass_r25 != 0; pass_r10 += sizeof(ScenePolyFT3)) {
                    int sz2, sz3, cull, ot_bias;
                    int near_z;
                    int hdr_sh;
                    unsigned int cur_hdr;
                    unsigned int nofog;
                    GTE_LOAD_V012(vert2, vert1, vert0);
                    pass_r25--;
                    cur_hdr = pass_r14;
                    GTE_RTPT();
                    pass_r14 = ((ScenePolyFT3 *)pass_r10)[1].hdr;
                    tri_w1 = ((ScenePolyFT3 *)pass_r10)->flags;
                    vertex_offset = (pass_r14 & 0x3ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(vertex_offset) : "0"(vertex_offset));
                    hdr_sh = (int)(cur_hdr << 1);
                    verts = ctx->verts.b;
                    near_z = ctx->near_z;
                    vert0 = verts + vertex_offset;
                    vert1 = verts + ((pass_r14 >> 7) & 0x1ff8);
                    vert2 = verts + ((pass_r14 >> 17) & 0x1ff8);
                    SMC_CFC2_FLAG(pass_flg);
                    GTE_MFC2(17, pass_r8);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    ot_bias = (hdr_sh >> 31) & 0x60;
                    GTE_NCLIP();
                    SMC_TRI_MINMAX_Z(pass_r8, pass_r12, sz2, sz3, nofog, tri_w1);
                    GTE_MFC2(24, pass_r24);
                    {
                        int lt = pass_r12 < near_z;
                        SMC_SWC2_AFTER(12, ctx->vbuf.subdiv_v[2].sxy.w, lt);
                        if (!lt) {
                            cull = pass_r24 & (int)cur_hdr;
                            if (pass_flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    smc_st_subdiv_v210(ctx);
                                    cull = clip_backface_test(ctx,
                                                              &ctx->vbuf.subdiv_v[1].pos.s,
                                                              &ctx->vbuf.subdiv_v[0].pos.s,
                                                              &ctx->vbuf.subdiv_v[2].pos.s);
                                }
                            }
                            GTE_SWC2(13, ctx->vbuf.subdiv_v[1].sxy.w);
                            if (cull >= 0) {
                                void *ft3_ot_entry;
                                int sh = ctx->pos_shift;
                                int fog, lt4k;
                                unsigned int uv0, uv1, uv2;
                                ot_depth = pass_r12 << sh;
                                if (hdr_sh >= 0) ot_depth = pass_r8 << sh;
                                ot_depth >>= 13;
                                lt4k = ot_depth < 4096;
                                SMC_SWC2_AFTER(14, ctx->vbuf.subdiv_v[0].sxy.w, lt4k);
                                if (!lt4k) ot_depth = 4095;
                                fog = 0;
                                if (nofog == 0)
                                    fog = ctx->fog_lut[ot_depth];
                                smc_ld_rgb_ir0(&((ScenePolyFT3 *)pass_r10)->rgb, fog);
                                ot_shared = ctx->ot.b;
                                ot_bias += ot_depth;
                                GTE_DPCS();
                                {
                                    unsigned int ot_off = (unsigned int)ot_bias << 2;
                                    ft3_ot_entry = ot_shared + ot_off;
                                }
                                if (pass_r24 < 0) pass_r24 = -pass_r24;
                                SMC_BBOX3_CHECK_FT3(ctx,
                                                ctx->vbuf.subdiv_v[0].sxy.s.sx,
                                                ctx->vbuf.subdiv_v[1].sxy.s.sx,
                                                ctx->vbuf.subdiv_v[2].sxy.s.sx,
                                                ctx->vbuf.subdiv_v[0].sxy.s.sy,
                                                ctx->vbuf.subdiv_v[1].sxy.s.sy,
                                                ctx->vbuf.subdiv_v[2].sxy.s.sy,
                                                pass_flg, pass_r24, continue);
                                uv0 = ((ScenePolyFT3 *)pass_r10)->uv0;
                                uv1 = ((ScenePolyFT3 *)pass_r10)->uv1;
                                uv2 = ((ScenePolyFT3 *)pass_r10)->uv2;
                                if (pass_flg < 0) {
                                    ctx->subdiv_max_depth = 5;
                                    ctx->poly_ptr = ((ScenePolyFT3 *)pass_r10);
                                    ctx->save_count = pass_r25;
                                    ctx->save_hdr = pass_r14;
                                    ctx->save_v0 = vert0;
                                    ctx->save_v1 = vert1;
                                    ctx->save_v2 = vert2;
                                    ctx->clip_ot = ft3_ot_entry;
                                    ctx->clip_pkt = ((ClipGpuPolyFT3 *)packet);
                                    ctx->clip_or_subdiv.subdiv_thresh = 1152;
                                    ctx->clip_tex = uv1;
                                    SWL_OFF(uv0, ctx, 165);
                                    ctx->vbuf.subdiv_v[0].uv.w = uv0;
                                    ctx->vbuf.subdiv_v[1].uv.w = uv1;
                                    ctx->vbuf.subdiv_v[2].uv.w = uv2;
                                    GTE_SWC2_V(22, ctx->clip_rgb);
                                    smc_st_subdiv_v210(ctx);
                                    {
        int subdiv_max_z;
        int f0;
        int i;
        int md;
        SceneSubdivVert *vpool;
        int depth;
        SceneSubdivVert **pstack;
        int near_z0;
        int n;

        SMC_LD_V0_MEM(ctx->vbuf.subdiv_v[0].pos);
        {
            int scr_w;
            int scr_h;
            void *p;
            unsigned int crgb;
            md = 0xffff;
            vpool = ctx->vbuf.subdiv_v;
            GTE_RTPS();
            subdiv_max_z = 0;
            i = 0;
            near_z0 = ctx->near_z;
            scr_w = ctx->scr_w;
            scr_h = ctx->scr_h;
            p = ctx->clip_pkt;
            ctx->subdiv_stk[1] = vpool + 1;
            ctx->subdiv_stk[2] = vpool + 2;
            crgb = ctx->clip_rgb;
            n = 3;
            ctx->subdiv_stk[0] = vpool;
            ctx->subdiv_last = p;
            ctx->clip_pkt_out = p;
            ctx->subdiv_rgb = crgb | 0x08000000;
            do {
                int sflg;
                int sx, sy, f, c;
                SMC_CFC2_FLAG(sflg);
                GTE_MFC2(11, f0);
                GTE_SWC2_V(14, vpool->sxy.w);
                SMC_LD_V0_MEM(vpool[1].pos);
                sx = vpool->sxy.s.sx;
                sy = vpool->sxy.s.sy;
                GTE_RTPS();
                n--;
                f = f0 < near_z0;
                if (sx < 0) f |= 2;
                c = scr_w < sx;
                f |= c << 2;
                if (sy < 0) f |= 8;
                c = scr_h < sy;
                f |= c << 4;
                if (sflg < 0) f |= SUBDIV_VERT_PROJ_OVERFLOW;
                {
                    int c_max;
                    unsigned int fm;
                    c_max = f;
                    vpool->flags = c_max;
                    fm = c_max & 0xffff;
                    {
                        int c_min = f0 < i;
                        if (c_min) i = f0;
                    }
                    c_max = subdiv_max_z < f0;
                    md &= fm;
                    if (c_max) subdiv_max_z = f0;
                }
                vpool++;
            } while (n != 0);
        }
        {
            int chk;
            n = ctx->subdiv_max_depth;
            depth = 0;
            chk = md & 0x1f;
            if (chk == 0) {
                chk = subdiv_max_z - i;
                n++;
                chk >>= n;
                chk = subdiv_max_z - chk;
                pstack = ctx->subdiv_stk;
                if (chk >= near_z0) {
                ft3_subdiv_top:
                    {
                        SceneSubdivVert *a, *b, *c;
                        int sub_w, sub_h, near_z2, sub_n;
                        a = pstack[0]; b = pstack[1]; c = pstack[2];
                        { int va = a->pos.s.vx, vb = b->pos.s.vx, vc = c->pos.s.vx; vpool[0].pos.s.vx = (va + vb) >> 1; vpool[1].pos.s.vx = (vb + vc) >> 1; vpool[2].pos.s.vx = (vc + va) >> 1; }
                        { int va = a->pos.s.vy, vb = b->pos.s.vy, vc = c->pos.s.vy; vpool[0].pos.s.vy = (va + vb) >> 1; vpool[1].pos.s.vy = (vb + vc) >> 1; vpool[2].pos.s.vy = (vc + va) >> 1; }
                        { int va = a->pos.s.vz, vb = b->pos.s.vz, vc = c->pos.s.vz; vpool[0].pos.s.vz = (va + vb) >> 1; vpool[1].pos.s.vz = (vb + vc) >> 1; vpool[2].pos.s.vz = (vc + va) >> 1; }
                        SMC_LD_V0_MEM(vpool[0].pos);
                        sub_w = ctx->scr_w;
                        sub_h = ctx->scr_h;
                        GTE_RTPS();
                        { int va = a->uv.b.u, vb = b->uv.b.u, vc = c->uv.b.u; vpool[0].uv.b.u = (va + vb) >> 1; vpool[1].uv.b.u = (vb + vc) >> 1; vpool[2].uv.b.u = (vc + va) >> 1; }
                        { int va = a->uv.b.v, vb = b->uv.b.v, vc = c->uv.b.v; vpool[0].uv.b.v = (va + vb) >> 1; vpool[1].uv.b.v = (vb + vc) >> 1; vpool[2].uv.b.v = (vc + va) >> 1; }
                        near_z2 = ctx->near_z;
                        sub_n = 3;
                        do {
                            int sflg, sz, sx, sy, f, cmp;
                            SMC_CFC2_FLAG(sflg);
                            GTE_MFC2(19, sz);
                            GTE_SWC2_V(14, vpool->sxy.w);
                            SMC_LD_V0_MEM(vpool[1].pos);
                            sx = vpool->sxy.s.sx;
                            sy = vpool->sxy.s.sy;
                            GTE_RTPS();
                            sub_n--;
                            f = sz < near_z2;
                            if (sx < 0) f |= 2;
                            cmp = sub_w < sx;
                            f |= cmp << 2;
                            if (sy < 0) f |= 8;
                            cmp = sub_h < sy;
                            f |= cmp << 4;
                            if (sflg < 0) f |= SUBDIV_VERT_PROJ_OVERFLOW;
                            vpool->flags = f;
                            vpool++;
                        } while (sub_n != 0);
                        vpool -= 3;
                    }
                    {
                        ClipGpuPolyFT3 *spkt = (ClipGpuPolyFT3 *)ctx->clip_pkt_out;
                        unsigned int rgb;
                        unsigned int tpage_hi;
                        unsigned int clut_hi;
                        int prev;
                        /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                        __asm__ volatile ("" : "=r"(spkt) : "0"(spkt));
                        pass_r24 = 7;
                        rgb = ctx->clip_rgb;
                        LOAD_SUBDIV_TEX(tpage_hi, clut_hi, ctx->clip_tex);
                        i = 2;
                        prev = 1;
                        do {
                            SceneSubdivVert *va = pstack[i];
                            SceneSubdivVert *vb;
                            SceneSubdivVert *vc;
                            if (prev < 0) prev = 2;
                            vb = &vpool[prev];
                            vc = pstack[prev];
                            i--;
                            if (((va->flags | vb->flags | vc->flags) & SUBDIV_VERT_PROJ_OVERFLOW) == 0) {
                                int sopz;
                                unsigned int sub_uv_tail;
                                ClipGpuPolyFT3 *nxt_pkt;
                                unsigned int nxt;
                                SMC_LD_SXY012(va->sxy.w, vb->sxy.w, vc->sxy.w);
                                setlen(spkt, pass_r24);
                                LWR_NEW(sub_uv_tail, vc, 2);
                                GTE_NCLIP();
                                LWR_OFF(clut_hi, va, 2);
                                spkt->uv2 = sub_uv_tail;
                                LWR_OFF(tpage_hi, vb, 2);
                                spkt->uv0 = clut_hi;
                                spkt->uv1 = tpage_hi;
                                nxt_pkt = spkt + 1;
                                nxt = (unsigned int)nxt_pkt << 8;
                                SWL_OFF(nxt, spkt, 2);
                                GTE_MFC2(24, sopz);
                                GTE_SWC2(12, spkt->xy0);
                                GTE_SWC2(13, spkt->xy1);
                                if (sopz != 0) {
                                    GTE_SWC2(14, spkt->xy2);
                                    spkt->rgb0 = rgb;
                                    ctx->subdiv_last = spkt;
                                    spkt = nxt_pkt;
                                }
                            }
                            prev = i - 1;
                        } while (i >= 0);
                        ctx->clip_pkt_out = spkt;
                    }
                    {
                                            int prev;
                        pass_r6 = 3;
                        do {
                            for (;;) {
                                prev = pass_r6 - 1;
                                if (pass_r6 < 0) break;
                        {
                            SceneSubdivVert *tv0, *tv3, *tv2;
                            int f1, f2;
                            int child = 3; /* center triangle */
                            if (pass_r6 == child) {
                                tv0 = &vpool[0];
                                tv3 = &vpool[1];
                                tv2 = &vpool[2];
                            } else {
                                child = pass_r6;
                                tv0 = pstack[child];
                                tv3 = &vpool[child];
                                if (prev < 0) prev = 2;
                                tv2 = &vpool[prev];
                            }
                            f0 = (unsigned short)tv0->flags;
                            f1 = (unsigned short)tv3->flags;
                            f2 = (unsigned short)tv2->flags;
                            pass_r6--;
                            if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                int any_ovf;
                                md = ctx->subdiv_max_depth;
                                pass_r7 = depth < md;
                                any_ovf = (f2 | (f0 | f1)) & SUBDIV_VERT_PROJ_OVERFLOW;
                                if (any_ovf != 0) {
                                    pstack[3] = tv0;
                                    if (pass_r7) {
                                    ft3_subdiv_push:
                                        pstack += 3;
                                        vpool += 3;
                                        ctx->subdiv_idx[depth++] = pass_r6;
                                        pstack[1] = tv3;
                                        pstack[2] = tv2;
                                        goto ft3_subdiv_top;
                                    }
                                } else {
                                    ClipGpuPolyFT3 *spkt = (ClipGpuPolyFT3 *)ctx->clip_pkt_out;
                                    unsigned int sub_uv_clut, sub_uv_tpage, sub_uv_tail;
                                    unsigned int crgb;
                                    int sopz;
                                    int thresh;
                                    int cmp;
                                    unsigned int nxt;
                                    SMC_LD_SXY012(tv3->sxy.w, tv0->sxy.w, tv2->sxy.w);
                                    LWL_OFF(sub_uv_clut, ctx, 165);
                                    sub_uv_tpage = ctx->clip_tex;
                                    GTE_NCLIP();
                                    crgb = ctx->clip_rgb;
                                    LWR_OFF(sub_uv_clut, tv3, 2);
                                    spkt->rgb0 = crgb;
                                    LWR_OFF(sub_uv_tpage, tv0, 2);
                                    spkt->uv0 = sub_uv_clut;
                                    LWR_NEW(sub_uv_tail, tv2, 2);
                                    spkt->uv1 = sub_uv_tpage;
                                    spkt->uv2 = sub_uv_tail;
                                    GTE_MFC2(24, sopz);
                                    thresh = ctx->clip_or_subdiv.subdiv_thresh;
                                    GTE_SWC2(12, spkt->xy0);
                                    if (sopz < 0) sopz = -sopz;
                                    cmp = thresh < sopz;
                                    pstack[3] = tv0;
                                    cmp &= pass_r7;
                                    if (cmp != 0)
                                        goto ft3_subdiv_push;
                                    GTE_SWC2_V(13, spkt->xy1);
                                    GTE_SWC2_V(14, spkt->xy2);
                                    cmp = 7;
                                    nxt = (unsigned int)(spkt + 1) << 8;
                                    setlen(spkt, cmp);
                                    SWL_OFF(nxt, spkt, 2);
                                    ctx->subdiv_last = spkt;
                                    ctx->clip_pkt_out = spkt + 1;
                                }
                            }
                        }
                            }
                            depth--;
                            pass_r6 = ctx->subdiv_idx[depth];
                            pstack -= 3;
                            vpool -= 3;
                        } while (depth >= 0);
                    }
                    {
                        unsigned int *sot = (unsigned int *)ctx->clip_ot;
                        void *head = ctx->clip_pkt;
                        void *end = ctx->clip_pkt_out;
                        void *last = ctx->subdiv_last;
                        if (head != end) {
                            unsigned int hsh = (unsigned int)head << 8;
                            unsigned int ot_val;
                            LWL_OFF(ot_val, sot, 2);
                            SWL_OFF(hsh, sot, 2);
                            SWL_OFF(ot_val, last, 2);
                        }
                    }
                }
            }
        }
    }
                                    packet = (unsigned char *)ctx->clip_pkt_out;
                                    pass_r10 = (int)ctx->poly_ptr;
                                    pass_r25 = ctx->save_count;
                                    pass_r14 = ctx->save_hdr;
                                    vert0 = ctx->save_v0;
                                    vert1 = ctx->save_v1;
                                    vert2 = ctx->save_v2;
                                } else {
                                    ((ClipGpuPolyFT3 *)packet)->tag = 0x07000000;
                                    ADD_PRIM(ft3_ot_entry, ((ClipGpuPolyFT3 *)packet));
                                    ((ClipGpuPolyFT3 *)packet)->uv0 = uv0;
                                    ((ClipGpuPolyFT3 *)packet)->uv1 = uv1;
                                    ((ClipGpuPolyFT3 *)packet)->uv2 = uv2;
                                    GTE_SWC2_V(12, ((ClipGpuPolyFT3 *)packet)->xy2);
                                    GTE_SWC2_V(13, ((ClipGpuPolyFT3 *)packet)->xy1);
                                    GTE_SWC2_V(14, ((ClipGpuPolyFT3 *)packet)->xy0);
                                    GTE_SWC2_V(22, ((ClipGpuPolyFT3 *)packet)->rgb0);
                                    packet += sizeof(ClipGpuPolyFT3);
                                }
                            }
                        }
                    }
                }
                mesh = ctx->mesh;
                ctx->poly_ptr = ((ScenePolyFT3 *)pass_r10);
                ctx->pkt = ((ClipGpuPolyFT3 *)packet);
            }

    /* 6. POLY_FT4 */
    pass_poly_cnt = mesh->n_ft4;
    quad_cursor = ctx->poly_ptr;
    if ((unsigned short)pass_poly_cnt != 0) {
        unsigned int v3_xy;
        ClipGpuPolyFT4 *pkt = (ClipGpuPolyFT4 *)ctx->pkt;
        unsigned int ft4_hdr = ((ScenePolyFT4 *)quad_cursor)->hdr;
        Vec3Word *verts = ctx->verts.v;
        textured_v0 = &verts[ft4_hdr & 0x3ff];
        textured_v1 = &verts[(ft4_hdr >> 10) & 0x3ff];
        textured_v2 = &verts[(ft4_hdr >> 20) & 0x3ff];
        for (; pass_poly_cnt != 0; quad_cursor += sizeof(ScenePolyFT4)) {
            int flg;
            int minz;
            int maxz;
            unsigned int cur_hdr;
            unsigned int w1;
            int opz1;
            int sz2, sz3, sz4, cull;
            Vec3Word *vert3;
            GTE_LWC2_V3_SAVE0(textured_v1, textured_v2, textured_v0, ctx->vbuf.subdiv_v[1].pos.w.xy, ctx->vbuf.subdiv_v[1].pos.w.zp);
            verts = ctx->verts.v;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(verts) : "0"(verts));
            cur_hdr = ft4_hdr;
            GTE_RTPT();
            w1 = ((ScenePolyFT4 *)quad_cursor)->w1;
            ft4_hdr = ((ScenePolyFT4 *)quad_cursor)[1].hdr;
            vert3 = &verts[w1 & 0x3ff];
            v3_xy = vert3->w.xy;
            pass_v3_w1 = vert3->w.zp;
            GTE_SWC2_V(12, ctx->vbuf.subdiv_v[1].sxy.w);
            GTE_SWC2_V(12, pkt->xy1);
            SMC_CFC2_FLAG(quad_rtpt_flags);
            flg = ctx->near_z;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(flg) : "0"(flg));
            pass_poly_cnt--;
            GTE_NCLIP();
            textured_v0 = &verts[ft4_hdr & 0x3ff];
            textured_v1 = &verts[(ft4_hdr >> 10) & 0x3ff];
            opz1 = smc_ld_v0_rd_opz(v3_xy, pass_v3_w1);
            GTE_MFC2(17, minz);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            pass_r25 = (int)(cur_hdr << 1);
            { int *slot = &nofog_spill; *slot = w1 & 0x400; }
            GTE_RTPS();
            textured_v2 = &verts[(ft4_hdr >> 20) & 0x3ff];
            SMC_QUAD_MINMAX_Z_B(minz, maxz, sz2, sz3, opz1);
            SMC_CFC2_FLAG(v3_xy);
            GTE_MFC2(19, sz4);
            pass_flg_shift = ctx->pos_shift;
            quad_fog_lut = ctx->fog_lut;
            GTE_NCLIP();
            if (maxz < sz4) maxz = sz4;
            if (sz4 < minz) minz = sz4;
            {
                int lt = maxz < flg;
                flg = quad_rtpt_flags | v3_xy;
                if (!lt) {
                    GTE_MFC2(24, pass_r24);
                    GTE_SWC2_V(12, ctx->vbuf.subdiv_v[2].sxy.w);
                    cull = (opz1 & pass_r24) & (int)cur_hdr;
                    if (flg < 0) {
                        cull = 0;
                        if ((int)cur_hdr < 0) {
                            smc_st_subdiv_v20(ctx);
                            cull = clip_backface_test(ctx,
                                                      &ctx->vbuf.subdiv_v[1].pos.s,
                                                      &ctx->vbuf.subdiv_v[0].pos.s,
                                                      &ctx->vbuf.subdiv_v[2].pos.s);
                        }
                    }
                    GTE_SWC2(13, ctx->vbuf.subdiv_v[0].sxy.w);
                    if (cull >= 0) {
                        void *ft4_ot_entry;
                        int z = maxz << pass_flg_shift;
                        int fog, lt4k;
                        int ot_bias;
                        unsigned int uv0, uv1, uv2;
                        if (pass_r25 >= 0) z = minz << pass_flg_shift;
                        z >>= 13;
                        lt4k = z < 4096;
                        SMC_SWC2_AFTER(14, ctx->vbuf.subdiv_v[3].sxy.w, lt4k);
                        if (!lt4k) z = 4095;
                        {
                            /* kept: GCC 2.7.2 global-alloc reassigns $s7 across 326 insns when unpinned. */
                            register int nf_val __asm__("$23") = *(int *)&nofog_spill;
                            fog = 0;
                            if (nf_val == 0)
                                fog = quad_fog_lut[z];
                        }
                        smc_ld_rgb_ir0(&((ScenePolyFT4 *)quad_cursor)->rgb, fog);
                        ot_bias = (pass_r25 >> 31) & 0x60;
                        GTE_DPCS();
                        ot_bias = (ot_bias + z) << 2;
                        ot_shared = ctx->ot.b;
                        {
                            int x2, c1, lim, span, cap;
                            pass_z = ctx->vbuf.subdiv_v[0].sxy.s.sx;
                            ft4_ot_entry = ot_shared + ot_bias;
                            ot_bias = ctx->vbuf.subdiv_v[1].sxy.s.sx;
                            pass_r6 = pass_z;
                            c1 = ot_bias < pass_z; pass_r7 = pass_z < ot_bias;
                            if (c1) pass_z = ot_bias; x2 = ctx->vbuf.subdiv_v[2].sxy.s.sx; if (pass_r7) pass_r6 = ot_bias;
                            c1 = x2 < pass_z; pass_r7 = pass_r6 < x2;
                            if (c1) pass_z = x2; ot_bias = ctx->vbuf.subdiv_v[3].sxy.s.sx; if (pass_r7) pass_r6 = x2;
                            c1 = ot_bias < pass_z; pass_r7 = pass_r6 < ot_bias;
                            if (c1) pass_z = ot_bias; pass_v3_w1 = 1023; if (pass_r7) pass_r6 = ot_bias;
                            lim = ctx->scr_w;
                            span = pass_r6 - pass_z;
                            if (opz1 < 0) opz1 = -opz1;
                            if (pass_r6 <= 0) continue;
                            lim = pass_z < lim;
                            if (!lim) continue;
                            flg |= (pass_v3_w1 - span);
                        }
                        {
                            int minv, x1, x2, c1, lim, span, cap;
                            minv = ctx->vbuf.subdiv_v[0].sxy.s.sy;
                            x1 = ctx->vbuf.subdiv_v[1].sxy.s.sy;
                            pass_r6 = minv;
                            c1 = x1 < minv; pass_r7 = minv < x1;
                            if (c1) minv = x1; x2 = ctx->vbuf.subdiv_v[2].sxy.s.sy; if (pass_r7) pass_r6 = x1;
                            c1 = x2 < minv; pass_r7 = pass_r6 < x2;
                            if (c1) minv = x2; x1 = ctx->vbuf.subdiv_v[3].sxy.s.sy; if (pass_r7) pass_r6 = x2;
                            c1 = x1 < minv; pass_r7 = pass_r6 < x1;
                            if (c1) minv = x1; cap = 511; if (pass_r7) pass_r6 = x1;
                            lim = ctx->scr_h;
                            span = pass_r6 - minv;
                            if (pass_r24 < 0) pass_r24 = -pass_r24;
                            if (pass_r6 <= 0 || minv >= lim) continue;
                            minv = opz1 + pass_r24;
                            if (minv >= 2048) flg = -1;
                            flg |= (cap - span);
                        }
                        uv0 = ((ScenePolyFT4 *)quad_cursor)->uv0;
                        uv1 = ((ScenePolyFT4 *)quad_cursor)->uv1;
                        uv2 = ((ScenePolyFT4 *)quad_cursor)->uv23;
                        if (flg < 0) {
                            ctx->subdiv_max_depth = 5;
                            ctx->poly_ptr = quad_cursor;
                            ctx->save_count = pass_poly_cnt;
                            ctx->save_hdr = ft4_hdr;
                            ctx->save_v0 = textured_v0;
                            ctx->save_v1 = textured_v1;
                            ctx->save_v2 = textured_v2;
                            ctx->clip_ot = ft4_ot_entry;
                            ctx->clip_pkt = pkt;
                            ctx->clip_or_subdiv.subdiv_thresh = 2048;
                            ctx->vbuf.subdiv_v[0].uv.w = uv0;
                            ctx->vbuf.subdiv_v[1].uv.w = uv1;
                            ctx->vbuf.subdiv_v[2].uv.w = uv2;
                            SWL_OFF(uv2, ctx, 355);
                            GTE_SWC2_V(22, ctx->clip_rgb);
                            ctx->clip_tex = uv1;
                            SWL_OFF(uv0, ctx, 165);
                            smc_st_subdiv_v320(ctx);
                            subdiv_ft4_clipped(ctx);
                            pkt = (ClipGpuPolyFT4 *)ctx->clip_pkt_out;
                            quad_cursor = ctx->poly_ptr;
                            pass_poly_cnt = ctx->save_count;
                            ft4_hdr = ctx->save_hdr;
                            textured_v0 = ctx->save_v0;
                            textured_v1 = ctx->save_v1;
                            textured_v2 = ctx->save_v2;
                        } else {
                            pkt->tag = 0x09000000;
                            ADD_PRIM(ft4_ot_entry, pkt);
                            pkt->uv0 = uv0;
                            pkt->uv1 = uv1;
                            pkt->uv3 = uv2;
                            SWL_OFF(uv2, pkt, 29);
                            GTE_SWC2_V(12, pkt->xy3);
                            GTE_SWC2_V(13, pkt->xy0);
                            GTE_SWC2_V(14, pkt->xy2);
                            GTE_SWC2_V(22, pkt->rgb0);
                            pkt++;
                        }
                    }
                }
            }
        }
        mesh = ctx->mesh;
        ctx->poly_ptr = quad_cursor;
        ctx->pkt = pkt;
    }

    /* 7. POLY_GT3 */
    pass_r24 = mesh->n_gt3;
    gt3_poly = ctx->poly_ptr;
    if ((unsigned short)pass_r24 != 0) {
        int ot_depth;
        unsigned int ot_offset;
        GpuPolyGT3 *pkt = (GpuPolyGT3 *)ctx->pkt;
        unsigned int hdr = gt3_poly->hdr;
        unsigned char *verts = ctx->verts.b;
        unsigned char *vert0 = verts + ((hdr & 0x3ff) << 3);
        unsigned char *vert1 = verts + ((hdr >> 7) & 0x1ff8);
        unsigned char *vert2 = verts + ((hdr >> 17) & 0x1ff8);
        for (; pass_r24 != 0; gt3_poly++) {
            int minz, sz2, sz3, cull, ot_bias;
            int maxz;
            int hdr_sh;
            unsigned int cur_hdr;
            unsigned int nofog;
            GTE_LOAD_V012(vert2, vert1, vert0);
            pass_r24--;
            cur_hdr = hdr;
            GTE_RTPT();
            hdr = gt3_poly[1].hdr;
            tri_w1 = gt3_poly->flags;
            {
                unsigned int vert_byte_off = (hdr & 0x3ff) << 3;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ volatile ("" : "=r"(vert_byte_off) : "0"(vert_byte_off));
                hdr_sh = (int)(cur_hdr << 1);
                verts = ctx->verts.b;
                pass_cur_hdr_slot = (unsigned int)ctx->near_z;
                vert0 = verts + vert_byte_off;
                vert1 = verts + ((hdr >> 7) & 0x1ff8);
                vert2 = verts + ((hdr >> 17) & 0x1ff8);
            }
            SMC_CFC2_FLAG(pass_flg_shift);
            GTE_MFC2(17, minz);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            ot_bias = (hdr_sh >> 31) & 0x60;
            GTE_NCLIP();
            SMC_TRI_MINMAX_Z(minz, maxz, sz2, sz3, nofog, tri_w1);
            GTE_MFC2(24, cull);
            {
                int lt = maxz < (int)pass_cur_hdr_slot;
                SMC_SWC2_AFTER(12, ctx->vbuf.clip.v[2].sxy.w, lt);
                if (!lt) {
                    cull &= (int)cur_hdr;
                    if (pass_flg_shift < 0) {
                        cull = 0;
                        if ((int)cur_hdr < 0) {
                            smc_st_clip_v210(ctx);
                            cull = clip_backface_test(ctx,
                                                      &ctx->vbuf.clip.v[1].pos.s,
                                                      &ctx->vbuf.clip.v[0].pos.s,
                                                      &ctx->vbuf.clip.v[2].pos.s);
                        }
                    }
                    GTE_SWC2(13, ctx->vbuf.clip.v[1].sxy.w);
                    if (cull >= 0) {
                        int sh = ctx->pos_shift;
                        int fog, lt4k;
                        unsigned int c0;
                        unsigned int uv0, uv1, uv2;
                        ot_depth = maxz << sh;
                        if (hdr_sh >= 0) ot_depth = minz << sh;
                        ot_depth >>= 13;
                        lt4k = ot_depth < 4096;
                        SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[0].sxy.w, lt4k);
                        if (!lt4k) ot_depth = 4095;
                        fog = 0;
                        if (nofog == 0)
                            fog = ctx->fog_lut[ot_depth];
                        c0 = gt3_poly->rgb0;
                        GTE_LD_GOURAUD_DP(c0, gt3_poly->rgb1, gt3_poly->rgb2, fog);
                        ot_shared = ctx->ot.b;
                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                        __asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));
                        ot_bias += ot_depth;
                        GTE_DPCT();
                        ot_offset = (unsigned int)ot_bias << 2;
                        pass_cur_hdr_slot = (unsigned int)(ot_shared + ot_offset);
                        SMC_BBOX3_CHECK_SPLIT(ctx,
                                    ctx->vbuf.clip.v[0].sxy.s.sx,
                                    ctx->vbuf.clip.v[1].sxy.s.sx,
                                    ctx->vbuf.clip.v[2].sxy.s.sx,
                                    ctx->vbuf.clip.v[0].sxy.s.sy,
                                    ctx->vbuf.clip.v[1].sxy.s.sy,
                                    ctx->vbuf.clip.v[2].sxy.s.sy,
                                    pass_flg_shift, continue);
                        uv0 = gt3_poly->uv0;
                        uv1 = gt3_poly->uv1;
                        uv2 = gt3_poly->uv2;
                        if (pass_flg_shift < 0) {
                            ctx->poly_ptr = gt3_poly;
                            ctx->save_count = pass_r24;
                            ctx->save_hdr = hdr;
                            ctx->save_v0 = vert0;
                            ctx->save_v1 = vert1;
                            ctx->save_v2 = vert2;
                            ctx->clip_ot = ((void *)pass_cur_hdr_slot);
                            ctx->clip_pkt = pkt;
                            ctx->clip_or_subdiv.clip_nverts = 3;
                            ctx->clip_tex = uv1;
                            SWL_OFF(uv0, ctx, 165);
                            ctx->vbuf.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                            GTE_SWC2_V(20, ctx->clip_rgb);
                            GTE_SWC2_V(20, ctx->vbuf.clip.v[0].rgb);
                            GTE_SWC2_V(21, ctx->vbuf.clip.v[1].rgb);
                            GTE_SWC2_V(22, ctx->vbuf.clip.v[2].rgb);
                            smc_st_clip_v210(ctx);
                            clip_poly_gt(ctx);
                            pkt = (GpuPolyGT3 *)ctx->clip_pkt_out;
                            gt3_poly = ctx->poly_ptr;
                            pass_r24 = ctx->save_count;
                            hdr = ctx->save_hdr;
                            vert0 = ctx->save_v0;
                            vert1 = ctx->save_v1;
                            vert2 = ctx->save_v2;
                        } else {
                            pkt->tag = 0x09000000;
                            ADD_PRIM(((void *)pass_cur_hdr_slot), pkt);
                            pkt->uv0 = uv0;
                            pkt->uv1 = uv1;
                            pkt->uv2 = uv2;
                            GTE_SWC2_V(12, pkt->xy2);
                            GTE_SWC2_V(13, pkt->xy1);
                            GTE_SWC2_V(14, pkt->xy0);
                            GTE_SWC2_V(20, pkt->rgb0);
                            GTE_SWC2_V(21, pkt->rgb1);
                            GTE_SWC2_V(22, pkt->rgb2);
                            pkt++;
                        }
                    }
                }
            }
        }
        mesh = ctx->mesh;
        ctx->poly_ptr = gt3_poly;
        ctx->pkt = pkt;
    }

    /* 8. POLY_GT4 */
    pass_poly_cnt = mesh->n_gt4;
    pass_r12 = (int)ctx->poly_ptr;
    if ((unsigned short)pass_poly_cnt != 0) {
        unsigned int hdr;
        Vec3Word *verts;
        pass_r8 = (int)ctx->pkt;
        hdr = ((ScenePolyGT4 *)pass_r12)->hdr;
        verts = ctx->verts.v;
        textured_v0 = &verts[hdr & 0x3ff];
        textured_v1 = &verts[(hdr >> 10) & 0x3ff];
        textured_v2 = &verts[(hdr >> 20) & 0x3ff];
        for (; pass_poly_cnt != 0; pass_r12 += sizeof(ScenePolyGT4)) {
            int sz4;
            int opz2;
            int rtps_flag;
            int minz;
            int maxz;
            unsigned int w1;
            unsigned int *ot_e;
            int opz1, cull;
            Vec3Word *vert3;
            GTE_LWC2_V3_SAVE0(textured_v1, textured_v2, textured_v0, ctx->vbuf.clip.v[1].pos.w.xy, ctx->vbuf.clip.v[1].pos.w.zp);
            verts = ctx->verts.v;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(verts) : "0"(verts));
            pass_cur_hdr_slot = hdr;
            GTE_RTPT();
            w1 = ((ScenePolyGT4 *)pass_r12)->w1;
            hdr = ((ScenePolyGT4 *)pass_r12)[1].hdr;
            vert3 = &verts[w1 & 0x3ff];
            pass_z = vert3->w.xy;
            pass_v3_w1 = vert3->w.zp;
            GTE_SWC2_V(12, ctx->vbuf.clip.v[1].sxy.w);
            GTE_SWC2_V(12, ((GpuPolyGT4 *)pass_r8)->xy1);
            SMC_CFC2_FLAG(quad_rtpt_flags);
            pass_r14 = ctx->near_z;
            /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
            __asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));
            pass_poly_cnt--;
            GTE_NCLIP();
            textured_v0 = &verts[hdr & 0x3ff];
            textured_v1 = &verts[(hdr >> 10) & 0x3ff];
            opz1 = smc_ld_v0_rd_opz(pass_z, pass_v3_w1);
            GTE_MFC2(17, minz);
            GTE_MFC2(18, pass_v3_w1);
            GTE_MFC2(19, quad_depth3);
            pass_r24 = (int)(pass_cur_hdr_slot << 1);
            pass_r25 = w1 & 0x400;
            GTE_RTPS();
            textured_v2 = &verts[(hdr >> 20) & 0x3ff];
            SMC_QUAD_MINMAX_Z_B(minz, maxz, pass_v3_w1, quad_depth3, opz1);
            SMC_CFC2_FLAG(rtps_flag);
            GTE_MFC2(19, sz4);
            pass_flg_shift = ctx->pos_shift;
            quad_fog_lut = ctx->fog_lut;
            GTE_NCLIP();
            if (maxz < sz4) maxz = sz4;
            if (sz4 < minz) minz = sz4;
            {
                int lt = maxz < (int)pass_r14;
                pass_r14 = quad_rtpt_flags | rtps_flag;
                if (!lt) {
                    GTE_MFC2(24, opz2);
                    GTE_SWC2_V(12, ctx->vbuf.clip.v[2].sxy.w);
                    opz1 &= opz2;
                    cull = opz1 & (int)pass_cur_hdr_slot;
                    if ((int)pass_r14 < 0) {
                        cull = 0;
                        if ((int)pass_cur_hdr_slot < 0) {
                            smc_st_clip_v20(ctx);
                            cull = clip_backface_test(ctx,
                                                      &ctx->vbuf.clip.v[1].pos.s,
                                                      &ctx->vbuf.clip.v[0].pos.s,
                                                      &ctx->vbuf.clip.v[2].pos.s);
                        }
                    }
                    GTE_SWC2(13, ctx->vbuf.clip.v[0].sxy.w);
                    if (cull >= 0) {
                        int fog, lt4k;
                        unsigned int c0, c1;
                        unsigned int uv0, uv1, uv2;
                        sz4 = maxz << pass_flg_shift;
                        if (pass_r24 >= 0) sz4 = minz << pass_flg_shift;
                        sz4 >>= 13;
                        lt4k = sz4 < 4096;
                        SMC_SWC2_AFTER(14, ctx->vbuf.clip.v[3].sxy.w, lt4k);
                        if (!lt4k) sz4 = 4095;
                        fog = 0;
                        if (pass_r25 == 0)
                            fog = quad_fog_lut[sz4];
                        smc_ld_rgb_ir0(&((ScenePolyGT4 *)pass_r12)->rgb0, fog);
                        opz2 = (pass_r24 >> 31) & 0x60;
                        GTE_DPCS();
                        opz2 += sz4;
                        quad_ot = ctx->ot.w;
                        pass_z = (int)((ScenePolyGT4 *)pass_r12)->rgb2;
                        quad_rgb3 = ((ScenePolyGT4 *)pass_r12)->rgb3;
                        ot_e = quad_ot + opz2;
                        c1 = ((ScenePolyGT4 *)pass_r12)->rgb1;
                        GTE_MFC2(22, c0);
                        smc_ld_rgb_fifo(c1, (unsigned int)pass_z, quad_rgb3);
                        ctx->clip_rgb = c0;
                        ctx->vbuf.clip.v[0].rgb = c0;
                        GTE_DPCT();
                        ((GpuPolyGT4 *)pass_r8)->rgb0 = c0;
                        SMC_BBOX4_CHECK(ctx,
                                    ctx->vbuf.clip.v[0].sxy.s.sx,
                                    ctx->vbuf.clip.v[1].sxy.s.sx,
                                    ctx->vbuf.clip.v[2].sxy.s.sx,
                                    ctx->vbuf.clip.v[3].sxy.s.sx,
                                    ctx->vbuf.clip.v[0].sxy.s.sy,
                                    ctx->vbuf.clip.v[1].sxy.s.sy,
                                    ctx->vbuf.clip.v[2].sxy.s.sy,
                                    ctx->vbuf.clip.v[3].sxy.s.sy,
                                    pass_r14, continue);
                        uv2 = ((ScenePolyGT4 *)pass_r12)->uv23;
                        uv0 = ((ScenePolyGT4 *)pass_r12)->uv0;
                        uv1 = ((ScenePolyGT4 *)pass_r12)->uv1;
                        if ((int)pass_r14 < 0) {
                            ctx->poly_ptr = ((ScenePolyGT4 *)pass_r12);
                            ctx->save_count = pass_poly_cnt;
                            ctx->save_hdr = hdr;
                            ctx->save_v0 = textured_v0;
                            ctx->save_v1 = textured_v1;
                            ctx->save_v2 = textured_v2;
                            ctx->clip_ot = ot_e;
                            ctx->clip_pkt = ((GpuPolyGT4 *)pass_r8);
                            ctx->clip_or_subdiv.clip_nverts = 4;
                            ctx->clip_tex = uv1;
                            SWL_OFF(uv0, ctx, 165);
                            ctx->vbuf.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                            uv2 >>= 16;
                            ctx->vbuf.clip.v[3].u = ((uv2 << 7) & 0x7f80) | 0x40;
                            ctx->vbuf.clip.v[3].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                            GTE_SWC2_V(20, ctx->vbuf.clip.v[1].rgb);
                            GTE_SWC2_V(21, ctx->vbuf.clip.v[2].rgb);
                            GTE_SWC2_V(22, ctx->vbuf.clip.v[3].rgb);
                            smc_st_clip_v320(ctx);
                            clip_poly_gt(ctx);
                            pass_r8 = (int)ctx->clip_pkt_out;
                            pass_r12 = (int)ctx->poly_ptr;
                            pass_poly_cnt = ctx->save_count;
                            hdr = ctx->save_hdr;
                            textured_v0 = ctx->save_v0;
                            textured_v1 = ctx->save_v1;
                            textured_v2 = ctx->save_v2;
                        } else {
                            ((GpuPolyGT4 *)pass_r8)->tag = 0x0c000000;
                            ADD_PRIM(ot_e, ((GpuPolyGT4 *)pass_r8));
                            ((GpuPolyGT4 *)pass_r8)->uv0 = uv0;
                            ((GpuPolyGT4 *)pass_r8)->uv1 = uv1;
                            ((GpuPolyGT4 *)pass_r8)->uv3 = uv2;
                            SWL_OFF(uv2, ((GpuPolyGT4 *)pass_r8), 37);
                            GTE_SWC2_V(12, ((GpuPolyGT4 *)pass_r8)->xy3);
                            GTE_SWC2_V(13, ((GpuPolyGT4 *)pass_r8)->xy0);
                            GTE_SWC2_V(14, ((GpuPolyGT4 *)pass_r8)->xy2);
                            GTE_SWC2_V(20, ((GpuPolyGT4 *)pass_r8)->rgb1);
                            GTE_SWC2_V(21, ((GpuPolyGT4 *)pass_r8)->rgb3);
                            GTE_SWC2_V(22, ((GpuPolyGT4 *)pass_r8)->rgb2);
                            pass_r8 += sizeof(GpuPolyGT4);
                        }
                    }
                }
            }
        }
        mesh = ctx->mesh;
        ctx->poly_ptr = ((ScenePolyGT4 *)pass_r12);
        ctx->pkt = ((GpuPolyGT4 *)pass_r8);
    }

    return mesh;
}
