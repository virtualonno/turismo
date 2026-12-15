#include "course_block_types.h"
#include "clip_poly_ctx.h"
struct BillboardRenderCtx;
void *draw_course_billboards(struct BillboardRenderCtx *ctx, void *poly_ptr, int count);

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

static __inline__ void course_clip_ld_rgb_dp(const CoursePolyFlat *p_rec, int dp)
{
    __asm__ volatile (
        ".set noreorder\n\t"
        "lwc2 $6, 8(%0)\n\t"
        "mtc2 %1, $8\n\t"
        ".set reorder"
        : : "r"(p_rec), "r"(dp));
}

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
    r0 = (ctx)->mv_mat.w[0]; \
    r1 = (ctx)->mv_mat.w[2]; \
    GTE_LCIR_SF0(); \
    r2 = (ctx)->mv_mat.w[4]; \
    GTE_CTC2_MEM(0, r0); \
    GTE_CTC2(2, r1); \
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
        int _bmin, _bx1, _bc1, _bx2, _bmax, _bc2; \
        int _blim, _bspan, _bcap; \
        _bmin = (sx0); _bx1 = (sx1); _bmax = _bmin; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmin < _bx1; \
        if (_bc1) _bmin = _bx1; _bx2 = (sx2); if (_bc2) _bmax = _bx1; \
        _bc1 = _bx2 < _bmin; _bc2 = _bmax < _bx2; \
        if (_bc1) _bmin = _bx2; _bx1 = (sx3); if (_bc2) _bmax = _bx2; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmax < _bx1; \
        if (_bc1) _bmin = _bx1; _bcap = 1023; if (_bc2) _bmax = _bx1; \
        _blim = ctx->scr_w; _bspan = _bmax - _bmin; \
        if (_bmax <= 0 || _bmin >= _blim) on_reject; \
        flg |= (_bcap - _bspan); \
    } \
    { \
        int _bmin, _bx1, _bc1, _bx2, _bmax, _bc2; \
        int _blim, _bspan, _bcap; \
        _bmin = (sy0); _bx1 = (sy1); _bmax = _bmin; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmin < _bx1; \
        if (_bc1) _bmin = _bx1; _bx2 = (sy2); if (_bc2) _bmax = _bx1; \
        _bc1 = _bx2 < _bmin; _bc2 = _bmax < _bx2; \
        if (_bc1) _bmin = _bx2; _bx1 = (sy3); if (_bc2) _bmax = _bx2; \
        _bc1 = _bx1 < _bmin; _bc2 = _bmax < _bx1; \
        if (_bc1) _bmin = _bx1; _bcap = 511; if (_bc2) _bmax = _bx1; \
        _blim = ctx->scr_h; _bspan = _bmax - _bmin; \
        if (_bmax <= 0 || _bmin >= _blim) on_reject; \
        on_span_y; \
    } \
}

#define BBOX4_CHECK(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) \
    BBOX4_CHECK_CORE(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject, (flg) |= (_bcap - _bspan))

void draw_course_block_clipped(CourseBlockRenderCtx *ctx, CourseBlock *obj, int lod)
{
    int pass_shift_s;
    unsigned int pass_subdiv_or_hdr;
    int pass_gt4_flg;
    int clip_intersection;
    int pass_md;
    void *pass_ot;
    int quad_count;
    unsigned int pass_nofog;
    int pass_shift;
    SVECTOR *prefetched_vertex;
    int quad_flags;
    unsigned int next_header;
    unsigned int pass_hdr_nofog;
    int pass_count_flg;
    unsigned short *fog_lut_shared;
    int pool_flags_shared;
    int sy_shared;
    int sx_shared;
    unsigned int hdr_shared;
    int pass_flg_near_z;
    unsigned int pass_ft4_hdr_ot_bias;
    unsigned int pass_24_u;
    unsigned int *quad_ot;
    SVECTOR *pass_v_25;
    unsigned int pass_w1_17;
    void *pass_19_f3_ft4;
    int tri_depth_shift;
    int tri_near_z;
    int quad_area1;
    pass_w1_17 = (unsigned int)(&obj->main_mesh);
    if (lod != 0) {
        pass_w1_17 = (unsigned int)(obj->lod_mesh);
    }
    ctx->obj = obj;
    ctx->verts = ((CourseBlockMesh *)pass_w1_17)->verts;
    setup_course_block_matrix((struct CourseBlockCam *)ctx, (struct CourseBlockTarget *)obj);
    { void *p0 = ((CourseBlockMesh *)pass_w1_17)->polys; ctx->poly_ptr = p0; }

    /* 1. POLY_F3 */
    {
        unsigned int cur_hdr;
        CoursePolyFlat *poly = (CoursePolyFlat *)ctx->poly_ptr;
        pass_count_flg = ((CourseBlockMesh *)pass_w1_17)->n_f3;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)pass_count_flg != 0) {
            SVECTOR *f3_v2;
            POLY_F3 *pkt = (POLY_F3 *)ctx->pkt;
            unsigned int hdr = poly->hdr;
            SVECTOR *verts = ctx->verts;
            unsigned int idx;
            SVECTOR *vert1;
            idx = (hdr & 0x1ff) << 3; pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 15) & 0xff8; f3_v2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            for (; pass_count_flg != 0; poly++) {
                    int sz1, sz2, sz3, opz, cull, cmp;
                    unsigned int w1;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(vert1, (SVECTOR *)pass_24_u, f3_v2);
                    pass_count_flg--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = poly[1].hdr;
                    w1 = poly->w1;
                    idx = (hdr & 0x1ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts = ctx->verts;
                    tri_near_z = ctx->near_z;
                    tri_depth_shift = ctx->pos_shift;
                    pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 6) & 0xff8;
                    vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 15) & 0xff8;
                    f3_v2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    pass_flg_near_z = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_19_f3_ft4 = ctx->ot;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    pass_shift = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    pass_shift &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= tri_near_z) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)cur_hdr;
                        if (pass_flg_near_z < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            sz1 >>= tri_depth_shift;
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
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = f3_v2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->clip_or_subdiv.clip_nverts = 3;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                clip_poly_flat(ctx);
                                pkt = (POLY_F3 *)ctx->clip_pkt_out;
                                poly = (CoursePolyFlat *)ctx->poly_ptr;
                                pass_count_flg = ctx->save_count;
                                hdr = ctx->save_hdr;
                                pass_24_u = (unsigned int)ctx->save_v0;
                                vert1 = ctx->save_v1;
                                f3_v2 = ctx->save_v2;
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
    pass_v_25 = (SVECTOR *)(int)((CourseBlockMesh *)pass_w1_17)->n_f4;
    pass_24_u = (unsigned int)ctx->poly_ptr;
    ctx->mesh = (CourseBlockMesh *)pass_w1_17;
    if ((unsigned short)(int)pass_v_25 != 0) {
        SVECTOR *verts;
        SVECTOR *vert2;
        POLY_F4 *pkt = (POLY_F4 *)ctx->pkt;
        unsigned int idx;
        SVECTOR *vert0;
        SVECTOR *vert1;
        next_header = ((CoursePolyFlat *)pass_24_u)->hdr;
        verts = ctx->verts;
        idx = (next_header & 0x1ff) << 3; vert0 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (next_header >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (next_header >> 15) & 0xff8; vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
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
                GTE_LWC2_V3_SAVE0_POS(vert1, vert2, vert0, ctx->scratch.clip.v[1].pos);
                verts = ctx->verts;
                /* kept: anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2. */
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_hdr = next_header;
                GTE_RTPT();
                pass_w1_17 = ((CoursePolyFlat *)pass_24_u)->w1;
                next_header = ((CoursePolyFlat *)pass_24_u)[1].hdr;
                {
                    unsigned int *vert3 = (unsigned int *)&verts[pass_w1_17 & 0x1ff];
                    v3_w0 = vert3[0];
                    v3_w1 = vert3[1];
                }
                GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                GTE_SWC2_V(12, pkt->x1);
                quad_flags = course_clip_read_flag();
                pass_flg_near_z = ctx->near_z;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));
                pass_v_25 = (SVECTOR *)((int)pass_v_25 - 1);
                GTE_NCLIP();
                idx = (next_header & 0x1ff) << 3; vert0 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                idx = (next_header >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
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
                idx = (next_header >> 15) & 0xff8; vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                COURSE_CLIP_LD_RGB_READ_FLG_SZ3(((CoursePolyFlat *)pass_24_u), rtps_flag, sz4);
                quad_flags |= rtps_flag;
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
                    if (quad_flags < 0) {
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
                                    quad_flags, continue);
                        if (quad_flags < 0) {
                            ctx->poly_ptr = (void *)pass_24_u;
                            ctx->save_count = (int)pass_v_25;
                            ctx->save_hdr = next_header;
                            ctx->save_v0 = vert0;
                            ctx->save_v1 = vert1;
                            ctx->save_v2 = vert2;
                            ctx->clip_ot = ot_e;
                            ctx->clip_pkt = pkt;
                            ctx->clip_or_subdiv.clip_nverts = 4;
                            GTE_SWC2_V(22, ctx->clip_rgb);
                            course_clip_store_v012_pos(&ctx->scratch.clip.v[3].pos, &ctx->scratch.clip.v[2].pos, &ctx->scratch.clip.v[0].pos);
                            clip_poly_flat(ctx);
                            pkt = (POLY_F4 *)ctx->clip_pkt_out;
                            pass_24_u = (unsigned int)ctx->poly_ptr;
                            pass_v_25 = (SVECTOR *)ctx->save_count;
                            next_header = ctx->save_hdr;
                            vert0 = ctx->save_v0;
                            vert1 = ctx->save_v1;
                            vert2 = ctx->save_v2;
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
                  } while (pass_24_u = (unsigned int)((CoursePolyFlat *)pass_24_u + 1), (int)pass_v_25 != 0);       }
        pass_w1_17 = (unsigned int)(ctx->mesh);
        ctx->poly_ptr = (void *)pass_24_u;
        ctx->pkt = pkt;
    }

    /* 3. POLY_G3 */
    {
        unsigned int cur_hdr;
        SVECTOR *verts;
        CoursePolyG3 *poly;
        pass_count_flg = ((CourseBlockMesh *)pass_w1_17)->n_g3;
        poly = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)pass_count_flg != 0) {
            SVECTOR *g3_v2;
            POLY_G3 *pkt = (POLY_G3 *)ctx->pkt;
            unsigned int idx;
            SVECTOR *vert1;
            next_header = poly->hdr;
            verts = ctx->verts;
            idx = (next_header & 0x1ff) << 3; pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (next_header >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (next_header >> 15) & 0xff8; g3_v2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            for (; pass_count_flg != 0; poly++) {
                    int sz1, sz2, sz3, opz, cull, cmp;
                    unsigned int w1;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(vert1, (SVECTOR *)pass_24_u, g3_v2);
                    pass_count_flg--;
                    cur_hdr = next_header;
                    GTE_RTPT();
                    next_header = poly[1].hdr;
                    w1 = poly->w1;
                    idx = (next_header & 0x1ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts = ctx->verts;
                    tri_near_z = ctx->near_z;
                    tri_depth_shift = ctx->pos_shift;
                    pass_24_u = (unsigned int)COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (next_header >> 6) & 0xff8;
                    vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (next_header >> 15) & 0xff8;
                    g3_v2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    pass_flg_near_z = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    pass_shift_s = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    pass_shift_s &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= tri_near_z) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)cur_hdr;
                        if (pass_flg_near_z < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                CLIP_BACKFACE_TEST(ctx, &ctx->scratch.clip.v[0].pos.s, &ctx->scratch.clip.v[1].pos.s, &ctx->scratch.clip.v[2].pos.s, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            unsigned int c0;
                            sz1 >>= tri_depth_shift;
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
                            c0 = poly->rgb0;
                            GTE_LD_GOURAUD_DP(c0, poly->rgb1, poly->rgb2, fog);
                            ot_e = (unsigned int *)pass_ot + pass_shift_s;
                            GTE_DPCT();
                            BBOX3_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy,
                                        pass_flg_near_z, continue);
                            if (pass_flg_near_z < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_count_flg;
                                ctx->save_hdr = next_header;
                                ctx->save_v0 = (SVECTOR *)pass_24_u;
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = g3_v2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->clip_or_subdiv.clip_nverts = 3;
                                GTE_SWC2_V(20, ctx->clip_rgb);
                                GTE_SWC2_V(20, ctx->scratch.clip.v[0].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[2].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[1].pos, &ctx->scratch.clip.v[0].pos, &ctx->scratch.clip.v[2].pos);
                                clip_poly_g(ctx);
                                pkt = (POLY_G3 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG3 *)ctx->poly_ptr;
                                pass_count_flg = ctx->save_count;
                                next_header = ctx->save_hdr;
                                pass_24_u = (unsigned int)ctx->save_v0;
                                vert1 = ctx->save_v1;
                                g3_v2 = ctx->save_v2;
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
        SVECTOR *verts;
        CoursePolyG4 *poly;
        quad_count = ((CourseBlockMesh *)pass_w1_17)->n_g4;
        poly = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)quad_count != 0) {
            SVECTOR *g4_v1;
            PktG4 *pkt = (PktG4 *)ctx->pkt;
            unsigned int idx;
            SVECTOR *vert0;
            hdr_shared = poly->hdr;
            verts = ctx->verts;
            vert0 = &verts[hdr_shared & 0x1ff];
            idx = (hdr_shared >> 6) & 0xff8; g4_v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr_shared >> 15) & 0xff8; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            if (quad_count != 0) {
                do {
                    int rtps_flag, sz2, sz4, opz1, opz2, cull, cmp;
                    int sz1;
                    int sz3;
                    unsigned int cur_hdr;
                    unsigned int v3_w0;
                    unsigned int v3_w1;
                    unsigned int *ot;
                    unsigned int *ot_e;
                    GTE_LWC2_V3_SAVE0_POS(g4_v1, pass_v_25, vert0, ctx->scratch.clip.v[1].pos);
                    verts = ctx->verts;
                    /* kept: anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2. */
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr_shared;
                    GTE_RTPT();
                    pass_24_u = poly->w1;
                    hdr_shared = poly[1].hdr;
                    {
                        unsigned int *vert3 = (unsigned int *)&verts[pass_24_u & 0x1ff];
                        v3_w0 = vert3[0];
                        v3_w1 = vert3[1];
                    }
                    GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                    GTE_SWC2_V(12, pkt->p.x1);
                    quad_flags = course_clip_read_flag();
                    pass_count_flg = ctx->near_z;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));
                    quad_count--;
                    GTE_NCLIP();
                    vert0 = &verts[hdr_shared & 0x1ff];
                    idx = (hdr_shared >> 6) & 0xff8; g4_v1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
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
                    idx = (hdr_shared >> 15) & 0xff8; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    COURSE_CLIP_LD_RGB_READ_FLG_SZ3(poly, rtps_flag, sz4);
                    quad_flags |= rtps_flag;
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
                        if (quad_flags < 0) {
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
                                        quad_flags, continue);
                            if (quad_flags < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = quad_count;
                                ctx->save_hdr = hdr_shared;
                                ctx->save_v0 = vert0;
                                ctx->save_v1 = g4_v1;
                                ctx->save_v2 = pass_v_25;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->clip_or_subdiv.clip_nverts = 4;
                                GTE_SWC2_V(20, ctx->scratch.clip.v[1].rgb);
                                GTE_SWC2_V(21, ctx->scratch.clip.v[2].rgb);
                                GTE_SWC2_V(22, ctx->scratch.clip.v[3].rgb);
                                course_clip_store_v012_pos(&ctx->scratch.clip.v[3].pos, &ctx->scratch.clip.v[2].pos, &ctx->scratch.clip.v[0].pos);
                                clip_poly_g(ctx);
                                pkt = (PktG4 *)ctx->clip_pkt_out;
                                poly = (CoursePolyG4 *)ctx->poly_ptr;
                                quad_count = ctx->save_count;
                                hdr_shared = ctx->save_hdr;
                                vert0 = ctx->save_v0;
                                g4_v1 = ctx->save_v1;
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
                      } while (poly++, quad_count != 0);       }
            pass_w1_17 = (unsigned int)(ctx->mesh);
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 5. POLY_FT3 */
    {
        unsigned int cur_hdr;
        SVECTOR *verts;
        SVECTOR *vert2;
        int screen_h;
        int flag_or_tpage;
        int screen_w;
        CoursePolyFlat *poly;
        pass_24_u = ((CourseBlockMesh *)pass_w1_17)->n_ft3;
        poly = (CoursePolyFlat *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)pass_24_u != 0) {
            PktFT3 *pkt = (PktFT3 *)ctx->pkt;
            unsigned int hdr = poly->hdr;
            unsigned int idx;
            SVECTOR *vert1;
            verts = ctx->verts;
            idx = (hdr & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr >> 15) & 0xff8; vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            for (; pass_24_u != 0; poly++) {
                    int flg;
                    int sz1, sz2, sz3, cull, cmp;
                    int opz;
                    int ot_bias;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(vert1, pass_v_25, vert2);
                    pass_24_u--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = poly[1].hdr;
                    pass_nofog = poly->w1;
                    idx = (hdr & 0x1ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts = ctx->verts;
                    tri_near_z = ctx->near_z;
                    tri_depth_shift = ctx->pos_shift;
                    pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 6) & 0xff8;
                    vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr >> 15) & 0xff8;
                    vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    flg = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= tri_near_z) {
                                            unsigned int nofog = 0x08000000;
                                            GTE_MFC2(24, opz);
                                            cull = opz & (int)cur_hdr;
                                            if (flg < 0) {
                                                cull = 0;
                                                if ((int)cur_hdr < 0) {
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
                                                sz1 >>= tri_depth_shift;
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
                                                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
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
                                                        CourseBlockRenderCtx *sc;
                                                        {
                                                            int md5 = 5;
                                                            ctx->subdiv_max_depth = md5;
                                                        }
                                                        sc = ctx;
                                                        ctx->poly_ptr = poly;
                                                    ctx->save_count = pass_24_u;
                                                    ctx->save_hdr = hdr;
                                                    ctx->save_v0 = pass_v_25;
                                                    ctx->save_v1 = vert1;
                                                    ctx->save_v2 = vert2;
                                                    ctx->clip_ot = ot_e;
                                                    ctx->clip_pkt = pkt;
                                                    ctx->clip_or_subdiv.subdiv_thresh = 1152;
                                                    ctx->scratch.subdiv_v[0].uv.pair = uv0;
                                                    ctx->scratch.subdiv_v[1].uv.pair = uv1;
                                                    ctx->scratch.subdiv_v[2].uv.pair = uv2;
                                                    GTE_SWC2_V(22, ctx->clip_rgb);
                                                    ctx->clip_tex.word = uv1;
                                                    SWL_OFF(uv0, ctx, 165);
                                                    course_clip_store_v012_pos(&ctx->scratch.subdiv_v[1].pos, &ctx->scratch.subdiv_v[0].pos, &ctx->scratch.subdiv_v[2].pos);
                                                    {
                        CourseBlockSubdivVert *vpool;
                        int depth;
                        CourseBlockSubdivVert **pstack;
                        int max_z;
                        int min_z;

                        COURSE_CLIP_LOAD_SUBDIV_POS(sc->scratch.subdiv_v[0].pos);
                        {                            int n;

                            clip_intersection = 0xffff;
                            vpool = ctx->scratch.subdiv_v;
                            GTE_RTPS();
                            max_z = 0;
                            min_z = 0;
                            pass_flg_near_z = ctx->near_z;
                            screen_w = ctx->scr_w;
                            screen_h = ctx->scr_h;
                            {
                                void *p = ctx->clip_pkt;
                                unsigned int crgb;
                                ctx->subdiv_stk[1] = vpool + 1;
                                ctx->subdiv_stk[2] = vpool + 2;
                                crgb = ctx->clip_rgb;
                                n = 3;
                                ctx->subdiv_stk[0] = vpool;
                                ctx->subdiv_last = p;
                                ctx->clip_pkt_out = p;
                                ctx->subdiv_rgb = crgb | 0x08000000;
                            }
                            do {                                int ir3;
                                int f, c;
                                flag_or_tpage = course_clip_read_flag();
                                GTE_MFC2(11, ir3);
                                GTE_SWC2_V(14, vpool->scr.sxy);
                                COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                sx_shared = vpool->scr.c.sx;
                                sy_shared = vpool->scr.c.sy;
                                GTE_RTPS();
                                n--;
                                f = ir3 < pass_flg_near_z;
                                if (sx_shared < 0) f |= 2;
                                c = screen_w < sx_shared;
                                f |= c << 2;
                                if (sy_shared < 0) f |= 8;
                                c = screen_h < sy_shared;
                                f |= c << 4;
                                if (flag_or_tpage < 0) f |= 0x20;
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
                                            clip_intersection &= sf_u;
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
                                int chk = clip_intersection & 0x1f;
                                if (chk == 0) {
                                    chk = max_z - min_z;
                                    pass_subdiv_or_hdr++;
                                    chk >>= pass_subdiv_or_hdr;
                                    chk = max_z - chk;
                                    if (chk >= pass_flg_near_z) {
                                    pstack = sc->subdiv_stk;
                                ft3_subdiv_loop:
                                    {
                                        CourseBlockSubdivVert *p0, *p1, *p2;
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
                                            int sub_flg;
                                            int sz, sub_sx, sub_sy, f, sub_cmp;
                                            sub_flg = course_clip_read_flag();
                                            GTE_MFC2(19, sz);
                                            GTE_SWC2_V(14, vpool->scr.sxy);
                                            COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                            sub_sx = vpool->scr.c.sx;
                                            sub_sy = vpool->scr.c.sy;
                                            GTE_RTPS();
                                            n--;
                                            f = sz < near_z;
                                            if (sub_sx < 0) f |= 2;
                                            sub_cmp = scr_w < sub_sx;
                                            f |= sub_cmp << 2;
                                            if (sub_sy < 0) f |= 8;
                                            sub_cmp = scr_h < sub_sy;
                                            f |= sub_cmp << 4;
                                            if (sub_flg < 0) f |= 0x20;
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
                                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                        pass_24_u = 7;
                                        rgb = sc->clip_rgb;
                                        LOAD_SUBDIV_TEX(flag_or_tpage, clut_hi, sc->clip_tex.word);
                                        i = 2;
                                        prev = 1;
                                        do {
                                            CourseBlockSubdivVert *va;
                                            CourseBlockSubdivVert *vb;
                                            CourseBlockSubdivVert *vc;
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
                                                LWR_OFF(flag_or_tpage, vb, 2);
                                                cp->w.uv0_clut = clut_hi;
                                                cp->w.uv1_tpage = flag_or_tpage;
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
                                            CourseBlockSubdivVert *tv0;
                                            CourseBlockSubdivVert *tv3;
                                            CourseBlockSubdivVert *tv2;
                                            int f0;
                                            int f1;
                                            int f2;
                                            int index = 3; /* center triangle */
                                            if (child == index) {
                                                tv0 = &vpool[0];
                                                tv3 = &vpool[1];
                                                tv2 = &vpool[2];
                                            } else {
                                                index = child;
                                                tv0 = pstack[index];
                                                tv3 = &vpool[index];
                                                if (prev < 0) prev = 2;
                                                tv2 = &vpool[prev];
                                            }
                                            f0 = (unsigned short)tv0->flags;
                                            f1 = (unsigned short)tv3->flags;
                                            f2 = (unsigned short)tv2->flags;
                                            child--;
                                            if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                                int can_subdivide;
                                                int any_ovf;
                                                pass_md = sc->subdiv_max_depth;
                                                any_ovf = (f2 | (f0 | f1)) & 0x20;
                                                can_subdivide = depth < pass_md;
                                                if (any_ovf != 0) {
                                                    pstack[3] = tv0;
                                                    if (can_subdivide) {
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
                                                    unsigned int sub_uv0;
                                                    unsigned int sub_uv1;
                                                    unsigned int sub_uv2;
                                                    int sub_opz;
                                                    COURSE_CLIP_LOAD_SXY012(tv3->scr.sxy, tv0->scr.sxy, tv2->scr.sxy);
                                                    LWL_OFF(sub_uv0, sc, 165);
                                                    sub_uv1 = sc->clip_tex.word;
                                                    GTE_NCLIP();
                                                    {
                                                        unsigned int crgb = sc->clip_rgb;
                                                        LWR_OFF(sub_uv0, tv3, 2);
                                                        cp->w.rgb0 = crgb;
                                                    }
                                                    LWR_OFF(sub_uv1, tv0, 2);
                                                    cp->w.uv0_clut = sub_uv0;
                                                    LWR_NEW(sub_uv2, tv2, 2);
                                                    cp->w.uv1_tpage = sub_uv1;
                                                    cp->w.uv2_pad = sub_uv2;
                                                    {
                                                        int thresh;
                                                        GTE_MFC2(24, sub_opz);
                                                        thresh = sc->clip_or_subdiv.subdiv_thresh;
                                                        GTE_SWC2(12, cp->w.xy0);
                                                        if (sub_opz < 0) sub_opz = -sub_opz;
                                                        thresh = thresh < sub_opz;
                                                        pstack[3] = tv0;
                                                        thresh &= can_subdivide;
                                                        if (thresh != 0) {
                                                            goto ft3_subdiv_push;
                                                        }
                                                        GTE_SWC2_V(13, cp->w.xy1);
                                                        GTE_SWC2_V(14, cp->w.xy2);
                                                        {
                                                            unsigned int nxt;
                                                            thresh = 7;
                                                            nxt = (unsigned int)(cp + 1);
                                                            nxt <<= 8;
                                                            cp->w.len = thresh;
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
                                                    poly = (CoursePolyFlat *)ctx->poly_ptr;
                                                    pass_24_u = ctx->save_count;
                                                    hdr = ctx->save_hdr;
                                                    pass_v_25 = ctx->save_v0;
                                                    vert1 = ctx->save_v1;
                                                    vert2 = ctx->save_v2;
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
    quad_count = ((CourseBlockMesh *)pass_w1_17)->n_ft4;
    pass_24_u = (unsigned int)ctx->poly_ptr;
    ctx->mesh = (CourseBlockMesh *)pass_w1_17;
    if ((unsigned short)quad_count != 0) {
        int near_or_clut;
        int near_or_height;
        PktFT4 *pkt = (PktFT4 *)ctx->pkt;
        SVECTOR *verts = ctx->verts;
        unsigned int idx;

        pass_ft4_hdr_ot_bias = ((CoursePolyFlat *)pass_24_u)->hdr;
        idx = (pass_ft4_hdr_ot_bias & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (pass_ft4_hdr_ot_bias >> 6) & 0xff8; pass_ot = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        idx = (pass_ft4_hdr_ot_bias >> 15) & 0xff8; prefetched_vertex = COURSE_CLIP_VERT_AT_OFF(verts, idx);
        if (quad_count != 0) {
            do {
                int flg;
                int rtps_flag, sz1, sz2, sz3, sz4, cull, cmp;
                int ot_bias;
                unsigned int cur_hdr;
                unsigned int v3_w0;
                unsigned int v3_w1;
                unsigned int *ot_e;
                GTE_LWC2_V3_SAVE0_POS((SVECTOR *)pass_ot, prefetched_vertex, pass_v_25, ctx->scratch.subdiv_v[1].pos);
                verts = ctx->verts;
                /* kept: anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2. */
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_hdr = pass_ft4_hdr_ot_bias;
                GTE_RTPT();
                pass_w1_17 = ((CoursePolyFlat *)pass_24_u)->w1;
                pass_ft4_hdr_ot_bias = ((CoursePolyFlat *)pass_24_u)[1].hdr;
                {
                    unsigned int *vert3 = (unsigned int *)&verts[pass_w1_17 & 0x1ff];
                    v3_w0 = vert3[0];
                    v3_w1 = vert3[1];
                }
                GTE_SWC2_V(12, ctx->scratch.subdiv_v[1].scr.sxy);
                GTE_SWC2_V(12, pkt->p.x1);
                flg = course_clip_read_flag();
                near_or_height = ctx->near_z;
                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                __asm__ ("" : "=r"(near_or_height) : "0"(near_or_height));
                quad_count--;
                GTE_NCLIP();
                idx = (pass_ft4_hdr_ot_bias & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                idx = (pass_ft4_hdr_ot_bias >> 6) & 0xff8; pass_ot = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, quad_area1);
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
                idx = (pass_ft4_hdr_ot_bias >> 15) & 0xff8; prefetched_vertex = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                COURSE_CLIP_LD_RGB_READ_FLG_SZ3(((CoursePolyFlat *)pass_24_u), rtps_flag, sz4);
                flg |= rtps_flag;
                cmp = sz1 < sz4;
                GTE_NCLIP();
                quad_area1 = -quad_area1;
                if (cmp) sz1 = sz4;
                cmp = sz1 < near_or_height; if (!cmp) {
                                        unsigned int nofog = 0x08000000;
                                        sz1 >>= pass_md;
                                        cull = (int)cur_hdr & quad_area1;
                                        quad_ot = ctx->ot;
                                        /* kept: clobbers $s7 ($23) across GTE pass boundary to match GCC 2.7.2 global-alloc coloring. */
                                        __asm__ ("" : : : "$23");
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
                                            ot_e = quad_ot + ot_bias;
                                            GTE_DPCS();
                                            {
                                                unsigned int ti;
                                                tt = ctx->tex_table;
                                                ti = pass_w1_17 << 9;
                                                if (quad_area1 < 0) quad_area1 = -quad_area1;
                                                te = &tt[ti >> 18];
                                                if (pass_gt4_flg < 0) pass_gt4_flg = -pass_gt4_flg;
                                            }
                                            area = quad_area1 + pass_gt4_flg;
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
                                                    diff = _bcap - _bspan;
                                                    flg |= diff;
                                                });
                                            uv0 = uvp[0];
                                            uv1 = uvp[1];
                                            uv2 = uvp[2];
                                            if (flg < 0) {
                                                {
                                                    CourseBlockRenderCtx *sc;
                                                    {
                                                        int md5 = 5;
                                                        ctx->subdiv_max_depth = md5;
                                                    }
                                                    sc = ctx;
                                                    ctx->poly_ptr = (void *)pass_24_u;
                                                ctx->save_count = quad_count;
                                                ctx->save_hdr = pass_ft4_hdr_ot_bias;
                                                ctx->save_v0 = pass_v_25;
                                                ctx->save_v1 = (SVECTOR *)pass_ot;
                                                ctx->save_v2 = prefetched_vertex;
                                                ctx->clip_ot = ot_e;
                                                ctx->clip_pkt = pkt;
                                                ctx->clip_or_subdiv.subdiv_thresh = 2048;
                                                GTE_SWC2_V(22, ctx->clip_rgb);
                                                ctx->clip_tex.word = uv1;
                                                SWL_OFF(uv0, ctx, 165);
                                                ctx->scratch.subdiv_v[0].uv.pair = uv0;
                                                ctx->scratch.subdiv_v[1].uv.pair = uv1;
                                                ctx->scratch.subdiv_v[2].uv.pair = uv2;
                                                SWL_OFF(uv2, ctx, 355);
                                                course_clip_store_v012_pos(&ctx->scratch.subdiv_v[3].pos, &ctx->scratch.subdiv_v[2].pos, &ctx->scratch.subdiv_v[0].pos);
                                                {
                    CourseBlockSubdivVert *vpool;
                    int depth;
                    CourseBlockSubdivVert **pstack;
                    int max_z;
                    int min_z;
                    void *subdiv_cp;
                    COURSE_CLIP_LOAD_SUBDIV_POS(sc->scratch.subdiv_v[0].pos);
                    {                            int n;
                        int ir3;

                        clip_intersection = 0xffff;
                        vpool = ctx->scratch.subdiv_v;
                        GTE_RTPS();
                        {
                            unsigned int srgb;
                            void *p;
                            ir3 = (int)0xf7ffffff;
                            max_z = 0;
                            min_z = 0;
                            n = 4;
                            near_or_clut = ctx->near_z;
                            pass_flg_near_z = ctx->scr_w;
                            near_or_height = ctx->scr_h;
                            p = ctx->clip_pkt;
                            srgb = ctx->clip_rgb;
                            ctx->subdiv_stk[1] = vpool + 1;
                            ctx->subdiv_stk[2] = vpool + 2;
                            ctx->subdiv_stk[0] = vpool;
                            ctx->subdiv_stk[3] = vpool + 3;
                            ctx->subdiv_last = p;
                            ctx->clip_pkt_out = p;
                            ctx->subdiv_rgb = srgb & (unsigned int)ir3;
                        }
                        do {
                            int projection_flags_ft4;
                            int f, c;
                            projection_flags_ft4 = course_clip_read_flag();
                            GTE_SWC2_V(14, vpool->scr.sxy);
                            GTE_MFC2(11, ir3);
                            COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                            sx_shared = vpool->scr.c.sx;
                            sy_shared = vpool->scr.c.sy;
                            GTE_RTPS();
                            n--;
                            f = ir3 < near_or_clut;
                            if (sx_shared < 0) f |= 2;
                            c = pass_flg_near_z < sx_shared;
                            f |= c << 2;
                            if (sy_shared < 0) f |= 8;
                            c = near_or_height < sy_shared;
                            f |= c << 4;
                            if (projection_flags_ft4 < 0) f |= 0x20;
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
                                        clip_intersection &= sf_u;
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
                            int chk = clip_intersection & 0x1f;
                            if (chk == 0) {
                                chk = max_z - min_z;
                                pass_subdiv_or_hdr++;
                                chk >>= pass_subdiv_or_hdr;
                                chk = max_z - chk;
                                chk = chk < near_or_clut;
                                if (!chk) {
                                pstack = sc->subdiv_stk;
                            ft4_subdiv_loop:
                                {
                                    CourseBlockSubdivVert *a, *d, *b, *c;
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
                                        int sub_flg;
                                        int ir3, sub_sx, sub_sy, f, sub_cmp;
                                        sub_flg = course_clip_read_flag();
                                        GTE_SWC2_V(14, vpool->scr.sxy);
                                        GTE_MFC2(11, ir3);
                                        COURSE_CLIP_LOAD_SUBDIV_POS(vpool[1].pos);
                                        sub_sx = vpool->scr.c.sx;
                                        sub_sy = vpool->scr.c.sy;
                                        GTE_RTPS();
                                        n--;
                                        f = ir3 < near_z;
                                        if (sub_sx < 0) f |= 2;
                                        sub_cmp = scr_w < sub_sx;
                                        f |= sub_cmp << 2;
                                        if (sub_sy < 0) f |= 8;
                                        sub_cmp = scr_h < sub_sy;
                                        f |= sub_cmp << 4;
                                        if (sub_flg < 0) f |= 0x20;
                                        vpool->flags = f;
                                        vpool++;
                                    } while (n != 0);
                                    vpool -= 5;
                                }
                                {
                                    int edge_index;
                                    unsigned int tpage_hi;
                                    subdiv_cp = sc->clip_pkt_out;
                                    LOAD_SUBDIV_TEX(tpage_hi, near_or_clut, sc->clip_tex.word);
                                    edge_index = 3;
                                    do {
                                        CourseBlockSubdivVert *vb;
                                        CourseBlockSubdivVert *va;
                                        CourseBlockSubdivVert *vc;
                                        vb = pstack[1];
                                        va = pstack[0];
                                        vc = &vpool[1];
                                        if (edge_index == 0) vb = pstack[-3];
                                        edge_index--;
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
                                            LWR_OFF(near_or_clut, va, 2);
                                            ((PktFT3 *)subdiv_cp)->w.rgb0 = srgb;
                                            LWR_OFF(tpage_hi, vb, 2);
                                            ((PktFT3 *)subdiv_cp)->w.uv0_clut = near_or_clut;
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
                                    } while (edge_index >= 0);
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
                                        CourseBlockSubdivVert *q0;
                                        CourseBlockSubdivVert *q1;
                                        CourseBlockSubdivVert *q2;
                                        CourseBlockSubdivVert *q3;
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
                                                unsigned int sub_uv0, sub_uv1, sub_uv2, sub_uv3;
                                                int opz1;
                                                int child_opz;
                                                COURSE_CLIP_LOAD_SXY012(q1->scr.sxy, q0->scr.sxy, q2->scr.sxy);
                                                subdiv_cp = sc->clip_pkt_out;
                                                LWL_OFF(sub_uv0, sc, 165);
                                                GTE_NCLIP();
                                                sub_uv1 = sc->clip_tex.word;
                                                LWR_OFF(sub_uv0, q1, 2);
                                                LWR_OFF(sub_uv1, q0, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv0_clut = sub_uv0;
                                                LWR_NEW(sub_uv2, q2, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv1_tpage = sub_uv1;
                                                LWR_NEW(sub_uv3, q3, 2);
                                                ((PktFT4 *)subdiv_cp)->w.uv2_pad = sub_uv2;
                                                {
                                                    unsigned int rgb;
                                                    unsigned int xy1;
                                                    PktFT4 *nxt_pkt;
                                                    int thresh;
                                                    GTE_MFC2(24, opz1);
                                                    GTE_LWC2(12, q3->scr.sxy);
                                                    ((PktFT4 *)subdiv_cp)->w.uv3_pad = sub_uv3;
                                                    rgb = sc->clip_rgb;
                                                    xy1 = q1->scr.sxy;
                                                    GTE_NCLIP();
                                                    ((PktFT4 *)subdiv_cp)->w.xy0 = xy1;
                                                    ((PktFT4 *)subdiv_cp)->w.rgb0 = rgb;
                                                    /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                                                    __asm__ volatile ("" : : : "memory");
                                                    {
                                                        unsigned int nxt = 9;
                                                        nxt_pkt = (PktFT4 *)subdiv_cp + 1;
                                                        ((PktFT4 *)subdiv_cp)->w.len = nxt;
                                                        nxt = (unsigned int)nxt_pkt << 8;
                                                        SWL_OFF(nxt, (PktFT4 *)subdiv_cp, 2);
                                                    }
                                                    thresh = sc->clip_or_subdiv.subdiv_thresh;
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
                                                quad_count = ctx->save_count;
                                                pass_ft4_hdr_ot_bias = ctx->save_hdr;
                                                pass_v_25 = ctx->save_v0;
                                                pass_ot = ctx->save_v1;
                                                prefetched_vertex = ctx->save_v2;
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
                   } while (pass_24_u = (unsigned int)((CoursePolyFlat *)pass_24_u + 1), quad_count != 0);      }
        pass_w1_17 = (unsigned int)(ctx->mesh);
        ctx->poly_ptr = (void *)pass_24_u;
        ctx->pkt = pkt;
    }
    /* 7. POLY_GT3 */
    {
        unsigned int cur_hdr;
        SVECTOR *verts;
        SVECTOR *vert2;
        int gte_flag;
        CoursePolyG3 *poly;
        pass_24_u = ((CourseBlockMesh *)pass_w1_17)->n_gt3;
        poly = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)pass_24_u != 0) {
            PktGT3 *pkt = (PktGT3 *)ctx->pkt;
            unsigned int idx;
            hdr_shared = poly->hdr;
            verts = ctx->verts;
            idx = (hdr_shared & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr_shared >> 6) & 0xff8; prefetched_vertex = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (hdr_shared >> 15) & 0xff8; vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            for (; pass_24_u != 0; poly++) {                    int near_z; int sz1, sz2, sz3, cull, cmp;
                    int opz;
                    int ot_bias;
                    int shift;
                    unsigned int *ot_e;
                    GTE_LOAD_V012(prefetched_vertex, pass_v_25, vert2);
                    pass_24_u--;
                    cur_hdr = hdr_shared;
                    GTE_RTPT();
                    hdr_shared = poly[1].hdr;
                    pass_w1_17 = poly->w1;
                    idx = (hdr_shared & 0x1ff) << 3;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ volatile ("" : "=r"(idx) : "0"(idx));
                    verts = ctx->verts;
                    near_z = ctx->near_z;
                    shift = ctx->pos_shift;
                    pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr_shared >> 6) & 0xff8;
                    prefetched_vertex = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (hdr_shared >> 15) & 0xff8;
                    vert2 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    gte_flag = course_clip_read_flag();
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    pass_ot = ctx->ot;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = sz1 < sz2;
                    GTE_NCLIP();
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    if (sz1 >= near_z) {
                        unsigned int nofog = 0x08000000;
                        GTE_MFC2(24, opz);
                        cull = opz & (int)cur_hdr;
                        if (gte_flag < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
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
                                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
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
                            c0 = poly->rgb0;
                            GTE_LD_GOURAUD_DP(c0, poly->rgb1, poly->rgb2, fog);
                            ot_e = (unsigned int *)pass_ot + ot_bias;
                            GTE_DPCT();
                            BBOX3_CHECK(ctx->scratch.clip.v[0].scr.c.sx, ctx->scratch.clip.v[1].scr.c.sx, ctx->scratch.clip.v[2].scr.c.sx,
                                        ctx->scratch.clip.v[0].scr.c.sy, ctx->scratch.clip.v[1].scr.c.sy, ctx->scratch.clip.v[2].scr.c.sy,
                                        gte_flag, continue);
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            uv2 = uvp[2];
                            if (gte_flag < 0) {
                                ctx->poly_ptr = poly;
                                ctx->save_count = pass_24_u;
                                ctx->save_hdr = hdr_shared;
                                ctx->save_v0 = pass_v_25;
                                ctx->save_v1 = prefetched_vertex;
                                ctx->save_v2 = vert2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->clip_or_subdiv.clip_nverts = 3;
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
                                prefetched_vertex = ctx->save_v1;
                                vert2 = ctx->save_v2;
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
        count = ((CourseBlockMesh *)pass_w1_17)->n_gt4;
        poly = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)pass_w1_17;
        if ((unsigned short)count != 0) {
            PktGT4 *pkt = (PktGT4 *)ctx->pkt;
            SVECTOR *verts = ctx->verts;
            unsigned int idx;
            SVECTOR *vert1;
            pass_hdr_nofog = poly->hdr;
            idx = (pass_hdr_nofog & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
            idx = (pass_hdr_nofog >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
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
                    GTE_LWC2_V3_SAVE0_POS(vert1, (SVECTOR *)pass_19_f3_ft4, pass_v_25, ctx->scratch.clip.v[1].pos);
                    verts = ctx->verts;
                    /* kept: anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2. */
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    pass_subdiv_or_hdr = pass_hdr_nofog;
                    GTE_RTPT();
                    pass_24_u = poly->w1;
                    pass_hdr_nofog = poly[1].hdr;
                    {
                        unsigned int *vert3 = (unsigned int *)&verts[pass_24_u & 0x1ff];
                        v3_w0 = vert3[0];
                        v3_w1 = vert3[1];
                    }
                    GTE_SWC2_V(12, ctx->scratch.clip.v[1].scr.sxy);
                    GTE_SWC2_V(12, pkt->p.x1);
                    pass_gt4_flg = course_clip_read_flag();
                    near_z = ctx->near_z;
                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    idx = (pass_hdr_nofog & 0x1ff) << 3; pass_v_25 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    idx = (pass_hdr_nofog >> 6) & 0xff8; vert1 = COURSE_CLIP_VERT_AT_OFF(verts, idx);
                    COURSE_CLIP_MT_V0_READ_OPZ(v3_w0, v3_w1, quad_area1);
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
                    quad_area1 = -quad_area1;
                    if (cmp) sz1 = sz4;
                    if (sz1 >= near_z) {
                        unsigned int nofog = 0x08000000;
                        sz1 >>= pass_md;
                        cull = (int)pass_subdiv_or_hdr & quad_area1;
                        quad_ot = ctx->ot;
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
                            ot_e = quad_ot + ot_bias;
                            GTE_DPCS();
                            {
                                unsigned int ti;
                                tt = ctx->tex_table;
                                ti = pass_24_u << 9;
                                if (quad_area1 < 0) quad_area1 = -quad_area1;
                                te = &tt[ti >> 18];
                                if (near_z < 0) near_z = -near_z;
                            }
                            uvp = te->lo;
                            sz2 = quad_area1 + near_z;
                            if (te->area_thresh < (unsigned int)sz2) {
                                uvp = te->hi;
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
                                ctx->save_v1 = vert1;
                                ctx->save_v2 = (SVECTOR *)pass_19_f3_ft4;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->clip_or_subdiv.clip_nverts = 4;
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
                                vert1 = ctx->save_v1;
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
        void *p = draw_course_billboards(ctx, ctx->poly_ptr, ((CourseBlockMesh *)pass_w1_17)->n_billboards);
        draw_course_light_flares(ctx, p, ((CourseBlockMesh *)pass_w1_17)->n_flares);
    }
}
