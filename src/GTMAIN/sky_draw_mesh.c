#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

#include "sky_model.h"
#include "gtmain_internal.h"

typedef struct {
    SVECTOR pos;
    short sx, sy;
    short u, v;
    unsigned int rgb;
    int tail_padding[3];
} SkyClipVert;

typedef struct SkyMeshScratch {
    short scr_x;
    short scr_y;
    short scr_w;
    short scr_h;
    int before_cam_mat_padding[14];
    short cam_mat[10];
    int before_clip_rgb_padding[18];
    unsigned int clip_rgb;
    int padA0;
    unsigned int clip_clut_tp;
    void *clip_ot;
    unsigned int *clip_pkt;
    int padB0;
    unsigned int *clip_pkt_out;
    short clip_nverts;
    short padBA;
    int padBC[34];
    SkyClipVert clip_v[4];  /* 0x144, 0x164, 0x184, 0x1a4 */
    int pad1C4[80];
    unsigned int *ot;
    SVECTOR *verts;
    unsigned int *pkt;
} RenderScratch;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    int xy1;
    int xy2;
} SkyPktF3;

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktF3 pkt;
} SkyF3;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    int xy1;
    int xy2;
    int xy3;
} SkyPktF4;

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktF4 pkt;
} SkyF4;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int rgb1;
    int xy1;
    unsigned int rgb2;
    int xy2;
} SkyPktG3;

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktG3 pkt;
} SkyG3;

typedef struct {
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

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktG4 pkt;
} SkyG4;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    int xy0;
    unsigned int uv0;
    int xy1;
    unsigned int uv1;
    int xy2;
    unsigned int uv2;
} SkyPktFT3;

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktFT3 pkt;
} SkyFT3;

typedef struct {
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

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktFT4 pkt;
} SkyFT4;

typedef struct {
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

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktGT3 pkt;
} SkyGT3;

typedef struct {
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

typedef struct {
    unsigned int w0;
    unsigned int w1;
    SkyPktGT4 pkt;
} SkyGT4;

extern signed char g_gtmain_dbg_disable_sky_flag;

int clip_poly_flat(void *);
int clip_poly_g(void *);
int clip_poly_gt(void *);
int clip_poly_ft(void *);

#define UNPACK_SKY_V0(dst, verts, w0) ((dst) = &(verts)[(w0) & 0xfff])
#define UNPACK_SKY_V1(dst, verts, w0) ((dst) = (SVECTOR *)((char *)(verts) + (((unsigned int)(w0) >> 9) & 0x7ff8)))
#define UNPACK_SKY_V2(dst, verts, w1) ((dst) = &(verts)[(w1) & 0xfff])
#define UNPACK_SKY_V3(dst, verts, w1) ((dst) = (SVECTOR *)((char *)(verts) + (((unsigned int)(w1) >> 9) & 0x7ff8)))

#define SKY_LOAD_V1(v) __asm__ volatile ( \
    ".set noreorder\n\tlwc2 $2, %0\n\tlwc2 $3, %1\n\t.set reorder" \
    : : "m"(*(unsigned int *)&(v)->vx), "m"(*(unsigned int *)&(v)->vz))

#define COPY_UV3(c, uv0, uv1, uv2) do { \
    unsigned int u0 = (uv0); \
    unsigned int u1 = (uv1); \
    unsigned int u2 = (uv2); \
    do { \
        (c)->clip_clut_tp = u1; \
        SWL_OFF(u0, (c), 165); \
        (c)->clip_v[0].u = ((u0 << 7) & 0x7f80) | 0x40; \
        (c)->clip_v[0].v = ((u0 >> 1) & 0x7f80) | 0x40; \
        (c)->clip_v[1].u = ((u1 << 7) & 0x7f80) | 0x40; \
        (c)->clip_v[1].v = ((u1 >> 1) & 0x7f80) | 0x40; \
        (c)->clip_v[2].v = ((u2 >> 1) & 0x7f80) | 0x40; \
    } while (0); \
    (c)->clip_v[2].u = ((u2 << 7) & 0x7f80) | 0x40; \
} while (0)

#define COPY_GT4_ATTRS(c, pkt) do { \
    (c)->clip_v[0].rgb = (pkt)->rgb0; \
    (c)->clip_v[1].rgb = (pkt)->rgb1; \
    (c)->clip_v[3].rgb = (pkt)->rgb2; \
    (c)->clip_v[2].rgb = (pkt)->rgb3; \
    COPY_UV4((c), (pkt)->uv0, (pkt)->uv1, (pkt)->uv2, (pkt)->uv3); \
} while (0)

#define COPY_UV4(c, uv0, uv1, uv2, uv3) do { \
    unsigned int u0 = (uv0); \
    unsigned int u1 = (uv1); \
    unsigned int u2, u3; \
    (c)->clip_clut_tp = u1; \
    SWL_OFF(u0, (c), 165); \
    (c)->clip_v[0].u = ((u0 << 7) & 0x7f80) | 0x40; \
    (c)->clip_v[0].v = ((u0 >> 1) & 0x7f80) | 0x40; \
    u2 = (uv2); \
    (c)->clip_v[1].u = ((u1 << 7) & 0x7f80) | 0x40; \
    (c)->clip_v[1].v = ((u1 >> 1) & 0x7f80) | 0x40; \
    u3 = (uv3); \
    (c)->clip_v[3].u = ((u2 << 7) & 0x7f80) | 0x40; \
    (c)->clip_v[3].v = ((u2 >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[2].u = ((u3 << 7) & 0x7f80) | 0x40; \
    (c)->clip_v[2].v = ((u3 >> 1) & 0x7f80) | 0x40; \
} while (0)

#define SKY_ADD_PRIM_3(ot, pkt, p_xy1, p_xy2) { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(pkt) << 8; \
    (pkt)->xy1 = (p_xy1); \
    (pkt)->xy2 = (p_xy2); \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
}

#define SKY_ADD_PRIM_4(ot, pkt, p_xy1, p_xy2, p_xy3) do { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(pkt) << 8; \
    (pkt)->xy1 = (p_xy1); \
    (pkt)->xy2 = (p_xy2); \
    (pkt)->xy3 = (p_xy3); \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
} while (0)

#define SKY_TRI_LOOP(SkyType, PktType, count_expr, y_cap, clip_setup, clip_fn) do { \
    int count = (count_expr); \
    SkyType *q; \
    q = (SkyType *)p; \
    if ((unsigned short)count != 0) { \
        SVECTOR *verts; \
        unsigned int w0, w1; \
        SVECTOR *sv0, *sv1, *v2; \
        unsigned int flags; \
        p = 0; \
        verts = ctx->verts; \
        w0 = q->w0; \
        w1 = q->w1; \
        UNPACK_SKY_V0(sv0, verts, w0); \
        UNPACK_SKY_V1(sv1, verts, w0); \
        UNPACK_SKY_V2(v2, verts, w1); \
        flags = w0 >> 24; \
        for (; count != 0; q++) { \
            PktType *pkt = &q->pkt; \
            int h, cap_y; \
            int h_half; \
            GTE_LWC2(0, *(unsigned int *)&sv0->vx); \
            GTE_LWC2(1, *(unsigned int *)&sv0->vz); \
            GTE_LWC2(2, *(unsigned int *)&sv1->vx); \
            GTE_LWC2(3, *(unsigned int *)&sv1->vz); \
            GTE_LWC2(4, *(unsigned int *)&v2->vx); \
            GTE_LWC2(5, *(unsigned int *)&v2->vz); \
            cur_flags = flags; \
            count--; \
            GTE_RTPT(); \
            w0 = q[1].w0; \
            w1 = q[1].w1; \
            verts = ctx->verts; \
            UNPACK_SKY_V0(sv0, verts, w0); \
            UNPACK_SKY_V1(sv1, verts, w0); \
            UNPACK_SKY_V2(v2, verts, w1); \
            flags = w0 >> 24; \
            __asm__ volatile ("cfc2 %0, $26" : "=r"(h)); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg)); \
            h_half = (int)((unsigned int)h >> 1); \
            h = (unsigned int)h < 1024; \
            if (flg < 0) { \
                int z1, z2, z3; \
                if (h) continue; \
                GTE_MFC2(17, z1); \
                GTE_MFC2(18, z2); \
                GTE_MFC2(19, z3); \
                if ((z1 | z2 | z3) < h_half) continue; \
            } \
            if (!h) { \
                int minv, x1, cx1, c2, maxx, limx, spanx, cap; \
                int cy1, maxy, limy, spany; \
                GTE_SWC2_V(12, *(int *)&ctx->clip_v[0].sx); \
                GTE_SWC2_V(13, *(int *)&ctx->clip_v[1].sx); \
                GTE_SWC2_V(14, *(int *)&ctx->clip_v[2].sx); \
                minv = ctx->clip_v[0].sx; \
                maxx = minv; \
                x1 = ctx->clip_v[1].sx; \
                h_half = ctx->clip_v[2].sx; \
                cx1 = x1 < minv; \
                c2 = minv < x1; \
                if (cx1) minv = x1; \
                if (c2) maxx = x1; \
                cx1 = h_half < minv; \
                c2 = maxx < h_half; \
                if (cx1) minv = h_half; \
                cap = 1023; \
                if (c2) maxx = h_half; \
                limx = ctx->scr_w; \
                spanx = maxx - minv; \
                if (maxx <= 0 || minv >= limx) continue; \
                minv = cap - spanx; \
                flg |= minv; \
                minv = ctx->clip_v[0].sy; \
                maxy = minv; \
                x1 = ctx->clip_v[1].sy; \
                h_half = ctx->clip_v[2].sy; \
                cy1 = x1 < minv; \
                c2 = minv < x1; \
                if (cy1) minv = x1; \
                if (c2) maxy = x1; \
                cy1 = h_half < minv; \
                c2 = maxy < h_half; \
                if (cy1) minv = h_half; \
                y_cap = 511; \
                if (c2) maxy = h_half; \
                limy = ctx->scr_h; \
                spany = maxy - minv; \
                if (maxy <= 0 || minv >= limy) continue; \
                minv = y_cap - spany; \
                flg |= minv; \
                if (flg < 0) { \
                    RenderScratch *c = ctx; \
                    int odd; \
                    base = ctx->ot; \
                    odd = cur_flags & 1; \
                    ot_dst = base; \
                    if (odd == 0) ot_dst = base + 1; \
                    c->clip_ot = ot_dst; \
                    ot_dst = ctx->pkt; \
                    c->clip_nverts = 3; \
                    c->clip_pkt = ot_dst; \
                    c->clip_rgb = pkt->rgb0; \
                    clip_setup \
                    GTE_SWC2_V(0, *(int *)&c->clip_v[0].pos.vx); \
                    GTE_SWC2_V(1, *(int *)&c->clip_v[0].pos.vz); \
                    GTE_SWC2_V(2, *(int *)&c->clip_v[1].pos.vx); \
                    GTE_SWC2_V(3, *(int *)&c->clip_v[1].pos.vz); \
                    GTE_SWC2_V(4, *(int *)&c->clip_v[2].pos.vx); \
                    GTE_SWC2_V(5, *(int *)&c->clip_v[2].pos.vz); \
                    clip_fn(c); \
                    ctx->pkt = c->clip_pkt_out; \
                    continue; \
                } \
            } \
            { \
                int sxy0, sxy1, hi, mask, odd; \
                GTE_MFC2(12, sxy0); \
                GTE_MFC2(13, sxy1); \
                GTE_MFC2(14, flg); \
                hi = 0x80008000; \
                mask = sxy0 & sxy1 & flg; \
                odd = cur_flags & 1; \
                if ((mask & hi) == 0) { \
                    unsigned int *ot = ctx->ot; \
                    pkt->xy0 = sxy0; \
                    if (odd == 0) ot += 1; \
                    SKY_ADD_PRIM_3(ot, pkt, sxy1, flg); \
                } \
            } \
        } \
        p = (unsigned char *)q; \
    } \
} while (0)

#define SKY_QUAD_LOOP(SkyType, PktType, count_expr, clip_setup, clip_fn) do { \
    int count = (count_expr); \
    SkyType *q; \
    q = (SkyType *)p; \
    if ((unsigned short)count != 0) { \
        SVECTOR *verts; \
        unsigned int w0, w1; \
        SVECTOR *sv0, *sv1, *v2, *v3; \
        unsigned int flags; \
        p = 0; \
        w0 = q->w0; \
        w1 = q->w1; \
        verts = ctx->verts; \
        UNPACK_SKY_V0(sv0, verts, w0); \
        UNPACK_SKY_V1(sv1, verts, w0); \
        UNPACK_SKY_V2(v2, verts, w1); \
        UNPACK_SKY_V3(v3, verts, w1); \
        flags = w0 >> 24; \
        for (; count != 0; q++) { \
            PktType *pkt = &q->pkt; \
            int flg, clip_flags; \
            unsigned int v3a, v3b; \
            int flg2, h, h_small, z1, z2, z3, z4; \
            GTE_LOAD_V0(sv0); \
            SKY_LOAD_V1(sv1); \
            GTE_SWC2_V(0, *(int *)&ctx->clip_v[0].pos.vx); \
            GTE_SWC2_V(1, *(int *)&ctx->clip_v[0].pos.vz); \
            GTE_LWC2(4, *(unsigned int *)&v2->vx); \
            GTE_LWC2(5, *(unsigned int *)&v2->vz); \
            cur_flags = flags; \
            verts = ctx->verts; \
            GTE_RTPT(); \
            w0 = q[1].w0; \
            w1 = q[1].w1; \
            v3a = ((unsigned int *)v3)[0]; \
            v3b = ((unsigned int *)v3)[1]; \
            UNPACK_SKY_V0(sv0, verts, w0); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg)); \
            GTE_MFC2(17, z1); \
            GTE_MFC2(17, z2); \
            GTE_MFC2(18, z3); \
            GTE_SWC2_V(12, *(int *)&ctx->clip_v[0].sx); \
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0" : : "r"(v3a)); \
            __asm__ volatile ("mtc2 %0, $1\n\t.set reorder" : : "r"(v3b)); \
            flags = w0 >> 24; \
            count--; \
            GTE_RTPS(); \
            UNPACK_SKY_V1(sv1, verts, w0); \
            UNPACK_SKY_V2(v2, verts, w1); \
            UNPACK_SKY_V3(v3, verts, w1); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg2)); \
            __asm__ volatile ("cfc2 %0, $26" : "=r"(h)); \
            clip_flags = flg | flg2; \
            h_small = (unsigned int)h < 1024; \
            if (clip_flags < 0) { \
                if (h_small) continue; \
                GTE_MFC2(19, z4); \
                __asm__ volatile ("" : : "r"(0)); \
            } \
            if (!h_small) { \
                int minv, x1, c1a, c1b, c1c, x2, maxv, limx; \
                int cx2a, cx2b, cy2a, cy2b, limy; \
                GTE_SWC2_V(12, *(int *)&ctx->clip_v[1].sx); \
                GTE_SWC2_V(13, *(int *)&ctx->clip_v[2].sx); \
                GTE_SWC2_V(14, *(int *)&ctx->clip_v[3].sx); \
                minv = ctx->clip_v[0].sx; \
                x1 = ctx->clip_v[1].sx; \
                maxv = minv; \
                c1a = x1 < minv; \
                cx2a = minv < x1; \
                if (c1a) minv = x1; \
                x2 = ctx->clip_v[2].sx; \
                if (cx2a) maxv = x1; \
                c1a = x2 < minv; \
                cx2b = maxv < x2; \
                if (c1a) minv = x2; \
                x1 = ctx->clip_v[3].sx; \
                if (cx2b) maxv = x2; \
                c1b = x1 < minv; \
                cx2a = maxv < x1; \
                if (c1b) minv = x1; \
                if (cx2a) maxv = x1; \
                limx = ctx->scr_w; \
                if (maxv <= 0 || minv >= limx) continue; \
                clip_flags |= minv | (limx - maxv); \
                minv = ctx->clip_v[0].sy; \
                x1 = ctx->clip_v[1].sy; \
                maxv = minv; \
                c1b = x1 < minv; \
                cy2a = minv < x1; \
                if (c1b) minv = x1; \
                x2 = ctx->clip_v[2].sy; \
                if (cy2a) maxv = x1; \
                c1c = x2 < minv; \
                cy2b = maxv < x2; \
                if (c1c) minv = x2; \
                x1 = ctx->clip_v[3].sy; \
                if (cy2b) maxv = x2; \
                c1c = x1 < minv; \
                cy2a = maxv < x1; \
                if (c1c) minv = x1; \
                if (cy2a) maxv = x1; \
                limy = ctx->scr_h; \
                if (maxv <= 0 || minv >= limy) continue; \
                clip_flags |= minv | (limy - maxv); \
                if (clip_flags < 0) { \
                    RenderScratch *c = ctx; \
                    int odd; \
                    base = ctx->ot; \
                    odd = cur_flags & 1; \
                    ot_dst = base; \
                    if (odd == 0) ot_dst = base + 1; \
                    c->clip_ot = ot_dst; \
                    ot_dst = ctx->pkt; \
                    c->clip_nverts = 4; \
                    c->clip_pkt = ot_dst; \
                    c->clip_rgb = pkt->rgb0; \
                    clip_setup \
                    GTE_SWC2_V(0, *(int *)&c->clip_v[2].pos.vx); \
                    GTE_SWC2_V(1, *(int *)&c->clip_v[2].pos.vz); \
                    GTE_SWC2_V(2, *(int *)&c->clip_v[1].pos.vx); \
                    GTE_SWC2_V(3, *(int *)&c->clip_v[1].pos.vz); \
                    GTE_SWC2_V(4, *(int *)&c->clip_v[3].pos.vx); \
                    GTE_SWC2_V(5, *(int *)&c->clip_v[3].pos.vz); \
                    clip_fn(c); \
                    ctx->pkt = c->clip_pkt_out; \
                    continue; \
                } \
            } \
            { \
                int sxy0 = *(int *)&ctx->clip_v[0].sx; \
                int sxy1, sxy2, sxy3, mask, odd; \
                GTE_MFC2(12, sxy1); \
                GTE_MFC2(13, sxy2); \
                GTE_MFC2(14, sxy3); \
                mask = sxy0 & sxy1 & sxy2 & sxy3; \
                odd = cur_flags & 1; \
                if ((mask & 0x80008000) == 0) { \
                    base = ctx->ot; \
                    pkt->xy0 = sxy0; \
                    if (odd == 0) base += 1; \
                    SKY_ADD_PRIM_4(base, pkt, sxy1, sxy2, sxy3); \
                } \
            } \
        } \
        p = (unsigned char *)q; \
    } \
} while (0)

typedef struct {
    unsigned int before_verts_padding[2];
    unsigned int v[8];
} SkyClipVerts;

typedef struct {
    unsigned char before_verts_padding[36];
    SkyClipVerts sub;
} SkyClipBox;

typedef struct {
    SkyClipBox *box;
    unsigned char after_box_padding[0x3e];
    short nx;
    unsigned char after_nx_padding[4];
    short ny;
    unsigned char pad4a[4];
    short d;
    unsigned char after_plane_d_padding[0x2b4];
    unsigned int *ot;
    unsigned char after_ot_padding[8];
    Plane2D plane;
} SkyBackdropScratch;

typedef struct {
    unsigned char pad[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
} SkyBackdropPolyF3;

typedef struct {
    unsigned char pad[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
    unsigned int xy3;
} SkyBackdropPolyF4;

struct ClipBox;
int clip_box_plane_2d(struct ClipBox *, Plane2D *);

static inline void emit_sky_backdrop_tri(unsigned int *ot, unsigned int col, SkyClipVerts *sub, int a, int b, int c)
{
    SkyBackdropPolyF3 *p = (SkyBackdropPolyF3 *)g_gpu_pkt_ptr;
    unsigned int prev_link, sh;
    g_gpu_pkt_ptr = (unsigned int *)p + 5;
    sh = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_link) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_link), "r"(p) : "memory");
    p->len = 4;
    p->xy0 = sub->v[a];
    p->xy1 = sub->v[b];
    p->xy2 = sub->v[c];
    p->rgb = col;
}

static inline void emit_sky_backdrop_quad(unsigned int *ot, unsigned int col, SkyClipVerts *sub, int a, int b, int c, int d)
{
    SkyBackdropPolyF4 *p = (SkyBackdropPolyF4 *)g_gpu_pkt_ptr;
    unsigned int prev_link, sh;
    g_gpu_pkt_ptr = (unsigned int *)p + 6;
    sh = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_link) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_link), "r"(p) : "memory");
    p->len = 5;
    p->xy0 = sub->v[a];
    p->xy1 = sub->v[b];
    p->xy2 = sub->v[c];
    p->xy3 = sub->v[d];
    p->rgb = col;
}

/* GP0 command-word bit distinguishing POLY_F4 (0x28) from POLY_F3 (0x20). */
#define GP0_POLY_QUAD_BIT 0x08000000

enum {
    SKY_MASK_NONE = 0,
    SKY_MASK_TL = 1,
    SKY_MASK_TR = 2,
    SKY_MASK_TOP = 3,
    SKY_MASK_BL = 4,
    SKY_MASK_LEFT = 5,
    SKY_MASK_DIAG_TR_BL = 6,
    SKY_MASK_NOT_BR = 7,
    SKY_MASK_BR = 8,
    SKY_MASK_DIAG_TL_BR = 9,
    SKY_MASK_RIGHT = 10,
    SKY_MASK_NOT_BL = 11,
    SKY_MASK_BOTTOM = 12,
    SKY_MASK_NOT_TR = 13,
    SKY_MASK_NOT_TL = 14,
    SKY_MASK_ALL = 15
};

void draw_sky_backdrop(RenderScratch *ctx_in)
{
    SkyBackdropScratch *ctx = (SkyBackdropScratch *)ctx_in;
    SkyModel *sky = g_gtmain_active_sky_model;
    unsigned int sky_c0 = sky->fill_colors[0];
    unsigned int sky_c1 = sky->fill_colors[1];
    SkyClipBox *box;
    SkyClipVerts *sub;
    unsigned int *ot;
    unsigned int mask;
    unsigned int c0_f3, c0_f4, c1_f3, c1_f4;

    ctx->plane.nx = ctx->nx;
    ctx->plane.ny = ctx->ny;
    ctx->plane.d = ctx->d;

    box = ctx->box;
    sub = &box->sub;
    ot = ctx->ot + 1;

    mask = clip_box_plane_2d(box, &ctx->plane);

    if (mask < 8) {
        c0_f3 = sky_c0 & ~GP0_POLY_QUAD_BIT;
        c0_f4 = sky_c0 | GP0_POLY_QUAD_BIT;
        c1_f3 = sky_c1 & ~GP0_POLY_QUAD_BIT;
        c1_f4 = sky_c1 | GP0_POLY_QUAD_BIT;
    } else {
        c0_f3 = sky_c1 & ~GP0_POLY_QUAD_BIT;
        c0_f4 = sky_c1 | GP0_POLY_QUAD_BIT;
        c1_f3 = sky_c0 & ~GP0_POLY_QUAD_BIT;
        c1_f4 = sky_c0 | GP0_POLY_QUAD_BIT;
    }

    switch (mask) {
    case SKY_MASK_NONE:
    case SKY_MASK_ALL:
        emit_sky_backdrop_quad(ot, c1_f4, sub, 0, 1, 2, 3);
        break;
    case SKY_MASK_TL:
    case SKY_MASK_NOT_TL:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 0, 4, 5);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 5, 1, 3);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 4, 3, 2);
        break;
    case SKY_MASK_TR:
    case SKY_MASK_NOT_TR:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 5, 1, 6);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 5, 0, 2);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 6, 2, 3);
        break;
    case SKY_MASK_TOP:
    case SKY_MASK_BOTTOM:
        emit_sky_backdrop_quad(ot, c0_f4, sub, 4, 0, 6, 1);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 4, 2, 6, 3);
        break;
    case SKY_MASK_BL:
    case SKY_MASK_NOT_BL:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 7, 2, 4);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 7, 0, 4);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 7, 0, 3, 1);
        break;
    case SKY_MASK_LEFT:
    case SKY_MASK_RIGHT:
        emit_sky_backdrop_quad(ot, c0_f4, sub, 5, 0, 7, 2);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 1, 7, 3);
        break;
    case SKY_MASK_NOT_BR:
    case SKY_MASK_BR:
        emit_sky_backdrop_tri(ot, c1_f3, sub, 7, 6, 3);
        emit_sky_backdrop_tri(ot, c0_f3, sub, 7, 6, 1);
        emit_sky_backdrop_quad(ot, c0_f4, sub, 7, 1, 2, 0);
        break;
    case SKY_MASK_DIAG_TR_BL:
    case SKY_MASK_DIAG_TL_BR:
    default:
        break;
    }
}

void draw_sky_mesh(RenderScratch *ctx, int list_idx)
{
    if (g_gtmain_dbg_disable_sky_flag == 0) {
        SkyModel *model = g_gtmain_active_sky_model;
        unsigned char *p;
        unsigned int cur_flags;
        unsigned int *base, *ot_dst;
        int flg;

        gte_set_translation((int *)ctx, 0);
        set_mv_matrix_neg_y((RenderCtx *)ctx, (int)ctx->cam_mat);
        {
            unsigned int *pkt = g_gpu_pkt_ptr;
            SVECTOR *mv = model->verts;
            ctx->verts = mv;
            ctx->pkt = pkt;
        }
        p = model->lists[list_idx];

        SKY_TRI_LOOP(SkyF3, SkyPktF3, model->num_f3, cap, , clip_poly_flat);

        SKY_QUAD_LOOP(SkyF4, SkyPktF4, model->num_f4, , clip_poly_flat);

        SKY_TRI_LOOP(SkyG3, SkyPktG3, model->num_g3, cap_y,
            c->clip_v[0].rgb = pkt->rgb0;
            c->clip_v[1].rgb = pkt->rgb1;
            c->clip_v[2].rgb = pkt->rgb2;, clip_poly_g);

        SKY_QUAD_LOOP(SkyG4, SkyPktG4, model->num_g4,
            c->clip_v[0].rgb = pkt->rgb0;
            c->clip_v[1].rgb = pkt->rgb1;
            c->clip_v[3].rgb = pkt->rgb2;
            c->clip_v[2].rgb = pkt->rgb3;, clip_poly_g);

        SKY_TRI_LOOP(SkyFT3, SkyPktFT3, model->num_ft3, cap_y,
            COPY_UV3(c, pkt->uv0, pkt->uv1, pkt->uv2);, clip_poly_ft);

        SKY_QUAD_LOOP(SkyFT4, SkyPktFT4, model->num_ft4,
            COPY_UV4(c, pkt->uv0, pkt->uv1, pkt->uv2, pkt->uv3);, clip_poly_ft);

        SKY_TRI_LOOP(SkyGT3, SkyPktGT3, model->num_gt3, cap_y,
            c->clip_v[0].rgb = pkt->rgb0;
            c->clip_v[1].rgb = pkt->rgb1;
            c->clip_v[2].rgb = pkt->rgb2;
            COPY_UV3(c, pkt->uv0, pkt->uv1, pkt->uv2);, clip_poly_gt);

        SKY_QUAD_LOOP(SkyGT4, SkyPktGT4, model->num_gt4,
            COPY_GT4_ATTRS(c, pkt);, clip_poly_gt);

        g_gpu_pkt_ptr = ctx->pkt;
    }
}

#include "gtmain_internal.h"

typedef struct SkyRenderScratch {
    unsigned char pad_0[0x304];
    int drawBuf;
} SkyRenderScratch;

struct SkyMeshScratch;
void draw_sky_backdrop(struct SkyMeshScratch *);
void draw_sky_mesh(struct SkyMeshScratch *, int);

void draw_sky(SkyRenderScratch *ctx, int drawBuf, int view)
{
    int idx;

    ctx->drawBuf = drawBuf;
    idx = view - 1;
    if (view == 0) {
        idx = g_gtmain_front_buffer_idx;
    }
    draw_sky_mesh(ctx, idx);
    draw_sky_backdrop(ctx);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "sky_or_music_file.inc"
#else
#include "gt_crt.h"

int find_sky_file_west(void)
{
    return crt_getenv((int)"sky.file");
}
#endif
