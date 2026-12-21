#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "camera_view.h"
#include "gte_inline.h"
#include "gt_render.h"
#include "gt_mesh_render.h"
#include "gtmain_internal.h"

#define ADD_PRIM_SH(ot, p, sh) { \
    unsigned int ot_next_word; \
    LWL_OFF(ot_next_word, ot, 2); \
    SWL_OFF(sh, ot, 2); \
    SWL_OFF(ot_next_word, p, 2); \
}

#define GTE_LD_IR0(fog) __asm__ volatile ("mtc2 %0, $8" : : "r"(fog))
#define SMD_MTC2_NR(reg, val) __asm__ volatile (".set noreorder\n\tmtc2 %0, $" #reg "\n\t.set reorder" : : "r"(val))
#define GTE_NCLIP_SYNC() __asm__ volatile ("nop; nop; c2 0x1400006" : : )
#define GTE_ST_SXY0(mem)   __asm__ ("swc2 $12, %0" : "=m"(mem))
#define GTE_ST_SXY1(mem)   __asm__ ("swc2 $13, %0" : "=m"(mem))
#define GTE_ST_SXY2(mem)   __asm__ ("swc2 $14, %0" : "=m"(mem))
#define GTE_ST_SXY0_V(mem) __asm__ volatile ("swc2 $12, %0" : "=m"(mem))
#define GTE_ST_SXY1_V(mem) __asm__ volatile ("swc2 $13, %0" : "=m"(mem))
#define GTE_ST_SXY2_V(mem) __asm__ volatile ("swc2 $14, %0" : "=m"(mem))
#define GTE_ST_RGB0(mem)   __asm__ volatile ("swc2 $20, %0" : "=m"(mem))
#define GTE_ST_RGB1(mem)   __asm__ volatile ("swc2 $21, %0" : "=m"(mem))
#define GTE_ST_RGB2(mem)   __asm__ volatile ("swc2 $22, %0" : "=m"(mem))

#define GTE_LD_RGB_RD_OPZ_SZ0_P(poly_ptr, opz, sz0) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, 8(%2)\n\t" \
    "mfc2 %0, $24\n\t" \
    "mfc2 %1, $17\n\t" \
    ".set reorder" \
    : "=r"(opz), "=r"(sz0) : "r"(poly_ptr))

#define GTE_LD_RGB_RD_SZ2(rgb_mem, sz2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, %1\n\t" \
    "mfc2 %0, $19\n\t" \
    ".set reorder" \
    : "=r"(sz2) : "m"(rgb_mem))

#define GTE_LD_RGB3_AND_IR0(c0, c1_mem, c2_mem, ir0) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $6\n\t" \
    "mtc2 %0, $20\n\t" \
    "lwc2 $21, %1\n\t" \
    "lwc2 $22, %2\n\t" \
    "mtc2 %3, $8\n\t" \
    ".set reorder" \
    : : "r"(c0), "m"(c1_mem), "m"(c2_mem), "r"(ir0))

#define GTE_ST_V012(v0, v1, v2) __asm__ volatile ( \
    "swc2 $0, %0\n\tswc2 $1, %1\n\t" \
    "swc2 $2, %2\n\tswc2 $3, %3\n\t" \
    "swc2 $4, %4\n\tswc2 $5, %5" \
    : "=m"((v0).w.xy), "=m"((v0).w.zp), \
      "=m"((v1).w.xy), "=m"((v1).w.zp), \
      "=m"((v2).w.xy), "=m"((v2).w.zp))

#define GTE_LD_SUBDIV_V012(v0, v1, v2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, %0\n\tlwc2 $1, %1\n\t" \
    "lwc2 $2, %2\n\tlwc2 $3, %3\n\t" \
    "lwc2 $4, %4\n\tlwc2 $5, %5\n\t" \
    ".set reorder" \
    : : "m"((v0).w.xy), "m"((v0).w.zp), \
        "m"((v1).w.xy), "m"((v1).w.zp), \
        "m"((v2).w.xy), "m"((v2).w.zp))

#define GTE_LD_SUBDIV_V01(v0, v1) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, %0\n\tlwc2 $1, %1\n\t" \
    "lwc2 $2, %2\n\tlwc2 $3, %3\n\t" \
    ".set reorder" \
    : : "m"((v0).w.xy), "m"((v0).w.zp), \
        "m"((v1).w.xy), "m"((v1).w.zp))

#define GTE_LD_SUBDIV_V12(v1, v2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $2, %0\n\tlwc2 $3, %1\n\t" \
    "lwc2 $4, %2\n\tlwc2 $5, %3\n\t" \
    ".set reorder" \
    : : "m"((v1).w.xy), "m"((v1).w.zp), \
        "m"((v2).w.xy), "m"((v2).w.zp))

#include "scene_mesh_types.h"

static inline void *subdiv_ft4(SceneMeshRenderCtx *sc, int area)
{
    int earea;
    earea = area < 3136;
    if (earea) {
        GpuPolyFT4 *q = (GpuPolyFT4 *)sc->clip_pkt;
        unsigned int rgb = sc->clip_rgb;
        unsigned short clut_s = sc->clip_tex.h.uv;
        unsigned short tpage_s = sc->clip_tex.h.attr;
        unsigned int mask = 0x00ffffff;
        unsigned int base_tag = (unsigned int)q & mask;
        base_tag |= 0x09000000;
        q[0].tag = base_tag + 40;
        q[1].tag = base_tag + 80;
        q[2].tag = base_tag + 120;
        q[3].tag = base_tag + 160;
        q[4].tag = base_tag + 200;
        q[5].tag = base_tag;
        q[0].rgb0 = rgb;
        q[1].rgb0 = rgb;
        q[2].rgb0 = rgb;
        q[3].rgb0 = rgb;
        q[4].rgb0 = rgb;
        q[5].rgb0 = rgb;
        q[0].uv0.h.attr = clut_s;
        q[1].uv0.h.attr = clut_s;
        q[2].uv0.h.attr = clut_s;
        q[3].uv0.h.attr = clut_s;
        q[4].uv0.h.attr = clut_s;
        q[5].uv0.h.attr = clut_s;
        q[0].uv1.h.attr = tpage_s;
        q[1].uv1.h.attr = tpage_s;
        q[2].uv1.h.attr = tpage_s;
        q[3].uv1.h.attr = tpage_s;
        q[4].uv1.h.attr = tpage_s;
        q[5].uv1.h.attr = tpage_s;
        {
            unsigned int sxy0 = sc->subdiv_v[0].sxy;
            unsigned int sxy1 = sc->subdiv_v[1].sxy;
            unsigned int sxy2 = sc->subdiv_v[2].sxy;
            unsigned int sxy3 = sc->subdiv_v[3].sxy;
            q[5].xy0 = sxy0;
            q[0].xy2 = sxy0;
            q[0].xy0 = sxy1;
            q[1].xy0 = sxy1;
            q[2].xy2 = sxy1;
            q[2].xy0 = sxy2;
            q[3].xy2 = sxy2;
            q[3].xy0 = sxy3;
            q[4].xy0 = sxy3;
            q[5].xy2 = sxy3;
        }
        {
            unsigned short u0 = sc->subdiv_v[0].uv.w;
            unsigned short u1 = sc->subdiv_v[1].uv.w;
            unsigned short u2 = sc->subdiv_v[2].uv.w;
            unsigned short u3 = sc->subdiv_v[3].uv.w;
            q[5].uv0.h.uv = u0;
            q[0].uv2.h.uv = u0;
            q[0].uv0.h.uv = u1;
            q[1].uv0.h.uv = u1;
            q[2].uv2.h.uv = u1;
            q[2].uv0.h.uv = u2;
            q[3].uv2.h.uv = u2;
            q[3].uv0.h.uv = u3;
            q[4].uv0.h.uv = u3;
            q[5].uv2.h.uv = u3;
        }
        {
            int c0;
            int c1;
            int c2;
            int c3;
            int mid;
            c0 = sc->subdiv_v[0].pos.s.vx;
            c1 = sc->subdiv_v[1].pos.s.vx;
            c2 = sc->subdiv_v[2].pos.s.vx;
            c3 = sc->subdiv_v[3].pos.s.vx;
            area = c0 + c1;
            mid = (area + c2 + c3) >> 2;
            c1 += c2;
            c2 += c3;
            c3 += c0;
            c1 >>= 1;
            sc->subdiv_v[6].pos.s.vx = c1;
            c2 >>= 1;
            sc->subdiv_v[7].pos.s.vx = c2;
            c3 >>= 1;
            sc->subdiv_v[8].pos.s.vx = c3;
            sc->subdiv_v[4].pos.s.vx = mid;
            area >>= 1;
            sc->subdiv_v[5].pos.s.vx = area;

            c0 = sc->subdiv_v[0].pos.s.vy;
            c1 = sc->subdiv_v[1].pos.s.vy;
            c2 = sc->subdiv_v[2].pos.s.vy;
            c3 = sc->subdiv_v[3].pos.s.vy;
            area = c0 + c1;
            mid = (area + c2 + c3) >> 2;
            c1 += c2;
            c2 += c3;
            c3 += c0;
            sc->subdiv_v[4].pos.s.vy = mid;
            c0 = sc->subdiv_v[0].pos.s.vz;
            c1 >>= 1;
            sc->subdiv_v[6].pos.s.vy = c1;
            c1 = sc->subdiv_v[1].pos.s.vz;
            c2 >>= 1;
            sc->subdiv_v[7].pos.s.vy = c2;
            c2 = sc->subdiv_v[2].pos.s.vz;
            c3 >>= 1;
            sc->subdiv_v[8].pos.s.vy = c3;
            c3 = sc->subdiv_v[3].pos.s.vz;
            area >>= 1;
            sc->subdiv_v[5].pos.s.vy = area;

            area = c0 + c1;
            mid = (area + c2 + c3) >> 2;
            area >>= 1;
            c1 = (c1 + c2) >> 1;
            c2 = (c2 + c3) >> 1;
            c3 = (c3 + c0) >> 1;
            sc->subdiv_v[4].pos.s.vz = mid;
            sc->subdiv_v[5].pos.s.vz = area;
            sc->subdiv_v[6].pos.s.vz = c1;
            sc->subdiv_v[7].pos.s.vz = c2;
            sc->subdiv_v[8].pos.s.vz = c3;
        }
        GTE_LD_SUBDIV_V012(sc->subdiv_v[5].pos, sc->subdiv_v[6].pos, sc->subdiv_v[7].pos);
        {
            /* kept: GCC 2.7.2 global-alloc reassigns $v1 across 158 insns when unpinned. */
            register unsigned int s01 __asm__("$3");
            {
                unsigned int u0, u1, u2, u3;
                u0 = sc->subdiv_v[0].uv.b.u;
                u1 = sc->subdiv_v[1].uv.b.u;
                GTE_RTPT();
                u2 = sc->subdiv_v[2].uv.b.u;
                u3 = sc->subdiv_v[3].uv.b.u;
                s01 = u0 + u1;
                sc->subdiv_v[4].uv.b.u = (s01 + u2 + u3) >> 2;
                sc->subdiv_v[5].uv.b.u = s01 >> 1;
                sc->subdiv_v[6].uv.b.u = (u1 + u2) >> 1;
                sc->subdiv_v[7].uv.b.u = (u2 + u3) >> 1;
                sc->subdiv_v[8].uv.b.u = (u3 + u0) >> 1;
            }
            GTE_ST_SXY0_V(q[0].xy1);
            GTE_ST_SXY0_V(q[1].xy1);
            GTE_ST_SXY1_V(q[2].xy1);
            GTE_ST_SXY1_V(q[3].xy3);
            GTE_ST_SXY1_V(q[4].xy3);
            GTE_ST_SXY2_V(q[3].xy1);
            GTE_ST_SXY2_V(q[4].xy1);
            GTE_LD_SUBDIV_V01(sc->subdiv_v[8].pos, sc->subdiv_v[4].pos);
            {
                unsigned int v0u, v1u, v2u, v3u;
                v0u = sc->subdiv_v[0].uv.b.v;
                v1u = sc->subdiv_v[1].uv.b.v;
                GTE_RTPT();
                v2u = sc->subdiv_v[2].uv.b.v;
                v3u = sc->subdiv_v[3].uv.b.v;
                s01 = v0u + v1u;
                sc->subdiv_v[4].uv.b.v = (s01 + v2u + v3u) >> 2;
                sc->subdiv_v[5].uv.b.v = s01 >> 1;
                sc->subdiv_v[6].uv.b.v = (v1u + v2u) >> 1;
                sc->subdiv_v[7].uv.b.v = (v2u + v3u) >> 1;
                sc->subdiv_v[8].uv.b.v = (v3u + v0u) >> 1;
            }
        }
        GTE_ST_SXY0_V(q[5].xy1);
        GTE_ST_SXY0_V(q[0].xy3);
        GTE_ST_SXY0_V(q[1].xy3);
        GTE_ST_SXY1_V(q[1].xy2);
        GTE_ST_SXY1_V(q[2].xy3);
        GTE_ST_SXY1_V(q[4].xy2);
        GTE_ST_SXY1_V(q[5].xy3);
        {
            unsigned short m4 = sc->subdiv_v[4].uv.w;
            unsigned short m5 = sc->subdiv_v[5].uv.w;
            unsigned short m6 = sc->subdiv_v[6].uv.w;
            unsigned short m7 = sc->subdiv_v[7].uv.w;
            unsigned short m8 = sc->subdiv_v[8].uv.w;
            q[1].uv2.h.uv = m4;
            q[2].uv3.h.uv = m4;
            q[4].uv2.h.uv = m4;
            q[5].uv3.h.uv = m4;
            q[0].uv1.h.uv = m5;
            q[1].uv1.h.uv = m5;
            q[2].uv1.h.uv = m6;
            q[3].uv3.h.uv = m6;
            q[4].uv3.h.uv = m6;
            q[3].uv1.h.uv = m7;
            q[4].uv1.h.uv = m7;
            q[5].uv1.h.uv = m8;
            q[0].uv3.h.uv = m8;
            q[1].uv3.h.uv = m8;
        }
        {
            unsigned int *sot = (unsigned int *)sc->clip_ot;
            unsigned int old, qsh;
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : "=r"(sot) : "0"(sot));
            sc->subdiv_last = &q[5];
            sc->clip_pkt_out = &q[6];
            qsh = (unsigned int)q << 8;
            LWL_OFF(old, sot, 2);
            SWL_OFF(qsh, sot, 2);
            SWL_OFF(old, q, 202);
        }
    } else {
        int depth;
        SceneSubVert *vp;
        SceneSubVert *c1, *c3, *c2, *c0;
        SceneSubVert **stk;
        int i;
        unsigned int sub4_r3;
        union { unsigned int tri_mask; GpuPolyFT4 *pkt; } quad;
        goto quad_init;
    quad_push:
        sc->subdiv_idx[depth] = i;
        stk += 4;
        vp += 5;
        depth++;
        stk[0] = c0;
        stk[1] = c1;
        stk[2] = c2;
        stk[3] = c3;
        goto quad_top;
    quad_init:
        {
            void *hd;
            unsigned int r0;
            quad.tri_mask = ~(8u << 24);
            depth = 0;
            stk = sc->subdiv_stk;
            vp = &sc->subdiv_v[4];
            hd = sc->clip_pkt;
            sc->subdiv_stk[0] = &sc->subdiv_v[0];
            sc->subdiv_stk[1] = &sc->subdiv_v[1];
            sc->subdiv_stk[2] = &sc->subdiv_v[2];
            sc->subdiv_stk[3] = &sc->subdiv_v[3];
            r0 = sc->clip_rgb;
            sc->subdiv_last = hd;
            sc->clip_pkt_out = hd;
            sc->subdiv_rgb = r0 & quad.tri_mask;
        }
    quad_top:
        {
            SceneSubVert *p0 = stk[0];
            SceneSubVert *p1 = stk[1];
            SceneSubVert *p2 = stk[2];
            SceneSubVert *p3 = stk[3];
            {
                int x1 = p1->pos.s.vx, x2 = p2->pos.s.vx, x0 = p0->pos.s.vx, x3 = p3->pos.s.vx;
                vp[2].pos.s.vx = (x1 + x2) >> 1;
                vp[4].pos.s.vx = (x3 + x0) >> 1;
                vp[1].pos.s.vx = (x0 + x1) >> 1;
                vp[3].pos.s.vx = (x2 + x3) >> 1;
                vp[0].pos.s.vx = (x0 + x1 + x2 + x3) >> 2;
            }
            {
                int y1 = p1->pos.s.vy, y2 = p2->pos.s.vy, y0 = p0->pos.s.vy, y3 = p3->pos.s.vy;
                vp[2].pos.s.vy = (y1 + y2) >> 1;
                vp[4].pos.s.vy = (y3 + y0) >> 1;
                vp[1].pos.s.vy = (y0 + y1) >> 1;
                vp[3].pos.s.vy = (y2 + y3) >> 1;
                vp[0].pos.s.vy = (y0 + y1 + y2 + y3) >> 2;
            }
            {
                int z1p = p1->pos.s.vz, z2p = p2->pos.s.vz, z0p = p0->pos.s.vz, z3p = p3->pos.s.vz;
                vp[2].pos.s.vz = (z1p + z2p) >> 1;
                vp[4].pos.s.vz = (z3p + z0p) >> 1;
                vp[1].pos.s.vz = (z0p + z1p) >> 1;
                vp[3].pos.s.vz = (z2p + z3p) >> 1;
                vp[0].pos.s.vz = (z0p + z1p + z2p + z3p) >> 2;
            }
            GTE_LD_SUBDIV_V012(vp[0].pos, vp[1].pos, vp[2].pos);
            {
                int u0, u1, u3, u2, t;
                u0 = p0->uv.b.u; u1 = p1->uv.b.u;
                GTE_RTPT();
                u3 = p3->uv.b.u; u2 = p2->uv.b.u;
                t = (u1 + u2) >> 1;
                vp[2].uv.b.u = t;
                t = (u3 + u0) >> 1;
                vp[4].uv.b.u = t;
                u0 += u1;
                t = u0 >> 1;
                vp[1].uv.b.u = t;
                t = (u2 + u3) >> 1;
                vp[3].uv.b.u = t;
                u0 = (u0 + u2 + u3) >> 2;
                vp[0].uv.b.u = u0;
                GTE_ST_SXY0_V(vp[0].sxy);
                GTE_ST_SXY1_V(vp[1].sxy);
                GTE_ST_SXY2_V(vp[2].sxy);
                GTE_LD_SUBDIV_V12(vp[3].pos, vp[4].pos);
                u0 = p0->uv.b.v; u1 = p1->uv.b.v;
                GTE_RTPT();
                u3 = p3->uv.b.v; u2 = p2->uv.b.v;
                t = (u1 + u2) >> 1;
                vp[2].uv.b.v = t;
                t = (u3 + u0) >> 1;
                vp[4].uv.b.v = t;
                u0 += u1;
                t = u0 >> 1;
                vp[1].uv.b.v = t;
                t = (u2 + u3) >> 1;
                vp[3].uv.b.v = t;
                u0 = (u0 + u2 + u3) >> 2;
                vp[0].uv.b.v = u0;
            }
            GTE_ST_SXY1_V(vp[3].sxy);
            GTE_ST_SXY2_V(vp[4].sxy);
        }
        {
            GpuPolyFT3 *cp = (GpuPolyFT3 *)sc->clip_pkt_out;
            int ft3_words;
            unsigned int tpage;
            unsigned int clut;
            /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
            __asm__ volatile ("" : "=r"(cp) : "0"(cp));
            ft3_words = 7;
            LOAD_SUBDIV_TEX(tpage, clut, sc->clip_tex.w);
            area = 3;
            do {
                SceneSubVert *va = stk[0];
                SceneSubVert *vm = &vp[1];
                unsigned int uv_m;
                sub4_r3 = (unsigned int)stk[1];
                if (area == 0) sub4_r3 = (unsigned int)stk[-3];
                GTE_LWC2(12, va->sxy);
                GTE_LWC2(13, ((SceneSubVert *)sub4_r3)->sxy);
                GTE_LWC2(14, vm->sxy);
                area--;
                stk++;
                GTE_NCLIP();
                {
                    unsigned int rgb1 = sc->subdiv_rgb;
                    LWR_OFF(clut, va, 2);
                    cp->rgb0 = rgb1;
                }
                LWR_OFF(tpage, (SceneSubVert *)sub4_r3, 2);
                cp->uv0.w = clut;
                LWR_NEW(uv_m, vm, 2);
                cp->uv1.w = tpage;
                cp->uv2.w = uv_m;
                GTE_MFC2(24, earea);
                GTE_ST_SXY0(cp->xy0);
                GTE_ST_SXY1(cp->xy1);
                if (earea != 0) {
                    GpuPolyFT3 *np;
                    unsigned int nsh;
                    GTE_ST_SXY2_V(cp->xy2);
                    np = cp + 1;
                    nsh = (unsigned int)np << 8;
                    setlen(cp, ft3_words);
                    SWL_OFF(nsh, cp, 2);
                    sc->subdiv_last = cp;
                    cp = np;
                }
                vp++;
            } while (area >= 0);
            sc->clip_pkt_out = cp;
            stk -= 4;
            vp -= 4;
        }
        i = 3;
            do {
            int prev = i - 1;
            if (i >= 0) {
                do {
                    prev &= 3;
                    if ((i & 1) == 0) {
                        c0 = stk[i];
                        c1 = &vp[i + 1];
                        c2 = &vp[0];
                        c3 = &vp[prev + 1];
                    } else {
                        c0 = &vp[prev + 1];
                        c1 = stk[i];
                        c2 = &vp[i + 1];
                        c3 = &vp[0];
                    }
                    i--;
                    {
                                                unsigned int clut, tpage, uv2, uv3;
                        int area1, area2;
                        GTE_LWC2(12, c1->sxy);
                        GTE_LWC2(13, c0->sxy);
                        GTE_LWC2(14, c2->sxy);
                        quad.pkt = (GpuPolyFT4 *)sc->clip_pkt_out;
                        {
                            unsigned int rgb0 = sc->clip_rgb;
                            GTE_NCLIP();
                            quad.pkt->rgb0 = rgb0;
                        }
                        LWL_OFF(clut, sc, 165);
                        tpage = sc->clip_tex.w;
                        LWR_OFF(clut, c1, 2);
                        LWR_OFF(tpage, c0, 2);
                        quad.pkt->uv0.w = clut;
                        quad.pkt->uv1.w = tpage;
                        LWR_NEW(uv2, c2, 2);
                        GTE_MFC2(24, area1);
                        GTE_LWC2(12, c3->sxy);
                        LWR_NEW(uv3, c3, 2);
                        quad.pkt->uv2.w = uv2;
                        {
                            unsigned int sxy1 = c1->sxy;
                            GTE_NCLIP();
                            quad.pkt->uv3.w = uv3;
                            quad.pkt->xy0 = sxy1;
                            sxy1 = 9;
                            setlen(quad.pkt, sxy1);
                            SWL_OFF((unsigned int)(quad.pkt + 1) << 8, quad.pkt, 2);
                        }
                        sub4_r3 = sc->subdiv_max_depth;
                        GTE_MFC2(24, area2);
                        area = sc->subdiv_thresh;
                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                        __asm__ volatile ("" : "=r"(area) : "0"(area));
                        area2 = area1 - area2;
                        GTE_ST_SXY1(quad.pkt->xy1);
                        if (area2 < 0) area2 = -area2;
                        if (area2 >= area) {
                            sub4_r3 = depth < (int)sub4_r3;
                            if (sub4_r3) goto quad_push;
                        }
                        GTE_ST_SXY2_V(quad.pkt->xy2);
                        GTE_ST_SXY0_V(quad.pkt->xy3);
                        {
                            GpuPolyFT4 *np;
                            prev = i - 1;
                            np = quad.pkt + 1;
                            sc->subdiv_last = quad.pkt;
                            sc->clip_pkt_out = np;
                        }
                    }
                } while (i >= 0);
            }
            depth--;
            i = sc->subdiv_idx[depth];
            stk -= 4;
            vp -= 5;
        } while (depth >= 0);
        {
            unsigned int hsh = (unsigned int)sc->clip_pkt << 8;
            unsigned int *sot = (unsigned int *)sc->clip_ot;
            void *tail = sc->subdiv_last;
            unsigned int old;
            LWL_OFF(old, sot, 2);
            SWL_OFF(hsh, sot, 2);
            SWL_OFF(old, tail, 2);
        }
    }
    return sc->clip_pkt_out;
}

CourseMesh *draw_scene_mesh(SceneMeshRenderCtx *ctx, CourseMesh *mesh)
{
    int pass_cnt_f3_bias;
    int gouraud_tri_count;
    int pass_z3_s;
    int pass_subdiv_i;
    unsigned int pass_subdiv_p1;
    unsigned int pass_subdiv_vp;
    int pass_cull;
    unsigned int pass_cur_hdr;
    unsigned int pass_w1;
    unsigned int pass_c0;
    int quad_depth_mode;
    int quad_ot_index;
    int pass_opz_first;
    unsigned int pass_poly_hdr;
    unsigned int pass_hdr_ft3pkt;
    int quad_count;
    Vec3Word *second_vertex;
    /* 1. POLY_F3 */
    {
        ScenePolyF3 *p = (ScenePolyF3 *)ctx->poly_ptr;
        pass_cnt_f3_bias = mesh->n_f3;
        if ((unsigned short)pass_cnt_f3_bias != 0) {
            POLY_F3 *pkt = (POLY_F3 *)ctx->pkt;
            Vec3Word *verts = ctx->verts;
            unsigned int *ot = ctx->ot;
            unsigned short *flut = ctx->fog_lut;
            int shift = ctx->pos_shift;
            Vec3Word *vert0, *vert1, *vert2;
            pass_hdr_ft3pkt = p->hdr;
            vert0 = &verts[pass_hdr_ft3pkt & 0x3ff];
            vert1 = &verts[(pass_hdr_ft3pkt >> 10) & 0x3ff];
            vert2 = &verts[(pass_hdr_ft3pkt >> 20) & 0x3ff];
            while (pass_cnt_f3_bias != 0) {
                unsigned int cur_hdr;
                unsigned int w1;
                int hdr_sh;
                unsigned int nofog;
                int bias;
                int z0, z1, z2;
                int cull;
                GTE_LOAD_V012(vert2, vert1, vert0);
                pass_cnt_f3_bias--;
                cur_hdr = pass_hdr_ft3pkt;
                GTE_RTPT();
                pass_hdr_ft3pkt = p[1].hdr;
                w1 = p->flags;
                vert0 = &verts[pass_hdr_ft3pkt & 0x3ff];
                vert1 = &verts[(pass_hdr_ft3pkt >> 10) & 0x3ff];
                vert2 = &verts[(pass_hdr_ft3pkt >> 20) & 0x3ff];
                hdr_sh = (cur_hdr >> 30) & 1;
                nofog = w1 & 0x400;
                GTE_NCLIP();
                bias = (-hdr_sh) & 0x60;
                {
                    int pkt_len = 4;
                    /* kept: prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader. */
                    __asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));
                    GTE_LD_RGB_RD_OPZ_SZ0_P(p, cull, z0);
                    cull &= (int)cur_hdr;
                    setlen(pkt, pkt_len);
                }
                if (cull >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    int cmp;
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    cmp = z0 < z1;
                    GTE_ST_SXY0(pkt->x2);
                    if (cmp == hdr_sh) z0 = z1;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = z0 < z2;
                    GTE_ST_SXY1(pkt->x1);
                    if (cmp == hdr_sh) z0 = z2;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    z0 <<= shift;
                    z0 >>= 13;
                    cmp = z0 < 4096;
                    GTE_ST_SXY2(pkt->x0);
                    if (!cmp) z0 = 4095;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[z0];
                    bias += z0;
                    GTE_LD_IR0(fog);
                    ot_e = ot + bias;
                    GTE_DPCS();
                    ADD_PRIM(ot_e, pkt);
                    GTE_ST_RGB2(pkt->r0);
                    pkt++;
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = p;
            ctx->pkt = pkt;
        }
    }

    /* 2. POLY_F4 */
    {
        ScenePolyF4 *p = (ScenePolyF4 *)ctx->poly_ptr;
        quad_count = mesh->n_f4;
        if ((unsigned short)quad_count != 0) {
            unsigned int hdr = p->hdr;
            POLY_F4 *pkt = (POLY_F4 *)ctx->pkt;
            Vec3Word *verts = ctx->verts;
            unsigned int *ot = ctx->ot;
            unsigned short *flut = ctx->fog_lut;
            int shift = ctx->pos_shift;
            Vec3Word *vert0;
            vert0 = &verts[hdr & 0x3ff];
            second_vertex = &verts[(hdr >> 10) & 0x3ff];
            pass_w1 = (unsigned int)&verts[(hdr >> 20) & 0x3ff];
            while (quad_count != 0) {
                unsigned int fourth_vertex_and_flags;
                unsigned int v3_0, v3_1;
                int opz2;
                int z0, z1, z2;
                unsigned int nofog;
                int cmp;
                Vec3Word *vert3;
                GTE_LOAD_V012(second_vertex, (Vec3Word *)pass_w1, vert0);
                quad_count--;
                pass_c0 = hdr;
                GTE_RTPT();
                fourth_vertex_and_flags = p->w1;
                hdr = p[1].hdr;
                vert3 = &verts[fourth_vertex_and_flags & 0x3ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_NCLIP_SYNC();
                vert0 = &verts[hdr & 0x3ff];
                second_vertex = &verts[(hdr >> 10) & 0x3ff];
                SMD_MTC2_NR(0, v3_0);
                SMD_MTC2_NR(1, v3_1);
                GTE_MFC2_NR(24, pass_opz_first);
                GTE_MFC2(17, z0);
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                GTE_ST_SXY0_V(pkt->x1);
                quad_depth_mode = (pass_c0 >> 30) & 1;
                GTE_RTPS();
                cmp = z0 < z1;
                pass_opz_first = -pass_opz_first;
                if (cmp == quad_depth_mode) z0 = z1;
                cmp = z0 < z2;
                nofog = fourth_vertex_and_flags & 0x400;
                if (cmp == quad_depth_mode) z0 = z2;
                pass_w1 = (unsigned int)&verts[(hdr >> 20) & 0x3ff];
                GTE_LD_RGB_RD_SZ2(p->rgb, pass_z3_s);
                { int _c = (int)pass_c0 & pass_opz_first; pass_opz_first = _c; }
                cmp = z0 < pass_z3_s;
                GTE_NCLIP();
                quad_ot_index = -quad_depth_mode;
                if (cmp == quad_depth_mode) z0 = pass_z3_s;
                z0 <<= shift;
                z0 >>= 13;
                cmp = z0 < 4096;
                quad_ot_index &= 0x60;
                if (!cmp) z0 = 4095;
                quad_ot_index += z0;
                GTE_MFC2(24, opz2);
                GTE_ST_SXY0_V(pkt->x3);
                pass_opz_first &= opz2;
                GTE_ST_SXY1(pkt->x0);
                if (pass_opz_first >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    unsigned int tag;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[z0];
                    GTE_ST_SXY2_V(pkt->x2);
                    GTE_LD_IR0(fog);
                    ot_e = ot + quad_ot_index;
                    tag = 0x05000000;
                    GTE_DPCS();
                    pkt->tag = tag;
                    ADD_PRIM(ot_e, pkt);
                    GTE_ST_RGB2(pkt->r0);
                    pkt++;
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 3. POLY_G3 */
    pass_w1 = (unsigned int)ctx->poly_ptr;
    gouraud_tri_count = mesh->n_g3;
    if ((unsigned short)gouraud_tri_count != 0) {
        Vec3Word *verts = ctx->verts;
        unsigned int *ot = ctx->ot;
        unsigned short *flut = ctx->fog_lut;
        int shift = ctx->pos_shift;
        Vec3Word *vert2, *vert1, *vert0;
        pass_z3_s = (int)ctx->pkt;
        pass_hdr_ft3pkt = ((ScenePolyG3 *)pass_w1)->hdr;
        vert0 = &verts[pass_hdr_ft3pkt & 0x3ff];
        vert1 = &verts[(pass_hdr_ft3pkt >> 10) & 0x3ff];
        vert2 = &verts[(pass_hdr_ft3pkt >> 20) & 0x3ff];
        while (gouraud_tri_count != 0) {
            ScenePolyG3 *g3 = (ScenePolyG3 *)pass_w1;
            unsigned int cur_hdr;
            unsigned int w1;
            int hdr_sh;
            unsigned int nofog;
            int bias;
            int z0, z1, z2;
            int cull;
            GTE_LOAD_V012(vert2, vert1, vert0);
            gouraud_tri_count--;
            cur_hdr = pass_hdr_ft3pkt;
            GTE_RTPT();
            pass_hdr_ft3pkt = g3[1].hdr;
            w1 = g3->flags;
            vert0 = &verts[pass_hdr_ft3pkt & 0x3ff];
            vert1 = &verts[(pass_hdr_ft3pkt >> 10) & 0x3ff];
            vert2 = &verts[(pass_hdr_ft3pkt >> 20) & 0x3ff];
            hdr_sh = (cur_hdr >> 30) & 1;
            nofog = w1 & 0x400;
            GTE_NCLIP();
            bias = (-hdr_sh) & 0x60;
            {
                int pkt_len = 6;
                /* kept: prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader. */
                __asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));
                pass_c0 = g3->rgb[0];
                GTE_MFC2(24, cull);
                GTE_MFC2(17, z0);
                cull &= (int)cur_hdr;
                setlen((POLY_G3 *)pass_z3_s, pkt_len);
            }
            if (cull >= 0) {
                int fog;
                unsigned int *ot_e;
                int cmp;
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                cmp = z0 < z1;
                GTE_ST_SXY0(((POLY_G3 *)pass_z3_s)->x2);
                if (cmp == hdr_sh) z0 = z1;
                /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                __asm__ volatile ("");
                cmp = z0 < z2;
                GTE_ST_SXY1(((POLY_G3 *)pass_z3_s)->x1);
                if (cmp == hdr_sh) z0 = z2;
                /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                __asm__ volatile ("");
                z0 <<= shift;
                z0 >>= 13;
                cmp = z0 < 4096;
                GTE_ST_SXY2(((POLY_G3 *)pass_z3_s)->x0);
                if (!cmp) z0 = 4095;
                fog = 0;
                if (nofog == 0)
                    fog = flut[z0];
                bias += z0;
                GTE_LD_RGB3_AND_IR0(pass_c0, ((ScenePolyG3 *)pass_w1)->rgb[1], ((ScenePolyG3 *)pass_w1)->rgb[2], fog);
                ot_e = ot + bias;
                GTE_DPCT();
                ADD_PRIM(ot_e, (POLY_G3 *)pass_z3_s);
                GTE_ST_RGB0(((POLY_G3 *)pass_z3_s)->r0);
                GTE_ST_RGB1(((POLY_G3 *)pass_z3_s)->r1);
                GTE_ST_RGB2(((POLY_G3 *)pass_z3_s)->r2);
                pass_z3_s = (int)((POLY_G3 *)pass_z3_s + 1);
            }
            pass_w1 = (unsigned int)((ScenePolyG3 *)pass_w1 + 1);
        }
        mesh = ctx->mesh;
        ctx->poly_ptr = (void *)pass_w1;
        ctx->pkt = (void *)pass_z3_s;
    }

    /* 4. POLY_G4 */
    {
        ScenePolyG4 *p = (ScenePolyG4 *)ctx->poly_ptr;
        quad_count = mesh->n_g4;
        if ((unsigned short)quad_count != 0) {
            POLY_G4 *pkt;
            Vec3Word *verts;
            unsigned int *ot;
            unsigned short *flut;
            int shift;
            Vec3Word *vert0;
            Vec3Word *vert1;
            Vec3Word *vert2;
            pass_cur_hdr = p->hdr;
            pkt = (POLY_G4 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            flut = ctx->fog_lut;
            shift = ctx->pos_shift;
            vert0 = &verts[pass_cur_hdr & 0x3ff];
            vert1 = &verts[(pass_cur_hdr >> 10) & 0x3ff];
            vert2 = &verts[(pass_cur_hdr >> 20) & 0x3ff];
            while (quad_count != 0) {
                unsigned int v3_0, v3_1;
                int opz2;
                int z0, z1, z2;
                int cmp;
                Vec3Word *vert3;
                GTE_LOAD_V012(vert1, vert2, vert0);
                quad_count--;
                pass_poly_hdr = pass_cur_hdr;
                GTE_RTPT();
                pass_w1 = p->w1;
                pass_cur_hdr = p[1].hdr;
                vert3 = &verts[pass_w1 & 0x3ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_NCLIP_SYNC();
                vert0 = &verts[pass_cur_hdr & 0x3ff];
                vert1 = &verts[(pass_cur_hdr >> 10) & 0x3ff];
                SMD_MTC2_NR(0, v3_0);
                SMD_MTC2_NR(1, v3_1);
                GTE_MFC2_NR(24, pass_opz_first);
                GTE_MFC2(17, z0);
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                GTE_ST_SXY0_V(pkt->x1);
                quad_depth_mode = (pass_poly_hdr >> 30) & 1;
                GTE_RTPS();
                cmp = z0 < z1;
                pass_opz_first = -pass_opz_first;
                if (cmp == quad_depth_mode) z0 = z1;
                cmp = z0 < z2;
                pass_w1 = pass_w1 & 0x400;
                if (cmp == quad_depth_mode) z0 = z2;
                vert2 = &verts[(pass_cur_hdr >> 20) & 0x3ff];
                GTE_LD_RGB_RD_SZ2(p->rgb[0], pass_z3_s);
                { int _c = (int)pass_poly_hdr & pass_opz_first; pass_opz_first = _c; }
                cmp = z0 < pass_z3_s;
                GTE_NCLIP();
                quad_ot_index = -quad_depth_mode;
                if (cmp == quad_depth_mode) z0 = pass_z3_s;
                z0 <<= shift;
                z0 >>= 13;
                cmp = z0 < 4096;
                quad_ot_index &= 0x60;
                if (!cmp) z0 = 4095;
                quad_ot_index += z0;
                GTE_MFC2(24, opz2);
                GTE_ST_SXY0_V(pkt->x3);
                pass_opz_first &= opz2;
                GTE_ST_SXY1(pkt->x0);
                if (pass_opz_first >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    unsigned int c1, c2, c3, tag;
                    fog = 0;
                    if (pass_w1 == 0)
                        fog = flut[z0];
                    GTE_ST_SXY2_V(pkt->x2);
                    GTE_LD_IR0(fog);
                    ot_e = ot + quad_ot_index;
                    tag = 0x08000000;
                    GTE_DPCS();
                    c1 = p->rgb[1];
                    c2 = p->rgb[2];
                    c3 = p->rgb[3];
                    GTE_ST_RGB2(pkt->r0);
                    SMD_MTC2_NR(20, c1);
                    SMD_MTC2_NR(21, c2);
                    SMD_MTC2_NR(22, c3);
                    GTE_DPCT();
                    {
                        unsigned int psh = (unsigned int)pkt << 8;
                        pkt->tag = tag;
                        ADD_PRIM_SH(ot_e, pkt, psh);
                    }
                    GTE_ST_RGB0(pkt->r1);
                    GTE_ST_RGB1(pkt->r3);
                    GTE_ST_RGB2(pkt->r2);
                    pkt++;
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 5. POLY_FT3 */
    {
        int count = mesh->n_ft3;
        ScenePolyFT3 *p = (ScenePolyFT3 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            Vec3Word *verts;
            unsigned int *ot;
            unsigned short *flut;
            unsigned int hdr;
            int shift;
            Vec3Word *vert0, *vert1, *vert2;
            pass_hdr_ft3pkt = (unsigned int)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            flut = ctx->fog_lut;
            hdr = p->hdr;
            shift = ctx->pos_shift;
            vert0 = &verts[hdr & 0x3ff];
            vert1 = &verts[(hdr >> 10) & 0x3ff];
            vert2 = &verts[(hdr >> 20) & 0x3ff];
            while (count != 0) {
                unsigned int cur_hdr;
                int z1;
                int hdr_sh;
                unsigned int nofog;
                int opz;
                int cull;
                int cmp;
                GTE_LOAD_V012(vert2, vert1, vert0);
                count--;
                cur_hdr = hdr;
                GTE_RTPT();
                hdr = p[1].hdr;
                quad_depth_mode = (int)p->flags;
                vert0 = &verts[hdr & 0x3ff];
                vert1 = &verts[(hdr >> 10) & 0x3ff];
                vert2 = &verts[(hdr >> 20) & 0x3ff];
                hdr_sh = (cur_hdr >> 30) & 1;
                nofog = (unsigned int)quad_depth_mode & 0x400;
                GTE_NCLIP();
                pass_cnt_f3_bias = (-hdr_sh) & 0x60;
                cmp = 7;
                GTE_LD_RGB_RD_OPZ_SZ0_P(p, opz, pass_cull);
                cull = opz & (int)cur_hdr;
                setlen((GpuPolyFT3 *)pass_hdr_ft3pkt, cmp);
                if (cull >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    unsigned int uv0, uv1, uv2;
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, pass_subdiv_i);
                    cmp = pass_cull < z1;
                    GTE_ST_SXY0(((GpuPolyFT3 *)pass_hdr_ft3pkt)->xy2);
                    if (cmp == hdr_sh) pass_cull = z1;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = pass_cull < pass_subdiv_i;
                    GTE_ST_SXY1(((GpuPolyFT3 *)pass_hdr_ft3pkt)->xy1);
                    if (cmp == hdr_sh) pass_cull = pass_subdiv_i;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    pass_cull <<= shift;
                    pass_cull >>= 13;
                    cmp = pass_cull < 4096;
                    GTE_ST_SXY2(((GpuPolyFT3 *)pass_hdr_ft3pkt)->xy0);
                    if (!cmp) pass_cull = 4095;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[pass_cull];
                    pass_cnt_f3_bias += pass_cull;
                    GTE_LD_IR0(fog);
                    ot_e = ot + pass_cnt_f3_bias;
                    GTE_DPCS();
                    uv0 = p->uv0;
                    uv1 = p->uv1;
                    uv2 = p->uv2;
                    if (opz < 0) opz = -opz;
                    if (opz >= 800) {
                        int th;
                        SceneMeshRenderCtx *sc;
                        th = 5;
                        ctx->subdiv_max_depth = th;
                        th = 1152;
                        ctx->save_count = count;
                        sc = ctx;
                        ctx->save_hdr = hdr;
                        ctx->clip_ot = ot_e;
                        ctx->clip_pkt = (void *)pass_hdr_ft3pkt;
                        ctx->subdiv_thresh = th;
                        ctx->subdiv_v[0].uv.w = uv0;
                        ctx->subdiv_v[1].uv.w = uv1;
                        ctx->subdiv_v[2].uv.w = uv2;
                        ctx->clip_tex.w = uv1;
                        SWL_OFF(uv0, ctx, 165);
                        GTE_ST_RGB2(ctx->clip_rgb);
                        GTE_ST_V012(ctx->subdiv_v[2].pos, ctx->subdiv_v[1].pos, ctx->subdiv_v[0].pos);
                        GTE_ST_SXY0_V(ctx->subdiv_v[2].sxy);
                        GTE_ST_SXY1_V(ctx->subdiv_v[1].sxy);
                        GTE_ST_SXY2_V(ctx->subdiv_v[0].sxy);
                        {

    int depth;
    SceneSubVert **stk;
    SceneSubVert *c1, *c0;
    int index_or_words;
    depth = 0;
    stk = sc->subdiv_stk;
    {
        void *hd = sc->clip_pkt;
        unsigned int r0;
        sc->subdiv_stk[0] = &sc->subdiv_v[0];
        sc->subdiv_stk[1] = &sc->subdiv_v[1];
        sc->subdiv_stk[2] = &sc->subdiv_v[2];
        r0 = sc->clip_rgb;
        pass_subdiv_vp = (unsigned int)&sc->subdiv_v[3];
        sc->subdiv_last = hd;
        sc->clip_pkt_out = hd;
        sc->subdiv_rgb = r0 | 0x08000000;
    }
tri_top:
    {
        SceneSubVert *p0 = stk[0];
        pass_subdiv_p1 = (unsigned int)stk[1];
        pass_z3_s = (int)stk[2];
        { int a = p0->pos.s.vx, b = ((SceneSubVert *)pass_subdiv_p1)->pos.s.vx, c = ((SceneSubVert *)pass_z3_s)->pos.s.vx; ((SceneSubVert *)pass_subdiv_vp)[0].pos.s.vx = (a + b) >> 1; ((SceneSubVert *)pass_subdiv_vp)[1].pos.s.vx = (b + c) >> 1; ((SceneSubVert *)pass_subdiv_vp)[2].pos.s.vx = (c + a) >> 1; }
        { int a = p0->pos.s.vy, b = ((SceneSubVert *)pass_subdiv_p1)->pos.s.vy, c = ((SceneSubVert *)pass_z3_s)->pos.s.vy; ((SceneSubVert *)pass_subdiv_vp)[0].pos.s.vy = (a + b) >> 1; ((SceneSubVert *)pass_subdiv_vp)[1].pos.s.vy = (b + c) >> 1; ((SceneSubVert *)pass_subdiv_vp)[2].pos.s.vy = (c + a) >> 1; }
        { int a = p0->pos.s.vz, b = ((SceneSubVert *)pass_subdiv_p1)->pos.s.vz, c = ((SceneSubVert *)pass_z3_s)->pos.s.vz; ((SceneSubVert *)pass_subdiv_vp)[0].pos.s.vz = (a + b) >> 1; ((SceneSubVert *)pass_subdiv_vp)[1].pos.s.vz = (b + c) >> 1; ((SceneSubVert *)pass_subdiv_vp)[2].pos.s.vz = (c + a) >> 1; }
        GTE_LD_SUBDIV_V012(((SceneSubVert *)pass_subdiv_vp)[0].pos, ((SceneSubVert *)pass_subdiv_vp)[1].pos, ((SceneSubVert *)pass_subdiv_vp)[2].pos);
        { int a = p0->uv.b.u, b = ((SceneSubVert *)pass_subdiv_p1)->uv.b.u, c; GTE_RTPT(); c = ((SceneSubVert *)pass_z3_s)->uv.b.u; ((SceneSubVert *)pass_subdiv_vp)[0].uv.b.u = (a + b) >> 1; ((SceneSubVert *)pass_subdiv_vp)[1].uv.b.u = (b + c) >> 1; ((SceneSubVert *)pass_subdiv_vp)[2].uv.b.u = (c + a) >> 1; }
        { int a = p0->uv.b.v, b = ((SceneSubVert *)pass_subdiv_p1)->uv.b.v, c = ((SceneSubVert *)pass_z3_s)->uv.b.v; ((SceneSubVert *)pass_subdiv_vp)[0].uv.b.v = (a + b) >> 1; ((SceneSubVert *)pass_subdiv_vp)[1].uv.b.v = (b + c) >> 1; ((SceneSubVert *)pass_subdiv_vp)[2].uv.b.v = (c + a) >> 1; }
        GTE_ST_SXY0_V(((SceneSubVert *)pass_subdiv_vp)[0].sxy);
        GTE_ST_SXY1_V(((SceneSubVert *)pass_subdiv_vp)[1].sxy);
        GTE_ST_SXY2_V(((SceneSubVert *)pass_subdiv_vp)[2].sxy);
    }
    {
        GpuPolyFT3 *cp = (GpuPolyFT3 *)sc->clip_pkt_out;
        unsigned int rgb;
        unsigned int clut;
        /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
        index_or_words = 7;
        rgb = sc->clip_rgb;
        LWL_OFF(clut, sc, 165);
        pass_subdiv_p1 = sc->clip_tex.w;
        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
        __asm__ volatile ("" : "=r"(pass_subdiv_p1) : "0"(pass_subdiv_p1));
        pass_subdiv_i = 2;
        quad_depth_mode = 1;
        do {
            SceneSubVert *vm;
            SceneSubVert *vb;
            unsigned int uv_c, next_sh;
            int area;
            int vm_off;
            pass_z3_s = (int)stk[pass_subdiv_i];
            if (quad_depth_mode < 0) quad_depth_mode = 2;
            vm_off = quad_depth_mode << 4;
            vm = (SceneSubVert *)((char *)((SceneSubVert *)pass_subdiv_vp) + vm_off);
            vb = stk[quad_depth_mode];
            GTE_LWC2(12, ((SceneSubVert *)pass_z3_s)->sxy);
            GTE_LWC2(13, vm->sxy);
            GTE_LWC2(14, vb->sxy);
            setlen(cp, index_or_words);
            LWR_NEW(uv_c, vb, 2);
            GTE_NCLIP();
            LWR_OFF(clut, ((SceneSubVert *)pass_z3_s), 2);
            cp->uv2.w = uv_c;
            LWR_OFF(pass_subdiv_p1, vm, 2);
            cp->uv0.w = clut;
            cp->uv1.w = pass_subdiv_p1;
            next_sh = (unsigned int)(cp + 1) << 8;
            SWL_OFF(next_sh, cp, 2);
            GTE_MFC2(24, area);
            GTE_ST_SXY0(cp->xy0);
            GTE_ST_SXY1(cp->xy1);
            if (area != 0) {
                GTE_ST_SXY2_V(cp->xy2);
                cp->rgb0 = rgb;
                sc->subdiv_last = cp;
                cp++;
            }
            pass_subdiv_i--;
            quad_depth_mode = pass_subdiv_i - 1;
        } while (pass_subdiv_i >= 0);
        sc->clip_pkt_out = cp;
    }
    pass_subdiv_i = 3;
    do {
        int prev;
        index_or_words = 3;
        prev = pass_subdiv_i - 1;
        if (pass_subdiv_i >= 0) {
            do {
                unsigned int clut;
                unsigned int tpage;
                int area;
                int max_d;
                int thresh;
                if (pass_subdiv_i == index_or_words) {
                    c0 = &((SceneSubVert *)pass_subdiv_vp)[0];
                    c1 = &((SceneSubVert *)pass_subdiv_vp)[1];
                    pass_subdiv_p1 = (unsigned int)&((SceneSubVert *)pass_subdiv_vp)[2];
                } else {
                    c0 = stk[pass_subdiv_i];
                    c1 = &((SceneSubVert *)pass_subdiv_vp)[pass_subdiv_i];
                    if (prev < 0) prev = 2;
                    pass_subdiv_p1 = (unsigned int)&((SceneSubVert *)pass_subdiv_vp)[prev];
                }
                pass_subdiv_i--;
                GTE_LWC2(12, c1->sxy);
                GTE_LWC2(13, c0->sxy);
                GTE_LWC2(14, ((SceneSubVert *)pass_subdiv_p1)->sxy);
                max_d = sc->subdiv_max_depth;
                thresh = sc->subdiv_thresh;
                GTE_NCLIP();
                quad_depth_mode = (int)sc->clip_pkt_out;
                max_d = depth < max_d;
                LWL_OFF(clut, sc, 165);
                tpage = sc->clip_tex.w;
                LWR_OFF(clut, c1, 2);
                LWR_OFF(tpage, c0, 2);
                ((GpuPolyFT3 *)quad_depth_mode)->uv0.w = clut;
                ((GpuPolyFT3 *)quad_depth_mode)->uv1.w = tpage;
                GTE_MFC2(24, area);
                GTE_ST_SXY0(((GpuPolyFT3 *)quad_depth_mode)->xy0);
                GTE_ST_SXY1(((GpuPolyFT3 *)quad_depth_mode)->xy1);
                if (area < 0) area = -area;
                thresh = area < thresh;
                GTE_ST_SXY2(((GpuPolyFT3 *)quad_depth_mode)->xy2);
                if (!thresh && max_d) {
                    sc->subdiv_idx[depth] = pass_subdiv_i;
                    stk += 3;
                    stk[0] = c0;
                    stk[1] = c1;
                    stk[2] = ((SceneSubVert *)pass_subdiv_p1);
                    pass_subdiv_vp = (unsigned int)((SceneSubVert *)pass_subdiv_vp + 3);
                    depth++;
                    goto tri_top;
                }
                {
                    unsigned int rgb0 = sc->clip_rgb;
                    GpuPolyFT3 *np;
                    unsigned int nsh;
                    LWR_OFF(tpage, ((SceneSubVert *)pass_subdiv_p1), 2);
                    ((GpuPolyFT3 *)quad_depth_mode)->rgb0 = rgb0;
                    rgb0 = 7;
                    /* kept: prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader. */
                    __asm__ volatile ("" : "=r"(rgb0) : "0"(rgb0));
                    ((GpuPolyFT3 *)quad_depth_mode)->uv2.w = tpage;
                    np = (GpuPolyFT3 *)quad_depth_mode + 1;
                    setlen((GpuPolyFT3 *)quad_depth_mode, rgb0);
                    nsh = (unsigned int)np << 8;
                    SWL_OFF(nsh, (GpuPolyFT3 *)quad_depth_mode, 2);
                    prev = pass_subdiv_i - 1;
                    sc->subdiv_last = (GpuPolyFT3 *)quad_depth_mode;
                    sc->clip_pkt_out = np;
                }
            } while (pass_subdiv_i >= 0);
        }
        index_or_words = --depth;
        pass_subdiv_i = sc->subdiv_idx[index_or_words];
        stk -= 3;
        pass_subdiv_vp = (unsigned int)((SceneSubVert *)pass_subdiv_vp - 3);
    } while (depth >= 0);
    {
        unsigned int hsh = (unsigned int)sc->clip_pkt << 8;
        unsigned int *sot = (unsigned int *)sc->clip_ot;
        void *tail = sc->subdiv_last;
        unsigned int old;
        LWL_OFF(old, sot, 2);
        SWL_OFF(hsh, sot, 2);
        SWL_OFF(old, tail, 2);
    }
    pass_hdr_ft3pkt = (unsigned int)sc->clip_pkt_out;

}
                        verts = ctx->verts;
                        ot = ctx->ot;
                        flut = ctx->fog_lut;
                        shift = ctx->pos_shift;
                        count = ctx->save_count;
                        hdr = ctx->save_hdr;
                    } else {
                        ADD_PRIM(ot_e, (GpuPolyFT3 *)pass_hdr_ft3pkt);
                        ((GpuPolyFT3 *)pass_hdr_ft3pkt)->uv0.w = uv0;
                        ((GpuPolyFT3 *)pass_hdr_ft3pkt)->uv1.w = uv1;
                        ((GpuPolyFT3 *)pass_hdr_ft3pkt)->uv2.w = uv2;
                        GTE_ST_RGB2(((GpuPolyFT3 *)pass_hdr_ft3pkt)->rgb0);
                        pass_hdr_ft3pkt = (unsigned int)((GpuPolyFT3 *)pass_hdr_ft3pkt + 1);
                    }
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = p;
            ctx->pkt = (void *)pass_hdr_ft3pkt;
        }
    }

    /* 6. POLY_FT4 */
    {
        int z3;
        int count = mesh->n_ft4;
        ScenePolyFT4 *p = (ScenePolyFT4 *)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            GpuPolyFT4 *pkt = (GpuPolyFT4 *)ctx->pkt;
            Vec3Word *verts = ctx->verts;
            unsigned int *ot = ctx->ot;
            unsigned short *flut = ctx->fog_lut;
            unsigned int hdr = p->hdr;
            int shift = ctx->pos_shift;
            Vec3Word *vert0 = &verts[hdr & 0x3ff];
            Vec3Word *vert1 = &verts[(hdr >> 10) & 0x3ff];
            Vec3Word *vert2 = &verts[(hdr >> 20) & 0x3ff];
            while (count != 0) {
                unsigned int w1;
                unsigned int v3_0, v3_1;
                int opz1;
                int opz2;
                int z0, z1, z2;
                unsigned int nofog;
                int cmp;
                Vec3Word *vert3;
                GTE_LWC2_V3_SAVE0(vert1, vert2, vert0, ctx->subdiv_v[1].pos.w.xy, ctx->subdiv_v[1].pos.w.zp);
                count--;
                pass_cur_hdr = hdr;
                GTE_RTPT();
                w1 = p->w1;
                hdr = p[1].hdr;
                vert3 = &verts[w1 & 0x3ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_NCLIP_SYNC();
                vert0 = &verts[hdr & 0x3ff];
                vert1 = &verts[(hdr >> 10) & 0x3ff];
                SMD_MTC2_NR(0, v3_0);
                SMD_MTC2_NR(1, v3_1);
                GTE_MFC2_NR(24, opz1);
                GTE_MFC2(17, z0);
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                GTE_ST_SXY0_V(ctx->subdiv_v[1].sxy);
                GTE_ST_SXY0_V(pkt->xy1);
                quad_depth_mode = (pass_cur_hdr >> 30) & 1;
                GTE_RTPS();
                cmp = z0 < z1;
                opz1 = -opz1;
                if (cmp == quad_depth_mode) z0 = z1;
                cmp = z0 < z2;
                nofog = w1 & 0x400;
                if (cmp == quad_depth_mode) z0 = z2;
                vert2 = &verts[(hdr >> 20) & 0x3ff];
                GTE_LD_RGB_RD_SZ2(p->rgb, z3);
                pass_cull = (int)pass_cur_hdr & opz1;
                cmp = z0 < z3;
                GTE_NCLIP();
                pass_opz_first = -quad_depth_mode;
                if (cmp == quad_depth_mode) z0 = z3;
                z0 <<= shift;
                z0 >>= 13;
                cmp = z0 < 4096;
                pass_opz_first &= 0x60;
                if (!cmp) z0 = 4095;
                pass_opz_first += z0;
                GTE_MFC2(24, opz2);
                GTE_ST_SXY0_V(pkt->xy3);
                pass_cull &= opz2;
                GTE_ST_SXY1(pkt->xy0);
                if (pass_cull >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    int area;
                    unsigned int uv0, uv1, uv23;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[z0];
                    GTE_ST_SXY2(pkt->xy2);
                    if (opz1 < 0) opz1 = -opz1;
                    GTE_LD_IR0(fog);
                    ot_e = ot + pass_opz_first;
                    if (opz2 < 0) opz2 = -opz2;
                    GTE_DPCS();
                    area = opz1 + opz2;
                    uv0 = p->uv0;
                    uv1 = p->uv1;
                    uv23 = p->uv23;
                    if (area >= 1568) {
                        SceneMeshRenderCtx *sc;
                        ctx->subdiv_max_depth = 5;
                        sc = ctx;
                        ctx->save_hdr = hdr;
                        ctx->clip_ot = ot_e;
                        ctx->clip_pkt = pkt;
                        ctx->subdiv_thresh = 2048;
                        ctx->subdiv_v[0].uv.w = uv0;
                        ctx->subdiv_v[1].uv.w = uv1;
                        ctx->subdiv_v[2].uv.w = uv23;
                        SWL_OFF(uv23, ctx, 355);
                        GTE_ST_RGB2(ctx->clip_rgb);
                        ctx->clip_tex.w = uv1;
                        SWL_OFF(uv0, ctx, 165);
                        GTE_ST_V012(ctx->subdiv_v[3].pos, ctx->subdiv_v[2].pos, ctx->subdiv_v[0].pos);
                        GTE_ST_SXY0_V(ctx->subdiv_v[2].sxy);
                        GTE_ST_SXY1_V(ctx->subdiv_v[0].sxy);
                        GTE_ST_SXY2_V(ctx->subdiv_v[3].sxy);
                        pkt = (GpuPolyFT4 *)subdiv_ft4(sc, area);
                        verts = ctx->verts;
                        ot = ctx->ot;
                        flut = ctx->fog_lut;
                        shift = ctx->pos_shift;
                        hdr = ctx->save_hdr;
                    } else {
                        pkt->tag = 0x09000000;
                        ADD_PRIM(ot_e, pkt);
                        pkt->uv0.w = uv0;
                        pkt->uv1.w = uv1;
                        pkt->uv3.w = uv23;
                        SWL_OFF(uv23, pkt, 29);
                        GTE_ST_RGB2(pkt->rgb0);
                        pkt++;
                    }
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 7. POLY_GT3 */
    {
        ScenePolyGT3 *p = (ScenePolyGT3 *)ctx->poly_ptr;
        gouraud_tri_count = mesh->n_gt3;
        if ((unsigned short)gouraud_tri_count != 0) {
            unsigned int hdr = p->hdr;
            Vec3Word *verts = ctx->verts;
            unsigned int *ot = ctx->ot;
            unsigned short *flut = ctx->fog_lut;
            int shift = ctx->pos_shift;
            Vec3Word *vert2, *vert0;
            pass_subdiv_p1 = (unsigned int)ctx->pkt;
            vert0 = &verts[hdr & 0x3ff];
            second_vertex = &verts[(hdr >> 10) & 0x3ff];
            vert2 = &verts[(hdr >> 20) & 0x3ff];
            while (gouraud_tri_count != 0) {
                int gt3_ot_index;
                unsigned int cur_hdr;
                unsigned int w1;
                int hdr_sh;
                unsigned int nofog;
                int z0, z1, z2;
                int cull;
                GTE_LOAD_V012(vert2, second_vertex, vert0);
                gouraud_tri_count--;
                cur_hdr = hdr;
                GTE_RTPT();
                hdr = p[1].hdr;
                w1 = p->flags;
                vert0 = &verts[hdr & 0x3ff];
                second_vertex = &verts[(hdr >> 10) & 0x3ff];
                vert2 = &verts[(hdr >> 20) & 0x3ff];
                hdr_sh = (cur_hdr >> 30) & 1;
                nofog = w1 & 0x400;
                GTE_NCLIP();
                gt3_ot_index = (-hdr_sh) & 0x60;
                {
                    int pkt_len = 9;
                    /* kept: prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader. */
                    __asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));
                    pass_c0 = p->rgb0;
                    GTE_MFC2(24, cull);
                    GTE_MFC2(17, z0);
                    cull &= (int)cur_hdr;
                    setlen(((GpuPolyGT3 *)pass_subdiv_p1), pkt_len);
                }
                if (cull >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    unsigned int uv0, uv1, uv2;
                    int cmp;
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    cmp = z0 < z1;
                    GTE_ST_SXY0(((GpuPolyGT3 *)pass_subdiv_p1)->xy2);
                    if (cmp == hdr_sh) z0 = z1;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    cmp = z0 < z2;
                    GTE_ST_SXY1(((GpuPolyGT3 *)pass_subdiv_p1)->xy1);
                    if (cmp == hdr_sh) z0 = z2;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    z0 <<= shift;
                    z0 >>= 13;
                    cmp = z0 < 4096;
                    GTE_ST_SXY2(((GpuPolyGT3 *)pass_subdiv_p1)->xy0);
                    if (!cmp) z0 = 4095;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[z0];
                    gt3_ot_index += z0;
                    GTE_LD_RGB3_AND_IR0(pass_c0, p->rgb1, p->rgb2, fog);
                    ot_e = ot + gt3_ot_index;
                    GTE_DPCT();
                    {
                        unsigned int psh = (unsigned int)((GpuPolyGT3 *)pass_subdiv_p1) << 8;
                        unsigned int ot_next_word;
                        uv0 = p->uv0;
                        uv1 = p->uv1;
                        uv2 = p->uv2;
                        LWL_OFF(ot_next_word, ot_e, 2);
                        __asm__ volatile ("swl %1, 2(%2)" : "=m"(*ot_e) : "r"(psh), "r"(ot_e));
                        ((GpuPolyGT3 *)pass_subdiv_p1)->uv0 = uv0;
                        __asm__ ("swl %1, 2(%2)" : "=m"(((GpuPolyGT3 *)pass_subdiv_p1)->tag) : "r"(ot_next_word), "r"(((GpuPolyGT3 *)pass_subdiv_p1)));
                    }
                    ((GpuPolyGT3 *)pass_subdiv_p1)->uv1 = uv1;
                    ((GpuPolyGT3 *)pass_subdiv_p1)->uv2 = uv2;
                    GTE_ST_RGB0(((GpuPolyGT3 *)pass_subdiv_p1)->rgb0);
                    GTE_ST_RGB1(((GpuPolyGT3 *)pass_subdiv_p1)->rgb1);
                    GTE_ST_RGB2(((GpuPolyGT3 *)pass_subdiv_p1)->rgb2);
                    pass_subdiv_p1 = (unsigned int)((GpuPolyGT3 *)pass_subdiv_p1 + 1);
                }
                p++;
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = p;
            ctx->pkt = (void *)pass_subdiv_p1;
        }
    }

    /* 8. POLY_GT4 */
    {
        int count = mesh->n_gt4;
        pass_subdiv_vp = (unsigned int)ctx->poly_ptr;
        if ((unsigned short)count != 0) {
            GpuPolyGT4 *pkt = (GpuPolyGT4 *)ctx->pkt;
            Vec3Word *verts = ctx->verts;
            unsigned int *ot = ctx->ot;
            unsigned short *flut = ctx->fog_lut;
            int shift = ctx->pos_shift;
            Vec3Word *vert0;
            Vec3Word *vert1;
            Vec3Word *vert2;
            pass_poly_hdr = ((ScenePolyGT4 *)pass_subdiv_vp)->hdr;
            vert0 = &verts[pass_poly_hdr & 0x3ff];
            vert1 = &verts[(pass_poly_hdr >> 10) & 0x3ff];
            vert2 = &verts[(pass_poly_hdr >> 20) & 0x3ff];
            while (count != 0) {
                unsigned int w1;
                unsigned int v3_0, v3_1;
                int opz2;
                int z0, z1, z2;
                unsigned int nofog;
                int cmp;
                Vec3Word *vert3;
                GTE_LOAD_V012(vert1, vert2, vert0);
                count--;
                pass_c0 = pass_poly_hdr;
                GTE_RTPT();
                w1 = ((ScenePolyGT4 *)pass_subdiv_vp)->w1;
                pass_poly_hdr = ((ScenePolyGT4 *)pass_subdiv_vp)[1].hdr;
                vert3 = &verts[w1 & 0x3ff];
                v3_0 = vert3->w.xy;
                v3_1 = vert3->w.zp;
                GTE_NCLIP_SYNC();
                vert0 = &verts[pass_poly_hdr & 0x3ff];
                vert1 = &verts[(pass_poly_hdr >> 10) & 0x3ff];
                SMD_MTC2_NR(0, v3_0);
                SMD_MTC2_NR(1, v3_1);
                GTE_MFC2_NR(24, pass_opz_first);
                GTE_MFC2(17, z0);
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                GTE_ST_SXY0_V(pkt->xy1);
                quad_depth_mode = (pass_c0 >> 30) & 1;
                GTE_RTPS();
                cmp = z0 < z1;
                pass_opz_first = -pass_opz_first;
                if (cmp == quad_depth_mode) z0 = z1;
                cmp = z0 < z2;
                nofog = w1 & 0x400;
                if (cmp == quad_depth_mode) z0 = z2;
                vert2 = &verts[(pass_poly_hdr >> 20) & 0x3ff];
                GTE_LD_RGB_RD_SZ2(((ScenePolyGT4 *)pass_subdiv_vp)->rgb0, pass_z3_s);
                { int _c = (int)pass_c0 & pass_opz_first; pass_opz_first = _c; }
                cmp = z0 < pass_z3_s;
                GTE_NCLIP();
                quad_ot_index = -quad_depth_mode;
                if (cmp == quad_depth_mode) z0 = pass_z3_s;
                z0 <<= shift;
                z0 >>= 13;
                cmp = z0 < 4096;
                quad_ot_index &= 0x60;
                if (!cmp) z0 = 4095;
                quad_ot_index += z0;
                GTE_MFC2(24, opz2);
                GTE_ST_SXY0_V(pkt->xy3);
                pass_opz_first &= opz2;
                GTE_ST_SXY1(pkt->xy0);
                if (pass_opz_first >= 0) {
                    int fog;
                    unsigned int *ot_e;
                    unsigned int c1, c2, c3, tag;
                    unsigned int uv0, uv1, uv23;
                    fog = 0;
                    if (nofog == 0)
                        fog = flut[z0];
                    GTE_ST_SXY2_V(pkt->xy2);
                    GTE_LD_IR0(fog);
                    ot_e = ot + quad_ot_index;
                    tag = 0x0c000000;
                    GTE_DPCS();
                    c1 = ((ScenePolyGT4 *)pass_subdiv_vp)->rgb1;
                    c2 = ((ScenePolyGT4 *)pass_subdiv_vp)->rgb2;
                    c3 = ((ScenePolyGT4 *)pass_subdiv_vp)->rgb3;
                    GTE_ST_RGB2(pkt->rgb0);
                    SMD_MTC2_NR(20, c1);
                    SMD_MTC2_NR(21, c2);
                    SMD_MTC2_NR(22, c3);
                    GTE_DPCT();
                    uv0 = ((ScenePolyGT4 *)pass_subdiv_vp)->uv0;
                    uv1 = ((ScenePolyGT4 *)pass_subdiv_vp)->uv1;
                    uv23 = ((ScenePolyGT4 *)pass_subdiv_vp)->uv23;
                    {
                        unsigned int psh = (unsigned int)pkt << 8;
                        pkt->tag = tag;
                        ADD_PRIM_SH(ot_e, pkt, psh);
                    }
                    pkt->uv0 = uv0;
                    pkt->uv1 = uv1;
                    pkt->uv3 = uv23;
                    SWL_OFF(uv23, pkt, 37);
                    GTE_ST_RGB0(pkt->rgb1);
                    GTE_ST_RGB1(pkt->rgb3);
                    GTE_ST_RGB2(pkt->rgb2);
                    pkt++;
                }
                pass_subdiv_vp = (unsigned int)((ScenePolyGT4 *)pass_subdiv_vp + 1);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = (void *)pass_subdiv_vp;
        }
    }
    return mesh;
}
