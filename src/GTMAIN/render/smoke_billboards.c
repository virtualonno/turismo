#include "gt_crt.h"
#include "graphics/gt_render.h"
#include "../gtmain_internal.h"
#include "../smoke_particle.h"
#include "camera/camera_view.h"
#include "math/math_decls.h"
#include "hw/psx_intrinsics.h"

void clear_smoke_particles(void)
{
    crt_memset(g_gtmain_flare_alloc_bitmap, 0, 0x10);
}

void update_smoke_particles(void)
{
    SmokeParticle *entry;
    int i, j, bits;
    int amount;
    unsigned short phase, step, decrement, remaining;

    entry = (SmokeParticle *)g_gtmain_flare_pool;
    i = 0;
    do {
        bits = g_gtmain_flare_alloc_bitmap[i >> 5];
        j = 0;
        do {
            if ((bits >> j & 1) != 0) {
                amount = entry->pos.y;
                phase = entry->dqa;
                step = entry->dqa_step;
                decrement = entry->life_decrement;
                entry->pos.y = amount + 0x444;
                remaining = entry->life;
                entry->dqa = phase + step;
                entry->life = remaining - decrement;
                if ((short)(remaining - decrement) < 0) {
                    bits &= ~(1 << j);
                }
            }
            ++j;
            ++entry;
        } while (j < 32);
        g_gtmain_flare_alloc_bitmap[i >> 5] = bits;
        i += 32;
    } while (i < 128);
}

SmokeParticle *alloc_smoke_particle(void)
{
    int base, bit;
    if (frame_rate_mode < 2) {
        return 0;
    }
    for (base = 0; base < 128; base += 32) {
        int mask = g_gtmain_flare_alloc_bitmap[base >> 5];
        for (bit = 0; bit < 32; bit++) {
            if (((mask >> bit) & 1) == 0) {
                g_gtmain_flare_alloc_bitmap[base >> 5] = mask | (1 << bit);
                return &((SmokeParticle *)g_gtmain_flare_pool)[base + bit];
            }
        }
    }
    return 0;
}

void init_smoke_particle(SmokeParticle *particle)
{
    int c0;
    int c1;
    crt_memset(particle, 0, sizeof(*particle));
    c0 = 0x7fc00080;
    c1 = 0x0026008f;
    particle->uv2 = 0x0f8f0f80;
    particle->dqa = 16;
    particle->dqa_step = 17;
    particle->life = 4095;
    particle->uv0 = c0;
    particle->uv1 = c1;
    particle->life_decrement = 137;
}

#define GTE_LOAD_V0_XY_Z(xy, z) GTE_MTC2_SPLIT_PAIR(0, xy, 1, z)

#define LINK_PRIM_TAG(ot, p) { \
    unsigned int _ot_next; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    LWL_OFF(_ot_next, ot, 2); \
    SWL_OFF(_sh, ot, 2); \
    SWL_OFF(_ot_next, p, 2); \
}

struct FlarePrim {
    unsigned int tag;
    unsigned char r, g, b, code;
    short x0, y0;
    unsigned int uv0;
    short x1, y1;
    unsigned int uv1;
    short x2, y2;
    unsigned int uv2;
    short x3, y3;
    unsigned int uv3;
};



void draw_smoke_particles(void)
{
    SmokeParticle *f;
    struct FlarePrim *p;
    unsigned int *ot;
    int mask;
    int i, j;
    int dx, dy, dz;
    int a, b, c, t;
    int m, u;
    int lzc, bits, shift, flag, size, sz, sx, sy, z, dqa, shade;
    unsigned int w0, w1, w2;
    unsigned int *slot;

    GTE_CTC2(5, 0);
    GTE_CTC2(6, 0);
    GTE_CTC2(7, 0);
    set_rot_matrix_neg_y((unsigned int *)((CameraPose *)g_gtmain_active_camera_ptr)->view_mat.word);
    GTE_CTC2(28, 0);
    f = (SmokeParticle *)g_gtmain_flare_pool;
    p = (struct FlarePrim *)g_gpu_pkt_ptr;
    ot = (unsigned int *)g_gtmain_ot_cur_prio5_world;
    for (i = 0; i < 128; i += 32) {
        mask = g_gtmain_flare_alloc_bitmap[i >> 5];
        for (j = 0; j < 32; j++, f++) {
            if (!((mask >> j) & 1))
                continue;
            dx = f->pos.x;
            dy = f->pos.y;
            dz = f->pos.z;
            dx -= ((CameraPose *)g_gtmain_active_camera_ptr)->pos[0];
            dy -= ((CameraPose *)g_gtmain_active_camera_ptr)->pos[1];
            dz -= ((CameraPose *)g_gtmain_active_camera_ptr)->pos[2];
            a = dx < 0 ? -dx : dx;
            b = dy < 0 ? -dy : dy;
            c = dz < 0 ? -dz : dz;
            if (a < b) { t = a; a = b; b = t; }
            if (a < c) { t = a; a = c; c = t; }
            if (b < c) { t = b; b = c; c = t; }
            t = a + (b >> 1) + (c >> 2);
            if (t > 0x3fffff)
                continue;
            dqa = f->dqa;
            m = dx < 0 ? -dx : dx;
            u = dy < 0 ? -dy : dy;
            m |= u;
            u = dz < 0 ? -dz : dz;
            m |= u;
            GTE_MTC2(30, m);
            GTE_NOP2_MFC2(31, lzc);
            bits = 31 - lzc;
            shift = 0;
            if (bits >= 13) {
                shift = bits - 12;
                dx >>= shift;
                dy >>= shift;
                dz >>= shift;
            }
            GTE_CTC2(27, dqa);
            GTE_LOAD_V0_XY_Z((dx & 0xffff) | (dy << 16), dz);
            GTE_RTPS();
            w0 = f->uv0;
            w1 = f->uv1;
            w2 = f->uv2;
            GTE_CFC2(31, flag);
            GTE_MFC2(14, sx);
            if (flag < 0)
                continue;
            GTE_MFC2(24, size);
            GTE_MFC2(19, sz);
            size >>= shift + 8;
            if (size >= 256)
                continue;
            sy = sx >> 16;
            sx = (short)sx;
            z = (sz << shift) >> 13;
            if (z >= 4096)
                z = 4095;
            slot = &ot[z];
            shade = (short)f->life >> 7;
            p->tag = 0x09000000;
            p->code = 0x2e;
            p->uv0 = w0;
            p->uv1 = w1;
            p->uv2 = w2;
            p->r = shade;
            p->g = shade;
            p->b = shade;
            SWL_OFF(w2, p, 37);
            p->x0 = sx - size;
            p->y0 = sy - size;
            p->x1 = sx + size;
            p->y1 = sy - size;
            p->x2 = sx - size;
            p->y2 = sy + size;
            p->x3 = sx + size;
            p->y3 = sy + size;
            LINK_PRIM_TAG(slot, p);
            p++;
        }
    }
    g_gpu_pkt_ptr = (unsigned int *)p;
}
#undef GTE_LOAD_V0_XY_Z
#undef LINK_PRIM_TAG

typedef struct BillboardPolyUV {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
} BillboardPolyUV;

typedef struct BillboardPolyCtx {
    char pad_0[40];
    unsigned short ot_shift;
    char pad_1[184 - 42];
    SVECTOR v[4];
    ScratchSubdivVert *subdiv_stk[22];
    ScratchSubdivVert subdiv_v[35];
    short lm_m00;
    short light_matrix_l21;
    unsigned short light_matrix_l11;
    char pad_3[920 - 870];
    unsigned short *fog_lut;
    unsigned int *ot;
    ClipGpuPolyFT4 *pkt;
} BillboardPolyCtx;

void *draw_billboard_polys(BillboardPolyCtx *ctx, void *poly_ptr, int count)
{
    BillboardPolyUV *poly = poly_ptr;
    SVECTOR *buf;
    ClipGpuPolyFT4 *pkt;
    unsigned int *ot;
    unsigned short *fog_lut;
    unsigned int ot_shift;

    buf = ctx->v;
    if (count == 0) {
        return poly;
    }
    {
        int a = ctx->light_matrix_l21 << 16;
        unsigned int b = ctx->light_matrix_l11;
        GTE_CTC2_NR_PUSH(8, b);
        GTE_CTC2_NR_PUSH(9, a);
        GTE_CTC2_SAME3_PUSH(10, 11, 12, 0);
    }
    pkt = ctx->pkt;
    ot = ctx->ot;
    fog_lut = ctx->fog_lut;
    ot_shift = ctx->ot_shift;
    while (count-- != 0) {
        unsigned int w8;
        int x;
        int w4;
        int h, hy, flags, y, dx, rx, dy, lx, lz;
        int flag, sxy0, sz0, sz1, sz2, sz3;
        unsigned int *ot_e;

        w8 = poly->w8;
        x = poly->w0;
        GTE_MTC2(9, w8 & 0xffff);
        h = w8 >> 16;
        *(unsigned int *)buf = x;
        GTE_CMD(0x4be012);
        x = buf[0].vx;
        y = buf[0].vy;
        w4 = poly->w4;
        flags = w4 >> 16;
        GTE_MFC2(9, dx);
        GTE_MFC2(10, dy);
        lx = x - dx;
        hy = y + h;
        lz = w4 + dy;
        buf[0].vx = lx;
        buf[0].vy = hy;
        buf[0].vz = lz;
        GTE_LWC2_OFF_NR(0, 0, buf);
        GTE_LWC2_OFF_NR(1, 4, buf);
        /* Signed trapping add/sub inside the GTE vertex load delay window. */
        PSX_ADD_TRAP(rx, x, dx);
        PSX_SUB_TRAP_LHS(w4, w4, dy);
        GTE_CMD(0x180001);
        GTE_LWC2_RAW(6, poly->rgb);
        buf[1].vx = rx;
        buf[1].vy = hy;
        buf[1].vz = w4;
        buf[2].vx = lx;
        buf[2].vy = y;
        buf[2].vz = lz;
        buf[3].vx = rx;
        buf[3].vy = y;
        buf[3].vz = w4;
        GTE_CFC2(31, flag);
        GTE_SWC2_RAW(14, pkt->xy0);
        GTE_MFC2(14, sxy0);
        GTE_MFC2(19, sz0);
        GTE_LWC2_OFF_NR(0, 8, buf);
        GTE_LWC2_OFF_NR(1, 12, buf);
        GTE_LWC2_OFF_NR(2, 16, buf);
        GTE_LWC2_OFF_NR(3, 20, buf);
        GTE_LWC2_OFF_NR(4, 24, buf);
        GTE_LWC2_OFF_NR(5, 28, buf);
        GTE_NOP4_CMD(GTE_OP_RTPT);
        if (flag >= 0) {
            unsigned int uv0 = poly->uv0;
            unsigned int uv1 = poly->uv1;
            unsigned int uv2 = poly->uv2;
            pkt->uv0 = uv0;
            pkt->uv1 = uv1;
            pkt->uv2 = uv2;
            SWL_OFF(uv2, pkt, 37);
            GTE_CFC2(31, flag);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            if (flag >= 0) {
                unsigned int tag, ot_next;
                sz0 = (sz0 + sz1 + sz2 + sz3) >> 2;
                sz0 <<= ot_shift;
                sz0 >>= 13;
                if (sz0 >= 4096) {
                    sz0 = 4095;
                }
                if (flags & 1) {
                    flag = 0;
                } else {
                    flag = fog_lut[sz0];
                }
                tag = (unsigned int)sz0 << 2;
                ot_e = (unsigned int *)((char *)ot + tag);
                GTE_SWC2_RAW(12, pkt->xy1);
                GTE_SWC2_RAW(13, pkt->xy2);
                GTE_SWC2_RAW(14, pkt->xy3);
                GTE_MFC2(12, sz2);
                GTE_MFC2(13, sz3);
                GTE_MFC2(14, sz0);
                GTE_MTC2(8, flag);
                tag = 0x09000000;
                pkt->tag = tag;
                GTE_CMD(0x780010);
                ot_next = sxy0 & sz2; ot_next &= sz3; ot_next &= sz0; ot_next &= 0x80008000; if (ot_next == 0) {
                    unsigned int sh;
                    sh = (unsigned int)pkt << 8;
                    LWL_OFF(ot_next, ot_e, 2);
                    SWL_OFF(sh, ot_e, 2);
                    SWL_OFF(ot_next, pkt, 2);
                    GTE_SWC2_RAW(22, pkt->rgb0);
                    pkt++;
                }
            }
        }
        poly++;
    }
    ctx->pkt = pkt;
    return poly;
}
